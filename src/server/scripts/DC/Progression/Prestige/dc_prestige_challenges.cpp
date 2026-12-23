/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>
 * Released under GNU AGPL v3 License
 *
 * DarkChaos-255 Prestige Challenges
 *
 * Optional hard mode challenges for each prestige:
 * - Iron Prestige: No deaths while leveling 1-255
 * - Speed Prestige: Reach 255 in <100 hours played
 * - Solo Prestige: No grouping while leveling
 *
 * Rewards: Special titles, bonus stats, cosmetics
 */

#include "Chat.h"
#include "Config.h"
#include "DatabaseEnv.h"
#include "GameTime.h"
#include "Group.h"
#include "GroupScript.h"
#include "Log.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "dc_prestige_api.h"
#include "DC/AddonExtension/dc_addon_death_markers.h"
#include "DC/AddonExtension/dc_addon_namespace.h"
#include "DC/CrossSystem/EventBus.h"
#include <algorithm>
#include <mutex>
#include <optional>
#include <sstream>

namespace
{
    // Challenge types
    enum PrestigeChallenge : uint8
    {
        CHALLENGE_IRON  = 1,  // No deaths
        CHALLENGE_SPEED = 2,  // <100 hours
        CHALLENGE_SOLO  = 3,  // No grouping
    };

    // Challenge rewards
    constexpr uint32 TITLE_IRON_PRESTIGE = 188;   // Title ID for Iron Prestige
    constexpr uint32 TITLE_SPEED_PRESTIGE = 189;  // Title ID for Speed Prestige
    constexpr uint32 TITLE_SOLO_PRESTIGE = 190;   // Title ID for Solo Prestige

    constexpr uint32 BONUS_STAT_PERCENT_IRON = 2;   // +2% all stats
    constexpr uint32 BONUS_STAT_PERCENT_SPEED = 2;  // +2% all stats
    constexpr uint32 BONUS_STAT_PERCENT_SOLO = 2;   // +2% all stats

    constexpr uint32 SPEED_CHALLENGE_TIME_LIMIT = 100 * 3600; // 100 hours in seconds

    struct ChallengeProgress
    {
        uint32 guid;
        uint32 prestigeLevel;
        uint8 challengeType;
        bool active;
        bool completed;
        uint32 startTime;
        uint32 startPlayTime;
        uint32 deathCount;
        uint32 groupCount;
    };

    // Cache active challenges per player
    std::unordered_map<uint32, std::vector<ChallengeProgress>> g_ActiveChallenges;

    // Cache of each player's accumulated challenge-reward stat bonus percent (sum of
    // dc_prestige_challenge_rewards.stat_bonus_percent). Populated at login and kept in
    // sync on grant so the prestige aura's CalculateAmount (a hot recalculation path)
    // never has to touch the database directly.
    std::unordered_map<uint32, uint32> g_ChallengeStatBonusCache;

    // Challenge types each player already holds the reward row for (bit 1 << type). The table keeps
    // one row per character and type, so the stat bonus is earned once per type.
    std::unordered_map<uint32, uint8> g_ChallengeRewardedTypes;

    // Guards the three caches above: deaths, level-ups and the prestige aura read and change them on
    // map threads, logins and logouts on the world thread. Held for the map access only, never across
    // game code, since recalculating the aura reads the bonus back.
    std::mutex g_ChallengeCacheMutex;

    class PrestigeChallengeSystem
    {
    public:
        static PrestigeChallengeSystem* instance()
        {
            static PrestigeChallengeSystem instance;
            return &instance;
        }

        void LoadConfig()
        {
            enabled = sConfigMgr->GetOption<bool>("Prestige.Challenges.Enable", true);
            ironEnabled = sConfigMgr->GetOption<bool>("Prestige.Challenges.Iron.Enable", true);
            speedEnabled = sConfigMgr->GetOption<bool>("Prestige.Challenges.Speed.Enable", true);
            soloEnabled = sConfigMgr->GetOption<bool>("Prestige.Challenges.Solo.Enable", true);
            speedTimeLimit = sConfigMgr->GetOption<uint32>("Prestige.Challenges.Speed.TimeLimit", SPEED_CHALLENGE_TIME_LIMIT);

            LOG_INFO("scripts.dc", "Prestige Challenges: Loaded (Iron: {}, Speed: {}h, Solo: {})",
                ironEnabled ? "ON" : "OFF",
                speedEnabled ? speedTimeLimit / 3600 : 0,
                soloEnabled ? "ON" : "OFF");
        }

