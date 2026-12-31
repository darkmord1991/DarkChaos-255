/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>
 * Copyright (C) 2025+ DarkChaos-255 Custom Scripts
 *
 * DarkChaos Phased Duels System
 * Creates isolated phases for dueling players with full HP/mana/cooldown reset.
 * Extended features: Arena zones, spectator support, duel stats tracking.
 */

#include "ScriptMgr.h"
#include "Player.h"
#include "Pet.h"
#include "Config.h"
#include "Chat.h"
#include "CombatManager.h"
#include "dc_phased_duels.h"
#include "GameTime.h"
#include "DatabaseEnv.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Map.h"
#include "MapLayerMgr.h"
#include "GameObject.h"
#include "DBCStores.h"
#include "PlayerMovementMgr.h"
#include "SpellHistory.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "Log.h"
#include "CommandScript.h"
#include "DC/Spectator/dc_spectator_core.h"
#include "DC/CrossSystem/CrossSystemCommon.h"
#include "DC/CrossSystem/PhaseLayers.h"
#include "DC/CrossSystem/QuestPhaseLayer.h"
#include "ObjectGuid.h"

#include <algorithm>
#include <unordered_map>
#include <unordered_set>
#include <mutex>
#include <optional>
#include <sstream>
#include <vector>

using namespace Acore::ChatCommands;

namespace DCPhasedDuels
{
    // ============================================================
    // Configuration
    // ============================================================
    struct PhasedDuelsConfig
    {
        bool enabled = true;
        bool announceOnLogin = true;
        bool resetHealthOnEnd = true;
        bool resetCooldownsOnEnd = true;
        bool restorePowerOnEnd = true;
        bool restorePetHealthOnEnd = true;
        bool excludeRogueWarriorPower = false;
        bool trackStatistics = true;
        bool allowInDungeons = false;
        uint32 arenaZoneId = 0;  // If set, duels only phase in this zone
        float phaseRadius = 100.0f;  // Radius to check for occupied phases
        uint32 maxPhaseId = 0x7FFFFFFF;  // Maximum phase ID to use

        void Load()
        {
            enabled = sConfigMgr->GetOption<bool>("PhasedDuels.Enable", true);
            announceOnLogin = sConfigMgr->GetOption<bool>("PhasedDuels.AnnounceOnLogin", true);
            resetHealthOnEnd = sConfigMgr->GetOption<bool>("PhasedDuels.ResetHealth", true);
            resetCooldownsOnEnd = sConfigMgr->GetOption<bool>("PhasedDuels.ResetCooldowns", true);
            restorePowerOnEnd = sConfigMgr->GetOption<bool>("PhasedDuels.RestorePower", true);
            restorePetHealthOnEnd = sConfigMgr->GetOption<bool>("PhasedDuels.RestorePetHealth", true);
            excludeRogueWarriorPower = sConfigMgr->GetOption<bool>("PhasedDuels.ExcludeRogueWarriorPower", false);
            trackStatistics = sConfigMgr->GetOption<bool>("PhasedDuels.TrackStatistics", true);
            allowInDungeons = sConfigMgr->GetOption<bool>("PhasedDuels.AllowInDungeons", false);
            arenaZoneId = sConfigMgr->GetOption<uint32>("PhasedDuels.ArenaZoneId", 0);
            phaseRadius = sConfigMgr->GetOption<float>("PhasedDuels.PhaseRadius", 100.0f);
            maxPhaseId = sConfigMgr->GetOption<uint32>("PhasedDuels.MaxPhaseId", 0x7FFFFFFF);
        }
    };

    static PhasedDuelsConfig sConfig;

    // ============================================================
    // Duel Statistics Tracking
    // ============================================================
    struct DuelStats
    {
        uint32 wins = 0;
        uint32 losses = 0;
        uint32 draws = 0;
        uint64 totalDamageDealt = 0;
        uint64 totalDamageTaken = 0;
        uint32 longestDuelSeconds = 0;
        uint32 shortestWinSeconds = UINT32_MAX;
        uint64 lastDuelTime = 0;
        ObjectGuid lastOpponent;
    };

    static std::unordered_map<ObjectGuid, DuelStats> sPlayerDuelStats;

    // ============================================================
    // Active Duel Tracking
    // ============================================================
    struct ActiveDuel
    {
        ObjectGuid player1;
        ObjectGuid player2;
        uint32 matchId = 0;                 // unique id handed to the spectator UI
        uint32 phaseId = 0;                 // the phase bit the duel runs in
        uint64 mapKey = 0;                  // map instance the bit is reserved on
        uint64 startTime = 0;
        uint32 player1DamageDealt = 0;
        uint32 player2DamageDealt = 0;
    };

    // Duel phases come from bits 1..29. Bit 0 is the normal world, bit 30 is used by the world
    // boss combat phase (and the dungeon-clear lab), bit 31 stays free as an isolation phase.
    constexpr uint32 DUEL_PHASE_FIRST_BIT = 1;
    constexpr uint32 DUEL_PHASE_LAST_BIT = 29;

    static std::unordered_map<ObjectGuid, ActiveDuel> sActiveDuels;
    // Phase bits held by running duels, per map instance: a phase only separates objects on the
    // same map, so every map instance has the whole pool to itself.
    static std::unordered_map<uint64, uint32> sUsedPhaseBitsByMap;
    // Bits that static content uses for objects NOT visible in phase 1, per map (creature and
    // gameobject spawns, plus the phase auras spell_area hands out in that map's areas). A duel
    // must never run in such a bit or the duelists would see, and fight, that content.
    static std::unordered_map<uint32, uint32> sContentPhaseBitsByMap;
    static uint32 sContentPhaseBitsAllMaps = 0;
    // Duelists whose duel actually started (countdown over), phased or not, with what the
    // end-of-duel restore needs to know about the start.
    struct DuelStartSnapshot
    {
        // Both duelists were out of combat at the start. Otherwise the restore never runs: a duel
        // accepted mid-fight (only the challenger must be out of combat) was a free full reset.
        bool eligible = false;
        // Spells already on cooldown at the start; the restore only clears cooldowns the duel started.
        std::unordered_set<uint32> cooldownsAtStart;
    };
    static std::unordered_map<ObjectGuid, DuelStartSnapshot> sStartedDuelists;
    static uint32 sNextMatchId = 0;

    struct DuelSpectatorState
    {
        ObjectGuid spectatorGuid;
        ObjectGuid targetGuid;
        uint32 watchedMatchId = 0;
        uint32 savedMapId = 0;
        Position savedPosition;
        bool wasSpectator = false;
        // Asked to stop while still on the way to the duel: done after the arrival.
        bool stopRequested = false;
        std::string stopReason;
    };

    static std::unordered_map<ObjectGuid, DuelSpectatorState> sDuelSpectators;
    static std::mutex sDuelMutex;  // Thread safety for static containers

    // ============================================================
    // Helper Functions
    // ============================================================

    uint64 MakeMapKey(Map const* map)
    {
        return (uint64(map->GetId()) << 32) | map->GetInstanceId();
    }

