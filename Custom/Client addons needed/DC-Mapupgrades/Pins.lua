local addonName, addonTable = ...
addonTable = addonTable or {}
local Pins = {}
addonTable.Pins = Pins

local Debug = _G.DC_DebugUtils
local DEBUG_FLAG = false

local function DebugPrint(...)
    if Debug and Debug.PrintMulti then
        -- Check state for debug flag
        local enabled = DEBUG_FLAG
        if Pins.state and Pins.state.db and Pins.state.db.debug then
            enabled = true
        end
        Debug:PrintMulti("DC-Mapupgrades", enabled, ...)
    elseif DEBUG_FLAG and DEFAULT_CHAT_FRAME then
        DEFAULT_CHAT_FRAME:AddMessage("|cff33ff99[DC-Mapupgrades]|r " .. table.concat({...}, " "))
    end
end


-- Custom zone map ID to zone ID mapping
-- Some custom zones report different map IDs than their zone IDs
-- IMPORTANT: Must be defined before HotspotMatchesMap function
local CUSTOM_ZONE_MAPPING = {
    [614] = 268,  -- Azshara Crater: WoW reports map 614, but zone is 268
    [1405] = 5006, -- Isle of Giants (custom): client MapAreaID 1405, server zoneId 5006
    -- Isle of Giants (custom): clients may report any of these map IDs depending on UI / floors
    [1100] = 5006,
    [1101] = 5006,
    [1102] = 5006,
    [745] = 745, -- Jade Forest (Explicit mapping to prevent incorrect learning)
    -- Custom instance maps. UI map id is WorldMapArea.ID + 1 (see CONTINENT_MAP_IDS
    -- below); the value is the server AreaTable id the terrain actually reports.
    -- These are here so the runtime learner can never guess something else for them.
    [1264] = 5640,  -- Timbermaw Hold      (WorldMapArea 1263, map 819)
    [1265] = 16103, -- Blackfathom Deeps   (WorldMapArea 1264, map 820)
    -- Add more custom zones here as needed
}

-- World rare / world boss / death pins are OUTDOOR data: their coordinates are
-- normalized against an outdoor zone. Drawing them on a dungeon or raid canvas
-- scatters them across the instance floorplan -- which is exactly what happened
-- on Timbermaw Hold (map 819), where the whole server's rare set appeared as
-- minimap_skull_* pins over the raid map. A dungeon canvas has no outdoor rares
-- by definition, so suppress entity pins there outright.
--
-- Keyed by UI map id (GetCurrentMapAreaID), same convention as CONTINENT_MAP_IDS.
local INSTANCE_MAP_IDS = {
    [1264] = true, -- Timbermaw Hold    (WorldMapArea 1263, map 819)
    [1265] = true, -- Blackfathom Deeps (WorldMapArea 1264, map 820)
}

-- The static table only knows the instances that existed when it was written, and
-- GetCurrentMapAreaID() is not reliable on freshly appended custom WorldMapArea
-- rows -- it can report a stale id from the map the player walked in from. So also
-- ask the client: if the player is inside an instance and the world map is showing
-- the map they are standing on, it is an instance canvas whatever id it reports.
local function IsInstanceMapView(activeMapId)
    if activeMapId and INSTANCE_MAP_IDS[activeMapId] then
        return true
    end
    if type(IsInInstance) ~= "function" then
        return false
    end
    local inInstance, instanceType = IsInInstance()
    if not inInstance then
        return false
    end
    if instanceType ~= "party" and instanceType ~= "raid" then
        return false -- battlegrounds/arenas draw their own pins; leave them alone
    end
    -- Only suppress while the player is looking at their OWN map. Opening the map
    -- to a different zone from inside a dungeon should still show that zone's rares.
    if type(GetCurrentMapAreaID) == "function" and type(SetMapToCurrentZone) == "function" then
        local viewing = GetCurrentMapAreaID()
        return viewing ~= nil and activeMapId ~= nil and viewing == activeMapId
    end
    return true
end

-- WoW 3.3.5 Map ID to Zone ID mapping
-- WoW's internal map IDs (GetCurrentMapAreaID) don't match server zone IDs
-- This maps WoW map IDs -> server zone IDs
-- NOTE: In WoW 3.3.5, GetCurrentMapAreaID returns the MapAreaID which is 
-- NOT the same as AreaID/ZoneID that the server uses!
local MAP_TO_ZONE = {
    -- Kalimdor (MapAreaID -> AreaID)
    [41] = 141,   -- Teldrassil (MapAreaID 41 -> AreaID 141)
    [42] = 148,   -- Darkshore
    [43] = 331,   -- Ashenvale  
    [61] = 405,   -- Desolace
    [81] = 400,   -- Thousand Needles
    [101] = 15,   -- Dustwallow Marsh
    [181] = 215,  -- Mulgore
    [321] = 493,  -- Moonglade
    [141] = 16,   -- Azshara
    [161] = 14,   -- Durotar
    [362] = 17,   -- The Barrens (MapAreaID might be different)
    [11] = 17,    -- The Barrens alternate
    [12] = 17,    -- The Barrens (you saw map 12 in logs)
    [14] = 33,    -- Stranglethorn Vale (you saw map 14 in logs)
    [182] = 1637, -- Orgrimmar
    [201] = 357,  -- Feralas
    [241] = 490,  -- Un'Goro Crater
    [261] = 361,  -- Felwood
    [281] = 1377, -- Silithus
    [301] = 440,  -- Tanaris
    [341] = 618,  -- Winterspring
    [381] = 1657, -- Darnassus
    [382] = 406,  -- Stonetalon Mountains
    [9] = 1638,   -- Thunder Bluff
    
    -- Eastern Kingdoms (MapAreaID -> AreaID)
    [1] = 1,      -- Dun Morogh
    [2] = 1537,   -- Ironforge
    [4] = 12,     -- Elwynn Forest
    [5] = 1519,   -- Stormwind City
    [19] = 38,    -- Loch Modan
    [15] = 44,    -- Redridge Mountains
    [13] = 10,    -- Duskwood
    [16] = 40,    -- Westfall
    [17] = 11,    -- Wetlands
    [20] = 85,    -- Tirisfal Glades
    [21] = 130,   -- Silverpine Forest
    [22] = 36,    -- Alterac Mountains
    [23] = 267,   -- Hillsbrad Foothills
    [24] = 47,    -- The Hinterlands
    [26] = 45,    -- Arathi Highlands
    [27] = 3,     -- Badlands
    [28] = 8,     -- Swamp of Sorrows
    [29] = 51,    -- Searing Gorge
    [30] = 46,    -- Burning Steppes
    [32] = 4,     -- Blasted Lands
    [34] = 28,    -- Western Plaguelands
    [35] = 139,   -- Eastern Plaguelands
    [36] = 41,    -- Deadwind Pass
    [37] = 1497,  -- Undercity
    [39] = 1584,  -- Blackrock Mountain
    
    -- Blood Elf / Draenei starting zones
    [462] = 3430, -- Eversong Woods
    [463] = 3433, -- Ghostlands
    [464] = 3487, -- Silvermoon City
    
    -- Outland (MapAreaID -> AreaID)
    [465] = 3483, -- Hellfire Peninsula
    [467] = 3518, -- Nagrand
    [478] = 3519, -- Terokkar Forest
    [473] = 3520, -- Shadowmoon Valley
    [466] = 3521, -- Zangarmarsh
    [475] = 3522, -- Blade's Edge Mountains
    [479] = 3523, -- Netherstorm
    [481] = 3703, -- Shattrath City
    
    -- Northrend (MapAreaID -> AreaID)
    [486] = 3537, -- Borean Tundra
    [488] = 65,   -- Dragonblight
    [490] = 394,  -- Grizzly Hills
    [491] = 495,  -- Howling Fjord
    [492] = 210,  -- Icecrown
    [493] = 3711, -- Sholazar Basin
    [495] = 67,   -- Storm Peaks
    [496] = 66,   -- Zul'Drak
    [504] = 4395, -- Dalaran
    [541] = 4197, -- Wintergrasp
    
    -- Azshara Crater (custom)
    [614] = 268,  -- Azshara Crater
}

-- Reverse mapping: Server zone ID -> WoW map ID (for lookup)
local ZONE_TO_MAP = {}
for mapId, zoneId in pairs(MAP_TO_ZONE) do
    ZONE_TO_MAP[zoneId] = mapId
end

-- Continent map IDs in WoW 3.3.5 (these are the MapAreaIDs for continent-level views)
-- IMPORTANT: GetCurrentMapAreaID returns different IDs than server continent IDs!
-- When viewing the world map at continent level (zoomed out), these are the MapAreaIDs:
-- NOTE: Do NOT include 0, 1, 530, 571 here - those are server continent IDs in hotspot.map,
--       NOT client MapAreaIDs returned by GetCurrentMapAreaID()
-- A continent-level WorldMapArea row is one with AreaID = 0 whose map ALSO has
-- zone rows -- that is what makes it a zoom-out level rather than the only view
-- of the map. Rows like Undermine (1204), Hinterlands (1203/1254), Karazhan
-- Crypts (1222) and Naxxramas (1223) carry AreaID 0 too, but their map has no
-- zone rows, so they ARE the playable map and pins must stay visible there.
-- These are UI map ids -- what GetCurrentMapAreaID() returns -- which on 3.3.5a
-- is WorldMapArea.ID + 1 (see DCQOS Core.lua UiMapIdFromWorldMapAreaId). Verified
-- in-game: the map-750 overview reports 1263 for WorldMapArea row 1262.
--
-- The previous list held RAW WorldMapArea ids, so it never matched a continent
-- and, worse, 466 selects UI 466 = WorldMapArea 465 = the Hellfire Peninsula
-- ZONE map, where it hid pins that should have been drawn. Off-by-one both ways.
local CONTINENT_MAP_IDS = {
    -- WoW 3.3.5 continent views
    [-1] = true,   -- Cosmic/World view
    [14] = true,   -- Kalimdor        (WorldMapArea 13)
    [15] = true,   -- Eastern Kingdoms(WorldMapArea 14)
    [467] = true,  -- Outland         (WorldMapArea 466)
    [486] = true,  -- Northrend       (WorldMapArea 485)
    -- DC custom continents. Deliberately NOT Undermine (1205), Hinterlands
    -- (1204/1255), Karazhan Crypts (1223) or Naxxramas (1224): those rows carry
    -- AreaID 0 too, but their map has no zone rows, so the "continent" IS the
    -- playable map and pins must stay visible there.
    [641] = true,  -- Deepholm        (WorldMapArea 640,  map 646)
    [1206] = true, -- Pandaria        (WorldMapArea 1205, map 870)
    [1226] = true, -- Broken Isles    (WorldMapArea 1225, map 1220)
    [1251] = true, -- Azshara Crater  (WorldMapArea 1250, map 1451)
    [1263] = true, -- Mount Hyjal     (WorldMapArea 1262, map 750)
    [1287] = true, -- Uldum, Tanaris  (WorldMapArea 1286, map 752)
    [1289] = true, -- Twilight Highlands and neighbours (WorldMapArea 1288, map 753)
}

-- Is the world map currently showing a continent overview rather than a zone?
--
-- The static table above only knows the continents that existed when it was
-- written, and every new custom continent silently reintroduced the bug it is
-- meant to prevent: entity pins carry ZONE-normalized coords, so drawing them on
-- a continent canvas scatters them across the whole landmass (the map-750 rares
-- landing in the Veiled Sea). So fall back to asking the client: zone index 0 on
-- a real continent means "overview", and GetMapZones returning nothing means the
-- continent has no zone rows and its own map is the only view there is.
local function IsContinentMapView(activeMapId)
    if activeMapId and CONTINENT_MAP_IDS[activeMapId] then
        return true
    end
    if type(GetCurrentMapZone) ~= "function"
        or type(GetCurrentMapContinent) ~= "function"
        or type(GetMapZones) ~= "function" then
        return false
    end
    local zone = GetCurrentMapZone()
    if zone == nil or zone ~= 0 then
        return false
    end
    local continent = GetCurrentMapContinent()
    if not continent or continent <= 0 then
        return false
    end
    local firstZone = GetMapZones(continent)
    return firstZone ~= nil and firstZone ~= ""
end

