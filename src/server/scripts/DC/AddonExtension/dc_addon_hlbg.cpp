/*
 * Dark Chaos - Hinterland BG Unified Addon Handler
 *
 * Consolidated handler providing:
 * - Real-time BG status updates (queue, preparation, active, ended)
 * - Live resource tracking and objective updates
 * - Team scores, timers, and affix information
 * - Leaderboard data (seasonal player rankings - 7 types)
 * - Player personal stats (seasonal statistics)
 * - All-time career statistics
 * - Match end notifications with rewards
 *
 * Uses DCAddonProtocol for efficient binary + JSON communication.
 * Replaces old AIO-only handlers. Unified schema compatible.
 *
 * Copyright (C) 2025 Dark Chaos Development Team
 */

#include "Scripting/ScriptMgr.h"
#include "Battlegrounds/BattlegroundMgr.h"
#include "Battlegrounds/BattlegroundQueue.h"
#include "Player.h"
#include "Chat.h"
#include "Config.h"
#include "Log.h"
#include "DatabaseEnv.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "StringFormat.h"
#include "Common.h"
#include "dc_addon_namespace.h"
#include "Server/WorldSession.h"
#include "Server/WorldPacket.h"
#include "DC/HinterlandBG/hlbg_constants.h"
#include "DC/HinterlandBG/BattlegroundHLBG.h"
#include "DC/HinterlandBG/HLBGService.h"
#include "Time/GameTime.h"
#include <algorithm>
#include <cctype>
#include <ctime>
#include <iterator>
#include <map>
#include <mutex>
#include <sstream>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>
#include "DC/CrossSystem/LeaderboardUtils.h"
#include "DC/CrossSystem/CrossSystemDbSchema.h"
#include "DC/HinterlandBG/dc_hlbg_spectator.h"
#include "DC/Spectator/dc_spectator_core.h"
#include "dc_addon_hlbg.h"

// Use shared utilities from LeaderboardUtils.h
using DarkChaos::Leaderboard::GetClassNameFromId;
using DarkChaos::Leaderboard::JsonEscape;

// Forward declarations for helpers defined later in this TU.
namespace HLBGAddonFallback {}

namespace DCAddon
{
namespace HLBG
{
    namespace BridgeOpcode
    {
        enum : uint16
        {
            CMSG_REQUEST_LIVE_SNAPSHOT = ::CMSG_REQUEST_HLBG_LIVE_SNAPSHOT,
            SMSG_LIVE_SNAPSHOT = ::SMSG_HLBG_LIVE_SNAPSHOT,
        };
    }

    namespace
    {
        constexpr uint64 HLBG_RESPONSE_CACHE_TTL_MS = 1000;
        // A board aggregates every participant row of the season (0.7-1 s on the live data).
        constexpr uint64 HLBG_LEADERBOARD_CACHE_TTL_MS = 5 * MINUTE * IN_MILLISECONDS;
        // Leaderboard types 1..7 (BuildSeasonalLeaderboardQuery) and the widest page a client may ask for.
        constexpr uint32 HLBG_LEADERBOARD_TYPE_COUNT = 7;
        constexpr uint32 HLBG_LEADERBOARD_MAX_LIMIT = 200;

        struct AllTimeViewColumns
        {
            char const* totalMatches = nullptr;
            char const* totalWins = nullptr;
            char const* totalLosses = nullptr;
            char const* totalKills = nullptr;
            char const* totalDeaths = nullptr;
            char const* kdRatio = nullptr;
            char const* avgKills = nullptr;
            char const* avgDamage = nullptr;

            bool IsComplete() const
            {
                return totalMatches && totalWins && totalLosses && totalKills
                    && totalDeaths && kdRatio && avgKills && avgDamage;
            }
        };

        // Avoid expensive lookups and allow rate-limiting without extra dependencies.
        static std::unordered_map<uint32, uint32> s_lastRequestMs;
        static std::mutex s_rateLimitMutex;  // Thread safety for rate limiting

        struct CachedAllTimeStatsPayload
        {
            std::string response;
            uint64 expiresAtMs = 0;
        };

        static std::unordered_map<uint32, CachedAllTimeStatsPayload>
            s_cachedAllTimeStatsPayloads;
        static std::mutex s_responseCacheMutex;

        static uint64 GetNowMs()
        {
            return static_cast<uint64>(GameTime::GetGameTimeMS().count());
        }

        static uint64 MakeLeaderboardCacheKey(uint32 leaderboardType, uint32 season)
        {
            return (static_cast<uint64>(leaderboardType) << 32) | static_cast<uint64>(season);
        }

        // Seasons a stats request may name: 0 and anything past the current season mean the
        // current one (as dc_addon_leaderboards.cpp does), so the cache key space stays closed.
        static uint32 ClampRequestedSeason(uint32 season)
        {
            uint32 const currentSeason = HLBGService::Instance().GetSeason();
            return (season == 0 || season > currentSeason) ? currentSeason : season;
        }

        static bool HasUnifiedStatTables()
        {
            static bool const hasTables =
                DC::DbSchema::CharacterTableExists("dc_hlbg_match_participants")
                && DC::DbSchema::CharacterTableExists("dc_hlbg_winner_history");
            return hasTables;
        }

        static bool HasSeasonalStatView()
        {
            static bool const hasView =
                DC::DbSchema::CharacterTableExists("v_hlbg_player_seasonal_stats");
            return hasView;
        }

        static AllTimeViewColumns DetectAllTimeViewColumns()
        {
            AllTimeViewColumns columns;

            if (DC::DbSchema::CharacterColumnExists("v_hlbg_player_alltime_stats",
                    "total_matches"))
                columns.totalMatches = "total_matches";
            else if (DC::DbSchema::CharacterColumnExists("v_hlbg_player_alltime_stats",
                    "total_games_played"))
                columns.totalMatches = "total_games_played";

            if (DC::DbSchema::CharacterColumnExists("v_hlbg_player_alltime_stats",
                    "lifetime_wins"))
                columns.totalWins = "lifetime_wins";
            else if (DC::DbSchema::CharacterColumnExists("v_hlbg_player_alltime_stats",
                    "total_wins"))
                columns.totalWins = "total_wins";

            if (DC::DbSchema::CharacterColumnExists("v_hlbg_player_alltime_stats",
                    "lifetime_losses"))
                columns.totalLosses = "lifetime_losses";
            else if (DC::DbSchema::CharacterColumnExists("v_hlbg_player_alltime_stats",
                    "total_losses"))
                columns.totalLosses = "total_losses";

            if (DC::DbSchema::CharacterColumnExists("v_hlbg_player_alltime_stats",
                    "lifetime_kills"))
                columns.totalKills = "lifetime_kills";
            else if (DC::DbSchema::CharacterColumnExists("v_hlbg_player_alltime_stats",
                    "total_kills"))
                columns.totalKills = "total_kills";

            if (DC::DbSchema::CharacterColumnExists("v_hlbg_player_alltime_stats",
                    "lifetime_deaths"))
                columns.totalDeaths = "lifetime_deaths";
            else if (DC::DbSchema::CharacterColumnExists("v_hlbg_player_alltime_stats",
                    "total_deaths"))
                columns.totalDeaths = "total_deaths";

            if (DC::DbSchema::CharacterColumnExists("v_hlbg_player_alltime_stats",
                    "lifetime_kd_ratio"))
                columns.kdRatio = "lifetime_kd_ratio";
            else if (DC::DbSchema::CharacterColumnExists("v_hlbg_player_alltime_stats",
                    "overall_kd_ratio"))
                columns.kdRatio = "overall_kd_ratio";

            if (DC::DbSchema::CharacterColumnExists("v_hlbg_player_alltime_stats",
                    "avg_kills_career"))
                columns.avgKills = "avg_kills_career";
            else if (DC::DbSchema::CharacterColumnExists("v_hlbg_player_alltime_stats",
                    "avg_kills_per_game"))
                columns.avgKills = "avg_kills_per_game";

            if (DC::DbSchema::CharacterColumnExists("v_hlbg_player_alltime_stats",
                    "avg_damage_career"))
                columns.avgDamage = "avg_damage_career";
            else if (DC::DbSchema::CharacterColumnExists("v_hlbg_player_alltime_stats",
                    "avg_damage_per_game"))
                columns.avgDamage = "avg_damage_per_game";

            return columns;
        }

        static AllTimeViewColumns const& GetAllTimeViewColumns()
        {
            static AllTimeViewColumns const columns = DetectAllTimeViewColumns();
            return columns;
        }

        static bool IsRateLimited(Player* player, uint32 cooldownMs)
        {
            if (!player)
                return true;

            uint32 now = GameTime::GetGameTimeMS().count();
            uint32 key = player->GetGUID().GetCounter();

            std::lock_guard<std::mutex> lock(s_rateLimitMutex);
            auto it = s_lastRequestMs.find(key);
            if (it != s_lastRequestMs.end() && (now - it->second) < cooldownMs)
                return true;
            s_lastRequestMs[key] = now;
            return false;
        }

        static BattlegroundHLBG* GetActiveHLBG(Player* preferredPlayer = nullptr)
        {
            return HLBGService::Instance().GetActiveBattleground(preferredPlayer);
        }

        static BattlegroundHLBG* GetHLBGBattleground(Player* player)
        {
            if (!player)
                return nullptr;

            if (Battleground* battleground = player->GetBattleground())
            {
                if (battleground->GetBgTypeID(true) == BATTLEGROUND_HLBG)
                    return dynamic_cast<BattlegroundHLBG*>(battleground);
            }

            return nullptr;
        }

        struct QueueSnapshot
        {
            uint8 queueStatus = 0;
            uint32 position = 0;
            uint32 estimatedTime = 0;
            uint32 totalQueued = 0;
            uint32 allianceQueued = 0;
            uint32 hordeQueued = 0;
            uint32 minPlayers = 10;
            uint8 state = 0;
        };

        static bool IsBattlegroundBootstrapAvailable()
        {
            return sBattlegroundMgr->GetBattlegroundTemplate(BATTLEGROUND_HLBG) != nullptr;
        }

        static bool IsPlayerQueuedForHLBG(Player* player)
        {
            return player && player->InBattlegroundQueueForBattlegroundQueueType(BATTLEGROUND_QUEUE_HLBG);
        }

        static bool IsPlayerQueuedForAddon(Player* player)
        {
            return IsPlayerQueuedForHLBG(player);
        }

