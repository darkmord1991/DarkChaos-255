--[[
    DC-WorldQuests MapData.lua
    ==========================

    From a world position to a position on the shown map.

    A row of WorldMapArea.dbc says which rectangle of the world a map shows. The stock client gives Lua no way to read
    it, so the rows of the Broken Isles (map 1220) and of Pandaria (map 870) stand here. For a map that is not listed, DC-QOS on the 64-bit
    client knows the row.

    Ids: GetCurrentMapAreaID() is WorldMapArea.ID + 1, SetMapByID takes WorldMapArea.ID itself.
]]

local _, WQ = ...

-- WorldMapArea.ID, map, area, picture folder, name, LocLeft, LocRight, LocTop, LocBottom
local ROWS = {
    { 1225, 1220, 0,    "BrokenIsles",            "Broken Isles",     13100.1, -5738.08, 7262.13, -5296.69 },
    { 1226, 1220, 7502, "Dalaran70",              "Dalaran" },
    { 1227, 1220, 7334, "Azsuna",                 "Azsuna",           9831.25, 3241.667, 1806.25, -2587.5 },
    { 1228, 1220, 7541, "Stormheim",              "Stormheim",        5033.33, -768.75, 5177.08, 1308.33 },
    { 1229, 1220, 7558, "Valsharah",              "Val'sharah",       9606.25, 4095.833, 4964.583, 1291.667 },
    { 1230, 1220, 7543, "BrokenShore",            "Broken Shore",     4916.666, 1066.667, -4.166, -2570.834 },
    { 1231, 1220, 7503, "Highmountain",           "Highmountain",     7689.583, 618.75, 6962.5, 2250 },
    { 1232, 1220, 7637, "Suramar",                "Suramar",          6658.33, 1106.25, 3445.83, -256.25 },
    { 1236, 1220, 7578, "AszunaDungeonExterior",  "Eye of Azshara",   5908.33, 3070.83, -2493.75, -4385.42 },

    { 1205, 870,  0,    "Pandaria",               "Pandaria",         8752.86, -6762.44, 6679.16, -3664.38 },
    { 1206, 870,  5785, "TheJadeForest",          "The Jade Forest",  1452.08, -5531.25, 3652.08, -1002.08 },
    { 1207, 870,  5805, "ValleyoftheFourWinds",   "Valley of the Four Winds", 2679.17, -1245.83, 1095.83, -1520.83 },
    { 1208, 870,  5841, "KunLaiSummit",           "Kun-Lai Summit",   4839.58, -1418.75, 5618.75, 1445.83 },
    { 1209, 870,  5842, "TownlongSteppes",        "Townlong Steppes", 7079.17, 1335.42, 4558.33, 729.167 },
    { 1210, 870,  6134, "KrasarangWilds",         "Krasarang Wilds",  2947.92, -1739.58, -110.416, -3235.42 },
    { 1211, 870,  6138, "DreadWastes",            "Dread Wastes",     6139.58, 787.5, 1416.67, -2152.08 },
    { 1212, 870,  5840, "ValeofEternalBlossoms",  "Vale of Eternal Blossoms", 2481.25, -52.084, 1947.92, 260.416 },
}

local byRow, byPicture, byArea = {}, {}, {}
local continents = {}                   -- by map id
for _, row in ipairs(ROWS) do
    local map = {
        row = row[1], map = row[2], area = row[3], name = row[5],
        left = row[6], right = row[7], top = row[8], bottom = row[9],
        continent = row[3] == 0,
    }
    byRow[map.row] = map
    byPicture[row[4]:lower()] = map
    if map.continent then
        continents[map.map] = map
    else
        byArea[map.area] = map
    end
end
WQ.Maps = byArea
WQ.Continent = continents[1220]         -- the weekly quest and the assaults belong to the Broken Isles

-- Does this map have world quests?
function WQ.HasQuests(map)
    return map ~= nil and continents[map.map] ~= nil
end