-- A floor plan drawn over a terrain map. A WorldMapArea with DefaultDungeonFloor = -1
-- (the Isle of Giants map, which carries the Sunken Temple floors) keeps its own
-- terrain art as level 1 and shows dungeon floors as levels 2+. Those floors use their
-- own DungeonMap bounds, so pins normalized to the terrain map would land on the wrong
-- spots -- while the map id stays the same.
local function IsFloorOverTerrainView()
    if type(DungeonUsesTerrainMap) ~= "function" or type(GetCurrentMapDungeonLevel) ~= "function" then
        return false
    end
    return DungeonUsesTerrainMap() and (GetCurrentMapDungeonLevel() or 0) > 1 or false
end

local function NowEpoch()
    if GetServerTime then
        return GetServerTime()
    end
    return time()
end

local function NormalizeZoneNameForMatch(name)
    if not name then return nil end
    name = tostring(name)
    name = name:gsub("^%s+", ""):gsub("%s+$", "")
    if name == "" then return nil end
    return name:lower()
end

local function CustomZoneForMap(mapId)
    local custom = CUSTOM_ZONE_MAPPING[mapId]
    if not custom then return nil end

    -- Avoid mapping Jade Forest client maps to Giant Isles zoneId.
    if mapId == 1100 or mapId == 1101 or mapId == 1102 then
        local zoneText = nil
        if GetRealZoneText then
            zoneText = GetRealZoneText()
        end
        if (not zoneText or zoneText == "") and GetZoneText then
            zoneText = GetZoneText()
        end
        local normZone = NormalizeZoneNameForMatch(zoneText)
        if normZone and string.find(normZone, "jade forest", 1, true) then
            return nil
        end

        if GetMapNameByID then
            local name = NormalizeZoneNameForMatch(GetMapNameByID(mapId))
            if name and string.find(name, "jade forest", 1, true) then
                return nil
            end
        end
    end

    return custom
end

-- Some custom maps can report inconsistent IDs; allow name-based blacklist checks.
local BOSS_BLACKLIST_MAP_NAMES = {
    ["jade forest"] = true,
}

local function MapNameIsBlacklisted(mapId)
    if not mapId or not GetMapNameByID then return false end
    local name = GetMapNameByID(mapId)
    local normalized = NormalizeZoneNameForMatch(name)
    return normalized and BOSS_BLACKLIST_MAP_NAMES[normalized] or false
end

local function IsBossBlacklistedMap(activeMapId)
    local db = Pins.state and Pins.state.db
    if not db or not db.bossBlacklistMaps then return false end

    if activeMapId and db.bossBlacklistMaps[activeMapId] then
        return true
    end
    if MapNameIsBlacklisted(activeMapId) then
        return true
    end

    if GetCurrentMapAreaID then
        local cur = GetCurrentMapAreaID()
        if cur and db.bossBlacklistMaps[cur] then
            return true
        end
        if MapNameIsBlacklisted(cur) then
            return true
        end
    end

    if WorldMapFrame then
        if WorldMapFrame.GetMapID then
            local ok, mapId = pcall(WorldMapFrame.GetMapID, WorldMapFrame)
            if ok and mapId then
                if db.bossBlacklistMaps[mapId] or MapNameIsBlacklisted(mapId) then
                    return true
                end
            end
        end
        if WorldMapFrame.ScrollContainer and WorldMapFrame.ScrollContainer.GetMapID then
            local ok, mapId = pcall(WorldMapFrame.ScrollContainer.GetMapID, WorldMapFrame.ScrollContainer)
            if ok and mapId then
                if db.bossBlacklistMaps[mapId] or MapNameIsBlacklisted(mapId) then
                    return true
                end
            end
        end
        if WorldMapFrame.mapID then
            local mapId = WorldMapFrame.mapID
            if db.bossBlacklistMaps[mapId] or MapNameIsBlacklisted(mapId) then
                return true
            end
        end
    end

    return false
end

-- The zone a world map shows, read from the client's own WorldMapArea row
-- (GetWorldMapAreaBounds, WotLKExtensions). It is the authoritative answer that
-- MAP_TO_ZONE, CUSTOM_ZONE_MAPPING and the runtime learner below only approximate.
-- The learner pairs whatever map is OPEN with the zone the player STANDS in, and a
-- map left open across a teleport made it save six wrong pairs on one account
-- (751 Undercity -> Azshara Crater 268, Western -> Eastern Plaguelands,
-- Winterspring -> Hyjal, Moonglade -> Felwood, Darkshore -> Azshara, ...), each of
-- which then drew another zone's rares across the wrong map.
-- nil when the DLL is absent or the row carries no zone (continent rows, the
-- degenerate 0/0/0/0 dungeon rows).
local function WorldMapBoxFor(uiMapId)
    local fn = rawget(_G, "GetWorldMapAreaBounds") or rawget(_G, "C_Map_GetWorldMapAreaBounds")
    uiMapId = tonumber(uiMapId)
    if not uiMapId or type(fn) ~= "function" then
        return nil
    end
    local ok, gameMap, left, right, top, bottom, areaId = pcall(fn, uiMapId)
    if not ok then
        return nil
    end
    return tonumber(areaId), tonumber(gameMap), tonumber(left), tonumber(right),
        tonumber(top), tonumber(bottom)
end

local function WorldMapZoneFor(uiMapId)
    local areaId = WorldMapBoxFor(uiMapId)
    if areaId and areaId > 0 then
        return areaId
    end
    return nil
end

-- Drop learned pairs that the WorldMapArea table contradicts, once per session.
-- The matchers already ignore them wherever a row exists; this keeps the saved
-- table from carrying them forever.
local learnedPurged = false
local function PurgeContradictedLearnedZones(db)
    if learnedPurged or not db or type(db.customZoneMapping) ~= "table" then return end
    learnedPurged = true
    for uiMapId, zoneId in pairs(db.customZoneMapping) do
        local realZone = WorldMapZoneFor(uiMapId)
        if realZone and realZone ~= tonumber(zoneId) then
            db.customZoneMapping[uiMapId] = nil
            DebugPrint("Dropped learned map mapping:", tostring(uiMapId), "->", tostring(zoneId),
                "(WorldMapArea says", tostring(realZone) .. ")")
        end
    end
end

local function MaybeLearnZoneMapping(state, activeMapId, zoneId, zoneLabel)
    local db = state and state.db
    if not db or not activeMapId or not zoneId or not zoneLabel then return end
    -- Never learn "continent 1262 == Hyjal Frontier" from a player standing in
    -- the zone with the overview open: that mapping is what let every rare in
    -- the zone match the continent map and get drawn at zone coordinates.
    if IsContinentMapView(activeMapId) then return end

    -- Nothing to learn where the client's own table already knows the answer.
    if WorldMapZoneFor(activeMapId) then return end

    db.customZoneMapping = db.customZoneMapping or {}
    if db.customZoneMapping[activeMapId] then return end

    -- Do not learn over static known mappings
    if CustomZoneForMap(activeMapId) then return end
    if MAP_TO_ZONE[activeMapId] then return end

    -- The open map must be the one the player is standing on, otherwise the zone
    -- text below describes a different map than the one being learned. 3.3.5
    -- reports 0,0 for a player who is not on the displayed map.
    if type(GetPlayerMapPosition) == "function" then
        local px, py = GetPlayerMapPosition("player")
        if not px or (px == 0 and py == 0) then return end
    end

    local curZone = (GetZoneText and GetZoneText()) or nil
    if not curZone or curZone == "" then return end

    if NormalizeZoneNameForMatch(curZone) == NormalizeZoneNameForMatch(zoneLabel) then
        db.customZoneMapping[activeMapId] = tonumber(zoneId)
        DebugPrint("Learned custom map mapping:", tostring(activeMapId), "->", tostring(zoneId), "(zone:", tostring(zoneLabel) .. ")")
    end
end

-- Place a normalized zone position on the minimap, as a pixel offset from its
-- centre. Returns nil when the point is outside the visible ring.
--
-- The old code did:
--     offsetX = (target.nx - player.nx) * Minimap:GetWidth()
-- which multiplies a NORMALIZED ZONE delta by MINIMAP PIXELS. Those are
-- different units, so the result was meaningless: a pin's distance from the
-- player had nothing to do with its real distance, it never changed with
-- minimap zoom, and it ignored minimap rotation entirely. On a zone the size of
-- Azshara (5515 x 3677 yards) a pin 0.1 away -- about 550 yards -- was drawn 14
-- pixels from the player. That is why the rares sat in a meaningless ring.
--
-- The conversion needs the zone's size in yards to turn the normalized delta
-- into a real distance, then the minimap's visible diameter to turn yards into
-- pixels. DC-QoS already has that helper (rotation and zoom included), so use it
-- when the suite is loaded and fall back to doing it here otherwise.

-- Room left around the rim so a pin sitting on the boundary is not half-clipped
-- by the minimap's border art. A visibility margin only -- never part of the
-- yards-to-pixels scale.
local MINIMAP_EDGE_PADDING = 10

-- Farthest a marker can be and still show: half the widest view, with some room.
local MINIMAP_REACH = 260

-- The full minimap pass runs this often, in seconds.
local MINIMAP_PASS = 0.2

-- The markers that pass looks at (NearbyEntities) are picked again after this many
-- yards or seconds, and at once when a marker, the list or the map changes.
local NEARBY_STEP = 200
local NEARBY_SECONDS = 5

-- Visible minimap diameter in yards, outdoor table, by zoom step.
local MINIMAP_DIAMETER = { [0] = 466.6, [1] = 400, [2] = 333.3, [3] = 266.6, [4] = 200, [5] = 133.3 }

local function ProjectToMinimap(uiMapId, playerNx, playerNy, targetNx, targetNy, radiusPx)
    local dcqos = rawget(_G, "DCQOS")
    if dcqos and type(dcqos.GetMapUtils) == "function" then
        local mapUtils = dcqos:GetMapUtils()
        if mapUtils and type(mapUtils.ProjectToMinimap) == "function" then
            local x, y, dist, clamped =
                mapUtils.ProjectToMinimap(uiMapId, playerNx, playerNy, targetNx, targetNy, radiusPx)
            if not x or clamped or math.sqrt(x * x + y * y) > (radiusPx - MINIMAP_EDGE_PADDING) then
                return nil
            end
            return x, y, dist
        end
    end

    -- Standalone fallback: same maths, fewer niceties.
    local yardsFn = rawget(_G, "GetWorldMapAreaYards") or rawget(_G, "C_Map_GetWorldMapAreaYards")
    local width, height
    if uiMapId and type(yardsFn) == "function" then
        local ok, w, h = pcall(yardsFn, uiMapId)
        if ok and tonumber(w) and tonumber(h) and w > 0 and h > 0 then
            width, height = w, h
        end
    end
    if not width then
        return nil
    end

    local dxYards = (targetNx - playerNx) * width
    local dyYards = (targetNy - playerNy) * height
    local distance = math.sqrt(dxYards * dxYards + dyYards * dyYards)

    local zoom = (Minimap and Minimap.GetZoom and tonumber(Minimap:GetZoom())) or 1
    local halfDiameter = (MINIMAP_DIAMETER[zoom] or 400) * 0.5
    if halfDiameter <= 0 or distance > halfDiameter then
        return nil
    end

    if distance > halfDiameter * ((radiusPx - MINIMAP_EDGE_PADDING) / radiusPx) then
        return nil
    end

    local scale = radiusPx / halfDiameter
    local px, py = dxYards * scale, -dyYards * scale

    if GetCVar and GetCVar("rotateMinimap") == "1" and GetPlayerFacing then
        local facing = GetPlayerFacing() or 0
        local s, c = math.sin(-facing), math.cos(-facing)
        px, py = px * c - py * s, px * s + py * c
    end

    return px, py, distance
end

-- World-space counterpart, for pins whose position arrives as raw world
-- coordinates (hotspots carry world x/y plus a game map id). World coordinates
-- are already yards, so this skips normalization, the WorldMapArea rectangle and
-- everything that depends on which zone the world map is showing.
--
-- Returns nil without DC-QoS loaded; the caller then falls back to the
-- normalized path.
local function ProjectWorldToMinimap(playerWorldX, playerWorldY, targetWorldX, targetWorldY, radiusPx)
    local dcqos = rawget(_G, "DCQOS")
    if dcqos and type(dcqos.GetMapUtils) == "function" then
        local mapUtils = dcqos:GetMapUtils()
        if mapUtils and type(mapUtils.ProjectWorldToMinimap) == "function" then
            local x, y, dist, clamped = mapUtils.ProjectWorldToMinimap(
                playerWorldX, playerWorldY, targetWorldX, targetWorldY, radiusPx)
            if not x or clamped or math.sqrt(x * x + y * y) > (radiusPx - MINIMAP_EDGE_PADDING) then
                return nil
            end
            return x, y, dist
        end
    end

    return nil
