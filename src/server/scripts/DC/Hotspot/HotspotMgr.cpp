#include "HotspotMgr.h"
#include "HotspotDefines.h"
#include "HotspotJson.h"
#include "ScriptMgr.h"
#include "Player.h"
#include "SpellAuras.h"
#include "Config.h"
#include "World.h"
#include "Chat.h"
#include "WorldSessionMgr.h"
#include "MapMgr.h"
#include "ObjectMgr.h"
#include "GameTime.h"
#include "StringConvert.h"
#include "GameObject.h"
#include "DBCStores.h"
#include "DBCStructure.h"
#include "DC/AddonExtension/dc_addon_namespace.h"
#include "DC/CrossSystem/EventBus.h"
#include "DC/Progression/dc_xp_rate.h"
#include "DBCStore.h"
#include "DatabaseEnv.h"
#include "DBCEnums.h"
#include "Random.h"
#include "Tokenize.h"
#include <cctype>
#include <sstream>
#include <cmath>
#include <algorithm>
#include <iterator>
#include <limits>
#include <unordered_set>

// Helper to get base map safely. CreateBaseMap ASSERTs (crashes) on map ids
// missing from Map.dbc, and instanceable maps return MapInstanced whose
// players live in private instance copies — neither can host world hotspots,
// and a config typo must not take the server down.
static Map* GetBaseMapSafe(uint32 mapId)
{
    MapEntry const* entry = sMapStore.LookupEntry(mapId);
    if (!entry || entry->Instanceable())
        return nullptr;

    return sMapMgr->CreateBaseMap(mapId);
}

// Zone ids are globally unique across maps, so the allow/deny lists are flat.
static bool IsZoneAllowed(uint32 zoneId)
{
    if (!zoneId)
        return false;

    for (uint32 ex : sHotspotsConfig.excludedZones)
        if (ex == zoneId)
            return false;

    if (sHotspotsConfig.enabledZones.empty())
        return true;

    return std::find(sHotspotsConfig.enabledZones.begin(),
        sHotspotsConfig.enabledZones.end(), zoneId) != sHotspotsConfig.enabledZones.end();
}

static bool IsMapEnabled(uint32 mapId)
{
    for (uint32 id : sHotspotsConfig.enabledMaps)
        if (id == mapId) return true;
    return false;
}

// Parse a comma-separated ID list from a config string ("0, 1,530" → {0,1,530}).
static std::vector<uint32> ParseIdList(std::string csv)
{
    csv.erase(std::remove_if(csv.begin(), csv.end(),
        [](unsigned char c) { return std::isspace(c); }), csv.end());

    std::vector<uint32> ids;
    for (std::string_view token : Acore::Tokenize(csv, ',', false))
        if (Optional<uint32> id = Acore::StringTo<uint32>(token))
            ids.push_back(*id);
    return ids;
}

static bool IsFarEnoughFromExistingHotspots(uint32 mapId, float x, float y)
{
    float minDist = sHotspotsConfig.minDistance;
    if (minDist <= 0.0f)
        return true;

    float minDistSq = minDist * minDist;
    for (auto const& [id, h] : sHotspotMgr->GetGrid().View())
    {
        if (h.mapId != mapId)
            continue;

        float dx = h.x - x;
        float dy = h.y - y;
        if ((dx * dx + dy * dy) < minDistSq)
            return false;
    }

    return true;
}

static uint32 GetPrimaryHotspotAuraSpell()
{
    if (sHotspotsConfig.auraSpell)
        return sHotspotsConfig.auraSpell;

    return sHotspotsConfig.buffSpell;
}

static bool PlayerHasConfiguredHotspotAura(Player const* player, uint32 spellId)
{
    return player && spellId != 0 && player->HasAura(spellId);
}

static bool PlayerHasAnyHotspotAura(Player const* player)
{
    if (!player)
        return false;

    if (PlayerHasConfiguredHotspotAura(player, sHotspotsConfig.auraSpell))
        return true;

    return sHotspotsConfig.buffSpell != sHotspotsConfig.auraSpell &&
        PlayerHasConfiguredHotspotAura(player, sHotspotsConfig.buffSpell);
}

static bool EnsurePrimaryHotspotAura(Player* player)
{
    uint32 spellId = GetPrimaryHotspotAuraSpell();
    if (!player || spellId == 0 || player->HasAura(spellId))
        return false;

    player->CastSpell(player, spellId, true);
    return true;
}

static void RemoveSecondaryHotspotAuras(Player* player)
{
    if (!player)
        return;

    uint32 primarySpellId = GetPrimaryHotspotAuraSpell();

    if (sHotspotsConfig.auraSpell != 0 &&
        sHotspotsConfig.auraSpell != primarySpellId)
        player->RemoveAura(sHotspotsConfig.auraSpell);

    if (sHotspotsConfig.buffSpell != 0 &&
        sHotspotsConfig.buffSpell != primarySpellId)
        player->RemoveAura(sHotspotsConfig.buffSpell);
}

HotspotMgr* HotspotMgr::instance()
{
    static HotspotMgr instance;
    return &instance;
}

HotspotMgr::HotspotMgr() : _nextHotspotId(1) {}
HotspotMgr::~HotspotMgr() {}

void HotspotMgr::LoadConfig()
{
    sHotspotsConfig.enabled = sConfigMgr->GetOption<bool>("Hotspots.Enable", true);
    sHotspotsConfig.duration = sConfigMgr->GetOption<uint32>("Hotspots.Duration", 60);
    sHotspotsConfig.experienceBonus = sConfigMgr->GetOption<uint32>("Hotspots.ExperienceBonus", 100);
    sHotspotsConfig.radius = sConfigMgr->GetOption<float>("Hotspots.Radius", 300.0f);
    sHotspotsConfig.minDistance = sConfigMgr->GetOption<float>("Hotspots.MinDistance", sHotspotsConfig.radius * 2.0f);
    sHotspotsConfig.maxActive = sConfigMgr->GetOption<uint32>("Hotspots.MaxActive", 5);
    sHotspotsConfig.minActive = sConfigMgr->GetOption<uint32>("Hotspots.MinActive", 1);
    sHotspotsConfig.maxPerZone = sConfigMgr->GetOption<uint32>("Hotspots.MaxPerZone", 2);
    sHotspotsConfig.respawnDelay = sConfigMgr->GetOption<uint32>("Hotspots.RespawnDelay", 30);
    sHotspotsConfig.auraSpell = sConfigMgr->GetOption<uint32>("Hotspots.AuraSpell", 800001);
    sHotspotsConfig.buffSpell = sConfigMgr->GetOption<uint32>("Hotspots.BuffSpell", 800001);
    sHotspotsConfig.announceRadius = sConfigMgr->GetOption<float>("Hotspots.AnnounceRadius", 1000.0f);
    sHotspotsConfig.announceSpawn = sConfigMgr->GetOption<bool>("Hotspots.AnnounceSpawn", true);
    sHotspotsConfig.announceExpire = sConfigMgr->GetOption<bool>("Hotspots.AnnounceExpire", true);
    sHotspotsConfig.spawnVisualMarker = sConfigMgr->GetOption<bool>("Hotspots.SpawnVisualMarker", false);
    sHotspotsConfig.markerGameObjectEntry = sConfigMgr->GetOption<uint32>("Hotspots.MarkerGameObjectEntry", 179976);

    // Objectives support
    sHotspotsConfig.objectivesEnabled = sConfigMgr->GetOption<bool>("Hotspots.Objectives.Enable", true);
    sHotspotsConfig.objectiveKillGoal = sConfigMgr->GetOption<uint32>("Hotspots.Objectives.KillGoal", 50);
    sHotspotsConfig.objectiveSurviveMinutes = sConfigMgr->GetOption<uint32>("Hotspots.Objectives.SurviveMinutes", 5);
    sHotspotsConfig.showObjectivesProgress = sConfigMgr->GetOption<bool>("Hotspots.Objectives.ShowProgress", true);

    // Comma-separated ID lists (ConfigMgr has no vector support). EnabledMaps
    // limits where hotspots may appear; EnabledZones (optional) narrows that
    // further, e.g. to the leveling path. Zone IDs are globally unique across
    // maps, so a flat zone list is sufficient (no per-map list needed).
    // Defaults mirror the shipped darkchaos-custom.conf.dist: the DC custom
    // leveling continents, not the stock ones.
    static char const* const DEFAULT_ENABLED_MAPS = "37,850,1410,750,751";
    sHotspotsConfig.enabledMaps = ParseIdList(
        sConfigMgr->GetOption<std::string>("Hotspots.EnabledMaps", DEFAULT_ENABLED_MAPS));
    if (sHotspotsConfig.enabledMaps.empty())
        sHotspotsConfig.enabledMaps = ParseIdList(DEFAULT_ENABLED_MAPS);

    sHotspotsConfig.enabledZones = ParseIdList(
        sConfigMgr->GetOption<std::string>("Hotspots.EnabledZones", ""));
    sHotspotsConfig.excludedZones = ParseIdList(
        sConfigMgr->GetOption<std::string>("Hotspots.ExcludedZones", ""));

    // Harmless no-op before DBC stores load (first OnAfterConfigLoad during
    // boot); rebuilt with real data from OnStartup and on config reload.
    BuildZoneSampleBoxes();
}

