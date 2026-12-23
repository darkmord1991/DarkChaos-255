/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license
 * Copyright (C) 2025+ DarkChaos-255 Custom Scripts
 *
 * Font of Power GameObject Script
 * Handles keystone activation with ready check support
 *
 * When a player clicks the Font of Power:
 * 1. Validates keystone can be activated
 * 2. Opens the keystone activation flow
 * 3. All required players must accept within timeout
 * 4. Countdown starts when all accept
 * 5. Run begins after countdown
 */

#include "ScriptMgr.h"
#include "ScriptedGossip.h"
#include "Chat.h"
#include "Config.h"
#include "GameObject.h"
#include "GameTime.h"
#include "Group.h"
#include "MapMgr.h"
#include "ObjectAccessor.h"
#include "dc_mythicplus_affixes.h"
#include "dc_mythicplus_difficulty_scaling.h"
#include "dc_mythicplus_run_manager.h"
#include "DC/CrossSystem/CrossSystemCommon.h"
#include "ObjectGuid.h"
#include "DC/AddonExtension/dc_addon_namespace.h"
#include "DC/AddonExtension/dc_addon_mythicplus.h"
#include "Player.h"
#include "StringFormat.h"

#include <algorithm>
#include <cmath>
#include <mutex>
#include <sstream>
#include "dc_update_profiler.h"