end

-- Retail's own vignette markers, downported from the 11.2.5 client into
-- patch-5.MPQ (Interface\Minimap\). They are what modern WoW actually draws over
-- a rare, so they read correctly to anyone who has played retail, and the ring
-- colour separates the two kinds at a glance:
--     minimap_skull_normal  skull in a BLUE ring   -> rare
--     minimap_skull_elite   skull in an ORANGE ring -> rare elite / world boss
-- Both are 32x32 BLP2/DXT5 with a full alpha channel and hasMips = 1, which the
-- 3.3.5 client reads natively -- no conversion, and no green-texture risk from
-- the hasMips = 2 trap. The raid-target icons they replace (yellow star, white
-- skull) were flat, loud, and easy to confuse with each other at pin size.
local function EntityTexture(kind)
    if kind == "boss" then
        return "Interface\\Minimap\\minimap_skull_elite"
    end
    if kind == "rare" then
        return "Interface\\Minimap\\minimap_skull_normal"
    end
    if kind == "death" then
        -- A fallen body, not a skull: the boss and rare pins above are both
        -- skulls already, and a third skull would be unreadable at pin size.
        return "Interface\\Icons\\Ability_Rogue_FeignDeath"
    end
    return "Interface\\Icons\\INV_Misc_Map_01"
end

local function EntityIsActive(state, entityId)
    local db = state and state.db
    if not db or type(db.entityStatus) ~= "table" then
        return false
    end
    local st = db.entityStatus[entityId]
    if st and st.serverActive ~= nil then
        return st.serverActive == true
    end
    if not st or not st.activeUntil then
        return false
    end
    return tonumber(st.activeUntil) and tonumber(st.activeUntil) > NowEpoch()
end

local function FormatDuration(seconds)
    seconds = tonumber(seconds)
    if not seconds or seconds < 0 then
        return nil
    end
    local s = math.floor(seconds)
    local h = math.floor(s / 3600)
    local m = math.floor((s % 3600) / 60)
    local sec = math.floor(s % 60)
    if h > 0 then
        return string.format("%dh %dm %ds", h, m, sec)
    end
    if m > 0 then
        return string.format("%dm %ds", m, sec)
    end
    return string.format("%ds", sec)
end

local CLASS_ID_TO_NAME = {
    [1] = "Warrior",
    [2] = "Paladin",
    [3] = "Hunter",
    [4] = "Rogue",
    [5] = "Priest",
    [6] = "Death Knight",
    [7] = "Shaman",
    [8] = "Mage",
    [9] = "Warlock",
    [11] = "Druid",
}

local function SafeClassName(classId)
    classId = tonumber(classId)
    return (classId and CLASS_ID_TO_NAME[classId]) or (classId and ("Class " .. tostring(classId))) or "Unknown"
end

local function PlayerCanGainXP()
    if not UnitXPMax then
        return true
    end
    local xpMax = UnitXPMax("player")
    -- On some servers (e.g., custom max level 255), the client can report 0 max XP at
    -- cap, which would incorrectly hide all hotspot pins.
    if xpMax == 0 then
        return true
    end
    if IsXPUserDisabled and IsXPUserDisabled() then
        return false
    end
    return xpMax and xpMax > 0
end

local function ActiveWorldMapId()
    if WorldMapFrame then
        if WorldMapFrame.GetMapID then
            local ok, mapId = pcall(WorldMapFrame.GetMapID, WorldMapFrame)
            if ok and mapId and mapId ~= 0 then
                return mapId
            end
        end
        if WorldMapFrame.ScrollContainer and WorldMapFrame.ScrollContainer.GetMapID then
            local ok, mapId = pcall(WorldMapFrame.ScrollContainer.GetMapID, WorldMapFrame.ScrollContainer)
            if ok and mapId and mapId ~= 0 then
                return mapId
            end
        end
    end
    if GetCurrentMapAreaID then
        local mapId = GetCurrentMapAreaID()
        if mapId and mapId ~= 0 then
            return mapId
        end
    end
    -- Some client builds expose WorldMapFrame.mapID but (depending on UI/mods)
    -- it can resolve to continent/world IDs (e.g. 1/571) even when zoomed into a zone.
    -- Only use it as a last resort.
    if WorldMapFrame and WorldMapFrame.mapID and WorldMapFrame.mapID ~= 0 then
        return WorldMapFrame.mapID
    end
    return nil
end


local function HotspotMatchesMap(hotspot, mapId, showAll)
    if not hotspot then return false end
    
    -- If no valid map ID, don't show any pins
    if not mapId or mapId == 0 then
        DebugPrint("No valid mapId - hiding hotspot")
        return false
    end
    
    -- IMPORTANT: Hide pins when viewing continent map (zoomed out)
    -- This check is here as a safety backup - main check is in UpdateWorldPinsInternal
    if IsContinentMapView(mapId) then
        return false
    end
    
    -- If showAll is enabled and we're in a zone view, show all hotspots
    if showAll then
        DebugPrint("Showing hotspot - showAll enabled")
        return true
    end
    
    -- Check if hotspot has data
    local hotspotZone = tonumber(hotspot.zoneId)  -- Zone ID from server
    local hotspotContinent = tonumber(hotspot.map) -- Continent ID from server (0, 1, 530, 571, 37)
    
    if not hotspotZone then
        DebugPrint("Hotspot has no zone data - hiding")
        return false
    end
    
    -- Strategy 0: the map's own WorldMapArea zone.
    local realZone = WorldMapZoneFor(mapId)
    if realZone and realZone == hotspotZone then
        DebugPrint("Match via WorldMapArea: map", mapId, "-> zone", realZone)
        return true
    end

    -- Strategy 1: Convert WoW map ID to zone ID and compare
    local expectedZone = MAP_TO_ZONE[mapId]
    if expectedZone and expectedZone == hotspotZone then
        DebugPrint("Match via MAP_TO_ZONE: map", mapId, "-> zone", expectedZone)
        return true
    end

    -- Strategy 2: Check custom zone mappings (for special zones like Azshara Crater).
    -- A learned pair is only a guess, so it never overrides a real WorldMapArea row.
    local db = Pins.state and Pins.state.db
    local learned = not realZone and db and db.customZoneMapping and db.customZoneMapping[mapId]
    local resolvedZoneId = learned or CustomZoneForMap(mapId)
    if resolvedZoneId and hotspotZone == resolvedZoneId then
        DebugPrint("Match via custom mapping: map", mapId, "-> zone", resolvedZoneId)
        return true
    end

    -- Strategy 3: Name-based match (fallback)
    -- Some servers send zone IDs that don't line up with our MAP_TO_ZONE table.
    -- If the hotspot's resolved zone label matches the client map name for the
    -- currently viewed map, treat it as a match.
    if hotspot.zone and GetMapNameByID then
        local mapName = GetMapNameByID(mapId)
        if mapName and mapName ~= "" then
            local a = string.lower(tostring(hotspot.zone))
            local b = string.lower(tostring(mapName))
            if a == b then
                DebugPrint("Match via name: map", mapId, "name", mapName)
                return true
            end
        end
    end
    
    -- Don't show pins that don't match - removed the aggressive continent matching
    -- that was showing pins everywhere
    return false
end

local function EntityMatchesMap(entity, activeMapId, showAll)
    if not entity then return false end
    if not activeMapId or activeMapId == 0 then return false end
    if IsContinentMapView(activeMapId) then return false end
    -- Outdoor entity pins have no meaning on a dungeon/raid floorplan.
    if IsInstanceMapView(activeMapId) then return false end

    -- Check blacklist for boss entities only (death markers are never boss-blacklisted).
    if entity.kind == "boss" and IsBossBlacklistedMap(activeMapId) then
        return false
    end
    
    if showAll then return true end

    local entMapId = tonumber(entity.mapId)
    if not entMapId then return false end

    -- Server-provided entities (bosses/deaths, and rares pushed by the DC
    -- RareSpawns announcer) use server zone/area ID in mapId. Manual rares added
    -- with "/dcmap add rare" have no serverSourced flag and fall through to the
    -- client-mapId comparison at the bottom.
    if entity.serverSourced or entity.kind == "boss" or entity.kind == "death" then
        local db = Pins.state and Pins.state.db
        -- Block by server map/zone id directly if blacklisted (bosses only).
        if entity.kind == "boss" and db and db.bossBlacklistMaps and db.bossBlacklistMaps[entMapId] then
            return false
        end

        -- The map's own WorldMapArea zone is decisive when it has one. The pin's
        -- nx/ny are normalized to ITS zone, so on any other zone's canvas it would
        -- land at a meaningless spot even if a table below claimed a match.
        local realZone = WorldMapZoneFor(activeMapId)
        if realZone then
            return realZone == entMapId
        end

        local learned = db and db.customZoneMapping and db.customZoneMapping[activeMapId]

        -- First check: Try to match via MAP_TO_ZONE lookup
        local expectedZone = MAP_TO_ZONE[activeMapId]
        if expectedZone and expectedZone == entMapId then
            return true
        end

        -- Second check: Try custom zone mapping (for non-standard maps like Azshara Crater)
        local customZone = CustomZoneForMap(activeMapId)
        if customZone and customZone == entMapId then
            return true
        end

        -- Third check: Try runtime learned mapping
        if learned and learned == entMapId then
            return true
        end

        -- Fourth check: Direct match only for unknown zones AND when zone name matches
        -- This prevents false positives when map IDs overlap unrelated zones.
        if not expectedZone and not customZone and entMapId == activeMapId then
            local mapName = (GetMapNameByID and GetMapNameByID(activeMapId))
            local zoneName = mapName or (GetZoneText and GetZoneText()) or nil
            if entity.zoneLabel and zoneName then
                if NormalizeZoneNameForMatch(entity.zoneLabel) == NormalizeZoneNameForMatch(zoneName) then
                    return true
                end
            else
                return true
            end
        end

        return false
    end

    -- Manual entities (e.g., rares) store client mapId directly.
    return entMapId == tonumber(activeMapId)
end

-- World position of a server-sourced rare or death marker on the given game map,
-- nil when its zone page is not one of that map's.
--
-- The minimap needs yards, not zones. Matching the marker's zone against the
-- player's hid a rare whenever the two disagreed although it stood in sight:
-- inside a building (the client then names the old zone), across a zone border,
-- in a zone without a map page. nx/ny belong to the marker's zone page, and the
-- box of that page turns them back into world coordinates.
local pageBoxesByMap = {}

local function PageBoxFor(gameMapId, zoneId)
    local boxes = pageBoxesByMap[gameMapId]
    if not boxes then
        local fn = rawget(_G, "GetWorldMapAreaIDsForMap") or rawget(_G, "C_Map_GetWorldMapAreaIDsForMap")
        local ok, ids
        if type(fn) == "function" then
            ok, ids = pcall(fn, gameMapId)
        end

        boxes = {}
        if ok and type(ids) == "table" then
            for i = 1, #ids do
                local uiMapId = tonumber(ids[i])
                local areaId, _, left, right, top, bottom = WorldMapBoxFor(uiMapId)
                if areaId and areaId > 0 and left and right and top and bottom
                    and left ~= right and top ~= bottom then
                    -- Two pages of one zone (Highmountain): the server uses the last row.
                    local known = boxes[areaId]
                    if not known or uiMapId > known.uiMapId then
                        boxes[areaId] = { uiMapId = uiMapId, left = left, right = right, top = top, bottom = bottom }
                    end
                end
            end
        end
        pageBoxesByMap[gameMapId] = boxes
    end

    return boxes[zoneId]
end

local function EntityWorldPosition(entity, gameMapId)
    if not entity.serverSourced and entity.kind ~= "death" then return nil end

    local box = PageBoxFor(gameMapId, tonumber(entity.mapId))
    if not box then return nil end

    -- Left and right are world Y, top and bottom are world X.
    return box.top - entity.ny * (box.top - box.bottom), box.left - entity.nx * (box.left - box.right)
end