    // Scans the loaded spawns and spell_area once (startup, .duel reload).
    void BuildContentPhaseBits()
    {
        std::unordered_map<uint32, uint32> bitsByMap;
        uint32 bitsAllMaps = 0;

        for (auto const& creatureItr : sObjectMgr->GetAllCreatureData())
            if (!(creatureItr.second.phaseMask & PHASEMASK_NORMAL))
                bitsByMap[creatureItr.second.mapid] |= creatureItr.second.phaseMask;

        for (auto const& goItr : sObjectMgr->GetAllGOData())
            if (!(goItr.second.phaseMask & PHASEMASK_NORMAL))
                bitsByMap[goItr.second.mapid] |= goItr.second.phaseMask;

        // spell_area phase auras: the bits a player picks up in those areas
        for (uint32 spellId = 0; spellId < sSpellMgr->GetSpellInfoStoreSize(); ++spellId)
        {
            SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
            if (!spellInfo || !spellInfo->HasAura(SPELL_AURA_PHASE))
                continue;

            uint32 auraBits = 0;
            for (SpellEffectInfo const& effect : spellInfo->GetEffects())
                if (effect.ApplyAuraName == SPELL_AURA_PHASE)
                    auraBits |= uint32(effect.MiscValue);

            auraBits &= ~uint32(PHASEMASK_NORMAL);
            if (!auraBits)
                continue;

            SpellAreaMapBounds const bounds = sSpellMgr->GetSpellAreaMapBounds(spellId);
            for (SpellAreaMap::const_iterator itr = bounds.first; itr != bounds.second; ++itr)
            {
                // No area (applies anywhere) or an area the DBC does not know: block it everywhere
                uint32 const areaId = itr->second.areaId;
                AreaTableEntry const* area = areaId ? sAreaTableStore.LookupEntry(areaId) : nullptr;
                if (area)
                    bitsByMap[area->mapid] |= auraBits;
                else
                    bitsAllMaps |= auraBits;
            }
        }

        std::lock_guard<std::mutex> lock(sDuelMutex);
        sContentPhaseBitsByMap = std::move(bitsByMap);
        sContentPhaseBitsAllMaps = bitsAllMaps;
    }

    uint32 FindFreePhase(Player* centerPlayer, GameObject* duelFlag)
    {
        if (!centerPlayer || !duelFlag)
            return 0;

        Map* map = centerPlayer->GetMap();
        if (!map)
            return 0;

        // Bits a duel phase must not take here: the normal world, content hidden from phase 1 on
        // this map, phases other systems put on players around the flag (or anywhere on the map, for
        // quest phasing), and duels already running on this map instance.
        uint32 blockedPhases = PHASEMASK_NORMAL | DarkChaos::PhaseLayers::ReservedBitsOnMap(map->GetId())
            | DarkChaos::QuestPhase::BitsOnMap(map->GetId());

        std::list<Player*> nearbyPlayers;
        Acore::AnyPlayerInObjectRangeCheck checker(duelFlag, sConfig.phaseRadius);
        Acore::PlayerListSearcher<Acore::AnyPlayerInObjectRangeCheck> searcher(duelFlag, nearbyPlayers, checker);
        Cell::VisitObjects(duelFlag, searcher, sConfig.phaseRadius);

        for (Player* p : nearbyPlayers)
        {
            if (p && !p->IsGameMaster())
                blockedPhases |= p->GetPhaseMask();
        }

        {
            std::lock_guard<std::mutex> lock(sDuelMutex);
            blockedPhases |= sContentPhaseBitsAllMaps;

            auto const content = sContentPhaseBitsByMap.find(map->GetId());
            if (content != sContentPhaseBitsByMap.end())
                blockedPhases |= content->second;

            auto const used = sUsedPhaseBitsByMap.find(MakeMapKey(map));
            if (used != sUsedPhaseBitsByMap.end())
                blockedPhases |= used->second;
        }

        for (uint32 bit = DUEL_PHASE_FIRST_BIT; bit <= DUEL_PHASE_LAST_BIT; ++bit)
        {
            uint32 const phase = 1u << bit;
            if (phase > sConfig.maxPhaseId)
                break;

            if (!(blockedPhases & phase))
                return phase;
        }

        return 0;
    }

    void RecordDuelStart(Player* p1, Player* p2, uint32 phaseId)
    {
        if (!p1 || !p2)
            return;

        ActiveDuel duel;
        duel.player1 = p1->GetGUID();
        duel.player2 = p2->GetGUID();
        duel.phaseId = phaseId;
        duel.mapKey = MakeMapKey(p1->GetMap());
        duel.startTime = GameTime::GetGameTime().count();

        {
            std::lock_guard<std::mutex> lock(sDuelMutex);
            duel.matchId = ++sNextMatchId;
            if (!duel.matchId) // wrapped; 0 means "no match" to the spectator UI
                duel.matchId = ++sNextMatchId;

            sActiveDuels[p1->GetGUID()] = duel;
            sActiveDuels[p2->GetGUID()] = duel;
            sUsedPhaseBitsByMap[duel.mapKey] |= phaseId;
        }

        LOG_DEBUG("scripts.dc", "PhasedDuels: Started duel between {} and {} in phase {}",
                  p1->GetName(), p2->GetName(), phaseId);
    }

    // Caller holds sDuelMutex.
    void ReleaseDuelPhaseLocked(ActiveDuel const& duel)
    {
        auto it = sUsedPhaseBitsByMap.find(duel.mapKey);
        if (it == sUsedPhaseBitsByMap.end())
            return;

        it->second &= ~duel.phaseId;
        if (!it->second)
            sUsedPhaseBitsByMap.erase(it);
    }

    // Removes the duel of either player from tracking and frees its phase bit.
    std::optional<ActiveDuel> TakeActiveDuel(ObjectGuid const& guid1, ObjectGuid const& guid2)
    {
        std::lock_guard<std::mutex> lock(sDuelMutex);

        auto it = sActiveDuels.find(guid1);
        if (it == sActiveDuels.end())
            it = sActiveDuels.find(guid2);

        if (it == sActiveDuels.end())
            return std::nullopt;

        ActiveDuel const duel = it->second;
        sActiveDuels.erase(duel.player1);
        sActiveDuels.erase(duel.player2);
        ReleaseDuelPhaseLocked(duel);
        return duel;
    }

    // Takes the duel's phase layer off a duelist: what the player's phase auras and other systems'
    // layers make comes back, including anything that changed during the duel
    void RestoreDuelistPhase(Player* player, ActiveDuel const& /*duel*/)
    {
        if (player)
            player->ClearPhaseLayer(DarkChaos::PhaseLayers::PhasedDuel);
    }

    std::optional<ActiveDuel> GetActiveDuelCopy(ObjectGuid targetGuid, uint32 matchId)
    {
        std::lock_guard<std::mutex> lock(sDuelMutex);

        if (!targetGuid.IsEmpty())
        {
            auto const it = sActiveDuels.find(targetGuid);
            if (it != sActiveDuels.end())
                return it->second;
        }

        if (matchId == 0)
            return std::nullopt;

        for (auto const& [guid, duel] : sActiveDuels)
        {
            (void)guid;
            if (duel.matchId == matchId)
                return duel;
        }

        return std::nullopt;
    }