        bool IsEnabled() const { return enabled; }
        bool IsIronEnabled() const { return ironEnabled; }
        bool IsSpeedEnabled() const { return speedEnabled; }
        bool IsSoloEnabled() const { return soloEnabled; }
        uint32 GetSpeedTimeLimit() const { return speedTimeLimit; }

        void LoadPlayerChallenges(Player* player)
        {
            if (!player)
                return;

            ObjectGuid const playerGuid = player->GetGUID();
            uint32 const guid = playerGuid.GetCounter();
            {
                std::lock_guard<std::mutex> lock(g_ChallengeCacheMutex);
                g_ActiveChallenges[guid].clear();
            }

            // Load asynchronously so login never blocks the world thread; the
            // continuation runs on the world thread and announces the count.
            DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(Acore::StringFormat(
                "SELECT guid, prestige_level, challenge_type, active, completed, start_time, start_playtime, death_count, group_count "
                "FROM dc_prestige_challenges WHERE guid = {} AND active = 1",
                guid))
                .WithCallback([playerGuid, guid](QueryResult result)
            {
                if (!result)
                    return;

                Player* player = ObjectAccessor::FindPlayer(playerGuid);
                if (!player || !player->GetSession())
                    return;

                std::vector<ChallengeProgress> challenges;

                do
                {
                    Field* fields = result->Fetch();
                    ChallengeProgress progress;
                    progress.guid = fields[0].Get<uint32>();
                    progress.prestigeLevel = fields[1].Get<uint32>();
                    progress.challengeType = fields[2].Get<uint8>();
                    progress.active = fields[3].Get<bool>();
                    progress.completed = fields[4].Get<bool>();
                    progress.startTime = fields[5].Get<uint32>();
                    progress.startPlayTime = fields[6].Get<uint32>();
                    progress.deathCount = fields[7].Get<uint32>();
                    progress.groupCount = fields[8].Get<uint32>();

                    challenges.push_back(progress);
                } while (result->NextRow());

                {
                    std::lock_guard<std::mutex> lock(g_ChallengeCacheMutex);
                    g_ActiveChallenges[guid] = challenges;
                }

                LOG_INFO("scripts.dc", "Prestige Challenges: Loaded {} active challenge(s) for player {}",
                    challenges.size(), player->GetName());

                // A group survives a logout without firing the join hook again, so a Solo
                // challenge is checked here as well; failing it drops it from the count.
                std::size_t activeCount = challenges.size();
                if (PrestigeChallengeSystem::instance()->FailSoloIfGrouped(player))
                {
                    activeCount = static_cast<std::size_t>(std::count_if(challenges.begin(), challenges.end(),
                        [](ChallengeProgress const& c) { return c.challengeType != CHALLENGE_SOLO; }));
                }

                if (activeCount > 0)
                {
                    ChatHandler(player->GetSession()).PSendSysMessage(
                        "|cFFFFD700You have {} active prestige challenge(s)!|r", activeCount);
                }
            }));
        }