        static QueueSnapshot BuildBattlegroundQueueSnapshot(Player* player)
        {
            QueueSnapshot snapshot;
            snapshot.state = 4;

            Battleground* bgTemplate = sBattlegroundMgr->GetBattlegroundTemplate(BATTLEGROUND_HLBG);
            if (!bgTemplate)
                return snapshot;

            snapshot.minPlayers = std::max(1u, bgTemplate->GetMinPlayersPerTeam()) * 2u;
            snapshot.queueStatus = IsPlayerQueuedForHLBG(player) ? 1 : 0;

            BattlegroundQueue& queue = sBattlegroundMgr->GetBattlegroundQueue(BATTLEGROUND_QUEUE_HLBG);
            for (auto const& queuedPlayer : queue.m_QueuedPlayers)
            {
                GroupQueueInfo* info = queuedPlayer.second;
                if (!info || info->BgTypeId != BATTLEGROUND_HLBG)
                    continue;

                ++snapshot.totalQueued;
                switch (info->RealTeamID)
                {
                    case TEAM_ALLIANCE:
                        ++snapshot.allianceQueued;
                        break;
                    case TEAM_HORDE:
                        ++snapshot.hordeQueued;
                        break;
                    default:
                        break;
                }
            }

            if (player && snapshot.queueStatus)
            {
                GroupQueueInfo info;
                if (queue.GetPlayerGroupInfoData(player->GetGUID(), &info))
                    snapshot.estimatedTime = queue.GetAverageQueueWaitTime(&info) / IN_MILLISECONDS;

                if (player->IsInvitedForBattlegroundQueueType(BATTLEGROUND_QUEUE_HLBG))
                    snapshot.state = 0;
            }

            if (BattlegroundHLBG* bg = GetHLBGBattleground(player))
            {
                switch (bg->GetStatus())
                {
                    case STATUS_WAIT_JOIN:
                        snapshot.state = 0;
                        break;
                    case STATUS_IN_PROGRESS:
                        snapshot.state = 1;
                        break;
                    case STATUS_WAIT_LEAVE:
                        snapshot.state = 3;
                        break;
                    default:
                        snapshot.state = 4;
                        break;
                }
            }

            return snapshot;
        }

        static QueueSnapshot BuildQueueSnapshot(Player* player)
        {
            return BuildBattlegroundQueueSnapshot(player);
        }

        static bool TryQueueViaBattlemasterOpcode(Player* player)
        {
            if (!player || !player->GetSession() || !IsBattlegroundBootstrapAvailable())
                return false;

            WorldPacket packet;
            packet << ObjectGuid::Empty;
            packet << uint32(BATTLEGROUND_HLBG);
            packet << uint32(0);
            packet << uint8(0);
            player->GetSession()->HandleBattlemasterJoinOpcode(packet);
            return true;
        }

        static bool TryLeaveViaBattlefieldPortOpcode(Player* player)
        {
            if (!player || !player->GetSession() || !IsBattlegroundBootstrapAvailable() || !IsPlayerQueuedForHLBG(player))
                return false;

            WorldPacket packet;
            packet << uint8(0);
            packet << uint8(0);
            packet << uint32(BATTLEGROUND_HLBG);
            packet << uint16(0);
            packet << uint8(0);
            player->GetSession()->HandleBattleFieldPortOpcode(packet);
            return true;
        }

        TransportPolicyDecision ResolveLiveSnapshotTransport(Player* player)
        {
            TransportPolicyRequest request;
            request.featureName = "hlbg-live";
            request.nativeCapability =
                ProtocolVersion::Capability::HLBG_LIVE_NATIVE;
            request.allowAddonFallback = false;
            return ResolveTransportPolicy(player, request);
        }

        // Stage 1 native bridge: feature labels exported through
        // SMSG_DC_NATIVE_ENVELOPE for HLBG seasonal stats. These mirror the
        // legacy SMSG_LEADERBOARD_DATA / SMSG_PLAYER_STATS /
        // SMSG_ALLTIME_STATS payloads but are consumed natively via
        // GetLastDCNativeEnvelope("HINTERLAND", <feature>).
        namespace StatsFeature
        {
            constexpr char LEADERBOARD[]   = "leaderboard";
            constexpr char PLAYER_STATS[]  = "player_stats";
            constexpr char ALLTIME_STATS[] = "alltime_stats";
            constexpr char ACTION_RESPONSE[] = "response";
        }

        bool SupportsStatsNativeEnvelope(Player* player)
        {
            DCAddon::TransportPolicyRequest request;
            request.featureName = "hlbg-stats";
            request.nativeCapability =
                DCAddon::ProtocolVersion::Capability::GENERIC_NATIVE_ENVELOPE;
            return DCAddon::ResolveTransportPolicy(player, request).UsesNative();
        }

        uint32 NextStatsRevision()
        {
            static std::atomic<uint32> s_StatsRevision{0};
            uint32 revision = ++s_StatsRevision;
            if (revision == 0)
                revision = ++s_StatsRevision;
            return revision;
        }

        // Extract a quoted "requestToken":"..." value from a JSON request
        // body, if present. Returns empty string when not found.
        std::string ExtractStatsRequestToken(std::string const& data)
        {
            if (data.empty() || data.find("\"requestToken\"") == std::string::npos)
                return std::string();

            std::string const needle = "\"requestToken\"";
            std::string::size_type pos = data.find(needle);
            if (pos == std::string::npos)
                return std::string();
            pos += needle.size();
            while (pos < data.size() && (data[pos] == ' ' || data[pos] == ':'))
                ++pos;
            if (pos >= data.size() || data[pos] != '"')
                return std::string();
            ++pos;
            std::string::size_type const end = data.find('"', pos);
            if (end == std::string::npos)
                return std::string();
            return data.substr(pos, end - pos);
        }

        void SendStatsResponseEnvelope(Player* player, uint8 logicalOpcode,
            std::string const& feature, std::string const& payload,
            std::string const& requestToken)
        {
            if (!player || !SupportsStatsNativeEnvelope(player))
                return;

            DCAddon::SendNativeEnvelope(player, Module::HINTERLAND,
                logicalOpcode, feature, StatsFeature::ACTION_RESPONSE,
                NextStatsRevision(), payload, requestToken);
        }
        void AuditAddonUiTransport(Player* player)
        {
            if (!player)
                return;

            SessionCapabilityState capabilityState;
            if (!TryGetSessionCapabilityState(player, capabilityState))
                return;

            TransportPolicyRequest request;
            request.featureName = "hlbg-ui";
            request.forceAddon = true;
            request.forceAddonReason = "addon-ui-request";
            ResolveTransportPolicy(player, request);
        }

        void SendNativeLiveSnapshot(Player* player, std::string const& payload)
        {
            if (!player || !player->GetSession() || payload.empty())
                return;

            WorldPacket data(BridgeOpcode::SMSG_LIVE_SNAPSHOT,
                payload.size() + 1);
            data << payload;
            player->GetSession()->SendPacket(&data);
            std::string preview = "bytes=" + std::to_string(payload.size());
            DCAddon::LogNativeS2CMessage(player, Module::HINTERLAND, 0,
                BridgeOpcode::SMSG_LIVE_SNAPSHOT, data.size(), preview, true,
                0);
        }

        struct LiveHudMetrics
        {
            uint32 alliancePlayers = 0;
            uint32 hordePlayers = 0;
            uint32 alliancePlayerKills = 0;
            uint32 hordePlayerKills = 0;
            uint32 allianceNpcKills = 0;
            uint32 hordeNpcKills = 0;
        };

        LiveHudMetrics CollectLiveHudMetrics(BattlegroundHLBG const* bg)
        {
            LiveHudMetrics metrics;
            if (!bg)
                return metrics;

            for (auto const& playerEntry : bg->GetPlayers())
            {
                Player* player = playerEntry.second;
                if (!player || !player->IsInWorld())
                    continue;

                if (player->GetBgTeamId() == TEAM_ALLIANCE)
                    ++metrics.alliancePlayers;
                else if (player->GetBgTeamId() == TEAM_HORDE)
                    ++metrics.hordePlayers;
            }

            metrics.alliancePlayerKills = bg->GetPlayerKillCount(TEAM_ALLIANCE);
            metrics.hordePlayerKills = bg->GetPlayerKillCount(TEAM_HORDE);
            metrics.allianceNpcKills = bg->GetNpcKillCount(TEAM_ALLIANCE);
            metrics.hordeNpcKills = bg->GetNpcKillCount(TEAM_HORDE);
            return metrics;
        }

        HLBGStatus GetBattlegroundStatus(BattlegroundHLBG const* bg)
        {
            if (!bg)
                return STATUS_NONE;

            switch (bg->GetStatus())
            {
                case STATUS_WAIT_JOIN:
                    return STATUS_PREP;
                case STATUS_IN_PROGRESS:
                    return STATUS_ACTIVE;
                case STATUS_WAIT_LEAVE:
                    return STATUS_ENDED;
                default:
                    return STATUS_NONE;
            }
        }