local function ResolveTexture(state, hotspot)
    local db = state and state.db
    local style = db and db.pinIconStyle or "xp"
    local custom = db and db.customIconTexture
    if style == "custom" and custom and custom ~= "" then
        return custom
    end
    if style == "xp" then
        -- Experience/bonus themed icon (default)
        -- Stored in this addon: Interface\AddOns\DC-Mapupgrades\Textures\MapIcons\Simple_XP\Icon_64.tga
        return "Interface\\AddOns\\DC-Mapupgrades\\Textures\\MapIcons\\Simple_XP\\Icon_64"
    elseif style == "star" then
        return "Interface\\TARGETINGFRAME\\UI-RaidTargetingIcon_1"  -- Yellow star
    elseif style == "diamond" then
        return "Interface\\TARGETINGFRAME\\UI-RaidTargetingIcon_3"  -- Purple diamond
    elseif style == "circle" then
        return "Interface\\TARGETINGFRAME\\UI-RaidTargetingIcon_2"  -- Orange circle
    -- Retail vignette markers, downported into patch-5.MPQ. Same family as the
    -- rare/boss entity pins (Interface\Minimap\minimap_*), so a hotspot set to
    -- one of these sits beside them without looking like a different addon.
    -- Blue ring = normal, orange ring = elite.
    elseif style == "chest" then
        return "Interface\\Minimap\\minimap_chest_normal"
    elseif style == "chestElite" then
        return "Interface\\Minimap\\minimap_chest_elite"
    elseif style == "shield" then
        return "Interface\\Minimap\\minimap_shield_normal"
    elseif style == "shieldElite" then
        return "Interface\\Minimap\\minimap_shield_elite"
    elseif style == "rare" then
        return "Interface\\Minimap\\minimap_skull_normal"
    elseif style == "treasure" then
        -- Upgraded from INV_Misc_Bag_10. The option is still "Treasure", so an
        -- existing saved setting keeps meaning what its name says -- it just
        -- gets the retail chest instead of a bag inventory icon.
        return "Interface\\Minimap\\minimap_chest_normal"
    elseif style == "flame" then
        return "Interface\\Icons\\Spell_Fire_Fire"  -- Fire icon
    elseif style == "arcane" then
        return "Interface\\Icons\\Spell_Arcane_Arcane01"  -- Arcane energy
    elseif style == "target" then
        -- WAS Interface\Minimap\Minimap-target, which does not exist in this
        -- client -- not in Data\*.MPQ and not in the enGB chain. An unknown
        -- texture draws nothing and raises no error, so picking "Target
        -- Reticle" silently produced invisible pins. Ability_Marksmanship is a
        -- real crosshair and is present in locale-enGB.MPQ.
        return "Interface\\Icons\\Ability_Marksmanship"
    elseif style == "skull" then
        -- Upgraded from the flat raid-target skull to retail's elite vignette,
        -- matching the boss entity pin. Still a skull, so the option name holds.
        return "Interface\\Minimap\\minimap_skull_elite"
    elseif style == "map" then
        return "Interface\\Icons\\INV_Misc_Map_01"
    elseif style == "quest" then
        return "Interface\\Icons\\INV_Misc_Note_01"  -- Quest note
    end
    if hotspot.tex and hotspot.tex ~= "" then
        return hotspot.tex
    end
    if hotspot.texid and GetSpellTexture then
        local tex = GetSpellTexture(hotspot.texid)
        if tex then return tex end
    end
    if hotspot.icon and GetSpellTexture then
        local tex = GetSpellTexture(hotspot.icon)
        if tex then return tex end
    end
    return "Interface\\AddOns\\DC-Mapupgrades\\Textures\\MapIcons\\Simple_XP\\Icon_64"
end

-- How long a stale player position may still be used on the legacy path.
--
-- This used to be unbounded: a failed read returned state.lastPlayerPos with no
-- expiry at all. A minimap pin is drawn at (target - player) from the minimap
-- centre, and the centre IS the player, so a frozen player half leaves the pin
-- at a fixed screen offset while the map art scrolls underneath -- the pin rides
-- along with the player, for as long as the read keeps failing. And it keeps
-- failing for as long as the world map is open on another zone, because
-- GetPlayerMapPosition answers in the coordinate space of whatever the world map
-- is showing, and SetMapToCurrentZone (the only fix) must not run while the map
-- is up. Better a pin that disappears for a moment than one that lies.
local STALE_POSITION_SECONDS = 0.35

local function Now()
    return (type(GetTime) == "function" and GetTime()) or 0
end

-- Where the pins are measured from.
--
-- Returns normX, normY, uiMapId, worldX, worldY, gameMapId.
--
-- Prefers DC-QoS's shared helper, which takes the player's position from the
-- client's own movement info (via WotLKExtensions) rather than from the world
-- map view: it is exact, it never fails, and it does not care which zone the
-- world map happens to be showing. It also reports the UI map id of the area the
-- player is really standing in, instead of whichever one the map is displaying.
--
-- worldX/worldY/gameMapId are nil on the legacy path, which is the local
-- world-map read kept for a client without that helper.
local function PlayerAnchor(state)
    local dcqos = rawget(_G, "DCQOS")
    if dcqos and type(dcqos.GetMapUtils) == "function" then
        local mapUtils = dcqos:GetMapUtils()
        if mapUtils and type(mapUtils.GetPlayerPosition) == "function" then
            local normX, normY, uiMapId, worldX, worldY, gameMapId = mapUtils.GetPlayerPosition()
            if (worldX and worldY) or (normX and normY) then
                return normX, normY, uiMapId, worldX, worldY, gameMapId
            end
        end
    end

    local mapId
    if C_Map and C_Map.GetBestMapForUnit then
        mapId = C_Map.GetBestMapForUnit("player")
        if mapId and C_Map.GetPlayerMapPosition then
            local pos = C_Map.GetPlayerMapPosition(mapId, "player")
            if pos then
                local x, y = pos.x, pos.y
                if x and y and x > 0 and y > 0 then
                    return x, y, mapId
                end
            end
        end
    end
    if GetPlayerMapPosition then
        local worldMapShown = WorldMapFrame and WorldMapFrame:IsShown()

        -- Ask FIRST, and only reach for SetMapToCurrentZone if the answer is
        -- unusable. GetPlayerMapPosition needs the internal map state pointed at
        -- the player's zone, but it usually already is -- and this runs every
        -- frame now, so calling SetMapToCurrentZone unconditionally would mean
        -- resetting the client's map state 60 times a second. Never while the
        -- world map is open, or it yanks the view out from under the player.
        local x, y = GetPlayerMapPosition("player")
        if (not x or not y or x <= 0 or y <= 0) and SetMapToCurrentZone and not worldMapShown then
            SetMapToCurrentZone()
            x, y = GetPlayerMapPosition("player")
        end
        if x and y and x > 0 and y > 0 then
            if GetCurrentMapAreaID then mapId = GetCurrentMapAreaID() end
            if state then
                -- Mutate in place: this runs every frame, so allocating a
                -- fresh table here churns the GC for no reason.
                local last = state.lastPlayerPos
                if not last then
                    last = {}
                    state.lastPlayerPos = last
                end
                last.x, last.y, last.mapId, last.time = x, y, mapId, Now()
            end
            return x, y, mapId
        elseif state and state.lastPlayerPos and state.lastPlayerPos.time
            and (Now() - state.lastPlayerPos.time) <= STALE_POSITION_SECONDS then
            return state.lastPlayerPos.x, state.lastPlayerPos.y, state.lastPlayerPos.mapId
        end
    end
    return nil
end

-- Where a hotspot lies on a map, 0..1; nil when it is not on that map. The box the
-- client draws the map from comes first. A client without it uses the position the
-- server sends, which belongs to the map of the hotspot's own zone.
local function NormalizeCoords(data, uiMapId)
    local x, y = tonumber(data.x), tonumber(data.y)
    if x and y then
        local areaId, gameMap, left, right, top, bottom = WorldMapBoxFor(uiMapId)
        if left and right and top and bottom and left ~= right and top ~= bottom then
            if gameMap ~= tonumber(data.map) and areaId ~= tonumber(data.zoneId) then
                return nil
            end
            -- Left and right are world Y, top and bottom are world X.
            local nx = (left - y) / (left - right)
            local ny = (top - x) / (top - bottom)
            if nx < 0 or nx > 1 or ny < 0 or ny > 1 then
                return nil
            end
            return nx, ny
        end
    end

    local nx, ny = tonumber(data.nx), tonumber(data.ny)
    if nx and ny then
        return nx, ny
    end

    DebugPrint("No position for hotspot on map", uiMapId, "map=", data.map, "zone=", data.zoneId)
    return nil
end

function Pins:Init(state)
    self.state = state
    self.worldPins = {}
    self.minimapPins = {}
    self.entityWorldPins = {}
    self.entityMinimapPins = {}
    self.floorMarkerPins = {}
    self.minimapUpdate = 0
    self.worldPinUpdate = 0  -- Debounce for world pins
    self.pendingWorldUpdate = false  -- Flag for pending update
    self.lastMapId = nil  -- Track last map to avoid redundant updates
    -- Reused by every minimap rebuild (5 a second) instead of two new tables each.
    self.minimapSeen = {}
    self.minimapEntSeen = {}
    -- What the minimap pins were last placed from; see MinimapViewChanged.
    self.minimapView = {}
    -- The markers around the player, and what they were picked for; see NearbyEntities.
    self.nearby = { ents = {}, worldX = {}, worldY = {}, count = 0 }
    self.entityRevision = 0
    self.minimapTracked = 0

    -- Drop continent-level entries an older build learned into SavedVariables.
    -- They outlive the code fix: a stored customZoneMapping[1262] = <zone id>
    -- keeps matching every rare in that zone against the continent overview.
    local initDb = state and state.db
    if initDb and type(initDb.customZoneMapping) == "table" then
        for mapId in pairs(initDb.customZoneMapping) do
            if CONTINENT_MAP_IDS[mapId] then
                initDb.customZoneMapping[mapId] = nil
                DebugPrint("Purged stale continent zone mapping for map", mapId)
            end
        end
    end

    -- Retry logic for map open: sometimes MapID is not ready immediately (especially with Mapster/Carbonite)
    local function RetryMapCheck()
        if not WorldMapFrame:IsShown() then return end
        local mapId = ActiveWorldMapId()
        if mapId and mapId > 0 then
            Pins.forceUpdate = true
            Pins.lastMapId = nil
            Pins:ScheduleWorldPinUpdate()
        end
    end

    if WorldMapFrame then
        WorldMapFrame:HookScript("OnShow", function() 
            self.forceUpdate = true
            self.lastMapId = nil
            self:ScheduleWorldPinUpdate() 
            
            -- Check again in 0.2, 0.5, and 1.0 seconds to catch delayed initialization
            if C_Timer and C_Timer.After then
                C_Timer.After(0.2, RetryMapCheck)
                C_Timer.After(0.5, RetryMapCheck)
                C_Timer.After(1.0, RetryMapCheck)
            end
        end)
        WorldMapFrame:HookScript("OnSizeChanged", function() self:ScheduleWorldPinUpdate() end)
    end

    self.worldMapWatcher = CreateFrame("Frame")
    self.worldMapWatcher:RegisterEvent("WORLD_MAP_UPDATE")
    self.worldMapWatcher:RegisterEvent("ZONE_CHANGED_NEW_AREA")
    self.worldMapWatcher:RegisterEvent("PLAYER_ENTERING_WORLD")
    self.worldMapWatcher:RegisterEvent("PLAYER_LEVEL_UP")
    self.worldMapWatcher:RegisterEvent("PLAYER_XP_UPDATE")
    self.worldMapWatcher:SetScript("OnEvent", function(_, event)
        DebugPrint("Event:", event)
        self:ScheduleWorldPinUpdate()
    end)

    -- Single update frame for both minimap and world map debouncing
    local ticker = CreateFrame("Frame")
    ticker:SetScript("OnUpdate", function(_, elapsed)
        -- Minimap: rebuild the pin SET on a throttle, but reposition every frame.
        --
        -- The full rebuild walks the hotspot/entity lists and (re)assigns
        -- textures and colors -- too expensive for every frame, so it runs at
        -- most every 0.2s. The per-frame pass is only projection + SetPoint on
        -- the pins the last rebuild left visible, which keeps them gliding
        -- smoothly (and tracking minimap rotation) between rebuilds.
        self.minimapUpdate = self.minimapUpdate + elapsed
        if self.minimapUpdate >= MINIMAP_PASS then
            self.minimapUpdate = 0
            self:UpdateMinimapPins()
        else
            self:RepositionMinimapPins()
        end

        -- World pin debounced updates
        if self.pendingWorldUpdate then
            self.worldPinUpdate = self.worldPinUpdate + elapsed
            if self.worldPinUpdate >= 0.1 then  -- 100ms debounce
                self.worldPinUpdate = 0
                self.pendingWorldUpdate = false
                self:UpdateWorldPinsInternal()
            end
        end
    end)