        void LoadChallengeStatBonus(Player* player)
        {
            if (!player)
                return;

            ObjectGuid const playerGuid = player->GetGUID();
            uint32 const guid = playerGuid.GetCounter();

            // Load asynchronously so login never blocks the world thread; the caches are
            // filled in by the continuation once the rows come back.
            DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(Acore::StringFormat(
                "SELECT challenge_type, stat_bonus_percent FROM dc_prestige_challenge_rewards WHERE guid = {}",
                guid))
                .WithCallback([playerGuid, guid](QueryResult result)
            {
                Player* player = ObjectAccessor::FindPlayer(playerGuid);
                if (!player)
                    return;

                uint32 totalBonus = 0;
                uint8 rewardedTypes = 0;
                if (result)
                {
                    do
                    {
                        Field* fields = result->Fetch();
                        uint8 challengeType = fields[0].Get<uint8>();
                        if (challengeType < 8)
                            rewardedTypes |= uint8(1 << challengeType);
                        totalBonus += fields[1].Get<uint8>();
                    } while (result->NextRow());
                }

                {
                    std::lock_guard<std::mutex> lock(g_ChallengeCacheMutex);
                    g_ChallengeStatBonusCache[guid] = totalBonus;
                    g_ChallengeRewardedTypes[guid] = rewardedTypes;
                }

                // The prestige aura can be on the player already, worked out without this bonus:
                // both loads run at login and either can finish first.
                PrestigeAPI::RecalculatePrestigeBuffs(player);
            }));
        }

        bool HasActiveChallenge(Player* player, PrestigeChallenge challengeType)
        {
            if (!player)
                return false;

            uint32 guid = player->GetGUID().GetCounter();
            std::lock_guard<std::mutex> lock(g_ChallengeCacheMutex);
            auto it = g_ActiveChallenges.find(guid);
            if (it == g_ActiveChallenges.end())
                return false;

            for (auto const& challenge : it->second)
            {
                if (challenge.challengeType == challengeType && challenge.active)
                    return true;
            }

            return false;
        }

        bool StartChallenge(Player* player, PrestigeChallenge challengeType, uint32 prestigeLevel)
        {
            if (!player || !enabled)
                return false;

            // Check if challenge type is enabled
            if ((challengeType == CHALLENGE_IRON && !ironEnabled) ||
                (challengeType == CHALLENGE_SPEED && !speedEnabled) ||
                (challengeType == CHALLENGE_SOLO && !soloEnabled))
            {
                return false;
            }

            // A challenge covers a whole climb, so it starts right after a prestige, before the
            // character has gained a level; started near the top it would complete for free.
            if (player->GetLevel() > PrestigeAPI::GetRestartLevel(player))
                return false;

            // Joining a group fails a Solo challenge, so it cannot start inside one either.
            if (challengeType == CHALLENGE_SOLO && (player->GetGroup() || player->GetOriginalGroup()))
                return false;

            // Check if player already has this challenge active
            if (HasActiveChallenge(player, challengeType))
                return false;

            uint32 guid = player->GetGUID().GetCounter();
            uint32 currentTime = GameTime::GetGameTime().count();
            uint32 currentPlayTime = player->GetTotalPlayedTime();

            // Insert into database. The key is guid + prestige level + type, so a retry after a failed
            // attempt at this prestige level restarts that row; a plain INSERT would fail on it and the
            // challenge would only live in memory until the next login.
            CharacterDatabase.Execute(
                "INSERT INTO dc_prestige_challenges (guid, prestige_level, challenge_type, active, completed, start_time, start_playtime, death_count, group_count) "
                "VALUES ({}, {}, {}, 1, 0, {}, {}, 0, 0) "
                "ON DUPLICATE KEY UPDATE active = 1, completed = 0, start_time = VALUES(start_time), "
                "start_playtime = VALUES(start_playtime), completion_time = NULL, death_count = 0, group_count = 0",
                guid, prestigeLevel, static_cast<uint32>(challengeType), currentTime, currentPlayTime
            );

            // Add to cache
            ChallengeProgress progress;
            progress.guid = guid;
            progress.prestigeLevel = prestigeLevel;
            progress.challengeType = challengeType;
            progress.active = true;
            progress.completed = false;
            progress.startTime = currentTime;
            progress.startPlayTime = currentPlayTime;
            progress.deathCount = 0;
            progress.groupCount = 0;

            {
                std::lock_guard<std::mutex> lock(g_ChallengeCacheMutex);
                g_ActiveChallenges[guid].push_back(progress);
            }

            LOG_INFO("scripts.dc", "Prestige Challenges: Player {} started challenge {} for prestige {}",
                player->GetName(), static_cast<uint32>(challengeType), prestigeLevel);

            return true;
        }

        void FailChallenge(Player* player, PrestigeChallenge challengeType, std::string const& reason)
        {
            if (!player)
                return;

            uint32 guid = player->GetGUID().GetCounter();

            // Update database
            CharacterDatabase.Execute(
                "UPDATE dc_prestige_challenges SET active = 0, completed = 0 "
                "WHERE guid = {} AND challenge_type = {} AND active = 1",
                guid, static_cast<uint32>(challengeType)
            );

            // Remove from cache
            RemoveActiveChallenge(guid, challengeType);

            // Notify player
            std::string challengeName = GetChallengeName(challengeType);
            ChatHandler(player->GetSession()).PSendSysMessage(
                "|cFFFF0000[Challenge Failed]|r {} failed: {}",
                challengeName, reason
            );

            LOG_INFO("scripts.dc", "Prestige Challenges: Player {} failed challenge {} - {}",
                player->GetName(), static_cast<uint32>(challengeType), reason);
        }

        void CompleteChallenge(Player* player, PrestigeChallenge challengeType)
        {
            if (!player)
                return;

            uint32 guid = player->GetGUID().GetCounter();

            // Update database
            CharacterDatabase.Execute(
                "UPDATE dc_prestige_challenges SET active = 0, completed = 1, completion_time = UNIX_TIMESTAMP() "
                "WHERE guid = {} AND challenge_type = {} AND active = 1",
                guid, static_cast<uint32>(challengeType)
            );

            // Remove from active cache
            RemoveActiveChallenge(guid, challengeType);

            // Grant rewards
            GrantChallengeRewards(player, challengeType);

            std::string challengeName = GetChallengeName(challengeType);
            ChatHandler(player->GetSession()).PSendSysMessage(
                "|cFFFFD700[Challenge Complete]|r Congratulations! You completed {}!",
                challengeName
            );

            LOG_INFO("scripts.dc", "Prestige Challenges: Player {} completed challenge {}",
                player->GetName(), static_cast<uint32>(challengeType));

            DarkChaos::CrossSystem::EventBus::instance()->PublishFeatureUsed(player,
                DarkChaos::CrossSystem::FeatureKind::PrestigeChallenge, static_cast<uint32>(challengeType));
        }

        void OnDeath(Player* player, Unit* killer)
        {
            if (!player || !ironEnabled)
                return;

            if (HasActiveChallenge(player, CHALLENGE_IRON))
            {
                // Emit a death marker for Iron Prestige (hardcore-style). The marker and the
                // failure notice describe the death the same way because both come from the one
                // resolved context.
                DCAddon::DeathMarkers::DeathContext ctx = DCAddon::DeathMarkers::ResolveDeathContext(player, killer);
                DCAddon::DeathMarkers::RecordChallengeDeath(player, killer, "iron_prestige", "Iron Prestige");
                FailChallenge(player, CHALLENGE_IRON, DCAddon::DeathMarkers::BuildFailureReason(ctx));
            }
        }

        void OnJoinGroup(Player* player)
        {
            if (!player || !soloEnabled)
                return;

            if (HasActiveChallenge(player, CHALLENGE_SOLO))
            {
                FailChallenge(player, CHALLENGE_SOLO, "You joined a group");
            }
        }

        // OnJoinGroup only sees a group being joined. A player who stays in a group they
        // already had (across a logout, or since before the challenge) is caught here, at
        // login and on every level-up. A battleground raid does not count here, but the
        // regular group kept aside while the player is inside one (the original group) does.
        bool FailSoloIfGrouped(Player* player)
        {
            if (!player || !soloEnabled)
                return false;

            Group* group = player->GetGroup();
            bool const grouped = (group && !group->isBGGroup() && !group->isBFGroup()) ||
                player->GetOriginalGroup();
            if (!grouped || !HasActiveChallenge(player, CHALLENGE_SOLO))
                return false;

            FailChallenge(player, CHALLENGE_SOLO, "You are in a group");
            return true;
        }

        void CheckSpeedChallenge(Player* player)
        {
            if (!player || !speedEnabled)
                return;

            if (!HasActiveChallenge(player, CHALLENGE_SPEED))
                return;

            // Check if player reached the prestige level
            if (player->GetLevel() < PrestigeAPI::GetRequiredLevel())
                return;

            uint32 guid = player->GetGUID().GetCounter();
            std::optional<uint32> startPlayTime;
            {
                std::lock_guard<std::mutex> lock(g_ChallengeCacheMutex);
                auto it = g_ActiveChallenges.find(guid);
                if (it == g_ActiveChallenges.end())
                    return;

                for (auto const& challenge : it->second)
                {
                    if (challenge.challengeType == CHALLENGE_SPEED && challenge.active)
                    {
                        startPlayTime = challenge.startPlayTime;
                        break;
                    }
                }
            }

            if (!startPlayTime)
                return;

            uint32 totalPlayed = player->GetTotalPlayedTime();
            uint32 playedTime = (totalPlayed >= *startPlayTime) ? (totalPlayed - *startPlayTime) : 0;

            if (playedTime <= speedTimeLimit)
            {
                CompleteChallenge(player, CHALLENGE_SPEED);
            }
            else
            {
                FailChallenge(player, CHALLENGE_SPEED,
                    Acore::StringFormat("Took too long ({}h > {}h)",
                        playedTime / 3600, speedTimeLimit / 3600));
            }
        }

        void CheckChallengeCompletion(Player* player)
        {
            if (!player)
                return;

            // Check if player reached the prestige level
            if (player->GetLevel() < PrestigeAPI::GetRequiredLevel())
                return;

            uint32 guid = player->GetGUID().GetCounter();

            // Check Iron and Solo challenges (they complete at max level if still active)
            std::vector<PrestigeChallenge> toComplete;

            {
                std::lock_guard<std::mutex> lock(g_ChallengeCacheMutex);
                auto it = g_ActiveChallenges.find(guid);
                if (it == g_ActiveChallenges.end())
                    return;

                for (auto const& challenge : it->second)
                {
                    if (!challenge.active)
                        continue;

                    if (challenge.challengeType == CHALLENGE_IRON || challenge.challengeType == CHALLENGE_SOLO)
                    {
                        toComplete.push_back(static_cast<PrestigeChallenge>(challenge.challengeType));
                    }
                }
            }

            for (auto challengeType : toComplete)
            {
                CompleteChallenge(player, challengeType);
            }

            // Speed challenge is checked separately
            CheckSpeedChallenge(player);
        }

        std::string GetChallengeName(PrestigeChallenge challengeType)
        {
            switch (challengeType)
            {
                case CHALLENGE_IRON:  return "Iron Prestige";
                case CHALLENGE_SPEED: return "Speed Prestige";
                case CHALLENGE_SOLO:  return "Solo Prestige";
                default: return "Unknown Challenge";
            }
        }

        void GrantChallengeRewards(Player* player, PrestigeChallenge challengeType)
        {
            if (!player)
                return;

            uint32 titleId = 0;
            uint32 statBonus = 0;

            switch (challengeType)
            {
                case CHALLENGE_IRON:
                    titleId = TITLE_IRON_PRESTIGE;
                    statBonus = BONUS_STAT_PERCENT_IRON;
                    break;
                case CHALLENGE_SPEED:
                    titleId = TITLE_SPEED_PRESTIGE;
                    statBonus = BONUS_STAT_PERCENT_SPEED;
                    break;
                case CHALLENGE_SOLO:
                    titleId = TITLE_SOLO_PRESTIGE;
                    statBonus = BONUS_STAT_PERCENT_SOLO;
                    break;
                default:
                    return;
            }

            // Grant title
            if (titleId > 0)
            {
                CharTitlesEntry const* titleInfo = sCharTitlesStore.LookupEntry(titleId);
                if (titleInfo)
                {
                    player->SetTitle(titleInfo);
                    char const* titleName = player->getGender() == GENDER_MALE ? titleInfo->nameMale[sWorld->GetDefaultDbcLocale()] : titleInfo->nameFemale[sWorld->GetDefaultDbcLocale()];
                    ChatHandler(player->GetSession()).PSendSysMessage(
                        "|cFFFFD700You have earned the title: {}|r", titleName);
                }
            }

            // Grant permanent stat bonus (stored in database). The reward table keeps one row per
            // character and type, so the bonus is earned once per type; a later completion of the
            // same type only grants the title again.
            uint32 const guid = player->GetGUID().GetCounter();
            uint8 const typeBit = uint8(1 << challengeType);
            bool alreadyRewarded = false;
            {
                std::lock_guard<std::mutex> lock(g_ChallengeCacheMutex);
                uint8& rewardedTypes = g_ChallengeRewardedTypes[guid];
                alreadyRewarded = rewardedTypes & typeBit;
                rewardedTypes |= typeBit;

                // Keep the cached total in sync with the reward row written below.
                if (!alreadyRewarded)
                    g_ChallengeStatBonusCache[guid] += statBonus;
            }

            if (alreadyRewarded)
            {
                ChatHandler(player->GetSession()).PSendSysMessage(
                    "|cFFFFD700You already have the {} stat bonus.|r", GetChallengeName(challengeType));
                return;
            }

            CharacterDatabase.Execute(
                "INSERT IGNORE INTO dc_prestige_challenge_rewards (guid, challenge_type, stat_bonus_percent, "
                "granted_time) VALUES ({}, {}, {}, UNIX_TIMESTAMP())",
                guid, static_cast<uint32>(challengeType), statBonus
            );

            // Recalculate the prestige aura, which worked out its amount when it was applied: the
            // bonus shows at once, not only after a re-login.
            PrestigeAPI::RecalculatePrestigeBuffs(player);

            ChatHandler(player->GetSession()).PSendSysMessage(
                "|cFFFFD700You gained +{}% permanent stat bonus!|r", statBonus);
        }

        uint32 GetTotalChallengeStatBonus(Player* player)
        {
            if (!player)
                return 0;

            std::lock_guard<std::mutex> lock(g_ChallengeCacheMutex);
            auto it = g_ChallengeStatBonusCache.find(player->GetGUID().GetCounter());
            return it != g_ChallengeStatBonusCache.end() ? it->second : 0;
        }

    private:
        static void RemoveActiveChallenge(uint32 guid, PrestigeChallenge challengeType)
        {
            std::lock_guard<std::mutex> lock(g_ChallengeCacheMutex);
            auto it = g_ActiveChallenges.find(guid);
            if (it == g_ActiveChallenges.end())
                return;

            auto& challenges = it->second;
            challenges.erase(
                std::remove_if(challenges.begin(), challenges.end(),
                    [challengeType](ChallengeProgress const& c) { return c.challengeType == challengeType; }),
                challenges.end()
            );
        }

        bool enabled;
        bool ironEnabled;
        bool speedEnabled;
        bool soloEnabled;
        uint32 speedTimeLimit;
    };

    class PrestigeChallengePlayerScript : public PlayerScript
    {
    public:
        PrestigeChallengePlayerScript() : PlayerScript("PrestigeChallengePlayerScript",
        {
            PLAYERHOOK_ON_LEVEL_CHANGED, PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_LOGOUT, PLAYERHOOK_ON_PLAYER_JUST_DIED,
            PLAYERHOOK_ON_PLAYER_KILLED_BY_CREATURE, PLAYERHOOK_ON_PVP_KILL
        }) { }

        void OnPlayerLogin(Player* player) override
        {
            // Bots take no prestige challenges and get no prestige bonus (PrestigePlayerScript::OnPlayerLogin).
            if (!PrestigeChallengeSystem::instance()->IsEnabled() || DCAddon::IsBotRecipient(player))
                return;

            // Loads asynchronously; the "active challenges" chat line is sent
            // from the load continuation once the data is in.
            PrestigeChallengeSystem::instance()->LoadPlayerChallenges(player);
            PrestigeChallengeSystem::instance()->LoadChallengeStatBonus(player);
        }

        void OnPlayerLogout(Player* player) override
        {
            // Drop the per-guid challenge cache so the map stays bounded by
            // online players instead of "characters ever logged in".
            if (player)
            {
                uint32 const guid = player->GetGUID().GetCounter();
                std::lock_guard<std::mutex> lock(g_ChallengeCacheMutex);
                g_ActiveChallenges.erase(guid);
                g_ChallengeStatBonusCache.erase(guid);
                g_ChallengeRewardedTypes.erase(guid);
            }
        }

        void OnPlayerKilledByCreature(Creature* killer, Player* player) override
        {
            PrestigeChallengeSystem::instance()->OnDeath(player, killer);
        }

        void OnPlayerPVPKill(Player* killer, Player* victim) override
        {
            PrestigeChallengeSystem::instance()->OnDeath(victim, killer);
        }

        void OnPlayerJustDied(Player* player) override
        {
            // Covers the rare case where the original attacker already left the map by the time
            // Unit::Kill() ran (e.g. a DoT finishes the kill after the caster logged out), so
            // neither OnPlayerKilledByCreature nor OnPlayerPVPKill fired for this death at all.
            // Safe/idempotent otherwise: OnDeath() no-ops once FailChallenge() has already removed
            // the active challenge entry for this player.
            PrestigeChallengeSystem::instance()->OnDeath(player, nullptr);
        }

        void OnPlayerLevelChanged(Player* player, uint8 /*oldLevel*/) override
        {
            // A Solo challenge must not complete (or carry on) for a player found in a group.
            PrestigeChallengeSystem::instance()->FailSoloIfGrouped(player);

            // Check if challenges are completed when reaching max level
            PrestigeChallengeSystem::instance()->CheckChallengeCompletion(player);
        }
    };

    class PrestigeChallengeGroupScript : public GroupScript
    {
    public:
        PrestigeChallengeGroupScript() : GroupScript("PrestigeChallengeGroupScript", { GROUPHOOK_ON_ADD_MEMBER }) { }

        void OnAddMember(Group* group, ObjectGuid guid) override
        {
            if (!group || !PrestigeChallengeSystem::instance()->IsEnabled())
                return;

            // The raid of a battleground or battlefield is not a group the player joined.
            if (group->isBGGroup() || group->isBFGroup())
                return;

            Player* player = ObjectAccessor::FindConnectedPlayer(guid);
            if (!player)
                return;

            PrestigeChallengeSystem::instance()->OnJoinGroup(player);
        }
    };

    class PrestigeChallengeWorldScript : public WorldScript
    {
    public:
        PrestigeChallengeWorldScript() : WorldScript("PrestigeChallengeWorldScript") { }

        void OnAfterConfigLoad(bool /*reload*/) override
        {
            PrestigeChallengeSystem::instance()->LoadConfig();
        }

        void OnStartup() override
        {
            LOG_INFO("scripts.dc", "Prestige Challenges: System initialized");
        }
    };

} // namespace