    void RestoreSpectatorState(Player* spectator,
        DuelSpectatorState const& state)
    {
        if (!spectator)
            return;

        if (!state.wasSpectator)
            DCSpectator::ReleaseSpectatorFlag(spectator);

        spectator->ClearPhaseLayer(DarkChaos::PhaseLayers::PhasedDuelSpectator);
        spectator->GetMovementMgr().TeleportTo(state.savedMapId,
            state.savedPosition.GetPositionX(),
            state.savedPosition.GetPositionY(),
            state.savedPosition.GetPositionZ(),
            state.savedPosition.GetOrientation());
    }

    void StopSpectatorsForMatch(uint32 matchId, std::string const& reason)
    {
        std::vector<ObjectGuid> spectators;

        {
            std::lock_guard<std::mutex> lock(sDuelMutex);
            for (auto const& [guid, state] : sDuelSpectators)
            {
                if (state.watchedMatchId == matchId)
                    spectators.push_back(guid);
            }
        }

        for (ObjectGuid const& spectatorGuid : spectators)
        {
            if (Player* spectator = ObjectAccessor::FindConnectedPlayer(
                    spectatorGuid))
            {
                StopSpectating(spectator, reason);
            }
            else
            {
                std::lock_guard<std::mutex> lock(sDuelMutex);
                sDuelSpectators.erase(spectatorGuid);
            }
        }
    }

    // Logout runs the logout hook before the duel is completed, so the duel is untracked here and
    // the opponent, who stays online, gets their phase back now.
    void CleanupActiveDuelForPlayer(Player* player)
    {
        if (!player)
            return;

        {
            std::lock_guard<std::mutex> lock(sDuelMutex);
            sStartedDuelists.erase(player->GetGUID());
        }

        std::optional<ActiveDuel> duel = TakeActiveDuel(player->GetGUID(), ObjectGuid::Empty);
        if (!duel)
            return;

        ObjectGuid const otherPlayerGuid = duel->player1 == player->GetGUID() ? duel->player2 : duel->player1;
        if (Player* otherPlayer = ObjectAccessor::FindConnectedPlayer(otherPlayerGuid))
            RestoreDuelistPhase(otherPlayer, *duel);

        StopSpectatorsForMatch(duel->matchId, "The duel ended unexpectedly.");
    }

    // Adds damage one duelist did to the other onto both tracked copies of the duel (each duelist
    // is a key of sActiveDuels). Caller holds sDuelMutex.
    void AddDuelDamageLocked(ObjectGuid const& attackerGuid, ObjectGuid const& victimGuid, uint32 damage)
    {
        for (ObjectGuid const& key : { attackerGuid, victimGuid })
        {
            auto const it = sActiveDuels.find(key);
            if (it == sActiveDuels.end())
                continue;

            ActiveDuel& duel = it->second;
            uint32* dealt = nullptr;
            if (duel.player1 == attackerGuid && duel.player2 == victimGuid)
                dealt = &duel.player1DamageDealt;
            else if (duel.player2 == attackerGuid && duel.player1 == victimGuid)
                dealt = &duel.player2DamageDealt;

            if (!dealt)
                continue;

            // Saturate rather than wrap on very long duels at high levels
            *dealt = damage > UINT32_MAX - *dealt ? UINT32_MAX : *dealt + damage;
        }
    }

    // One duelist's share of a finished duel. Wins, losses, draws and damage are added onto the
    // stored totals.
    struct DuelResult
    {
        uint32 wins = 0;
        uint32 losses = 0;
        uint32 draws = 0;
        uint64 damageDealt = 0;
        uint64 damageTaken = 0;
        uint32 winSeconds = UINT32_MAX;  // the duel's length if it was a win; UINT32_MAX keeps the record
    };

    // Caller holds sDuelMutex.
    void ApplyDuelResultLocked(DuelStats& stats, DuelResult const& result, uint32 durationSeconds,
        uint64 now, ObjectGuid const& opponent)
    {
        stats.wins += result.wins;
        stats.losses += result.losses;
        stats.draws += result.draws;
        stats.totalDamageDealt += result.damageDealt;
        stats.totalDamageTaken += result.damageTaken;
        stats.longestDuelSeconds = std::max(stats.longestDuelSeconds, durationSeconds);
        stats.shortestWinSeconds = std::min(stats.shortestWinSeconds, result.winSeconds);
        stats.lastDuelTime = now;
        stats.lastOpponent = opponent;
    }

    void AppendDuelResult(CharacterDatabaseTransaction& trans, ObjectGuid const& player,
        ObjectGuid const& opponent, DuelResult const& result, uint32 durationSeconds, uint64 now)
    {
        CharacterDatabasePreparedStatement* stmt =
            CharacterDatabase.GetPreparedStatement(CHAR_INS_DC_DUEL_STATISTICS_RESULT);
        stmt->SetData(0, player.GetCounter());
        stmt->SetData(1, result.wins);
        stmt->SetData(2, result.losses);
        stmt->SetData(3, result.draws);
        stmt->SetData(4, result.damageDealt);
        stmt->SetData(5, result.damageTaken);
        stmt->SetData(6, durationSeconds);
        stmt->SetData(7, result.winSeconds);
        stmt->SetData(8, now);
        stmt->SetData(9, opponent.GetCounter());
        trans->Append(stmt);
    }

    void RecordDuelEnd(Player* winner, Player* loser, DuelCompleteType type, ActiveDuel const& duel)
    {
        if (!winner || !loser)
            return;

        uint64 now = GameTime::GetGameTime().count();
        uint32 durationSeconds = now > duel.startTime ? static_cast<uint32>(now - duel.startTime) : 0;

        StopSpectatorsForMatch(duel.matchId, "The duel has ended.");

        if (sConfig.trackStatistics)
        {
            ObjectGuid const winnerGuid = winner->GetGUID();
            ObjectGuid const loserGuid = loser->GetGUID();
            bool const winnerIsPlayer1 = duel.player1 == winnerGuid;
            uint64 const winnerDealt = winnerIsPlayer1 ? duel.player1DamageDealt : duel.player2DamageDealt;
            uint64 const loserDealt = winnerIsPlayer1 ? duel.player2DamageDealt : duel.player1DamageDealt;

            DuelResult winnerResult;
            winnerResult.damageDealt = winnerDealt;
            winnerResult.damageTaken = loserDealt;

            DuelResult loserResult;
            loserResult.damageDealt = loserDealt;
            loserResult.damageTaken = winnerDealt;

            // DUEL_INTERRUPTED means a duelist died to something other than the opponent (a fall,
            // the environment, a third party). The client is told nobody won, so both get a draw.
            if (type == DUEL_INTERRUPTED)
            {
                winnerResult.draws = 1;
                loserResult.draws = 1;
            }
            else
            {
                winnerResult.wins = 1;
                loserResult.losses = 1;
                // A win by fleeing is not a fight, so only a real win sets the fastest-win record
                if (type == DUEL_WON)
                    winnerResult.winSeconds = durationSeconds;
            }

            {
                std::lock_guard<std::mutex> lock(sDuelMutex);
                ApplyDuelResultLocked(sPlayerDuelStats[winnerGuid], winnerResult, durationSeconds, now, loserGuid);
                ApplyDuelResultLocked(sPlayerDuelStats[loserGuid], loserResult, durationSeconds, now, winnerGuid);
            }

            // Both rows in one transaction, as increments: the loser's row is written too, and a
            // cache that missed the login load or was erased at logout cannot overwrite the totals.
            CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
            AppendDuelResult(trans, winnerGuid, loserGuid, winnerResult, durationSeconds, now);
            AppendDuelResult(trans, loserGuid, winnerGuid, loserResult, durationSeconds, now);
            CharacterDatabase.CommitTransaction(trans);
        }

        LOG_DEBUG("scripts.dc", "PhasedDuels: Ended duel between {} and {} (winner: {}, type: {}, duration: {}s)",
            winner->GetName(), loser->GetName(), winner->GetName(), uint32(type), durationSeconds);
    }