end

-- Schedule a world pin update with debouncing
function Pins:ScheduleWorldPinUpdate()
    self.pendingWorldUpdate = true
    self.worldPinUpdate = 0  -- Reset timer
end

-- Public method that schedules update (for external calls)
function Pins:UpdateWorldPins()
    self:ScheduleWorldPinUpdate()
end

-- For every change of a hotspot, a marker or a setting. The minimap follows with the
-- next picture: a server message with forty records calls this many times in a row.
function Pins:Refresh()
    self.entityRevision = (self.entityRevision or 0) + 1
    self.forceUpdate = true  -- Force update even if map hasn't changed
    self.lastMapId = nil  -- Clear cached map ID
    self:ScheduleWorldPinUpdate()
    self.minimapUpdate = MINIMAP_PASS
end

-- For a marker that only turned active or inactive. The minimap pass reads that
-- anyway, so just an open world map has to be drawn again.
function Pins:RefreshStatus()
    if WorldMapFrame and WorldMapFrame:IsShown() then
        self.forceUpdate = true
        self.lastMapId = nil
        self:ScheduleWorldPinUpdate()
    end
end

function Pins:CountHotspots()
    local count = 0
    if self.state and self.state.hotspots then
        for _ in pairs(self.state.hotspots) do
            count = count + 1
        end
    end
    return count
end

function Pins:DestroyPin(collection, id)
    local pin = collection[id]
    if pin then
        pin:Hide()
        pin:SetScript("OnEnter", nil)
        pin:SetScript("OnLeave", nil)
        pin:SetParent(nil)
        collection[id] = nil
    end
end

function Pins:AcquireEntityWorldPin(id, entity)
    local pin = self.entityWorldPins[id]
    if pin then return pin end
    if not WorldMapFrame then return nil end
    local parent = WorldMapButton or (WorldMapFrame and WorldMapFrame.ScrollContainer) or WorldMapFrame
    pin = CreateFrame("Button", "DCMapupgradesEntityWorldPin" .. id, parent)
    pin:SetSize(22, 22)
    pin.texture = pin:CreateTexture(nil, "OVERLAY")
    pin.texture:SetAllPoints()
    pin:SetFrameStrata("HIGH")
    pin:Hide()
    pin.entityId = id
    pin:SetScript("OnEnter", function(self)
        local db = Pins.state and Pins.state.db
        local list = db and db.entities and db.entities.list
        if type(list) ~= "table" then return end
        local ent
        for _, e in ipairs(list) do
            if e and e.id == self.entityId then ent = e break end
        end
        if not ent then return end
        GameTooltip:SetOwner(self, "ANCHOR_LEFT")
        if ent.kind == "death" then
            GameTooltip:AddLine(ent.name or ("Death #" .. tostring(self.entityId)))
            GameTooltip:AddLine("Death Marker", 0.85, 0.7, 0.7)

            if ent.modeLabel and ent.modeLabel ~= "" then
                GameTooltip:AddLine("Mode: " .. tostring(ent.modeLabel), 0.9, 0.9, 0.9)
            end

            local victim = ent.victimName or "Unknown"
            local level = tonumber(ent.victimLevel)
            local className = SafeClassName(ent.victimClass)
            if level then
                GameTooltip:AddLine(string.format("Victim: %s (Lv %d %s)", tostring(victim), level, className), 1, 1, 1)
            else
                GameTooltip:AddLine(string.format("Victim: %s (%s)", tostring(victim), className), 1, 1, 1)
            end

            -- The server composes this from the same killer/environment/spell data as the lines
            -- below, so it reads as a sentence ("Slain by Hogger (Level 11 Elite).") rather than
            -- the old placeholder "Died.".
            if ent.failureReason and ent.failureReason ~= "" then
                GameTooltip:AddLine("Cause of Death: " .. tostring(ent.failureReason), 1, 0.3, 0.3, true)
            end

            local kt = tostring(ent.killerType or "unknown")
            if kt == "creature" or kt == "player" then
                local kName = ent.killerName or (kt == "player" and "Player") or "Creature"
                local killerLevel = tonumber(ent.killerLevel)
                local killerRank = (ent.killerRank and ent.killerRank ~= "") and tostring(ent.killerRank) or nil

                local qualifier
                if killerLevel and killerLevel > 0 and killerRank then
                    qualifier = string.format("Level %d %s", killerLevel, killerRank)
                elseif killerLevel and killerLevel > 0 then
                    qualifier = string.format("Level %d", killerLevel)
                end

                local line = "Killer: " .. tostring(kName)
                if qualifier then
                    line = line .. " (" .. qualifier .. ")"
                end
                GameTooltip:AddLine(line, 0.95, 0.95, 0.95)

                if kt == "creature" and ent.killerEntry then
                    GameTooltip:AddLine(string.format("Creature entry: %s", tostring(ent.killerEntry)), 0.6, 0.6, 0.6)
                end
            elseif kt == "environment" then
                local envType = ent.environmentType
                if envType and envType ~= "" then
                    GameTooltip:AddLine("Killer: " .. tostring(envType) .. " (Environmental Damage)", 0.95, 0.95, 0.95)
                else
                    GameTooltip:AddLine("Killer: Environment", 0.95, 0.95, 0.95)
                end
            else
                GameTooltip:AddLine("Killer: Unknown", 0.95, 0.95, 0.95)
            end

            -- A melee killing blow carries no spell, so name one only when the server sent it.
            local killingBlowDamage = tonumber(ent.killingBlowDamage)
            local spellName = (ent.spellName and ent.spellName ~= "") and tostring(ent.spellName) or nil
            if killingBlowDamage and killingBlowDamage > 0 then
                if spellName then
                    GameTooltip:AddLine(string.format("Killing Blow: %s for %d damage", spellName, math.floor(killingBlowDamage)), 1, 1, 1)
                else
                    GameTooltip:AddLine(string.format("Killing Blow: %d Damage", math.floor(killingBlowDamage)), 1, 1, 1)
                end
            elseif spellName then
                GameTooltip:AddLine("Killing Blow: " .. spellName, 1, 1, 1)
            end

            local now = NowEpoch()
            local diedAt = tonumber(ent.diedAt)
            local expiresAt = tonumber(ent.expiresAt)
            if diedAt then
                GameTooltip:AddLine(date("%B %d at %I:%M %p", diedAt), 1, 1, 1)

                local ago = FormatDuration(now - diedAt)
                if ago then
                    GameTooltip:AddLine("Died: " .. ago .. " ago", 1, 0.82, 0)
                end
            end
            if expiresAt then
                local remaining = FormatDuration(expiresAt - now)
                if remaining then
                    GameTooltip:AddLine("Expires in: " .. remaining, 1, 0.82, 0)
                end
            end
        else
            local kindLabel = (ent.kind == "boss" and "World Boss") or (ent.kind == "rare" and "Rare") or "Entity"
            GameTooltip:AddLine(ent.name or (kindLabel .. " #" .. tostring(self.entityId)))
            GameTooltip:AddLine(kindLabel, 0.7, 0.7, 0.9)

            if ent.spawnId then
                GameTooltip:AddLine(string.format("spawnId: %s", tostring(ent.spawnId)), 0.9, 0.9, 0.9)
            end
            if ent.entry then
                GameTooltip:AddLine(string.format("entry: %s", tostring(ent.entry)), 0.9, 0.9, 0.9)
            end
            if ent.zoneLabel then
                GameTooltip:AddLine(string.format("zone: %s", tostring(ent.zoneLabel)), 0.9, 0.9, 0.9)
            end

            local st = Pins.state and Pins.state.db and Pins.state.db.entityStatus and Pins.state.db.entityStatus[self.entityId]
            if st and st.serverStatus and st.serverStatus ~= "" then
                local serverStatus = string.upper(tostring(st.serverStatus))
                if serverStatus == "ACTIVE" then
                    GameTooltip:AddLine("Status: ACTIVE", 0, 1, 0)
                elseif serverStatus == "SPAWNING" then
                    local durText = FormatDuration(st.serverSpawnIn)
                    if durText then
                        GameTooltip:AddLine("Status: SPAWNING", 1, 0.82, 0)
                        GameTooltip:AddLine("Respawn in: " .. durText, 1, 0.82, 0)
                    else
                        GameTooltip:AddLine("Status: SPAWNING", 1, 0.82, 0)
                    end
                else
                    GameTooltip:AddLine("Status: " .. serverStatus, 1, 0.82, 0)
                end
            else
                local active = EntityIsActive(Pins.state, self.entityId)
                if active then
                    GameTooltip:AddLine("Status: ACTIVE", 0, 1, 0)
                else
                    GameTooltip:AddLine("Status: inactive", 1, 0.82, 0)
                end
            end
        end
        local db2 = Pins.state and Pins.state.db
        if db2 and db2.debug and ent.mapId then
            GameTooltip:AddLine(string.format("MapId: %s", tostring(ent.mapId)), 0.75, 0.75, 0.75)
        end
        if ent.nx and ent.ny then
            GameTooltip:AddLine(string.format("Pos: %.3f, %.3f", ent.nx, ent.ny), 1, 1, 1)
        end
        GameTooltip:Show()
    end)
    pin:SetScript("OnLeave", function() GameTooltip:Hide() end)
    self.entityWorldPins[id] = pin
    return pin
end

function Pins:AcquireEntityMinimapPin(id, entity)
    local pin = self.entityMinimapPins[id]
    if pin then return pin end
    if not Minimap then return nil end
    pin = CreateFrame("Button", "DCMapupgradesEntityMinimapPin" .. id, Minimap)
    pin:SetSize(16, 16)
    pin.texture = pin:CreateTexture(nil, "OVERLAY")
    pin.texture:SetAllPoints()
    pin:SetFrameStrata("HIGH")
    pin:Hide()
    pin.entityId = id
    pin:EnableMouse(true)
    pin:SetScript("OnEnter", function(self)
        local db = Pins.state and Pins.state.db
        local list = db and db.entities and db.entities.list
        if type(list) ~= "table" then return end
        local ent
        for _, e in ipairs(list) do
            if e and e.id == self.entityId then ent = e break end
        end
        if not ent then return end
        GameTooltip:SetOwner(self, "ANCHOR_LEFT")
        if ent.kind == "death" then
            GameTooltip:AddLine(ent.name or ("Death #" .. tostring(self.entityId)))
            GameTooltip:AddLine("Death Marker", 0.85, 0.7, 0.7)
        else
            local kindLabel = (ent.kind == "boss" and "World Boss") or (ent.kind == "rare" and "Rare") or "Entity"
            GameTooltip:AddLine(ent.name or (kindLabel .. " #" .. tostring(self.entityId)))
            GameTooltip:AddLine(kindLabel, 0.7, 0.7, 0.9)
        end

        if ent.spawnId then
            GameTooltip:AddLine(string.format("spawnId: %s", tostring(ent.spawnId)), 0.9, 0.9, 0.9)
        end
        if ent.entry then
            GameTooltip:AddLine(string.format("entry: %s", tostring(ent.entry)), 0.9, 0.9, 0.9)
        end
        if ent.zoneLabel then
            GameTooltip:AddLine(string.format("zone: %s", tostring(ent.zoneLabel)), 0.9, 0.9, 0.9)
        end

        local st = Pins.state and Pins.state.db and Pins.state.db.entityStatus and Pins.state.db.entityStatus[self.entityId]
        if st and st.serverStatus and st.serverStatus ~= "" then
            local serverStatus = string.upper(tostring(st.serverStatus))
            if serverStatus == "ACTIVE" then
                GameTooltip:AddLine("Status: ACTIVE", 0, 1, 0)
            elseif serverStatus == "SPAWNING" then
                local durText = FormatDuration(st.serverSpawnIn)
                if durText then
                    GameTooltip:AddLine("Status: SPAWNING", 1, 0.82, 0)
                    GameTooltip:AddLine("Respawn in: " .. durText, 1, 0.82, 0)
                else
                    GameTooltip:AddLine("Status: SPAWNING", 1, 0.82, 0)
                end
            else
                GameTooltip:AddLine("Status: " .. serverStatus, 1, 0.82, 0)
            end
        end

        local db2 = Pins.state and Pins.state.db
        if db2 and db2.debug and ent.mapId then
            GameTooltip:AddLine(string.format("MapId: %s", tostring(ent.mapId)), 0.75, 0.75, 0.75)
        end
        if ent.nx and ent.ny then
            GameTooltip:AddLine(string.format("Pos: %.3f, %.3f", ent.nx, ent.ny), 1, 1, 1)
        end
        GameTooltip:Show()
    end)
    pin:SetScript("OnLeave", function() GameTooltip:Hide() end)
    self.entityMinimapPins[id] = pin
    return pin
