/*
 * Dark Chaos - Group Finder Addon Module Handler
 * ===============================================
 *
 * Handles DC|GRPF|... messages for Group Finder system.
 * Supports M+ group finding, Raid Finder, and difficulty switching.
 *
 * Copyright (C) 2024-2025 Dark Chaos Development Team
 */

#include "Common.h"
#include "dc_addon_namespace.h"
#include "dc_addon_utils.h"
#include "ScriptMgr.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "dc_addon_groupfinder_mgr.h"
#include "Group.h"
#include "InstancePackets.h"
#include "WorldSession.h"
#include "DatabaseEnv.h"
#include "Config.h"
#include "Log.h"
#include "GameTime.h"
#include "DBCEnums.h"
#include "CharacterCache.h"
#include "dc_addon_groupfinder.h"
#include "dc_addon_matchmaking.h"
#include "DC/MythicPlus/dc_mythicplus_spectator.h"
#include "DC/Spectator/dc_spectator_core.h"

#include <algorithm>
#include <mutex>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include "dc_update_profiler.h"

namespace DCAddon
{
namespace GroupFinder
{
    // ========================================================================
    // PUBLIC API
    // ========================================================================

    void SendOpenGroupFinder(Player* player)
    {
        if (!player)
            return;

        Message(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_OPEN_UI)
            .Send(player);
    }

    // ========================================================================
    // JSON HELPER FUNCTIONS
    // ========================================================================

    // Helper to safely get int from JSON with default value
    inline int32 JsonGetInt(JsonValue const& json, std::string const& key, int32 defaultVal = 0)
    {
        return json[key].IsNumber() ? json[key].AsInt32() : defaultVal;
    }

    // Helper to safely get uint32 from JSON with default value
    inline uint32 JsonGetUInt(JsonValue const& json, std::string const& key, uint32 defaultVal = 0)
    {
        return json[key].IsNumber() ? json[key].AsUInt32() : defaultVal;
    }

    // Helper to safely get string from JSON with default value
    inline std::string JsonGetString(JsonValue const& json, std::string const& key, std::string const& defaultVal = "")
    {
        return json[key].IsString() ? json[key].AsString() : defaultVal;
    }

    // Helper to safely get bool from JSON with default value
    inline bool JsonGetBool(JsonValue const& json, std::string const& key, bool defaultVal = false)
    {
        return json[key].IsBool() ? json[key].AsBool() : defaultVal;
    }

    static std::string CategoryFromListingType(uint8 listingType);
    static std::string DifficultyNameFromListing(uint8 listingType,
        uint8 difficulty, uint32 mapId);

    namespace
    {
        constexpr uint64 GROUP_FINDER_SEARCH_CACHE_TTL_MS = 1000;
        // The cache key is made of client-chosen filter values, so the map is
        // swept and capped on insert -- nothing else ever removes an entry.
        constexpr std::size_t GROUP_FINDER_SEARCH_CACHE_MAX_ENTRIES = 64;

        // Scheduled events: furthest ahead one can be planned, and the largest
        // signup list (a full raid). Both used to be taken from the request
        // as-is; a far-future event never expires out of everyone's list.
        constexpr time_t GROUP_FINDER_EVENT_MAX_LEAD_SECONDS = 30 * DAY;
        constexpr uint8 GROUP_FINDER_EVENT_MAX_SIGNUPS = MAXRAIDSIZE;

        // One scheduled-event creation in flight per player. The per-player
        // cap is an async COUNT with the INSERT in its callback, so a burst of
        // requests all read the same count and all inserted.
        std::mutex sEventCreateMutex;
        std::unordered_set<uint32> sEventCreatesInFlight;

        bool BeginEventCreate(uint32 guidLow)
        {
            std::lock_guard<std::mutex> lock(sEventCreateMutex);
            return sEventCreatesInFlight.insert(guidLow).second;
        }

        void EndEventCreate(uint32 guidLow)
        {
            std::lock_guard<std::mutex> lock(sEventCreateMutex);
            sEventCreatesInFlight.erase(guidLow);
        }

        // Recomputes an event's signup count from its active rows, then moves
        // it between open and full to match. Replaces the old +1/-1 updates,
        // which drifted on every failed insert and every repeated cancel --
        // a signup/cancel/signup loop could fill any event on its own.
        void AppendEventSignupRecount(CharacterDatabaseTransaction trans, uint32 eventId)
        {
            trans->Append(
                "UPDATE dc_group_finder_scheduled_events SET current_signups = LEAST(255, "
                "(SELECT COUNT(*) FROM dc_group_finder_event_signups WHERE event_id = {} AND status IN (0, 1))) "
                "WHERE id = {}",
                eventId, eventId);
            trans->Append(
                "UPDATE dc_group_finder_scheduled_events SET status = CASE "
                "WHEN status = 1 AND current_signups >= max_signups THEN 2 "
                "WHEN status = 2 AND current_signups < max_signups THEN 1 "
                "ELSE status END WHERE id = {}",
                eventId);
        }

        struct SearchListingsCacheKey
        {
            std::string category;
            uint8 listingType = 0;
            uint32 dungeonId = 0;
            uint8 minLevel = 0;
            uint8 maxLevel = 0;
            uint16 minRating = 0;

            bool operator==(SearchListingsCacheKey const& other) const
            {
                return category == other.category
                    && listingType == other.listingType
                    && dungeonId == other.dungeonId
                    && minLevel == other.minLevel
                    && maxLevel == other.maxLevel
                    && minRating == other.minRating;
            }
        };

        struct SearchListingsCacheKeyHash
        {
            size_t operator()(SearchListingsCacheKey const& key) const
            {
                size_t hash = std::hash<std::string>{}(key.category);
                hash ^= static_cast<size_t>(key.listingType) + 0x9e3779b9u + (hash << 6) + (hash >> 2);
                hash ^= static_cast<size_t>(key.dungeonId) + 0x9e3779b9u + (hash << 6) + (hash >> 2);
                hash ^= static_cast<size_t>(key.minLevel) + 0x9e3779b9u + (hash << 6) + (hash >> 2);
                hash ^= static_cast<size_t>(key.maxLevel) + 0x9e3779b9u + (hash << 6) + (hash >> 2);
                hash ^= static_cast<size_t>(key.minRating) + 0x9e3779b9u + (hash << 6) + (hash >> 2);
                return hash;
            }
        };

        struct CachedSearchListingsPayload
        {
            uint64 expiresAtMs = 0;
            std::string encodedJson;
        };

        std::mutex sSearchListingsCacheMutex;
        std::unordered_map<SearchListingsCacheKey, CachedSearchListingsPayload,
            SearchListingsCacheKeyHash> sSearchListingsPayloads;

        uint64 GetGroupFinderSearchCacheNowMs()
        {
            return GameTime::GetGameTimeMS().count();
        }

        void InvalidateSearchListingsCache()
        {
            std::lock_guard<std::mutex> lock(sSearchListingsCacheMutex);
            sSearchListingsPayloads.clear();
        }

        void SendSpectateListEmpty(Player* player)
        {
            // Mythic+ spectating can be disabled on its own; HLBG matches and
            // duels in "sessions" stay watchable.
            JsonMessage(Module::GROUP_FINDER,
                Opcode::GroupFinder::SMSG_SPECTATE_LIST)
                .Set("runs", "[]")
                .Set("count", 0)
                .Set("sessions", sSpectatorRegistry.BuildListings(player).Encode())
                .Send(player);
        }

        uint32 GetPublicSpectateRunId(DCMythicSpectator::SpectateableRun const& run)
        {
            return run.runId != 0 ? run.runId : run.instanceId;
        }

        std::string FormatSpectateTimer(uint32 seconds)
        {
            uint32 minutes = seconds / 60;
            uint32 remainingSeconds = seconds % 60;

            std::ostringstream ss;
            if (minutes >= 60)
            {
                uint32 hours = minutes / 60;
                minutes %= 60;
                ss << hours << ":";
            }

            ss << std::setw(2) << std::setfill('0') << minutes
                << ":" << std::setw(2) << remainingSeconds;
            return ss.str();
        }

        bool ResolveRuntimeSpectateRun(uint32 publicRunId,
            DCMythicSpectator::SpectateableRun& outRun)
        {
            auto runs = DCMythicSpectator::MythicSpectatorManager::Get().GetSpectateableRuns();
            for (DCMythicSpectator::SpectateableRun const& run : runs)
            {
                uint32 runtimeRunId = GetPublicSpectateRunId(run);
                if (runtimeRunId == publicRunId || run.instanceId == publicRunId)
                {
                    outRun = run;
                    return true;
                }
            }

            return false;
        }