namespace
{
enum FontOfPowerActions : uint32
{
    ACTION_START_RUN     = 1,
    ACTION_START_READY   = 2,  // Start group ready check
    ACTION_CLOSE         = 3,
    ACTION_GM_LEVEL_BASE = 1000
};

// Pending activation state per group, or per solo player when no group exists.
struct PendingKeystoneActivation
{
    ObjectGuid goGuid;
    ObjectGuid playerGuid;
    uint32 mapId = 0;
    uint32 instanceId = 0;
    KeystoneDescriptor keystone;
    std::map<ObjectGuid, int8> memberStates; // 0=pending, 1=ready, 2=declined
    uint32 timeout = 60;
    uint32 startTime = 0;
    bool allReady = false;
    uint8 countdown = 0;
    uint64 countdownStartedMs = 0;
};

std::map<ObjectGuid, PendingKeystoneActivation> s_pendingActivations; // GroupGuid or PlayerGuid -> Activation
// Font gossip hello runs on map workers of different dungeons; commands and the sweep on the world thread.
// Every access takes this lock; player/packet work runs on copies after it is released.
std::mutex s_pendingActivationsLock;

constexpr int8 STATE_PENDING  = 0;
constexpr int8 STATE_READY    = 1;
constexpr int8 STATE_DECLINED = 2;

struct ReadyMemberInfo
{
    std::string name;
    std::string role;
    std::string guid;
    bool ready = false;
    bool declined = false;
    bool leader = false;
};

struct DungeonUiInfo
{
    std::string shortName;
    std::string iconPath;
};

bool IsAddonProtocolEnabled()
{
    return sConfigMgr->GetOption<bool>("DC.AddonProtocol.MythicPlus.Enable", true);
}

bool HasKeystoneReadyCheckUiTransport()
{
    return IsAddonProtocolEnabled();
}

std::string EscapeJson(std::string_view input)
{
    return DarkChaos::CrossSystem::Utils::EscapeJson(input);
}

ObjectGuid GetPendingActivationKey(Player* player)
{
    if (!player)
        return ObjectGuid();

    if (Group* group = player->GetGroup())
        return group->GetGUID();

    return player->GetGUID();
}

// Icons keyed to AffixType in dc_mythicplus_affixes.h. The previous mapping was
// written against a different affix order - Bolstering showed a fire icon and
// Tyrannical showed Battle Shout, which reads as Bolstering.
std::string GetAffixIconTexture(uint32 affixId)
{
    switch (affixId)
    {
        case AFFIX_BOLSTERING: return "Interface\\Icons\\Ability_Warrior_BattleShout";
        case AFFIX_NECROTIC:   return "Interface\\Icons\\Ability_Creature_Disease_02";
        case AFFIX_GRIEVOUS:   return "Interface\\Icons\\Ability_Backstab";
        case AFFIX_TYRANNICAL: return "Interface\\Icons\\Achievement_Boss_Archaedas";
        case AFFIX_FORTIFIED:  return "Interface\\Icons\\Ability_Toughness";
        case AFFIX_RAGING:     return "Interface\\Icons\\Ability_Warrior_Rampage";
        case AFFIX_SANGUINE:   return "Interface\\Icons\\Spell_Shadow_LifeDrain";
        case AFFIX_VOLCANIC:   return "Interface\\Icons\\Spell_Shaman_LavaSurge";
        default:               return "Interface\\Icons\\INV_Misc_QuestionMark";
    }
}

std::string GetRoleForPlayer(Player* member)
{
    if (!member)
        return "DPS";

    if (member->HasTankSpec())
        return "TANK";
    if (member->HasHealSpec())
        return "HEALER";

    return "DPS";
}

// Read once per dungeon: the font is clicked on map threads.
DungeonUiInfo LoadDungeonUiInfo(uint32 mapId)
{
    static std::mutex cacheLock;
    static std::map<uint32, DungeonUiInfo> cache;

    std::lock_guard<std::mutex> lock(cacheLock);
    auto cached = cache.find(mapId);
    if (cached != cache.end())
        return cached->second;

    DungeonUiInfo info;

    if (QueryResult result = WorldDatabase.Query(
        "SELECT COALESCE(short_name, ''), COALESCE(icon_path, '') "
        "FROM dc_mplus_dungeons WHERE dungeon_id = {}",
        mapId))
    {
        Field* fields = result->Fetch();
        info.shortName = fields[0].Get<std::string>();
        info.iconPath = fields[1].Get<std::string>();
    }

    cache.emplace(mapId, info);
    return info;
}

uint32 CountReadyMembers(PendingKeystoneActivation const& pending)
{
    uint32 readyCount = 0;
    for (auto const& [_, state] : pending.memberStates)
        if (state == STATE_READY)
            ++readyCount;

    return readyCount;
}

std::vector<ReadyMemberInfo> BuildReadyMembers(Player* activator, Group* group,
    PendingKeystoneActivation const& pending)
{
    std::vector<ReadyMemberInfo> members;
    if (!activator)
        return members;

    if (!group)
    {
        ReadyMemberInfo info;
        info.name = activator->GetName();
        info.role = GetRoleForPlayer(activator);
        info.guid = activator->GetGUID().ToString();
        info.leader = true;

        if (auto itr = pending.memberStates.find(activator->GetGUID());
            itr != pending.memberStates.end())
        {
            info.ready = itr->second == STATE_READY;
            info.declined = itr->second == STATE_DECLINED;
        }

        members.push_back(std::move(info));
        return members;
    }

    members.reserve(pending.memberStates.size());

    for (GroupReference* ref = group->GetFirstMember(); ref != nullptr; ref = ref->next())
    {
        Player* member = ref->GetSource();
        if (!member)
            continue;

        ReadyMemberInfo info;
        info.name = member->GetName();
        if (member->GetSession() && member->GetSession()->IsBot())
            info.name = "BOT " + info.name;
        info.role = GetRoleForPlayer(member);
        info.guid = member->GetGUID().ToString();
        info.leader = group->IsLeader(member->GetGUID());

        if (auto itr = pending.memberStates.find(member->GetGUID());
            itr != pending.memberStates.end())
        {
            info.ready = itr->second == STATE_READY;
            info.declined = itr->second == STATE_DECLINED;
        }

        members.push_back(std::move(info));
    }

    return members;
}

std::string BuildAffixesJson(
    std::vector<MythicPlusRunManager::WeeklyAffixInfo> const& affixes)
{
    std::ostringstream stream;
    stream << "[";

    for (size_t index = 0; index < affixes.size(); ++index)
    {
        MythicPlusRunManager::WeeklyAffixInfo const& affix = affixes[index];
        if (index)
            stream << ",";

        stream << "{"
            << "\"id\":" << affix.affixId
            << ",\"name\":\"" << EscapeJson(affix.name) << "\""
            << ",\"description\":\"" << EscapeJson(affix.description)
            << "\""
            << ",\"icon\":\"" << EscapeJson(GetAffixIconTexture(affix.affixId))
            << "\""
            << "}";
    }

    stream << "]";
    return stream.str();
}

std::string BuildPartyMembersJson(std::vector<ReadyMemberInfo> const& members)
{
    std::ostringstream stream;
    stream << "[";

    for (size_t index = 0; index < members.size(); ++index)
    {
        ReadyMemberInfo const& member = members[index];
        if (index)
            stream << ",";

        stream << "{"
            << "\"name\":\"" << EscapeJson(member.name) << "\""
            << ",\"role\":\"" << EscapeJson(member.role) << "\""
            << ",\"guid\":\"" << EscapeJson(member.guid) << "\""
            << ",\"ready\":" << (member.ready ? "true" : "false")
            << ",\"declined\":" << (member.declined ? "true" : "false")
            << ",\"leader\":" << (member.leader ? "true" : "false")
            << "}";
    }

    stream << "]";
    return stream.str();
}

void SendReadyCheckPayload(Player* member, std::string const& dungeonName,
    uint32 mapId, DungeonUiInfo const& uiInfo, uint32 level, uint32 timeLimit,
    uint32 countdown, uint32 healthPct, uint32 damagePct,
    std::string const& affixesJson, std::string const& membersJson,
    uint32 readyCount, uint32 totalCount, bool allReady)
{
    if (!member)
        return;

    bool const isLeader = !member->GetGroup() ||
        member->GetGroup()->IsLeader(member->GetGUID());

    if (!IsAddonProtocolEnabled())
        return;

    DCAddon::JsonMessage json(DCAddon::Module::MYTHIC_PLUS,
        DCAddon::Opcode::MPlus::SMSG_KEYSTONE_ACTIVATE);
    json.Set("dungeonName", dungeonName);
    json.Set("mapId", static_cast<int32>(mapId));
    json.Set("level", static_cast<int32>(level));
    json.Set("timeLimit", static_cast<int32>(timeLimit));
    json.Set("countdown", static_cast<int32>(countdown));
    json.Set("healthPct", static_cast<int32>(healthPct));
    json.Set("damagePct", static_cast<int32>(damagePct));
    json.Set("readyCount", static_cast<int32>(readyCount));
    json.Set("totalCount", static_cast<int32>(totalCount));
    json.Set("isLeader", isLeader);
    json.Set("allReady", allReady);
    json.Set("affixes", affixesJson);
    json.Set("partyMembers", membersJson);
    if (!uiInfo.shortName.empty())
        json.Set("shortName", uiInfo.shortName);
    if (!uiInfo.iconPath.empty())
        json.Set("iconPath", uiInfo.iconPath);
    json.Send(member);
}

void SendReadyStatusUpdate(PendingKeystoneActivation const& pending,
    Player* actor, bool accepted)
{
    if (!actor)
        return;

    uint32 readyCount = CountReadyMembers(pending);
    uint32 totalCount = static_cast<uint32>(pending.memberStates.size());

    for (auto const& [memberGuid, _] : pending.memberStates)
    {
        if (Player* member = ObjectAccessor::FindConnectedPlayer(memberGuid))
        {

            if (!IsAddonProtocolEnabled())
                continue;

            DCAddon::JsonMessage json(DCAddon::Module::MYTHIC_PLUS,
                DCAddon::Opcode::MPlus::SMSG_KEYSTONE_STATUS);
            json.Set("playerGuid", actor->GetGUID().ToString());
            json.Set("playerName", actor->GetName());
            json.Set("state", static_cast<int32>(accepted ? 1 : 2));
            json.Set("ready", accepted);
            json.Set("declined", !accepted);
            json.Set("allReady", pending.allReady);
            json.Set("readyCount", static_cast<int32>(readyCount));
            json.Set("totalCount", static_cast<int32>(totalCount));
            json.Send(member);
        }
    }
}

void SendCountdownStarted(PendingKeystoneActivation const& pending,
    uint32 seconds)
{
    for (auto const& [memberGuid, _] : pending.memberStates)
    {
        if (Player* member = ObjectAccessor::FindConnectedPlayer(memberGuid))
        {

            if (!IsAddonProtocolEnabled())
                continue;

            DCAddon::JsonMessage(DCAddon::Module::MYTHIC_PLUS,
                DCAddon::Opcode::MPlus::SMSG_KEYSTONE_COUNTDOWN)
                .Set("seconds", static_cast<int32>(seconds))
                .Send(member);
        }
    }
}

void NotifyPendingCancellation(PendingKeystoneActivation const& pending,
    std::string const& reason)
{
    for (auto const& [memberGuid, _] : pending.memberStates)
    {
        if (Player* member = ObjectAccessor::FindConnectedPlayer(memberGuid))
        {

            if (IsAddonProtocolEnabled())
            {
                DCAddon::JsonMessage(DCAddon::Module::MYTHIC_PLUS,
                    DCAddon::Opcode::MPlus::SMSG_KEYSTONE_CANCEL)
                    .Set("reason", reason)
                    .Send(member);
            }

            ChatHandler(member->GetSession()).PSendSysMessage(
                "|cffff0000[Mythic+ Cancelled]|r {}", reason);
        }
    }
}

void CleanupExpiredPendingActivations()
{
    std::vector<std::pair<ObjectGuid, PendingKeystoneActivation>> expired;
    {
        std::lock_guard<std::mutex> lock(s_pendingActivationsLock);
        if (s_pendingActivations.empty())
            return;

        uint64 now = GameTime::GetGameTime().count();
        for (auto it = s_pendingActivations.begin(); it != s_pendingActivations.end();)
        {
            PendingKeystoneActivation const& pending = it->second;
            if (!pending.startTime || pending.countdownStartedMs || now < (pending.startTime + pending.timeout))
            {
                ++it;
                continue;
            }

            expired.emplace_back(it->first, std::move(it->second));
            it = s_pendingActivations.erase(it);
        }
    }

    for (auto const& [groupGuid, pending] : expired)
    {
        NotifyPendingCancellation(pending, "Keystone ready check timed out.");
        LOG_INFO("mythic.run", "Ready check timed out for group {}", groupGuid.ToString());
    }
}
}