void HotspotMgr::LoadFromDB()
{
    // Runs even when the system is disabled: _nextHotspotId must clear any id
    // still present in the table, or enabling Hotspots via .hotspot reload
    // would start issuing ids that collide with live rows on INSERT.
    _loaded = true;

    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_SEL_DC_HOTSPOTS_ACTIVE);
    PreparedQueryResult result = CharacterDatabase.Query(stmt);
    if (!result) return;

    time_t now = GameTime::GetGameTime().count();
    uint32 loaded = 0;
    do
    {
        Field* fields = result->Fetch();
        Hotspot h;
        h.id = fields[0].Get<uint32>();
        // smallint columns: a prepared result hands out the raw bytes, so the type has to match the column.
        h.mapId = fields[1].Get<uint16>();
        h.zoneId = fields[2].Get<uint16>();
        h.x = fields[3].Get<float>();
        h.y = fields[4].Get<float>();
        h.z = fields[5].Get<float>();
        h.spawnTime = static_cast<time_t>(fields[6].Get<uint64>());
        h.expireTime = static_cast<time_t>(fields[7].Get<uint64>());
        // Marker GOs are created dynamically and do not survive a restart;
        // clear the stale guid so SpawnPendingMarkers recreates the marker
        // once a player loads the area.
        h.gameObjectGuid = ObjectGuid::Empty;

        if (h.expireTime > now)
        {
            _grid.Add(h);
            if (h.id >= _nextHotspotId) _nextHotspotId = h.id + 1;
            loaded++;
        }
        else
        {
            // Clean up expired DB entry immediately
            DeleteHotspotFromDB(h.id);
        }

    } while (result->NextRow());

    LOG_INFO("server.loading", "Hotspots: Loaded {} active hotspots from database.", loaded);
}

void HotspotMgr::SaveHotspotToDB(Hotspot const& h)
{
    // REPLACE, not INSERT: a stale row left behind by an unclean shutdown would
    // otherwise fail the insert on the primary key and silently drop
    // persistence for that hotspot.
    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_REP_DC_HOTSPOT_ACTIVE);
    stmt->SetData(0, h.id);
    stmt->SetData(1, uint16(h.mapId));
    stmt->SetData(2, uint16(h.zoneId));
    stmt->SetData(3, h.x);
    stmt->SetData(4, h.y);
    stmt->SetData(5, h.z);
    stmt->SetData(6, uint64(h.spawnTime));
    stmt->SetData(7, uint64(h.expireTime));
    stmt->SetData(8, h.gameObjectGuid.GetRawValue());
    CharacterDatabase.Execute(stmt);
}

void HotspotMgr::DeleteHotspotFromDB(uint32 id)
{
    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_DEL_DC_HOTSPOT_ACTIVE);
    stmt->SetData(0, id);
    CharacterDatabase.Execute(stmt);
}

// Spawn-time eligibility helpers (dynamic; depend on currently-active hotspots)
static bool IsZoneAtCapacity(uint32 zoneId)
{
    if (sHotspotsConfig.maxPerZone == 0)
        return false;

    return sHotspotMgr->GetZoneHotspotCount(zoneId) >= sHotspotsConfig.maxPerZone;
}

static bool IsCityLikeArea(uint32 areaId)
{
    if (!areaId)
        return false;

    AreaTableEntry const* area = sAreaTableStore.LookupEntry(areaId);
    if (!area)
        return false;

    auto isCityFlags = [](uint32 flags)
    {
        return (flags & (AREA_FLAG_CAPITAL | AREA_FLAG_CITY | AREA_FLAG_SLAVE_CAPITAL | AREA_FLAG_SLAVE_CAPITAL2 | AREA_FLAG_TOWN)) != 0;
    };

    if (isCityFlags(area->flags))
        return true;

    if (area->zone != 0)
        if (AreaTableEntry const* parentZone = sAreaTableStore.LookupEntry(area->zone))
            return isCityFlags(parentZone->flags);

    return false;
}

// Authored world-space extents of the level bands hotspots may use.
//
// These are AUTHORITATIVE, not a hint: the DC terrain downport bakes a single
// area id into every ADT of a custom continent (map 750 -> 4923, map 861 ->
// 4925), so Map::GetZoneId() cannot distinguish the seven leveling bands that
// share map 750. Without this table every hotspot on 750 reports zone 4923
// "Hyjal Frontier (113-130)" - the announce text lies to level-80 players
// standing in the Darkshore band, and Hotspots.MaxPerZone caps the entire
// continent instead of each band. Map 751 mostly carries its DC zone ids, but
// some cloned tiles still report the stock zone (characters saved there sit in
// 36, 47, 139 and 267), so its terrain is not trusted either.
//
// Consequences of a map appearing here at all:
//   * spawn discovery only samples inside these boxes on that map;
//   * a position outside all authored content on a banded map is rejected
//     outright, so Moonglade 4928 stays hotspot-free without an exclude entry
//     (Undercity 4940 needs one more step: see BAND_EXCLUSIONS);
//   * the IsCityLikeArea guard is skipped. That guard exists to keep blind
//     map-wide discovery out of Stormwind; a hand-authored band is already an
//     explicit statement of intent. Isles of Giants 5006 carries the
//     SLAVE_CAPITAL flags and would otherwise be silently unusable.
//
// These boxes are used for SAMPLING only. On map 750 the six bands interleave,
// so their bounding boxes necessarily overlap no matter how tight they are
// (measured against live spawn extents: 9 of 15 pairs still overlap; on map
// 751 it is 10 of 28) - which makes a box test useless for deciding WHICH band
// a position is in. That job belongs to the band grids below. A probe aimed at
// one band that lands in another is not wasted: it is simply pooled under the
// band the grid reports.
//
// Extents below are the live creature-spawn footprints (map 750 / 751 / 37).
// Maps 850 and 1410 have almost no creatures (4 and 21 respectively), so their
// boxes stay WorldMapArea-derived - a 4-spawn footprint is not a zone extent.
struct HotspotZoneBand
{
    uint32 mapId;
    uint32 zoneId;
    float minX, maxX, minY, maxY;
};
static constexpr HotspotZoneBand ZONE_BANDS[] =
{
    {   37,  268,  -695.8f,  1248.0f,  -449.5f,   1194.8f   }, // Azshara Crater
    { 1405, 5006,  5334.3f,  6932.32f,   2.91f,   2132.02f  }, // Isles of Giants (WMA)
    {  850, 6000,  2066.67f, 4333.33f, -5166.67f, -1766.67f }, // Stratholme Valley (WMA)
    { 1410, 6100,  4479.17f, 6145.83f, -4025.0f,  -1525.0f  }, // Hyjal Frontier (WMA)
    // DC Hyjal (map 750). 4928 Moonglade is deliberately absent (sanctuary).
    {  750, 4923,  3399.4f,  5770.1f,  -4979.4f,  -1279.7f  }, // Hyjal Frontier (113-130)
    {  750, 4926,  5019.9f,  8246.5f,  -5411.5f,  -2201.5f  }, // Winterspring (104-115)
    {  750, 4927,  3509.3f,  7262.7f,  -2285.8f,   -269.1f  }, // Felwood (96-106)
    {  750, 4929,  4157.9f,  8289.5f,  -1692.4f,   1307.6f  }, // Darkshore (80-90)
    {  750, 4930,  1882.0f,  5051.1f,  -8426.9f,  -3872.1f  }, // Azshara (80-90)
    {  750, 4931,  1195.3f,  4264.7f,  -3793.7f,   2410.1f  }, // Ashenvale (88-98)
    // DC Plaguelands (map 751). 4940 Undercity is deliberately absent
    // (sanctuary capital). Its spawns carry zoneId 4933, so the Tirisfal
    // footprint is taken without the underground ones (see BAND_EXCLUSIONS).
    {  751, 4924,  1273.5f,  3492.4f, -6127.5f, -2411.3f }, // Eastern Plaguelands (152-158)
    {  751, 4932,   101.1f,  3097.7f, -2859.0f,  -184.9f }, // Western Plaguelands (148-153)
    {  751, 4933,  1376.7f,  3150.6f, -1107.9f,  2541.2f }, // Tirisfal Glades (130-136)
    {  751, 4935,  -804.2f,  1516.9f,  -592.5f,  2253.2f }, // Silverpine Forest (134-140)
    {  751, 4936, -1862.7f,  1276.4f, -1838.5f,   670.7f }, // Hillsbrad Foothills (138-144)
    {  751, 4937,  -894.3f,   982.8f, -4886.0f, -1956.0f }, // The Hinterlands (145-150)
    {  751, 4938, -2460.8f,  -561.3f, -5516.3f, -1402.3f }, // Arathi Highlands (142-147)
    {  751, 4939, -1939.8f,  -739.6f,   850.6f,  2049.6f }, // Ruins of Gilneas (130-136)
};

