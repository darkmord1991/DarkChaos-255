/*
 * This file is part of the AzerothCore Project. See AUTHORS file for
 * Copyright information.
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Affero General Public License as published by the
 * Free Software Foundation; either version 3 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Affero General Public License
 * for more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

// Rare respawn announcer and map markers for the DC custom continents
// (RareSpawn.Announce.Maps).
//
// The core has no OnCreatureRespawn hook, and OnCreatureAddWorld alone is not a
// respawn signal: it also fires on initial map load and every time a grid is
// reloaded because a player walked back into the area. Announcing on that hook
// by itself would spam a rare that nobody killed.
//
// So the announce is armed by a kill and fired by the following add-to-world:
//
//   OnUnitDeath        -> remember the creature_template entry as "pending",
//                         and push a killed status so the map pin goes stale
//   OnCreatureAddWorld -> if pending, chat announce + live status, and disarm
//
// The pending set is keyed on the template ENTRY, not the spawn id, because the
// multi-point rares are pooled (pool ids 133000101+, see
// Custom/Custom feature SQLs/worlddb/RareSpawns/): the rare that comes back is a
// different spawn point from the one that died, so a spawn-id key would never
// match.
//
// Every layer of a map (MapLayer.h) has its own rares, so all state here is kept
// by layer and entry, and only players of that layer hear of a change. The
// registry of the first layer is built at the start and lists every rare. A
// further layer starts with all of them alive and only adds a record when one
// of its rares dies. dc_rare_loot.cpp keeps the loot of a rare from being
// taken once per layer.
//
// Both hooks run on map-update threads, which may be several. The pending set is
// mutex-guarded, and the broadcast itself is queued and drained on the world
// thread in OnUpdate rather than iterating the session list from a map thread.
//
// Alongside the event pushes there is an in-memory registry of every tracked
// rare and whether it is currently up. Kill/respawn pushes alone tell a client
// nothing about a rare that has been standing there since before it logged in,
// so DCAddon::RareSpawns::SendSnapshot() dumps that registry on the world-content
// request (see dc_addon_world.cpp) and again when the player changes the map: the
// dump holds one map only, and the client asks for world content just once per login.

#include "Chat.h"
#include "Config.h"
#include "Creature.h"
#include "DBCStores.h"
#include "DBCStructure.h"
#include "DatabaseEnv.h"
#include "GameTime.h"
#include "Log.h"
#include "Map.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SharedDefines.h"
#include "StringConvert.h"
#include "StringFormat.h"
#include "Tokenize.h"
#include "World.h"
#include "WorldSession.h"
#include "WorldSessionMgr.h"
#include "MapMgr.h"
#include "DC/CrossSystem/CrossSystemMapCoords.h"
#include "DC/AddonExtension/dc_addon_namespace.h"
#include "dc_rare_spawns.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <map>
#include <mutex>
#include <set>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
#include "dc_update_profiler.h"

namespace
{
    enum RareAnnounceScope : uint32
    {
        RARE_ANNOUNCE_SCOPE_ZONE  = 0,
        RARE_ANNOUNCE_SCOPE_MAP   = 1,
        RARE_ANNOUNCE_SCOPE_WORLD = 2
    };

    struct RareAnnounceConfig
    {
        bool enabled{true};
        bool includeRareElite{true};
        bool addonPush{true};
        uint32 minRespawnSecs{3600};
        uint32 cooldownSecs{600};
        uint32 scope{RARE_ANNOUNCE_SCOPE_ZONE};
        std::unordered_set<uint32> maps;
        std::unordered_set<uint32> quietMaps;
        std::unordered_map<uint32, uint32> mapMinRespawnSecs;
    };

    RareAnnounceConfig sConfig;

    // Records per snapshot message. The Broken Isles alone track about 190 rares, near 50 KB in one message.
    constexpr uint32 SNAPSHOT_BATCH_SIZE = 40;

    // Layer and creature_template entry (not spawn id, see above). Sorted, so the
    // records of the first layer come first.
    using RareKey = std::pair<uint32, uint32>;

    // Live registry: one record per tracked rare, see RareKey.
    struct RareState
    {
        uint32 entry{0};
        uint32 layer{0};
        std::string name;
        uint32 mapId{0};
        uint32 zoneId{0};
        uint32 pageZoneId{0};       // zone whose map page shows the pin; nx/ny belong to that page
        std::string zoneName;
        float nx{0.0f};
        float ny{0.0f};
        bool hasNormalized{false};
        bool alive{true};
        time_t respawnAt{0};
    };

    // Queued broadcast: the rare's state copied out of the Creature while it is
    // still guaranteed alive on the map thread, plus how to present it.
    struct RareAnnouncement
    {
        RareState state;
        std::string action;
        bool chat{false};
    };

    std::mutex sStateMutex;
    std::set<RareKey> sPendingRespawn;
    std::map<RareKey, time_t> sLastAnnounce;
    std::map<RareKey, RareState> sRares;

    std::mutex sQueueMutex;
    std::vector<RareAnnouncement> sQueue;

    std::vector<uint32> ParseIdList(std::string csv)
    {
        csv.erase(std::remove_if(csv.begin(), csv.end(),
            [](unsigned char c) { return std::isspace(c); }), csv.end());

        std::vector<uint32> ids;
        for (std::string_view token : Acore::Tokenize(csv, ',', false))
            if (Optional<uint32> id = Acore::StringTo<uint32>(token))
                ids.push_back(*id);

        return ids;
    }

    // "map:seconds" pairs, for example "870:1800,1064:2700".
    std::unordered_map<uint32, uint32> ParseIdValueList(std::string const& csv)
    {
        std::unordered_map<uint32, uint32> values;
        for (std::string_view token : Acore::Tokenize(csv, ',', false))
        {
            std::vector<std::string_view> const pair = Acore::Tokenize(token, ':', false);
            if (pair.size() != 2)
                continue;

            Optional<uint32> const id = Acore::StringTo<uint32>(pair[0]);
            Optional<uint32> const value = Acore::StringTo<uint32>(pair[1]);
            if (id && value)
                values[*id] = *value;
        }

        return values;
    }

    void LoadConfig()
    {
        sConfig.enabled = sConfigMgr->GetOption<bool>("RareSpawn.Announce.Enable", true);
        sConfig.includeRareElite = sConfigMgr->GetOption<bool>("RareSpawn.Announce.IncludeRareElite", true);
        sConfig.addonPush = sConfigMgr->GetOption<bool>("RareSpawn.Announce.AddonPush", true);
        sConfig.minRespawnSecs = sConfigMgr->GetOption<uint32>("RareSpawn.Announce.MinRespawnSecs", 3600);
        sConfig.cooldownSecs = sConfigMgr->GetOption<uint32>("RareSpawn.Announce.Cooldown", 600);
        sConfig.scope = sConfigMgr->GetOption<uint32>("RareSpawn.Announce.Scope", RARE_ANNOUNCE_SCOPE_ZONE);

        if (sConfig.scope > RARE_ANNOUNCE_SCOPE_WORLD)
        {
            LOG_WARN("scripts.dc", "RareSpawn.Announce.Scope = {} is out of range, falling back to zone scope",
                sConfig.scope);
            sConfig.scope = RARE_ANNOUNCE_SCOPE_ZONE;
        }

        sConfig.maps.clear();
        for (uint32 mapId : ParseIdList(sConfigMgr->GetOption<std::string>("RareSpawn.Announce.Maps",
            "750,751,37,646,752,753,870,1064,1220")))
            sConfig.maps.insert(mapId);

        sConfig.quietMaps.clear();
        for (uint32 mapId : ParseIdList(sConfigMgr->GetOption<std::string>("RareSpawn.Announce.QuietMaps",
            "646,752,753,870,1064,1220")))
            sConfig.quietMaps.insert(mapId);

        sConfig.mapMinRespawnSecs = ParseIdValueList(sConfigMgr->GetOption<std::string>(
            "RareSpawn.Announce.MapMinRespawnSecs", "646:300,752:300,753:300,870:1800,1064:2700"));

        LOG_INFO("scripts.dc", "RareSpawnAnnounce: {}, {} map(s), min respawn {}s, scope {}",
            sConfig.enabled ? "enabled" : "disabled", sConfig.maps.size(), sConfig.minRespawnSecs, sConfig.scope);
    }

    bool IsTrackedRank(uint32 rank)
    {
        if (rank == CREATURE_ELITE_RARE)
            return true;

        return rank == CREATURE_ELITE_RAREELITE && sConfig.includeRareElite;
    }

    // Some continents have rares on shorter timers; their own limit replaces the general one.
    uint32 GetMinRespawnSecs(uint32 mapId)
    {
        auto itr = sConfig.mapMinRespawnSecs.find(mapId);
        return itr != sConfig.mapMinRespawnSecs.end() ? itr->second : sConfig.minRespawnSecs;
    }

    // A creature qualifies only if it is a DB spawn (GetSpawnId() != 0) on a
    // configured map, of a tracked rank, whose respawn delay clears the
    // announce threshold. The delay gate is what keeps five-minute filler
    // spawns off the wire even if someone re-imports them.
    bool IsTrackedRare(Creature const* creature)
    {
        if (!creature || !creature->GetSpawnId())
            return false;

        if (sConfig.maps.find(creature->GetMapId()) == sConfig.maps.end())
            return false;

        CreatureTemplate const* tmpl = creature->GetCreatureTemplate();
        if (!tmpl || !IsTrackedRank(tmpl->rank))
            return false;

        // A rare in a quest phase is not there for most players, so it gets no pin.
        if (!(creature->GetPhaseMask() & PHASEMASK_NORMAL))
            return false;

        return creature->GetRespawnDelay() >= GetMinRespawnSecs(creature->GetMapId());
    }

    uint32 GetLayer(WorldObject const* object)
    {
        Map const* map = object->FindMap();
        return map ? map->GetLayer() : 0;
    }

    RareKey GetKey(Creature const* creature)
    {
        return { GetLayer(creature), creature->GetEntry() };
    }

    std::string GetZoneName(uint32 zoneId)
    {
        if (AreaTableEntry const* area = sAreaTableStore.LookupEntry(zoneId))
            if (area->area_name[0])
                return area->area_name[0];

        return "an unknown region";
    }

    // Size of a zone's map page in square yards, 0 for a zone without a page.
    float GetMapPageSize(uint32 zoneId)
    {
        float left = 0.0f;
        float top = 0.0f;
        float right = 100.0f;
        float bottom = 100.0f;
        Zone2MapCoordinates(left, top, zoneId);
        Zone2MapCoordinates(right, bottom, zoneId);

        // Without a page the coordinates come back as they were.
        if (left == 0.0f && top == 0.0f && right == 100.0f && bottom == 100.0f)
            return 0.0f;

        return std::fabs((right - left) * (bottom - top));
    }

    // Map pins need zone-normalized 0..1 coordinates, not world coordinates.
    // All six map-750 zones have WorldMapArea rows keyed by area id, so
    // Map2ZoneCoordinates resolves them; Azshara Crater (area 268) is covered by
    // the CustomBounds fallback inside the helper. When neither works the fields
    // are omitted and the client keeps whatever position it had, the same
    // contract the world-boss push uses.
    //
    // Some zones have no map page (Blackrock Mountain on map 753). Such a rare goes
    // on the smallest page of its map that shows the place.
    void FillNormalized(RareState& state, float x, float y)
    {
        using DarkChaos::CrossSystem::MapCoords::TryComputeNormalized;

        state.pageZoneId = state.zoneId;
        state.hasNormalized = TryComputeNormalized(state.zoneId, x, y, state.nx, state.ny);
        if (state.hasNormalized)
            return;

        float smallest = 0.0f;
        for (AreaTableEntry const* area : sAreaTableStore)
        {
            if (area->mapid != state.mapId || area->zone)
                continue;

            float const size = GetMapPageSize(area->ID);
            if (size <= 0.0f || (state.hasNormalized && size >= smallest))
                continue;

            float nx = 0.0f;
            float ny = 0.0f;
            if (!TryComputeNormalized(area->ID, x, y, nx, ny))
                continue;

            smallest = size;
            state.pageZoneId = area->ID;
            state.nx = nx;
            state.ny = ny;
            state.hasNormalized = true;
        }
    }

    void Enqueue(Creature const* creature, char const* action, bool alive, bool chat)
    {
        RareState state;
        state.entry = creature->GetEntry();
        state.layer = GetLayer(creature);
        state.name = creature->GetName();
        state.mapId = creature->GetMapId();
        state.zoneId = creature->GetZoneId();
        state.zoneName = GetZoneName(state.zoneId);
        state.alive = alive;
        state.respawnAt = alive ? 0 : GameTime::GetGameTime().count() + creature->GetRespawnDelay();
        FillNormalized(state, creature->GetPositionX(), creature->GetPositionY());

        {
            std::lock_guard<std::mutex> guard(sStateMutex);

            // Never trade a known-good pin position for an unresolvable one.
            auto stored = sRares.find({ state.layer, state.entry });
            if (stored == sRares.end())
                stored = sRares.find({ 0, state.entry });
            if (!state.hasNormalized && stored != sRares.end() && stored->second.hasNormalized)
            {
                state.pageZoneId = stored->second.pageZoneId;
                state.nx = stored->second.nx;
                state.ny = stored->second.ny;
                state.hasNormalized = true;
            }

            sRares[{ state.layer, state.entry }] = state;
        }

        RareAnnouncement announcement;
        announcement.state = std::move(state);
        announcement.action = action;
        announcement.chat = chat;

        std::lock_guard<std::mutex> guard(sQueueMutex);
        sQueue.push_back(std::move(announcement));
    }

    // One JSON shape for the kill push, the respawn push and the login snapshot,
    // so the three can never disagree about a rare.
    //
    // "mapId" carries the ZONE id of the map page, not the server map id: DC-Mapupgrades matches
    // server-provided entities by resolving the map the player has open to a zone
    // id (MAP_TO_ZONE / CUSTOM_ZONE_MAPPING) and comparing against this field
    // (Pins.lua EntityMatchesMap). serverMapId rides along for anything that
    // wants the real map.
    DCAddon::JsonValue BuildRecordJson(RareState const& state, std::string const& action)
    {
        DCAddon::JsonValue record;
        record.SetObject();
        record.Set("entry", DCAddon::JsonValue((int32)state.entry));
        record.Set("name", DCAddon::JsonValue(state.name));
        record.Set("mapId", DCAddon::JsonValue((int32)state.pageZoneId));
        record.Set("serverMapId", DCAddon::JsonValue((int32)state.mapId));
        record.Set("zoneId", DCAddon::JsonValue((int32)state.zoneId));
        record.Set("zone", DCAddon::JsonValue(state.zoneName));
        record.Set("active", DCAddon::JsonValue(state.alive));
        record.Set("status", DCAddon::JsonValue(state.alive ? "active" : "dead"));
        record.Set("action", DCAddon::JsonValue(action));

        if (state.hasNormalized)
        {
            record.Set("nx", DCAddon::JsonValue(state.nx));
            record.Set("ny", DCAddon::JsonValue(state.ny));
        }

        if (!state.alive && state.respawnAt)
        {
            time_t const now = GameTime::GetGameTime().count();
            record.Set("spawnIn", DCAddon::JsonValue(
                state.respawnAt > now ? static_cast<int32>(state.respawnAt - now) : 0));
        }

        return record;
    }

    // A player on another map only hears of the first layer, or a rare would be announced once per layer.
    bool IsInLayer(Player const* player, RareState const& state)
    {
        return state.layer == (player->GetMapId() == state.mapId ? GetLayer(player) : 0);
    }

    bool IsInScope(Player const* player, RareState const& state)
    {
        switch (sConfig.scope)
        {
            case RARE_ANNOUNCE_SCOPE_ZONE:
                return player->GetMapId() == state.mapId && player->GetZoneId() == state.zoneId;
            case RARE_ANNOUNCE_SCOPE_MAP:
                return player->GetMapId() == state.mapId;
            default:
                return true;
        }
    }

    void Broadcast(RareAnnouncement const& announcement)
    {
        RareState const& state = announcement.state;

        std::string const text = Acore::StringFormat("|cFFA335EE[Rare]|r {} has respawned in {}!",
            state.name, state.zoneName);

        // WRLD is the module that already owns world bosses, hotspots and rares.
        DCAddon::JsonValue raresJson;
        raresJson.SetArray();
        raresJson.Push(BuildRecordJson(state, announcement.action));

        DCAddon::JsonMessage message(DCAddon::Module::WORLD, DCAddon::Opcode::World::SMSG_UPDATE);
        message.Set("rares", raresJson);

        uint32 recipients = 0;
        for (auto const& session : sWorldSessionMgr->GetAllSessions())
        {
            Player* player = session.second ? session.second->GetPlayer() : nullptr;
            if (!player || !player->IsInWorld() || !IsInLayer(player, state))
                continue;

            // The chat line is scope-limited, but the pin update is not: a player
            // with the Ashenvale map open while standing in Felwood still wants
            // the pin to be truthful. Pin state follows the map, chat follows the
            // configured scope.
            bool const inChatScope = announcement.chat && IsInScope(player, state);
            bool const inPinScope = sConfig.addonPush && player->GetMapId() == state.mapId;

            if (!inChatScope && !inPinScope)
                continue;

            if (inChatScope)
                ChatHandler(player->GetSession()).SendSysMessage(text);

            if (inPinScope)
                message.Send(player);

            ++recipients;
        }

        LOG_DEBUG("scripts.dc", "RareSpawnAnnounce: {} (entry {}) {} on map {} layer {} zone {}, sent to {} player(s)"
            "{}",
            state.name, state.entry, announcement.action, state.mapId, state.layer + 1,
            state.zoneId, recipients, state.hasNormalized ? "" : " (no map position)");
    }

    std::string BuildMapList()
    {
        std::string mapList;
        for (uint32 mapId : sConfig.maps)
        {
            if (!mapList.empty())
                mapList += ',';

            mapList += std::to_string(mapId);
        }

        return mapList;
    }

    // Enumerate every tracked rare once at startup so a client that logs in can
    // be told what is currently up, not just what changes from now on. Assumed
    // alive here; SeedPendingFromRespawnTable() then marks the ones that are down.
    //
    // A pooled rare has several spawn points and only one is live, and which one
    // is not knowable without asking the map (whose grids may not be loaded). The
    // first spawn point wins as the initial pin position; the first respawn event
    // corrects it to the real one.
    void BuildRegistry()
    {
        if (sConfig.maps.empty())
            return;

        QueryResult result = WorldDatabase.Query(
            "SELECT c.id, c.map, c.zoneId, c.position_x, c.position_y, c.position_z, c.spawntimesecs, "
            "ct.rank, ct.name FROM creature c JOIN creature_template ct ON ct.entry = c.id "
            "WHERE c.map IN ({}) AND (c.phaseMask & {}) <> 0", BuildMapList(), uint32(PHASEMASK_NORMAL));

        if (!result)
            return;

        uint32 tracked = 0;
        uint32 unplaceable = 0;
        do
        {
            Field* fields = result->Fetch();
            // Widths match the column types (creature.map / creature.zoneId are
            // smallint, creature_template.rank is tinyint) so strict-type builds
            // stay quiet.
            uint32 const entry = fields[0].Get<uint32>();
            uint32 const mapId = fields[1].Get<uint16>();
            uint32 zoneId = fields[2].Get<uint16>();
            float const x = fields[3].Get<float>();
            float const y = fields[4].Get<float>();
            float const z = fields[5].Get<float>();
            uint32 const spawnTime = fields[6].Get<uint32>();
            uint32 const rank = fields[7].Get<uint8>();

            if (!IsTrackedRank(rank) || spawnTime < GetMinRespawnSecs(mapId))
                continue;

            std::lock_guard<std::mutex> guard(sStateMutex);
            if (sRares.find({ 0, entry }) != sRares.end())
                continue;

            // creature.zoneId is a cached helper column: 0 on some imports (all of
            // map 37), out of date on others (Julak-Doom: Arathi instead of Highland
            // Rim). Resolve it from terrain when it is empty or its map page does not
            // show the place, but never on a map missing from Map.dbc - CreateBaseMap
            // ASSERTs on those.
            float nx = 0.0f;
            float ny = 0.0f;
            if (!DarkChaos::CrossSystem::MapCoords::TryComputeNormalized(zoneId, x, y, nx, ny)
                && sMapStore.LookupEntry(mapId))
                zoneId = sMapMgr->GetZoneId(PHASEMASK_NORMAL, mapId, x, y, z);

            RareState state;
            state.entry = entry;
            state.name = fields[8].Get<std::string>();
            state.mapId = mapId;
            state.zoneId = zoneId;
            state.zoneName = GetZoneName(zoneId);
            state.alive = true;
            state.respawnAt = 0;
            FillNormalized(state, x, y);

            if (!state.hasNormalized)
                ++unplaceable;

            sRares[{ 0, entry }] = std::move(state);
            ++tracked;
        } while (result->NextRow());

        LOG_INFO("scripts.dc", "RareSpawnAnnounce: tracking {} rare(s) across {} map(s), {} without a map position",
            tracked, sConfig.maps.size(), unplaceable);
    }

    // A rare killed before a restart has a row in characters.creature_respawn and
    // will come back after the server is up. Without re-arming from that table the
    // announcement is silently lost for every rare that was down at shutdown, and
    // the login snapshot would claim it is up.
    void SeedPendingFromRespawnTable()
    {
        if (sConfig.maps.empty())
            return;

        QueryResult result = CharacterDatabase.Query(
            "SELECT guid, respawnTime FROM creature_respawn WHERE instanceId = 0 AND mapId IN ({})",
            BuildMapList());

        if (!result)
            return;

        uint32 seeded = 0;
        do
        {
            Field* fields = result->Fetch();
            ObjectGuid::LowType spawnId = fields[0].Get<uint32>();
            time_t const respawnAt = static_cast<time_t>(fields[1].Get<uint32>());

            CreatureData const* data = sObjectMgr->GetCreatureData(spawnId);
            if (!data || data->spawntimesecs < GetMinRespawnSecs(data->mapid))
                continue;

            CreatureTemplate const* tmpl = sObjectMgr->GetCreatureTemplate(data->id);
            if (!tmpl || !IsTrackedRank(tmpl->rank))
                continue;

            std::lock_guard<std::mutex> guard(sStateMutex);
            if (sPendingRespawn.insert({ 0, data->id }).second)
                ++seeded;

            auto stored = sRares.find({ 0, data->id });
            if (stored != sRares.end())
            {
                stored->second.alive = false;
                stored->second.respawnAt = respawnAt;
            }
        } while (result->NextRow());

        LOG_INFO("scripts.dc", "RareSpawnAnnounce: re-armed {} rare(s) that were dead at shutdown", seeded);
    }

    // For a further layer. Without a record of its own nobody has killed the rare there. Called under sStateMutex.
    RareState GetStateInLayer(RareState const& first, uint32 layer)
    {
        if (auto const itr = sRares.find({ layer, first.entry }); itr != sRares.end())
            return itr->second;

        RareState state = first;
        state.layer = layer;
        state.alive = true;
        state.respawnAt = 0;
        return state;
    }

    class RareSpawnAnnounceUnitScript : public UnitScript
    {
    public:
        RareSpawnAnnounceUnitScript() : UnitScript("RareSpawnAnnounceUnitScript", true, { UNITHOOK_ON_UNIT_DEATH }) { }

        void OnUnitDeath(Unit* unit, Unit* /*killer*/) override
        {
            if (!sConfig.enabled || !unit)
                return;

            Creature const* creature = unit->ToCreature();
            if (!IsTrackedRare(creature))
                return;

            {
                std::lock_guard<std::mutex> guard(sStateMutex);
                sPendingRespawn.insert(GetKey(creature));
            }

            // Status-only push, no chat line: the pin has to stop claiming the
            // rare is up the moment it dies, otherwise it lies for hours.
            Enqueue(creature, "killed", false, false);
        }
    };

    class RareSpawnAnnounceCreatureScript : public AllCreatureScript
    {
    public:
        RareSpawnAnnounceCreatureScript() : AllCreatureScript("RareSpawnAnnounceCreatureScript",
            { ALLCREATUREHOOK_ON_CREATURE_ADD_WORLD }) { }

        void OnCreatureAddWorld(Creature* creature) override
        {
            if (!sConfig.enabled)
                return;

            if (!IsTrackedRare(creature))
                return;

            RareKey const key = GetKey(creature);
            time_t const now = GameTime::GetGameTime().count();
            bool announce = true;

            {
                std::lock_guard<std::mutex> guard(sStateMutex);

                // Not armed by a kill: initial spawn or a grid reload, stay quiet.
                auto pending = sPendingRespawn.find(key);
                if (pending == sPendingRespawn.end())
                    return;

                sPendingRespawn.erase(pending);

                auto last = sLastAnnounce.find(key);
                if (last != sLastAnnounce.end() && now - last->second < static_cast<time_t>(sConfig.cooldownSecs))
                    announce = false; // no chat line, but the map pin still has to come back to life
                else
                    sLastAnnounce[key] = now;
            }

            Enqueue(creature, "respawn", true, announce && !sConfig.quietMaps.count(creature->GetMapId()));
        }
    };

    class RareSpawnAnnouncePlayerScript : public PlayerScript
    {
    public:
        RareSpawnAnnouncePlayerScript() : PlayerScript("RareSpawnAnnouncePlayerScript",
            { PLAYERHOOK_ON_MAP_CHANGED }) { }

        void OnPlayerMapChanged(Player* player) override
        {
            // At login the world content that follows the handshake carries the list.
            if (player && player->GetSession() && !player->GetSession()->PlayerLoading())
                DCAddon::RareSpawns::SendSnapshot(player);
        }
    };

    class RareSpawnAnnounceWorldScript : public WorldScript
    {
    public:
        RareSpawnAnnounceWorldScript() : WorldScript("RareSpawnAnnounceWorldScript",
        {
            WORLDHOOK_ON_AFTER_CONFIG_LOAD, WORLDHOOK_ON_STARTUP, WORLDHOOK_ON_UPDATE
        }) { }

        void OnAfterConfigLoad(bool /*reload*/) override
        {
            LoadConfig();
        }

        void OnStartup() override
        {
            LoadConfig();
            if (!sConfig.enabled)
                return;

            BuildRegistry();
            SeedPendingFromRespawnTable();
        }

        void OnUpdate(uint32 /*diff*/) override
        {
            DarkChaos::ScopedUpdateProfiler _prof("RareSpawnAnnounce");
            std::vector<RareAnnouncement> batch;
            {
                std::lock_guard<std::mutex> guard(sQueueMutex);
                if (sQueue.empty())
                    return;

                batch.swap(sQueue);
            }

            for (auto const& announcement : batch)
                Broadcast(announcement);
        }
    };
}