class go_mythic_plus_font_of_power : public GameObjectScript
{
public:
    go_mythic_plus_font_of_power() : GameObjectScript("go_mythic_plus_font_of_power") { }

    static void CleanupExpiredActivations()
    {
        CleanupExpiredPendingActivations();
    }

    static void ProcessCountdowns()
    {
        // Taken out of the map under the lock so a concurrent re-open cannot be activated in its place.
        std::vector<PendingKeystoneActivation> readyToFinalize;
        {
            std::lock_guard<std::mutex> lock(s_pendingActivationsLock);
            if (s_pendingActivations.empty())
                return;

            uint64 nowMs = GameTime::GetGameTimeMS().count();
            for (auto it = s_pendingActivations.begin(); it != s_pendingActivations.end();)
            {
                PendingKeystoneActivation const& pending = it->second;
                uint64 durationMs = static_cast<uint64>(pending.countdown) * 1000;
                if (!pending.countdownStartedMs || pending.countdown == 0 ||
                    nowMs < pending.countdownStartedMs + durationMs)
                {
                    ++it;
                    continue;
                }

                readyToFinalize.push_back(std::move(it->second));
                it = s_pendingActivations.erase(it);
            }
        }

        for (PendingKeystoneActivation const& pending : readyToFinalize)
            ActivatePending(pending);
    }