// ---------------------------------------------------------------------------
// Sanctuaries carved out of a banded map, checked before the band grid.
//
// Undercity 4940 lies directly under the Tirisfal band: its spawns carry
// zoneId 4933 and share x/y - and so grid cells - with the Ruins of Lordaeron
// overhead, so turning its cells into '.' would take the Tirisfal surface
// above it down too (268 surface Tirisfal spawns share the footprint). Height
// separates the two cleanly: no live spawn in this box sits between z -20.7
// and -18.9, and the 438 below that line (409 tagged 4933, 28 tagged 4935,
// one untagged) are Undercity's.
//
// Discovery never lands in here by itself - it reads the ADT surface
// (GetHeight from MAX_HEIGHT cannot reach the vmap floors below), which is the
// overworld - so this mainly keeps real positions honest: a player or GM
// standing in Undercity resolves to no band instead of to Tirisfal.
// ---------------------------------------------------------------------------
struct HotspotBandExclusion
{
    uint32 mapId;
    float minX, maxX, minY, maxY;
    float belowZ;
};

static constexpr HotspotBandExclusion BAND_EXCLUSIONS[] =
{
    { 751, 1200.0f, 1950.0f, -50.0f, 550.0f, -20.0f }, // Undercity 4940, under Tirisfal
};

static bool IsInBandExclusion(uint32 mapId, float x, float y, float z)
{
    for (HotspotBandExclusion const& ex : BAND_EXCLUSIONS)
        if (ex.mapId == mapId && x >= ex.minX && x <= ex.maxX && y >= ex.minY && y <= ex.maxY && z < ex.belowZ)
            return true;

    return false;
}

// ---------------------------------------------------------------------------
// Band grid - which level band owns a given position on a multi-band map.
//
// GENERATED from live spawn data, do not hand-edit. Each cell is the majority
// zoneId of the creatures spawned in it. Regenerate with:
//
//   SELECT cy, GROUP_CONCAT(CONCAT(cx,':',code) ORDER BY cx SEPARATOR ' ')
//   FROM (SELECT cx, cy, CASE zoneId WHEN 4923 THEN 'A' WHEN 4926 THEN 'B'
//                WHEN 4927 THEN 'C' WHEN 4929 THEN 'D' WHEN 4930 THEN 'E'
//                WHEN 4931 THEN 'F' ELSE '.' END AS code
//         FROM (SELECT cx, cy, zoneId, ROW_NUMBER() OVER
//                      (PARTITION BY cx, cy ORDER BY cnt DESC, zoneId) rn
//               FROM (SELECT FLOOR(position_x/512) cx, FLOOR(position_y/512) cy,
//                            zoneId, COUNT(*) cnt
//                     FROM creature WHERE map=750 GROUP BY 1,2,3) g) t
//         WHERE rn=1) u GROUP BY cy ORDER BY cy;
//
// Measured against all 18,730 zone-tagged map-750 spawns, a 512yd cell
// reproduces the real zone for 99.0% of them (1024yd: 95.7%, 256yd: 99.9%).
// The alternative that was tried first - nearest band centroid - managed only
// 89.3% overall and 66.5% for Felwood, whose shape no single point captures.
//
// '.' means no authored band: unspawned terrain, or Moonglade 4928 (the three
// '.' cells at the right edge of rows -7..-5), which must stay hotspot-free.
// ---------------------------------------------------------------------------
static constexpr float BAND_GRID_CELL_SIZE = 512.0f;

static constexpr char const* MAP750_BAND_GRID[] =
{
    "....EE........."   , // cellY -17   y  -8704 .. -8193
    "...EEEEE......."   , // cellY -16   y  -8192 .. -7681
    "..EEEEEE......."   , // cellY -15   y  -7680 .. -7169
    ".EEEEEEE......."   , // cellY -14   y  -7168 .. -6657
    ".EEEEEEE......."   , // cellY -13   y  -6656 .. -6145
    "..EEEEEE......."   , // cellY -12   y  -6144 .. -5633
    "..EEEEEE.BBBBB."   , // cellY -11   y  -5632 .. -5121
    "..EEEEAABBBBBB."   , // cellY -10   y  -5120 .. -4609
    "..EEEEAABBBBBB."   , // cellY  -9   y  -4608 .. -4097
    "..FEFAAAABBBBBB"   , // cellY  -8   y  -4096 .. -3585
    ".FFFFAAAAABB..."   , // cellY  -7   y  -3584 .. -3073
    "FFFF.AAAAABB..."   , // cellY  -6   y  -3072 .. -2561
    "FFFFAAAAAACB..."   , // cellY  -5   y  -2560 .. -2049
    "FFFFFCAAACCCD.."   , // cellY  -4   y  -2048 .. -1537
    ".FFFFCCAACCCDDD"   , // cellY  -3   y  -1536 .. -1025
    ".FFFFCCCCCCDDD."   , // cellY  -2   y  -1024 ..  -513
    ".FFFFFCCCDDDDD."   , // cellY  -1   y   -512 ..    -1
    "..FFFFDDDDDDD.."   , // cellY   0   y      0 ..   511
    "..FFFFDDDDDDD.."   , // cellY   1   y    512 ..  1023
    "....FFFD.DD...."   , // cellY   2   y   1024 ..  1535
    "....FFF........"   , // cellY   3   y   1536 ..  2047
    "....F.........."   , // cellY   4   y   2048 ..  2559
};

// Map 751: the same query with map=751 and these codes, with one change - the
// Undercity volume of BAND_EXCLUSIONS is resolved before the grid, so its
// spawns are kept out of the vote:
//
//   CASE zoneId WHEN 4924 THEN 'A' WHEN 4932 THEN 'B' WHEN 4933 THEN 'C'
//               WHEN 4935 THEN 'D' WHEN 4936 THEN 'E' WHEN 4937 THEN 'F'
//               WHEN 4938 THEN 'G' WHEN 4939 THEN 'H' ELSE '.' END
//   ... FROM creature WHERE map=751 AND NOT (position_x BETWEEN 1200 AND 1950
//         AND position_y BETWEEN -50 AND 550 AND position_z < -20) GROUP BY 1,2,3
//
// (Counted in, the underground spawns hand cell (2,0) to Tirisfal 206 : 104;
// on the surface it is Silverpine 76 : Tirisfal 63.)
//
// Measured against the 14,470 zone-tagged map-751 spawns outside that volume,
// a 512yd cell reproduces the real zone for 97.7% of them (256yd: 99.4%,
// 1024yd: 89.0%). Per band: Eastern Plaguelands 99.5, Western Plaguelands
// 98.7, Tirisfal 95.5, Silverpine 98.4, Hillsbrad 97.7, Hinterlands 99.0,
// Arathi 93.5, Gilneas 97.9. Every miss sits in a cell two bands share. 256yd
// does not pay for itself: a cell nobody spawned in is a '.' and never hosts,
// and the coded ground shrinks from 41.7 to 33.7 million square yards.
//
// No '.' here is a sanctuary - they are unspawned terrain. Undercity is kept
// out by BAND_EXCLUSIONS, not by the grid.
static constexpr char const* MAP751_BAND_GRID[] =
{
    ".......AAA.."   , // cellY -12   y  -6144 .. -5633
    "G.......AAA."   , // cellY -11   y  -5632 .. -5121
    "G..FFF.AAAAA"   , // cellY -10   y  -5120 .. -4609
    "...FFFF.AAAA"   , // cellY  -9   y  -4608 .. -4097
    "..GFFFFAAAAA"   , // cellY  -8   y  -4096 .. -3585
    "GGGGFF.AAAAA"   , // cellY  -7   y  -3584 .. -3073
    "GGGGFF.BAAAA"   , // cellY  -6   y  -3072 .. -2561
    "GGGGFFBBBBA."   , // cellY  -5   y  -2560 .. -2049
    "GGGGEEEBBBBB"   , // cellY  -4   y  -2048 .. -1537
    "GGEEEEBBBBBB"   , // cellY  -3   y  -1536 .. -1025
    ".EEEEEEEBCCC"   , // cellY  -2   y  -1024 ..  -513
    "..EEEEEECCCC"   , // cellY  -1   y   -512 ..    -1
    "..EEEEDDCCCC"   , // cellY   0   y      0 ..   511
    ".HHDDDDDCCC."   , // cellY   1   y    512 ..  1023
    ".HHDDDDDCCC."   , // cellY   2   y   1024 ..  1535
    ".HHHDDDDCCC."   , // cellY   3   y   1536 ..  2047
    "...HDDDDCC.."   , // cellY   4   y   2048 ..  2559
};