    std::string EscapeJson(std::string const& value)
    {
        return DarkChaos::CrossSystem::Utils::EscapeJson(value);
    }

    std::string BuildActiveDuelListJson()
    {
        std::vector<ActiveDuel> activeDuels;
        std::unordered_set<uint32> seenMatches;

        {
            std::lock_guard<std::mutex> lock(sDuelMutex);
            for (auto const& [guid, duel] : sActiveDuels)
            {
                (void)guid;
                if (!seenMatches.insert(duel.matchId).second)
                    continue;

                activeDuels.push_back(duel);
            }
        }

        std::ostringstream json;
        json << "[";
        bool first = true;

        for (ActiveDuel const& duel : activeDuels)
        {
            Player* player1 = ObjectAccessor::FindConnectedPlayer(duel.player1);
            Player* player2 = ObjectAccessor::FindConnectedPlayer(duel.player2);
            if (!player1 || !player2)
                continue;

            uint32 durationSeconds = 0;
            uint64 now = GameTime::GetGameTime().count();
            if (now > duel.startTime)
                durationSeconds = static_cast<uint32>(now - duel.startTime);

            if (!first)
                json << ",";
            first = false;

            // Phase bits repeat across maps now, so the UI identifies a duel by its match id
            json << "{"
                 << "\"matchId\":" << duel.matchId << ","
                 << "\"phaseId\":" << duel.phaseId << ","
                 << "\"duration\":" << durationSeconds << ","
                 << "\"player1Guid\":" << player1->GetGUID().GetCounter() << ","
                 << "\"player1Name\":\"" << EscapeJson(player1->GetName()) << "\","
                 << "\"player1Class\":" << uint32(player1->getClass()) << ","
                 << "\"player1Level\":" << uint32(player1->GetLevel()) << ","
                 << "\"player1Damage\":" << duel.player1DamageDealt << ","
                 << "\"player2Guid\":" << player2->GetGUID().GetCounter() << ","
                 << "\"player2Name\":\"" << EscapeJson(player2->GetName()) << "\","
                 << "\"player2Class\":" << uint32(player2->getClass()) << ","
                 << "\"player2Level\":" << uint32(player2->GetLevel()) << ","
                 << "\"player2Damage\":" << duel.player2DamageDealt
                 << "}";
        }

        json << "]";
        return json.str();
    }

    bool IsSpectating(Player* spectator)
    {
        if (!spectator)
            return false;

        std::lock_guard<std::mutex> lock(sDuelMutex);
        return sDuelSpectators.find(spectator->GetGUID()) !=
            sDuelSpectators.end();
    }

    bool StartSpectating(Player* spectator, uint32 matchId,
        ObjectGuid targetGuid, std::string& error, std::string& opponentName,
        uint32& phaseId)
    {
        if (!spectator)
        {
            error = "Invalid spectator.";
            return false;
        }

        if (!sConfig.enabled)
        {
            error = "Phased duels are disabled.";
            return false;
        }

        if (IsSpectating(spectator))
        {
            error = "You are already spectating a duel.";
            return false;
        }

        if (spectator->GetMovementMgr().IsBeingTeleported() || !spectator->IsInWorld())
        {
            error = "You cannot spectate while being teleported.";
            return false;
        }

        if (spectator->FindMap() && spectator->FindMap()->Instanceable())
        {
            error = "You cannot spectate while inside an instance.";
            return false;
        }

        if (spectator->GetVehicle() || spectator->IsInCombat() || spectator->IsInFlight() ||
            spectator->InBattlegroundQueue() || !spectator->IsAlive())
        {
            error = "You cannot spectate from your current state.";
            return false;
        }

        // The spectator flag's attack check covers the player, not their pet.
        if (!spectator->m_Controlled.empty())
        {
            error = "Dismiss your pet before spectating.";
            return false;
        }

        std::optional<ActiveDuel> duel = GetActiveDuelCopy(targetGuid, matchId);
        if (!duel)
        {
            error = "That duel is no longer active.";
            return false;
        }

        Player* watchedPlayer = nullptr;
        Player* otherPlayer = nullptr;

        if (!targetGuid.IsEmpty() && duel->player2 == targetGuid)
        {
            watchedPlayer = ObjectAccessor::FindConnectedPlayer(duel->player2);
            otherPlayer = ObjectAccessor::FindConnectedPlayer(duel->player1);
        }
        else
        {
            watchedPlayer = ObjectAccessor::FindConnectedPlayer(duel->player1);
            otherPlayer = ObjectAccessor::FindConnectedPlayer(duel->player2);
        }

        if (!watchedPlayer || !otherPlayer || !watchedPlayer->IsInWorld() ||
            !otherPlayer->IsInWorld())
        {
            error = "That duel is no longer available.";
            return false;
        }

        // A spectator does not change the layer, but one who comes from another map arrives in the right one.
        if (spectator->GetMapId() != watchedPlayer->GetMapId())
            sMapLayerMgr->Follow(spectator, watchedPlayer);
        else if (!spectator->IsInMap(watchedPlayer))
        {
            error = "That duel is on another layer of the map.";
            return false;
        }

        DuelSpectatorState state;
        state.spectatorGuid = spectator->GetGUID();
        state.targetGuid = watchedPlayer->GetGUID();
        state.watchedMatchId = duel->matchId;
        state.savedMapId = spectator->GetMapId();
        state.savedPosition = Position(spectator->GetPositionX(),
            spectator->GetPositionY(), spectator->GetPositionZ(),
            spectator->GetOrientation());
        state.wasSpectator = spectator->IsSpectator();

        {
            std::lock_guard<std::mutex> lock(sDuelMutex);
            sDuelSpectators[spectator->GetGUID()] = state;
        }

        spectator->SetPhaseLayer(DarkChaos::PhaseLayers::PhasedDuelSpectator, duel->phaseId, true);
        if (!spectator->GetMovementMgr().TeleportTo(watchedPlayer->GetMapId(),
                watchedPlayer->GetPositionX(), watchedPlayer->GetPositionY(),
                watchedPlayer->GetPositionZ() + 0.25f,
                watchedPlayer->GetOrientation()))
        {
            {
                std::lock_guard<std::mutex> lock(sDuelMutex);
                sDuelSpectators.erase(spectator->GetGUID());
            }

            spectator->ClearPhaseLayer(DarkChaos::PhaseLayers::PhasedDuelSpectator);
            error = "Could not teleport you to the duel.";
            return false;
        }

        // Only after the teleport was accepted: TeleportTo refuses to port a
        // flagged player into an instanceable map (duels there are allowed
        // with PhasedDuels.AllowInDungeons).
        if (!state.wasSpectator)
            DCSpectator::HoldSpectatorFlag(spectator);

        opponentName = otherPlayer->GetName();
        // The id the spectator UI knows this duel by. It used to be the phase bit, which is no
        // longer unique now that every map has its own pool, so it is the match id.
        phaseId = duel->matchId;

        DCSpectator::NotifySessionStarted(spectator,
            DCSpectator::SystemId::Duel, duel->matchId, "Now spectating the duel.");
        return true;
    }