end

function Pins:AcquireWorldPin(id, data)
    local pin = self.worldPins[id]
    if pin then return pin end
    if not WorldMapFrame then return nil end
    local parent = WorldMapButton or (WorldMapFrame and WorldMapFrame.ScrollContainer) or WorldMapFrame
    pin = CreateFrame("Button", "DCMapupgradesWorldPin" .. id, parent)
    pin:SetSize(26, 26)
    pin.texture = pin:CreateTexture(nil, "OVERLAY")
    pin.texture:SetAllPoints()
    pin:SetFrameStrata("HIGH")
    pin:Hide()
    pin.hotspotId = id
    pin:SetScript("OnEnter", function(self)
        if not Pins.state or not Pins.state.hotspots then return end
        local hs = Pins.state.hotspots[self.hotspotId]
        if not hs then return end
        GameTooltip:SetOwner(self, "ANCHOR_LEFT")
        GameTooltip:AddLine(string.format("Hotspot #%d", self.hotspotId))
        if hs.zone then GameTooltip:AddLine(hs.zone, 1, 1, 1) end
        if hs.x and hs.y then
            GameTooltip:AddLine(string.format("Coords: %.1f, %.1f", hs.x, hs.y))
        end
        if hs.bonus then
            GameTooltip:AddLine(string.format("XP Bonus: +%d%%", hs.bonus), 0, 1, 0)
        end
        if hs.expire then
            local remain = math.max(0, math.floor(hs.expire - GetTime()))
            GameTooltip:AddLine(string.format("Expires in %ds", remain), 1, 0.82, 0)
        end
        GameTooltip:Show()
    end)
    pin:SetScript("OnLeave", function() GameTooltip:Hide() end)
    self.worldPins[id] = pin
    return pin
end

function Pins:AcquireMinimapPin(id, data)
    local pin = self.minimapPins[id]
    if pin then return pin end
    if not Minimap then return nil end
    pin = CreateFrame("Frame", "DCMapupgradesMinimapPin" .. id, Minimap)
    pin:SetSize(18, 18)
    pin.texture = pin:CreateTexture(nil, "OVERLAY")
    pin.texture:SetAllPoints()
    pin:SetFrameStrata("HIGH")
    pin:Hide()
    pin.hotspotId = id
    pin:SetScript("OnEnter", function(self)
        if not Pins.state or not Pins.state.hotspots then return end
        local hs = Pins.state.hotspots[self.hotspotId]
        if not hs then return end
        GameTooltip:SetOwner(self, "ANCHOR_LEFT")
        GameTooltip:AddLine(string.format("Hotspot #%d", self.hotspotId))
        if hs.zone then GameTooltip:AddLine(hs.zone, 1, 1, 1) end
        GameTooltip:Show()
    end)
    pin:SetScript("OnLeave", function() GameTooltip:Hide() end)
    self.minimapPins[id] = pin
    return pin
end

-- Boss and rare markers for the dungeon floors of a terrain map (FloorMarkers.lua, keyed by map file and
-- dungeon level). Their nx/ny are normalized to the floor's own DungeonMap rectangle, which is why the
-- zone-map pins above cannot be reused on those levels.
function Pins:HideFloorMarkers()
    for _, pin in pairs(self.floorMarkerPins) do
        pin:Hide()
    end
end

local function FloorMarkerOnEnter(self)
    local m = self.marker
    if not m then return end
    GameTooltip:SetOwner(self, "ANCHOR_LEFT")
    GameTooltip:AddLine(m.name)
    if m.kind == "boss" then
        GameTooltip:AddLine("Boss", 1, 0.55, 0)
    else
        GameTooltip:AddLine("Rare", 0.75, 0.75, 0.9)
    end
    if m.note and m.note ~= "" then
        GameTooltip:AddLine(m.note, 0.9, 0.9, 0.9, true)
    end
    GameTooltip:Show()
end

function Pins:UpdateFloorMarkers(level)
    self:HideFloorMarkers()
    local db = self.state.db
    local mapFile = GetMapInfo and GetMapInfo()
    local floors = mapFile and DCMapupgradesFloorMarkers and DCMapupgradesFloorMarkers[mapFile]
    local markers = floors and floors[level]
    local parent = WorldMapButton
    if not markers or not parent then return end
    local width, height = parent:GetWidth(), parent:GetHeight()
    for i, m in ipairs(markers) do
        if (m.kind == "boss" and db.showWorldBossPins) or (m.kind == "rare" and db.showRarePins) then
            local key = mapFile .. ":" .. level .. ":" .. i
            local pin = self.floorMarkerPins[key]
            if not pin then
                pin = CreateFrame("Button", nil, parent)
                pin:SetSize(22, 22)
                pin:SetFrameStrata("HIGH")
                pin.texture = pin:CreateTexture(nil, "OVERLAY")
                pin.texture:SetAllPoints()
                pin.texture:SetTexture(EntityTexture(m.kind))
                pin:SetScript("OnEnter", FloorMarkerOnEnter)
                pin:SetScript("OnLeave", function() GameTooltip:Hide() end)
                self.floorMarkerPins[key] = pin
            end
            pin.marker = m
            pin:ClearAllPoints()
            pin:SetPoint("CENTER", parent, "TOPLEFT", m.nx * width, -m.ny * height)
            pin:Show()
        end
    end
end