        JsonValue BuildNativeLiveSnapshotJson(Player* player,
            BattlegroundHLBG* bg, uint32 limit = 40,
            std::string const* requestReason = nullptr,
            std::string const* requestToken = nullptr)
        {
            JsonValue payload;
            payload.SetObject();

            JsonValue players;
            players.SetArray();

            auto appendRequestContext = [&payload, requestReason, requestToken]()
            {
                if (requestReason && !requestReason->empty())
                    payload.Set("requestReason", *requestReason);

                if (requestToken && !requestToken->empty())
                    payload.Set("requestToken", *requestToken);
            };

            auto buildAffixText = [bg]() -> std::string
            {
                if (!bg)
                    return "";

                std::ostringstream out;
                bool first = true;
                for (uint32 slot = 0; slot < 3u; ++slot)
                {
                    uint8 affixCode = bg->GetActiveAffixCode(slot);
                    if (!affixCode)
                        continue;

                    if (!first)
                        out << ", ";

                    first = false;
                    out << HinterlandBGConstants::GetAffixName(affixCode);
                }

                return out.str();
            };

            uint32 mapId = bg ? bg->GetMapId() : (player ? player->GetMapId() : 0u);
            uint32 timeRemaining = bg ? bg->GetTimeRemainingSeconds() : 0u;
            HLBGStatus status = bg ? GetBattlegroundStatus(bg)
                : (IsPlayerQueuedForAddon(player) ? STATUS_QUEUED : STATUS_NONE);
            QueueSnapshot queueSnapshot = BuildQueueSnapshot(player);

            if (player && bg && bg->IsPlayerAfkFlagged(player))
            {
                mapId = 0u;
                timeRemaining = 0u;
                status = STATUS_NONE;
            }

            if (!bg)
            {
                payload.Set("status", static_cast<int32>(status));
                payload.Set("mapId", static_cast<int32>(mapId));
                payload.Set("timeRemaining", static_cast<int32>(timeRemaining));
                payload.Set("duration", static_cast<int32>(timeRemaining));
                payload.Set("matchStart", 0);
                payload.Set("A", 0);
                payload.Set("H", 0);
                payload.Set("APC", 0);
                payload.Set("HPC", 0);
                payload.Set("aBases", 0);
                payload.Set("hBases", 0);
                payload.Set("aPlayerKills", 0);
                payload.Set("hPlayerKills", 0);
                payload.Set("aNpcKills", 0);
                payload.Set("hNpcKills", 0);
                payload.Set("affix", 0);
                payload.Set("affix2", 0);
                payload.Set("affix3", 0);
                payload.Set("affixText", "");
                payload.Set("queueStatus",
                    static_cast<int32>(queueSnapshot.queueStatus));
                payload.Set("position",
                    static_cast<int32>(queueSnapshot.position));
                payload.Set("estimatedTime",
                    static_cast<int32>(queueSnapshot.estimatedTime));
                payload.Set("totalQueued",
                    static_cast<int32>(queueSnapshot.totalQueued));
                payload.Set("allianceQueued",
                    static_cast<int32>(queueSnapshot.allianceQueued));
                payload.Set("hordeQueued",
                    static_cast<int32>(queueSnapshot.hordeQueued));
                payload.Set("minPlayers",
                    static_cast<int32>(queueSnapshot.minPlayers));
                payload.Set("queueState",
                    static_cast<int32>(queueSnapshot.state));
                appendRequestContext();
                payload.Set("players", players);
                return payload;
            }

            struct LiveRow
            {
                std::string name;
                std::string team;
                uint32 score = 0;
                uint32 hk = 0;
                uint8 cls = 0;
                int8 subgroup = 0;
            };

            std::vector<LiveRow> rows;
            uint32 alliancePlayers = 0;
            uint32 hordePlayers = 0;

            for (auto const& playerEntry : bg->GetPlayers())
            {
                Player* bgPlayer = playerEntry.second;
                if (!bgPlayer || !bgPlayer->IsInWorld())
                    continue;

                if (bgPlayer->GetBgTeamId() == TEAM_ALLIANCE)
                    ++alliancePlayers;
                else if (bgPlayer->GetBgTeamId() == TEAM_HORDE)
                    ++hordePlayers;

                LiveRow row;
                row.name = bgPlayer->GetName();
                row.team = bgPlayer->GetBgTeamId() == TEAM_ALLIANCE ? "A" : "H";
                row.score = bg->GetPlayerContributionScore(bgPlayer->GetGUID());
                row.hk = bg->GetPlayerHKDelta(bgPlayer);
                row.cls = bgPlayer->getClass();
                row.subgroup = bgPlayer->GetSubGroup();
                rows.push_back(row);
            }

            std::sort(rows.begin(), rows.end(), [](LiveRow const& left, LiveRow const& right)
            {
                return left.score > right.score;
            });

            if (rows.size() > limit)
                rows.resize(limit);

            for (LiveRow const& row : rows)
            {
                JsonValue playerRow;
                playerRow.SetObject();
                playerRow.Set("name", row.name);
                playerRow.Set("team", row.team);
                playerRow.Set("score", static_cast<int32>(row.score));
                playerRow.Set("hk", static_cast<int32>(row.hk));
                playerRow.Set("class", static_cast<int32>(row.cls));
                playerRow.Set("sub", static_cast<int32>(row.subgroup));
                players.Push(playerRow);
            }

            LiveHudMetrics metrics = CollectLiveHudMetrics(bg);

            payload.Set("status", static_cast<int32>(status));
            payload.Set("mapId", static_cast<int32>(mapId));
            payload.Set("timeRemaining", static_cast<int32>(timeRemaining));
            payload.Set("duration", static_cast<int32>(timeRemaining));
            payload.Set("matchStart", static_cast<int32>(bg->GetMatchStartEpoch()));
            payload.Set("A", static_cast<int32>(bg->GetResources(TEAM_ALLIANCE)));
            payload.Set("H", static_cast<int32>(bg->GetResources(TEAM_HORDE)));
            payload.Set("APC", static_cast<int32>(alliancePlayers));
            payload.Set("HPC", static_cast<int32>(hordePlayers));
            payload.Set("aBases", 0);
            payload.Set("hBases", 0);
            payload.Set("aPlayerKills", static_cast<int32>(metrics.alliancePlayerKills));
            payload.Set("hPlayerKills", static_cast<int32>(metrics.hordePlayerKills));
            payload.Set("aNpcKills", static_cast<int32>(metrics.allianceNpcKills));
            payload.Set("hNpcKills", static_cast<int32>(metrics.hordeNpcKills));
            payload.Set("affix", static_cast<int32>(bg->GetActiveAffixCode()));
            payload.Set("affix2", static_cast<int32>(bg->GetActiveAffixCode(1u)));
            payload.Set("affix3", static_cast<int32>(bg->GetActiveAffixCode(2u)));
            payload.Set("affixText", buildAffixText());
            payload.Set("queueStatus",
                static_cast<int32>(queueSnapshot.queueStatus));
            payload.Set("position",
                static_cast<int32>(queueSnapshot.position));
            payload.Set("estimatedTime",
                static_cast<int32>(queueSnapshot.estimatedTime));
            payload.Set("totalQueued",
                static_cast<int32>(queueSnapshot.totalQueued));
            payload.Set("allianceQueued",
                static_cast<int32>(queueSnapshot.allianceQueued));
            payload.Set("hordeQueued",
                static_cast<int32>(queueSnapshot.hordeQueued));
            payload.Set("minPlayers",
                static_cast<int32>(queueSnapshot.minPlayers));
            payload.Set("queueState",
                static_cast<int32>(queueSnapshot.state));
            appendRequestContext();
            payload.Set("players", players);
            return payload;
        }

        std::string BuildNativeLiveSnapshotPayload(Player* player,
            BattlegroundHLBG* bg, uint32 limit = 40,
            std::string const* requestReason = nullptr,
            std::string const* requestToken = nullptr)
        {
            return BuildNativeLiveSnapshotJson(player, bg, limit,
                requestReason, requestToken).Encode();
        }
    }

    bool BuildSpectatorLiveSnapshot(Player* spectator, JsonValue& payload)
    {
        BattlegroundHLBG* bg = GetActiveHLBG(spectator);
        if (!bg)
            return false;

        payload = BuildNativeLiveSnapshotJson(spectator, bg, 40u);
        return true;
    }

    // =====================================================================
    // ENUMS & STRUCTURES
    // =====================================================================

    // HLBGStatus enum moved to header

    // Client message opcodes
    // IMPORTANT: Keep aligned with DCAddonNamespace.h (DCAddon::Opcode::HLBG)
    enum ClientOpcodes : uint8
    {
        CMSG_REQUEST_STATUS         = 0x01,
        CMSG_REQUEST_RESOURCES      = 0x02,
        CMSG_REQUEST_OBJECTIVE      = 0x03,
        CMSG_QUICK_QUEUE            = 0x04,
        CMSG_LEAVE_QUEUE            = 0x05,
        CMSG_REQUEST_STATS          = 0x06,
        CMSG_SPECTATE               = 0x07,

        // Extended/legacy JSON requests (not part of the canonical HLBG opcode set).
        // Kept in a non-conflicting range to avoid overlap with the live BG opcodes.
        CMSG_GET_LEADERBOARD        = 0x20,
        CMSG_GET_PLAYER_STATS       = 0x21,
        CMSG_GET_ALLTIME_STATS      = 0x22,
        CMSG_REQUEST_HISTORY_UI     = 0x23,
    };

    // Server message opcodes
    // IMPORTANT: Keep aligned with DCAddonNamespace.h (DCAddon::Opcode::HLBG)
    enum ServerOpcodes : uint8
    {
        SMSG_STATUS                 = 0x10,
        SMSG_RESOURCES              = 0x11,
        SMSG_OBJECTIVE              = 0x12,
        SMSG_QUEUE_UPDATE           = 0x13,
        SMSG_TIMER_SYNC             = 0x14,
        SMSG_TEAM_SCORE             = 0x15,
        SMSG_STATS                  = 0x16,
        SMSG_AFFIX_INFO             = 0x17,
        SMSG_MATCH_END              = 0x18,

        // Extended/legacy JSON responses (non-canonical, kept separate)
        SMSG_LEADERBOARD_DATA       = 0x30,
        SMSG_PLAYER_STATS           = 0x31,
        SMSG_ALLTIME_STATS          = 0x32,
        SMSG_HISTORY_TSV            = 0x33,

        SMSG_ERROR                  = 0x1F,
    };

    // Leaderboard entry structure
    struct LeaderboardEntry
    {
        uint32 rank;
        std::string playerName;
        uint32 playerGuid;
        uint32 score;
        uint32 extra;  // Wins, games, K/D, etc depending on type
    };

    // Configuration
    static bool s_enabled = true;

    void LoadConfig()
    {
        s_enabled = sConfigMgr->GetOption<bool>("DC.Addon.HLBG.Enable", true);
    }

    // =====================================================================
    // BINARY MESSAGE HELPERS - Real-time BG updates
    // =====================================================================

    void SendStatus(Player* player, HLBGStatus status, uint32 mapId, uint32 timeRemaining)
    {
        Message msg(Module::HINTERLAND, SMSG_STATUS);
        msg.Add(static_cast<uint8>(status));
        msg.Add(mapId);
        msg.Add(timeRemaining);
        msg.Send(player);
    }

    void SendResources(Player* player, uint32 allianceRes, uint32 hordeRes,
                       uint32 allianceBases, uint32 hordeBases,
                       uint32 alliancePlayers, uint32 hordePlayers,
                       uint32 alliancePlayerKills, uint32 hordePlayerKills,
                       uint32 allianceNpcKills, uint32 hordeNpcKills)
    {
        Message msg(Module::HINTERLAND, SMSG_RESOURCES);
        msg.Add(allianceRes);
        msg.Add(hordeRes);
        msg.Add(allianceBases);
        msg.Add(hordeBases);
        msg.Add(alliancePlayers);
        msg.Add(hordePlayers);
        msg.Add(alliancePlayerKills);
        msg.Add(hordePlayerKills);
        msg.Add(allianceNpcKills);
        msg.Add(hordeNpcKills);
        msg.Send(player);
    }