    static void HandlePlayerCancellation(Player* player)
    {
        if (!player)
            return;

        Group* group = player->GetGroup();
        if (group)
        {
            if (group->IsLeader(player->GetGUID()) ||
                group->IsAssistant(player->GetGUID()))
            {
                CancelPendingActivation(group->GetGUID(), Acore::StringFormat(
                    "{} cancelled the keystone.", player->GetName()));
                return;
            }

            HandlePlayerResponse(player, false);
            return;
        }

        CancelPendingActivation(player->GetGUID(), Acore::StringFormat(
            "{} cancelled the keystone.", player->GetName()));
    }

    bool OnGossipHello(Player* player, GameObject* go) override
    {
        if (!player || !go)
            return false;

        CleanupExpiredPendingActivations();

        KeystoneDescriptor descriptor;
        std::string error;

        ClearGossipMenuFor(player);

        bool isGameMaster = player->IsGameMaster();

        bool canActivate = sMythicRuns->CanActivateKeystone(player, go,
            descriptor, error);

        bool canActivateForced = false;
        if (isGameMaster)
        {
            KeystoneDescriptor gmDescriptor;
            std::string gmError;
            canActivateForced = sMythicRuns->CanActivateKeystone(player, go,
                gmDescriptor, gmError,
                MythicPlusConstants::MIN_KEYSTONE_LEVEL);

            if (!canActivate && !canActivateForced)
                error = gmError;
        }

        if (!canActivate && !canActivateForced)
        {
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, Acore::StringFormat("|cffff0000{}|r", error), GOSSIP_SENDER_MAIN, ACTION_CLOSE);
            AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Close", GOSSIP_SENDER_MAIN, ACTION_CLOSE);
            SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, go->GetGUID());
            return true;
        }

        DungeonProfile* profile = go->GetMap() ? sMythicScaling->GetDungeonProfile(go->GetMap()->GetId()) : nullptr;
        std::string dungeonName = profile ? profile->name : "Unknown Dungeon";

        // Check if player is in a group
        Group* group = player->GetGroup();
        bool hasGroup = group && group->GetMembersCount() > 1;
        // The keystone holder counts as an initiator too. Otherwise the one
        // person carrying the group's only key is refused for not being leader,
        // while the leader is refused for not carrying a key.
        bool canLeadActivation = !hasGroup ||
            group->IsLeader(player->GetGUID()) ||
            group->IsAssistant(player->GetGUID()) ||
            (canActivate && descriptor.ownerGuid == player->GetGUID());

        // Default path: use the Mythic+ activation flow directly instead of
        // surfacing the legacy gossip menu. Keep the forced GM level gossip
        // only as a fallback when no real activation is available.
        if (canActivate && HasKeystoneReadyCheckUiTransport())
        {
            if (!canLeadActivation)
            {
                // Never leave the pedestal silent. Returning on a bare chat line
                // reads in game as "the Font of Power does nothing", so show the
                // state instead: which key is ready and who has to start it.
                std::string holder = "a group member";
                if (Player* owner = ObjectAccessor::FindPlayer(descriptor.ownerGuid))
                    holder = owner->GetName();

                AddGossipItemFor(player, GOSSIP_ICON_CHAT,
                    Acore::StringFormat("|cff00ff00Keystone ready:|r +{} {} (held by {})",
                        descriptor.level, dungeonName, holder),
                    GOSSIP_SENDER_MAIN, ACTION_CLOSE);
                AddGossipItemFor(player, GOSSIP_ICON_CHAT,
                    Acore::StringFormat(
                        "|cffff8000{}, an assistant, or the keystone holder must start it.|r",
                        group->GetLeaderName()),
                    GOSSIP_SENDER_MAIN, ACTION_CLOSE);
                AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Close",
                    GOSSIP_SENDER_MAIN, ACTION_CLOSE);
                SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, go->GetGUID());
                return true;
            }

            CloseGossipMenuFor(player);

            InitiateGroupReadyCheck(player, go);
            return true;
        }

        if (canActivate)
        {
            if (hasGroup)
            {
                if (canLeadActivation)
                {
                    AddGossipItemFor(player, GOSSIP_ICON_BATTLE,
                        Acore::StringFormat("|cff00ff00[Group Ready Check]|r +{} {}", descriptor.level, dungeonName),
                        GOSSIP_SENDER_MAIN, ACTION_START_READY);

                    // Also show instant start for the leader (bypasses ready check), but only
                    // with their own key: another member's key is spent only after its holder
                    // accepted the ready check.
                    if (group->IsLeader(player->GetGUID()) && descriptor.ownerGuid == player->GetGUID())
                    {
                        AddGossipItemFor(player, GOSSIP_ICON_BATTLE,
                            Acore::StringFormat("Start Immediately (No Ready Check): +{} {}", descriptor.level, dungeonName),
                            GOSSIP_SENDER_MAIN, ACTION_START_RUN);
                    }
                }
                else
                {
                    AddGossipItemFor(player, GOSSIP_ICON_CHAT,
                        "|cffff0000Only the group leader, an assistant, or the keystone holder can start the keystone.|r",
                        GOSSIP_SENDER_MAIN, ACTION_CLOSE);
                }
            }
            else
            {
                AddGossipItemFor(player, GOSSIP_ICON_BATTLE,
                    Acore::StringFormat("Open Keystone Activation: +{} {}", descriptor.level, dungeonName),
                    GOSSIP_SENDER_MAIN, ACTION_START_READY);
            }
        }

        if (isGameMaster && canActivateForced && !canActivate)
        {
            AddGossipItemFor(player, GOSSIP_ICON_CHAT,
                "|cffff00ffGM override active: forced key level, inventory key not consumed.|r",
                GOSSIP_SENDER_MAIN, ACTION_CLOSE);

            for (uint8 level = MythicPlusConstants::MIN_KEYSTONE_LEVEL;
                 level <= MythicPlusConstants::MAX_KEYSTONE_LEVEL;
                 ++level)
            {
                AddGossipItemFor(player, GOSSIP_ICON_BATTLE,
                    Acore::StringFormat("|cffff00ff[GM]|r Start {}",
                        MythicPlusConstants::GetKeystoneColoredName(level)),
                    GOSSIP_SENDER_MAIN,
                    ACTION_GM_LEVEL_BASE + level);
            }
        }

        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Cancel", GOSSIP_SENDER_MAIN, ACTION_CLOSE);

        SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, go->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, GameObject* go, uint32 sender, uint32 action) override
    {
        if (!player || !go || sender != GOSSIP_SENDER_MAIN)
            return false;

        CloseGossipMenuFor(player);

        if (action >= ACTION_GM_LEVEL_BASE)
        {
            if (!player->IsGameMaster())
                return true;

            uint8 level = static_cast<uint8>(action - ACTION_GM_LEVEL_BASE);
            constexpr uint8 MAX_FORCED_KEYSTONE_LEVEL = 30;

            if (level < MythicPlusConstants::MIN_KEYSTONE_LEVEL ||
                level > MAX_FORCED_KEYSTONE_LEVEL)
            {
                ChatHandler(player->GetSession()).PSendSysMessage(
                    "Invalid key level {}. Allowed range is {} to {}.",
                    static_cast<uint32>(level),
                    MythicPlusConstants::MIN_KEYSTONE_LEVEL,
                    MAX_FORCED_KEYSTONE_LEVEL);
                return true;
            }

            LOG_INFO("mythic.run", "GM {} selected forced keystone level +{} at Font of Power",
                     player->GetGUID().GetCounter(), uint32(level));
            ChatHandler(player->GetSession()).PSendSysMessage(
                "|cff66ccff[M+ Debug]|r GM forced key selected: +{} (inventory ignored)",
                uint32(level));

            sMythicRuns->TryActivateKeystone(player, go, level);
            return true;
        }

        if (action == ACTION_START_RUN)
        {
            // The menu offers this only to a leader holding the key, but the key may have
            // changed hands since it was built. Another member's key goes through the ready
            // check, which asks its holder first.
            KeystoneDescriptor descriptor;
            std::string error;
            if (!sMythicRuns->CanActivateKeystone(player, go, descriptor, error) ||
                descriptor.ownerGuid != player->GetGUID())
            {
                InitiateGroupReadyCheck(player, go);
                return true;
            }

            sMythicRuns->TryActivateKeystone(player, go);
            return true;
        }

        if (action == ACTION_START_READY)
        {
            InitiateGroupReadyCheck(player, go);
            return true;
        }

        // ACTION_CLOSE or unknown - just close
        return true;
    }