struct HotspotBandCode
{
    char code;
    uint32 zoneId;
};

struct HotspotBandGrid
{
    uint32 mapId;
    int32 minCellX;
    int32 minCellY;
    uint32 width;
    uint32 height;
    char const* const* rows;
    HotspotBandCode const* codes;
    uint32 codeCount;
};

static constexpr HotspotBandCode MAP750_BAND_CODES[] =
{
    { 'A', 4923 }, { 'B', 4926 }, { 'C', 4927 },
    { 'D', 4929 }, { 'E', 4930 }, { 'F', 4931 },
};

static constexpr HotspotBandCode MAP751_BAND_CODES[] =
{
    { 'A', 4924 }, { 'B', 4932 }, { 'C', 4933 }, { 'D', 4935 },
    { 'E', 4936 }, { 'F', 4937 }, { 'G', 4938 }, { 'H', 4939 },
};

static constexpr HotspotBandGrid BAND_GRIDS[] =
{
    { 750, 2, -17, 15, 22, MAP750_BAND_GRID, MAP750_BAND_CODES,
      static_cast<uint32>(std::size(MAP750_BAND_CODES)) },
    { 751, -5, -12, 12, 17, MAP751_BAND_GRID, MAP751_BAND_CODES,
      static_cast<uint32>(std::size(MAP751_BAND_CODES)) },
};

static HotspotBandGrid const* FindBandGrid(uint32 mapId)
{
    for (HotspotBandGrid const& grid : BAND_GRIDS)
        if (grid.mapId == mapId)
            return &grid;
    return nullptr;
}

// 0 = the position has no authored band (off-grid or a '.' cell).
static uint32 ResolveFromBandGrid(HotspotBandGrid const& grid, float x, float y)
{
    int32 cellX = static_cast<int32>(std::floor(x / BAND_GRID_CELL_SIZE));
    int32 cellY = static_cast<int32>(std::floor(y / BAND_GRID_CELL_SIZE));

    int32 col = cellX - grid.minCellX;
    int32 row = cellY - grid.minCellY;
    if (col < 0 || row < 0 || static_cast<uint32>(col) >= grid.width ||
        static_cast<uint32>(row) >= grid.height)
        return 0;

    char code = grid.rows[row][col];
    for (uint32 i = 0; i < grid.codeCount; ++i)
        if (grid.codes[i].code == code)
            return grid.codes[i].zoneId;

    return 0;
}

static bool MapHasBands(uint32 mapId)
{
    for (HotspotZoneBand const& band : ZONE_BANDS)
        if (band.mapId == mapId)
            return true;
    return false;
}

uint32 HotspotMgr::ResolveZoneAt(uint32 mapId, float x, float y, float z, uint32 terrainZoneId) const
{
    // Sanctuaries first: Undercity shares its x/y (and grid cells) with the
    // Tirisfal band above it, so only height tells them apart.
    if (IsInBandExclusion(mapId, x, y, z))
        return 0;

    // Multi-band maps: the grid is authoritative.
    if (HotspotBandGrid const* grid = FindBandGrid(mapId))
        return ResolveFromBandGrid(*grid, x, y);

    // Single-band maps: the box IS the band, so containment is unambiguous.
    bool banded = false;
    for (HotspotZoneBand const& band : ZONE_BANDS)
    {
        if (band.mapId != mapId)
            continue;

        banded = true;
        if (x >= band.minX && x <= band.maxX && y >= band.minY && y <= band.maxY)
            return band.zoneId;
    }

    if (banded)
        return 0; // outside every authored band

    return terrainZoneId;
}

uint32 HotspotMgr::ResolvePlayerZone(Player* player) const
{
    if (!player)
        return 0;

    return ResolveZoneAt(player->GetMapId(), player->GetPositionX(),
        player->GetPositionY(), player->GetPositionZ(), player->GetZoneId());
}

void HotspotMgr::BuildZoneSampleBoxes()
{
    _zoneSampleBoxes.clear();

    // Surface config mistakes once DBC stores are loaded (GetBaseMapSafe
    // silently skips these at runtime, which would otherwise look like
    // hotspots randomly never spawning on a map).
    if (sMapStore.GetNumRows() > 0)
    {
        for (uint32 mapId : sHotspotsConfig.enabledMaps)
        {
            MapEntry const* entry = sMapStore.LookupEntry(mapId);
            if (!entry)
                LOG_WARN("scripts.dc", "Hotspots: enabled map {} does not exist in Map.dbc - it will be skipped.", mapId);
            else if (entry->Instanceable())
                LOG_WARN("scripts.dc", "Hotspots: enabled map {} is instanceable - it will be skipped.", mapId);
        }
    }

    for (HotspotZoneBand const& band : ZONE_BANDS)
    {
        if (!IsMapEnabled(band.mapId) || !IsZoneAllowed(band.zoneId))
            continue;

        _zoneSampleBoxes.push_back({ band.zoneId, band.mapId, band.minX, band.maxX, band.minY, band.maxY });
    }

    // Overlapping sample boxes are expected and harmless on a gridded map (the
    // grid, not the box, decides the band). On a NON-gridded map the box test
    // is the resolution, so an overlap there really is ambiguous.
    for (size_t i = 0; i < _zoneSampleBoxes.size(); ++i)
    {
        HotspotZoneSampleBox const& a = _zoneSampleBoxes[i];
        if (FindBandGrid(a.mapId))
            continue;

        for (size_t j = i + 1; j < _zoneSampleBoxes.size(); ++j)
        {
            HotspotZoneSampleBox const& b = _zoneSampleBoxes[j];
            if (a.mapId != b.mapId)
                continue;
            if (a.maxX < b.minX || b.maxX < a.minX || a.maxY < b.minY || b.maxY < a.minY)
                continue;

            LOG_WARN("scripts.dc", "Hotspots: zones {} and {} on map {} overlap and map {} has no band grid - positions in the shared region resolve to whichever is listed first. Add a band grid or make the boxes disjoint.",
                a.zoneId, b.zoneId, a.mapId, a.mapId);
        }
    }

    // Drift check: the grid is generated from spawn data, ZONE_BANDS is hand
    // written. If a band has no cells the grid can never name it, and a code
    // with no band entry means the grid outranks a zone nobody configured.
    for (HotspotBandGrid const& grid : BAND_GRIDS)
    {
        if (!IsMapEnabled(grid.mapId))
            continue;

        for (uint32 c = 0; c < grid.codeCount; ++c)
        {
            uint32 zoneId = grid.codes[c].zoneId;

            uint32 cells = 0;
            for (uint32 row = 0; row < grid.height; ++row)
                for (uint32 col = 0; col < grid.width; ++col)
                    if (grid.rows[row][col] == grid.codes[c].code)
                        ++cells;

            bool configured = IsZoneAllowed(zoneId);
            bool listed = false;
            for (HotspotZoneBand const& band : ZONE_BANDS)
                if (band.mapId == grid.mapId && band.zoneId == zoneId)
                    listed = true;

            if (!cells)
                LOG_WARN("scripts.dc", "Hotspots: band zone {} on map {} has no cells in the band grid - it can never be selected. Regenerate the grid.", zoneId, grid.mapId);
            else if (!listed)
                LOG_WARN("scripts.dc", "Hotspots: band grid for map {} yields zone {}, which has no ZONE_BANDS entry - it will never be sampled, only inherited.", grid.mapId, zoneId);
            else if (!configured)
                LOG_INFO("server.loading", "Hotspots: band zone {} on map {} is excluded by config; its {} grid cell(s) will be skipped.", zoneId, grid.mapId, cells);
        }
    }

    // Enabled maps with no authored band stay reachable through the map-wide
    // probes in RefillSpawnPool (lower hit rate, but correct).
    for (uint32 mapId : sHotspotsConfig.enabledMaps)
        if (!MapHasBands(mapId))
            LOG_INFO("server.loading", "Hotspots: map {} has no authored band box; discovery falls back to map-wide sampling.", mapId);

    LOG_INFO("server.loading", "Hotspots: prepared {} zone sampling box(es) for spawn discovery.",
        _zoneSampleBoxes.size());
}