    void SendQueueUpdate(Player* player, uint8 queueStatus, uint32 position, uint32 estimatedTime,
                         uint32 totalQueued, uint32 allianceQueued, uint32 hordeQueued,
                         uint32 minPlayers, uint8 state)
    {
        Message msg(Module::HINTERLAND, SMSG_QUEUE_UPDATE);
        msg.Add(queueStatus);
        msg.Add(position);
        msg.Add(estimatedTime);
        msg.Add(totalQueued);
        msg.Add(allianceQueued);
        msg.Add(hordeQueued);
        msg.Add(minPlayers);
        msg.Add(state);
        msg.Send(player);
    }

    // Helper to gather queue stats and send update
    void SendQueueInfo(Player* player)
    {
        if (!player)
            return;

        QueueSnapshot snapshot = BuildQueueSnapshot(player);
        SendQueueUpdate(player, snapshot.queueStatus, snapshot.position,
            snapshot.estimatedTime, snapshot.totalQueued,
            snapshot.allianceQueued, snapshot.hordeQueued,
            snapshot.minPlayers, snapshot.state);
    }

    bool QueueViaBattlemasterForAddon(Player* player)
    {
        return TryQueueViaBattlemasterOpcode(player);
    }

    bool LeaveViaBattlegroundQueueForAddon(Player* player)
    {
        return TryLeaveViaBattlefieldPortOpcode(player);
    }

    bool IsBattlegroundQueueActiveForAddon()
    {
        return IsBattlegroundBootstrapAvailable();
    }

    std::string BuildQueueStatusSummary(Player* player)
    {
        QueueSnapshot snapshot = BuildQueueSnapshot(player);
        return Acore::StringFormat(
            "HLBG queue: queued={}, total={}, alliance={}, horde={}, min={}, est={}s, state={}",
            snapshot.queueStatus ? "yes" : "no", snapshot.totalQueued,
            snapshot.allianceQueued, snapshot.hordeQueued,
            snapshot.minPlayers, snapshot.estimatedTime,
            snapshot.state);
    }

    // The client reads an error as code then text, so a message holding only the text prints blank.
    static void SendHlbgError(Player* player, std::string const& error)
    {
        if (!player)
            return;

        DCAddon::SendError(player, Module::HINTERLAND, error, DCAddon::ErrorCode::UNKNOWN,
            Opcode::Core::SMSG_ERROR);
    }

    static void SendRateLimitedError(Player* player)
    {
        SendHlbgError(player, "HLBG request rate-limited");
    }

    void SendTimerSync(Player* player, uint32 elapsedMs, uint32 maxMs)
    {
        Message msg(Module::HINTERLAND, SMSG_TIMER_SYNC);
        msg.Add(elapsedMs);
        msg.Add(maxMs);
        msg.Send(player);
    }

    void SendTeamScore(Player* player, uint32 allianceScore, uint32 hordeScore,
                       uint32 allianceKills, uint32 hordeKills)
    {
        Message msg(Module::HINTERLAND, SMSG_TEAM_SCORE);
        msg.Add(allianceScore);
        msg.Add(hordeScore);
        msg.Add(allianceKills);
        msg.Add(hordeKills);
        msg.Send(player);
    }

    void SendAffixInfo(Player* player, uint32 affixId1, uint32 affixId2, uint32 affixId3, uint32 seasonId)
    {
        Message msg(Module::HINTERLAND, SMSG_AFFIX_INFO);
        msg.Add(affixId1);
        msg.Add(affixId2);
        msg.Add(affixId3);
        msg.Add(seasonId);
        msg.Send(player);
    }

    void SendMatchEnd(Player* player, bool victory, uint32 personalScore, uint32 honorGained,
                      uint32 reputationGained, uint32 tokensGained)
    {
        Message msg(Module::HINTERLAND, SMSG_MATCH_END);
        msg.Add(victory);
        msg.Add(personalScore);
        msg.Add(honorGained);
        msg.Add(reputationGained);
        msg.Add(tokensGained);
        msg.Send(player);
    }

    // =====================================================================
    // UNIFIED SCHEMA LEADERBOARD QUERIES
    // =====================================================================

    /**
     * Build the seasonal player leaderboard query
     * Uses v_hlbg_player_seasonal_stats for all 7 leaderboard types
     */
    static bool BuildSeasonalLeaderboardQuery(
        uint32 leaderboardType,
        uint32 season,
        uint32 limit,
        std::string& query,
        std::string& outError)
    {
        if (HasSeasonalStatView())
        {
            switch (leaderboardType)
            {
                case 1:  // RATING
                    query = Acore::StringFormat(
                        "SELECT guid, player_name, current_rating, wins "
                        "FROM `v_hlbg_player_seasonal_stats` "
                        "WHERE season_id = {} "
                        "ORDER BY current_rating DESC LIMIT {}",
                        season, limit);
                    break;

                case 2:  // WINS
                    query = Acore::StringFormat(
                        "SELECT guid, player_name, wins, games_played "
                        "FROM `v_hlbg_player_seasonal_stats` "
                        "WHERE season_id = {} "
                        "ORDER BY wins DESC LIMIT {}",
                        season, limit);
                    break;

                case 3:  // WINRATE
                    query = Acore::StringFormat(
                        "SELECT guid, player_name, CAST(win_rate * 100 AS UNSIGNED), games_played "
                        "FROM `v_hlbg_player_seasonal_stats` "
                        "WHERE season_id = {} AND games_played >= 5 "
                        "ORDER BY win_rate DESC LIMIT {}",
                        season, limit);
                    break;

                case 4:  // GAMES PLAYED
                    query = Acore::StringFormat(
                        "SELECT guid, player_name, games_played, wins "
                        "FROM `v_hlbg_player_seasonal_stats` "
                        "WHERE season_id = {} "
                        "ORDER BY games_played DESC LIMIT {}",
                        season, limit);
                    break;

                case 5:  // KILLS
                    query = Acore::StringFormat(
                        "SELECT guid, player_name, total_kills, CAST(ROUND(avg_kills_per_game, 0) AS UNSIGNED) "
                        "FROM `v_hlbg_player_seasonal_stats` "
                        "WHERE season_id = {} "
                        "ORDER BY total_kills DESC LIMIT {}",
                        season, limit);
                    break;

                case 6:  // RESOURCES CAPTURED
                    query = Acore::StringFormat(
                        "SELECT guid, player_name, total_resources_captured, games_played "
                        "FROM `v_hlbg_player_seasonal_stats` "
                        "WHERE season_id = {} "
                        "ORDER BY total_resources_captured DESC LIMIT {}",
                        season, limit);
                    break;

                case 7:  // K/D RATIO
                    query = Acore::StringFormat(
                        "SELECT guid, player_name, CAST(kd_ratio * 100 AS UNSIGNED), games_played "
                        "FROM `v_hlbg_player_seasonal_stats` "
                        "WHERE season_id = {} AND total_deaths > 0 "
                        "ORDER BY kd_ratio DESC LIMIT {}",
                        season, limit);
                    break;

                default:
                    outError = "Invalid leaderboard type";
                    return false;
            }
        }
        else if (HasUnifiedStatTables())
        {
            switch (leaderboardType)
            {
                case 1:
                    query = Acore::StringFormat(
                        "SELECT p.guid, MAX(p.player_name) AS player_name, "
                        "GREATEST(0, COALESCE(SUM(p.rating_change), 0) + 1200) AS score, "
                        "SUM(CASE WHEN wh.winner_tid = p.team THEN 1 ELSE 0 END) AS extra "
                        "FROM `dc_hlbg_match_participants` p "
                        "LEFT JOIN `dc_hlbg_winner_history` wh ON p.match_id = wh.id "
                        "WHERE p.season_id = {} "
                        "GROUP BY p.guid "
                        "ORDER BY score DESC LIMIT {}",
                        season, limit);
                    break;

                case 2:
                    query = Acore::StringFormat(
                        "SELECT p.guid, MAX(p.player_name) AS player_name, "
                        "SUM(CASE WHEN wh.winner_tid = p.team THEN 1 ELSE 0 END) AS score, "
                        "COUNT(*) AS extra "
                        "FROM `dc_hlbg_match_participants` p "
                        "LEFT JOIN `dc_hlbg_winner_history` wh ON p.match_id = wh.id "
                        "WHERE p.season_id = {} "
                        "GROUP BY p.guid "
                        "ORDER BY score DESC LIMIT {}",
                        season, limit);
                    break;

                case 3:
                    query = Acore::StringFormat(
                        "SELECT p.guid, MAX(p.player_name) AS player_name, "
                        "CAST(ROUND((SUM(CASE WHEN wh.winner_tid = p.team THEN 1 ELSE 0 END) * 10000.0) / NULLIF(COUNT(*), 0), 0) AS UNSIGNED) AS score, "
                        "COUNT(*) AS extra "
                        "FROM `dc_hlbg_match_participants` p "
                        "LEFT JOIN `dc_hlbg_winner_history` wh ON p.match_id = wh.id "
                        "WHERE p.season_id = {} "
                        "GROUP BY p.guid "
                        "HAVING COUNT(*) >= 5 "
                        "ORDER BY score DESC LIMIT {}",
                        season, limit);
                    break;

                case 4:
                    query = Acore::StringFormat(
                        "SELECT p.guid, MAX(p.player_name) AS player_name, "
                        "COUNT(*) AS score, "
                        "SUM(CASE WHEN wh.winner_tid = p.team THEN 1 ELSE 0 END) AS extra "
                        "FROM `dc_hlbg_match_participants` p "
                        "LEFT JOIN `dc_hlbg_winner_history` wh ON p.match_id = wh.id "
                        "WHERE p.season_id = {} "
                        "GROUP BY p.guid "
                        "ORDER BY score DESC LIMIT {}",
                        season, limit);
                    break;

                case 5:
                    query = Acore::StringFormat(
                        "SELECT p.guid, MAX(p.player_name) AS player_name, "
                        "COALESCE(SUM(p.kills), 0) AS score, "
                        "CAST(ROUND(COALESCE(SUM(p.kills), 0) / NULLIF(COUNT(*), 0), 0) AS UNSIGNED) AS extra "
                        "FROM `dc_hlbg_match_participants` p "
                        "LEFT JOIN `dc_hlbg_winner_history` wh ON p.match_id = wh.id "
                        "WHERE p.season_id = {} "
                        "GROUP BY p.guid "
                        "ORDER BY score DESC LIMIT {}",
                        season, limit);
                    break;

                case 6:
                    query = Acore::StringFormat(
                        "SELECT p.guid, MAX(p.player_name) AS player_name, "
                        "COALESCE(SUM(p.resources_captured), 0) AS score, "
                        "COUNT(*) AS extra "
                        "FROM `dc_hlbg_match_participants` p "
                        "LEFT JOIN `dc_hlbg_winner_history` wh ON p.match_id = wh.id "
                        "WHERE p.season_id = {} "
                        "GROUP BY p.guid "
                        "ORDER BY score DESC LIMIT {}",
                        season, limit);
                    break;

                case 7:
                    query = Acore::StringFormat(
                        "SELECT p.guid, MAX(p.player_name) AS player_name, "
                        "CAST(ROUND((COALESCE(SUM(p.kills), 0) * 100.0) / NULLIF(COALESCE(SUM(p.deaths), 0), 0), 0) AS UNSIGNED) AS score, "
                        "COUNT(*) AS extra "
                        "FROM `dc_hlbg_match_participants` p "
                        "LEFT JOIN `dc_hlbg_winner_history` wh ON p.match_id = wh.id "
                        "WHERE p.season_id = {} "
                        "GROUP BY p.guid "
                        "HAVING COALESCE(SUM(p.deaths), 0) > 0 "
                        "ORDER BY score DESC LIMIT {}",
                        season, limit);
                    break;

                default:
                    outError = "Invalid leaderboard type";
                    return false;
            }
        }
        else
        {
            outError = "No seasonal stats source available";
            return false;
        }

        return true;
    }

