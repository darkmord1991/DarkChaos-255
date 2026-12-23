-- DC-MythicPlus/UI/RaidTab.lua
-- Raid list of the Group Finder

local addonName = "DC-MythicPlus"
local namespace = _G.DCMythicPlusHUD or {}
_G.DCMythicPlusHUD = namespace

local GF = namespace.GroupFinder
if not GF then return end

-- =====================================================================
-- Raid Data
-- =====================================================================

-- Raid list - populated from server or fallback to defaults
local RAID_LIST = {}
local raidListLoaded = false
local raidListRequested = false

-- Era constants
local ERA_CLASSIC = 0
local ERA_TBC = 1
local ERA_WOTLK = 2
local ERA_CATA = 3  -- client-side only: the server sends Cata maps as 2, GF:InstanceExpansion regroups them

-- Default raid data with proper era and difficulty info
-- Difficulty ranges: minDiff to maxDiff
--   Classic: 0 = 40-man (or 20-man for ZG/AQ20)
--   TBC: 0 = 10-man, 1 = 25-man
--   WotLK and Cataclysm: 0 = 10N, 1 = 25N, 2 = 10H, 3 = 25H
local DEFAULT_RAIDS = {
    -- Classic Raids
    { id = 101, name = "Molten Core", mapId = 409, era = ERA_CLASSIC, bosses = 10, minDiff = 0, maxDiff = 0 },
    { id = 102, name = "Blackwing Lair", mapId = 469, era = ERA_CLASSIC, bosses = 8, minDiff = 0, maxDiff = 0 },
    { id = 103, name = "Temple of Ahn'Qiraj", mapId = 531, era = ERA_CLASSIC, bosses = 9, minDiff = 0, maxDiff = 0 },
    { id = 104, name = "Ruins of Ahn'Qiraj", mapId = 509, era = ERA_CLASSIC, bosses = 6, minDiff = 0, maxDiff = 0 },
    { id = 105, name = "Zul'Gurub", mapId = 309, era = ERA_CLASSIC, bosses = 10, minDiff = 0, maxDiff = 0 },
    
    -- TBC Raids
    { id = 201, name = "Karazhan", mapId = 532, era = ERA_TBC, bosses = 12, minDiff = 0, maxDiff = 0 },
    { id = 202, name = "Gruul's Lair", mapId = 565, era = ERA_TBC, bosses = 2, minDiff = 1, maxDiff = 1 },
    { id = 203, name = "Magtheridon's Lair", mapId = 544, era = ERA_TBC, bosses = 1, minDiff = 1, maxDiff = 1 },
    { id = 204, name = "Serpentshrine Cavern", mapId = 548, era = ERA_TBC, bosses = 6, minDiff = 1, maxDiff = 1 },
    { id = 205, name = "Tempest Keep", mapId = 550, era = ERA_TBC, bosses = 4, minDiff = 1, maxDiff = 1 },
    { id = 206, name = "Mount Hyjal", mapId = 534, era = ERA_TBC, bosses = 5, minDiff = 1, maxDiff = 1 },
    { id = 207, name = "Black Temple", mapId = 564, era = ERA_TBC, bosses = 9, minDiff = 1, maxDiff = 1 },
    { id = 208, name = "Zul'Aman", mapId = 568, era = ERA_TBC, bosses = 6, minDiff = 0, maxDiff = 0 },
    { id = 209, name = "Sunwell Plateau", mapId = 580, era = ERA_TBC, bosses = 6, minDiff = 1, maxDiff = 1 },
    
    -- WotLK Raids
    { id = 301, name = "Naxxramas", mapId = 533, era = ERA_WOTLK, bosses = 15, minDiff = 0, maxDiff = 1 },
    { id = 302, name = "Obsidian Sanctum", mapId = 615, era = ERA_WOTLK, bosses = 1, minDiff = 0, maxDiff = 1 },
    { id = 303, name = "Eye of Eternity", mapId = 616, era = ERA_WOTLK, bosses = 1, minDiff = 0, maxDiff = 1 },
    { id = 304, name = "Vault of Archavon", mapId = 624, era = ERA_WOTLK, bosses = 4, minDiff = 0, maxDiff = 1 },
    { id = 305, name = "Ulduar", mapId = 603, era = ERA_WOTLK, bosses = 14, minDiff = 0, maxDiff = 1 },
    { id = 306, name = "Trial of the Crusader", mapId = 649, era = ERA_WOTLK, bosses = 5, minDiff = 0, maxDiff = 3 },
    { id = 307, name = "Onyxia's Lair", mapId = 249, era = ERA_WOTLK, bosses = 1, minDiff = 0, maxDiff = 1 },
    { id = 308, name = "Icecrown Citadel", mapId = 631, era = ERA_WOTLK, bosses = 12, minDiff = 0, maxDiff = 3 },
    { id = 309, name = "Ruby Sanctum", mapId = 724, era = ERA_WOTLK, bosses = 1, minDiff = 0, maxDiff = 3 },

    -- Cataclysm Raids
    { id = 401, name = "Blackwing Descent", mapId = 669, era = ERA_CATA, bosses = 6, minDiff = 0, maxDiff = 3 },
    { id = 402, name = "The Bastion of Twilight", mapId = 671, era = ERA_CATA, bosses = 5, minDiff = 0, maxDiff = 3 },
    { id = 403, name = "Throne of the Four Winds", mapId = 754, era = ERA_CATA, bosses = 2, minDiff = 0, maxDiff = 3 },
}