-- Internal function that actually updates the pins (called via debounce)
function Pins:UpdateWorldPinsInternal()
    local db = self.state.db
    if not db or not db.showWorldPins or not WorldMapFrame or (WorldMapFrame.IsShown and not WorldMapFrame:IsShown()) then
        -- Hide all pins if world pins are disabled
        for id, pin in pairs(self.worldPins) do
            pin:Hide()
        end
        for id, pin in pairs(self.entityWorldPins) do
            pin:Hide()
        end
        self:HideFloorMarkers()
        return
    end

    local activeMapId = ActiveWorldMapId()
    -- Switching dungeon floors keeps the map id, so the level is part of the view too.
    local activeLevel = (type(GetCurrentMapDungeonLevel) == "function" and GetCurrentMapDungeonLevel()) or 0

    -- Don't skip update if mapId is nil (map not ready yet) - wait for valid map
    if activeMapId and activeMapId == self.lastMapId and activeLevel == self.lastMapLevel and not self.forceUpdate then
        return
    end
    -- If no valid map ID yet, clear lastMapId so next update with valid ID will proceed
    if not activeMapId then
        self.lastMapId = nil
        return
    end
    self.lastMapId = activeMapId
    self.lastMapLevel = activeLevel
    self.forceUpdate = nil
    
    local seen = {}
    local visibleCount = 0
    -- NOTE: showAllMaps is a debug/testing option intended for XP hotspots only.
    -- Applying it to entity pins (world bosses/rares) makes them show on unrelated maps.
    local showAllHotspots = db and db.showAllMaps

    local dbgNoMatch, dbgNoCoords, dbgNoParent, dbgGated = 0, 0, 0, 0
    local dbgSample
    local dbgNoMatchSample
    
    DebugPrint("UpdateWorldPins: Processing", self:CountHotspots(), "hotspots for map", activeMapId)
    
    -- Check if we're in continent view - hide all pins
    if IsContinentMapView(activeMapId) then
        DebugPrint("Continent view detected (mapId", activeMapId, ") - hiding all pins")
        for id, pin in pairs(self.worldPins) do
            pin:Hide()
        end
        for id, pin in pairs(self.entityWorldPins) do
            pin:Hide()
        end
        self:HideFloorMarkers()
        return
    end

    if IsFloorOverTerrainView() then
        DebugPrint("Dungeon floor over terrain map (mapId", activeMapId, "level", activeLevel, ") - floor markers only")
        for id, pin in pairs(self.worldPins) do
            pin:Hide()
        end
        for id, pin in pairs(self.entityWorldPins) do
            pin:Hide()
        end
        self:UpdateFloorMarkers(activeLevel)
        return
    end
    self:HideFloorMarkers()

    local canShowHotspots = PlayerCanGainXP()
    if db.debug and self._dbgXpGateMapId ~= activeMapId then
        self._dbgXpGateMapId = activeMapId
        local xpMax = UnitXPMax and UnitXPMax("player") or nil
        local xpDisabled = (IsXPUserDisabled and IsXPUserDisabled()) or false
        DebugPrint("Hotspot gate:", "xpMax=" .. tostring(xpMax), "xpDisabled=" .. tostring(xpDisabled), "canShowHotspots=" .. tostring(canShowHotspots))
    end
    
    for id, hotspot in pairs(self.state.hotspots) do
        -- A frame is made only for a hotspot this map really shows.
        local matches = canShowHotspots and HotspotMatchesMap(hotspot, activeMapId, showAllHotspots)
        local pin = matches and self:AcquireWorldPin(id, hotspot) or self.worldPins[id]
        if not canShowHotspots then
            dbgGated = dbgGated + 1
            if pin then pin:Hide() end
        elseif not matches then
            dbgNoMatch = dbgNoMatch + 1
            if db.debug and not dbgNoMatchSample then
                local expectedZone = MAP_TO_ZONE and MAP_TO_ZONE[activeMapId]
                local learned = db and db.customZoneMapping and db.customZoneMapping[activeMapId]
                local resolvedZoneId = WorldMapZoneFor(activeMapId) or learned
                    or CUSTOM_ZONE_MAPPING[activeMapId] or activeMapId
                local mapName = (GetMapNameByID and GetMapNameByID(activeMapId)) or nil
                dbgNoMatchSample = {
                    id = id,
                    hotspotZoneId = hotspot and hotspot.zoneId,
                    hotspotMap = hotspot and hotspot.map,
                    hotspotZone = hotspot and hotspot.zone,
                    activeMapId = activeMapId,
                    activeMapName = mapName,
                    expectedZone = expectedZone,
                    resolvedZoneId = resolvedZoneId,
                }
            end
            if pin then pin:Hide() end
        elseif pin then
            local nx, ny = NormalizeCoords(hotspot, activeMapId)
            if nx and ny then
                visibleCount = visibleCount + 1
                DebugPrint("Showing hotspot", id, "on map", activeMapId, "- coords:", nx, ny)
                local parent = WorldMapButton or (WorldMapFrame and WorldMapFrame.ScrollContainer) or WorldMapFrame
                if parent then
                    local px = nx * parent:GetWidth()
                    local py = ny * parent:GetHeight()

                    pin:ClearAllPoints()
                    pin:SetPoint("CENTER", parent, "TOPLEFT", px, -py)

                    -- Set pin texture
                    local texture = ResolveTexture(self.state, hotspot)
                    pin.texture:SetTexture(texture)

                    if db.showWorldLabels and not pin.label then
                        pin.label = pin:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
                        pin.label:SetPoint("TOP", pin, "BOTTOM", 0, -2)
                        pin.label:SetTextColor(1, 0.84, 0)
                    end
                    if pin.label then
                        local bonusText = hotspot.bonus and ("+" .. hotspot.bonus .. "% XP") or "XP"
                        pin.label:SetText(bonusText)
                        if db.showWorldLabels then
                            pin.label:Show()
                        else
                            pin.label:Hide()
                        end
                    end

                    pin:Show()
                    seen[id] = true
                else
                    dbgNoParent = dbgNoParent + 1
                    pin:Hide()
                end
            else
                dbgNoCoords = dbgNoCoords + 1
                if db.debug and not dbgSample then
                    dbgSample = {
                        id = id,
                        zoneId = hotspot and hotspot.zoneId,
                        map = hotspot and hotspot.map,
                        x = hotspot and hotspot.x,
                        y = hotspot and hotspot.y,
                        nx = hotspot and hotspot.nx,
                        ny = hotspot and hotspot.ny,
                        zone = hotspot and hotspot.zone,
                    }
                end
                pin:Hide()
            end
        end
    end

    -- Entities (world bosses / rares / deaths). Blacklist filtering happens per-entity inside
    -- EntityMatchesMap() below (boss-only), so a blacklisted boss map doesn't also hide death/rare pins.
    local entSeen = {}
    local list = db.entities and db.entities.list
    if type(list) == "table" then
        local parent = WorldMapButton or (WorldMapFrame and WorldMapFrame.ScrollContainer) or WorldMapFrame
        local totalEntities, missingPos = 0, 0
        local totalBoss, enabledBoss, matchedBoss, shownBoss = 0, 0, 0, 0
        local sampleBoss
        local dbgBossDetailsCount = 0
        PurgeContradictedLearnedZones(db)
        local realActiveZone = WorldMapZoneFor(activeMapId)
        local learnedActive = db and db.customZoneMapping and db.customZoneMapping[activeMapId]
        local resolvedZoneId = realActiveZone or learnedActive or CustomZoneForMap(activeMapId) or MAP_TO_ZONE[activeMapId] or activeMapId
        for _, ent in ipairs(list) do
            if ent and ent.id then
                totalEntities = totalEntities + 1
            end
            if ent and ent.id and ent.mapId and ent.nx and ent.ny then
                local kind = ent.kind

                -- Server-sourced rares participate in zone learning too: the
                -- map-750 zones have no static CUSTOM_ZONE_MAPPING entry, so
                -- this name-match is how their client MapAreaID gets resolved.
                if (kind == "boss" or kind == "death" or (kind == "rare" and ent.serverSourced))
                    and ent.zoneLabel and activeMapId then
                    MaybeLearnZoneMapping(self.state, activeMapId, ent.mapId, ent.zoneLabel)
                    learnedActive = db and db.customZoneMapping and db.customZoneMapping[activeMapId]
                    resolvedZoneId = realActiveZone or learnedActive or CustomZoneForMap(activeMapId) or MAP_TO_ZONE[activeMapId] or activeMapId
                end

                local enabled = (kind == "boss" and db.showWorldBossPins) or (kind == "rare" and db.showRarePins) or (kind == "death")
                if kind == "boss" then
                    totalBoss = totalBoss + 1
                    if enabled then
                        enabledBoss = enabledBoss + 1
                    end
                end

                if db.debug and kind == "boss" and dbgBossDetailsCount < 10 then
                    dbgBossDetailsCount = dbgBossDetailsCount + 1
                    local mapName = (GetMapNameByID and GetMapNameByID(activeMapId)) or "nil"
                    local curMap = GetCurrentMapAreaID and GetCurrentMapAreaID() or "nil"
                    local frameMap = WorldMapFrame and WorldMapFrame.mapID or "nil"
                    local frameMapId = "nil"
                    local scrollMapId = "nil"
                    if WorldMapFrame and WorldMapFrame.GetMapID then
                        local ok, mid = pcall(WorldMapFrame.GetMapID, WorldMapFrame)
                        if ok and mid then frameMapId = mid end
                    end
                    if WorldMapFrame and WorldMapFrame.ScrollContainer and WorldMapFrame.ScrollContainer.GetMapID then
                        local ok, mid = pcall(WorldMapFrame.ScrollContainer.GetMapID, WorldMapFrame.ScrollContainer)
                        if ok and mid then scrollMapId = mid end
                    end
                    local customZone = CustomZoneForMap(activeMapId)
                    local expectedZone = MAP_TO_ZONE[activeMapId]
                    DebugPrint("Boss dbg:",
                        "id=" .. tostring(ent.id),
                        "name=" .. tostring(ent.name),
                        "entMapId=" .. tostring(ent.mapId),
                        "activeMapId=" .. tostring(activeMapId),
                        "activeMapName=" .. tostring(mapName),
                        "curMapId=" .. tostring(curMap),
                        "frame.mapID=" .. tostring(frameMap),
                        "frame.GetMapID=" .. tostring(frameMapId),
                        "scroll.GetMapID=" .. tostring(scrollMapId),
                        "expectedZone=" .. tostring(expectedZone),
                        "customZone=" .. tostring(customZone),
                        "learnedZone=" .. tostring(learnedActive),
                        "zoneLabel=" .. tostring(ent.zoneLabel))
                end

                local matches = enabled and EntityMatchesMap(ent, activeMapId, false)
                if kind == "boss" and matches then
                    matchedBoss = matchedBoss + 1
                elseif kind == "boss" and (not sampleBoss) then
                    sampleBoss = {
                        id = ent.id,
                        entMapId = tonumber(ent.mapId),
                        activeMapId = tonumber(activeMapId),
                        resolvedZoneId = tonumber(resolvedZoneId),
                        showWorldBossPins = db.showWorldBossPins,
                    }
                end

                if matches then
                    local pin = self:AcquireEntityWorldPin(ent.id, ent)
                    if pin and parent then
                        local px = ent.nx * parent:GetWidth()
                        local py = ent.ny * parent:GetHeight()
                        pin:ClearAllPoints()
                        pin:SetPoint("CENTER", parent, "TOPLEFT", px, -py)

                        pin.texture:SetTexture(EntityTexture(kind))
                        if EntityIsActive(self.state, ent.id) then
                            pin.texture:SetVertexColor(1, 1, 1, 1)
                        else
                            pin.texture:SetVertexColor(0.7, 0.7, 0.7, 0.45)
                        end

                        pin:Show()
                        entSeen[ent.id] = true

                        if kind == "boss" then
                            shownBoss = shownBoss + 1
                        end
                    end
                end
            elseif ent and ent.id and (ent.kind == "boss" or ent.kind == "rare") then
                missingPos = missingPos + 1
            end
        end

        if db.debug then
            DebugPrint("Entities debug:",
                "activeMapId=" .. tostring(activeMapId),
                "resolvedZoneId=" .. tostring(resolvedZoneId),
                "bossTotal=" .. tostring(totalBoss),
                "bossEnabled=" .. tostring(enabledBoss),
                "bossMatched=" .. tostring(matchedBoss),
                "bossShown=" .. tostring(shownBoss))
            if sampleBoss then
                DebugPrint("Boss sample:",
                    "id=" .. tostring(sampleBoss.id),
                    "entMapId=" .. tostring(sampleBoss.entMapId),
                    "activeMapId=" .. tostring(sampleBoss.activeMapId),
                    "resolvedZoneId=" .. tostring(sampleBoss.resolvedZoneId),
                    "showWorldBossPins=" .. tostring(sampleBoss.showWorldBossPins))
            end
            if parent and parent.GetWidth then
                DebugPrint("WorldMap parent size:", tostring(parent:GetWidth()), tostring(parent:GetHeight()))
            end
        end

        if db.debug and totalEntities > 0 and missingPos > 0 then
            DebugPrint("Entities loaded:", totalEntities, "missing positions:", missingPos, "(pins require mapId+nx+ny)")
        end
    end

    DebugPrint("UpdateWorldPins: Map", activeMapId, "- Showing", visibleCount, "of", self:CountHotspots(), "pins")

    if db.debug then
        DebugPrint("Hotspot summary:",
            "total=" .. tostring(self:CountHotspots()),
            "shown=" .. tostring(visibleCount),
            "gated=" .. tostring(dbgGated),
            "noMatch=" .. tostring(dbgNoMatch),
            "noCoords=" .. tostring(dbgNoCoords),
            "noParent=" .. tostring(dbgNoParent))
        if dbgSample then
            DebugPrint("Hotspot sample:",
                "id=" .. tostring(dbgSample.id),
                "zoneId=" .. tostring(dbgSample.zoneId),
                "map=" .. tostring(dbgSample.map),
                "x=" .. tostring(dbgSample.x),
                "y=" .. tostring(dbgSample.y),
                "nx=" .. tostring(dbgSample.nx),
                "ny=" .. tostring(dbgSample.ny),
                "zone=" .. tostring(dbgSample.zone))
        end
        if dbgNoMatchSample then
            DebugPrint("NoMatch sample:",
                "id=" .. tostring(dbgNoMatchSample.id),
                "hs.zoneId=" .. tostring(dbgNoMatchSample.hotspotZoneId),
                "hs.map=" .. tostring(dbgNoMatchSample.hotspotMap),
                "hs.zone=" .. tostring(dbgNoMatchSample.hotspotZone),
                "activeMapId=" .. tostring(dbgNoMatchSample.activeMapId),
                "activeMapName=" .. tostring(dbgNoMatchSample.activeMapName),
                "expectedZone=" .. tostring(dbgNoMatchSample.expectedZone),
                "resolvedZoneId=" .. tostring(dbgNoMatchSample.resolvedZoneId))
        end
    end

    -- Hide or destroy pins for hotspots that no longer exist or don't match the map
    for id, pin in pairs(self.worldPins) do
        if not seen[id] then
            if not self.state.hotspots[id] then
                -- Hotspot was removed (expired), destroy the pin
                DebugPrint("Destroying world pin for removed hotspot", id)
                self:DestroyPin(self.worldPins, id)
            else
                -- Hotspot exists but doesn't match current map, just hide
                pin:Hide()
            end
        end
    end

    for id, pin in pairs(self.entityWorldPins) do
        if not entSeen[id] then
            pin:Hide()
        end
    end
end

local function ClearTable(t)
    for key in pairs(t) do
        t[key] = nil
    end
end

-- The visible minimap diameter in yards, as the projection helpers see it
-- (zoom step and indoor/outdoor scale); the zoom step alone without DC-QoS.
local function MinimapScaleKey()
    local dcqos = rawget(_G, "DCQOS")
    if dcqos and type(dcqos.GetMapUtils) == "function" then
        local mapUtils = dcqos:GetMapUtils()
        if mapUtils and type(mapUtils.GetMinimapDiameterYards) == "function" then
            return mapUtils.GetMinimapDiameterYards()
        end
    end
    return (Minimap.GetZoom and Minimap:GetZoom()) or 0
end

-- Records what a placement pass projects from -- the player's position, the
-- minimap's facing (only while it rotates), its scale and size -- and reports
-- whether any of it differs from the last pass. While nothing does, every pin
-- already sits where a new pass would put it.
function Pins:MinimapViewChanged(px, py, playerMap, pwx, pwy, playerGameMap, radius)
    local view = self.minimapView
    if not view then
        view = {}
        self.minimapView = view
    end

    local facing = 0
    if GetCVar and GetCVar("rotateMinimap") == "1" and GetPlayerFacing then
        facing = GetPlayerFacing() or 0
    end
    local scale = MinimapScaleKey()

    if view.valid and view.px == px and view.py == py and view.playerMap == playerMap
        and view.pwx == pwx and view.pwy == pwy and view.playerGameMap == playerGameMap
        and view.radius == radius and view.facing == facing and view.scale == scale then
        return false
    end

    view.valid = true
    view.px, view.py, view.playerMap = px, py, playerMap
    view.pwx, view.pwy, view.playerGameMap = pwx, pwy, playerGameMap
    view.radius, view.facing, view.scale = radius, facing, scale
    return true
end

function Pins:InvalidateMinimapView()
    if self.minimapView then
        self.minimapView.valid = false
    end
end

-- The markers that can show on the minimap around here: rares and death markers by
-- their distance, everything without a place on this game map by its zone page. The
-- list of all markers is long (every rare of every continent, 500 and more), and
-- hardly any of it is ever close, so the pass below does not walk it each time.
--
-- Whoever changes a marker calls Refresh, which makes this list anew. A boss of the
-- player's zone stays in it whatever the blacklists say: those also ask which map is
-- open, so the pass asks them itself. The few seconds of age cover the rest, such as
-- a zone text that changes on a page the client's table does not know.
function Pins:NearbyEntities(list, playerMap, gameMap, pwx, pwy)
    local near = self.nearby
    local now = Now()
    if near.list == list and near.length == #list and near.revision == self.entityRevision
        and near.playerMap == playerMap and near.gameMap == gameMap
        and now >= near.time and now - near.time < NEARBY_SECONDS
        and (not gameMap or (math.abs(pwx - near.x) <= NEARBY_STEP and math.abs(pwy - near.y) <= NEARBY_STEP)) then
        return near
    end

    near.list, near.length, near.revision = list, #list, self.entityRevision
    near.playerMap, near.gameMap, near.time = playerMap, gameMap, now
    near.x, near.y = pwx, pwy

    local ents, worldX, worldY = near.ents, near.worldX, near.worldY
    local reach = MINIMAP_REACH + NEARBY_STEP
    local zone = playerMap and WorldMapZoneFor(playerMap)
    local count = 0

    for _, ent in ipairs(list) do
        if ent and ent.id and ent.mapId and ent.nx and ent.ny then
            local kind = ent.kind
            local x, y
            if gameMap and kind ~= "boss" then
                x, y = EntityWorldPosition(ent, gameMap)
            end

            local take
            if x then
                take = math.abs(x - pwx) < reach and math.abs(y - pwy) < reach
            elseif playerMap then
                -- The player's page names its zone: no marker of another one matches it.
                local byZone = ent.serverSourced or kind == "boss" or kind == "death"
                if not (byZone and zone and zone ~= tonumber(ent.mapId)) then
                    take = kind == "boss" or EntityMatchesMap(ent, playerMap, false)
                end
            end

            if take then
                count = count + 1
                ents[count], worldX[count], worldY[count] = ent, x or false, y or false
            end
        end
    end

    for i = count + 1, near.count do
        ents[i], worldX[i], worldY[i] = nil, nil, nil
    end
    near.count = count
    return near
