-- =====================================================================
--  DarkChaos_Brackets.lua
--  The drop-down of the Adventure Guide lists levelling brackets instead of
--  expansions: Dark Chaos goes to level 255, and each stretch of levels has a
--  land of its own. The journal opens on the bracket of the player's level.
--
--  Loaded after DarkChaos_Content.lua and DarkChaos_Instances.lua, which put
--  every instance into a bracket (JOURNALTIERXINSTANCE), and before the
--  modules that wrap the lists. The entry levels (DCJournal.entryLevels) come
--  with DarkChaos_Instances.lua from the live server.
--
--  A NEW BRACKET is one line in BRACKETS. A new instance needs its bracket's
--  id as `tier`, and a raid its place in RAID_ORDER.
-- =====================================================================

DCJournal = DCJournal or {}

-- JOURNALINSTANCE field indices (mirror Custom_EncounterJournal.lua)
local F_NAME, F_MAPID, F_ORDER, F_FLAGS, F_ID = 1, 7, 9, 10, 11
local FLAG_RAID, FLAG_HIDE_DIFFICULTY = 16, 64

-- id, first level, name, look (a row of EJ_TIER_DATA: 1 Classic, 2 Burning Crusade, 3 Wrath of the Lich King,
-- 4 Cataclysm, 5 Mists of Pandaria, 6 Warlords of Draenor, 7 Legion). 68, 70 and 72 are the base data's own ids.
local BRACKETS = {
    { 68, 1,   "Classic (1-60)",               1 },
    { 70, 60,  "Outland (60-70)",              2 },
    { 72, 70,  "Northrend (70-80)",            3 },
    { 80, 80,  "The Sundered Wilds (80-130)",  6 },
    { 81, 130, "The Fallen Kingdom (130-160)", 1 },
    { 82, 160, "Uldum (160-170)",              4 },
    { 83, 170, "Twilight Highlands (170-190)", 4 },
    { 84, 190, "Pandaria (190-230)",           5 },
    { 85, 230, "Broken Isles (230-255)",       7 },
}

-- Raids of one bracket in the order they are played; their entry levels are nearly all the same. Map ids.
local RAID_ORDER = {
    409, 469, 309, 509, 531,                        -- Classic
    532, 565, 544, 548, 550, 534, 564, 568, 580,    -- Outland
    533, 615, 616, 624, 603, 649, 249, 631, 724,    -- Northrend
    2296, 819, 824,                                 -- The Sundered Wilds
    2921,                                           -- The Fallen Kingdom
    754,                                            -- Uldum
    669, 671,                                       -- Twilight Highlands
    1008, 1009, 996, 1098, 1136,                    -- Pandaria
    1520, 1648, 1530, 1676, 1712,                   -- Broken Isles
}

local RAID_RANK = {}
for rank, mapID in ipairs(RAID_ORDER) do RAID_RANK[mapID] = rank end

DCJournal.entryLevels = DCJournal.entryLevels or {}
DCJournal.tierStyles = {}

-- ---------------------------------------------------------------------
--  The list of the drop-down
-- ---------------------------------------------------------------------