        std::string BuildSearchListingsJson(
            std::string const& category,
            uint8 listingType,
            std::vector<GroupFinderListing> const& results)
        {
            JsonValue groupsArray;
            groupsArray.SetArray();

            for (GroupFinderListing const& listing : results)
            {
                JsonValue group;
                group.SetObject();

                std::string leaderName = "Unknown";
                sCharacterCache->GetCharacterNameByGuid(
                    ObjectGuid::Create<HighGuid::Player>(listing.leaderGuid),
                    leaderName);

                std::string listingCategory = !category.empty()
                    ? category
                    : CategoryFromListingType(listing.listingType);

                group.Set("id", JsonValue(static_cast<int32>(listing.id)));
                group.Set("leaderGuid", JsonValue(static_cast<int32>(listing.leaderGuid)));
                group.Set("dungeonId", JsonValue(static_cast<int32>(listing.dungeonId)));
                group.Set("dungeon", JsonValue(listing.dungeonName));
                group.Set("dungeonName", JsonValue(listing.dungeonName));
                group.Set("raid", JsonValue(listing.dungeonName));
                group.Set("difficulty", JsonValue(static_cast<int32>(listing.difficulty)));
                group.Set("difficultyName", JsonValue(DifficultyNameFromListing(
                    listing.listingType, listing.difficulty, listing.dungeonId)));
                group.Set("level", JsonValue(static_cast<int32>(listing.keystoneLevel)));
                group.Set("keystoneLevel", JsonValue(static_cast<int32>(listing.keystoneLevel)));
                group.Set("minIlvl", JsonValue(static_cast<int32>(listing.minIlvl)));
                group.Set("tank", JsonValue(listing.currentTank > 0));
                group.Set("healer", JsonValue(listing.currentHealer > 0));
                group.Set("dps", JsonValue(static_cast<int32>(listing.currentDps)));
                group.Set("needTank", JsonValue(static_cast<int32>(listing.needTank)));
                group.Set("needHealer", JsonValue(static_cast<int32>(listing.needHealer)));
                group.Set("needDps", JsonValue(static_cast<int32>(listing.needDps)));
                group.Set("spots", JsonValue(static_cast<int32>(
                    listing.needTank + listing.needHealer + listing.needDps)));
                group.Set("note", JsonValue(listing.note));
                group.Set("progress", JsonValue(listing.note));
                group.Set("type", JsonValue(static_cast<int32>(listing.listingType)));
                group.Set("category", JsonValue(listingCategory));
                group.Set("leader", JsonValue(leaderName));
                groupsArray.Push(group);
            }

            JsonValue payload;
            payload.SetObject();
            payload.Set("groups", JsonValue(groupsArray.Encode()));
            payload.Set("count", JsonValue(static_cast<int32>(groupsArray.Size())));

            if (!category.empty())
                payload.Set("category", JsonValue(category));
            else if (listingType > 0)
                payload.Set("category", JsonValue(CategoryFromListingType(listingType)));

            return payload.Encode();
        }

        std::string GetCachedSearchListingsJson(
            SearchListingsCacheKey const& cacheKey,
            std::vector<GroupFinderListing> const& results)
        {
            uint64 const nowMs = GetGroupFinderSearchCacheNowMs();

            {
                std::lock_guard<std::mutex> lock(sSearchListingsCacheMutex);
                auto itr = sSearchListingsPayloads.find(cacheKey);
                if (itr != sSearchListingsPayloads.end()
                    && itr->second.expiresAtMs > nowMs)
                {
                    return itr->second.encodedJson;
                }
            }

            CachedSearchListingsPayload cacheEntry;
            cacheEntry.encodedJson = BuildSearchListingsJson(
                cacheKey.category, cacheKey.listingType, results);
            cacheEntry.expiresAtMs = nowMs + GROUP_FINDER_SEARCH_CACHE_TTL_MS;

            std::lock_guard<std::mutex> lock(sSearchListingsCacheMutex);
            if (sSearchListingsPayloads.size() >= GROUP_FINDER_SEARCH_CACHE_MAX_ENTRIES)
            {
                std::erase_if(sSearchListingsPayloads, [nowMs](auto const& entry)
                {
                    return entry.second.expiresAtMs <= nowMs;
                });

                if (sSearchListingsPayloads.size() >= GROUP_FINDER_SEARCH_CACHE_MAX_ENTRIES)
                    sSearchListingsPayloads.clear();
            }

            sSearchListingsPayloads[cacheKey] = cacheEntry;
            return cacheEntry.encodedJson;
        }
    }

    // ========================================================================
    // CONFIGURATION
    // ========================================================================

    static uint32 s_MaxListingsPerPlayer = 3;
    static uint32 s_ListingExpireMinutes = 120;
    static uint32 s_MaxApplicationsPerPlayer = 10;

    static void LoadConfig()
    {
        s_MaxListingsPerPlayer = sConfigMgr->GetOption<uint32>("DC.GroupFinder.MaxListingsPerPlayer", 3);
        s_ListingExpireMinutes = sConfigMgr->GetOption<uint32>("DC.GroupFinder.ListingExpireMinutes", 120);
        s_MaxApplicationsPerPlayer = sConfigMgr->GetOption<uint32>("DC.GroupFinder.MaxApplicationsPerPlayer", 10);
    }

    // ========================================================================
    // DUNGEON CACHE
    // ========================================================================
    //
    // dc_mplus_dungeons is a static world configuration table, but it used to
    // be re-queried from the DB on every CMSG_GET_DUNGEON_LIST request. Load it
    // once (lazily) into memory and serve every request from the cache.
    // NOTE: changes to dc_mplus_dungeons require a worldserver restart to show.

    namespace
    {
        struct DungeonCacheEntry
        {
            uint32 dungeonId = 0;
            std::string name;
            std::string shortName;
            uint32 baseTimer = 0;
            uint32 bossCount = 0;
            uint32 difficultyRating = 0;
        };

        std::mutex sDungeonCacheMutex;
        bool sDungeonCacheLoaded = false;
        std::vector<DungeonCacheEntry> sDungeonCache;
        std::string sDungeonListJson = "[]";    // pre-encoded SMSG_DUNGEON_LIST array

        // Must be called with sDungeonCacheMutex held.
        void LoadDungeonCacheLocked()
        {
            if (sDungeonCacheLoaded)
                return;

            sDungeonCacheLoaded = true;

            // One-time synchronous read of a static world config table.
            // Note: dungeon_id IS the map_id in this table.
            QueryResult result = WorldDatabase.Query(
                "SELECT dungeon_id, dungeon_name, short_name, base_timer, boss_count, difficulty_rating "
                "FROM dc_mplus_dungeons WHERE season_enabled = 1 ORDER BY dungeon_name");

            std::ostringstream dungeonArray;
            dungeonArray << "[";

            if (result)
            {
                do
                {
                    Field* fields = result->Fetch();

                    DungeonCacheEntry entry;
                    entry.dungeonId = fields[0].Get<uint32>();
                    entry.name = fields[1].Get<std::string>();
                    entry.shortName = fields[2].Get<std::string>();
                    entry.baseTimer = fields[3].Get<uint32>();
                    entry.bossCount = fields[4].Get<uint32>();
                    entry.difficultyRating = fields[5].Get<uint32>();

                    if (!sDungeonCache.empty())
                        dungeonArray << ",";

                    dungeonArray << "{";
                    dungeonArray << "\"id\":" << entry.dungeonId << ",";
                    dungeonArray << "\"name\":\"" << entry.name << "\",";
                    dungeonArray << "\"short\":\"" << entry.shortName << "\",";
                    dungeonArray << "\"timer\":" << entry.baseTimer << ",";
                    dungeonArray << "\"bosses\":" << entry.bossCount << ",";
                    dungeonArray << "\"difficulty\":" << entry.difficultyRating << ",";
                    dungeonArray << "\"mapId\":" << entry.dungeonId;  // dungeon_id IS the map_id
                    dungeonArray << "}";

                    sDungeonCache.push_back(std::move(entry));
                } while (result->NextRow());
            }

            dungeonArray << "]";
            sDungeonListJson = dungeonArray.str();

            LOG_INFO("dc.addon", "Group Finder dungeon cache loaded {} season dungeons from dc_mplus_dungeons",
                sDungeonCache.size());
        }

        // Pre-encoded dungeon list payload; outCount receives the row count.
        std::string GetDungeonListJson(uint32& outCount)
        {
            std::lock_guard<std::mutex> lock(sDungeonCacheMutex);
            LoadDungeonCacheLocked();
            outCount = static_cast<uint32>(sDungeonCache.size());
            return sDungeonListJson;
        }

        // Name lookup by dungeon_id (map id). Empty string when unknown --
        // mirrors the NULL dungeon_name the old cross-DB LEFT JOIN produced.
        std::string GetDungeonNameById(uint32 dungeonId)
        {
            std::lock_guard<std::mutex> lock(sDungeonCacheMutex);
            LoadDungeonCacheLocked();

            for (DungeonCacheEntry const& entry : sDungeonCache)
                if (entry.dungeonId == dungeonId)
                    return entry.name;

            return "";
        }
    }

    // ========================================================================
    // LISTING TYPES
    // ========================================================================

    enum ListingType : uint8
    {
        LISTING_MYTHIC_PLUS = 1,
        LISTING_RAID        = 2,
        LISTING_PVP         = 3,
        LISTING_OTHER       = 4,
        LISTING_QUEST       = 5
    };

    enum ApplicationStatus : uint8
    {
        APP_STATUS_PENDING  = 0,
        APP_STATUS_ACCEPTED = 1,
        APP_STATUS_DECLINED = 2,
        APP_STATUS_CANCELLED = 3
    };

    static uint8 ListingTypeFromCategory(std::string const& category)
    {
        if (category == "dungeon" || category == "mythic" ||
            category == "mythic+")
            return LISTING_MYTHIC_PLUS;

        if (category == "raid")
            return LISTING_RAID;

        if (category == "pvp")
            return LISTING_PVP;

        if (category == "quest")
            return LISTING_QUEST;

        if (category == "other" || category == "world")
            return LISTING_OTHER;

        return 0;
    }

    static std::string CategoryFromListingType(uint8 listingType)
    {
        switch (listingType)
        {
            case LISTING_MYTHIC_PLUS:
                return "dungeon";
            case LISTING_RAID:
                return "raid";
            case LISTING_PVP:
                return "pvp";
            case LISTING_QUEST:
                return "quest";
            case LISTING_OTHER:
                return "other";
            default:
                return "other";
        }
    }