namespace PrestigeAPI
{
    bool IsChallengesEnabled()
    {
        return PrestigeChallengeSystem::instance()->IsEnabled();
    }

    bool StartChallenge(Player* player, uint8 challengeType, uint32 prestigeLevel)
    {
        return PrestigeChallengeSystem::instance()->StartChallenge(player, static_cast<PrestigeChallenge>(challengeType), prestigeLevel);
    }

    std::string GetChallengeName(uint8 challengeType)
    {
        return PrestigeChallengeSystem::instance()->GetChallengeName(static_cast<PrestigeChallenge>(challengeType));
    }

    std::vector<ActiveChallengeInfo> GetActiveChallenges(Player* player)
    {
        std::vector<ActiveChallengeInfo> result;
        if (!player) return result;

        uint32 guid = player->GetGUID().GetCounter();
        std::lock_guard<std::mutex> lock(g_ChallengeCacheMutex);
        auto it = g_ActiveChallenges.find(guid);

        if (it != g_ActiveChallenges.end())
        {
            for (auto const& challenge : it->second)
            {
                result.push_back({ static_cast<uint8>(challenge.challengeType), challenge.prestigeLevel });
            }
        }
        return result;
    }

    uint32 GetTotalChallengeStatBonus(Player* player)
    {
        return PrestigeChallengeSystem::instance()->GetTotalChallengeStatBonus(player);
    }

    bool IsIronEnabled() { return PrestigeChallengeSystem::instance()->IsIronEnabled(); }
    bool IsSpeedEnabled() { return PrestigeChallengeSystem::instance()->IsSpeedEnabled(); }
    bool IsSoloEnabled() { return PrestigeChallengeSystem::instance()->IsSoloEnabled(); }
}

void AddSC_dc_prestige_challenges()
{
    new PrestigeChallengePlayerScript();
    new PrestigeChallengeGroupScript();
    new PrestigeChallengeWorldScript();
}