    bool StopSpectating(Player* spectator, std::string const& reason)
    {
        if (!spectator)
            return false;

        DuelSpectatorState state;

        {
            std::lock_guard<std::mutex> lock(sDuelMutex);
            auto const it = sDuelSpectators.find(spectator->GetGUID());
            if (it == sDuelSpectators.end())
                return false;

            // On the loading screen GetMapId() still is the map the spectator came from. The way back
            // would then be taken as a move on that same map, which cancels the running teleport and
            // leaves the client without a map. A logout never gets here in transit.
            if (spectator->GetMovementMgr().IsBeingTeleportedFar())
            {
                it->second.stopRequested = true;
                it->second.stopReason = reason;
                return true;
            }

            state = it->second;
            sDuelSpectators.erase(it);
        }

        RestoreSpectatorState(spectator, state);

        if (!reason.empty() && spectator->GetSession())
        {
            ChatHandler(spectator->GetSession()).PSendSysMessage(
                "|cffffd700[Phased Duels]|r {}", reason);
        }

        DCSpectator::NotifySessionEnded(spectator, DCSpectator::SystemId::Duel,
            reason.empty() ? std::string("Stopped spectating.") : reason);
        return true;
    }

    // World thread: ends the sessions StopSpectating had to leave open during a teleport.
    void ProcessDeferredSpectatorStops()
    {
        std::vector<std::pair<ObjectGuid, std::string>> stops;
        {
            std::lock_guard<std::mutex> lock(sDuelMutex);
            for (auto const& [guid, state] : sDuelSpectators)
                if (state.stopRequested)
                    stops.emplace_back(guid, state.stopReason);
        }

        for (auto const& [guid, reason] : stops)
        {
            Player* spectator = ObjectAccessor::FindConnectedPlayer(guid);
            if (!spectator)
            {
                std::lock_guard<std::mutex> lock(sDuelMutex);
                sDuelSpectators.erase(guid);
                continue;
            }

            if (!spectator->GetMovementMgr().IsBeingTeleportedFar() && spectator->IsInWorld())
                StopSpectating(spectator, reason);
        }
    }

    DuelStartSnapshot MakeDuelStartSnapshot(Player* player, bool eligible)
    {
        DuelStartSnapshot snapshot;
        snapshot.eligible = eligible;
        for (auto const& [key, cooldown] : player->GetSpellHistory()->GetSpellCooldowns())
        {
            (void)cooldown;
            snapshot.cooldownsAtStart.insert(key.SpellId);
        }
        return snapshot;
    }

    // True while the player fights anything besides the duel opponent and their pets.
    bool HasCombatOutsideDuel(Player* player, Player* opponent)
    {
        CombatManager const& combat = player->GetCombatManager();
        if (combat.HasPvECombat())
            return true;

        for (auto const& [guid, ref] : combat.GetPvPCombatRefs())
        {
            (void)guid;
            Unit* other = ref ? ref->GetOther(player) : nullptr;
            if (!other)
                continue;

            Unit* owner = other->GetCharmerOrOwnerOrSelf();
            if (owner != opponent && owner != player)
                return true;
        }

        return false;
    }

    void RestorePlayerState(Player* player, Player* opponent, std::optional<DuelStartSnapshot> const& snapshot)
    {
        if (!player || !snapshot || !snapshot->eligible)
            return;

        // Fighting a creature or a third player now (the duel's own combat is still up here):
        // no reset, or a duel next to a boss or an enemy is a free mid-fight refill.
        if (HasCombatOutsideDuel(player, opponent))
            return;

        if (sConfig.resetHealthOnEnd)
            player->SetHealth(player->GetMaxHealth());

        if (sConfig.restorePowerOnEnd)
        {
            bool shouldRestore = true;
            if (sConfig.excludeRogueWarriorPower)
            {
                if (player->getClass() == CLASS_ROGUE || player->getClass() == CLASS_WARRIOR)
                    shouldRestore = false;
            }

            if (shouldRestore)
                player->SetPower(player->getPowerType(), player->GetMaxPower(player->getPowerType()));
        }

        if (sConfig.resetCooldownsOnEnd)
        {
            // Arena rule (Player::RemoveArenaSpellCooldowns): only combat cooldowns under 10 minutes, never item
            // or tradeskill ones, or a duel + /yield repeats transmutes, cloth crafts and item cooldowns.
            // Cooldowns on hold start when their aura or summon ends. Script cooldowns carry no DBC or item
            // durations, so like the arena rule they are judged by the time left.
            uint32 constexpr maxResetMs = 10 * MINUTE * IN_MILLISECONDS;
            SpellHistory::Clock::time_point const longCooldownEnd =
                GameTime::GetSystemTime() + std::chrono::milliseconds(maxResetMs);
            std::vector<uint32> startedDuringDuel;
            for (auto const& [key, cooldown] : player->GetSpellHistory()->GetSpellCooldowns())
            {
                uint32 const spellId = key.SpellId;
                if (snapshot->cooldownsAtStart.count(spellId) || key.ItemId || cooldown.ItemId || cooldown.OnHold
                    || cooldown.CooldownEnd >= longCooldownEnd)
                    continue;

                SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(spellId);
                if (!spellInfo || spellInfo->HasAttribute(SPELL_ATTR0_IS_TRADESKILL) || spellInfo->IsProfession()
                    || spellInfo->RecoveryTime >= maxResetMs || spellInfo->CategoryRecoveryTime >= maxResetMs)
                    continue;

                startedDuringDuel.push_back(spellId);
            }

            for (uint32 spellId : startedDuringDuel)
                player->GetSpellHistory()->ResetCooldown(spellId, true);
        }

        if (sConfig.restorePetHealthOnEnd)
        {
            if (Pet* pet = player->GetPet())
            {
                if (!pet->IsAlive())
                    pet->setDeathState(DeathState::Alive);

                pet->SetHealth(pet->GetMaxHealth());

                if (player->getClass() == CLASS_HUNTER)
                    pet->SetPower(POWER_HAPPINESS, pet->GetMaxPower(POWER_HAPPINESS));
            }
        }
    }