// Static terrain/zone eligibility for a candidate position. Excludes the
// dynamic checks (zone capacity, distance-to-existing) on purpose: those depend
// on currently-active hotspots and are applied at spawn time in PickSpawnPoint,
// so the result here is stable and safe to cache in the spawn pool.
static bool EvaluateCandidateTerrain(Map* map, uint32 mapId, float cx, float cy,
    uint32& outZoneId, float& outZ)
{
    if (!MapMgr::IsValidMapCoord(mapId, cx, cy))
        return false;

    float gz = map->GetHeight(cx, cy, MAX_HEIGHT);
    if (!std::isfinite(gz) || gz <= MIN_HEIGHT)
        return false;

    if (!MapMgr::IsValidMapCoord(mapId, cx, cy, gz))
        return false;

    // A zero terrain zone means the tile carries no area data at all - that is
    // a broken/unextracted tile, not just an unnamed spot.
    uint32 terrainZoneId = map->GetZoneId(PHASEMASK_NORMAL, cx, cy, gz);
    if (!terrainZoneId)
        return false;

    // Recover the level band on the DC downport continents (see ZONE_BANDS).
    uint32 zoneId = sHotspotMgr->ResolveZoneAt(mapId, cx, cy, gz, terrainZoneId);
    if (!IsZoneAllowed(zoneId))
        return false;

    // The city/town guard protects blind map-wide discovery from dropping a
    // hotspot in Stormwind. On a banded map the band table already said yes to
    // this footprint, so applying it there would veto authored content (Isles
    // of Giants 5006 carries the SLAVE_CAPITAL flags).
    if (!MapHasBands(mapId))
    {
        uint32 areaId = map->GetAreaId(PHASEMASK_NORMAL, cx, cy, gz);
        if (IsCityLikeArea(areaId))
            return false;
    }

    constexpr float collisionHeight = 2.0f;
    if (map->IsInWater(PHASEMASK_NORMAL, cx, cy, gz, collisionHeight))
        return false;

    float waterLevel = map->GetWaterLevel(cx, cy);
    if (std::isfinite(waterLevel) && waterLevel > gz - 1.0f)
        return false;

    outZoneId = zoneId;
    outZ = gz;
    return true;
}

// Points kept per sampled band: the floor RefillSpawnPool fills up to and the number loaded from the cache.
constexpr size_t SPAWN_POINTS_PER_BAND = 20;

void HotspotMgr::LoadSpawnPointsFromDB()
{
    _spawnPool.clear();

    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_SEL_DC_HOTSPOT_SPAWN_POINTS);
    PreparedQueryResult result = CharacterDatabase.Query(stmt);
    if (!result)
    {
        LOG_INFO("server.loading", "Hotspots: No cached spawn points; will discover lazily.");
        return;
    }

    // Every band keeps the same small number of points, drawn at random from all of its rows: a restart does not
    // bring back the same spots, and an oversized cache neither skews the split between maps nor slows the picks.
    std::unordered_map<uint32, std::vector<HotspotSpawnPoint>> pointsPerBand;
    std::unordered_map<uint32, uint32> seenPerBand;
    uint32 stale = 0;
    do
    {
        Field* fields = result->Fetch();
        HotspotSpawnPoint p;
        p.dbId   = fields[0].Get<uint32>();
        p.mapId  = fields[1].Get<uint16>();
        p.zoneId = fields[2].Get<uint16>();
        p.x      = fields[3].Get<float>();
        p.y      = fields[4].Get<float>();
        p.z      = fields[5].Get<float>();

        // A cached point is only as good as the band it was sampled for. Keep
        // it only while it still resolves to the band it was saved under.
        // Re-banding it instead looks harmless but is not: every map-751 row
        // predates that map's split into eight bands (all say 4924) and was
        // sampled in its eastern part, so re-banded they would pin Tirisfal's
        // hotspots to a 200-yard strip on its eastern edge (172 points, 3
        // cells) and the Hinterlands' to a 120-yard one - and, being plenty,
        // keep the band floor in RefillSpawnPool from ever sampling those
        // bands properly. A point that now lies outside every band (0) goes
        // the same way rather than spawning in un-authored terrain.
        if (ResolveZoneAt(p.mapId, p.x, p.y, p.z, p.zoneId) != p.zoneId)
        {
            ++stale;
            continue;
        }

        std::vector<HotspotSpawnPoint>& points = pointsPerBand[p.zoneId];
        uint32 const seen = ++seenPerBand[p.zoneId];
        if (points.size() < SPAWN_POINTS_PER_BAND)
            points.push_back(p);
        else if (uint32 const slot = urand(0, seen - 1); slot < points.size())
            points[slot] = p;
    } while (result->NextRow());

    for (auto const& [zoneId, points] : pointsPerBand)
        _spawnPool.insert(_spawnPool.end(), points.begin(), points.end());

    LOG_INFO("server.loading",
        "Hotspots: Loaded {} cached spawn point(s) for {} level band(s); skipped {} cached for a level band they no "
        "longer resolve to.",
        _spawnPool.size(), pointsPerBand.size(), stale);
}

void HotspotMgr::SaveSpawnPointToDB(HotspotSpawnPoint const& p)
{
    CharacterDatabasePreparedStatement* stmt = CharacterDatabase.GetPreparedStatement(CHAR_INS_DC_HOTSPOT_SPAWN_POINT);
    stmt->SetData(0, uint16(p.mapId));
    stmt->SetData(1, uint16(p.zoneId));
    stmt->SetData(2, p.x);
    stmt->SetData(3, p.y);
    stmt->SetData(4, p.z);
    CharacterDatabase.Execute(stmt);
}

void HotspotMgr::RefillSpawnPool()
{
    // Target variety so spawns rarely repeat the same spot.
    // Every sampled band has a floor of its own as well (SPAWN_POINTS_PER_BAND).
    // The pool total alone stops being a signal once other maps have cached
    // thousands of points: a band added later (map 751 went from one band to
    // eight) was then never probed, so it could never host a hotspot.
    constexpr size_t POOL_TARGET = 100;

    if (sHotspotsConfig.enabledMaps.empty())
        return;

    // Count only points that are usable under the CURRENT config. Counting the
    // raw pool size meant a DB full of points for maps that were later disabled
    // parked discovery forever, so hotspots never appeared on a newly enabled
    // map.
    size_t usable = 0;
    std::unordered_map<uint32, size_t> usablePerZone;
    for (HotspotSpawnPoint const& p : _spawnPool)
    {
        if (!IsMapEnabled(p.mapId) || !IsZoneAllowed(p.zoneId))
            continue;

        ++usable;
        ++usablePerZone[p.zoneId];
    }

    // Once the pool as a whole is healthy, spend the probes on the bands still
    // below their floor. Not before: a band that cannot fill (all water, a map
    // that will not load) must not stall discovery everywhere else.
    std::vector<HotspotZoneSampleBox const*> starvedBoxes;
    if (usable >= POOL_TARGET)
    {
        for (HotspotZoneSampleBox const& box : _zoneSampleBoxes)
            if (usablePerZone[box.zoneId] < SPAWN_POINTS_PER_BAND)
                starvedBoxes.push_back(&box);

        if (starvedBoxes.empty())
            return;
    }

    // Bound disk I/O: every cold (unloaded) grid we probe pulls .map/.vmtile/
    // .mmtile off disk (~several ms each). Cap cold-grid loads per call so a
    // single world tick never stalls (2 loads stays under the 25ms profiler
    // threshold); probes into already-loaded grids are cheap and not budgeted.
    // The pool fills over many ticks and persists.
    constexpr uint32 COLD_GRID_BUDGET = 2;
    constexpr uint32 MAX_PROBES = 150;     // total random samples per call
    constexpr size_t MAX_NEW_POINTS = 5;   // stop early once this many are added
    constexpr float MIN_POINT_SPACING_SQ = 100.0f * 100.0f;

    std::vector<uint32> const& maps = sHotspotsConfig.enabledMaps;
    uint32 coldBudget = COLD_GRID_BUDGET;
    size_t added = 0;
    std::vector<HotspotZoneSampleBox const*> boxesOnMap;
    boxesOnMap.reserve(_zoneSampleBoxes.size());

    for (uint32 probe = 0; probe < MAX_PROBES; ++probe)
    {
        if (added >= MAX_NEW_POINTS)
            break;

        // Topping up: probe only the bands below their floor. Otherwise pick
        // the map first, then a band on it. Picking a band uniformly out of the
        // global list instead would give map 751 (eight bands) eight times the
        // probes of map 37 (one), starving the smaller continents.
        uint32 mapId = 0;
        HotspotZoneSampleBox const* box = nullptr;
        if (!starvedBoxes.empty())
        {
            box = starvedBoxes[urand(0, static_cast<uint32>(starvedBoxes.size()) - 1)];
            mapId = box->mapId;
        }
        else
        {
            mapId = maps[urand(0, static_cast<uint32>(maps.size()) - 1)];

            boxesOnMap.clear();
            for (HotspotZoneSampleBox const& candidate : _zoneSampleBoxes)
                if (candidate.mapId == mapId)
                    boxesOnMap.push_back(&candidate);

            if (!boxesOnMap.empty())
                box = boxesOnMap[urand(0, static_cast<uint32>(boxesOnMap.size()) - 1)];
        }

        float cx, cy;
        if (box)
        {
            // Sampling inside an authored band has a far higher hit rate than
            // map-wide random points and keeps the pool inside the leveling
            // zones. On banded maps everything outside a band is rejected by
            // EvaluateCandidateTerrain anyway, so there is nothing to gain
            // from map-wide probes here.
            cx = frand(box->minX, box->maxX);
            cy = frand(box->minY, box->maxY);
        }
        else
        {
            cx = frand(-MAP_HALFSIZE + 1.0f, MAP_HALFSIZE - 1.0f);
            cy = frand(-MAP_HALFSIZE + 1.0f, MAP_HALFSIZE - 1.0f);
        }

        Map* map = GetBaseMapSafe(mapId);
        if (!map)
            continue;

        if (!MapMgr::IsValidMapCoord(mapId, cx, cy))
            continue;

        // Gate cold terrain: once the budget is spent, only probe grids that
        // are already resident (free), otherwise skip to the next sample.
        if (!map->IsGridLoaded(cx, cy))
        {
            if (coldBudget == 0)
                continue;
            --coldBudget; // this probe will trigger a disk load
        }

        uint32 zoneId;
        float gz;
        if (!EvaluateCandidateTerrain(map, mapId, cx, cy, zoneId, gz))
            continue;

        // Avoid clustering near an existing pool entry.
        bool tooClose = false;
        for (HotspotSpawnPoint const& existing : _spawnPool)
        {
            if (existing.mapId != mapId)
                continue;
            float dx = existing.x - cx;
            float dy = existing.y - cy;
            if ((dx * dx + dy * dy) < MIN_POINT_SPACING_SQ)
            {
                tooClose = true;
                break;
            }
        }
        if (tooClose)
            continue;

        HotspotSpawnPoint point;
        point.mapId = mapId;
        point.zoneId = zoneId;
        point.x = cx;
        point.y = cy;
        point.z = gz;
        _spawnPool.push_back(point);
        SaveSpawnPointToDB(point);
        ++added;
    }

    if (added)
        LOG_DEBUG("scripts.dc", "Hotspots: discovered {} new spawn point(s); pool size {}.",
            added, _spawnPool.size());
}