private:
    // Same font, key and group members.
    static bool IsSameReadyCheck(PendingKeystoneActivation const& running, PendingKeystoneActivation const& fresh)
    {
        return running.goGuid == fresh.goGuid && running.instanceId == fresh.instanceId &&
            running.keystone.level == fresh.keystone.level && running.keystone.ownerGuid == fresh.keystone.ownerGuid &&
            running.memberStates.size() == fresh.memberStates.size() &&
            std::equal(running.memberStates.begin(), running.memberStates.end(), fresh.memberStates.begin(),
                [](auto const& left, auto const& right) { return left.first == right.first; });
    }

    void InitiateGroupReadyCheck(Player* player, GameObject* go)
    {
        if (!player || !go)
            return;

        CleanupExpiredPendingActivations();

        Group* group = player->GetGroup();

        // Get keystone info first - the holder is allowed to start the run even
        // when they are neither leader nor assistant, and that needs the
        // descriptor, so the permission check cannot come before it.
        KeystoneDescriptor descriptor;
        std::string error;
        if (!sMythicRuns->CanActivateKeystone(player, go, descriptor, error))
        {
            ChatHandler(player->GetSession()).SendSysMessage(error.c_str());
            return;
        }

        if (group && !group->IsLeader(player->GetGUID()) &&
            !group->IsAssistant(player->GetGUID()) &&
            descriptor.ownerGuid != player->GetGUID())
        {
            ChatHandler(player->GetSession()).SendSysMessage(
                "Only the group leader, an assistant, or the keystone holder can start a ready check.");
            return;
        }

        DungeonProfile* profile = go->GetMap() ? sMythicScaling->GetDungeonProfile(go->GetMap()->GetId()) : nullptr;
        std::string dungeonName = profile ? profile->name : "Unknown Dungeon";

        // Build the pending activation locally, then publish it under the lock.
        ObjectGuid activationKey = GetPendingActivationKey(player);
        PendingKeystoneActivation pending;
        pending.goGuid = go->GetGUID();
        pending.playerGuid = player->GetGUID();
        pending.mapId = go->GetMapId();
        pending.instanceId = go->GetInstanceId();
        pending.keystone = descriptor;
        pending.startTime = GameTime::GetGameTime().count();
        pending.timeout = sConfigMgr->GetOption<uint32>("MythicPlus.ReadyCheckTimeout", 60);
        pending.allReady = false;
        pending.countdown = 0;
        pending.countdownStartedMs = 0;
        pending.memberStates.clear();

        // Initialize all member states to pending.
        if (!group)
        {
            pending.memberStates[player->GetGUID()] = STATE_PENDING;
        }
        else
        {
            for (GroupReference* ref = group->GetFirstMember(); ref != nullptr; ref = ref->next())
            {
                if (Player* member = ref->GetSource())
                {
                    // The activator stays PENDING like everyone else: clicking
                    // the pedestal only opens the keystone frame, it does not
                    // answer for them. They arm the run with the frame's
                    // Activate button, matching retail.
                    //
                    // Bots have no client to answer, so they are pre-marked
                    // ready; a bot-backfilled group otherwise timed out every
                    // time.
                    bool autoReady = member->GetSession()
                        && member->GetSession()->IsBot();
                    pending.memberStates[member->GetGUID()] =
                        autoReady ? STATE_READY : STATE_PENDING;
                }
            }
        }

        // A second click on the font shows the running check again. Starting over would drop the answers already
        // given, or a countdown that has begun.
        bool countdownRunning = false;
        {
            std::lock_guard<std::mutex> lock(s_pendingActivationsLock);
            auto running = s_pendingActivations.find(activationKey);
            if (running != s_pendingActivations.end() && IsSameReadyCheck(running->second, pending))
            {
                pending = running->second;
                countdownRunning = pending.countdownStartedMs != 0;
            }
            else
                s_pendingActivations[activationKey] = pending;
        }

        if (countdownRunning)
        {
            ChatHandler(player->GetSession()).SendSysMessage("The keystone is already being activated.");
            return;
        }

        if (HasKeystoneReadyCheckUiTransport())
            SendKeystoneReadyCheck(player, group, dungeonName, descriptor, pending);
        else
            SendKeystoneReadyCheckFallback(player, group, dungeonName,
                descriptor);

        if (group)
        {
            ChatHandler(player->GetSession()).PSendSysMessage(
                "Keystone activation opened for +{} {}. Confirm with Activate to start the run.",
                descriptor.level, dungeonName);
        }
        else
        {
            ChatHandler(player->GetSession()).PSendSysMessage(
                "Keystone activation opened for +{} {}.",
                descriptor.level, dungeonName);
        }

        // No all-ready shortcut here on purpose. The activator is PENDING until
        // they press Activate, so a bot-only group still waits for that one
        // click instead of starting the run straight off the pedestal.
    }

    void SendKeystoneReadyCheck(Player* activator, Group* group,
        std::string const& dungeonName, KeystoneDescriptor const& descriptor,
        PendingKeystoneActivation const& pending)
    {
        if (!activator)
            return;

        std::vector<ReadyMemberInfo> members = BuildReadyMembers(activator,
            group, pending);

        // Build affixes list from the same resolver the run manager uses.
        uint32 seasonId = descriptor.seasonId ? descriptor.seasonId : sMythicRuns->GetCurrentSeasonId();
        std::vector<MythicPlusRunManager::WeeklyAffixInfo> affixes;
        if (sConfigMgr->GetOption<bool>("MythicPlus.Affixes.Enabled", false))
        {
            // GetWeeklyAffixInfo is a cache-only read; warm it first or the
            // ready-check frame renders with an empty affix row on the first
            // activation of the week.
            sMythicRuns->WarmWeeklyAffixCache(seasonId);
            affixes = sMythicRuns->GetWeeklyAffixInfo(seasonId);
        }

        DungeonUiInfo uiInfo = LoadDungeonUiInfo(descriptor.mapId);
        uint32 countdownDuration = sConfigMgr->GetOption<uint32>("MythicPlus.CountdownDuration", 10);
        uint32 timeLimit = sMythicRuns->GetHudTimerDuration(descriptor.mapId, descriptor.level);

        float hpMult = 1.0f;
        float damageMult = 1.0f;
        sMythicScaling->CalculateMythicPlusMultipliers(descriptor.level, hpMult, damageMult);
        uint32 healthPct = static_cast<uint32>(std::max<int32>(0,
            static_cast<int32>(std::lround((hpMult - 1.0f) * 100.0f))));
        uint32 damagePct = static_cast<uint32>(std::max<int32>(0,
            static_cast<int32>(std::lround((damageMult - 1.0f) * 100.0f))));

        std::string membersJson = BuildPartyMembersJson(members);
        std::string affixesJson = BuildAffixesJson(affixes);
        uint32 readyCount = CountReadyMembers(pending);
        uint32 totalCount = static_cast<uint32>(pending.memberStates.size());

        if (!group)
        {
            SendReadyCheckPayload(activator, dungeonName, descriptor.mapId,
                uiInfo, descriptor.level, timeLimit, countdownDuration,
                healthPct, damagePct, affixesJson, membersJson,
                readyCount, totalCount, pending.allReady);
            return;
        }

        // Send to each group member
        for (GroupReference* ref = group->GetFirstMember(); ref != nullptr; ref = ref->next())
        {
            if (Player* member = ref->GetSource())
            {
                SendReadyCheckPayload(member, dungeonName, descriptor.mapId,
                    uiInfo, descriptor.level, timeLimit, countdownDuration,
                    healthPct, damagePct, affixesJson, membersJson,
                    readyCount, totalCount, pending.allReady);
            }
        }
    }

    void SendKeystoneReadyCheckFallback(Player* activator, Group* group,
        std::string const& dungeonName, KeystoneDescriptor const& descriptor)
    {
        if (!activator)
            return;

        if (!group)
        {
            ChatHandler(activator->GetSession()).PSendSysMessage(
                "|cff00ccff[Mythic+ Ready Check]|r +{} {} - Type '.mplusaccept' or '.mplusdecline' within 60 seconds.",
                descriptor.level, dungeonName);
            return;
        }

        // Fallback: Send chat message
        for (GroupReference* ref = group->GetFirstMember(); ref != nullptr; ref = ref->next())
        {
            if (Player* member = ref->GetSource())
            {
                ChatHandler(member->GetSession()).PSendSysMessage(
                    "|cff00ccff[Mythic+ Ready Check]|r +{} {} - Type '.mplusaccept' or '.mplusdecline' within 60 seconds.",
                    descriptor.level, dungeonName);
            }
        }
    }