-- Initialize raid list
local function InitializeRaidList()
    if raidListLoaded then return end
    for _, r in ipairs(DEFAULT_RAIDS) do
        -- The server identifies raids by mapId (SMSG_RAID_LIST sends id ==
        -- mapId). Normalize the fallback catalog to the same scheme so a
        -- listing created before the server list arrives doesn't store a
        -- bogus synthetic id.
        r.id = r.mapId
        table.insert(RAID_LIST, r)
    end
    raidListLoaded = true
end

-- Request raid list from server
local function RequestRaidList()
    if raidListRequested then return end
    raidListRequested = true
    
    local DC = rawget(_G, "DCAddonProtocol")
    if DC and DC.GroupFinder and DC.GroupFinder.GetRaidList then
        DC.GroupFinder.GetRaidList()
        GF.Print("Requesting raid list from server...")
    else
        InitializeRaidList()
    end
end

-- Update raid list from server data
function GF:UpdateRaidList(raidData)
    if not raidData or type(raidData) ~= "table" then
        InitializeRaidList()
        return
    end
    
    wipe(RAID_LIST)
    for _, r in ipairs(raidData) do
        local mapId = r.mapId or r.map_id or 0
        table.insert(RAID_LIST, {
            id = r.id or 0,
            name = r.name or "Unknown",
            mapId = mapId,
            era = GF:InstanceExpansion(mapId, r.era or ERA_WOTLK),
            bosses = r.bosses or 0,
            minDiff = r.minDiff or r.min_diff or 0,
            maxDiff = r.maxDiff or r.max_diff or 0,
            -- Set for a single-size raid (Timbermaw Hold, Emerald Sanctum: 20): Normal/Heroic/Mythic at 0/1/2.
            tierSize = tonumber(r.tierSize),
        })
    end
    -- The server sorts by its own expansion; the Cataclysm regrouping above needs a re-sort.
    table.sort(RAID_LIST, function(a, b)
        if a.era ~= b.era then return a.era < b.era end
        if a.name ~= b.name then return a.name < b.name end
        return (tonumber(a.mapId) or 0) < (tonumber(b.mapId) or 0)
    end)

    raidListLoaded = true
    GF.Print("Raid list updated: " .. #RAID_LIST .. " raids from server")
end

-- Expose the raid catalog (id/name/mapId/era/bosses/minDiff/maxDiff) so the
-- matchmaking queue picker can build raid+difficulty rows. Falls back to the
-- built-in defaults and kicks off a server refresh if nothing is loaded yet.
function GF:GetRaidCatalog()
    if #RAID_LIST == 0 then
        InitializeRaidList()
        RequestRaidList()
    end
    return RAID_LIST
end

-- Initialize
InitializeRaidList()

GF.Print("Raid list module loaded")