do
    local known, others = {}, {}
    for _, bracket in ipairs(BRACKETS) do known[bracket[1]] = true end
    for _, tier in ipairs(JOURNALTIER) do
        if not known[tier[1]] then others[#others + 1] = tier end
    end
    for index = #JOURNALTIER, 1, -1 do JOURNALTIER[index] = nil end

    for index, bracket in ipairs(BRACKETS) do
        JOURNALTIER[index] = { bracket[1], bracket[3] }
        DCJournal.tierStyles[bracket[1]] = bracket[4]
    end
    for _, tier in ipairs(others) do JOURNALTIER[#JOURNALTIER + 1] = tier end
end

-- Index of the bracket a player of this level is in. At 60, 70, 80 ... the next one starts.
function DCJournal.GetTierIndexForLevel(level)
    level = tonumber(level) or 1
    local found = 1
    for index, bracket in ipairs(BRACKETS) do
        if level >= bracket[2] then found = index end
    end
    return found
end

function DCJournal.GetPlayerTierIndex()
    return DCJournal.GetTierIndexForLevel(UnitLevel("player"))
end

-- The base data gives the raid Trial of the Crusader (map 649) the name of the dungeon next to it.
if JOURNALINSTANCE[757] and JOURNALINSTANCE[757][F_MAPID] == 649 then
    JOURNALINSTANCE[757][F_NAME] = "Trial of the Crusader"
end

-- ---------------------------------------------------------------------
--  Entry levels and the order of the tiles
-- ---------------------------------------------------------------------

local function Levels(data)
    return data and DCJournal.entryLevels[data[F_MAPID]]
end

-- Level needed to enter: on the given difficulty, else on the first one the instance has. Nil when unknown.
function DCJournal.GetEntryLevel(instanceID, difficultyID)
    local levels = Levels(JOURNALINSTANCE[instanceID])
    if not levels then return nil end
    if difficultyID and levels[difficultyID] then return levels[difficultyID] end
    for id = 1, 4 do
        if levels[id] then return levels[id] end
    end
    return nil
end

local function IsRaid(data)
    return bit.band(data[F_FLAGS], FLAG_RAID) == FLAG_RAID
end

-- The raids of Classic and Outland have one size and one mode here: no choice between 10 and 25, Normal and Heroic.
for _, data in pairs(JOURNALINSTANCE) do
    local levels = Levels(data)
    if levels and IsRaid(data) and levels[1] and not (levels[2] or levels[3] or levels[4]) then
        data[F_FLAGS] = bit.bor(data[F_FLAGS], FLAG_HIDE_DIFFICULTY)
    end
end

-- Dungeons by entry level, raids as they are played.
function DCJournal.InstanceSortsBefore(a, b)
    if a[F_ID] == b[F_ID] then return false end
    if IsRaid(a) and IsRaid(b) then
        local rankA = RAID_RANK[a[F_MAPID]] or #RAID_ORDER + 1
        local rankB = RAID_RANK[b[F_MAPID]] or #RAID_ORDER + 1
        if rankA ~= rankB then return rankA < rankB end
    end
    local levelA = DCJournal.GetEntryLevel(a[F_ID]) or 0
    local levelB = DCJournal.GetEntryLevel(b[F_ID]) or 0
    if levelA ~= levelB then return levelA < levelB end
    if a[F_NAME] ~= b[F_NAME] then return a[F_NAME] < b[F_NAME] end
    return a[F_ID] < b[F_ID]
end

-- ---------------------------------------------------------------------
--  The level on a tile, and its tooltip
-- ---------------------------------------------------------------------

local MYTHICPLUS_TAB_ID = 6 -- DarkChaos_MythicPlus.lua
local PARTY_MODES = { "Normal", "Heroic", "Mythic" }
local RAID_MODES = { "10 Normal", "25 Normal", "10 Heroic", "25 Heroic" }

local function ModeName(data, difficultyID)
    local own = DCJournal.difficulties and DCJournal.difficulties[data[F_ID]]
    if own then return own[difficultyID] and own[difficultyID].prefix end
    return (IsRaid(data) and RAID_MODES or PARTY_MODES)[difficultyID]
end

local function LevelColor(level)
    if (UnitLevel("player") or 0) >= level then return 1, 0.82, 0 end
    return 1, 0.3, 0.2
end

-- Called for each tile of the instance grid.
function DCJournal.UpdateTile(button)
    local mythicPlus = EncounterJournal and EncounterJournal.dcActiveTab == MYTHICPLUS_TAB_ID
    local level = DCJournal.GetEntryLevel(button.instanceID, mythicPlus and 3 or nil)
    if not level then
        button.range:Hide()
        return
    end
    button.range:SetText("Level " .. level)
    button.range:SetTextColor(LevelColor(level))
    button.range:Show()
end

-- The entry level of every mode: { { name, level }, ... }, or one row without a name when they are all the same.
function DCJournal.GetEntryRows(instanceID)
    local data = JOURNALINSTANCE[instanceID]
    local levels = Levels(data)
    if not levels then return {} end

    local rows, same = {}, true
    for id = 1, 4 do
        local name = levels[id] and ModeName(data, id)
        if name then
            rows[#rows + 1] = { name, levels[id] }
            if levels[id] ~= rows[1][2] then same = false end
        end
    end
    if same then
        local level = DCJournal.GetEntryLevel(instanceID)
        rows = level and { { nil, level } } or {}
    end
    return rows
end

function DCJournal.ShowTileTooltip(button)
    local rows = DCJournal.GetEntryRows(button.instanceID)
    if #rows == 0 then return false end

    GameTooltip:SetOwner(button, "ANCHOR_RIGHT")
    GameTooltip:SetText(button.tooltipTitle or "", 1, 1, 1)
    for _, row in ipairs(rows) do
        local text = row[1] and (row[1] .. ": level " .. row[2]) or ("Entry level " .. row[2])
        GameTooltip:AddLine(text, LevelColor(row[2]))
    end
    GameTooltip:Show()
    return true
end