public:
    // Static method to handle player response (called from elsewhere)
    static void HandlePlayerResponse(Player* player, bool accepted)
    {
        if (!player)
            return;

        CleanupExpiredPendingActivations();

        // Deliberately NOT MythicPlus.CountdownDuration. That one is the
        // in-dungeon countdown the run manager runs after activation; reusing it
        // here would make the group sit through two countdowns back to back.
        //
        // This is a separate, optional pre-activation beat that drives the
        // retail keystone-insertion animation in DC-MythicPlus. Default 0 keeps
        // the existing behaviour (activate the moment everyone is ready).
        uint8 countdown = static_cast<uint8>(std::min<uint32>(
            sConfigMgr->GetOption<uint32>("MythicPlus.ReadyCheckCountdown", 0), 255));

        ObjectGuid activationKey = GetPendingActivationKey(player);
        PendingKeystoneActivation snapshot;
        PendingKeystoneActivation after;
        ResponseResult result = ApplyResponse(activationKey, player->GetGUID(), accepted, countdown,
            snapshot, after);

        if (result == ResponseResult::NotFound)
        {
            ChatHandler(player->GetSession()).SendSysMessage(
                "No pending keystone activation was found.");
            return;
        }

        if (result == ResponseResult::NotMember)
        {
            ChatHandler(player->GetSession()).SendSysMessage(
                "You are not part of this ready check.");
            return;
        }

        // Notify group of state change
        SendReadyStatusUpdate(snapshot, player, accepted);

        if (result == ResponseResult::Declined)
        {
            // Someone declined - the activation was already removed under the lock.
            NotifyPendingCancellation(after, Acore::StringFormat(
                "{} declined the keystone.", player->GetName()));
            return;
        }

        if (result == ResponseResult::Recorded)
            return;

        snapshot.allReady = true;
        SendReadyStatusUpdate(snapshot, player, true);

        // Hand off to the countdown rather than activating immediately.
        // The countdown start once had no callers, so pending.countdown and
        // countdownStartedMs stayed 0 forever - which meant ProcessCountdowns
        // never fired and SMSG_KEYSTONE_COUNTDOWN (0x52) was never sent,
        // leaving the addon's OnCountdownStart handler permanently dead.
        //
        // A zero configured duration keeps the old instant behaviour.
        if (result == ResponseResult::CountdownStarted)
        {
            SendCountdownStarted(after, after.countdown);
            return;
        }

        ActivatePending(after);
    }

    static void CancelPendingActivation(ObjectGuid const& activationKey,
        std::string const& reason)
    {
        PendingKeystoneActivation removed;
        {
            std::lock_guard<std::mutex> lock(s_pendingActivationsLock);
            auto it = s_pendingActivations.find(activationKey);
            if (it == s_pendingActivations.end())
                return;

            removed = std::move(it->second);
            s_pendingActivations.erase(it);
        }

        NotifyPendingCancellation(removed, reason);
    }