    // ============================================================
    // Unified Spectator Core Integration
    // ============================================================

    bool BuildSpectatorLiveSnapshot(Player* spectator,
        DCAddon::JsonValue& payload)
    {
        uint32 matchId = 0;
        uint32 spectatorCount = 0;

        {
            std::lock_guard<std::mutex> lock(sDuelMutex);
            auto const it = sDuelSpectators.find(spectator->GetGUID());
            if (it == sDuelSpectators.end())
                return false;

            matchId = it->second.watchedMatchId;
            for (auto const& [guid, state] : sDuelSpectators)
            {
                (void)guid;
                if (state.watchedMatchId == matchId)
                    ++spectatorCount;
            }
        }

        std::optional<ActiveDuel> duel =
            GetActiveDuelCopy(ObjectGuid::Empty, matchId);
        if (!duel)
            return false;

        Player* player1 = ObjectAccessor::FindConnectedPlayer(duel->player1);
        Player* player2 = ObjectAccessor::FindConnectedPlayer(duel->player2);
        if (!player1 || !player2)
            return false;

        uint32 durationSeconds = 0;
        uint64 const now = GameTime::GetGameTime().count();
        if (now > duel->startTime)
            durationSeconds = static_cast<uint32>(now - duel->startTime);

        payload.SetObject();
        payload.Set("system", std::string(DCSpectator::SystemName(
            DCSpectator::SystemId::Duel)));
        payload.Set("matchId", static_cast<int32>(matchId));
        payload.Set("phaseId", static_cast<int32>(duel->phaseId));
        payload.Set("duration", static_cast<int32>(durationSeconds));
        payload.Set("player1Name", player1->GetName());
        payload.Set("player1Class", static_cast<int32>(player1->getClass()));
        payload.Set("player1Hp", static_cast<int32>(player1->GetHealth()));
        payload.Set("player1MaxHp",
            static_cast<int32>(player1->GetMaxHealth()));
        payload.Set("player1Damage",
            static_cast<int32>(duel->player1DamageDealt));
        payload.Set("player2Name", player2->GetName());
        payload.Set("player2Class", static_cast<int32>(player2->getClass()));
        payload.Set("player2Hp", static_cast<int32>(player2->GetHealth()));
        payload.Set("player2MaxHp",
            static_cast<int32>(player2->GetMaxHealth()));
        payload.Set("player2Damage",
            static_cast<int32>(duel->player2DamageDealt));
        payload.Set("spectators", static_cast<int32>(spectatorCount));
        payload.Set("active", true);
        return true;
    }

    class DuelSpectatableContext : public DCSpectator::ISpectatableContext
    {
    public:
        DCSpectator::SystemId GetSystemId() const override
        {
            return DCSpectator::SystemId::Duel;
        }

        bool IsSpectating(ObjectGuid guid) const override
        {
            std::lock_guard<std::mutex> lock(sDuelMutex);
            return sDuelSpectators.find(guid) != sDuelSpectators.end();
        }

        void StopSpectating(Player* player) override
        {
            DCPhasedDuels::StopSpectating(player, std::string());
        }

        bool BuildLiveSnapshot(Player* spectator,
            DCAddon::JsonValue& payload) override
        {
            return BuildSpectatorLiveSnapshot(spectator, payload);
        }

        // Duels have no broadcast loop of their own; the spectator core
        // pushes change-gated snapshots (hp/damage) with its heartbeat.
        bool WantsPeriodicPush() const override { return true; }

        void CollectSpectators(std::vector<ObjectGuid>& out) const override
        {
            std::lock_guard<std::mutex> lock(sDuelMutex);
            for (auto const& [guid, state] : sDuelSpectators)
            {
                (void)state;
                out.push_back(guid);
            }
        }

        void AppendListings(Player* /*viewer*/,
            DCAddon::JsonValue& out) const override
        {
            std::vector<ActiveDuel> duels;
            std::unordered_map<uint32, uint32> watchers;

            {
                std::lock_guard<std::mutex> lock(sDuelMutex);
                std::unordered_set<uint32> seenMatches;
                for (auto const& [guid, duel] : sActiveDuels)
                {
                    (void)guid;
                    if (seenMatches.insert(duel.matchId).second)
                        duels.push_back(duel);
                }

                for (auto const& [guid, state] : sDuelSpectators)
                {
                    (void)guid;
                    ++watchers[state.watchedMatchId];
                }
            }

            uint64 const now = GameTime::GetGameTime().count();
            for (ActiveDuel const& duel : duels)
            {
                Player* player1 = ObjectAccessor::FindConnectedPlayer(duel.player1);
                Player* player2 = ObjectAccessor::FindConnectedPlayer(duel.player2);
                if (!player1 || !player2)
                    continue;

                auto const watched = watchers.find(duel.matchId);

                DCAddon::JsonValue entry;
                entry.SetObject();
                entry.Set("system", std::string(DCSpectator::SystemName(
                    DCSpectator::SystemId::Duel)));
                entry.Set("id", static_cast<int32>(duel.matchId));
                entry.Set("name", player1->GetName() + " vs " + player2->GetName());
                entry.Set("player1Name", player1->GetName());
                entry.Set("player2Name", player2->GetName());
                entry.Set("player1Class", static_cast<int32>(player1->getClass()));
                entry.Set("player2Class", static_cast<int32>(player2->getClass()));
                entry.Set("duration", static_cast<int32>(
                    now > duel.startTime ? now - duel.startTime : 0));
                entry.Set("spectators", static_cast<int32>(
                    watched != watchers.end() ? watched->second : 0));
                out.Push(std::move(entry));
            }
        }

        bool StartById(Player* player, uint32 id, std::string& error) override
        {
            if (!id)
            {
                error = "Pick a duel to watch.";
                return false;
            }

            std::string opponentName;
            uint32 matchId = 0;
            return DCPhasedDuels::StartSpectating(player, id, ObjectGuid::Empty,
                error, opponentName, matchId);
        }
    };

} // namespace DCPhasedDuels

using namespace DCPhasedDuels;

// ============================================================
// Player Script - Duel Events
// ============================================================
class DCPhasedDuelsPlayerScript : public PlayerScript
{
public:
    DCPhasedDuelsPlayerScript() : PlayerScript("DCPhasedDuelsPlayerScript",
    {
        PLAYERHOOK_ON_DUEL_END, PLAYERHOOK_ON_DUEL_START, PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_LOGOUT
    }) { }