bool HotspotMgr::PickSpawnPoint(HotspotSpawnPoint& out)
{
    if (_spawnPool.empty())
        return false;

    // Collect points eligible right now (dynamic capacity + spacing checks).
    std::vector<HotspotSpawnPoint const*> eligible;
    eligible.reserve(_spawnPool.size());
    for (HotspotSpawnPoint const& p : _spawnPool)
    {
        if (!IsMapEnabled(p.mapId))
            continue;
        if (!IsZoneAllowed(p.zoneId))
            continue;
        if (IsZoneAtCapacity(p.zoneId))
            continue;
        if (!IsFarEnoughFromExistingHotspots(p.mapId, p.x, p.y))
            continue;
        eligible.push_back(&p);
    }

    if (eligible.empty())
        return false;

    // The map is drawn in proportion to its eligible points, exactly as a plain
    // uniform pick did, so the split between continents is unchanged. Within
    // the map every band then gets the same odds: a band's share of the cache
    // says nothing about how much it deserves a hotspot - map 751's Eastern
    // Plaguelands kept ~4,600 points from that map's single-band days, while
    // discovery fills a new band only up to its floor of 20.
    uint32 const mapId = eligible[urand(0, static_cast<uint32>(eligible.size()) - 1)]->mapId;

    std::vector<uint32> bandsOnMap;
    for (HotspotSpawnPoint const* p : eligible)
        if (p->mapId == mapId && std::find(bandsOnMap.begin(), bandsOnMap.end(), p->zoneId) == bandsOnMap.end())
            bandsOnMap.push_back(p->zoneId);

    uint32 const zoneId = bandsOnMap[urand(0, static_cast<uint32>(bandsOnMap.size()) - 1)];

    std::vector<HotspotSpawnPoint const*> inBand;
    for (HotspotSpawnPoint const* p : eligible)
        if (p->mapId == mapId && p->zoneId == zoneId)
            inBand.push_back(p);

    out = *inBand[urand(0, static_cast<uint32>(inBand.size()) - 1)];
    return true;
}

// Create the visual marker GameObject for a hotspot. Caller must ensure the
// grid at (x,y) is already loaded so this never triggers terrain disk I/O.
static ObjectGuid CreateHotspotMarker(Map* map, Hotspot const& h)
{
    if (!sObjectMgr->GetGameObjectTemplate(sHotspotsConfig.markerGameObjectEntry))
        return ObjectGuid::Empty;

    time_t now = GameTime::GetGameTime().count();
    if (h.expireTime <= now)
        return ObjectGuid::Empty;

    GameObject* go = new GameObject();
    if (!go->Create(map->GenerateLowGuid<HighGuid::GameObject>(),
        sHotspotsConfig.markerGameObjectEntry, map, PHASEMASK_NORMAL,
        h.x, h.y, h.z + 0.5f, 0.0f, G3D::Quat(), 255, GO_STATE_READY))
    {
        delete go;
        return ObjectGuid::Empty;
    }

    go->SetRespawnTime(static_cast<int32>(h.expireTime - now));
    if (!map->AddToMap(go))
    {
        delete go;
        return ObjectGuid::Empty;
    }

    return go->GetGUID();
}

void HotspotMgr::SpawnPendingMarkers()
{
    if (!sHotspotsConfig.spawnVisualMarker)
        return;

    for (Hotspot const& h : _grid.GetAll())
    {
        if (!h.gameObjectGuid.IsEmpty())
            continue;

        Map* map = GetBaseMapSafe(h.mapId);
        if (!map || !map->IsGridLoaded(h.x, h.y))
            continue; // defer until a player loads the area

        ObjectGuid guid = CreateHotspotMarker(map, h);
        if (!guid.IsEmpty())
            _grid.UpdateGameObjectGuid(h.id, guid);
    }
}

void HotspotMgr::RegisterHotspot(Hotspot& h)
{
    h.id = _nextHotspotId++;
    h.spawnTime = GameTime::GetGameTime().count();
    h.expireTime = h.spawnTime + (sHotspotsConfig.duration * MINUTE);
    h.gameObjectGuid = ObjectGuid::Empty;

    // Visual marker: created immediately only if the target grid is already
    // resident, so spawning never pulls terrain off disk. Otherwise
    // SpawnPendingMarkers (10s cleanup cadence) creates it once a player
    // loads the area — until then nobody is there to see it anyway.
    if (sHotspotsConfig.spawnVisualMarker)
        if (Map* m = GetBaseMapSafe(h.mapId))
            if (m->IsGridLoaded(h.x, h.y))
                h.gameObjectGuid = CreateHotspotMarker(m, h);

    _grid.Add(h);
    SaveHotspotToDB(h);

    LOG_INFO("scripts.dc", "Spawned Hotspot #{} on map {} zone {}", h.id, h.mapId, h.zoneId);

    // AnnounceSpawn gates the chat line only. The addon push must always go out
    // or map pins go stale on a server that merely turned the chat spam off.
    if (sHotspotsConfig.announceSpawn)
    {
        std::string zoneName = DCHotspotJson::ZoneName(h.zoneId);
        std::string mapName = "Unknown Map";
        if (MapEntry const* me = sMapStore.LookupEntry(h.mapId)) mapName = me->name[0];

        std::ostringstream ss;
        ss << "|cFFFFD700[Hotspot]|r A new XP Hotspot in " << mapName << " (" << zoneName << ")! +" << sHotspotsConfig.experienceBonus << "% XP";

        // One global announce; players on the map previously got it twice
        // (broadcast + per-map loop).
        sWorldSessionMgr->SendServerMessage(SERVER_MSG_STRING, ss.str().c_str(), nullptr);
    }

    // Send WRLD packet
    DCAddon::JsonValue hotspotsArr; hotspotsArr.SetArray();
    hotspotsArr.Push(DCHotspotJson::SpawnEvent(h, sHotspotsConfig.experienceBonus, GameTime::GetGameTime().count()));

    DCAddon::JsonMessage wmsg(DCAddon::Module::WORLD, DCAddon::Opcode::World::SMSG_UPDATE);
    wmsg.Set("hotspots", hotspotsArr);

    for (auto const& sess : sWorldSessionMgr->GetAllSessions())
        if (Player* p = sess.second->GetPlayer())
            wmsg.Send(p);
}