    static bool ReadSeasonalLeaderboard(QueryResult const& result,
        std::vector<LeaderboardEntry>& outEntries, std::string& outError)
    {
        if (!result)
        {
            outError = "No data available";
            return false;
        }

        uint32 rank = 1;
        do
        {
            Field* fields = result->Fetch();

            LeaderboardEntry entry;
            entry.rank = rank++;
            entry.playerGuid = fields[0].Get<uint32>();
            entry.playerName = fields[1].Get<std::string>();
            entry.score = fields[2].Get<uint32>();
            entry.extra = fields[3].Get<uint32>();

            outEntries.push_back(entry);
        } while (result->NextRow());

        return true;
    }

    // One board query per (type, season) at HLBG_LEADERBOARD_MAX_LIMIT; every requested limit is
    // cut from it. A failure ("No data available") is cached the same way: an empty season or a
    // varied limit used to miss the cache and rerun the aggregate synchronously on every request.
    struct CachedLeaderboardEntries
    {
        bool ok = false;
        std::vector<LeaderboardEntry> entries;
        std::string error;
        uint64 expiresAtMs = 0;
    };

    // A request waiting for its board while the query runs.
    struct PendingLeaderboardRequest
    {
        ObjectGuid playerGuid;
        uint32 limit = 0;
        std::string requestToken;
    };

    // Both keyed by MakeLeaderboardCacheKey and guarded by s_responseCacheMutex.
    static std::unordered_map<uint64, CachedLeaderboardEntries> s_cachedLeaderboardEntries;
    static std::unordered_map<uint64, std::vector<PendingLeaderboardRequest>> s_pendingLeaderboardRequests;

    static std::string BuildSeasonalLeaderboardResponse(
        uint32 leaderboardType,
        uint32 season,
        std::vector<LeaderboardEntry> const& entries,
        uint32 limit)
    {
        std::size_t const count = std::min<std::size_t>(entries.size(), limit);

        std::string jsonEntries = "[";
        for (size_t i = 0; i < count; ++i)
        {
            if (i > 0)
                jsonEntries += ",";

            jsonEntries += Acore::StringFormat(
                "{{\"rank\":{},\"guid\":{},\"name\":\"{}\",\"score\":{},\"extra\":{}}}",
                entries[i].rank,
                entries[i].playerGuid,
                JsonEscape(entries[i].playerName),
                entries[i].score,
                entries[i].extra);
        }
        jsonEntries += "]";

        return Acore::StringFormat(
            "{{\"leaderboardType\":{},\"season\":{},\"entries\":{}}}",
            leaderboardType,
            season,
            jsonEntries);
    }

    static void SendSeasonalLeaderboard(
        Player* player,
        uint32 leaderboardType,
        uint32 season,
        CachedLeaderboardEntries const& board,
        uint32 limit,
        std::string const& requestToken)
    {
        if (!board.ok)
        {
            SendHlbgError(player, board.error);
            return;
        }

        std::string const response = BuildSeasonalLeaderboardResponse(leaderboardType, season,
            board.entries, limit);

        Message packet(Module::HINTERLAND, SMSG_LEADERBOARD_DATA);
        packet.Add(response);
        packet.Send(player);

        SendStatsResponseEnvelope(player, SMSG_LEADERBOARD_DATA,
            StatsFeature::LEADERBOARD, response, requestToken);
    }

    // Keeps a finished board and answers everyone who asked for it meanwhile.
    static void FinishSeasonalLeaderboard(uint32 leaderboardType, uint32 season,
        CachedLeaderboardEntries board)
    {
        uint64 const cacheKey = MakeLeaderboardCacheKey(leaderboardType, season);
        std::vector<PendingLeaderboardRequest> waiting;
        {
            std::lock_guard<std::mutex> lock(s_responseCacheMutex);
            board.expiresAtMs = GetNowMs() + HLBG_LEADERBOARD_CACHE_TTL_MS;
            s_cachedLeaderboardEntries[cacheKey] = board;

            auto itr = s_pendingLeaderboardRequests.find(cacheKey);
            if (itr != s_pendingLeaderboardRequests.end())
            {
                waiting = std::move(itr->second);
                s_pendingLeaderboardRequests.erase(itr);
            }
        }

        for (PendingLeaderboardRequest const& request : waiting)
        {
            Player* player = ObjectAccessor::FindConnectedPlayer(request.playerGuid);
            if (player && player->GetSession())
                SendSeasonalLeaderboard(player, leaderboardType, season, board, request.limit, request.requestToken);
        }
    }

    // Answers from the cache, or reads the board in the background: the query used to run on the
    // world thread and stopped the whole server for up to a second.
    static void RequestSeasonalLeaderboard(
        Player* player,
        uint32 leaderboardType,
        uint32 season,
        uint32 limit,
        std::string const& requestToken)
    {
        // Checked before the cache so an arbitrary type cannot add keys to it.
        if (leaderboardType < 1 || leaderboardType > HLBG_LEADERBOARD_TYPE_COUNT)
        {
            SendHlbgError(player, "Invalid leaderboard type");
            return;
        }

        uint64 const cacheKey = MakeLeaderboardCacheKey(leaderboardType, season);

        CachedLeaderboardEntries board;
        bool cached = false;
        {
            std::lock_guard<std::mutex> lock(s_responseCacheMutex);
            auto itr = s_cachedLeaderboardEntries.find(cacheKey);
            if (itr != s_cachedLeaderboardEntries.end()
                && itr->second.expiresAtMs > GetNowMs())
            {
                board = itr->second;
                cached = true;
            }
            else
            {
                std::vector<PendingLeaderboardRequest>& waiting = s_pendingLeaderboardRequests[cacheKey];
                waiting.push_back({ player->GetGUID(), limit, requestToken });
                if (waiting.size() > 1)
                    return;     // the query is already on its way
            }
        }

        if (cached)
        {
            SendSeasonalLeaderboard(player, leaderboardType, season, board, limit, requestToken);
            return;
        }

        std::string query;
        if (!BuildSeasonalLeaderboardQuery(leaderboardType, season, HLBG_LEADERBOARD_MAX_LIMIT,
                query, board.error))
        {
            FinishSeasonalLeaderboard(leaderboardType, season, std::move(board));
            return;
        }

        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(query)
            .WithCallback([leaderboardType, season](QueryResult result)
        {
            CachedLeaderboardEntries loaded;
            loaded.ok = ReadSeasonalLeaderboard(result, loaded.entries, loaded.error);
            FinishSeasonalLeaderboard(leaderboardType, season, std::move(loaded));
        }));
    }

    /**
     * Query player's seasonal statistics from unified schema view
     */
    static bool QueryPlayerSeasonalStats(
        Player* player,
        uint32 season,
        std::string& outJson,
        std::string& outError)
    {
        if (!player)
        {
            outError = "Invalid player";
            return false;
        }

        uint32 playerGuid = player->GetGUID().GetCounter();

        std::string query;
        if (HasUnifiedStatTables())
        {
            // winner_tid and team both hold a TeamId (0 Alliance, 1 Horde);
            // winner_tid 2 is a draw or manual reset, which is neither a win
            // nor a loss.
            query = Acore::StringFormat(
                "SELECT "
                "CASE WHEN COUNT(*) = 0 THEN 0 ELSE GREATEST(0, COALESCE(SUM(p.rating_change), 0) + 1200) END, "
                "COALESCE(SUM(CASE WHEN wh.winner_tid = p.team THEN 1 ELSE 0 END), 0), "
                "COALESCE(SUM(CASE WHEN wh.winner_tid IN (0, 1) AND wh.winner_tid <> p.team THEN 1 ELSE 0 END), 0), "
                "COUNT(*), "
                "CASE WHEN COUNT(*) = 0 THEN 0 ELSE ROUND((SUM(CASE WHEN wh.winner_tid = p.team THEN 1 ELSE 0 END) * 100.0) / COUNT(*), 2) END, "
                "COALESCE(SUM(p.kills), 0), "
                "COALESCE(SUM(p.deaths), 0), "
                "CASE WHEN COALESCE(SUM(p.deaths), 0) = 0 THEN 0 ELSE ROUND(COALESCE(SUM(p.kills), 0) / SUM(p.deaths), 2) END, "
                "CASE WHEN COUNT(*) = 0 THEN 0 ELSE ROUND(COALESCE(SUM(p.kills), 0) / COUNT(*), 2) END, "
                "CASE WHEN COUNT(*) = 0 THEN 0 ELSE ROUND(COALESCE(SUM(p.damage_done), 0) / COUNT(*), 0) END "
                "FROM `dc_hlbg_match_participants` p "
                "LEFT JOIN `dc_hlbg_winner_history` wh ON p.match_id = wh.id "
                "WHERE p.guid = {} AND p.season_id = {}",
                playerGuid, season);
        }
        else if (HasSeasonalStatView())
        {
            query = Acore::StringFormat(
                "SELECT "
                "IFNULL(current_rating, 0), "
                "IFNULL(wins, 0), "
                "IFNULL(losses, 0), "
                "IFNULL(games_played, 0), "
                "IFNULL(win_rate, 0), "
                "IFNULL(total_kills, 0), "
                "IFNULL(total_deaths, 0), "
                "IFNULL(kd_ratio, 0), "
                "IFNULL(avg_kills_per_game, 0), "
                "IFNULL(avg_damage_per_game, 0) "
                "FROM `v_hlbg_player_seasonal_stats` "
                "WHERE guid = {} AND season_id = {}",
                playerGuid, season);
        }
        else
        {
            outError = "No seasonal stats source available";
            return false;
        }

        QueryResult result = CharacterDatabase.Query(query);
        if (!result)
        {
            // Return zero stats
            outJson = "{"
                "\"rating\":0,\"wins\":0,\"losses\":0,\"games\":0,"
                "\"winRate\":0,\"kills\":0,\"deaths\":0,\"kdRatio\":0,"
                "\"avgKills\":0,\"avgDamage\":0"
                "}";
            return true;
        }

        Field* fields = result->Fetch();

        outJson = Acore::StringFormat(
            "{{"
            "\"rating\":{},"
            "\"wins\":{},"
            "\"losses\":{},"
            "\"games\":{},"
            "\"winRate\":{:.2f},"
            "\"kills\":{},"
            "\"deaths\":{},"
            "\"kdRatio\":{:.2f},"
            "\"avgKills\":{:.2f},"
            "\"avgDamage\":{:.0f}"
            "}}",
            fields[0].Get<int32>(),
            fields[1].Get<uint32>(),
            fields[2].Get<uint32>(),
            fields[3].Get<uint32>(),
            fields[4].Get<float>(),
            fields[5].Get<uint32>(),
            fields[6].Get<uint32>(),
            fields[7].Get<float>(),
            fields[8].Get<float>(),
            fields[9].Get<float>());

        return true;
    }