    void OnPlayerLogin(Player* player) override
    {
        // Bots: a query and a chat line per login for numbers nobody looks up.
        if (!player || !sConfig.enabled || DCAddon::IsBotRecipient(player))
            return;

        if (sConfig.announceOnLogin)
        {
            ChatHandler(player->GetSession()).SendSysMessage(
                "|cff00ff00[DarkChaos]|r Phased Duels enabled - duels occur in isolated phases!");
        }

        // Load statistics from database asynchronously so the login handler
        // never blocks the world thread on a MySQL round-trip.
        if (sConfig.trackStatistics)
        {
            ObjectGuid const playerGuid = player->GetGUID();
            std::string sql = Acore::StringFormat(
                "SELECT wins, losses, draws, total_damage_dealt, total_damage_taken, "
                "longest_duel_seconds, shortest_win_seconds, last_duel_time, last_opponent_guid "
                "FROM dc_duel_statistics WHERE player_guid = {}",
                playerGuid.GetCounter());

            DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(sql)
                .WithCallback([playerGuid](QueryResult result)
            {
                if (!result)
                    return;

                // Only populate the cache while the player is still online;
                // logout erases the entry and this must not resurrect it.
                if (!ObjectAccessor::FindPlayer(playerGuid))
                    return;

                Field* fields = result->Fetch();
                std::lock_guard<std::mutex> lock(sDuelMutex);
                DuelStats& stats = sPlayerDuelStats[playerGuid];
                stats.wins = fields[0].Get<uint32>();
                stats.losses = fields[1].Get<uint32>();
                stats.draws = fields[2].Get<uint32>();
                stats.totalDamageDealt = fields[3].Get<uint64>();
                stats.totalDamageTaken = fields[4].Get<uint64>();
                stats.longestDuelSeconds = fields[5].Get<uint32>();
                stats.shortestWinSeconds = fields[6].Get<uint32>();
                stats.lastDuelTime = fields[7].Get<uint64>();
                stats.lastOpponent = ObjectGuid::Create<HighGuid::Player>(fields[8].Get<uint32>());
            }));
        }
    }

    void OnPlayerLogout(Player* player) override
    {
        if (player)
        {
            StopSpectating(player);

            std::lock_guard<std::mutex> lock(sDuelMutex);
            sPlayerDuelStats.erase(player->GetGUID());
        }

        CleanupActiveDuelForPlayer(player);
    }

    void OnPlayerDuelStart(Player* player1, Player* player2) override
    {
        if (!sConfig.enabled || !player1 || !player2)
            return;

        // Remembered for every started duel, phased or not: only these get the end-of-duel
        // health/power/cooldown reset (a declined or cancelled request never starts).
        {
            bool const eligible = !player1->IsInCombat() && !player2->IsInCombat();
            DuelStartSnapshot snapshot1 = MakeDuelStartSnapshot(player1, eligible);
            DuelStartSnapshot snapshot2 = MakeDuelStartSnapshot(player2, eligible);

            std::lock_guard<std::mutex> lock(sDuelMutex);
            sStartedDuelists[player1->GetGUID()] = std::move(snapshot1);
            sStartedDuelists[player2->GetGUID()] = std::move(snapshot2);
        }

        Map* map = player1->GetMap();
        if (!map)
            return;

        // Check if duels allowed in dungeons
        if (map->IsDungeon() && !sConfig.allowInDungeons)
            return;

        // Check arena zone restriction
        if (sConfig.arenaZoneId > 0)
        {
            uint32 zone1 = player1->GetZoneId();
            uint32 zone2 = player2->GetZoneId();
            if (zone1 != sConfig.arenaZoneId || zone2 != sConfig.arenaZoneId)
            {
                // Players not in designated arena zone - skip phasing
                return;
            }
        }

        // Get duel flag for phasing
        GameObject* duelFlag = map->GetGameObject(player1->GetGuidValue(PLAYER_DUEL_ARBITER));
        if (!duelFlag)
            return;

        // Find a free phase
        uint32 freePhase = FindFreePhase(player1, duelFlag);
        if (freePhase == 0)
        {
            ChatHandler(player1->GetSession()).SendSysMessage(
                "|cffff0000[Phased Duels]|r No free phases available. Duel will proceed without phasing.");
            ChatHandler(player2->GetSession()).SendSysMessage(
                "|cffff0000[Phased Duels]|r No free phases available. Duel will proceed without phasing.");
            return;
        }

        // Phase the duel flag, then both duelists: an exclusive layer each, the duel's bit is their
        // whole mask until the layer comes off
        duelFlag->SetPhaseMask(freePhase, true);
        player1->SetPhaseLayer(DarkChaos::PhaseLayers::PhasedDuel, freePhase, true);
        player2->SetPhaseLayer(DarkChaos::PhaseLayers::PhasedDuel, freePhase, true);

        // Record duel start
        RecordDuelStart(player1, player2, freePhase);

        LOG_INFO("scripts.dc", "PhasedDuels: {} vs {} started in phase {}",
                 player1->GetName(), player2->GetName(), freePhase);
    }

    // Runs for every completed duel request, including declined, cancelled and never-phased ones.
    // Only players this system phased are put back, into the masks saved at duel start; any other
    // duel leaves phases alone, so the phase another system gave a player is not overwritten.
    void OnPlayerDuelEnd(Player* winner, Player* loser, DuelCompleteType type) override
    {
        if (!winner || !loser)
            return;

        std::optional<DuelStartSnapshot> winnerStart;
        std::optional<DuelStartSnapshot> loserStart;
        {
            std::lock_guard<std::mutex> lock(sDuelMutex);
            if (auto node = sStartedDuelists.extract(winner->GetGUID()))
                winnerStart = std::move(node.mapped());
            if (auto node = sStartedDuelists.extract(loser->GetGUID()))
                loserStart = std::move(node.mapped());
        }
        bool const started = winnerStart.has_value() || loserStart.has_value();

        // Tracked duels are undone even if the system was switched off mid-duel
        std::optional<ActiveDuel> duel = TakeActiveDuel(winner->GetGUID(), loser->GetGUID());
        if (duel)
        {
            RestoreDuelistPhase(winner, *duel);
            RestoreDuelistPhase(loser, *duel);
        }

        if (!sConfig.enabled || (!started && !duel))
            return;

        // Restore player states
        RestorePlayerState(winner, loser, winnerStart);
        RestorePlayerState(loser, winner, loserStart);

        // Record duel end and update statistics
        if (duel)
            RecordDuelEnd(winner, loser, type, *duel);

        LOG_INFO("scripts.dc", "PhasedDuels: Duel ended - Winner: {}, Loser: {}",
                 winner->GetName(), loser->GetName());
    }
};

// ============================================================
// Unit Script - Damage between the two duelists
// ============================================================
class DCPhasedDuelsUnitScript : public UnitScript
{
public:
    DCPhasedDuelsUnitScript() : UnitScript("DCPhasedDuelsUnitScript", true, { UNITHOOK_ON_DAMAGE }) { }