void DCAddon::RareSpawns::SendSnapshot(Player* player)
{
    if (!sConfig.enabled || !sConfig.addonPush || !player || !player->GetSession())
        return;

    if (DCAddon::IsBotRecipient(player))
        return;

    uint32 const mapId = player->GetMapId();
    if (sConfig.maps.find(mapId) == sConfig.maps.end())
        return;

    uint32 const layer = GetLayer(player);

    // The client adds up partial lists, so a long one goes out in several messages.
    std::vector<DCAddon::JsonValue> batches;
    uint32 count = 0;
    {
        std::lock_guard<std::mutex> guard(sStateMutex);
        for (auto const& [key, first] : sRares)
        {
            if (key.first)                                  // the first layer has every rare
                break;

            if (first.mapId != mapId)
                continue;

            if (count % SNAPSHOT_BATCH_SIZE == 0)
                batches.emplace_back().SetArray();

            batches.back().Push(BuildRecordJson(layer ? GetStateInLayer(first, layer) : first, "snapshot"));
            ++count;
        }
    }

    for (DCAddon::JsonValue& raresJson : batches)
    {
        DCAddon::JsonMessage message(DCAddon::Module::WORLD, DCAddon::Opcode::World::SMSG_UPDATE);
        message.Set("rares", std::move(raresJson));
        message.Send(player);
    }

    LOG_DEBUG("scripts.dc", "RareSpawnAnnounce: sent {} rare(s) on map {} to {}",
        count, mapId, player->GetName());
}

void AddSC_dc_rare_spawn_announce()
{
    new RareSpawnAnnounceUnitScript();
    new RareSpawnAnnounceCreatureScript();
    new RareSpawnAnnouncePlayerScript();
    new RareSpawnAnnounceWorldScript();
}