    static std::string DifficultyNameFromListing(uint8 listingType,
        uint8 difficulty, uint32 mapId)
    {
        if (listingType == LISTING_RAID)
        {
            // A single-size raid (Map::IsSingleSizeRaid) has Normal/Heroic/Mythic at modes 0/1/2, not 10/25.
            if (IsSingleSizeRaidMap(mapId))
            {
                MapDifficulty const* mapDiff = GetMapDifficultyData(mapId, Difficulty(difficulty));
                std::string const size = mapDiff ? std::to_string(mapDiff->maxPlayers) + " " : "";
                switch (difficulty)
                {
                    case DUNGEON_DIFFICULTY_HEROIC:
                        return size + "Heroic";
                    case DUNGEON_DIFFICULTY_EPIC:
                        return size + "Mythic";
                    default:
                        return size + "Normal";
                }
            }

            switch (difficulty)
            {
                case RAID_DIFFICULTY_10MAN_NORMAL:
                    return "10 Normal";
                case RAID_DIFFICULTY_25MAN_NORMAL:
                    return "25 Normal";
                case RAID_DIFFICULTY_10MAN_HEROIC:
                    return "10 Heroic";
                case RAID_DIFFICULTY_25MAN_HEROIC:
                    return "25 Heroic";
                default:
                    return "Raid";
            }
        }

        switch (difficulty)
        {
            case DUNGEON_DIFFICULTY_HEROIC:
                return "Heroic";
            case DUNGEON_DIFFICULTY_EPIC:
                return "Mythic";
            default:
                return "Normal";
        }
    }

    // ========================================================================
    // HANDLERS: LISTING MANAGEMENT
    // ========================================================================