end

function Pins:UpdateMinimapPins()
    local db = self.state.db
    if not db or not db.showMinimapPins or not Minimap then
        for id in pairs(self.minimapPins) do self:DestroyPin(self.minimapPins, id) end
        for id in pairs(self.entityMinimapPins) do self:DestroyPin(self.entityMinimapPins, id) end
        self.minimapTracked = 0
        self:InvalidateMinimapView()
        return
    end

    local px, py, playerMap, pwx, pwy, playerGameMap = PlayerAnchor(self.state)
    local worldMode = (pwx and pwy and playerGameMap) and true or false
    if not worldMode and (not px or not py) then
        -- dcTracked off as well: the per-frame pass must not bring them back.
        for _, pin in pairs(self.minimapPins) do pin:Hide(); pin.dcTracked = false end
        for _, pin in pairs(self.entityMinimapPins) do pin:Hide(); pin.dcTracked = false end
        self.minimapTracked = 0
        self:InvalidateMinimapView()
        return
    end

    -- Usable radius of the minimap, leaving a little room so a pin sitting right
    -- on the boundary is not half-clipped by the ring art.
    -- FULL half-width: that is the radius the zoom's yard diameter spans.
    -- Subtracting the edge padding here instead shrank every pin's distance by
    -- the padding's share of the radius on top of the projection. The padding
    -- is applied as a visibility margin inside the two projection helpers.
    local minimapRadius = math.min(Minimap:GetWidth() or 0, Minimap:GetHeight() or 0) * 0.5
    if minimapRadius <= MINIMAP_EDGE_PADDING then
        self:InvalidateMinimapView()
        return
    end

    -- This rebuild places every tracked pin from the current view, so the
    -- per-frame pass has nothing to do until the view changes again.
    self:MinimapViewChanged(px, py, playerMap, pwx, pwy, playerGameMap, minimapRadius)

    local seen = self.minimapSeen
    if not seen then
        seen = {}
        self.minimapSeen = seen
    end
    ClearTable(seen)
    local canShowHotspots = PlayerCanGainXP()
    if canShowHotspots then
        for id, hotspot in pairs(self.state.hotspots) do
            -- hotspot.map is a GAME map id (the server sends the map the hotspot
            -- spawned on), so it is only comparable to the player's game map --
            -- never to a UI map id. Without the game map the zone decides.
            local sameMap
            if worldMode then
                sameMap = not hotspot.map or tonumber(hotspot.map) == playerGameMap
            else
                sameMap = HotspotMatchesMap(hotspot, playerMap, false)
            end

            if sameMap then
                local targetNx, targetNy
                local worldX, worldY
                local offsetX, offsetY
                local far = false

                if worldMode then
                    worldX, worldY = tonumber(hotspot.x), tonumber(hotspot.y)
                    if worldX and worldY then
                        far = math.abs(worldX - pwx) >= MINIMAP_REACH or math.abs(worldY - pwy) >= MINIMAP_REACH
                        if not far then
                            offsetX, offsetY = ProjectWorldToMinimap(
                                pwx, pwy, worldX, worldY, minimapRadius)
                        end
                    end
                end

                if not worldX then
                    targetNx, targetNy = NormalizeCoords(hotspot, playerMap)
                    if targetNx and targetNy then
                        offsetX, offsetY = ProjectToMinimap(
                            playerMap, px, py, targetNx, targetNy, minimapRadius)
                    end
                end

                -- One out of reach is not tracked: the per-frame pass has nothing to do for it.
                if (worldX or targetNx) and not far then
                    local pin = self.minimapPins[id]
                        or (offsetX and self:AcquireMinimapPin(id, hotspot))
                    if pin then
                        local tex = ResolveTexture(self.state, hotspot)
                        if pin.lastTexture ~= tex then
                            pin.texture:SetTexture(tex)
                            pin.lastTexture = tex
                        end
                        pin.targetNx, pin.targetNy = targetNx, targetNy
                        pin.targetWorldX, pin.targetWorldY = worldX, worldY
                        pin.dcTracked = true
                        if offsetX then
                            pin:ClearAllPoints()
                            pin:SetPoint("CENTER", Minimap, "CENTER", offsetX, offsetY)
                            pin:Show()
                        else
                            pin:Hide()
                        end
                        seen[id] = true
                    end
                end
            end
        end
    else
        for _, pin in pairs(self.minimapPins) do
            pin:Hide()
        end
    end

    -- Entities on minimap (only when on same map as player)
    local entSeen = self.minimapEntSeen
    if not entSeen then
        entSeen = {}
        self.minimapEntSeen = entSeen
    end
    ClearTable(entSeen)
    local list = db.entities and db.entities.list
    if type(list) == "table" and (playerMap or worldMode) then
        local near = self:NearbyEntities(list, playerMap, worldMode and playerGameMap or nil, pwx, pwy)
        for i = 1, near.count do
            local ent = near.ents[i]
            local kind = ent.kind
            local enabled = (kind == "boss" and db.showMinimapBossPins and db.showWorldBossPins)
                or (kind == "rare" and db.showRarePins)
                or (kind == "death")
            if enabled then
                -- Rares and death markers go by yards. Bosses keep the zone match, which
                -- carries their blacklists.
                local entWorldX, entWorldY = near.worldX[i] or nil, near.worldY[i] or nil
                local show
                if entWorldX then
                    show = math.abs(entWorldX - pwx) < MINIMAP_REACH and math.abs(entWorldY - pwy) < MINIMAP_REACH
                else
                    show = kind ~= "boss" or EntityMatchesMap(ent, playerMap, false)
                end
                if show then
                    -- Real yards -> pixels, honouring zoom and rotation, and nil
                    -- when the entity is outside the visible ring. Anything past
                    -- the edge is simply not drawn, the way the client's own
                    -- minimap blips behave -- piling them onto the rim would say
                    -- "it is right there" about something a zone away.
                    local offsetX, offsetY
                    if entWorldX then
                        offsetX, offsetY = ProjectWorldToMinimap(pwx, pwy, entWorldX, entWorldY, minimapRadius)
                    else
                        offsetX, offsetY = ProjectToMinimap(playerMap, px, py, ent.nx, ent.ny, minimapRadius)
                    end
                    -- Reuse a pin this entity already owns even when it is just out of range right now,
                    -- so the per-frame pass below can bring it back the instant it re-enters the
                    -- ring. Only a first entry into range creates one, so no pin is minted for an
                    -- entity that has never been visible.
                    local pin = self.entityMinimapPins[ent.id]
                        or (offsetX and self:AcquireEntityMinimapPin(ent.id, ent))
                    if pin then
                        local tex = EntityTexture(kind)
                        if pin.lastTexture ~= tex then
                            pin.texture:SetTexture(tex)
                            pin.lastTexture = tex
                        end
                        local active = EntityIsActive(self.state, ent.id)
                        if pin.lastActive ~= active then
                            if active then
                                pin.texture:SetVertexColor(1, 1, 1, 1)
                            else
                                pin.texture:SetVertexColor(0.7, 0.7, 0.7, 0.45)
                            end
                            pin.lastActive = active
                        end
                        pin.targetNx, pin.targetNy = ent.nx, ent.ny
                        pin.targetWorldX, pin.targetWorldY = entWorldX, entWorldY
                        pin.dcTracked = true
                        if offsetX then
                            pin:ClearAllPoints()
                            pin:SetPoint("CENTER", Minimap, "CENTER", offsetX, offsetY)
                            pin:Show()
                        else
                            pin:Hide()
                        end
                        entSeen[ent.id] = true
                    end
                end
            end
        end
    end

    local tracked = 0
    for id, pin in pairs(self.minimapPins) do
        if seen[id] then
            tracked = tracked + 1
        elseif pin.dcTracked then
            pin:Hide()
            pin.dcTracked = false
        end
    end

    for id, pin in pairs(self.entityMinimapPins) do
        if entSeen[id] then
            tracked = tracked + 1
        elseif pin.dcTracked then
            pin:Hide()
            pin.dcTracked = false
        end
    end
    self.minimapTracked = tracked
end

-- Cheap per-frame pass: re-project and re-anchor only the pins the last full
-- rebuild left visible. No list walks and no texture/color churn -- those stay
-- in UpdateMinimapPins on its 0.2s throttle.
--
-- This pass owns VISIBILITY for pins the rebuild is tracking (pin.dcTracked), in
-- both directions. ProjectToMinimap returns nil for anything past the ring edge
-- (and for a clamped projection), so a pin hovering near that edge flips often;
-- deciding that only on the 0.2s rebuild aliased those flips into a visible ~5Hz
-- blink, which is what made the rare icons look like they were popping in and
-- out. Re-projecting every frame restores the original per-frame accuracy while
-- the expensive part -- the list walks and texture/colour assignment -- stays on
-- the throttle. The rebuild still owns MEMBERSHIP: it clears dcTracked when an
-- entity leaves the list, and that is what hides a pin for good.
function Pins:RepositionMinimapPins()
    local db = self.state and self.state.db
    if not db or not db.showMinimapPins or not Minimap then
        return
    end

    -- The last full pass left no pin to place (the usual case away from hotspots
    -- and rares), so not even the player position is read.
    if (self.minimapTracked or 0) == 0 then
        return
    end

    local px, py, playerMap, pwx, pwy, playerGameMap = PlayerAnchor(self.state)
    local worldMode = (pwx and pwy and playerGameMap) and true or false
    if not worldMode and (not px or not py) then
        return
    end

    -- FULL half-width: that is the radius the zoom's yard diameter spans.
    -- Subtracting the edge padding here instead shrank every pin's distance by
    -- the padding's share of the radius on top of the projection. The padding
    -- is applied as a visibility margin inside the two projection helpers.
    local minimapRadius = math.min(Minimap:GetWidth() or 0, Minimap:GetHeight() or 0) * 0.5
    if minimapRadius <= MINIMAP_EDGE_PADDING then
        return
    end

    -- Standing still with the minimap untouched: the pins are already placed.
    if not self:MinimapViewChanged(px, py, playerMap, pwx, pwy, playerGameMap, minimapRadius) then
        return
    end

    for _, pin in pairs(self.minimapPins) do
        if pin.dcTracked and ((pin.targetWorldX and pin.targetWorldY) or (pin.targetNx and pin.targetNy)) then
            local offsetX, offsetY
            if worldMode and pin.targetWorldX then
                offsetX, offsetY = ProjectWorldToMinimap(
                    pwx, pwy, pin.targetWorldX, pin.targetWorldY, minimapRadius)
            elseif px and py and pin.targetNx then
                offsetX, offsetY = ProjectToMinimap(
                    playerMap, px, py, pin.targetNx, pin.targetNy, minimapRadius)
            end
            if offsetX then
                pin:ClearAllPoints()
                pin:SetPoint("CENTER", Minimap, "CENTER", offsetX, offsetY)
                if not pin:IsShown() then pin:Show() end
            elseif pin:IsShown() then
                pin:Hide()
            end
        end
    end

    -- Rares and death markers carry a world position. The others are stored as
    -- normalized zone coordinates and need a normalized player position, which is
    -- absent only where no zone rectangle contains the player.
    for _, pin in pairs(self.entityMinimapPins) do
        if pin.dcTracked and pin.targetNx and pin.targetNy then
            local offsetX, offsetY
            if worldMode and pin.targetWorldX then
                offsetX, offsetY = ProjectWorldToMinimap(
                    pwx, pwy, pin.targetWorldX, pin.targetWorldY, minimapRadius)
            elseif px and py and playerMap then
                offsetX, offsetY = ProjectToMinimap(
                    playerMap, px, py, pin.targetNx, pin.targetNy, minimapRadius)
            end
            if offsetX then
                pin:ClearAllPoints()
                pin:SetPoint("CENTER", Minimap, "CENTER", offsetX, offsetY)
                if not pin:IsShown() then pin:Show() end
            elseif pin:IsShown() then
                pin:Hide()
            end
        end
    end
end

return Pins