private:
    enum class ResponseResult
    {
        NotFound,
        NotMember,
        Recorded,
        Declined,
        CountdownStarted,
        Finalize
    };

    // Records one answer under the lock. `snapshot` is the state right after the answer; `after` is the
    // removed entry (Declined/Finalize) or the entry once its countdown started (CountdownStarted).
    static ResponseResult ApplyResponse(ObjectGuid const& activationKey, ObjectGuid const& playerGuid,
        bool accepted, uint8 countdown, PendingKeystoneActivation& snapshot, PendingKeystoneActivation& after)
    {
        std::lock_guard<std::mutex> lock(s_pendingActivationsLock);
        auto it = s_pendingActivations.find(activationKey);
        if (it == s_pendingActivations.end())
            return ResponseResult::NotFound;

        PendingKeystoneActivation& pending = it->second;
        auto memberIt = pending.memberStates.find(playerGuid);
        if (memberIt == pending.memberStates.end())
            return ResponseResult::NotMember;

        memberIt->second = accepted ? STATE_READY : STATE_DECLINED;
        snapshot = pending;

        if (!accepted)
        {
            after = std::move(pending);
            s_pendingActivations.erase(it);
            return ResponseResult::Declined;
        }

        bool allReady = std::none_of(pending.memberStates.begin(), pending.memberStates.end(),
            [](auto const& entry) { return entry.second == STATE_PENDING; });
        if (!allReady)
            return ResponseResult::Recorded;

        pending.allReady = true;
        pending.countdown = countdown;
        if (countdown == 0)
        {
            after = std::move(pending);
            s_pendingActivations.erase(it);
            return ResponseResult::Finalize;
        }

        pending.countdownStartedMs = GameTime::GetGameTimeMS().count();
        pending.startTime = 0;
        after = pending;
        return ResponseResult::CountdownStarted;
    }

    // Runs on an entry already removed from s_pendingActivations, so no lock is held here.
    static void ActivatePending(PendingKeystoneActivation const& pending)
    {
        // Find the player and GO to activate
        Map* map = pending.mapId ? sMapMgr->FindMap(pending.mapId, pending.instanceId) : nullptr;
        Player* player = map ? ObjectAccessor::GetPlayer(map, pending.playerGuid) : nullptr;
        GameObject* go = map ? map->GetGameObject(pending.goGuid) : (player ? player->GetMap()->GetGameObject(pending.goGuid) : nullptr);

        if (player && go)
        {
            // The reserved key may belong to a group member rather than the
            // activator, and the locked-level path cannot rediscover that on its
            // own - hand the owner through so it is consumed from the right bags.
            if (pending.keystone.level >= MythicPlusConstants::MIN_KEYSTONE_LEVEL)
                sMythicRuns->TryActivateKeystone(player, go, 0, pending.keystone.level,
                    pending.keystone.ownerGuid);
            else
                sMythicRuns->TryActivateKeystone(player, go);
        }
        else
            NotifyPendingCancellation(pending, "The player who opened the keystone has left the dungeon.");
    }
};