    /**
     * Query player's all-time statistics from unified schema view
     */
    static bool QueryPlayerAllTimeStats(
        Player* player,
        std::string& outJson,
        std::string& outError)
    {
        if (!player)
        {
            outError = "Invalid player";
            return false;
        }

        uint32 playerGuid = player->GetGUID().GetCounter();

        std::string query;
        if (HasUnifiedStatTables())
        {
            // TeamId convention, see QueryPlayerSeasonalStats.
            query = Acore::StringFormat(
                "SELECT "
                "COUNT(*), "
                "COALESCE(SUM(CASE WHEN wh.winner_tid = p.team THEN 1 ELSE 0 END), 0), "
                "COALESCE(SUM(CASE WHEN wh.winner_tid IN (0, 1) AND wh.winner_tid <> p.team THEN 1 ELSE 0 END), 0), "
                "COALESCE(SUM(p.kills), 0), "
                "COALESCE(SUM(p.deaths), 0), "
                "CASE WHEN COALESCE(SUM(p.deaths), 0) = 0 THEN 0 ELSE ROUND(COALESCE(SUM(p.kills), 0) / SUM(p.deaths), 2) END, "
                "CASE WHEN COUNT(*) = 0 THEN 0 ELSE ROUND(COALESCE(SUM(p.kills), 0) / COUNT(*), 2) END, "
                "CASE WHEN COUNT(*) = 0 THEN 0 ELSE ROUND(COALESCE(SUM(p.damage_done), 0) / COUNT(*), 0) END "
                "FROM `dc_hlbg_match_participants` p "
                "LEFT JOIN `dc_hlbg_winner_history` wh ON p.match_id = wh.id "
                "WHERE p.guid = {}",
                playerGuid);
        }
        else
        {
            AllTimeViewColumns const& columns = GetAllTimeViewColumns();

            if (!columns.IsComplete())
            {
                LOG_ERROR("dc.hlbg",
                    "v_hlbg_player_alltime_stats is missing one or more expected columns");
                outJson = "{"
                    "\"totalMatches\":0,\"lifetimeWins\":0,\"lifetimeLosses\":0,"
                    "\"lifetimeKills\":0,\"lifetimeDeaths\":0,\"kdRatio\":0,"
                    "\"avgKills\":0,\"avgDamage\":0"
                    "}";
                return true;
            }

            query = Acore::StringFormat(
                "SELECT "
                "IFNULL({}, 0), "
                "IFNULL({}, 0), "
                "IFNULL({}, 0), "
                "IFNULL({}, 0), "
                "IFNULL({}, 0), "
                "IFNULL({}, 0), "
                "IFNULL({}, 0), "
                "IFNULL({}, 0) "
                "FROM `v_hlbg_player_alltime_stats` "
                "WHERE guid = {}",
                columns.totalMatches,
                columns.totalWins,
                columns.totalLosses,
                columns.totalKills,
                columns.totalDeaths,
                columns.kdRatio,
                columns.avgKills,
                columns.avgDamage,
                playerGuid);
        }

        QueryResult result = CharacterDatabase.Query(query);
        if (!result)
        {
            // Return zero stats
            outJson = "{"
                "\"totalMatches\":0,\"lifetimeWins\":0,\"lifetimeLosses\":0,"
                "\"lifetimeKills\":0,\"lifetimeDeaths\":0,\"kdRatio\":0,"
                "\"avgKills\":0,\"avgDamage\":0"
                "}";
            return true;
        }

        Field* fields = result->Fetch();

        outJson = Acore::StringFormat(
            "{{"
            "\"totalMatches\":{},"
            "\"lifetimeWins\":{},"
            "\"lifetimeLosses\":{},"
            "\"lifetimeKills\":{},"
            "\"lifetimeDeaths\":{},"
            "\"kdRatio\":{:.2f},"
            "\"avgKills\":{:.2f},"
            "\"avgDamage\":{:.0f}"
            "}}",
            fields[0].Get<uint32>(),
            fields[1].Get<uint32>(),
            fields[2].Get<uint32>(),
            fields[3].Get<uint32>(),
            fields[4].Get<uint32>(),
            fields[5].Get<float>(),
            fields[6].Get<float>(),
            fields[7].Get<float>());

        return true;
    }

    static bool GetCachedAllTimeStatsResponse(Player* player,
        std::string& outJson, std::string& outError)
    {
        if (!player)
        {
            outError = "Invalid player";
            return false;
        }

        uint32 const playerGuid = player->GetGUID().GetCounter();
        uint64 const nowMs = GetNowMs();

        {
            std::lock_guard<std::mutex> lock(s_responseCacheMutex);
            auto itr = s_cachedAllTimeStatsPayloads.find(playerGuid);
            if (itr != s_cachedAllTimeStatsPayloads.end()
                && itr->second.expiresAtMs > nowMs)
            {
                outJson = itr->second.response;
                return true;
            }
        }

        std::string response;
        if (!QueryPlayerAllTimeStats(player, response, outError))
            return false;

        CachedAllTimeStatsPayload payload;
        payload.response = response;
        payload.expiresAtMs = nowMs + HLBG_RESPONSE_CACHE_TTL_MS;

        std::lock_guard<std::mutex> lock(s_responseCacheMutex);
        s_cachedAllTimeStatsPayloads[playerGuid] = payload;
        outJson = payload.response;
        return true;
    }

    // =====================================================================
    // MESSAGE HANDLERS
    // =====================================================================

    // Real-time BG status handlers
    static void HandleRequestStatus(Player* player, ParsedMessage const& /*msg*/)
    {
        if (!player) return;

        AuditAddonUiTransport(player);

        if (BattlegroundHLBG* bg = GetHLBGBattleground(player))
        {
            uint32 mapId = player->GetMapId();
            uint32 timeRemaining = bg->GetTimeRemainingSeconds();
            HLBGStatus status = GetBattlegroundStatus(bg);
            if (bg->IsPlayerAfkFlagged(player))
            {
                mapId = 0u;
                timeRemaining = 0u;
                status = STATUS_NONE;
            }

            SendStatus(player, status, mapId, timeRemaining);
            SendQueueInfo(player);
            return;
        }

        uint32 mapId = player->GetMapId();
        uint32 timeRemaining = 0u;
        HLBGStatus status = IsPlayerQueuedForAddon(player) ? STATUS_QUEUED : STATUS_NONE;

        SendStatus(player, status, mapId, timeRemaining);

        // Queue UI polls CMSG_REQUEST_STATUS; mirror queue payload so clients
        // always get authoritative queue state even without an explicit 0x13 push.
        SendQueueInfo(player);
    }