    // Create a new group listing
    static void HandleCreateListing(Player* player, ParsedMessage const& msg)
    {
        if (!IsJsonMessage(msg))
        {
            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                .Set("error", "Invalid request format")
                .Send(player);
            return;
        }

        auto json = GetJsonData(msg);

        std::string category = JsonGetString(json, "category", "");
        // Extract listing data
        uint8 listingType = static_cast<uint8>(JsonGetInt(json, "listingType", 0));
        if (!category.empty())
        {
            if (uint8 categoryType = ListingTypeFromCategory(category))
                listingType = categoryType;
        }

        if (listingType == 0)
            listingType = LISTING_MYTHIC_PLUS;

        uint32 dungeonId = static_cast<uint32>(JsonGetInt(json, "dungeonId", 0));
        // Shown to every player who browses the finder: no UI escape codes.
        std::string dungeonName = Utils::SanitizePlayerText(JsonGetString(json, "dungeonName", "Unknown"));
        uint8 keystoneLevel = static_cast<uint8>(JsonGetInt(json, "keyLevel", 0));
        uint16 minIlvl = static_cast<uint16>(JsonGetInt(json, "minIlvl", 0));
        uint8 needTank = static_cast<uint8>(JsonGetInt(json, "needTank", 1));
        uint8 needHealer = static_cast<uint8>(JsonGetInt(json, "needHealer", 1));
        uint8 needDps = static_cast<uint8>(JsonGetInt(json, "needDps", 3));
        std::string note = Utils::SanitizePlayerText(JsonGetString(json, "note", ""));
        int32 difficultyId = JsonGetInt(json, "difficultyId", -1);
        if (difficultyId < 0 && json["difficulty"].IsNumber())
            difficultyId = json["difficulty"].AsInt32();

        // ASYNC max-listings check: this ran a synchronous COUNT(*) on the
        // world thread per create request. The parsed request fields are
        // captured by value; the player is re-resolved in the callback.
        ObjectGuid playerGuid = player->GetGUID();
        std::string const countSql = Acore::StringFormat(
            "SELECT COUNT(*) FROM dc_group_finder_listings WHERE leader_guid = {} AND status = 1",
            playerGuid.GetCounter());

        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(countSql)
            .WithCallback([playerGuid, listingType, dungeonId, dungeonName, keystoneLevel, minIlvl,
                needTank, needHealer, needDps, note, difficultyId](QueryResult countResult)
        {
            Player* player = ObjectAccessor::FindPlayer(playerGuid);
            if (!player || !player->GetSession())
                return;

            if (countResult)
            {
                uint32 count = (*countResult)[0].Get<uint32>();
                if (count >= s_MaxListingsPerPlayer)
                {
                    JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                        .Set("error", "Maximum listings reached")
                        .Set("max", static_cast<int32>(s_MaxListingsPerPlayer))
                        .Send(player);
                    return;
                }
            }

            int32 resolvedDifficulty = difficultyId;
            if (resolvedDifficulty < 0)
            {
                resolvedDifficulty = listingType == LISTING_RAID
                    ? static_cast<int32>(player->GetRaidDifficulty())
                    : static_cast<int32>(player->GetDungeonDifficulty());
            }

            // Get group GUID if in a group
            uint32 groupGuid = 0;
            if (Group* group = player->GetGroup())
                groupGuid = group->GetGUID().GetCounter();

            // Create listing object
            DCAddon::GroupFinderListing listing;
            listing.listingType = listingType;
            listing.dungeonId = dungeonId;
            listing.dungeonName = dungeonName;
            listing.difficulty = static_cast<uint8>(resolvedDifficulty);
            listing.keystoneLevel = keystoneLevel;
            listing.minIlvl = minIlvl;
            listing.needTank = needTank;
            listing.needHealer = needHealer;
            listing.needDps = needDps;
            listing.note = note;
            listing.groupGuid = groupGuid;

            // Create listing via manager (handles DB and cache).
            // NOTE: the manager still performs one internal synchronous
            // insert-id read-back under its own mutex (mgr left untouched).
            uint32 listingId = sGroupFinderMgr.CreateListing(player, listing);

            if (listingId > 0)
            {
                InvalidateSearchListingsCache();

                JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_LISTING_CREATED)
                    .Set("success", true)
                    .Set("listingId", static_cast<int32>(listingId))
                    .Send(player);

                LOG_DEBUG("dc.groupfinder", "Player {} created listing #{}", player->GetName(), listingId);
            }
            else
            {
                JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                    .Set("error", "Failed to create listing")
                    .Send(player);
            }
        }));
    }

    // Search for available listings
    static void HandleSearchListings(Player* player, ParsedMessage const& msg)
    {
        auto json = GetJsonData(msg);

        // Optional filters
        std::string category = JsonGetString(json, "category", "");
        int32 listingType = JsonGetInt(json, "listingType", 0);  // 0 = all
        int32 dungeonId = JsonGetInt(json, "dungeonId", 0);      // 0 = all
        int32 minLevel = JsonGetInt(json, "minLevel", 0);
        int32 maxLevel = JsonGetInt(json, "maxLevel", 0);
        int32 minRating = JsonGetInt(json, "minRating", 0);

        // Only a category the finder knows is kept: the string is part of the
        // cache key and is echoed back in every result.
        if (!category.empty() && !ListingTypeFromCategory(category))
            category.clear();

        if (listingType <= 0 && !category.empty())
            listingType = ListingTypeFromCategory(category);

        SearchListingsCacheKey cacheKey;
        cacheKey.category = category;
        cacheKey.listingType = static_cast<uint8>(listingType > 0 ? listingType : 0);
        cacheKey.dungeonId = static_cast<uint32>(dungeonId > 0 ? dungeonId : 0);
        cacheKey.minLevel = static_cast<uint8>(minLevel > 0 ? minLevel : 0);
        cacheKey.maxLevel = static_cast<uint8>(maxLevel > 0 ? maxLevel : 0);
        cacheKey.minRating = static_cast<uint16>(minRating > 0 ? minRating : 0);

        auto results = sGroupFinderMgr.SearchListings(
            cacheKey.listingType,
            cacheKey.dungeonId,
            cacheKey.minLevel,
            cacheKey.maxLevel,
            cacheKey.minRating);

        JsonMessage jsonMsg(Module::GROUP_FINDER,
            Opcode::GroupFinder::SMSG_SEARCH_RESULTS);
        jsonMsg.SetPreEncodedJson(GetCachedSearchListingsJson(cacheKey, results));
        jsonMsg.Send(player);
    }

    // Apply to join a group
    static void HandleApplyToGroup(Player* player, ParsedMessage const& msg)
    {
        auto json = GetJsonData(msg);

        int32 listingId = JsonGetInt(json, "listingId", 0);
        // Support both string (legacy) and int (mask) for role
        uint8 roleMask = 4; // Default DPS

        if (json["role"].IsString())
        {
            std::string roleStr = json["role"].AsString();
            if (roleStr == "tank") roleMask = 1;
            else if (roleStr == "healer") roleMask = 2;
        }
        else if (json["role"].IsNumber())
        {
            roleMask = static_cast<uint8>(json["role"].AsInt32());
        }

        // Relayed to the listing's leader: no UI escape codes.
        std::string message = Utils::SanitizePlayerText(JsonGetString(json, "message", ""));

        if (listingId <= 0)
        {
            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                .Set("error", "Invalid listing ID")
                .Send(player);
            return;
        }

        // Validate role against class
        uint8 classId = player->getClass();
        bool roleValid = true;

        // Class->role capability check (centralized in DCAddon::Utils).
        if ((roleMask & 1) && !Utils::ClassCanTank(classId))   // GF_ROLE_TANK
            roleValid = false;

        if ((roleMask & 2) && !Utils::ClassCanHeal(classId))   // GF_ROLE_HEALER
            roleValid = false;

        // GF_ROLE_DPS (4): every class can DPS, no check needed.

        if (!roleValid)
        {
            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                .Set("error", "Invalid role selection for your class")
                .Send(player);
            return;
        }

        // NOTE: ApplyToListing stays synchronous; the manager performs its
        // internal insert-id read-back under its own mutex (mgr left untouched).
        if (sGroupFinderMgr.ApplyToListing(player, listingId, roleMask, message))
        {
            InvalidateSearchListingsCache();

            // ASYNC status read-back: this ran a synchronous SELECT on the
            // world thread per application to learn the stored status.
            ObjectGuid playerGuid = player->GetGUID();
            std::string const statusSql = Acore::StringFormat(
                "SELECT status FROM dc_group_finder_applications "
                "WHERE listing_id = {} AND player_guid = {} "
                "ORDER BY id DESC LIMIT 1",
                listingId, playerGuid.GetCounter());

            DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(statusSql)
                .WithCallback([playerGuid](QueryResult appResult)
            {
                Player* player = ObjectAccessor::FindPlayer(playerGuid);
                if (!player || !player->GetSession())
                    return;

                uint8 applicationStatus = GF_APP_PENDING;
                if (appResult)
                    applicationStatus = (*appResult)[0].Get<uint8>();

                JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_APPLICATION_STATUS)
                    .Set("success", true)
                    .Set("status", applicationStatus == GF_APP_ACCEPTED ? "accepted" : "pending")
                    .Set("message", applicationStatus == GF_APP_ACCEPTED
                        ? "Application accepted"
                        : "Application submitted")
                    .Send(player);
            }));
        }
        else
        {
            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_APPLICATION_STATUS)
                .Set("success", false)
                .Set("status", "failed")
                .Set("message", "Failed to apply (already applied, requirements not met, or listing expired)")
                .Send(player);
        }
    }

    static void HandleGetMyApplications(Player* player, ParsedMessage const& /*msg*/)
    {
        auto apps = sGroupFinderMgr.GetPlayerApplications(player->GetGUID().GetCounter());

        JsonValue appsArray;
        appsArray.SetArray();

        for (auto const& app : apps)
        {
            JsonValue appObj;
            appObj.SetObject();
            appObj.Set("id", JsonValue(static_cast<int32>(app.id)));
            appObj.Set("listingId", JsonValue(static_cast<int32>(app.listingId)));
            appObj.Set("role", JsonValue(static_cast<int32>(app.role)));
            appObj.Set("status", JsonValue(static_cast<int32>(app.status)));
            appObj.Set("note", JsonValue(app.note));

            // Get listing details for context
            if (auto listingOpt = sGroupFinderMgr.GetListing(app.listingId))
            {
                std::string leaderName = "Unknown";
                sCharacterCache->GetCharacterNameByGuid(
                    ObjectGuid::Create<HighGuid::Player>(listingOpt->leaderGuid),
                    leaderName);

                appObj.Set("dungeonName", JsonValue(listingOpt->dungeonName));
                appObj.Set("dungeon", JsonValue(listingOpt->dungeonName));
                appObj.Set("dungeonId", JsonValue(static_cast<int32>(listingOpt->dungeonId)));
                appObj.Set("keystoneLevel", JsonValue(static_cast<int32>(listingOpt->keystoneLevel)));
                appObj.Set("difficulty", JsonValue(static_cast<int32>(listingOpt->difficulty)));
                appObj.Set("difficultyName", JsonValue(DifficultyNameFromListing(
                    listingOpt->listingType, listingOpt->difficulty, listingOpt->dungeonId)));
                appObj.Set("listingType", JsonValue(static_cast<int32>(listingOpt->listingType)));
                appObj.Set("category", JsonValue(CategoryFromListingType(
                    listingOpt->listingType)));
                appObj.Set("leader", JsonValue(leaderName));
            }

            appsArray.Push(appObj);
        }

        JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_MY_APPLICATIONS)
            .Set("applications", appsArray.Encode())
            .Send(player);
    }

    // Accept an application (leader only)
    static void HandleAcceptApplication(Player* player, ParsedMessage const& msg)
    {
        auto json = GetJsonData(msg);

        uint32 listingId = JsonGetUInt(json, "listingId", 0);
        uint32 applicationId = JsonGetUInt(json, "applicationId", 0);
        uint32 applicantGuid = static_cast<uint32>(JsonGetInt(json, "applicantGuid", 0));

        if (listingId == 0 && applicationId > 0)
            listingId = sGroupFinderMgr.FindListingIdForApplication(applicationId);

        // Use manager to accept application (handles DB, cache, and notifications)
        if (listingId != 0 && sGroupFinderMgr.AcceptApplication(player, listingId, applicantGuid))
        {
            InvalidateSearchListingsCache();

            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_GROUP_UPDATED)
                .Set("action", "accepted")
                .Set("playerGuid", static_cast<int32>(applicantGuid))
                .Send(player);
        }
        else
        {
            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                .Set("error", "Failed to accept application (not found or not leader)")
                .Send(player);
        }
    }

    // Decline an application (leader only)
    static void HandleDeclineApplication(Player* player, ParsedMessage const& msg)
    {
        auto json = GetJsonData(msg);

        uint32 listingId = JsonGetUInt(json, "listingId", 0);
        uint32 applicationId = JsonGetUInt(json, "applicationId", 0);
        uint32 applicantGuid = static_cast<uint32>(JsonGetInt(json, "applicantGuid", 0));

        // Use manager to decline application
        if (listingId == 0 && applicationId > 0)
            listingId = sGroupFinderMgr.FindListingIdForApplication(applicationId);

        if (listingId != 0 && sGroupFinderMgr.DeclineApplication(player, listingId, applicantGuid))
        {
            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_GROUP_UPDATED)
                .Set("action", "declined")
                .Set("playerGuid", static_cast<int32>(applicantGuid))
                .Send(player);
        }
        else
        {
            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                .Set("error", "Failed to decline application")
                .Send(player);
        }
    }

    static void HandleCancelApplication(Player* player, ParsedMessage const& msg)
    {
        auto json = GetJsonData(msg);
        uint32 listingId = JsonGetUInt(json, "listingId", 0);

        if (listingId == 0)
        {
            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                .Set("error", "Invalid listing ID")
                .Send(player);
            return;
        }

        if (sGroupFinderMgr.CancelApplication(player, listingId))
        {
            JsonMessage(Module::GROUP_FINDER,
                Opcode::GroupFinder::SMSG_APPLICATION_STATUS)
                .Set("success", true)
                .Set("status", "cancelled")
                .Set("listingId", static_cast<int32>(listingId))
                .Set("message", "Application withdrawn")
                .Send(player);
        }
        else
        {
            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                .Set("error", "Failed to withdraw application")
                .Send(player);
        }
    }

    // Remove a listing
    static void HandleDelistGroup(Player* player, ParsedMessage const& msg)
    {
        auto json = GetJsonData(msg);

        int32 listingId = JsonGetInt(json, "listingId", 0);

        // Use manager to delete listing
        if (sGroupFinderMgr.DeleteListing(player, listingId))
        {
            InvalidateSearchListingsCache();

            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_GROUP_UPDATED)
                .Set("action", "delisted")
                .Set("listingId", listingId)
                .Send(player);
        }
        else
        {
            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                .Set("error", "Failed to delist group (not found or not leader)")
                .Send(player);
        }
    }

    // ========================================================================
    // HANDLERS: KEYSTONE & DIFFICULTY
    // ========================================================================

    // Get player's keystone and difficulty info
    static void HandleGetMyKeystone(Player* player, ParsedMessage const& /*msg*/)
    {
        // ASYNC keystone fetch: this ran a synchronous cross-DB JOIN against
        // acore_world.dc_mplus_dungeons on the world thread per request. The
        // dungeon name now resolves from the in-memory dungeon cache instead.
        ObjectGuid playerGuid = player->GetGUID();
        std::string const keySql = Acore::StringFormat(
            "SELECT map_id, level FROM dc_mplus_keystones WHERE character_guid = {}",
            playerGuid.GetCounter());

        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(keySql)
            .WithCallback([playerGuid](QueryResult keyResult)
        {
            Player* player = ObjectAccessor::FindPlayer(playerGuid);
            if (!player || !player->GetSession())
                return;

            // Get current difficulty
            uint8 dungeonDiff = player->GetDungeonDifficulty();
            uint8 raidDiff = player->GetRaidDifficulty();

            std::string dungeonDiffName = "Normal";
            if (dungeonDiff == DUNGEON_DIFFICULTY_HEROIC) dungeonDiffName = "Heroic";
            else if (dungeonDiff == DUNGEON_DIFFICULTY_EPIC) dungeonDiffName = "Mythic";

            std::string raidDiffName = "10-man Normal";
            switch (raidDiff)
            {
                case RAID_DIFFICULTY_10MAN_NORMAL: raidDiffName = "10-man Normal"; break;
                case RAID_DIFFICULTY_25MAN_NORMAL: raidDiffName = "25-man Normal"; break;
                case RAID_DIFFICULTY_10MAN_HEROIC: raidDiffName = "10-man Heroic"; break;
                case RAID_DIFFICULTY_25MAN_HEROIC: raidDiffName = "25-man Heroic"; break;
            }

            JsonMessage json(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_KEYSTONE_INFO);
            json.Set("dungeonDifficulty", static_cast<int32>(dungeonDiff));
            json.Set("dungeonDifficultyName", dungeonDiffName);
            json.Set("raidDifficulty", static_cast<int32>(raidDiff));
            json.Set("raidDifficultyName", raidDiffName);

            if (keyResult)
            {
                uint32 mapId = (*keyResult)[0].Get<uint32>();
                json.Set("hasKeystone", true);
                json.Set("keystoneDungeonId", (*keyResult)[0].Get<int32>());
                json.Set("keystoneLevel", (*keyResult)[1].Get<int32>());
                // Empty string mirrors the old LEFT JOIN's NULL dungeon_name.
                json.Set("keystoneDungeonName", GetDungeonNameById(mapId));
            }
            else
            {
                json.Set("hasKeystone", false);
            }

            json.Send(player);
        }));
    }

    // Set dungeon/raid difficulty
    static void HandleSetDifficulty(Player* player, ParsedMessage const& msg)
    {
        auto json = GetJsonData(msg);

        std::string diffType = JsonGetString(json, "type", "dungeon");
        std::string diffValue = JsonGetString(json, "difficulty", "normal");

        // Check if player is in a group and is the leader
        Group* group = player->GetGroup();
        if (group && !group->IsLeader(player->GetGUID()))
        {
            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                .Set("error", "Only the group leader can change difficulty")
                .Send(player);
            return;
        }

        uint8 difficulty = 0;
        std::string diffName;

        if (diffType == "dungeon")
        {
            if (diffValue == "normal")
            {
                difficulty = DUNGEON_DIFFICULTY_NORMAL;
                diffName = "Normal";
            }
            else if (diffValue == "heroic")
            {
                difficulty = DUNGEON_DIFFICULTY_HEROIC;
                diffName = "Heroic";
            }
            else if (diffValue == "mythic")
            {
                difficulty = DUNGEON_DIFFICULTY_EPIC;
                diffName = "Mythic";
            }
            else
            {
                JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                    .Set("error", "Unknown dungeon difficulty")
                    .Send(player);
                player->SendDungeonDifficulty(group != nullptr);
                return;
            }

            char const* refusal = nullptr;
            switch (player->ChangeDungeonDifficulty(Difficulty(difficulty)))
            {
                case DungeonDifficultyChange::MemberLoading:
                    refusal = "All group members must be online to change difficulty";
                    break;
                case DungeonDifficultyChange::InDungeon:
                    refusal = "Leave the current dungeon before changing difficulty";
                    break;
                case DungeonDifficultyChange::Done:
                    break;
            }

            if (refusal)
            {
                JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                    .Set("error", refusal)
                    .Send(player);
                return;
            }
        }
        else if (diffType == "raid")
        {
            if (diffValue == "10n")
            {
                difficulty = RAID_DIFFICULTY_10MAN_NORMAL;
                diffName = "10-man Normal";
            }
            else if (diffValue == "25n")
            {
                difficulty = RAID_DIFFICULTY_25MAN_NORMAL;
                diffName = "25-man Normal";
            }
            else if (diffValue == "10h")
            {
                difficulty = RAID_DIFFICULTY_10MAN_HEROIC;
                diffName = "10-man Heroic";
            }
            else if (diffValue == "25h")
            {
                difficulty = RAID_DIFFICULTY_25MAN_HEROIC;
                diffName = "25-man Heroic";
            }
            else
            {
                JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                    .Set("error", "Unknown raid difficulty")
                    .Send(player);
                player->SendRaidDifficulty(group != nullptr);
                return;
            }

            // Through the stock MSG_SET_RAID_DIFFICULTY handler. It refuses inside a raid, during an encounter, while a
            // member is loading, dead or in combat, and for a while after a boss kill or the last change; it resets the
            // instances the old difficulty bound, and moves the group out and back for ICC/RS's shared difficulty.
            // Setting the difficulty here directly skipped all of that, from inside an active raid too.
            WorldPacket data(MSG_SET_RAID_DIFFICULTY, 4);
            data << uint32(difficulty);
            WorldPackets::Instance::SetRaidDifficultyClient request(std::move(data));
            request.Read();
            player->GetSession()->HandleSetRaidDifficultyOpcode(request);

            if (player->GetRaidDifficulty() != Difficulty(difficulty))
            {
                JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                    .Set("error", "Raid difficulty can't change now: leave the raid, end combat, or wait after a boss kill")
                    .Send(player);
                player->SendRaidDifficulty(group != nullptr);
                return;
            }

            player->SendRaidDifficulty(group != nullptr);
        }

        JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_DIFFICULTY_CHANGED)
            .Set("type", diffType)
            .Set("difficultyId", static_cast<int32>(difficulty))
            .Set("difficultyName", diffName)
            .Send(player);

        ChatHandler(player->GetSession()).PSendSysMessage("{} difficulty set to {}.",
            diffType == "dungeon" ? "Dungeon" : "Raid", diffName.c_str());
    }

    // ========================================================================
    // HANDLERS: SPECTATING
    // ========================================================================

    // Get list of spectatable runs
    static void HandleGetSpectateList(Player* player, ParsedMessage const& /*msg*/)
    {
        auto& spectatorMgr = DCMythicSpectator::MythicSpectatorManager::Get();
        if (!spectatorMgr.GetConfig().enabled)
        {
            SendSpectateListEmpty(player);
            return;
        }
        std::vector<DCMythicSpectator::SpectateableRun> runs = spectatorMgr.GetSpectateableRuns();

        JsonValue runsArray;
        runsArray.SetArray();

        uint32 count = 0;
        for (DCMythicSpectator::SpectateableRun const& liveRun : runs)
        {
            if (count >= 20)
                break;

            uint32 publicRunId = GetPublicSpectateRunId(liveRun);
            if (publicRunId == 0)
                continue;

            JsonValue run;
            run.SetObject();
            run.Set("runId", JsonValue(static_cast<int32>(publicRunId)));
            run.Set("instanceId", JsonValue(static_cast<int32>(liveRun.instanceId)));
            run.Set("mapId", JsonValue(static_cast<int32>(liveRun.mapId)));
            run.Set("keyLevel", JsonValue(static_cast<int32>(liveRun.keystoneLevel)));
            run.Set("level", JsonValue(static_cast<int32>(liveRun.keystoneLevel)));
            run.Set("startTime", JsonValue(static_cast<int32>(liveRun.startedAt)));
            run.Set("dungeonName", JsonValue(liveRun.dungeonName.empty()
                ? std::string("Unknown Dungeon")
                : liveRun.dungeonName));
            run.Set("dungeon", JsonValue(liveRun.dungeonName.empty()
                ? std::string("Unknown Dungeon")
                : liveRun.dungeonName));
            run.Set("leaderName", JsonValue(liveRun.leaderName.empty()
                ? std::string("Unknown")
                : liveRun.leaderName));
            run.Set("leader", JsonValue(liveRun.leaderName.empty()
                ? std::string("Unknown")
                : liveRun.leaderName));
            run.Set("timerRemaining", JsonValue(static_cast<int32>(liveRun.timerRemaining)));
            // A dungeon run without a keystone (level 0) has no countdown: it
            // lists its difficulty and the time since it started instead.
            uint64 const now = GameTime::GetGameTime().count();
            uint32 const elapsed = now > liveRun.startedAt ? static_cast<uint32>(now - liveRun.startedAt) : 0;
            run.Set("difficulty", JsonValue(static_cast<int32>(liveRun.difficulty)));
            run.Set("elapsed", JsonValue(static_cast<int32>(elapsed)));
            run.Set("timer", JsonValue(FormatSpectateTimer(liveRun.keystoneLevel ? liveRun.timerRemaining : elapsed)));
            run.Set("bossesKilled", JsonValue(static_cast<int32>(liveRun.bossesKilled)));
            run.Set("bossesTotal", JsonValue(static_cast<int32>(liveRun.bossesTotal)));
            run.Set("progress", JsonValue(Acore::StringFormat("{}/{} bosses",
                static_cast<uint32>(liveRun.bossesKilled),
                static_cast<uint32>(liveRun.bossesTotal))));
            run.Set("deaths", JsonValue(static_cast<int32>(liveRun.deaths)));
            run.Set("spectators", JsonValue(static_cast<int32>(liveRun.spectators.size())));
            run.Set("maxSpectators", JsonValue(static_cast<int32>(spectatorMgr.GetConfig().maxSpectatorsPerRun)));
            runsArray.Push(run);
            ++count;
        }

        // "runs" stays the Mythic+ list older clients read; "sessions" adds
        // every other spectatable system (HLBG matches, phased duels).
        JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_SPECTATE_LIST)
            .Set("runs", runsArray.Encode())
            .Set("count", static_cast<int32>(runsArray.Size()))
            .Set("sessions", sSpectatorRegistry.BuildListings(player).Encode())
            .Send(player);
    }

    // ========================================================================
    // HANDLERS: SCHEDULED EVENTS
    // ========================================================================

    // Create a new scheduled event
    static void HandleCreateEvent(Player* player, ParsedMessage const& msg)
    {
        if (!IsJsonMessage(msg))
        {
            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                .Set("error", "Invalid request format")
                .Send(player);
            return;
        }

        auto json = GetJsonData(msg);

        // Extract event data
        uint8 eventType = static_cast<uint8>(JsonGetInt(json, "eventType", LISTING_MYTHIC_PLUS));
        uint32 dungeonId = static_cast<uint32>(JsonGetInt(json, "dungeonId", 0));
        std::string dungeonName = Utils::SanitizePlayerText(JsonGetString(json, "dungeonName", "Unknown"));
        uint8 keystoneLevel = static_cast<uint8>(JsonGetInt(json, "keyLevel", 0));
        uint32 scheduledTime = static_cast<uint32>(JsonGetInt(json, "scheduledTime", 0));
        uint8 maxSignups = static_cast<uint8>(std::clamp<int32>(
            JsonGetInt(json, "maxSignups", 5), 1, GROUP_FINDER_EVENT_MAX_SIGNUPS));
        std::string note = Utils::SanitizePlayerText(JsonGetString(json, "note", ""));

        // Stripped of UI escape codes above and cut to the column widths here:
        // both strings are cached and sent to everyone who opens the event list.
        TruncateGroupFinderText(dungeonName, GF_MAX_NAME_CHARS);
        TruncateGroupFinderText(note, GF_MAX_NOTE_CHARS);

        // Validate scheduled time (must be in the future)
        time_t now = GameTime::GetGameTime().count();
        if (scheduledTime <= now)
        {
            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                .Set("error", "Scheduled time must be in the future")
                .Send(player);
            return;
        }

        if (scheduledTime > now + GROUP_FINDER_EVENT_MAX_LEAD_SECONDS)
        {
            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                .Set("error", "Events can be scheduled at most 30 days ahead")
                .Send(player);
            return;
        }

        // Escape user-provided strings to prevent SQL injection
        std::string safeDungeonName = dungeonName;
        std::string safeNote = note;
        CharacterDatabase.EscapeString(safeDungeonName);
        CharacterDatabase.EscapeString(safeNote);

        // ASYNC max-events check: this ran a synchronous COUNT(*) on the world
        // thread per create request.
        ObjectGuid playerGuid = player->GetGUID();
        uint32 guidLow = playerGuid.GetCounter();

        // The COUNT below cannot see an INSERT that is still in flight, so
        // only one creation per player may be pending; it is released in
        // whichever callback ends the chain.
        if (!BeginEventCreate(guidLow))
        {
            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                .Set("error", "Your previous event is still being created")
                .Send(player);
            return;
        }

        std::string const countSql = Acore::StringFormat(
            "SELECT COUNT(*) FROM dc_group_finder_scheduled_events WHERE leader_guid = {} AND status IN (1, 2)",
            guidLow);

        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(countSql)
            .WithCallback([playerGuid, guidLow, eventType, dungeonId, dungeonName, safeDungeonName, keystoneLevel,
                scheduledTime, maxSignups, note, safeNote](QueryResult countResult)
        {
            Player* player = ObjectAccessor::FindPlayer(playerGuid);
            if (!player || !player->GetSession())
            {
                EndEventCreate(guidLow);
                return;
            }

            if (countResult)
            {
                uint32 count = (*countResult)[0].Get<uint32>();
                if (count >= 5) // Max 5 active events per player
                {
                    EndEventCreate(guidLow);
                    JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                        .Set("error", "Maximum scheduled events reached")
                        .Set("max", 5)
                        .Send(player);
                    return;
                }
            }

            // Insert the event (non-blocking)
            CharacterDatabase.Execute(
                "INSERT INTO dc_group_finder_scheduled_events "
                "(leader_guid, event_type, dungeon_id, dungeon_name, keystone_level, scheduled_time, max_signups, note, status) "
                "VALUES ({}, {}, {}, '{}', {}, FROM_UNIXTIME({}), {}, '{}', 1)",
                guidLow, eventType, dungeonId, safeDungeonName, keystoneLevel, scheduledTime, maxSignups, safeNote);

            // Fetch the new event id WITHOUT LAST_INSERT_ID(): the old code ran
            // SELECT LAST_INSERT_ID() on a different pooled connection than the
            // INSERT, which is unreliable. Match on leader_guid + newest id
            // instead (same idiom the mgr documents for this exact reason).
            std::string const idSql = Acore::StringFormat(
                "SELECT id FROM dc_group_finder_scheduled_events WHERE leader_guid = {} ORDER BY id DESC LIMIT 1",
                guidLow);

            DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(idSql)
                .WithCallback([playerGuid, guidLow, eventType, dungeonId, dungeonName, keystoneLevel,
                    scheduledTime, maxSignups, note](QueryResult idResult)
            {
                EndEventCreate(guidLow);

                Player* player = ObjectAccessor::FindPlayer(playerGuid);
                if (!player || !player->GetSession())
                    return;

                uint32 eventId = idResult ? (*idResult)[0].Get<uint32>() : 0;

                if (eventId > 0)
                {
                    ScheduledEvent cachedEvent;
                    cachedEvent.id = eventId;
                    cachedEvent.leaderGuid = guidLow;
                    cachedEvent.eventType = eventType;
                    cachedEvent.dungeonId = dungeonId;
                    cachedEvent.title = dungeonName;
                    cachedEvent.description = note;
                    cachedEvent.keystoneLevel = keystoneLevel;
                    cachedEvent.scheduledTime = static_cast<time_t>(scheduledTime);
                    cachedEvent.maxSignups = maxSignups;
                    cachedEvent.currentSignups = 0;
                    cachedEvent.status = GF_EVENT_OPEN;
                    cachedEvent.createdAt = GameTime::GetGameTime().count();

                    sGroupFinderMgr.CacheEvent(cachedEvent);
                }

                JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_EVENT_CREATED)
                    .Set("success", eventId > 0)
                    .Set("eventId", static_cast<int32>(eventId))
                    .Set("message", eventId > 0 ? "Event created successfully" : "Failed to create event")
                    .Send(player);
            }));
        }));
    }

    // Sign up for a scheduled event
    static void HandleSignupEvent(Player* player, ParsedMessage const& msg)
    {
        if (!IsJsonMessage(msg))
        {
            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                .Set("error", "Invalid request format")
                .Send(player);
            return;
        }

        auto json = GetJsonData(msg);
        uint32 eventId = static_cast<uint32>(JsonGetInt(json, "eventId", 0));
        uint8 role = static_cast<uint8>(JsonGetInt(json, "role", 0));
        std::string note = Utils::SanitizePlayerText(JsonGetString(json, "note", ""));
        TruncateGroupFinderText(note, GF_MAX_NOTE_CHARS);

        // Escape user-provided note to prevent SQL injection
        std::string safeNote = note;
        CharacterDatabase.EscapeString(safeNote);

        // ASYNC event validation: this ran TWO synchronous reads (event row +
        // duplicate-signup check) on the world thread per signup. One async
        // round-trip carries the duplicate check as a subquery column.
        ObjectGuid playerGuid = player->GetGUID();
        uint32 guidLow = playerGuid.GetCounter();
        // The signup count is taken from the rows, not current_signups: older
        // builds inflated that column, and an event it marked full would
        // otherwise stay closed.
        std::string const eventSql = Acore::StringFormat(
            "SELECT e.leader_guid, e.max_signups, "
            "(SELECT COUNT(*) FROM dc_group_finder_event_signups c "
            "WHERE c.event_id = e.id AND c.status IN (0, 1)), e.status, "
            "(SELECT COUNT(*) FROM dc_group_finder_event_signups s "
            "WHERE s.event_id = e.id AND s.player_guid = {} AND s.status IN (0, 1)) "
            "FROM dc_group_finder_scheduled_events e WHERE e.id = {}",
            guidLow, eventId);

        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(eventSql)
            .WithCallback([playerGuid, guidLow, eventId, role, note, safeNote](QueryResult eventResult)
        {
            Player* player = ObjectAccessor::FindPlayer(playerGuid);
            if (!player || !player->GetSession())
                return;

            if (!eventResult)
            {
                JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                    .Set("error", "Event not found")
                    .Send(player);
                return;
            }

            uint32 leaderGuid = (*eventResult)[0].Get<uint32>();
            uint8 maxSignups = (*eventResult)[1].Get<uint8>();
            uint64 currentSignups = (*eventResult)[2].Get<uint64>();
            uint8 status = (*eventResult)[3].Get<uint8>();
            bool alreadySignedUp = (*eventResult)[4].Get<uint64>() > 0;

            // Can't signup for own event
            if (leaderGuid == guidLow)
            {
                JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                    .Set("error", "Cannot sign up for your own event")
                    .Send(player);
                return;
            }

            // Check if event is still open (1 = open, 2 = full - which the
            // live count below decides, since the stored flag may be stale)
            if (status != 1 && status != 2)
            {
                JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                    .Set("error", "Event is no longer accepting signups")
                    .Send(player);
                return;
            }

            // Check if full
            if (currentSignups >= maxSignups)
            {
                JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                    .Set("error", "Event is full")
                    .Send(player);
                return;
            }

            // Check if already signed up
            if (alreadySignedUp)
            {
                JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                    .Set("error", "Already signed up for this event")
                    .Send(player);
                return;
            }

            EventSignup cachedSignup;
            cachedSignup.eventId = eventId;
            cachedSignup.playerGuid = guidLow;
            cachedSignup.playerName = player->GetName();
            cachedSignup.role = role;
            cachedSignup.note = note;
            cachedSignup.status = GF_APP_PENDING;
            cachedSignup.createdAt = GameTime::GetGameTime().count();

            // The row read above may be stale by now -- several signups can be
            // in flight at once. The cache check is synchronous, so it decides.
            if (!sGroupFinderMgr.CacheSignup(cachedSignup))
            {
                JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                    .Set("error", "Already signed up, or the event is full")
                    .Send(player);
                return;
            }

            std::string safePlayerName = player->GetName();
            CharacterDatabase.EscapeString(safePlayerName);

            // The (event_id, player_guid) key is unique, so signing up again
            // after cancelling revives the old row; the plain INSERT used to
            // fail on it while the counter below was still bumped. The count
            // itself is recomputed from the rows instead of +1, so no request
            // pattern can push it past the real number of signups.
            CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
            trans->Append(
                "INSERT INTO dc_group_finder_event_signups (event_id, player_guid, player_name, role, note, status) "
                "VALUES ({}, {}, '{}', {}, '{}', 0) "
                "ON DUPLICATE KEY UPDATE player_name = '{}', role = {}, note = '{}', "
                "status = IF(status IN (0, 1), status, 0)",
                eventId, guidLow, safePlayerName, role, safeNote, safePlayerName, role, safeNote);
            AppendEventSignupRecount(trans, eventId);
            CharacterDatabase.CommitTransaction(trans);

            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_EVENT_SIGNUP_RESULT)
                .Set("success", true)
                .Set("eventId", static_cast<int32>(eventId))
                .Set("message", "Successfully signed up for event")
                .Send(player);
        }));
    }

    // Cancel signup for a scheduled event
    static void HandleCancelSignup(Player* player, ParsedMessage const& msg)
    {
        if (!IsJsonMessage(msg))
        {
            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                .Set("error", "Invalid request format")
                .Send(player);
            return;
        }

        auto json = GetJsonData(msg);
        uint32 eventId = static_cast<uint32>(JsonGetInt(json, "eventId", 0));

        // ASYNC signup validation: this ran a synchronous SELECT on the world
        // thread per cancel request.
        ObjectGuid playerGuid = player->GetGUID();
        std::string const signupSql = Acore::StringFormat(
            "SELECT id FROM dc_group_finder_event_signups WHERE event_id = {} AND player_guid = {} AND status = 0",
            eventId, playerGuid.GetCounter());

        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(signupSql)
            .WithCallback([playerGuid, eventId](QueryResult signupResult)
        {
            Player* player = ObjectAccessor::FindPlayer(playerGuid);
            if (!player || !player->GetSession())
                return;

            if (!signupResult)
            {
                JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                    .Set("error", "Not signed up for this event")
                    .Send(player);
                return;
            }

            uint32 signupId = (*signupResult)[0].Get<uint32>();

            // Cancel the signup, then recount rather than decrement: several
            // cancels in flight all found this same row and each took one
            // off the count.
            CharacterDatabaseTransaction trans = CharacterDatabase.BeginTransaction();
            trans->Append(
                "UPDATE dc_group_finder_event_signups SET status = 3 WHERE id = {}",
                signupId);
            AppendEventSignupRecount(trans, eventId);
            CharacterDatabase.CommitTransaction(trans);

            sGroupFinderMgr.RemoveCachedSignup(eventId, playerGuid.GetCounter());

            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_EVENT_SIGNUP_RESULT)
                .Set("success", true)
                .Set("eventId", static_cast<int32>(eventId))
                .Set("cancelled", true)
                .Set("message", "Signup cancelled successfully")
                .Send(player);
        }));
    }

    // Get upcoming scheduled events
    static void HandleGetScheduledEvents(Player* player, ParsedMessage const& msg)
    {
        uint8 eventType = 0;
        if (IsJsonMessage(msg))
        {
            eventType = static_cast<uint8>(JsonGetInt(GetJsonData(msg), "eventType", 0));
        }

        auto events = sGroupFinderMgr.GetUpcomingEvents(eventType);

        JsonValue eventsArray;
        eventsArray.SetArray();
        size_t eventCount = 0;

        for (ScheduledEvent const& scheduledEvent : events)
        {
            if (eventCount >= 50)
                break;

            std::string leaderName = "Unknown";
            sCharacterCache->GetCharacterNameByGuid(
                ObjectGuid::Create<HighGuid::Player>(scheduledEvent.leaderGuid),
                leaderName);

            JsonValue event;
            event.SetObject();
            event.Set("eventId", JsonValue(static_cast<int32>(scheduledEvent.id)));
            event.Set("leaderGuid", JsonValue(static_cast<int32>(scheduledEvent.leaderGuid)));
            event.Set("eventType", JsonValue(static_cast<int32>(scheduledEvent.eventType)));
            event.Set("dungeonId", JsonValue(static_cast<int32>(scheduledEvent.dungeonId)));
            event.Set("dungeonName", JsonValue(scheduledEvent.title));
            event.Set("keyLevel", JsonValue(static_cast<int32>(scheduledEvent.keystoneLevel)));
            event.Set("scheduledTime", JsonValue(static_cast<int32>(scheduledEvent.scheduledTime)));
            event.Set("maxSignups", JsonValue(static_cast<int32>(scheduledEvent.maxSignups)));
            event.Set("currentSignups", JsonValue(static_cast<int32>(scheduledEvent.currentSignups)));
            event.Set("note", JsonValue(scheduledEvent.description));
            event.Set("status", JsonValue(static_cast<int32>(scheduledEvent.status)));
            event.Set("leaderName", JsonValue(leaderName));
            eventsArray.Push(event);
            ++eventCount;
        }

        JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_SCHEDULED_EVENTS)
            .Set("events", eventsArray.Encode())
            .Set("count", static_cast<int32>(eventsArray.Size()))
            .Send(player);
    }

    // Get my signups
    static void HandleGetMySignups(Player* player, ParsedMessage const& /*msg*/)
    {
        uint32 guid = player->GetGUID().GetCounter();
        auto signups = sGroupFinderMgr.GetPlayerEventSignups(guid);

        JsonValue signupsArray;
        signupsArray.SetArray();

        for (PlayerEventSignup const& playerSignup : signups)
        {
            std::string leaderName = "Unknown";
            sCharacterCache->GetCharacterNameByGuid(
                ObjectGuid::Create<HighGuid::Player>(playerSignup.event.leaderGuid),
                leaderName);

            JsonValue signup;
            signup.SetObject();
            signup.Set("signupId", JsonValue(static_cast<int32>(playerSignup.signup.id)));
            signup.Set("eventId", JsonValue(static_cast<int32>(playerSignup.signup.eventId)));
            signup.Set("role", JsonValue(static_cast<int32>(playerSignup.signup.role)));
            signup.Set("status", JsonValue(static_cast<int32>(playerSignup.signup.status)));
            signup.Set("dungeonName", JsonValue(playerSignup.event.title));
            signup.Set("keyLevel", JsonValue(static_cast<int32>(playerSignup.event.keystoneLevel)));
            signup.Set("scheduledTime", JsonValue(static_cast<int32>(playerSignup.event.scheduledTime)));
            signup.Set("leaderName", JsonValue(leaderName));
            signupsArray.Push(signup);
        }

        JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_MY_SIGNUPS)
            .Set("signups", signupsArray.Encode())
            .Set("count", static_cast<int32>(signupsArray.Size()))
            .Send(player);
    }

    // Cancel an event (leader only)
    static void HandleCancelEvent(Player* player, ParsedMessage const& msg)
    {
        if (!IsJsonMessage(msg))
        {
            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                .Set("error", "Invalid request format")
                .Send(player);
            return;
        }

        auto json = GetJsonData(msg);
        uint32 eventId = static_cast<uint32>(JsonGetInt(json, "eventId", 0));

        // ASYNC leader-ownership check: this ran a synchronous SELECT on the
        // world thread per cancel request.
        ObjectGuid playerGuid = player->GetGUID();
        std::string const eventSql = Acore::StringFormat(
            "SELECT leader_guid FROM dc_group_finder_scheduled_events WHERE id = {} AND status IN (1, 2)",
            eventId);

        DCAddon::EnqueueQueryCallback(CharacterDatabase.AsyncQuery(eventSql)
            .WithCallback([playerGuid, eventId](QueryResult eventResult)
        {
            Player* player = ObjectAccessor::FindPlayer(playerGuid);
            if (!player || !player->GetSession())
                return;

            if (!eventResult)
            {
                JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                    .Set("error", "Event not found")
                    .Send(player);
                return;
            }

            uint32 leaderGuid = (*eventResult)[0].Get<uint32>();
            if (leaderGuid != playerGuid.GetCounter())
            {
                JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                    .Set("error", "You are not the event leader")
                    .Send(player);
                return;
            }

            // Cancel event
            CharacterDatabase.Execute(
                "UPDATE dc_group_finder_scheduled_events SET status = 4 WHERE id = {}",
                eventId);

            // Cancel all signups
            CharacterDatabase.Execute(
                "UPDATE dc_group_finder_event_signups SET status = 3 WHERE event_id = {} AND status IN (0, 1)",
                eventId);

            sGroupFinderMgr.CancelCachedEvent(eventId);

            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_EVENT_CREATED)
                .Set("success", true)
                .Set("eventId", static_cast<int32>(eventId))
                .Set("cancelled", true)
                .Set("message", "Event cancelled successfully")
                .Send(player);
        }));
    }

    // ========================================================================
    // HANDLERS: SPECTATING (EXTENDED)
    // ========================================================================

    // Start spectating a run
    static void HandleStartSpectate(Player* player, ParsedMessage const& msg)
    {
        if (!IsJsonMessage(msg))
        {
            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                .Set("error", "Invalid request format")
                .Send(player);
            return;
        }

        auto json = GetJsonData(msg);

        DCSpectator::SystemId systemId = DCSpectator::SystemId::MythicPlus;
        if (!DCSpectator::ParseSystemName(JsonGetString(json, "system", "mplus"), systemId))
        {
            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                .Set("error", "Unknown spectator system")
                .Send(player);
            return;
        }

        // HLBG matches and duels start through the unified registry; "id" is
        // the value from the "sessions" list (0 = the running HLBG match).
        if (systemId != DCSpectator::SystemId::MythicPlus)
        {
            std::string error;
            uint32 const sessionId = static_cast<uint32>(JsonGetInt(json, "id", 0));
            if (!sSpectatorRegistry.StartById(player, systemId, sessionId, error))
            {
                JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                    .Set("error", error)
                    .Send(player);
                return;
            }

            sSpectatorRegistry.SendLiveSnapshot(player);
            return;
        }

        uint32 runId = static_cast<uint32>(JsonGetInt(json, "runId", 0));
        if (runId == 0)
        {
            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                .Set("error", "Invalid run id")
                .Send(player);
            return;
        }

        auto& spectatorMgr = DCMythicSpectator::MythicSpectatorManager::Get();

        DCMythicSpectator::SpectateableRun liveRun;
        if (!ResolveRuntimeSpectateRun(runId, liveRun))
        {
            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                .Set("error", "Run not found or spectating not allowed")
                .Send(player);
            return;
        }

        uint32 instanceId = liveRun.instanceId;

        if (instanceId == 0)
        {
            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                .Set("error", "Run not found or spectating not allowed")
                .Send(player);
            return;
        }

        if (!spectatorMgr.StartSpectating(player, instanceId))
        {
            JsonMessage(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_ERROR)
                .Set("error", "Failed to start spectating")
                .Send(player);
            return;
        }

        // StartSpectating sends SMSG_SPECTATE_STARTED itself, so the .spectate
        // chat commands open the spectator bar too.
        spectatorMgr.SendRunSnapshot(player, instanceId);
    }

    // Stop spectating, whichever system the session belongs to
    static void HandleStopSpectate(Player* player, ParsedMessage const& /*msg*/)
    {
        if (!sSpectatorRegistry.IsSpectating(player->GetGUID()))
        {
            JsonMessage(Module::GROUP_FINDER,
                Opcode::GroupFinder::SMSG_SPECTATE_ENDED)
                .Set("success", false)
                .Set("message", "Not currently spectating")
                .Send(player);
            return;
        }

        // Each system's StopSpectating sends SMSG_SPECTATE_ENDED.
        sSpectatorRegistry.StopAll(player);
    }

    // ========================================================================
    // HANDLERS: DUNGEON & RAID LISTS
    // ========================================================================

    // Get M+ dungeon list for the current season
    static void HandleGetDungeonList(Player* player, ParsedMessage const& /*msg*/)
    {
        // Served entirely from the lazily-loaded in-memory dungeon cache --
        // no DB access on the request path (see DUNGEON CACHE above).
        uint32 count = 0;
        std::string dungeons = GetDungeonListJson(count);

        JsonMessage json(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_DUNGEON_LIST);
        json.Set("count", static_cast<int32>(count));
        json.Set("dungeons", dungeons);
        json.Send(player);

        LOG_DEBUG("dc.addon", "Sent {} M+ dungeons to player {}", count, player->GetName());
    }

    // Get raid list from database (all eras)
    static void HandleGetRaidList(Player* player, ParsedMessage const& /*msg*/)
    {
        // Dynamic raid list sourced from MapDifficulty.dbc + Map.dbc (no hardcoded
        // table). Each raid exposes the difficulties it actually has, and the map's
        // expansion drives the client's era grouping (0=Classic, 1=TBC, 2=WotLK).
        // minDiff/maxDiff are derived from the available difficulty ids so the
        // existing client (RaidTab) keeps working unchanged.
        auto const& raids = DCAddon::Matchmaking::InstanceCatalog::GetRaids();

        std::ostringstream raidArray;
        raidArray << "[";

        uint32 raidCount = 0;
        for (auto const& r : raids)
        {
            if (r.difficulties.empty())
                continue;

            uint8 minD = r.difficulties.front();
            uint8 maxD = r.difficulties.back();

            if (raidCount > 0)
                raidArray << ",";
            ++raidCount;

            raidArray << "{";
            raidArray << "\"id\":" << r.mapId << ",";
            raidArray << "\"name\":\"" << r.name << "\",";
            raidArray << "\"mapId\":" << r.mapId << ",";
            raidArray << "\"era\":" << r.expansion << ",";
            raidArray << "\"bosses\":0,";
            raidArray << "\"minDiff\":" << static_cast<uint32>(minD) << ",";
            raidArray << "\"maxDiff\":" << static_cast<uint32>(maxD);
            // Single-size raid: modes 0/1/2 are Normal/Heroic/Mythic at this size (RaidTab labels them so).
            if (IsSingleSizeRaidMap(r.mapId))
                if (MapDifficulty const* mapDiff = GetMapDifficultyData(r.mapId, REGULAR_DIFFICULTY))
                    raidArray << ",\"tierSize\":" << mapDiff->maxPlayers;
            raidArray << "}";
        }

        raidArray << "]";

        JsonMessage json(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_RAID_LIST);
        json.Set("count", static_cast<int32>(raidCount));
        json.Set("raids", raidArray.str());
        json.Send(player);

        LOG_DEBUG("dc.addon", "Sent {} raids to player {}", raidCount, player->GetName());
    }

    // Get system configuration (rewards, etc)
    static void HandleGetSystemInfo(Player* player, ParsedMessage const& /*msg*/)
    {
        JsonMessage json(Module::GROUP_FINDER, Opcode::GroupFinder::SMSG_SYSTEM_INFO);

        // Reward config
        json.Set("rewardEnabled", sGroupFinderMgr.IsRewardEnabled());
        json.Set("rewardItemId", static_cast<int32>(sGroupFinderMgr.GetRewardItemId()));
        json.Set("rewardItemCount", static_cast<int32>(sGroupFinderMgr.GetRewardItemCount()));
        json.Set("rewardCurrencyId", static_cast<int32>(sGroupFinderMgr.GetRewardCurrencyId()));
        json.Set("rewardCurrencyCount", static_cast<int32>(sGroupFinderMgr.GetRewardCurrencyCount()));
        json.Set("rewardDailyLimit", static_cast<int32>(sGroupFinderMgr.GetRewardDailyLimit()));

        json.Send(player);
    }

    // ========================================================================
    // REGISTRATION
    // ========================================================================

    void RegisterHandlers()
    {
        LoadConfig();

        // Listing management
        DC_REGISTER_HANDLER(Module::GROUP_FINDER, Opcode::GroupFinder::CMSG_CREATE_LISTING, HandleCreateListing);
        DC_REGISTER_HANDLER(Module::GROUP_FINDER, Opcode::GroupFinder::CMSG_SEARCH_LISTINGS, HandleSearchListings);
        DC_REGISTER_HANDLER(Module::GROUP_FINDER, Opcode::GroupFinder::CMSG_APPLY_TO_GROUP, HandleApplyToGroup);
        DC_REGISTER_HANDLER(Module::GROUP_FINDER, Opcode::GroupFinder::CMSG_CANCEL_APPLICATION, HandleCancelApplication);
        DC_REGISTER_HANDLER(Module::GROUP_FINDER, Opcode::GroupFinder::CMSG_ACCEPT_APPLICATION, HandleAcceptApplication);
        DC_REGISTER_HANDLER(Module::GROUP_FINDER, Opcode::GroupFinder::CMSG_DECLINE_APPLICATION, HandleDeclineApplication);
        DC_REGISTER_HANDLER(Module::GROUP_FINDER, Opcode::GroupFinder::CMSG_DELIST_GROUP, HandleDelistGroup);
        DC_REGISTER_HANDLER(Module::GROUP_FINDER, Opcode::GroupFinder::CMSG_GET_MY_APPLICATIONS, HandleGetMyApplications);

        // Keystone & difficulty
        DC_REGISTER_HANDLER(Module::GROUP_FINDER, Opcode::GroupFinder::CMSG_GET_MY_KEYSTONE, HandleGetMyKeystone);
        DC_REGISTER_HANDLER(Module::GROUP_FINDER, Opcode::GroupFinder::CMSG_SET_DIFFICULTY, HandleSetDifficulty);
        DC_REGISTER_HANDLER(Module::GROUP_FINDER, Opcode::GroupFinder::CMSG_GET_DUNGEON_LIST, HandleGetDungeonList);
        DC_REGISTER_HANDLER(Module::GROUP_FINDER, Opcode::GroupFinder::CMSG_GET_RAID_LIST, HandleGetRaidList);
        DC_REGISTER_HANDLER(Module::GROUP_FINDER, Opcode::GroupFinder::CMSG_GET_SYSTEM_INFO, HandleGetSystemInfo);

        // Spectating
        DC_REGISTER_HANDLER(Module::GROUP_FINDER, Opcode::GroupFinder::CMSG_GET_SPECTATE_LIST, HandleGetSpectateList);
        DC_REGISTER_HANDLER(Module::GROUP_FINDER, Opcode::GroupFinder::CMSG_START_SPECTATE, HandleStartSpectate);
        DC_REGISTER_HANDLER(Module::GROUP_FINDER, Opcode::GroupFinder::CMSG_STOP_SPECTATE, HandleStopSpectate);

        // Scheduled events
        DC_REGISTER_HANDLER(Module::GROUP_FINDER, Opcode::GroupFinder::CMSG_CREATE_EVENT, HandleCreateEvent);
        DC_REGISTER_HANDLER(Module::GROUP_FINDER, Opcode::GroupFinder::CMSG_SIGNUP_EVENT, HandleSignupEvent);
        DC_REGISTER_HANDLER(Module::GROUP_FINDER, Opcode::GroupFinder::CMSG_CANCEL_SIGNUP, HandleCancelSignup);
        DC_REGISTER_HANDLER(Module::GROUP_FINDER, Opcode::GroupFinder::CMSG_GET_SCHEDULED_EVENTS, HandleGetScheduledEvents);
        DC_REGISTER_HANDLER(Module::GROUP_FINDER, Opcode::GroupFinder::CMSG_GET_MY_SIGNUPS, HandleGetMySignups);
        DC_REGISTER_HANDLER(Module::GROUP_FINDER, Opcode::GroupFinder::CMSG_CANCEL_EVENT, HandleCancelEvent);

        LOG_INFO("dc.addon", "Group Finder module handlers registered");
    }

}  // namespace GroupFinder
}  // namespace DCAddon