-- What DC-QOS knows about a map that is not listed above. Its reader needs functions of the 64-bit client.
local foreign = {}
local function ForeignMap(uiMapId)
    if foreign[uiMapId] == nil then
        foreign[uiMapId] = false
        local qos = rawget(_G, "DCQOS")
        local utils = type(rawget(_G, "GetWorldMapAreaBounds")) == "function" and type(qos) == "table"
            and type(qos.GetMapUtils) == "function" and qos:GetMapUtils()
        if utils and utils.GetMapAreaBounds then
            local ok, map, left, right, top, bottom, area = pcall(utils.GetMapAreaBounds, uiMapId)
            if ok and map and left and right and top and bottom and left ~= right and top ~= bottom then
                foreign[uiMapId] = {
                    row = uiMapId - 1, map = map, area = area or 0, name = "",
                    left = left, right = right, top = top, bottom = bottom, continent = (area or 0) == 0,
                }
            end
        end
    end
    return foreign[uiMapId] or nil
end

-- The map the world map shows now, nil when nothing is known about it. The second value is true on a floor below the
-- first (a cave, the sewers): its picture has a rectangle of its own.
function WQ.GetShownMap()
    local uiMapId = GetCurrentMapAreaID and GetCurrentMapAreaID() or 0
    local picture = GetMapInfo and GetMapInfo()
    local map = picture and byPicture[picture:lower()] or byRow[uiMapId - 1] or ForeignMap(uiMapId)

    local floorLevel = GetCurrentMapDungeonLevel and GetCurrentMapDungeonLevel() or 0
    if DungeonUsesTerrainMap and DungeonUsesTerrainMap() then
        floorLevel = floorLevel - 1
    end
    return map, floorLevel > 0
end

-- The same, and in the demo every other map stands for the Broken Isles.
function WQ.GetMapToDraw()
    local map, lowerFloor = WQ.GetShownMap()
    if WQ.demo and not (map and map.map == WQ.Continent.map and map.left) then
        return WQ.Continent, false
    end
    return map, lowerFloor
end

-- 0..1 from the top left corner, nil outside the map or without a rectangle.
function WQ.ToMap(map, worldX, worldY)
    if not map or not map.left then
        return nil
    end
    local x = (map.left - worldY) / (map.left - map.right)
    local y = (map.top - worldX) / (map.top - map.bottom)
    if x < 0 or x > 1 or y < 0 or y > 1 then
        return nil
    end
    return x, y
end

-- The zone map that shows a quest: the one of its zone, or the smallest that has its place when the place lies
-- outside of it (the shore before the Eye of Azshara belongs to Azsuna and stands on its own map).
function WQ.GetZoneMap(quest)
    local own = quest.a and quest.a ~= 0 and byArea[quest.a]
    if own and own.map == quest.m and WQ.ToMap(own, quest.x, quest.y) then
        return own
    end

    local best, bestSize
    for _, map in pairs(byRow) do
        if not map.continent and map.map == quest.m and WQ.ToMap(map, quest.x, quest.y) then
            local size = (map.left - map.right) * (map.top - map.bottom)
            if not best or size < bestSize then
                best, bestSize = map, size
            end
        end
    end
    return best
end

-- Where a quest stands on this map; nil when it does not belong there.
function WQ.GetPinPosition(map, quest)
    if not map or map.map ~= quest.m then
        return nil
    end
    if not map.continent and byArea[map.area] == map and WQ.GetZoneMap(quest) ~= map then
        return nil
    end
    return WQ.ToMap(map, quest.x, quest.y)
end

-- The name of a zone (AreaTable id), nil when it is not listed above.
function WQ.AreaName(area)
    local map = byArea[area or 0]
    return map and map.name or nil
end

function WQ.ZoneName(quest)
    local name = WQ.AreaName(quest.a)
    if name then
        return name
    end
    local map = WQ.GetZoneMap(quest)
    return map and map.name or ""
end

-- Open the world map on the zone of a quest.
function WQ.OpenMapAt(quest)
    local map = WQ.GetZoneMap(quest) or continents[quest.m] or WQ.Continent
    if not WorldMapFrame:IsShown() then
        if InCombatLockdown() and WorldMapFrame:IsProtected() then
            return
        end
        ToggleFrame(WorldMapFrame)
    end
    if WorldMapFrame:IsShown() and SetMapByID then
        SetMapByID(map.row)
    end
end