    static void HandleRequestResources(Player* player, ParsedMessage const& /*msg*/)
    {
        if (!player) return;

        AuditAddonUiTransport(player);

        if (BattlegroundHLBG* bg = GetHLBGBattleground(player))
        {
            if (bg->IsPlayerAfkFlagged(player))
            {
                SendResources(player, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                return;
            }

            LiveHudMetrics metrics = CollectLiveHudMetrics(bg);
            SendResources(player,
                bg->GetResources(TEAM_ALLIANCE),
                bg->GetResources(TEAM_HORDE),
                0, 0,
                metrics.alliancePlayers,
                metrics.hordePlayers,
                metrics.alliancePlayerKills,
                metrics.hordePlayerKills,
                metrics.allianceNpcKills,
                metrics.hordeNpcKills);
            return;
        }

        SendResources(player, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    }

    static void HandleRequestObjective(Player* player, ParsedMessage const& /*msg*/)
    {
        if (!player) return;

        AuditAddonUiTransport(player);

        SendHlbgError(player, "Objectives not implemented for HLBG");
    }

    static void HandleSpectate(Player* player, ParsedMessage const& msg)
    {
        if (!player) return;

        AuditAddonUiTransport(player);

        if (IsRateLimited(player, 800))
        {
            SendRateLimitedError(player);
            return;
        }

        std::string action = "join";
        uint32 instanceId = 0;
        JsonValue json = GetJsonData(msg);
        if (!json.IsNull() && json.HasKey("action"))
            action = json["action"].AsString();
        if (!json.IsNull() && json.HasKey("instanceId"))
            instanceId = json["instanceId"].AsUInt32();

        if (action == "leave" || action == "stop")
        {
            DCHLBGSpectator::StopSpectating(player);
            return;
        }

        std::string error;
        if (!DCHLBGSpectator::StartSpectating(player, instanceId, error))
        {
            ChatHandler(player->GetSession()).PSendSysMessage(
                "|cffff0000[HLBG Spectator]|r {}", error);
            return;
        }

        // Seed the HUD immediately; further pushes come from the core loop.
        DCSpectator::Registry::Get().SendLiveSnapshot(player);
    }

    static void HandleQuickQueue(Player* player, ParsedMessage const& /*msg*/)
    {
        if (!player) return;

        AuditAddonUiTransport(player);

        if (IsRateLimited(player, 800))
        {
            SendRateLimitedError(player);
            return;
        }

        if (!TryQueueViaBattlemasterOpcode(player))
            ChatHandler(player->GetSession()).SendNotification("HLBG battleground queue is unavailable.");

        SendQueueInfo(player);
    }

    static void HandleLeaveQueue(Player* player, ParsedMessage const& /*msg*/)
    {
        if (!player) return;

        AuditAddonUiTransport(player);

        if (IsRateLimited(player, 800))
        {
            SendRateLimitedError(player);
            return;
        }

        if (!TryLeaveViaBattlefieldPortOpcode(player))
            ChatHandler(player->GetSession()).SendNotification("HLBG battleground queue is unavailable.");

        SendQueueInfo(player);
    }

    // Leaderboard and stats handlers
    static void HandleGetLeaderboard(Player* player, ParsedMessage const& msg)
    {
        if (!player) return;

        AuditAddonUiTransport(player);

        if (IsRateLimited(player, 800))
        {
            SendRateLimitedError(player);
            return;
        }

        uint32 leaderboardType = 1;
        uint32 season = 0;
        uint32 limit = 100;

        // Accept either positional args (preferred) or a JSON blob (legacy).
        // Positional: leaderboardType|season|limit
        if (msg.GetDataCount() >= 1)
            leaderboardType = msg.GetUInt32(0);
        if (msg.GetDataCount() >= 2)
            season = msg.GetUInt32(1);
        if (msg.GetDataCount() >= 3)
            limit = msg.GetUInt32(2);

        // Legacy JSON: data may be {..} or J|{..}
        std::string data = msg.GetString(0);
        if (data == "J")
            data = msg.GetString(1);

        if (!data.empty() && data[0] == '{')
        {
            if (data.find("\"leaderboardType\"") != std::string::npos)
            {
                int val = 0;
                if (sscanf(data.c_str(), "{\"leaderboardType\":%d", &val) == 1 || sscanf(data.c_str(), "\"leaderboardType\":%d", &val) == 1)
                    leaderboardType = val;
            }
            if (data.find("\"season\"") != std::string::npos)
            {
                int val = 0;
                if (sscanf(data.c_str(), "\"season\":%d", &val) == 1)
                    season = val;
            }
            if (data.find("\"limit\"") != std::string::npos)
            {
                int val = 100;
                if (sscanf(data.c_str(), "\"limit\":%d", &val) == 1)
                    limit = val;
            }
        }

        season = ClampRequestedSeason(season);
        limit = std::clamp<uint32>(limit, 1u, HLBG_LEADERBOARD_MAX_LIMIT);

        RequestSeasonalLeaderboard(player, leaderboardType, season, limit, ExtractStatsRequestToken(data));
    }

    static void HandleGetPlayerStats(Player* player, ParsedMessage const& msg)
    {
        if (!player) return;

        AuditAddonUiTransport(player);

        if (IsRateLimited(player, 800))
        {
            SendRateLimitedError(player);
            return;
        }

        uint32 season = 0;

        // Preferred positional: season
        if (msg.GetDataCount() >= 1)
            season = msg.GetUInt32(0);

        // Legacy JSON: data may be {..} or J|{..}
        std::string data = msg.GetString(0);
        if (data == "J")
            data = msg.GetString(1);

        if (!data.empty() && data[0] == '{')
        {
            if (data.find("\"season\"") != std::string::npos)
            {
                int val = 0;
                if (sscanf(data.c_str(), "\"season\":%d", &val) == 1)
                    season = val;
            }
        }

        season = ClampRequestedSeason(season);

        std::string const requestToken = ExtractStatsRequestToken(data);

        std::string statsJson;
        std::string error;

        if (!QueryPlayerSeasonalStats(player, season, statsJson, error))
        {
            SendHlbgError(player, error);
            return;
        }

        Message packet(Module::HINTERLAND, SMSG_PLAYER_STATS);
        packet.Add(statsJson);
        packet.Send(player);

        SendStatsResponseEnvelope(player, SMSG_PLAYER_STATS,
            StatsFeature::PLAYER_STATS, statsJson, requestToken);
    }

    static void HandleGetAllTimeStats(Player* player, ParsedMessage const& msg)
    {
        if (!player) return;

        AuditAddonUiTransport(player);

        if (IsRateLimited(player, 800))
        {
            SendRateLimitedError(player);
            return;
        }

        // Legacy JSON: data may be {..} or J|{..}; only consulted for an
        // optional requestToken echo.
        std::string data = msg.GetString(0);
        if (data == "J")
            data = msg.GetString(1);
        std::string const requestToken = ExtractStatsRequestToken(data);

        std::string statsJson;
        std::string error;

        if (!GetCachedAllTimeStatsResponse(player, statsJson, error))
        {
            SendHlbgError(player, error);
            return;
        }

        Message packet(Module::HINTERLAND, SMSG_ALLTIME_STATS);
        packet.Add(statsJson);
        packet.Send(player);

        SendStatsResponseEnvelope(player, SMSG_ALLTIME_STATS,
            StatsFeature::ALLTIME_STATS, statsJson, requestToken);
    }

    struct NativeLiveSnapshotRequestContext
    {
        std::string action = "client";
        std::string token;
        std::string rawReason = "client";
    };

    static NativeLiveSnapshotRequestContext BuildNativeLiveSnapshotRequestContext(
        std::string const& rawReason)
    {
        NativeLiveSnapshotRequestContext requestContext;

        if (!rawReason.empty())
        {
            requestContext.action = rawReason;
            requestContext.rawReason = rawReason;
        }

        std::string::size_type const tokenSeparator =
            requestContext.rawReason.find('|');
        if (tokenSeparator != std::string::npos)
        {
            requestContext.action = tokenSeparator > 0
                ? requestContext.rawReason.substr(0, tokenSeparator)
                : "client";

            if (tokenSeparator + 1 < requestContext.rawReason.size())
                requestContext.token = requestContext.rawReason.substr(
                    tokenSeparator + 1);
        }

        if (requestContext.action.empty())
            requestContext.action = "client";

        return requestContext;
    }

    static NativeLiveSnapshotRequestContext ParseNativeLiveSnapshotReason(
        WorldPacket const& packet, bool& parseOk)
    {
        parseOk = true;

        if (packet.size() == 0)
            return BuildNativeLiveSnapshotRequestContext("client");

        WorldPacket nativePacket(packet);
        nativePacket.rpos(0);

        std::string reason = "client";

        try
        {
            nativePacket >> reason;
        }
        catch (ByteBufferException const&)
        {
            parseOk = false;
            reason = "client";
        }

        if (reason.empty())
            reason = "client";

        return BuildNativeLiveSnapshotRequestContext(reason);
    }

    static bool HandleNativeLiveSnapshotRequest(Player* player,
        NativeLiveSnapshotRequestContext const& requestContext)
    {
        if (!player)
            return false;

        if (!ResolveLiveSnapshotTransport(player).UsesNative())
            return false;

        auto sendSnapshot = [player, &requestContext]()
        {
            if (BattlegroundHLBG* bg = GetHLBGBattleground(player))
            {
                SendNativeLiveSnapshot(player,
                    BuildNativeLiveSnapshotPayload(player, bg, 40u,
                        &requestContext.action, &requestContext.token));
                return true;
            }

            SendNativeLiveSnapshot(player,
                BuildNativeLiveSnapshotPayload(player,
                    GetActiveHLBG(player), 40u, &requestContext.action,
                    &requestContext.token));
            return true;
        };

        if (requestContext.action == "queue_join")
        {
            if (IsRateLimited(player, 800))
            {
                SendRateLimitedError(player);
                return sendSnapshot();
            }

            if (!TryQueueViaBattlemasterOpcode(player))
                ChatHandler(player->GetSession()).SendNotification("HLBG battleground queue is unavailable.");

            return sendSnapshot();
        }

        if (requestContext.action == "queue_leave")
        {
            if (IsRateLimited(player, 800))
            {
                SendRateLimitedError(player);
                return sendSnapshot();
            }

            if (!TryLeaveViaBattlefieldPortOpcode(player))
                ChatHandler(player->GetSession()).SendNotification("HLBG battleground queue is unavailable.");

            return sendSnapshot();
        }

        return sendSnapshot();
    }

    // =====================================================================
    // HANDLER REGISTRATION
    // =====================================================================

    void RegisterHandlers()
    {
        LoadConfig();
        if (!s_enabled)
        {
            LOG_INFO("dc.addon", "HLBG unified handler disabled by config");
            return;
        }

        // Real-time BG handlers
        DC_REGISTER_HANDLER(Module::HINTERLAND, CMSG_REQUEST_STATUS, HandleRequestStatus);
        DC_REGISTER_HANDLER(Module::HINTERLAND, CMSG_REQUEST_RESOURCES, HandleRequestResources);
        DC_REGISTER_HANDLER(Module::HINTERLAND, CMSG_REQUEST_OBJECTIVE, HandleRequestObjective);
        DC_REGISTER_HANDLER(Module::HINTERLAND, CMSG_QUICK_QUEUE, HandleQuickQueue);
        DC_REGISTER_HANDLER(Module::HINTERLAND, CMSG_LEAVE_QUEUE, HandleLeaveQueue);
        DC_REGISTER_HANDLER(Module::HINTERLAND, CMSG_SPECTATE, HandleSpectate);

        // Legacy/extended requests intentionally no longer registered.
        // (Stats/history moved to DC-Leaderboards to avoid duplicated code + transfers.)

        // Leaderboard and stats handlers (JSON-based)
        DC_REGISTER_HANDLER(Module::HINTERLAND, CMSG_GET_LEADERBOARD, HandleGetLeaderboard);
        DC_REGISTER_HANDLER(Module::HINTERLAND, CMSG_GET_PLAYER_STATS, HandleGetPlayerStats);
        DC_REGISTER_HANDLER(Module::HINTERLAND, CMSG_GET_ALLTIME_STATS, HandleGetAllTimeStats);

        LOG_INFO("dc.addon", "HLBG unified handler registered with {} support",
            "real-time + leaderboards + unified schema");
    }

    class HLBGLiveNativeServerScript : public ServerScript
    {
    public:
        HLBGLiveNativeServerScript()
            : ServerScript("HLBGLiveNativeServerScript",
                { SERVERHOOK_CAN_PACKET_RECEIVE })
        {
        }

    private:
        bool CanPacketReceive(WorldSession* session,
            WorldPacket const& packet) override
        {
            if (packet.GetOpcode() != BridgeOpcode::CMSG_REQUEST_LIVE_SNAPSHOT)
                return true;

            if (!session)
                return false;

            Player* player = session->GetPlayer();
            if (!player || !player->IsInWorld())
                return false;

            bool parseOk = true;
            NativeLiveSnapshotRequestContext requestContext =
                ParseNativeLiveSnapshotReason(packet, parseOk);
            bool handled = HandleNativeLiveSnapshotRequest(player,
                requestContext);
            std::string preview = "reason=" + requestContext.rawReason;
            DCAddon::AuditNativeC2SRequest(player, Module::HINTERLAND, 0,
                BridgeOpcode::CMSG_REQUEST_LIVE_SNAPSHOT, packet.size(),
                preview, handled,
                handled ? std::string() : "Native HLBG live snapshot unavailable",
                handled ? (parseOk ? std::string() : "native_bad_format")
                    : "native_transport_denied",
                handled ? (parseOk ? std::string()
                    : "Malformed native HLBG live snapshot request")
                    : "Native HLBG live snapshot request rejected");
            return false;
        }
    };

}  // namespace HLBG
}  // namespace DCAddon

// Register the unified HLBG addon handler. Loaded exclusively through
// AddDCAddonExtensionScripts() - do not also register a legacy alias in
// dc_script_loader.cpp, or every live-snapshot packet is handled twice.
void AddSC_dc_addon_hlbg()
{
    DCAddon::HLBG::RegisterHandlers();
    new DCAddon::HLBG::HLBGLiveNativeServerScript();
}

// ============================================================================
// Chat-prefixed addon fallback handlers (moved from DC/HinterlandBG/hlbg_addon.cpp)
// These are called by the centralized .hlbg command table in src/server/scripts/Commands/cs_hl_bg.cpp
// ============================================================================

namespace HLBGAddonFallback
{
    using namespace HinterlandBGConstants;