// ============================================================================
// WORLD SCRIPT: Manages GroupFinderMgr lifecycle
// ============================================================================

class GroupFinderWorldScript : public WorldScript
{
public:
    // Explicit hook list (WorldScript expands an empty list to all hooks, so
    // this is equivalent to the old form; spelled out for consistency).
    GroupFinderWorldScript()
        : WorldScript("GroupFinderWorldScript",
            { WORLDHOOK_ON_STARTUP, WORLDHOOK_ON_UPDATE }) {}

    void OnStartup() override
    {
        LOG_INFO("dc.groupfinder", "Initializing Group Finder Manager...");
        DCAddon::sGroupFinderMgr.Initialize();
    }

    void OnUpdate(uint32 diff) override
    {
        DarkChaos::ScopedUpdateProfiler _prof("GroupFinder");
        DCAddon::sGroupFinderMgr.Update(diff);
    }
};

// ============================================================================
// PLAYER SCRIPT: Cleanup player data on logout
// ============================================================================

class GroupFinderPlayerScript : public PlayerScript
{
public:
    GroupFinderPlayerScript() : PlayerScript("GroupFinderPlayerScript", { PLAYERHOOK_ON_LOGOUT }) {}

    void OnPlayerLogout(Player* player) override
    {
        if (player)
        {
            DCAddon::sGroupFinderMgr.CleanupPlayerData(player->GetGUID().GetCounter());
        }
    }
};

void AddSC_dc_addon_groupfinder()
{
    DCAddon::GroupFinder::RegisterHandlers();
    new GroupFinderWorldScript();
    new GroupFinderPlayerScript();
}