bool HotspotMgr::SpawnHotspot()
{
    if (!sHotspotsConfig.enabled || !_loaded) return false;
    if (_grid.Count() >= sHotspotsConfig.maxActive) return false;

    HotspotSpawnPoint point;
    if (!PickSpawnPoint(point))
    {
        // Pool empty or nothing eligible right now; RefillSpawnPool (throttled
        // from OnUpdate) seeds/replenishes it without blocking the tick.
        return false;
    }

    Hotspot h;
    h.mapId = point.mapId; h.zoneId = point.zoneId;
    h.x = point.x; h.y = point.y; h.z = point.z;
    RegisterHotspot(h);
    return true;
}

bool HotspotMgr::SpawnHotspotAt(uint32 mapId, uint32 zoneId, float x, float y, float z)
{
    if (!sHotspotsConfig.enabled || !_loaded)
        return false;

    // GM-placed hotspots skip the pool/eligibility sampling and the maxActive
    // cap, but the map must still exist as a hostable base map.
    if (!GetBaseMapSafe(mapId))
        return false;

    // Callers pass Player::GetZoneId(), which on the DC downport maps is the
    // baked continent-wide area id (750) or, on some tiles, a stock one (751);
    // recover the band so the announce name and MaxPerZone accounting match a
    // pool-spawned hotspot in the same spot.
    if (uint32 band = ResolveZoneAt(mapId, x, y, z, zoneId))
        zoneId = band;

    Hotspot h;
    h.mapId = mapId; h.zoneId = zoneId;
    h.x = x; h.y = y; h.z = z;
    RegisterHotspot(h);
    return true;
}

void HotspotMgr::CleanupExpiredHotspots()
{
    std::vector<Hotspot> all = _grid.GetAll();
    time_t now = GameTime::GetGameTime().count();

    // Create deferred visual markers for areas players have since loaded.
    SpawnPendingMarkers();

    for (Hotspot const& h : all)
    {
        if (h.expireTime <= now)
        {
            // Remove Visual
            if (!h.gameObjectGuid.IsEmpty())
            {
                if (Map* m = GetBaseMapSafe(h.mapId))
                    if (GameObject* go = m->GetGameObject(h.gameObjectGuid))
                    {
                        go->SetRespawnTime(0);
                        go->Delete();
                    }
            }

            DeleteHotspotFromDB(h.id);
            _grid.Remove(h.id);

            // The addon push is unconditional (AnnounceExpire only gates the
            // chat line); a client that never hears "expire" keeps a dead pin.
            DCAddon::JsonValue hotspotsArr; hotspotsArr.SetArray();
            hotspotsArr.Push(DCHotspotJson::ExpireEvent(h.id));
            DCAddon::JsonMessage wmsg(DCAddon::Module::WORLD, DCAddon::Opcode::World::SMSG_UPDATE);
            wmsg.Set("hotspots", hotspotsArr);

            for (auto const& sess : sWorldSessionMgr->GetAllSessions())
            {
                Player* p = sess.second->GetPlayer();
                if (!p)
                    continue;

                wmsg.Send(p);

                if (!sHotspotsConfig.announceExpire)
                    continue;

                // Who cared about this hotspot: anyone standing near it, plus
                // anyone in the same level band. The band comparison must be
                // band-aware - on maps 750/751 every player reports the single
                // baked zone id, so a raw GetZoneId() test would either message
                // the whole continent or (with banded hotspots) nobody.
                bool nearby = false;
                if (p->GetMapId() == h.mapId && sHotspotsConfig.announceRadius > 0.0f)
                {
                    float dx = p->GetPositionX() - h.x;
                    float dy = p->GetPositionY() - h.y;
                    nearby = (dx * dx + dy * dy) <= (sHotspotsConfig.announceRadius * sHotspotsConfig.announceRadius);
                }

                if (nearby || ResolvePlayerZone(p) == h.zoneId)
                    ChatHandler(p->GetSession()).PSendSysMessage("|cFFFFD700[Hotspot]|r A Hotspot has expired.");
            }
        }
    }

    std::unordered_set<uint32> activeHotspotIds;
    for (auto const& [id, activeHotspot] : _grid.View())
        activeHotspotIds.insert(id);

    // Drop "already told them about this one" markers for hotspots that are no
    // longer active, plus idle XP-report state. _playerObjectives is
    // deliberately NOT pruned here: CheckPlayerHotspotStatus owns its lifetime
    // and pruning it would race that 2s poll out of its end-of-session report.
    {
        time_t const staleBefore = now - 10 * MINUTE;
        std::lock_guard<std::mutex> lock(_playerDataLock);

        for (auto it = _playerNotifiedHotspot.begin(); it != _playerNotifiedHotspot.end(); )
        {
            if (activeHotspotIds.find(it->second) == activeHotspotIds.end())
                it = _playerNotifiedHotspot.erase(it);
            else
                ++it;
        }

        for (auto it = _playerXpReport.begin(); it != _playerXpReport.end(); )
        {
            if (it->second.pendingBonus == 0 && it->second.lastReport < staleBefore)
                it = _playerXpReport.erase(it);
            else
                ++it;
        }
    }

    // Respawn toward minActive, but only one per cleanup cycle: each spawn
    // places a GameObject marker (one grid load), so refilling N at once would
    // stack N disk loads into a single world tick. Cleanup runs every ~10s, so
    // the population recovers steadily without a spike.
    if (sHotspotsConfig.minActive > 0 && _grid.Count() < sHotspotsConfig.minActive)
        SpawnHotspot();
}

void HotspotMgr::EndObjectiveSession(Player* player, ObjectGuid guid)
{
    uint32 kills = 0;
    uint32 mins = 0;
    bool hadSession = false;
    {
        std::lock_guard<std::mutex> lock(_playerDataLock);
        auto it = _playerObjectives.find(guid);
        if (it != _playerObjectives.end())
        {
            kills = it->second.killCount;
            mins = it->second.GetSurvivalSeconds() / MINUTE;
            _playerObjectives.erase(it);
            hadSession = true;
        }
    }

    if (hadSession && player && player->GetSession())
        ChatHandler(player->GetSession()).PSendSysMessage("|cFFFF6347[Hotspot Results]|r Session ended. Kills: {} | Survival: {} min", kills, mins);
}

void HotspotMgr::CheckPlayerHotspotStatus(Player* player)
{
    if (!player) return;

    ObjectGuid const playerGuid = player->GetGUID();
    // Snapshot copy: this runs on a map-worker thread; a pointer into the grid
    // could dangle when the world thread removes an expired hotspot.
    // A flightmaster taxi passing over a hotspot is not a visit: treat it as
    // outside so the buff/notification are not granted, and an existing buff
    // is dropped for the flight like any other departure.
    Hotspot hotspotCopy;
    bool const inHotspot = !player->IsInFlight() && GetPlayerHotspotSnapshot(player, hotspotCopy);
    Hotspot const* hotspot = inHotspot ? &hotspotCopy : nullptr;

    if (!hotspot)
    {
        // Leash: the bonus is a *hotspot* bonus. Without this the aura outlived
        // the visit for its whole remaining duration, so a player could claim a
        // hotspot and then farm +100% XP anywhere in the world.
        if (PlayerHasAnyHotspotAura(player))
        {
            if (sHotspotsConfig.auraSpell)
                player->RemoveAura(sHotspotsConfig.auraSpell);
            if (sHotspotsConfig.buffSpell)
                player->RemoveAura(sHotspotsConfig.buffSpell);
        }

        FlushPendingXpReport(player, playerGuid, true);
        EndObjectiveSession(player, playerGuid);
        // _playerNotifiedHotspot is intentionally kept: stepping back into the
        // same hotspot must not re-fire the join notification. CleanupExpired-
        // Hotspots drops the entry when that hotspot expires.
        return;
    }

    RemoveSecondaryHotspotAuras(player);

    uint32 const targetId = hotspot->id;
    time_t const now = GameTime::GetGameTime().count();

    if (EnsurePrimaryHotspotAura(player))
    {
        // Clamp the buff to the hotspot's remaining lifetime. Spell 800001's own
        // DurationIndex would otherwise let the XP bonus outlive the hotspot the
        // player entered (and if that index is ever set to permanent, never expire).
        if (Aura* aura = player->GetAura(GetPrimaryHotspotAuraSpell()))
        {
            int32 remainingMs = static_cast<int32>((hotspot->expireTime - now) * IN_MILLISECONDS);
            if (remainingMs > 0 && (aura->GetDuration() <= 0 || aura->GetDuration() > remainingMs))
            {
                aura->SetMaxDuration(remainingMs);
                aura->SetDuration(remainingMs);
            }
        }
    }

    bool notify = false;
    bool surviveGoalHit = false;
    {
        std::lock_guard<std::mutex> lock(_playerDataLock);

        // Notify once per hotspot, not once per boundary crossing.
        auto& notified = _playerNotifiedHotspot[playerGuid];
        if (notified != targetId)
        {
            notified = targetId;
            notify = true;
        }

        if (sHotspotsConfig.objectivesEnabled)
        {
            auto& obj = _playerObjectives[playerGuid];
            if (obj.hotspotId != targetId)
            {
                obj = HotspotObjectives();
                obj.hotspotId = targetId;
                obj.entryTime = now;
            }

            // "Survive X minutes" - previously configured but never evaluated.
            if (!obj.surviveGoalReported && sHotspotsConfig.objectiveSurviveMinutes &&
                obj.GetSurvivalSeconds() >= sHotspotsConfig.objectiveSurviveMinutes * MINUTE)
            {
                obj.surviveGoalReported = true;
                surviveGoalHit = true;
            }
        }
    }

    if (!player->GetSession())
        return;

    if (notify)
    {
        ChatHandler(player->GetSession()).SendNotification("Hotspot joined: +{}% experience", sHotspotsConfig.experienceBonus);
        DarkChaos::CrossSystem::EventBus::instance()->PublishFeatureUsed(player,
            DarkChaos::CrossSystem::FeatureKind::HotspotVisit, targetId);
    }

    if (surviveGoalHit && sHotspotsConfig.showObjectivesProgress)
        ChatHandler(player->GetSession()).PSendSysMessage("|cFF00FF00[Objective] Survived {} minutes in the hotspot!|r",
            sHotspotsConfig.objectiveSurviveMinutes);
}