    static std::string EscapeJson(std::string const& in)
    {
        return DarkChaos::CrossSystem::Utils::EscapeJson(in);
    }

    static BattlegroundHLBG* GetActiveHLBG(Player* preferredPlayer = nullptr)
    {
        return HLBGService::Instance().GetActiveBattleground(preferredPlayer);
    }

    static std::string NowTimestamp()
    {
        return DarkChaos::CrossSystem::Utils::FormatLocalTimestamp();
    }

    static std::string BuildLiveJson(uint32 matchStart, uint32 a, uint32 h)
    {
        std::ostringstream ss;
        ss << '{'
           << "\"ts\":\"" << EscapeJson(NowTimestamp()) << "\",";
        ss << "\"matchStart\":" << matchStart << ',';
        ss << "\"A\":" << a << ',';
        ss << "\"H\":" << h;
        ss << '}';
        return ss.str();
    }

    // (History/stats helpers removed; use DC-Leaderboards instead.)

    static std::string BuildLivePlayersJson(BattlegroundHLBG* bg, uint32 limit = 40)
    {
        if (!bg)
            return "[]";

        struct Row { std::string name; std::string team; uint32 score; uint32 hk; uint8 cls; int8 subgroup; };
        std::vector<Row> rows;
        for (auto const& playerEntry : bg->GetPlayers())
        {
            Player* p = playerEntry.second;
            if (!p)
                continue;
            Row r;
            r.name = p->GetName();
            r.team = (p->GetBgTeamId() == TEAM_ALLIANCE) ? "A" : "H";
            r.score = bg->GetPlayerContributionScore(p->GetGUID());
            r.hk = bg->GetPlayerHKDelta(p);
            r.cls = p->getClass();
            r.subgroup = p->GetSubGroup();
            rows.push_back(r);
        }

        std::sort(rows.begin(), rows.end(), [](Row const& a, Row const& b) { return a.score > b.score; });
        if (rows.size() > limit)
            rows.resize(limit);

        std::ostringstream ss;
        ss << '[';
        bool first = true;
        std::string ts = EscapeJson(NowTimestamp());
        uint32 mid = bg->GetMatchStartEpoch();
        for (Row const& r : rows)
        {
            if (!first)
                ss << ',';
            first = false;
            ss << '{'
               << "\"name\":\"" << EscapeJson(r.name) << "\",";
            ss << "\"team\":\"" << r.team << "\",";
            ss << "\"score\":" << r.score << ',';
            ss << "\"hk\":" << r.hk << ',';
            ss << "\"class\":" << (unsigned)r.cls << ',';
            ss << "\"sub\":" << (int)r.subgroup << ',';
            ss << "\"ts\":\"" << ts << "\",";
            ss << "\"matchStart\":" << mid;
            ss << '}';
        }
        ss << ']';
        return ss.str();
    }
}

bool HandleHLBGLive(ChatHandler* handler, char const* args)
{
    if (!handler || !handler->GetSession())
        return false;
    Player* player = handler->GetSession()->GetPlayer();
    if (!player)
        return false;

    BattlegroundHLBG* bg = HLBGAddonFallback::GetActiveHLBG(player);
    if (!bg)
    {
        ChatHandler(player->GetSession()).SendSysMessage("[HLBG_LIVE_JSON] {\"A\":0,\"H\":0,\"matchStart\":0}");
        return true;
    }

    uint32 a = bg->GetResources(TEAM_ALLIANCE);
    uint32 h = bg->GetResources(TEAM_HORDE);
    uint32 ms = bg->GetMatchStartEpoch();
    std::string jsonAH = HLBGAddonFallback::BuildLiveJson(ms, a, h);
    ChatHandler(player->GetSession()).SendSysMessage((std::string("[HLBG_LIVE_JSON] ") + jsonAH).c_str());

    bool wantPlayers = false;
    if (args && *args)
    {
        std::string v(args);
        std::transform(v.begin(), v.end(), v.begin(), [](unsigned char c) { return (char)std::tolower(c); });
        wantPlayers = (v.find("players") != std::string::npos);
    }
    if (wantPlayers)
    {
        std::string rows = HLBGAddonFallback::BuildLivePlayersJson(bg);
        ChatHandler(player->GetSession()).SendSysMessage((std::string("[HLBG_LIVE_PLAYERS_JSON] ") + rows).c_str());
    }
    return true;
}

bool HandleHLBGWarmup(ChatHandler* handler, char const* args)
{
    if (!handler || !handler->GetSession())
        return false;
    Player* player = handler->GetSession()->GetPlayer();
    if (!player)
        return false;
    std::string text = args ? std::string(args) : std::string();
    if (text.empty())
        text = "";
    std::string msg = std::string("[HLBG_WARMUP] ") + text;
    ChatHandler(player->GetSession()).SendSysMessage(msg.c_str());
    return true;
}

bool HandleHLBGResults(ChatHandler* handler, char const* /*args*/)
{
    if (!handler || !handler->GetSession())
        return false;
    Player* player = handler->GetSession()->GetPlayer();
    if (!player)
        return false;

    BattlegroundHLBG* bg = HLBGAddonFallback::GetActiveHLBG(player);
    std::string winner = "Draw";
    uint32 a = 0, h = 0, dur = 0, affix = 0, affix2 = 0, affix3 = 0;
    std::string affixText;
    TeamId w = HLBGService::Instance().GetLastWinnerTeamId();
    winner = (w == TEAM_ALLIANCE) ? "Alliance" : ((w == TEAM_HORDE) ? "Horde" : "Draw");
    if (bg)
    {
        a = bg->GetResources(TEAM_ALLIANCE);
        h = bg->GetResources(TEAM_HORDE);
        dur = bg->GetCurrentMatchDurationSeconds();
        affix = bg->GetActiveAffixCode(0u);
        affix2 = bg->GetActiveAffixCode(1u);
        affix3 = bg->GetActiveAffixCode(2u);

        bool first = true;
        for (uint32 affixCode : { affix, affix2, affix3 })
        {
            if (!affixCode)
                continue;

            if (!first)
                affixText += ", ";

            first = false;
            affixText += HinterlandBGConstants::GetAffixName(static_cast<uint8>(affixCode));
        }
    }

    std::ostringstream ss;
    ss << '{' << "\"winner\":\"" << winner << "\",";
    ss << "\"A\":" << a << ',';
    ss << "\"H\":" << h << ',';
    ss << "\"affix\":" << affix << ',';
    ss << "\"affix2\":" << affix2 << ',';
    ss << "\"affix3\":" << affix3 << ',';
    ss << "\"affixText\":\"" << affixText << "\",";
    ss << "\"duration\":" << dur;
    ss << '}';
    ChatHandler(player->GetSession()).SendSysMessage((std::string("[HLBG_RESULTS_JSON] ") + ss.str()).c_str());
    return true;
}

bool HandleHLBGHistoryUI(ChatHandler* handler, char const* args)
{
    if (!handler || !handler->GetSession())
        return false;
    Player* player = handler->GetSession()->GetPlayer();
    if (!player)
        return false;

    (void)player;
    (void)args;
    handler->SendSysMessage("HLBG: history UI is deprecated. Use /leaderboard.");
    return true;
}

bool HandleHLBGStatsUI(ChatHandler* handler, char const* args)
{
    // Deprecated: stats UI moved to DC-Leaderboards (/leaderboard).
    if (!handler || !handler->GetSession())
        return false;
    Player* player = handler->GetSession()->GetPlayer();
    if (!player)
        return false;

    (void)player;
    (void)args;
    handler->SendSysMessage("HLBG: stats UI is deprecated. Use /leaderboard.");
    return true;
}

bool HandleHLBGQueueJoin(ChatHandler* handler, char const* /*args*/)
{
    if (!handler || !handler->GetSession())
        return false;
    Player* player = handler->GetSession()->GetPlayer();
    if (!player)
        return false;

    if (DCAddon::HLBG::QueueViaBattlemasterForAddon(player))
        return true;

    handler->SendSysMessage("HLBG: battleground queue unavailable");
    return true;
}

bool HandleHLBGQueueLeave(ChatHandler* handler, char const* /*args*/)
{
    if (!handler || !handler->GetSession())
        return false;
    Player* player = handler->GetSession()->GetPlayer();
    if (!player)
        return false;

    if (DCAddon::HLBG::LeaveViaBattlegroundQueueForAddon(player))
        return true;

    handler->SendSysMessage("HLBG: battleground queue unavailable");
    return true;
}

bool HandleHLBGQueueStatus(ChatHandler* handler, char const* /*args*/)
{
    if (!handler || !handler->GetSession())
        return false;
    Player* player = handler->GetSession()->GetPlayer();
    if (!player)
        return false;

    if (DCAddon::HLBG::IsBattlegroundQueueActiveForAddon())
    {
        handler->SendSysMessage(DCAddon::HLBG::BuildQueueStatusSummary(player).c_str());
        return true;
    }

    handler->SendSysMessage("HLBG: battleground queue unavailable");
    return true;
}