using namespace Acore::ChatCommands;

namespace DCAddon::MythicPlus
{
void HandleKeystoneActivationResponse(Player* player, bool accepted)
{
    go_mythic_plus_font_of_power::HandlePlayerResponse(player, accepted);
}

void HandleKeystoneActivationCancel(Player* player)
{
    go_mythic_plus_font_of_power::HandlePlayerCancellation(player);
}
}

class mythic_plus_readycheck_commandscript : public CommandScript
{
public:
    mythic_plus_readycheck_commandscript() : CommandScript("mythic_plus_readycheck_commandscript") { }

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable commandTable =
        {
            { "mplusaccept", HandleMPlusAcceptCommand, SEC_PLAYER, Console::No },
            { "mplusdecline", HandleMPlusDeclineCommand, SEC_PLAYER, Console::No }
        };

        return commandTable;
    }

    static bool HandleMPlusAcceptCommand(ChatHandler* handler)
    {
        Player* player = handler ? handler->GetPlayer() : nullptr;
        if (!player)
            return false;

        go_mythic_plus_font_of_power::HandlePlayerResponse(player, true);
        return true;
    }

    static bool HandleMPlusDeclineCommand(ChatHandler* handler)
    {
        Player* player = handler ? handler->GetPlayer() : nullptr;
        if (!player)
            return false;

        go_mythic_plus_font_of_power::HandlePlayerResponse(player, false);
        return true;
    }
};

class mythic_plus_readycheck_worldscript : public WorldScript
{
public:
    mythic_plus_readycheck_worldscript() : WorldScript("mythic_plus_readycheck_worldscript") { }

    void OnUpdate(uint32 diff) override
    {
        DarkChaos::ScopedUpdateProfiler _prof("MythicPlusFontOfPower");
        _timeoutSweepTimer += diff;
        if (_timeoutSweepTimer < 1000)
            return;

        _timeoutSweepTimer = 0;
        go_mythic_plus_font_of_power::CleanupExpiredActivations();
        go_mythic_plus_font_of_power::ProcessCountdowns();
    }

private:
    uint32 _timeoutSweepTimer = 0;
};

void AddSC_go_mythic_plus_font_of_power()
{
    new go_mythic_plus_font_of_power();
    new mythic_plus_readycheck_commandscript();
    new mythic_plus_readycheck_worldscript();
}