void HotspotMgr::OnPlayerLogout(Player* player)
{
    if (!player)
        return;

    ObjectGuid const guid = player->GetGUID();
    std::lock_guard<std::mutex> lock(_playerDataLock);
    _playerObjectives.erase(guid);
    _playerNotifiedHotspot.erase(guid);
    _playerXpReport.erase(guid);
}

// One chat line per kill was both spam and per-kill packet traffic for every
// buffed player. Accumulate instead and report at most once per interval.
void HotspotMgr::FlushPendingXpReport(Player* player, ObjectGuid guid, bool force)
{
    constexpr time_t XP_REPORT_INTERVAL = 30; // seconds

    uint32 bonus = 0;
    {
        std::lock_guard<std::mutex> lock(_playerDataLock);
        auto it = _playerXpReport.find(guid);
        if (it == _playerXpReport.end() || it->second.pendingBonus == 0)
            return;

        time_t now = GameTime::GetGameTime().count();
        if (!force && (now - it->second.lastReport) < XP_REPORT_INTERVAL)
            return;

        bonus = it->second.pendingBonus;
        it->second.pendingBonus = 0;
        it->second.lastReport = now;
    }

    if (player && player->GetSession())
        ChatHandler(player->GetSession()).PSendSysMessage("|cFFFFD700[Hotspot XP]|r +{} bonus XP ({}%)",
            bonus, sHotspotsConfig.experienceBonus);
}

void HotspotMgr::OnPlayerGiveXP(Player* player, uint32& amount, Unit* victim)
{
    if (!sHotspotsConfig.enabled || !player || !amount)
        return;

    if (!PlayerHasAnyHotspotAura(player))
        return;

    uint32 const bonusPct = sHotspotsConfig.experienceBonus;
    if (!bonusPct)
        return;

    ObjectGuid const guid = player->GetGUID();

    // `.dc xp bonus off` (dc_xp_rate.cpp) drops the XP but not the kill
    // objectives below.
    if (!DCXPRate::IsBonusXPOptedOut(player))
    {
        // 64-bit intermediate: a misconfigured ExperienceBonus (or a very large
        // base award) overflows uint32 in the multiply and can *reduce* the XP.
        uint64 bonus64 = (static_cast<uint64>(amount) * bonusPct) / 100;
        uint64 headroom = std::numeric_limits<uint32>::max() - amount;
        uint32 bonus = static_cast<uint32>(std::min<uint64>(bonus64, headroom));
        amount += bonus;

        {
            std::lock_guard<std::mutex> lock(_playerDataLock);
            _playerXpReport[guid].pendingBonus += bonus;
        }
        FlushPendingXpReport(player, guid, false);
    }

    if (!sHotspotsConfig.objectivesEnabled || !victim)
        return;

    // Only kills inside the hotspot count toward the objective. Snapshot copy:
    // this hook runs on a map-worker thread (see CheckPlayerHotspotStatus).
    Hotspot curCopy;
    if (!GetPlayerHotspotSnapshot(player, curCopy))
        return;
    Hotspot const* cur = &curCopy;

    uint32 killCount = 0;
    bool goalReached = false;
    {
        std::lock_guard<std::mutex> lock(_playerDataLock);
        auto it = _playerObjectives.find(guid);
        if (it == _playerObjectives.end() || it->second.hotspotId != cur->id)
            return; // session is opened by CheckPlayerHotspotStatus, not here

        killCount = ++it->second.killCount;
        if (!it->second.killGoalReported && sHotspotsConfig.objectiveKillGoal &&
            killCount >= sHotspotsConfig.objectiveKillGoal)
        {
            it->second.killGoalReported = true;
            goalReached = true;
        }
    }

    if (!sHotspotsConfig.showObjectivesProgress || !player->GetSession())
        return;

    if (goalReached)
        ChatHandler(player->GetSession()).PSendSysMessage("|cFF00FF00[Objective] Killed {}/{} creatures!|r",
            killCount, sHotspotsConfig.objectiveKillGoal);
    else if (killCount < sHotspotsConfig.objectiveKillGoal && (killCount % 10 == 0 || killCount == 1))
        ChatHandler(player->GetSession()).PSendSysMessage("|cFFFFFF00[Objective] Hotspot Kills: {}/{}|r",
            killCount, sHotspotsConfig.objectiveKillGoal);
}

void HotspotMgr::ClearAll()
{
    std::vector<Hotspot> all = _grid.GetAll();
    for (Hotspot const& h : all)
    {
        // Remove Visual
        if (!h.gameObjectGuid.IsEmpty())
        {
            if (Map* m = GetBaseMapSafe(h.mapId))
                if (GameObject* go = m->GetGameObject(h.gameObjectGuid))
                {
                    go->SetRespawnTime(0);
                    go->Delete();
                }
        }

        DeleteHotspotFromDB(h.id);
        _grid.Remove(h.id);
    }

    // Per-player state is keyed by hotspot id; with no hotspots left it is all
    // stale. Auras are stripped by the next CheckPlayerHotspotStatus poll.
    {
        std::lock_guard<std::mutex> lock(_playerDataLock);
        _playerNotifiedHotspot.clear();
        _playerObjectives.clear();
        _playerXpReport.clear();
    }

    // Ids keep incrementing on purpose - reusing them would confuse clients
    // that still hold a pin for the old hotspot.
}

void HotspotMgr::RecreateHotspotVisualMarkers()
{
    // Markers for grids that are not yet resident are created lazily by the
    // SpawnPendingMarkers pass in CleanupExpiredHotspots.
    SpawnPendingMarkers();
}

std::string HotspotMgr::GetZoneName(uint32 zoneId)
{
    return DCHotspotJson::ZoneName(zoneId);
}

// Exposed to other DC systems (stresstest, addon world/hotspot handlers).
uint32 GetHotspotXPBonusPercentage()
{
    return sHotspotsConfig.experienceBonus;
}

Hotspot const* HotspotMgr::GetPlayerHotspot(Player* player)
{
    // World-thread-only (returns a pointer into the grid; the grid is mutated
    // by the world-thread OnUpdate). Map-worker callers use the snapshot below.
    if (!player) return nullptr;
    return _grid.GetForPlayer(player);
}

bool HotspotMgr::GetPlayerHotspotSnapshot(Player* player, Hotspot& out)
{
    // Safe from map-worker threads: CheckPlayerHotspotStatus and OnPlayerGiveXP
    // run inside Map::Update while the world thread adds/removes hotspots.
    if (!player) return false;
    return _grid.GetForPlayerSnapshot(player, out);
}

uint32 HotspotMgr::GetZoneHotspotCount(uint32 zoneId)
{
    if (!zoneId)
        return 0;

    uint32 count = 0;
    for (auto const& [id, hotspot] : _grid.View())
        if (hotspot.zoneId == zoneId)
            ++count;

    return count;
}

bool HotspotMgr::IsZoneHotspotActive(uint32 zoneId)
{
    return GetZoneHotspotCount(zoneId) > 0;
}

bool HotspotMgr::CanSpawnInZone(uint32 zoneId)
{
    return IsZoneAllowed(zoneId);
}