    // Runs for every damage event in the world, so everything that is not one duelist hurting
    // the other is filtered out on the duel state before the mutex is taken.
    void OnDamage(Unit* attacker, Unit* victim, uint32& damage) override
    {
        if (!damage || !attacker || !victim || attacker == victim || !sConfig.trackStatistics)
            return;

        Player* victimPlayer = victim->ToPlayer();
        if (!victimPlayer || !victimPlayer->duel || victimPlayer->duel->State != DUEL_STATE_IN_PROGRESS)
            return;

        // The opponent's pets and guardians count as the opponent
        Player* attackerPlayer = attacker->GetCharmerOrOwnerPlayerOrPlayerItself();
        if (!attackerPlayer || victimPlayer->duel->Opponent != attackerPlayer)
            return;

        // The core caps a duel's last hit at the victim's health minus one
        uint32 const health = victimPlayer->GetHealth();
        uint32 const dealt = std::min(damage, health > 0 ? health - 1 : 0u);
        if (!dealt)
            return;

        std::lock_guard<std::mutex> lock(sDuelMutex);
        AddDuelDamageLocked(attackerPlayer->GetGUID(), victimPlayer->GetGUID(), dealt);
    }
};

// ============================================================
// Command Script - Duel Statistics
// ============================================================
class DCPhasedDuelsCommandScript : public CommandScript
{
public:
    DCPhasedDuelsCommandScript() : CommandScript("DCPhasedDuelsCommandScript") { }

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable duelStatsTable =
        {
            { "stats",   HandleDuelStats,    SEC_PLAYER,        Console::No },
            { "top",     HandleDuelTop,      SEC_PLAYER,        Console::No },
            { "reset",   HandleDuelReset,    SEC_ADMINISTRATOR, Console::No },
            { "reload",  HandleDuelReload,   SEC_ADMINISTRATOR, Console::No },
        };

        static ChatCommandTable commandTable =
        {
            { "duel", duelStatsTable }
        };

        return commandTable;
    }

    static bool HandleDuelStats(ChatHandler* handler, Optional<PlayerIdentifier> target)
    {
        Player* player = target ? target->GetConnectedPlayer() : handler->GetPlayer();
        if (!player)
        {
            handler->SendSysMessage("Player not found.");
            return true;
        }

        auto it = sPlayerDuelStats.find(player->GetGUID());
        if (it == sPlayerDuelStats.end())
        {
            handler->PSendSysMessage("|cff00ff00[Duel Stats]|r {} has no duel statistics yet.", player->GetName());
            return true;
        }

        DuelStats& stats = it->second;
        uint32 total = stats.wins + stats.losses + stats.draws;
        float winRate = total > 0 ? (float(stats.wins) / float(total)) * 100.0f : 0.0f;

        handler->SendSysMessage("|cff00ff00========== DUEL STATISTICS ==========|r");
        handler->PSendSysMessage("|cffffd700Player:|r {}", player->GetName());
        handler->PSendSysMessage("|cffffd700Record:|r {} W / {} L / {} D ({:.1f}% Win Rate)",
            stats.wins, stats.losses, stats.draws, winRate);
        handler->PSendSysMessage("|cffffd700Total Damage Dealt:|r {}", stats.totalDamageDealt);
        handler->PSendSysMessage("|cffffd700Total Damage Taken:|r {}", stats.totalDamageTaken);
        handler->PSendSysMessage("|cffffd700Longest Duel:|r {} seconds", stats.longestDuelSeconds);
        if (stats.shortestWinSeconds < UINT32_MAX)
            handler->PSendSysMessage("|cffffd700Fastest Win:|r {} seconds", stats.shortestWinSeconds);
        handler->SendSysMessage("|cff00ff00======================================|r");

        return true;
    }

    static bool HandleDuelTop(ChatHandler* handler, Optional<uint32> count)
    {
        uint32 limit = count.value_or(10);
        if (limit > 50)
            limit = 50;

        QueryResult result = CharacterDatabase.Query(
            "SELECT c.name, d.wins, d.losses, d.draws FROM dc_duel_statistics d "
            "INNER JOIN characters c ON c.guid = d.player_guid "
            "ORDER BY d.wins DESC LIMIT {}",
            limit);

        if (!result)
        {
            handler->SendSysMessage("|cffff0000No duel statistics found.|r");
            return true;
        }

        handler->SendSysMessage("|cff00ff00========== TOP DUELISTS ==========|r");
        uint32 rank = 1;
        do
        {
            Field* fields = result->Fetch();
            std::string name = fields[0].Get<std::string>();
            uint32 wins = fields[1].Get<uint32>();
            uint32 losses = fields[2].Get<uint32>();
            uint32 draws = fields[3].Get<uint32>();
            uint32 total = wins + losses + draws;
            float winRate = total > 0 ? (float(wins) / float(total)) * 100.0f : 0.0f;

            handler->PSendSysMessage("|cffffd700{}.|r {} - {} W / {} L ({:.1f}%)",
                                      rank++, name, wins, losses, winRate);
        }
        while (result->NextRow());

        handler->SendSysMessage("|cff00ff00==================================|r");
        return true;
    }

    static bool HandleDuelReset(ChatHandler* handler, Optional<PlayerIdentifier> target)
    {
        if (!target)
        {
            handler->SendSysMessage("Usage: .duel reset <player>");
            return true;
        }

        Player* player = target->GetConnectedPlayer();
        ObjectGuid::LowType guidLow = target->GetGUID().GetCounter();

        CharacterDatabase.Execute("DELETE FROM dc_duel_statistics WHERE player_guid = {}", guidLow);

        if (player)
            sPlayerDuelStats.erase(player->GetGUID());

        handler->PSendSysMessage("Duel statistics reset for {}.", target->GetName());
        return true;
    }

    static bool HandleDuelReload(ChatHandler* handler)
    {
        sConfig.Load();
        BuildContentPhaseBits();
        handler->SendSysMessage("Phased Duels configuration reloaded.");
        return true;
    }
};

// ============================================================
// World Script - Configuration Loading
// ============================================================
class DCPhasedDuelsWorldScript : public WorldScript
{
public:
    DCPhasedDuelsWorldScript()
        : WorldScript("DCPhasedDuelsWorldScript", { WORLDHOOK_ON_STARTUP, WORLDHOOK_ON_UPDATE }) { }

    void OnStartup() override
    {
        sConfig.Load();
        // Spawns and spell_area are loaded by now
        BuildContentPhaseBits();
        LOG_INFO("scripts.dc", "DarkChaos Phased Duels system initialized (Enabled: {})",
                 sConfig.enabled ? "Yes" : "No");
    }

    void OnUpdate(uint32 diff) override
    {
        _spectatorTimer += diff;
        if (_spectatorTimer < IN_MILLISECONDS)
            return;

        _spectatorTimer = 0;
        ProcessDeferredSpectatorStops();
    }

private:
    uint32 _spectatorTimer = 0;
};

void AddSC_dc_phased_duels()
{
    sConfig.Load();
    new DCPhasedDuelsPlayerScript();
    new DCPhasedDuelsUnitScript();
    new DCPhasedDuelsCommandScript();
    new DCPhasedDuelsWorldScript();

    static DuelSpectatableContext duelSpectatorContext;
    DCSpectator::Registry::Get().RegisterContext(&duelSpectatorContext);
}
