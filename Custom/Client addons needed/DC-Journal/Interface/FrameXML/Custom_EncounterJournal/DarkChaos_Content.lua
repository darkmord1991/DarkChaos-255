-- =====================================================================
--  DarkChaos_Content.lua
--  Dark Chaos custom Encounter Journal content & overrides.
--
--  THIS is the place to add Dark Chaos dungeons, raids, bosses, abilities
--  and loot. It loads AFTER the (translated, Blizzard-content) base data,
--  so everything here ADDS TO or OVERRIDES the base tables without editing
--  the upstream files -- keeping re-translation / upstream merges clean.
--
--  Use the DCJournal.* helpers below; scroll to the bottom for a worked
--  example you can copy. Field layouts mirror the base data exactly.
-- =====================================================================

DCJournal = DCJournal or {}

-- Make sure the base tables exist even if load order ever changes.
JOURNALINSTANCE          = JOURNALINSTANCE          or {}
JOURNALENCOUNTER         = JOURNALENCOUNTER         or {}
JOURNALENCOUNTERCREATURE = JOURNALENCOUNTERCREATURE or {}
JOURNALENCOUNTERITEM     = JOURNALENCOUNTERITEM     or {}
JOURNALENCOUNTERSECTION  = JOURNALENCOUNTERSECTION  or {}
JOURNALTIER              = JOURNALTIER              or {}
JOURNALTIERXINSTANCE     = JOURNALTIERXINSTANCE     or {}
EJ_LOOTJOURNAL_DATA      = EJ_LOOTJOURNAL_DATA      or {}

-- Instances shown under the "Open World" content tab (world bosses, etc.),
-- in registration order. Populated by AddInstance({ openWorld = true }).
DCJournal.openWorldInstances = DCJournal.openWorldInstances or {}

-- Per-instance difficulty sets, for instances that do not fit the stock
-- 5 / 10 / 25 + Normal/Heroic layout hardcoded in Custom_EncounterJournal.lua.
-- Populated by AddInstance({ difficulties = ... }); consumed by
-- DarkChaos_Difficulty.lua. [instanceID] = { entry, ... }
DCJournal.difficulties = DCJournal.difficulties or {}

-- Register a difficulty set. `players` is the raid/party size, `labels` the
-- modes in MapDifficulty order -- so labels[i] is the mode the server calls
-- Difficulty i-1, which the client reports as difficultyID i.
--
-- The mask is positional (1, 2, 4, ...). All DC encounter and loot rows carry
-- difficultyMask -1 ("every difficulty"), so the masks only ever have to be
-- distinct, never to match a Blizzard value.
function DCJournal.SetDifficulties(instanceID, players, labels)
    local isRaid = players > 5
    local list = {}
    for i, label in ipairs(labels) do
        list[i] = {
            size           = tostring(players),
            players        = players,
            prefix         = label,
            -- Stock shows "(25) Heroic" for raids and bare "Heroic" for 5-player.
            label          = isRaid and string.format("(%d) %s", players, label) or label,
            difficultyID   = i,
            difficultyMask = 2 ^ (i - 1),
        }
    end
    DCJournal.difficulties[instanceID] = list
end

local FLAG_INSTANCE_ISRAID         = 16
local FLAG_INSTANCE_HIDE_DIFFICULTY = 64

local function default(v, d)
    if v == nil then return d end
    return v
end

-- Register (or rename) a tier shown in the top-right dropdown.
-- The tiers are the levelling brackets of DarkChaos_Brackets.lua, which loads later; a new bracket belongs there.
function DCJournal.SetTier(tierID, name)
    for _, t in ipairs(JOURNALTIER) do
        if t[1] == tierID then t[2] = name return end
    end
    table.insert(JOURNALTIER, { tierID, name })
end

-- Add (or replace) an instance and map it to a tier.
-- opts = {
--   id, tier, name, lore,
--   buttonIcon, smallIcon, background, loreBackground,   -- texture paths
--   mapID, areaID, worldMapAreaID, order, isRaid, hideDifficulty,
-- }
function DCJournal.AddInstance(opts)
    local flags = 0
    if opts.isRaid then flags = flags + FLAG_INSTANCE_ISRAID end
    if opts.hideDifficulty then flags = flags + FLAG_INSTANCE_HIDE_DIFFICULTY end

    JOURNALINSTANCE[opts.id] = {
        opts.name,                              -- 1  name
        opts.lore or "",                        -- 2  description
        opts.buttonIcon or "",                  -- 3  button icon
        opts.smallIcon or "",                   -- 4  small button icon
        opts.background or "",                  -- 5  background
        opts.loreBackground or "",              -- 6  lore background
        default(opts.mapID, 0),                 -- 7  map id
        default(opts.areaID, 0),                -- 8  area id
        default(opts.order, 0),                 -- 9  order index
        flags,                                  -- 10 flags
        opts.id,                                -- 11 instance id
        default(opts.worldMapAreaID, 0),        -- 12 world map area id
    }
    -- An open-world instance is reached via the "Open World" tab, not a tier,
    -- so it is intentionally NOT added to JOURNALTIERXINSTANCE (keeps it out of
    -- the normal Dungeon/Raid lists).
    if opts.openWorld then
        table.insert(DCJournal.openWorldInstances, opts.id)
    elseif opts.tier then
        JOURNALTIERXINSTANCE[opts.id] = opts.tier
    end

    -- opts.difficulties = { players = 20, modes = { "Normal", "Heroic", "Mythic" } }
    if opts.difficulties then
        DCJournal.SetDifficulties(opts.id, opts.difficulties.players, opts.difficulties.modes)
    end
end

-- Add a boss/encounter to an instance.
-- opts = { id, name, lore, firstSectionID, order, mapX, mapY,
--          floorIndex, worldMapAreaID, difficultyMask }
function DCJournal.AddBoss(instanceID, opts)
    JOURNALENCOUNTER[instanceID] = JOURNALENCOUNTER[instanceID] or {}
    table.insert(JOURNALENCOUNTER[instanceID], {
        opts.id,                                -- 1  encounter id
        opts.name,                              -- 2  name
        opts.lore or "",                        -- 3  description
        default(opts.mapX, 0),                  -- 4  map x
        default(opts.mapY, 0),                  -- 5  map y
        default(opts.floorIndex, 0),            -- 6  floor index
        default(opts.worldMapAreaID, 0),        -- 7  world map area id
        default(opts.firstSectionID, 0),        -- 8  first section id
        instanceID,                             -- 9  instance id
        default(opts.difficultyMask, -1),       -- 10 difficulty mask
        0,                                      -- 11 flags
        default(opts.order, #JOURNALENCOUNTER[instanceID] + 1), -- 12 order
    })
end

-- Add the 3D model entry shown on a boss's Model tab.
-- opts = { name, creatureDisplayID, icon, order, id, creatureEntry }
function DCJournal.AddBossModel(encounterID, opts)
    JOURNALENCOUNTERCREATURE[encounterID] = JOURNALENCOUNTERCREATURE[encounterID] or {}
    table.insert(JOURNALENCOUNTERCREATURE[encounterID], {
        opts.name,                              -- 1 name
        opts.subname or "",                     -- 2 (sub)title
        default(opts.creatureDisplayID, 0),     -- 3 creature display id
        opts.icon or "",                        -- 4 icon
        encounterID,                            -- 5 encounter id
        default(opts.order, 0),                 -- 6 order index
        default(opts.id, 0),                    -- 7 id
        default(opts.creatureEntry, 0),         -- 8 creature entry
    })
    -- The 3D model tab resolves a creature ENTRY -> display id via CreaturesCache.
    -- Custom creatures aren't in that cache, so register them here (entry -> display)
    -- or the model preview comes up empty.
    if CreaturesCache and opts.creatureEntry and opts.creatureDisplayID and opts.creatureDisplayID > 0 then
        CreaturesCache[opts.creatureEntry] = CreaturesCache[opts.creatureEntry]
            or { opts.creatureDisplayID, opts.name or "", "" }
    end
end

-- Add an ability/overview section (the entries under Abilities/Overview).
-- opts = { id, name, description, creatureDisplayID, descriptionSpellID,
--          iconSpellID, encounterID, nextSectionID, subSectionID,
--          parentSectionID, flags, iconFlags, order, type, difficultyMask,
--          creatureEntry }
function DCJournal.AddAbility(opts)
    JOURNALENCOUNTERSECTION[opts.id] = {
        opts.id,                                -- 1  section id
        opts.name,                              -- 2  name
        opts.description or "",                 -- 3  description
        default(opts.creatureDisplayID, 0),     -- 4  creature display id
        default(opts.descriptionSpellID, 0),    -- 5  description spell id
        default(opts.iconSpellID, 0),           -- 6  icon spell id
        default(opts.encounterID, 0),           -- 7  encounter id
        default(opts.nextSectionID, 0),         -- 8  next section id
        default(opts.subSectionID, 0),          -- 9  sub section id
        default(opts.parentSectionID, 0),       -- 10 parent section id
        default(opts.flags, 0),                 -- 11 flags
        default(opts.iconFlags, 0),             -- 12 icon flags
        default(opts.order, 0),                 -- 13 order index
        default(opts.type, 2),                  -- 14 type
        default(opts.difficultyMask, -1),       -- 15 difficulty mask
        default(opts.creatureEntry, 0),         -- 16 creature entry
    }
end

-- Add a single loot item dropped by an encounter (shown on the boss Loot tab).
-- opts (optional) = { difficultyMask, factionMask, flags, id, classMask }
function DCJournal.AddLoot(encounterID, itemID, opts)
    opts = opts or {}
    JOURNALENCOUNTERITEM[encounterID] = JOURNALENCOUNTERITEM[encounterID] or {}
    table.insert(JOURNALENCOUNTERITEM[encounterID], {
        itemID,                                 -- 1 item entry
        encounterID,                            -- 2 encounter id
        default(opts.difficultyMask, -1),       -- 3 difficulty mask
        default(opts.factionMask, -1),          -- 4 faction mask
        default(opts.flags, 0),                 -- 5 flags
        default(opts.id, 0),                    -- 6 id
        default(opts.classMask, -1),            -- 7 class mask
    })
end

-- Add an item set to the Loot Journal (the Item Sets browser).
-- opts = { name, itemLevel, tierLabel, source, classID, specFlags,
--          isPVP, items = {itemID, ...}, faction = LOOTJOURNAL_FACTION_* }
function DCJournal.AddLootSet(opts)
    table.insert(EJ_LOOTJOURNAL_DATA, {
        opts.name,                              -- 1 set name
        default(opts.itemLevel, 0),             -- 2 item level
        opts.tierLabel or "",                   -- 3 tier label
        opts.source or "",                      -- 4 source description
        default(opts.classID, 0),               -- 5 class id
        default(opts.specFlags, 0),             -- 6 spec flags
        opts.isPVP and 1 or 0,                  -- 7 isPVP
        opts.items or {},                       -- 8 item ids
        default(opts.faction, LOOTJOURNAL_FACTION_NEUTRAL), -- 9 faction
    })
end

-- Hide / remove an instance from the journal (e.g. an upstream one you don't run).
function DCJournal.RemoveInstance(instanceID)
    JOURNALINSTANCE[instanceID]  = nil
    JOURNALTIERXINSTANCE[instanceID] = nil
    JOURNALENCOUNTER[instanceID] = nil
end

-- =====================================================================
--  CloneInstance -- for a DC map that is a CLONE of a Blizzard instance
--
--  Stratholme 821, Scholomance 822 and Naxxramas 2921 are copies of real
--  dungeons on private map ids. Their bosses, ability text, spell icons,
--  models and (where the loot tables were inherited too) drops are already in
--  the translated base data -- re-typing 41 bosses by hand would be strictly
--  worse data, not better.
--
--  So: deep-copy the source instance's encounters, sections, creatures and
--  items under fresh ids in the DC band, then repoint every cross-reference.
--  The base instance is untouched; only new keys are written.
--
--  WHAT MUST BE OVERRIDDEN, not copied:
--    * mapID          -- the whole point is that this is a different map
--    * worldMapAreaID -- the source's points at the STOCK map's world map, so
--                        the boss pins would land on the wrong zone. Forced 0
--                        (no pin) unless the caller supplies the clone's own.
--    * name           -- two entries called "Stratholme" in one tier is not a
--                        journal, it is a coin flip.
--  Icons/backgrounds ARE copied: the clone loads the same WMO, so it is the
--  same building and the same art is correct.
--
--  opts = every AddInstance option, plus:
--    copyLoot = false  -- skip the source's item lists (use when the clone's
--                         loot tables are its own -- Naxx-160 is not Naxx-25)
--    copyAbilities = false -- skip the source's ability text and models (use
--                         when the fights differ; see SetClonedBoss below)
--  Returns a { ["Boss Name"] = newEncounterID } map, so a caller can attach
--  its own loot afterwards, or nil if the base data is missing.
-- =====================================================================

-- Sections keyed by the encounter they belong to. JOURNALENCOUNTERSECTION is
-- one flat id-keyed table of several thousand rows, so this is built once and
-- shared rather than walked per clone. It only ever indexes BASE data: lookups
-- are always by a SOURCE encounter id, never by one this file just created.
local sectionsByEncounter

local function SectionsForEncounter(encounterID)
    if not sectionsByEncounter then
        sectionsByEncounter = {}
        for id, row in pairs(JOURNALENCOUNTERSECTION) do
            local enc = row[7]
            if enc and enc ~= 0 then
                local list = sectionsByEncounter[enc]
                if not list then
                    list = {}
                    sectionsByEncounter[enc] = list
                end
                list[#list + 1] = id
            end
        end
        -- pairs() order is undefined; sorting keeps the allocated clone ids
        -- reproducible from one session to the next, which matters when
        -- something has to be debugged by id.
        for _, list in pairs(sectionsByEncounter) do
            table.sort(list)
        end
    end
    return sectionsByEncounter[encounterID] or {}
end

local function CloneWarn(message)
    if DEFAULT_CHAT_FRAME then
        DEFAULT_CHAT_FRAME:AddMessage("|cffff2020DC-Journal:|r " .. message)
    end
end

function DCJournal.CloneInstance(sourceID, opts)
    local src     = JOURNALINSTANCE[sourceID]
    local srcEncs = JOURNALENCOUNTER[sourceID]
    if not src or not srcEncs then
        -- Loud on purpose: silently returning leaves an instance in the tier
        -- list with no bosses at all, which reads as "the journal is broken".
        CloneWarn("cannot clone base instance " .. tostring(sourceID) .. " -- not in the base data.")
        return nil
    end

    -- One counter for encounters and sections both. They live in different
    -- tables so they could overlap safely, but a single run of ids makes a
    -- clone trivial to recognise in a /dump.
    local nextID = opts.id + 100
    local function alloc()
        local id = nextID
        nextID = nextID + 1
        return id
    end

    local encMap, secMap = {}, {}
    for _, row in ipairs(srcEncs) do
        encMap[row[1]] = alloc()
    end
    local copyAbilities = opts.copyAbilities ~= false
    if copyAbilities then
        for _, row in ipairs(srcEncs) do
            for _, secID in ipairs(SectionsForEncounter(row[1])) do
                secMap[secID] = alloc()
            end
        end
    end

    DCJournal.AddInstance({
        id             = opts.id,
        tier           = opts.tier,
        openWorld      = opts.openWorld,
        name           = opts.name or src[1],
        lore           = opts.lore or src[2],
        buttonIcon     = opts.buttonIcon     or src[3],
        smallIcon      = opts.smallIcon      or src[4],
        background     = opts.background     or src[5],
        loreBackground = opts.loreBackground or src[6],
        mapID          = opts.mapID,
        areaID         = opts.areaID,
        order          = opts.order,
        isRaid         = opts.isRaid,
        hideDifficulty = opts.hideDifficulty,
        worldMapAreaID = opts.worldMapAreaID,
        difficulties   = opts.difficulties,
    })

    local byName = {}
    for _, enc in ipairs(srcEncs) do
        local newEnc = encMap[enc[1]]
        byName[enc[2]] = newEnc

        DCJournal.AddBoss(opts.id, {
            id             = newEnc,
            name           = enc[2],
            lore           = enc[3],
            mapX           = enc[4],
            mapY           = enc[5],
            floorIndex     = enc[6],
            worldMapAreaID = opts.worldMapAreaID or 0,
            firstSectionID = secMap[enc[8]] or 0,
            order          = enc[12],
        })

        for _, secID in ipairs(copyAbilities and SectionsForEncounter(enc[1]) or {}) do
            local s = JOURNALENCOUNTERSECTION[secID]
            DCJournal.AddAbility({
                id                 = secMap[secID],
                name               = s[2],
                description        = s[3],
                creatureDisplayID  = s[4],
                descriptionSpellID = s[5],
                iconSpellID        = s[6],
                encounterID        = newEnc,
                -- A link that does not resolve becomes 0, not a dangling id:
                -- the ability-tree walker follows these blindly.
                nextSectionID      = secMap[s[8]]  or 0,
                subSectionID       = secMap[s[9]]  or 0,
                parentSectionID    = secMap[s[10]] or 0,
                flags              = s[11],
                iconFlags          = s[12],
                order              = s[13],
                type               = s[14],
                creatureEntry      = s[16],
            })
        end

        for _, c in ipairs(copyAbilities and JOURNALENCOUNTERCREATURE[enc[1]] or {}) do
            DCJournal.AddBossModel(newEnc, {
                name              = c[1],
                subname           = c[2],
                creatureDisplayID = c[3],
                icon              = c[4],
                order             = c[6],
                id                = c[7],
                creatureEntry     = c[8],
            })
        end

        if opts.copyLoot ~= false then
            for _, item in ipairs(JOURNALENCOUNTERITEM[enc[1]] or {}) do
                DCJournal.AddLoot(newEnc, item[1], {
                    factionMask = item[4],
                    flags       = item[5],
                    classMask   = item[7],
                })
            end
        end
    end

    return byName
end

-- =====================================================================
--  WorldMapArea -> journal instance, for instances whose NAME is ambiguous.
--
--  DarkChaos_CurrentInstance.lua finds "the dungeon I am standing in" from
--  GetInstanceInfo()'s name, because 3.3.5 returns only 7 values and none of
--  them is the map id. That was unambiguous until the clones arrived: map 821
--  and map 329 are both called "Stratholme", so the name path would open the
--  stock entry every time. For Naxxramas-40 and Cataclysm Shadowfang that is
--  not a cosmetic difference -- it is the wrong loot and the wrong bosses.
--
--  Each clone map does have its OWN WorldMapArea row, which is the one thing
--  the client can still tell apart, so register it here.
--
--  Register the RAW WorldMapArea.ID. GetCurrentMapAreaID() returns that id
--  PLUS ONE (two id spaces; SetMapByID takes the raw one), and the +1 is
--  applied here so callers never have to remember which space they are in.
-- =====================================================================
DCJournal.instanceByUiMapArea = DCJournal.instanceByUiMapArea or {}

function DCJournal.RegisterInstanceWorldMapArea(worldMapAreaID, instanceID)
    DCJournal.instanceByUiMapArea[worldMapAreaID + 1] = instanceID
end

-- Attach a loot list to one boss of a cloned instance by NAME. Warns instead of
-- erroring if the base data ever renames that boss, so a bad name costs one
-- missing loot tab rather than aborting the whole file at load.
function DCJournal.AddClonedLoot(byName, bossName, items)
    local encID = byName and byName[bossName]
    if not encID then
        CloneWarn("no cloned encounter named '" .. tostring(bossName) .. "' -- loot not attached.")
        return
    end
    for _, itemID in ipairs(items) do
        DCJournal.AddLoot(encID, itemID)
    end
end

-- The loot of a hand-made page, read from the live server by _tools/dc-journal (the calls are at the end of
-- DarkChaos_Instances.lua). It replaces what the page had. `lists` = { { difficultyMask, { boss names }, { item ids } }, ... }.
-- Bosses with a common list hold the very same rows: `bosses` counts them, and the page of the instance shows each once.
function DCJournal.SetMapLoot(mapID, lists)
    local byName = {}
    for id, data in pairs(JOURNALINSTANCE) do
        if data[7] == mapID and id >= 900000 and id < 1000000 then
            for _, enc in ipairs(JOURNALENCOUNTER[id] or {}) do
                byName[enc[2]] = enc[1]
                JOURNALENCOUNTERITEM[enc[1]] = {}
            end
        end
    end
    for _, list in ipairs(lists) do
        local mask, names, items = list[1], list[2], list[3]
        local owners = {}
        for _, name in ipairs(names) do
            if byName[name] then
                owners[#owners + 1] = byName[name]
            else
                CloneWarn("no boss named '" .. tostring(name) .. "' on map " .. mapID .. " -- loot not attached.")
            end
        end
        for _, itemID in ipairs(owners[1] and items or {}) do
            local row = { itemID, owners[1], mask, -1, 0, 0, -1, bosses = #owners > 1 and #owners or nil }
            for _, encID in ipairs(owners) do table.insert(JOURNALENCOUNTERITEM[encID], row) end
        end
    end
end

-- =====================================================================
--  Dark Chaos content goes BELOW this line.
--  Uncomment & adapt the example. Use IDs well above Blizzard's range
--  (e.g. 900000+) so they never collide with base content.
-- =====================================================================

-- ---------------------------------------------------------------------
--  Giant Isles -- world bosses (shown under the "Open World" tab)
--  (creature entries / display ids / loot taken from the live DC world DB)
-- ---------------------------------------------------------------------
local GIANT_ISLES = 900100

DCJournal.AddInstance({
    id             = GIANT_ISLES,
    openWorld      = true,
    name           = "Giant Isles",
    lore           = "Off the coast of Northrend lie the Giant Isles, a primordial land where colossal beasts and the resurgent Zandalari empire wage endless war. Mighty world bosses roam its shores -- only the strongest dare hunt them.",
    buttonIcon     = "Interface\\EncounterJournal\\UI-EJ-DUNGEONBUTTON-ZulGurub",
    background     = "Interface\\EncounterJournal\\UI-EJ-BACKGROUND-ZulGurub",
    loreBackground = "Interface\\EncounterJournal\\UI-EJ-LOREBG-ZulGurub",
})

-- enc/sec ids are in the 9001xx/9002xx custom range so they never collide.
-- `icon` (where a hand-made .blp exists in the client patch) is set explicitly
-- because the fallback path -- Texture:SetPortrait(displayID), which just loads
-- a static "Interface\PORTRAITS\Portrait_model_<id>.blp" -- only has art for a
-- curated set of ids; it silently shows blank/mismatched art for the custom
-- creature ids used here (see boss-list icon investigation, 2026-07-11).
local giantIslesBosses = {
    { enc = 900110, sec = 900210, display = 500234, entry = 400100, name = "Oondasta", icon = "Oondasta",
      lore = "The colossal devilsaur Oondasta, King of Dinosaurs, rampages across the Giant Isles, devouring all in its path. The Zandalari revere the beast as a living god and rally their warbands beneath its shadow." },
    { enc = 900111, sec = 900211, display = 5291, entry = 400101, name = "Thok the Bloodthirsty", icon = "Thok the Bloodthirsty",
      lore = "Thok the Bloodthirsty hunts without end, an immense primal devilsaur whose insatiable hunger leaves rivers of blood across the isles. Nothing that draws breath is safe from its jaws." },
    { enc = 900112, sec = 900212, display = 8412, entry = 400102, name = "Nalak the Storm Lord", icon = "Nalak",
      lore = "Nalak, the Storm Lord, an ancient thunder lizard wreathed in crackling lightning, soars above the Giant Isles. The Zandalari worship it as an avatar of the tempest itself." },
    { enc = 900113, sec = 900213, display = 29487, entry = 400350, name = "Ancient Terror",
      lore = "Roused from the black depths beneath the Giant Isles, the Ancient Terror is a primordial horror older than memory. It rises to crush any who would claim the island's primal power." },
    { enc = 900114, sec = 900214, display = 500008, entry = 400360, name = "Vorath the Drowned",
      lore = "Long thought lost beneath the waves, the ancient hydra Vorath the Drowned surges from the surrounding seas, lashing the shoreline with venom and tidal fury to defend its domain." },
    { enc = 900115, sec = 900215, display = 21899, entry = 400338, name = "General Rak'zor",
      lore = "General Rak'zor commands the Zandalari invasion of the Giant Isles -- a ruthless warlord who drives legions of trolls and war-beasts to conquer the islands in the name of his empire." },
    { enc = 900116, sec = 900216, display = 8053, entry = 400522, name = "Reawakened Avatar of Hakkar", icon = "Avatar of Hakkar",
      lore = "Through blood and dark ritual the Zandalari have torn an avatar of Hakkar the Soulflayer into the world. The Blood God hungers without end, and the isles run red with sacrifice in its name." },
}

for order, b in ipairs(giantIslesBosses) do
    DCJournal.AddBoss(GIANT_ISLES, {
        id             = b.enc,
        name           = b.name,
        lore           = b.lore,
        firstSectionID = b.sec,
        order          = order,
    })
    -- a type=3 (overview) section enables the boss Overview tab; the lore itself
    -- is shown from the encounter description above.
    DCJournal.AddAbility({
        id          = b.sec,
        name        = b.name,
        description = "",
        encounterID = b.enc,
        type        = 3,
    })
    DCJournal.AddBossModel(b.enc, {
        name              = b.name,
        creatureDisplayID = b.display,
        creatureEntry     = b.entry,
        icon              = b.icon and ("Interface\\EncounterJournal\\UI-EJ-BOSS-" .. b.icon) or nil,
    })
end

-- Only the Reawakened Avatar of Hakkar has a configured loot table on DC.
DCJournal.AddLoot(900116, 402021)  -- Hakkar's Eternal Seal (epic)
DCJournal.AddLoot(900116, 402016)  -- Talisman of the Blood God (rare)

-- ---------------------------------------------------------------------
--  Blackwing Descent -- Cataclysm raid downport (map 669), in the bracket
--  of the Twilight Highlands (DarkChaos_Brackets.lua). Bosses, abilities, and loot below are taken
--  from the live ported C++ AI (src/server/scripts/DC/BlackwingDescent/)
--  and the applied world DB (creature_template / reference_loot_template),
--  not generic retail trivia.
-- ---------------------------------------------------------------------
local BLACKWING_DESCENT = 900300

DCJournal.AddInstance({
    id             = BLACKWING_DESCENT,
    tier           = 83,
    isRaid         = true,
    name           = "Blackwing Descent",
    lore           = "Deep beneath Blackrock Mountain, Nefarian -- eldest son of Deathwing -- has returned to carry on the twisted work of his father's ally, the Twilight's Hammer cult. In the ruins of his old lair he forges an army of aberrations and reanimated dragonflesh, guarded by golem constructs and the elemental horror Magmaw, while his sister Onyxia stands ready at his side.",
    buttonIcon     = "Interface\\EncounterJournal\\UI-EJ-DUNGEONBUTTON-BlackwingDescent",
    smallIcon      = "Interface\\LFGFRAME\\LFGICON-BlackwingDescentRaid",
    background     = "Interface\\EncounterJournal\\UI-EJ-BACKGROUND-BlackwingDescent",
    loreBackground = "Interface\\EncounterJournal\\UI-EJ-LOREBG-BlackwingDescent",
    mapID          = 669,
    areaID         = 5788,
    worldMapAreaID = 1220,
    order          = 1,
})

-- Wires a boss's root "Overview" section (type=0 with its creature model
-- attached -- mirrors how the base WotLK bosses like Lord Marrowgar are
-- wired) plus a flat chain of ability sections. `abilities` is a list of
-- { name, description, iconSpellID }.
local function AddBWDBoss(encID, rootID, order, name, encLore, overview, display, entry, abilities)
    DCJournal.AddBoss(BLACKWING_DESCENT, {
        id             = encID,
        name           = name,
        lore           = encLore,
        firstSectionID = rootID,
        order          = order,
        worldMapAreaID = 1220,
    })
    DCJournal.AddAbility({
        id                = rootID,
        name              = name,
        description       = overview,
        creatureDisplayID = display,
        creatureEntry     = entry,
        encounterID       = encID,
        subSectionID      = rootID + 1,
        flags             = 1,
        order             = 1,
        type              = 0,
    })
    for i, a in ipairs(abilities) do
        DCJournal.AddAbility({
            id              = rootID + i,
            name            = a[1],
            description     = a[2],
            iconSpellID     = a[3] or 0,
            encounterID     = encID,
            parentSectionID = rootID,
            nextSectionID   = (i < #abilities) and (rootID + i + 1) or 0,
            order           = i,
            type            = 2,
        })
    end
    DCJournal.AddBossModel(encID, {
        name = name, creatureDisplayID = display, creatureEntry = entry,
        icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-" .. name,
    })
end

-- ---------------------------------------------------------------------
--  1. Magmaw (entry 41570) -- chained elemental worm, first line of defense
-- ---------------------------------------------------------------------
AddBWDBoss(900301, 900310, 1, "Magmaw",
    "Chained beneath the mountain by the black dragonflight, Magmaw is a colossal elemental worm driven into a permanent, mindless rage. It cannot leave its tether, but drags careless raiders into the molten rock below with its jaws, and only surfaces its vulnerable head when the raid mounts its exposed pincers and drives grappling hooks into the stone beneath it.",
    "Magmaw is a chained elemental worm and the first line of defense in Blackwing Descent.",
    32679, 41570,
    {
        { "Mangle", "Seizes a random player in its jaws and chews them for heavy repeating damage until they escape, weakening the victim's armor with Sweltering Armor.", 89773 },
        { "Massive Crash", "Moments after a Mangle, Magmaw slams onto its back, exposing its pincers so raiders can mount up and fire grappling hooks into the floor.", 88253 },
        { "Impale Self", "Once both hooks are set, Magmaw impales itself on the spikes below, exposing its head as a separate, highly vulnerable target for a short burst window.", 77907 },
        { "Magma Spit", "Spits molten rock at several random players every few seconds; if nothing is holding it in melee, it empowers itself with Molten Tantrum instead.", 78359 },
        { "Lava Spew", "A frontal breath that scorches nearby players every couple of seconds.", 77839 },
        { "Pillar of Flame", "Drops a burning pillar beneath a player standing at range, scorching the ground and heralding a fresh wave of Lava Parasites.", 77998 },
        { "Parasitic Infection", "Lava Parasites crawl from the surrounding magma to latch onto random players, inflicting an escalating wound that must be cleansed or killed off.", 77969 },
    })

DCJournal.AddLoot(900301, 59329)  -- Parasitic Bands
DCJournal.AddLoot(900301, 59328)  -- Molten Tantrum Boots
DCJournal.AddLoot(900301, 59492)  -- Akirus the Worm-Breaker
DCJournal.AddLoot(900301, 59452)  -- Crown of Burning Waters
DCJournal.AddLoot(900301, 59341)  -- Incineratus
DCJournal.AddLoot(900301, 59340)  -- Breastplate of Avenging Flame
DCJournal.AddLoot(900301, 59336)  -- Flame Pillar Leggings
DCJournal.AddLoot(900301, 59335)  -- Scorched Wormling Vest
DCJournal.AddLoot(900301, 59334)  -- Lifecycle Waistguard
DCJournal.AddLoot(900301, 59333)  -- Lava Spine
DCJournal.AddLoot(900301, 59332)  -- Symbiotic Worm
DCJournal.AddLoot(900301, 59331)  -- Leggings of Lethal Force

-- ---------------------------------------------------------------------
--  2. Omnotron Defense System -- 4 golems sharing one health pool; only
--     one is ever active while the rest recharge (entry 42186 is an
--     inert, non-combat controller and isn't fought directly)
-- ---------------------------------------------------------------------
DCJournal.AddBoss(BLACKWING_DESCENT, {
    id             = 900302,
    name           = "Omnotron Defense System",
    lore           = "Four ancient golem constructs -- Electron, Magmatron, Toxitron, and Arcanotron -- stand sentinel over the vault beneath Blackwing Descent. Only one ever wakes at a time, sharing a single reservoir of power between them, but a raid too slow to bring one down will find the rest recharging into the fight as well.",
    firstSectionID = 900330,
    order          = 2,
    worldMapAreaID = 1220,
})
DCJournal.AddAbility({
    id = 900330, name = "Omnotron Defense System",
    description = "The Omnotron Defense System is a ring of four golem constructs guarding the vault of Blackwing Descent.",
    encounterID = 900302, subSectionID = 900331, flags = 1, order = 1, type = 0,
})

local omnotronGolems = {
    { header = 900331, name = "Electron", entry = 42179, display = 32688,
      blurb = "A crackling construct that punishes players for standing too close together.",
      abilities = {
          { "Lightning Conductor", "Marks a random player with a debuff that pulses periodically, damaging them and anyone standing too close.", 79888 },
          { "Electrical Discharge", "Chain lightning that jumps between nearby players, growing stronger with each jump -- spread out to limit the chain.", 79879 },
          { "Unstable Shield", "Raises a shield that reflects Nature damage back onto anyone who keeps meleeing it -- stop attacking while it's up.", 79900 },
      } },
    { header = 900335, name = "Magmatron", entry = 42178, display = 32685,
      blurb = "A construct built around a devastating frontal flame cone and a channeled targeted blast.",
      abilities = {
          { "Acquiring Target", "Plants its feet and locks onto a random player with a channeled blast -- move away before it completes.", 79499 },
          { "Incineration Security Measure", "A recurring flame cone from its front -- stay out of its firing arc.", 79023 },
          { "Barrier", "Raises a damage-absorbing barrier; breaking it early empowers Magmatron with Backdraft, so bursting it down is a trade-off, not a free win.", 79582 },
      } },
    { header = 900339, name = "Toxitron", entry = 42180, display = 32684,
      blurb = "A construct that fixates poison bombs and lingering toxic clouds on the raid.",
      abilities = {
          { "Chemical Bomb", "Marks a random player and summons a Poison Bomb that fixates on them before bursting into a lingering poison cloud.", 80157 },
          { "Poison Protocol", "Periodically vents a self-centered poison cloud while channeling -- melee should step out at intervals.", 80053 },
          { "Poison Soaked Shell", "A shield phase that poisons anyone who keeps meleeing it, rather than reflecting damage outright.", 79835 },
      } },
    { header = 900343, name = "Arcanotron", entry = 42166, display = 32687,
      blurb = "A construct that lashes out with arcane blasts and summons power generators for the raid to destroy.",
      abilities = {
          { "Power Generator", "Regularly summons a stationary Power Generator that the raid must deal with before it overcharges.", 79624 },
          { "Arcane Annihilation", "Blasts a random player (or the whole raid at 25-plus players) with direct Arcane damage every few seconds.", 79710 },
          { "Power Conversion", "A shield phase identical in spirit to the other golems' -- melee should disengage while it's active.", 79729 },
      } },
}

for i, golem in ipairs(omnotronGolems) do
    local nextHeader = omnotronGolems[i + 1] and omnotronGolems[i + 1].header or 0
    DCJournal.AddAbility({
        id = golem.header, name = golem.name, description = golem.blurb,
        creatureDisplayID = golem.display, creatureEntry = golem.entry,
        encounterID = 900302, parentSectionID = 900330, subSectionID = golem.header + 1,
        nextSectionID = nextHeader, order = i, type = 2,
    })
    for j, a in ipairs(golem.abilities) do
        DCJournal.AddAbility({
            id = golem.header + j, name = a[1], description = a[2], iconSpellID = a[3] or 0,
            encounterID = 900302, parentSectionID = golem.header,
            nextSectionID = (j < #golem.abilities) and (golem.header + j + 1) or 0,
            order = j, type = 2,
        })
    end
    DCJournal.AddBossModel(900302, {
        name = golem.name, creatureDisplayID = golem.display, creatureEntry = golem.entry,
        icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-" .. golem.name,
    })
end

DCJournal.AddLoot(900302, 59219)  -- Power Generator Hood
DCJournal.AddLoot(900302, 63540)  -- Circuit Design Breastplate
DCJournal.AddLoot(900302, 59220)  -- Security Measure Alpha
DCJournal.AddLoot(900302, 59218)  -- Passive Resistor Spaulders
DCJournal.AddLoot(900302, 59217)  -- X-Tron Duct Tape
DCJournal.AddLoot(900302, 59216)  -- Life Force Chargers
DCJournal.AddLoot(900302, 59121)  -- Lightning Conductor Band
DCJournal.AddLoot(900302, 59120)  -- Poison Protocol Pauldrons
DCJournal.AddLoot(900302, 59117)  -- Jumbotron Power Belt
DCJournal.AddLoot(900302, 59119)  -- Voltage Source Chestguard
DCJournal.AddLoot(900302, 59118)  -- Electron Inductor Coils
DCJournal.AddLoot(900302, 59122)  -- Organic Lifeform Inverter

-- ---------------------------------------------------------------------
--  3. Maloriak (entry 41378) -- Nefarian's alchemist
-- ---------------------------------------------------------------------
AddBWDBoss(900303, 900350, 3, "Maloriak",
    "Maloriak, one of Nefarian's most devoted lieutenants, brews mutagenic elixirs in his lab to further his master's work. He drinks down Fire, Frost, and Slime concoctions in turn, wielding each one's power against the raid, before combining all three into a single volatile transformation.",
    "Maloriak is Nefarian's alchemist, mutating himself and his creations in the depths of Blackwing Descent.",
    33186, 41378,
    {
        { "Consuming Flames", "During the Fire-Imbued phase, burns a random player with a wound that grows stronger the more additional magic damage they take.", 77786 },
        { "Flash Freeze", "During the Frost-Imbued phase, encases a random player in ice, stunning them until the raid destroys the block, which shatters for damage on anyone standing close.", 77716 },
        { "Debilitating Slime", "Throws a Green Bottle into his cauldron, which erupts to knock back nearby players and coat the room in a lingering slime debuff.", 77602 },
        { "Release Aberrations", "Periodically frees caged Aberrations from the room's growth chambers to join the fight.", 77569 },
        { "Release All Minions", "At 25% health, Maloriak dumps every remaining caged creature into the fight at once before transforming.", 77991 },
        { "Magma Jets", "In his final phase, burns a spreading line of fire along his current target's facing -- the tank should keep him turned away from the raid.", 93022 },
        { "Acid Nova", "A raid-wide burst of damage roughly every 20 seconds during his final phase.", 78225 },
        { "Absolute Zero", "Chills a random player and spawns a wandering ice creature that explodes if it drifts near anyone.", 78206 },
    })

DCJournal.AddLoot(900303, 59349)  -- Belt of Arcane Storms
DCJournal.AddLoot(900303, 59354)  -- Jar of Ancient Remedies
DCJournal.AddLoot(900303, 59353)  -- Leggings of Consuming Flames
DCJournal.AddLoot(900303, 59352)  -- Flash Freeze Gauntlets
DCJournal.AddLoot(900303, 59351)  -- Legwraps of the Greatest Son
DCJournal.AddLoot(900303, 59350)  -- Treads of Flawless Creation
DCJournal.AddLoot(900303, 59348)  -- Cloak of Biting Chill
DCJournal.AddLoot(900303, 59347)  -- Mace of Acrid Death
DCJournal.AddLoot(900303, 59346)  -- Tunic of Failed Experiments
DCJournal.AddLoot(900303, 59344)  -- Dragon Bone Warhelm
DCJournal.AddLoot(900303, 59343)  -- Aberration's Leggings
DCJournal.AddLoot(900303, 59342)  -- Belt of Absolute Zero

-- ---------------------------------------------------------------------
--  4. Atramedes (entry 41442) -- blind dragon who hunts by sound
-- ---------------------------------------------------------------------
AddBWDBoss(900304, 900370, 4, "Atramedes",
    "Blinded long ago, the black dragon Atramedes now hunts entirely by sound, guarding the Athenaeum with an ever-rising cacophony of his own making. The louder the raid becomes, the more dearly it pays -- though the ancient dwarven shield statues scattered through his lair offer a dangerous chance to silence him.",
    "Atramedes is a blind black dragon who hunts the raid by sound alone.",
    34547, 41442,
    {
        { "Sonar Pulse", "A raid-wide detection pulse that raises every player's Sound level -- the higher it climbs, the more the raid suffers.", 77672 },
        { "Modulation", "Strikes all players for damage that scales with each player's own current Sound level -- staying quiet keeps this hit small.", 77612 },
        { "Noisy!", "Tags a player who has maxed their Sound level, which switches on Atramedes's raid-wide Devastation damage tick until the debuff is cleared.", 78897 },
        { "Searing Flame", "Atramedes plants himself and channels a rapid flame breath for several seconds, then accelerates his next Modulation.", 77840 },
        { "Sonic Breath", "A breath attack aimed at a random player other than the tank, who should move away from the raid before it lands.", 78075 },
        { "Resonating Clash", "Spell-clicking an Ancient Dwarven Shield slams this into Atramedes, stunning him with Vertigo and clearing the clicker's Sound -- but he lashes out with Sonic Flames the moment the stun ends.", 77611 },
        { "Roaring Flame Breath", "Roughly every 90 seconds Atramedes takes to the air and rains a chasing flame breath below, burning anyone caught in its landing zone or spawning a pursuing fire elemental if it misses.", 78221 },
    })

DCJournal.AddLoot(900304, 59312)  -- Helm of the Blind Seer
DCJournal.AddLoot(900304, 59327)  -- Kingdom's Heart
DCJournal.AddLoot(900304, 59326)  -- Bell of Enraging Resonance
DCJournal.AddLoot(900304, 59325)  -- Mantle of Roaring Flames
DCJournal.AddLoot(900304, 59324)  -- Gloves of Cacophony
DCJournal.AddLoot(900304, 59322)  -- Bracers of the Burningeye
DCJournal.AddLoot(900304, 59319)  -- Ironstar Amulet
DCJournal.AddLoot(900304, 59318)  -- Sark of the Unwatched
DCJournal.AddLoot(900304, 59317)  -- Legguards of the Unseeing
DCJournal.AddLoot(900304, 59316)  -- Battleplate of Ancient Kings
DCJournal.AddLoot(900304, 59315)  -- Boots of Vertigo
DCJournal.AddLoot(900304, 59320)  -- Themios the Darkbringer

-- ---------------------------------------------------------------------
--  5. Chimaeron (entry 43296) -- Nefarian's failed experiment
-- ---------------------------------------------------------------------
AddBWDBoss(900305, 900390, 5, "Chimaeron",
    "Chimaeron is Nefarian's grotesque, half-dead experiment, held together and sustained past its natural limits by the construct Bile-O-Tron 800. Freeing the caged Finkle Einhorn wakes them both -- and only knocking the construct offline lets the raid finish what nature never could.",
    "Chimaeron is a failed experiment of Nefarian's, kept alive by the construct Bile-O-Tron 800.",
    33308, 43296,
    {
        { "Break", "A devastating hit on Chimaeron's current target every 15 seconds or so -- the tank must be topped off before it lands.", 82881 },
        { "Double Attack", "A self-buff that lets Chimaeron's melee occasionally land a second hit; reapplied roughly every 15 seconds.", 88826 },
        { "Caustic Slime", "Seeds lingering damage pools beneath several random players every few seconds -- move off old pools and away from the tank.", 82871 },
        { "Massacre", "A raid-wide hit roughly every 30 seconds that resets his swing timer and has a rising chance to knock Bile-O-Tron 800 offline.", 82848 },
        { "Finkle's Mixture", "A shield from Bile-O-Tron 800 that keeps Chimaeron's health from dropping below a fixed floor for as long as the construct stays online.", 82705 },
        { "Feud", "While Bile-O-Tron 800 repairs itself after being knocked offline, Chimaeron is pacified for about 26 seconds -- the only window to push his health past the floor.", 88872 },
        { "Mortality", "At 20% health, Chimaeron permanently enters a harder-hitting finishing phase with Double Attack continuously active.", 82890 },
    })

DCJournal.AddLoot(900305, 59314)  -- Pip's Solution Agitator
DCJournal.AddLoot(900305, 59451)  -- Manacles of the Sleeping Beast
DCJournal.AddLoot(900305, 59355)  -- Chimaeron Armguards
DCJournal.AddLoot(900305, 59313)  -- Brackish Gloves
DCJournal.AddLoot(900305, 59311)  -- Burden of Mortality
DCJournal.AddLoot(900305, 59310)  -- Chaos Beast Bracers
DCJournal.AddLoot(900305, 59233)  -- Bile-O-Tron Nut
DCJournal.AddLoot(900305, 59225)  -- Plated Fists of Provocation
DCJournal.AddLoot(900305, 59224)  -- Heart of Rage
DCJournal.AddLoot(900305, 59223)  -- Double Attack Handguards
DCJournal.AddLoot(900305, 59221)  -- Massacre Treads
DCJournal.AddLoot(900305, 59234)  -- Quickstep Galoshes

-- ---------------------------------------------------------------------
--  6. Nefarian's End -- Onyxia (entry 41270) then Nefarian (entry 41376);
--     Lord Victor Nefarius (41379) only taunts from the sidelines and
--     never joins combat.
-- ---------------------------------------------------------------------
DCJournal.AddBoss(BLACKWING_DESCENT, {
    id             = 900306,
    name           = "Nefarian's End",
    lore           = "Lord Victor Nefarius taunts the raid from above as Nefarian, eldest son of Deathwing, is revealed at last. He wakes his sister Onyxia to test the raid before joining the fight in person, and if he survives their combined assault, lands to finish it alone.",
    firstSectionID = 900420,
    order          = 6,
    worldMapAreaID = 1220,
})
DCJournal.AddAbility({
    id = 900420, name = "Nefarian's End",
    description = "Nefarian, eldest son of Deathwing, makes his final stand alongside his sister Onyxia.",
    creatureDisplayID = 32716, creatureEntry = 41376,
    encounterID = 900306, subSectionID = 900421, flags = 1, order = 1, type = 0,
})

DCJournal.AddAbility({
    id = 900421, name = "Phase One: Onyxia",
    description = "Nefarian's sister, chained here since her defeat -- she wakes to test the raid before he lands.",
    creatureDisplayID = 32569, creatureEntry = 41270,
    encounterID = 900306, parentSectionID = 900420, subSectionID = 900422, nextSectionID = 900427, order = 1, type = 2,
})
local onyxiaAbilities = {
    { "Electrical Charge", "Onyxia builds stacking electrical charge over the course of the fight; when it caps, she unleashes it as a raid-wide burst of damage.", 78949 },
    { "Lightning Discharge", "A periodic cone breath that strikes anyone standing in front of or behind her.", 78090 },
    { "Tail Lash", "A powerful strike against anyone standing behind her.", 77827 },
    { "Shadowflame Breath", "A repeating frontal breath aimed at her current tank.", 77826 },
    { "Hail of Bones", "The instant Onyxia is engaged, Nefarian seeds the platform with bone piles that animate into skeletal warriors fighting alongside her.", 78679 },
}
for i, a in ipairs(onyxiaAbilities) do
    DCJournal.AddAbility({
        id = 900421 + i, name = a[1], description = a[2], iconSpellID = a[3] or 0,
        encounterID = 900306, parentSectionID = 900421,
        nextSectionID = (i < #onyxiaAbilities) and (900421 + i + 1) or 0,
        order = i, type = 2,
    })
end

DCJournal.AddAbility({
    id = 900427, name = "Phase Two: Nefarian",
    description = "Eldest son of Deathwing, and the true master of Blackwing Descent.",
    creatureDisplayID = 32716, creatureEntry = 41376,
    encounterID = 900306, parentSectionID = 900420, subSectionID = 900428, nextSectionID = 0, order = 2, type = 2,
})
local nefarianAbilities = {
    { "Shadowflame Barrage", "While circling overhead and untargetable, Nefarian rains repeating fire damage across the platform.", 78621 },
    { "Electrocute", "Every time Nefarian crosses a 10% health threshold, the room's Lightning Machine zaps the raid.", 81198 },
    { "Shadow of Cowardice", "Punishes any player who climbs the platform's scaffolding to avoid the fight.", 79355 },
    { "Chromatic Prototypes", "Three Chromatic Prototype constructs drop onto the platform during his aerial assault and must be destroyed while dodging the barrage.", 0 },
    { "Berserk", "If the fight runs past ten and a half minutes from Onyxia's pull, Nefarian goes berserk.", 26662 },
}
for i, a in ipairs(nefarianAbilities) do
    DCJournal.AddAbility({
        id = 900427 + i, name = a[1], description = a[2], iconSpellID = a[3] or 0,
        encounterID = 900306, parentSectionID = 900427,
        nextSectionID = (i < #nefarianAbilities) and (900427 + i + 1) or 0,
        order = i, type = 2,
    })
end

DCJournal.AddBossModel(900306, {
    name = "Onyxia", creatureDisplayID = 32569, creatureEntry = 41270,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-OnyxiaBWD",
})
DCJournal.AddBossModel(900306, {
    name = "Nefarian", creatureDisplayID = 32716, creatureEntry = 41376,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-NefarianBWD",
})

DCJournal.AddLoot(900306, 63682)  -- Helm of the Forlorn Vanquisher (tier token)
DCJournal.AddLoot(900306, 63683)  -- Helm of the Forlorn Conqueror (tier token)
DCJournal.AddLoot(900306, 63684)  -- Helm of the Forlorn Protector (tier token)
DCJournal.AddLoot(900306, 63679)  -- Reclaimed Ashkandi, Greatsword of the Brotherhood
DCJournal.AddLoot(900306, 59459)  -- Andoros, Fist of the Dragon King
DCJournal.AddLoot(900306, 59457)  -- Shadow of Dread
DCJournal.AddLoot(900306, 59454)  -- Shadowblaze Robes
DCJournal.AddLoot(900306, 59450)  -- Belt of the Blackhand
DCJournal.AddLoot(900306, 59444)  -- Akmin-Kurai, Dominion's Shield
DCJournal.AddLoot(900306, 59443)  -- Crul'korak, the Lightning's Arc
DCJournal.AddLoot(900306, 59442)  -- Rage of Ages
DCJournal.AddLoot(900306, 59441)  -- Prestor's Talisman of Machination
DCJournal.AddLoot(900306, 59356)  -- Pauldrons of the Apocalypse
DCJournal.AddLoot(900306, 59337)  -- Mantle of Nefarius
DCJournal.AddLoot(900306, 59321)  -- Belt of the Nightmare
DCJournal.AddLoot(900306, 59222)  -- Spaulders of the Scarred Lady

-- =====================================================================
--  Shared wiring helpers for the DC instances below.
--
--  AddDCBoss mirrors how the Blackwing Descent entries above (and the base
--  WotLK bosses like Lord Marrowgar) are wired: a type=0 root "Overview"
--  section carrying the creature model, then a flat chain of type=2 ability
--  sections beneath it.
--
--  AddDCGroupBoss is the Omnotron shape: ONE encounter fought as several
--  distinct NPCs, so the root gets one type=2 header per NPC and each header
--  owns its own ability chain.
--
--  In both, `abilities` is a list of { name, description, iconSpellID }.
-- =====================================================================

local function AddAbilityChain(encID, parentID, firstChildID, abilities)
    for i, a in ipairs(abilities) do
        DCJournal.AddAbility({
            id              = firstChildID + i - 1,
            name            = a[1],
            description     = a[2],
            iconSpellID     = a[3] or 0,
            encounterID     = encID,
            parentSectionID = parentID,
            nextSectionID   = (i < #abilities) and (firstChildID + i) or 0,
            order           = i,
            type            = 2,
        })
    end
end

-- opts = { encID, rootID, order, name, lore, overview, display, entry, icon,
--          abilities = {...}, loot = { itemID, ... } }
local function AddDCBoss(instanceID, opts)
    DCJournal.AddBoss(instanceID, {
        id             = opts.encID,
        name           = opts.name,
        lore           = opts.lore,
        firstSectionID = opts.rootID,
        order          = opts.order,
    })
    DCJournal.AddAbility({
        id                = opts.rootID,
        name              = opts.name,
        description       = opts.overview or "",
        creatureDisplayID = opts.display,
        creatureEntry     = opts.entry,
        encounterID       = opts.encID,
        -- A boss with no abilities of its own (Old Serra'kis) must NOT claim a
        -- child section: the ability tree walker follows the id blindly and a
        -- dangling subSectionID leaves it pointing at nothing.
        subSectionID      = (opts.abilities and #opts.abilities > 0) and (opts.rootID + 1) or 0,
        flags             = 1,
        order             = 1,
        type              = 0,
    })
    AddAbilityChain(opts.encID, opts.rootID, opts.rootID + 1, opts.abilities or {})
    -- Explicit order: EJ_GetCreatureInfo sorts the models by it, and the boss
    -- list button always draws model #1. Leaving them all at the default 0 makes
    -- an unstable sort decide which creature represents the encounter.
    DCJournal.AddBossModel(opts.encID, {
        name = opts.name, creatureDisplayID = opts.display, creatureEntry = opts.entry,
        icon = opts.icon, order = 1,
    })
    for _, itemID in ipairs(opts.loot or {}) do
        DCJournal.AddLoot(opts.encID, itemID)
    end
end

-- opts = { encID, rootID, order, name, lore, overview, icon,
--          members = { { headerID, name, blurb, display, entry, abilities }, ... },
--          loot = { itemID, ... } }
local function AddDCGroupBoss(instanceID, opts)
    DCJournal.AddBoss(instanceID, {
        id             = opts.encID,
        name           = opts.name,
        lore           = opts.lore,
        firstSectionID = opts.rootID,
        order          = opts.order,
    })
    DCJournal.AddAbility({
        id           = opts.rootID,
        name         = opts.name,
        description  = opts.overview or "",
        encounterID  = opts.encID,
        subSectionID = opts.members[1].headerID,
        flags        = 1,
        order        = 1,
        type         = 0,
    })

    for i, m in ipairs(opts.members) do
        local nextHeader = opts.members[i + 1] and opts.members[i + 1].headerID or 0
        DCJournal.AddAbility({
            id                = m.headerID,
            name              = m.name,
            description       = m.blurb or "",
            creatureDisplayID = m.display,
            creatureEntry     = m.entry,
            encounterID       = opts.encID,
            parentSectionID   = opts.rootID,
            subSectionID      = m.abilities and #m.abilities > 0 and (m.headerID + 1) or 0,
            nextSectionID     = nextHeader,
            order             = i,
            type              = 2,
        })
        AddAbilityChain(opts.encID, m.headerID, m.headerID + 1, m.abilities or {})
        if m.display then
            -- See AddDCBoss: model #1 is what the boss list button shows, so the
            -- order has to be explicit rather than left to an unstable sort.
            DCJournal.AddBossModel(opts.encID, {
                name = m.name, creatureDisplayID = m.display, creatureEntry = m.entry,
                icon = m.icon, order = i,
            })
        end
    end

    for _, itemID in ipairs(opts.loot or {}) do
        DCJournal.AddLoot(opts.encID, itemID)
    end
end

-- A boss of a clone made with copyAbilities = false: its place on the map and its
-- pin come from the source, what it does is written here. opts as in AddDCBoss
-- (without encID and order), or with `members` as in AddDCGroupBoss; `lore` only
-- where the source's text does not fit.
local function SetClonedBoss(instanceID, byName, bossName, opts)
    local encID = byName and byName[bossName]
    if not encID then
        CloneWarn("no cloned encounter named '" .. tostring(bossName) .. "' -- its abilities are missing.")
        return
    end
    for _, row in ipairs(JOURNALENCOUNTER[instanceID]) do
        if row[1] == encID then
            row[3] = opts.lore or row[3]
            row[8] = opts.rootID
        end
    end

    local list = opts.members or opts.abilities
    DCJournal.AddAbility({
        id                = opts.rootID,
        name              = bossName,
        description       = opts.overview or "",
        creatureDisplayID = opts.display,
        creatureEntry     = opts.entry,
        encounterID       = encID,
        subSectionID      = opts.members and opts.members[1].headerID or (opts.rootID + 1),
        flags             = 1,
        order             = 1,
        type              = 0,
    })
    if not opts.members then
        AddAbilityChain(encID, opts.rootID, opts.rootID + 1, list)
        DCJournal.AddBossModel(encID, {
            name = bossName, creatureDisplayID = opts.display, creatureEntry = opts.entry,
            icon = opts.icon, order = 1,
        })
        return
    end

    for i, m in ipairs(list) do
        DCJournal.AddAbility({
            id                = m.headerID,
            name              = m.name,
            description       = m.blurb or "",
            creatureDisplayID = m.display,
            creatureEntry     = m.entry,
            encounterID       = encID,
            parentSectionID   = opts.rootID,
            subSectionID      = m.headerID + 1,
            nextSectionID     = list[i + 1] and list[i + 1].headerID or 0,
            order             = i,
            type              = 2,
        })
        AddAbilityChain(encID, m.headerID, m.headerID + 1, m.abilities)
        DCJournal.AddBossModel(encID, {
            name = m.name, creatureDisplayID = m.display, creatureEntry = m.entry,
            icon = m.icon, order = i,
        })
    end
end

-- The DC Item Upgrade Token (300311) drops from every boss in every custom
-- instance below. Listing it seven times per raid would drown the actual gear,
-- so it is deliberately left off the per-boss loot lists.

-- ---------------------------------------------------------------------
--  Timbermaw Hold -- map 819, 20-player raid, Dark Chaos tier.
--  Turtle WoW's own raid, ported from tortoise-wow's world data
--  (Custom/TimbermawHold/tortoise_port): Turtle's creatures, spawns, loot
--  and quests, re-scaled to level 130. Turtle shipped no AI, so the ability
--  kits below are the live encounter scripts in
--  src/server/scripts/DC/TimbermawHold/, not Turtle's.
--  No hand-made art: the nightmare-corrupted woodland set from Darkheart
--  Thicket is reused (a missing .blp renders as a green/black block).
-- ---------------------------------------------------------------------
local TIMBERMAW_HOLD = 901000

DCJournal.AddInstance({
    id             = TIMBERMAW_HOLD,
    tier           = 80,
    isRaid         = true,
    name           = "Timbermaw Hold",
    lore           = "The deep hold of the Timbermaw has fallen to the Withermaw -- furbolgs of the tribe's own blood, twisted by the Emerald Nightmare and by the satyrs of the Foulheart who carried it in. Four braziers of corruption now burn in the hold, each kept by one of its fallen guardians, and while they burn the Barrier of Ursol stays sealed. Past it, in the room above the tunnels, the demigod Ursol dreams the Nightmare into the whole tribe.",
    buttonIcon     = "Interface\\EncounterJournal\\UI-EJ-DUNGEONBUTTON-DarkheartThicket",
    background     = "Interface\\EncounterJournal\\UI-EJ-BACKGROUND-DarkheartThicket",
    loreBackground = "Interface\\EncounterJournal\\UI-EJ-LOREBG-DarkheartThicket",
    mapID          = 819,
    order          = 2,
    difficulties   = { players = 20, modes = { "Normal", "Heroic", "Mythic" } },
})

-- Karrsh, Rotgrowl and Kodiak, Kronn and Partath share this drop.
local TIMBERMAW_SHARED_LOOT = { 410277, 410278, 410285, 410286, 410287, 410288, 410289, 410290 }

local function TimbermawLoot(own)
    local loot = {}
    for _, itemID in ipairs(own) do loot[#loot + 1] = itemID end
    for _, itemID in ipairs(TIMBERMAW_SHARED_LOOT) do loot[#loot + 1] = itemID end
    return loot
end

AddDCBoss(TIMBERMAW_HOLD, {
    encID = 901001, rootID = 901100, order = 1,
    name = "Karrsh the Sentinel", display = 4010003, entry = 4010001,
    lore = "Karrsh kept the hold's gate when it still belonged to the Timbermaw, and he keeps the Brazier of Corruption beside it now. Its flame goes out when he falls.",
    overview = "A melee guardian and the first brazier. Halfway down he calls two Withermaw Shadowkeepers, and below 30% he enrages.",
    abilities = {
        { "Cleave", "A wide swing every 8 to 10 seconds that carries into anyone beside the tank.", 15284 },
        { "Mortal Strike", "A heavy blow on his target every 15 seconds that halves the healing they receive.", 16856 },
        { "Thunderclap", "Every 20 seconds or so a shockwave damages and slows everyone close to him.", 8078 },
        { "Call the Shadowkeepers", "At 50% health two Withermaw Shadowkeepers join the fight.", 0 },
        { "Enrage", "At 30% health he fights harder and faster for the rest of the encounter.", 8599 },
    },
    loot = TimbermawLoot({ 410202, 410203, 410204, 410205, 410206, 410207 }),
})

AddDCGroupBoss(TIMBERMAW_HOLD, {
    encID = 901002, rootID = 901120, order = 2,
    name = "Rotgrowl and Kodiak",
    lore = "Rotgrowl tracked for the tribe, and his bear Kodiak never left his side. The Nightmare took them together, and together they guard the Brazier of Defilement.",
    overview = "A pair: whichever dies first, the other frenzies. The encounter -- and the brazier -- only ends when both are down.",
    members = {
        {
            headerID = 901121, name = "Rotgrowl", display = 4010005, entry = 4010002,
            blurb = "The tracker. He nets anyone who strays from the group and frenzies if Kodiak dies first.",
            abilities = {
                { "Cleave", "Swings through everyone in front of him every 9 to 11 seconds.", 40504 },
                { "Net", "Roots a random player in place every 16 to 20 seconds.", 12024 },
                { "Mortal Strike", "Halves the healing his target receives, every 12 to 15 seconds.", 32736 },
            },
        },
        {
            headerID = 901130, name = "Kodiak", display = 9276, entry = 4010003,
            blurb = "The bear. A hard melee hitter of his own, and far worse if Rotgrowl falls first.",
            abilities = {
                { "Maul", "A savage bite on his target every 6 to 8 seconds.", 26996 },
                { "Infected Bite", "Leaves a festering wound on the tank that keeps ticking.", 16128 },
                { "Trample", "Tramples everyone around him every 12 to 15 seconds.", 5568 },
            },
        },
    },
    loot = TimbermawLoot({ 410208, 410209, 410210, 410211, 410212, 410213 }),
})

AddDCBoss(TIMBERMAW_HOLD, {
    encID = 901003, rootID = 901140, order = 3,
    name = "Loktanag the Vile", display = 4010001, entry = 4010005,
    lore = "Something old and rooted grew in the lower tunnels long before the furbolgs came, and the Nightmare found it first. Loktanag does not hunt the hold so much as rot it from below.",
    overview = "A poison fight. Every quarter of his health spills two more Corruptions of Loktanag into the room.",
    abilities = {
        { "Poison Bolt Volley", "Every 14 to 16 seconds he poisons everyone within 30 yards, damaging them now and over time.", 24099 },
        { "Entangling Roots", "Roots a random player and keeps damaging them while they are held.", 22415 },
        { "Black Sludge", "Every 25 seconds a sludge slows the movement and attack speed of everyone near him.", 7279 },
        { "Spilled Corruption", "At 75%, 50% and 25% health two Corruptions of Loktanag join the fight.", 0 },
    },
    loot = { 410214, 410215, 410216, 410217, 410218, 410219, 410220, 410221 },
})

AddDCBoss(TIMBERMAW_HOLD, {
    encID = 901004, rootID = 901160, order = 4,
    name = "Ormanos the Cracked", display = 4010004, entry = 4010004,
    lore = "A giant of the old mountains, cracked open by draenethyst corruption. Pieces of him walk the village on their own now, and more break off every time he is wounded.",
    overview = "The hardest single hitter in the hold, with a stacking armour debuff on the tank. At two thirds and one third health, three Twisted Rumblers break off him.",
    abilities = {
        { "Crush Armor", "Every 8 seconds a blow lowers his target's armour, stacking for as long as one tank holds him.", 33661 },
        { "Knock Away", "Every 18 to 22 seconds he hurls his target backwards.", 10101 },
        { "War Stomp", "Every 30 seconds or so a stomp damages and stuns everyone within 10 yards.", 31408 },
        { "Crumble", "At 66% and 33% health three Twisted Rumblers break free of him.", 0 },
    },
    loot = { 410201, 410222, 410223, 410224, 410225, 410226, 410227, 410228 },
})

AddDCBoss(TIMBERMAW_HOLD, {
    encID = 901005, rootID = 901180, order = 5,
    name = "Chieftain Partath", display = 4010008, entry = 4010011,
    lore = "The high chieftain of the Timbermaw, and the first to drink from the Nightmare. He keeps the Brazier of Putrification in the heart of the village, with two Withermaw Illuminators at his side.",
    overview = "A melee brawler who brings his two Illuminators into the fight with him. Below 25% he frenzies.",
    abilities = {
        { "Battle Shout", "On the pull he rallies himself and the Illuminators around him.", 9128 },
        { "Mortal Strike", "Halves the healing his target receives, every 10 to 12 seconds.", 32736 },
        { "Demoralizing Shout", "Every 30 seconds he weakens the attack power of everyone near him.", 23511 },
        { "Whirlwind", "Spins through everyone within 8 yards every 18 to 22 seconds.", 15589 },
        { "War Stomp", "Every 30 seconds a stomp damages and stuns everyone within 15 yards.", 24375 },
        { "Gluttony", "At 25% health he frenzies for the rest of the fight.", 24318 },
    },
    loot = { 410236, 410237, 410238, 410239, 410240, 410241, 410242, 410243 },
})

AddDCBoss(TIMBERMAW_HOLD, {
    encID = 901006, rootID = 901200, order = 6,
    name = "Archdruid Kronn", display = 4010006, entry = 4010009,
    lore = "Kronn walked the Emerald Dream for the tribe and came back with the Nightmare in him. He keeps the Brazier of Decay, and he keeps calling shadowkeepers out of the dark to guard it.",
    overview = "A caster who adds pressure over time. Interrupt his two Healing Touches; kill or control the Shadowkeepers he summons.",
    abilities = {
        { "Moonfire", "Burns a random player every 6 to 8 seconds, with lingering damage.", 20690 },
        { "Entangling Roots", "Roots a random player and damages them while they are held.", 22415 },
        { "Call the Shadowkeepers", "Every 40 seconds two Withermaw Shadowkeepers join the fight.", 0 },
        { "Nightmare Sleep", "Every 25 to 30 seconds he sends a player other than the tank wandering in confusion.", 21060 },
        { "Healing Touch", "At 50% and 25% health he begins a long self-heal. Interrupt it.", 25297 },
    },
    loot = TimbermawLoot({ 410229, 410230, 410231, 410232, 410233, 410234, 410235 }),
})

AddDCGroupBoss(TIMBERMAW_HOLD, {
    encID = 901007, rootID = 901220, order = 7,
    name = "Selenaxx Foulheart",
    lore = "The satyrs of the Foulheart carried the Nightmare into the hold, and Selenaxx leads them. She draws her power from a Corrupted Draenethyst Geode -- and while it stands, very little reaches her.",
    overview = "Break the Geode first: while it lives Selenaxx takes a quarter damage and the crystal pulses shadow through the whole room. At 50% she summons two Foulheart Warlocks.",
    members = {
        {
            headerID = 901221, name = "Selenaxx Foulheart", display = 4010007, entry = 4010006,
            blurb = "The satyr. A caster fight with a fear that punishes anyone too close to her.",
            abilities = {
                { "Shadow Bolt", "Hits a random player hard every 6 to 8 seconds.", 34344 },
                { "Shadow Bolt Volley", "Every 16 to 18 seconds shadow bolts strike everyone within 30 yards.", 27383 },
                { "Curse of Tongues", "Slows a random player's casting badly until dispelled.", 13338 },
                { "Psychic Scream", "Every 30 seconds everyone near her flees in terror.", 13704 },
                { "Foulheart Warlocks", "At 50% health two Foulheart Warlocks arrive, each with an imp.", 0 },
            },
        },
        {
            headerID = 901230, name = "Corrupted Draenethyst Geode", display = 4010002, entry = 4010008,
            blurb = "The crystal she feeds on. It cannot move or strike, but while it stands she is all but untouchable.",
            abilities = {
                { "Corrupted Pulse", "Every 8 seconds the Geode pulses shadow damage through the whole room.", 21341 },
                { "Draenethyst Shield", "Selenaxx takes only a quarter of all damage while the Geode lives.", 0 },
            },
        },
    },
    loot = { 410244, 410245, 410246, 410247, 410248, 410249, 410250, 410251 },
})

AddDCBoss(TIMBERMAW_HOLD, {
    encID = 901008, rootID = 901240, order = 8,
    name = "Trioch the Devourer", display = 4010009, entry = 4010010,
    lore = "A three-headed hydra that came up out of the deep water when the hold fell, and has been eating its way through the corruption wing ever since.",
    overview = "Light melee, heavy breath: the three heads breathe in turn on whoever is in front of him, so position matters more than anything. Below 30% he frenzies.",
    abilities = {
        { "Flame Breath", "The first head scorches everything in front of him.", 16390 },
        { "Frost Breath", "The second head freezes everything in front of him, slowing it.", 16340 },
        { "Acid Breath", "The third head sprays acid that keeps burning afterwards.", 24839 },
        { "Trample", "Tramples everyone around him every 14 to 16 seconds.", 5568 },
        { "Frenzy", "At 30% health he attacks faster and harder.", 28131 },
    },
    loot = { 410200, 410252, 410253, 410254, 410255, 410256, 410257, 410258 },
})

AddDCBoss(TIMBERMAW_HOLD, {
    encID = 901009, rootID = 901260, order = 9,
    name = "Ursol", display = 4010010, entry = 4010007,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Ursoc",
    lore = "The bear demigod of the furbolgs, dreaming in the room above the hold. The Nightmare reached him through that dream, and every furbolg of the tribe dreams it with him. He wakes only when the last of the four braziers goes out.",
    overview = "The final boss, behind the Barrier of Ursol. Heavy tank damage, a raid-wide shockwave, his sons at every quarter, a frenzy at 20% and a berserk at ten minutes.",
    abilities = {
        { "Maul", "A savage bite on his target every 6 to 8 seconds.", 26996 },
        { "Cleave", "Swings through everyone in front of him every 9 seconds.", 40504 },
        { "Crush Armor", "Every 10 seconds lowers his target's armour, stacking.", 33661 },
        { "Nightmare Shockwave", "Every 22 to 26 seconds shadow strikes the entire raid.", 21341 },
        { "Intimidating Roar", "Every 35 seconds everyone close to him flees in fear.", 16508 },
        { "Sons of Ursol", "At 75%, 50% and 25% health three Sons of Ursol join the fight.", 0 },
        { "Frenzy", "At 20% health he frenzies for the rest of the fight.", 24318 },
        { "Berserk", "After ten minutes he goes berserk.", 26662 },
    },
    loot = { 410259, 410260, 410261, 410262, 410263, 410264, 410265, 410266, 410267, 410268, 410269, 410270 },
})

-- ---------------------------------------------------------------------
--  Blackfathom Deeps (Ashenvale) -- map 820, 5-player dungeon (Normal /
--  Heroic / Mythic). A full clone of the stock temple re-tuned for the
--  map-750 Ashenvale level band, including the Cataclysm NPC layer AC never
--  imported. Cloned creature entries are the originals + 3,900,000.
--  Behaviour is the stock SmartAI kit; the spell ids below are the ones the
--  live smart_scripts rows actually cast.
-- ---------------------------------------------------------------------
local BFD_ASHENVALE = 902000

DCJournal.AddInstance({
    id             = BFD_ASHENVALE,
    tier           = 80,
    name           = "Blackfathom Deeps (Ashenvale)",
    lore           = "The sunken shrine of Elune under the Zoram Strand, as it stands after the Cataclysm: the Twilight's Hammer entrenched rather than merely present, the naga holding the flooded halls, and Aku'mai still coiled in the dark at the bottom of it all. Same temple, a far harder swim -- this is the Ashenvale-band version, tuned for level 92 and up and running Normal, Heroic and Mythic.",
    buttonIcon     = "Interface\\EncounterJournal\\UI-EJ-DUNGEONBUTTON-BlackfathomDeeps",
    smallIcon      = "Interface\\LFGFRAME\\LFGICON-BlackfathomDeeps",
    background     = "Interface\\EncounterJournal\\UI-EJ-BACKGROUND-BlackfathomDeeps",
    loreBackground = "Interface\\EncounterJournal\\UI-EJ-LOREBG-BlackfathomDeeps",
    mapID          = 820,
    order          = 1,
    difficulties   = { players = 5,  modes = { "Normal", "Heroic", "Mythic" } },
})

AddDCBoss(BFD_ASHENVALE, {
    encID = 902001, rootID = 902100, order = 1,
    name = "Ghamoo-ra", display = 5027, entry = 3904887,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Ghamoo-Ra",
    lore = "The great turtle Ghamoo-ra has held the shallows of the temple for as long as anyone has been coming down here to disturb them, and it has no interest in why this group is any different.",
    overview = "A slow, heavily armoured melee opener with no mechanics beyond its own weight.",
    abilities = {
        { "Trample", "Rolls forward over everyone in front of it every few seconds.", 5568 },
    },
    loot = { 6907, 6908 },
})

AddDCBoss(BFD_ASHENVALE, {
    encID = 902002, rootID = 902120, order = 2,
    name = "Lady Sarevess", display = 4979, entry = 3904831,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Lady Sarevess",
    lore = "Sarevess commands the naga holding the flooded upper halls. She has been given the temple to keep by those working further down, and she does not intend to explain herself to intruders.",
    overview = "A ranged naga caster who locks the group down and then whittles it from a distance.",
    abilities = {
        { "Forked Lightning", "Arcs lightning through everyone in front of her every few seconds.", 8435 },
        { "Frost Nova", "Freezes everyone near her in place, then backs off to keep casting.", 865 },
        { "Slow", "Slows a player's attacks and casting badly for the rest of the fight unless it is removed.", 246 },
        { "Shoot", "Falls back on her crossbow whenever nothing else is ready.", 6660 },
    },
    loot = { 888, 3078, 11121 },
})

AddDCBoss(BFD_ASHENVALE, {
    encID = 902003, rootID = 902140, order = 3,
    name = "Gelihast", display = 1773, entry = 3906243,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Gelihast",
    lore = "Gelihast guards the approach to the fire braziers. Killing him is what unseals the way to Aku'mai's chamber -- the temple does not open until he is dealt with.",
    overview = "A murloc fight about mobility: he takes the group's movement away and keeps his own.",
    abilities = {
        { "Net", "Nets a player every few seconds, rooting them where they stand.", 6533 },
    },
    loot = { 6905, 6906 },
})

AddDCBoss(BFD_ASHENVALE, {
    encID = 902004, rootID = 902160, order = 4,
    name = "Twilight Lord Kelris", display = 4939, entry = 3904832,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Twilight Lord Kelris",
    lore = "Kelris was a priest of Elune before the voices from below got to him. He channels at the altar until the group interrupts him, and the Twilight's Hammer presence in the temple runs through him.",
    overview = "The only real crowd-control check in the dungeon: he sleeps people and burns whoever is still awake.",
    abilities = {
        { "Sleep", "Puts a player to sleep every 15 seconds or so -- they stay down until damaged.", 8399 },
        { "Mind Blast", "A hard-hitting shadow blast on his current target every few seconds.", 15587 },
        { "Blackfathom Channeling", "Out of combat he channels at the altar, drawing on whatever is answering from below.", 8734 },
    },
    loot = { 1155, 6903 },
})

AddDCBoss(BFD_ASHENVALE, {
    encID = 902005, rootID = 902180, order = 5,
    name = "Old Serra'kis", display = 1816, entry = 3904830,
    lore = "Serra'kis has been in the flooded lower pool long enough to have grown well past the size of anything else in it. It is old, it is enormous, and it is entirely uninterested in the cult's politics.",
    overview = "A straight melee fight with no abilities at all -- the danger is the water it is fought in, not the thresher.",
    abilities = {},
    loot = { 6901, 6902, 6904 },
})

AddDCBoss(BFD_ASHENVALE, {
    encID = 902006, rootID = 902200, order = 6,
    name = "Aku'mai", display = 2837, entry = 3904829,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Akumai",
    lore = "Aku'mai is the reason the Twilight's Hammer came here at all -- the servant of the Old Gods the whole temple has been feeding. It only rises once all four braziers around its chamber have been lit.",
    overview = "Light all four braziers to summon it. A sustained melee fight where its damage climbs as the fight runs long.",
    abilities = {
        { "Poison Cloud", "Fills the chamber with poison every 20 seconds or so, damaging everyone in it.", 3815 },
        { "Frenzied Rage", "Works itself into a frenzy every 15 seconds, attacking faster and hitting harder.", 3490 },
    },
    loot = { 6909, 6910, 6911 },
})

-- ---------------------------------------------------------------------
--  Crescent Grove -- map 823, 5-player dungeon. Bosses and kits from
--  src/server/scripts/DC/CrescentGrove/. Elder 'One Eye' and Elder Blackmaw
--  are not encounters of their own: they are council adds that must die
--  alongside the Grovetender for the fight to complete, which is why they
--  appear as sub-entries under her rather than as their own bosses.
-- ---------------------------------------------------------------------
local CRESCENT_GROVE = 903000

-- Every Crescent Grove boss rolls from the same Ashenvale Skirmisher table.
local CRESCENT_GROVE_LOOT = {
    400738, 400739, 400740, 400741, 400742,   -- boots
    400743, 400744, 400745, 400746, 400747,   -- shoulders
    400748, 400749, 400750, 400751, 400752,   -- legs
}

DCJournal.AddInstance({
    id             = CRESCENT_GROVE,
    tier           = 80,
    name           = "Crescent Grove",
    lore           = "A moonlit night elf grove that was never meant to be reached, walled off behind the Ashenvale treeline and left to its keepers. Something in it went wrong a long time ago: the wardens still patrol, the priestesses still keep the rites, and none of them will let anyone leave with what they are guarding.",
    buttonIcon     = "Interface\\EncounterJournal\\UI-EJ-DUNGEONBUTTON-DarkheartThicket",
    background     = "Interface\\EncounterJournal\\UI-EJ-BACKGROUND-DarkheartThicket",
    loreBackground = "Interface\\EncounterJournal\\UI-EJ-LOREBG-DarkheartThicket",
    mapID          = 823,
    order          = 2,
    difficulties   = { players = 5,  modes = { "Normal", "Heroic", "Mythic" } },
})

AddDCBoss(CRESCENT_GROVE, {
    encID = 903001, rootID = 903100, order = 1,
    name = "Keeper Ranathos", display = 503751, entry = 4020001,
    lore = "Ranathos keeps the outer grove and has kept it for centuries. He would rather root intruders in place and let the grove deal with them than fight anyone himself.",
    overview = "A druid opener built on roots and ranged damage rather than melee pressure.",
    abilities = {
        { "Entangling Roots", "Roots a random player in place every 14 seconds.", 33844 },
        { "Moonfire", "Burns a random player with moonlight every 9 seconds -- his steadiest source of damage.", 21669 },
        { "Thorns", "Shields himself in thorns every 30 seconds, hurting anyone who keeps meleeing him.", 25777 },
    },
    loot = CRESCENT_GROVE_LOOT,
})

AddDCGroupBoss(CRESCENT_GROVE, {
    encID = 903002, rootID = 903120, order = 2,
    name = "Grovetender Engryss",
    lore = "The Grovetender does not fight alone. The two elder bears of the grove wake with her, and the grove does not consider the matter settled until all three are down -- killing her first only leaves the elders angrier.",
    overview = "A council fight: the encounter completes only once the Grovetender and both elders are dead.",
    members = {
        {
            headerID = 903121, name = "Grovetender Engryss", display = 503737, entry = 4020002,
            blurb = "The Grovetender herself -- a melee fighter who fights in close and calls the elders in with her.",
            abilities = {
                { "Cleave", "A wide swing every 11 seconds that carries into anyone beside the tank.", 15496 },
                { "War Stomp", "Stuns everyone in melee range every 20 seconds.", 46026 },
            },
        },
        {
            headerID = 903130, name = "Elder 'One Eye'", display = 503737, entry = 4020003,
            blurb = "One of the two elder bears. Pure melee -- kill it, or the encounter will not finish.",
            abilities = {
                { "Cleave", "Swings through everyone in front of it every 13 seconds.", 15496 },
            },
        },
        {
            headerID = 903140, name = "Elder Blackmaw", display = 2003, entry = 4020004,
            blurb = "The second elder bear, with the same kit as its packmate and the same requirement: it has to die too.",
            abilities = {
                { "Cleave", "Swings through everyone in front of it every 13 seconds.", 15496 },
            },
        },
    },
    loot = CRESCENT_GROVE_LOOT,
})

AddDCBoss(CRESCENT_GROVE, {
    encID = 903003, rootID = 903160, order = 3,
    name = "High Priestess A'lathea", display = 503753, entry = 4020005,
    lore = "A'lathea keeps the rites at the heart of the grove and has no intention of stopping for a party of intruders. She will heal through anything the group cannot pressure hard enough.",
    overview = "A healer fight -- the check is whether the group can out-damage her self-healing while rooted.",
    abilities = {
        { "Moonfire", "Burns a random player every 8 seconds.", 21669 },
        { "Healing Touch", "Heals herself every 22 seconds; interrupting it is the difference between a short fight and a long one.", 25297 },
        { "Entangling Roots", "Roots a random player every 18 seconds, usually whoever was about to interrupt her.", 33844 },
    },
    loot = CRESCENT_GROVE_LOOT,
})

AddDCBoss(CRESCENT_GROVE, {
    encID = 903004, rootID = 903180, order = 4,
    name = "Fenektis the Deceiver", display = 503747, entry = 4020006,
    lore = "Fenektis is what went wrong here. Whatever bargain he made on the grove's behalf, he is the one still holding up his end of it, and the keepers above have no idea what they have been protecting.",
    overview = "A shadow caster who breaks the group apart and then punishes it for being scattered.",
    abilities = {
        { "Shadow Bolt Volley", "Fires shadow bolts at everyone in range every 13 seconds.", 27383 },
        { "Curse of Tongues", "Curses a random player every 21 seconds, crippling their casting.", 12889 },
        { "Fear", "Panics everyone near him every 27 seconds.", 26070 },
    },
    loot = CRESCENT_GROVE_LOOT,
})

AddDCBoss(CRESCENT_GROVE, {
    encID = 903005, rootID = 903200, order = 5,
    name = "Master Raxxieth", display = 503755, entry = 4020007,
    lore = "Raxxieth is the reason the grove was sealed. He has been waiting at the end of it the whole time, and everything else in here has been a delaying action.",
    overview = "The dungeon's damage check: heavy area damage throughout, and an enrage in the final fifth of his health.",
    abilities = {
        { "Cleave", "A wide swing every 10 seconds through everyone in front of him.", 15496 },
        { "Rain of Fire", "Calls fire down on a random player every 18 seconds -- move out of it rather than heal through it.", 34435 },
        { "Fear", "Panics everyone near him every 26 seconds, scattering the group into the fire.", 26070 },
        { "Enrage", "At 20% health he goes berserk for the remainder of the fight.", 8599 },
    },
    loot = CRESCENT_GROVE_LOOT,
})

-- ---------------------------------------------------------------------
--  Emerald Sanctum -- map 824, 20-player raid. Two encounter slots only:
--  Erennius, then a single "Wakener" slot that ONE of the four green dragons
--  fills on a weekly rotation. All four share the encounter, so they are
--  listed as four sub-entries under it rather than as four bosses.
--  Kits from src/server/scripts/DC/EmeraldSanctum/.
-- ---------------------------------------------------------------------
local EMERALD_SANCTUM = 904000

DCJournal.AddInstance({
    id             = EMERALD_SANCTUM,
    tier           = 80,
    isRaid         = true,
    name           = "Emerald Sanctum",
    lore           = "A sanctum built where the waking world presses closest against the Emerald Dream, and the wrong side of that border is now pressing back. The green flight's own dragons have been pulled through it -- and only one of the four is ever waiting when the sanctum opens.",
    buttonIcon     = "Interface\\EncounterJournal\\UI-EJ-DUNGEONBUTTON-TheEmeraldNightmare",
    background     = "Interface\\EncounterJournal\\UI-EJ-BACKGROUND-TheEmeraldNightmare",
    loreBackground = "Interface\\EncounterJournal\\UI-EJ-LOREBG-TheEmeraldNightmare",
    mapID          = 824,
    order          = 3,
    difficulties   = { players = 20, modes = { "Normal", "Heroic", "Mythic" } },
})

AddDCBoss(EMERALD_SANCTUM, {
    encID = 904001, rootID = 904100, order = 1,
    name = "Erennius", display = 503765, entry = 4030001,
    lore = "Erennius was set to warden the sanctum and has held the post past the point where it still meant anything. Whatever he is guarding it from arrived a long time ago.",
    overview = "The sanctum's warden, and a shadow-caster warm-up for the dragon waiting past him.",
    abilities = {
        { "Shadow Bolt Volley", "Fires shadow bolts at everyone in range every 12 seconds.", 27383 },
        { "Curse of Tongues", "Curses a random player every 20 seconds, slowing their casting badly.", 12889 },
        { "Fear", "Panics everyone near him every 26 seconds.", 26070 },
    },
    loot = { 410119, 410120, 410126, 410132, 410153 },
})

AddDCGroupBoss(EMERALD_SANCTUM, {
    encID = 904002, rootID = 904120, order = 2,
    name = "The Wakener",
    lore = "One of the four dragons of the Nightmare holds the inner sanctum, and which one it is changes from week to week. They share the same kit -- noxious breath, a tail that clears the floor behind them, and the Mark of Nature -- and differ only in the two abilities that made each of them notorious.",
    overview = "One encounter, four possible bosses. Check which dragon is up before pulling: the shared kit is identical, the two signature abilities are not.",
    members = {
        {
            headerID = 904121, name = "Shared kit",
            blurb = "Every Wakener opens with the same three abilities regardless of which dragon the week rolled.",
            abilities = {
                { "Noxious Breath", "A breath on the current tank every 16 seconds that eats away at armour and weapon skill.", 24818 },
                { "Tail Sweep", "Clears everyone standing behind it every 14 seconds -- melee should stay off the tail.", 15847 },
                { "Mark of Nature", "Marks a random player every 24 seconds; dying while marked is what makes the mark matter.", 25040 },
            },
        },
        {
            -- First member carrying a model, so this is the art the boss list
            -- button shows for the whole encounter -- and Legion's "Dragons of
            -- Nightmare" banner already ships in the client patch, which is
            -- exactly these four dragons.
            headerID = 904130, name = "Ysondre the Wakener", display = 503757, entry = 4030002,
            icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Dragons of Nightmare",
            blurb = "The dreamer. Her signature is chained lightning and the druid spirits she calls to fight beside her.",
            abilities = {
                { "Lightning Wave", "Chains lightning from a random player through everyone near them, every 20 seconds.", 24819 },
                { "Summon Druids", "Every 30 seconds she calls druid spirits into the fight; they have to be handled or they add up.", 24795 },
            },
        },
        {
            headerID = 904140, name = "Lethon the Wakener", display = 503759, entry = 4030003,
            blurb = "The shadow. He whirls shadow bolts out across the room and drags the spirits of the fallen back to heal himself.",
            abilities = {
                { "Shadow Bolt Whirl", "Spins shadow bolts outward across the whole room every 20 seconds.", 24834 },
                { "Draw Spirit", "Every 30 seconds he pulls spirits out of the raid and feeds on them to heal.", 24811 },
            },
        },
        {
            headerID = 904150, name = "Emeriss the Wakener", display = 503761, entry = 4030004,
            blurb = "The rot. Her signature turns players into a hazard for everyone standing near them and poisons the ground itself.",
            abilities = {
                { "Volatile Infection", "Infects a random player every 20 seconds; it bursts on whoever is close when it ends.", 24928 },
                { "Corruption of the Earth", "Every 30 seconds she corrupts the ground under the whole raid.", 24910 },
            },
        },
        {
            headerID = 904160, name = "Taerar the Wakener", display = 503763, entry = 4030005,
            blurb = "The madness. Arcane damage plus a hard sleep that takes players out of the fight entirely.",
            abilities = {
                { "Arcane Blast", "Blasts a random player every 20 seconds.", 24857 },
                { "Sleep", "Every 30 seconds he puts the raid under; sleeping players stay down until something wakes them.", 24777 },
            },
        },
    },
    loot = {
        -- Ysondre
        410121, 410124, 410139, 410143, 410144, 410150, 410152,
        -- Lethon
        410110, 410112, 410116, 410135, 410138, 410140, 410147,
        -- Emeriss
        410101, 410106, 410118, 410122, 410128, 410129, 410130,
        -- Taerar
        410102, 410105, 410109, 410114, 410117, 410125, 410133,
    },
})

-- ---------------------------------------------------------------------
--  Castle Nathria -- map 2296, 10/25-player raid, Shadowlands downport.
--  Encounter order and ability kits below are taken from the ported AI in
--  src/server/scripts/DC/CastleNathria/ and the applied loot tables.
--
--  Two caveats worth knowing while reading this entry:
--   * The Shadowlands spell ids are carried through verbatim from the port.
--     Most have no Spell.dbc row on 3.3.5 yet, so their ability icons stay
--     blank here until a downport lands -- the text is what carries the entry.
--   * Retail mythic is absent throughout; mythic-only mechanics were either
--     cut or folded onto heroic, and the descriptions follow the port, not
--     retail.
--  No Shadowlands journal art exists in the client patch, so the gothic Black
--  Rook Hold set stands in.
-- ---------------------------------------------------------------------
local CASTLE_NATHRIA = 905000

DCJournal.AddInstance({
    id             = CASTLE_NATHRIA,
    tier           = 80,
    isRaid         = true,
    name           = "Castle Nathria",
    lore           = "Sire Denathrius has ruled Revendreth from Castle Nathria for as long as the realm has existed, harvesting the anima of the sinful and answering, he claims, to no one. The claim is a lie. The castle's court has been bled dry to feed something else entirely, and the venthyr who have finally moved against their master will not get a second attempt.",
    buttonIcon     = "Interface\\EncounterJournal\\UI-EJ-DUNGEONBUTTON-BlackRookHold",
    background     = "Interface\\EncounterJournal\\UI-EJ-BACKGROUND-BlackRookHold",
    loreBackground = "Interface\\EncounterJournal\\UI-EJ-LOREBG-BlackRookHold",
    mapID          = 2296,
    order          = 4,
})

AddDCBoss(CASTLE_NATHRIA, {
    encID = 905001, rootID = 905100, order = 1,
    name = "Shriekwing", display = 97268, entry = 164406,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Shriekwing",
    lore = "The castle's watch-beast hangs in the entry hall and hunts by sound. It is blind, and the raid's own noise is what tells it where everyone is standing.",
    overview = "Alternating phases. Shriekwing builds energy through a normal phase, then blankets the room in Blood Shroud and hunts blind -- break line of sight behind the pillars while it does.",
    abilities = {
        { "Exsanguinating Bite", "A tank hit every 20 seconds that stacks Exsanguinated ten deep; the stacks bleed off one at a time afterwards.", 328857 },
        { "Echolocation", "Marks three players every 25 seconds. Eight seconds later each of them takes Descent and leaves a pool of Sanguine Ichor where they stood.", 342077 },
        { "Blind Swipe", "Turns to a random player and swipes in a cone in front of them every 30 seconds.", 343005 },
        { "Wave of Blood", "Sent at three random players every 36 seconds.", 345397 },
        { "Blood Shroud", "Opens the blind phase: Shriekwing teleports to the middle of the hall and stops attacking, and anyone it cannot see is safe from it.", 343995 },
        { "Ear-Splitting Shriek", "Three seconds into the blind phase it shrieks across the whole room. Players still in line of sight are hit and left standing in fresh Sanguine Ichor.", 330713 },
        { "Echoing Sonar", "Pools of hazard seeded at both gates for the duration of the fight.", 329002 },
        { "Echoing Screech", "Heroic only: an extra ring of hazard laid around the boss itself.", 342865 },
    },
    loot = { 182976, 182979, 182993, 183027, 183034, 184016 },
})

AddDCGroupBoss(CASTLE_NATHRIA, {
    encID = 905002, rootID = 905140, order = 2,
    name = "Huntsman Altimor",
    lore = "Altimor keeps the castle's hounds, and he does not fight without them. Three beasts come at the raid one after another, and the huntsman is only reachable through all three.",
    overview = "Sequential pet phases. Margore, then Bargast, then Hecutis -- each dies before the next wakes, and all three share their health with Altimor himself.",
    members = {
        {
            headerID = 905141, name = "Huntsman Altimor", display = 95643, entry = 165066,
            icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-HuntsmanAltimor",
            blurb = "The huntsman fights throughout, whichever beast is currently up.",
            abilities = {
                { "Spread Shot", "He turns to a random player and cones every 20 seconds.", 334404 },
                { "Sinseeker", "Every 45 seconds three players are hit, each taking an opening blow and then a bleed that keeps ticking.", 335114 },
            },
        },
        {
            headerID = 905150, name = "Margore", display = 95539, entry = 165067,
            blurb = "The first beast: a mangler that fixates and charges.",
            abilities = {
                { "Jagged Claws", "A tank hit every 10 to 20 seconds.", 334971 },
                { "Vicious Lunge", "Marks a random player, then charges them six seconds later. The damage splits between everyone in the landing circle, so stack it.", 334939 },
                { "Vicious Wound", "Heroic only: the lunge leaves a wound behind on whoever it landed on.", 334960 },
            },
        },
        {
            headerID = 905160, name = "Bargast", display = 95538, entry = 169457,
            blurb = "The second beast: a soul-eater that keeps trying to feed Altimor back to full.",
            abilities = {
                { "Shades of Bargast", "Summons a shade every 30 seconds (two on heroic); each of them roars across the raid on its own timer.", 334757 },
                { "Rip Soul", "Every 10 to 20 seconds a player's soul is torn out and starts walking toward Altimor. If it reaches him, he devours it and heals.", 334797 },
            },
        },
        {
            headerID = 905170, name = "Hecutis", display = 95540, entry = 169458,
            blurb = "The third beast: a stone hound that grows heavier the longer it lives.",
            abilities = {
                { "Crushing Stone", "A stack that reapplies every two seconds and never stops climbing.", 334860 },
                { "Petrifying Howl", "Every 30 seconds three players are marked; eight seconds later each drops a field of stone shards where they stand.", 334852 },
            },
        },
    },
    loot = { 182988, 182995, 182996, 183018, 183040, 184017 },
})

AddDCBoss(CASTLE_NATHRIA, {
    encID = 905003, rootID = 905200, order = 3,
    name = "Hungering Destroyer", display = 98776, entry = 164261,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-HungeringDestroyer",
    lore = "A creature of the Maw, brought into the castle and kept fed. It has never been anything but hungry, and Denathrius has never had any shortage of anima to keep it that way.",
    overview = "An energy fight. The Destroyer fills up over roughly a minute and a half and then dumps Consume on the whole raid -- everything else is scheduled around surviving that.",
    abilities = {
        { "Consume", "The energy dump: a raid-wide hit whenever it reaches full, roughly every 90 seconds.", 334522 },
        { "Overwhelm", "A tank hit every 20 seconds.", 329774 },
        { "Gluttonous Miasma", "Three players every 24 seconds take a debuff that damages them while healing the boss.", 329298 },
        { "Volatile Ejection", "Fired every 30 seconds.", 334266 },
        { "Desolate", "A raid-wide hit at 22 seconds, then once a minute after that.", 329455 },
        { "Expunge", "Heroic only: when the debuff expires it leaves an Obliterating Rift behind on the floor.", 329725 },
    },
    loot = { 182992, 182994, 183000, 183001, 183009, 183024, 183028, 184022, 184023 },
})

AddDCGroupBoss(CASTLE_NATHRIA, {
    encID = 905004, rootID = 905240, order = 4,
    name = "The Sun King's Salvation",
    lore = "Kael'thas Sunstrider is chained in the castle's redemption chamber, and his torturer is well into the work. The raid is not here to kill him -- it is here to keep him alive long enough to finish being redeemed.",
    overview = "Not a kill. Heal Kael'thas from 20% back to full while the castle throws waves of adds at the raid. He dies, the raid wipes.",
    members = {
        {
            headerID = 905241, name = "Kael'thas Sunstrider", display = 94482, entry = 165759,
            icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-SunKingsSalvation",
            blurb = "Friendly, and the entire objective. High Torturer Darithos drops him to 20% health on the pull; healing him back to full ends the encounter.",
            abilities = {
                { "Greater Castigation", "Darithos' opening strike, six seconds into the pull -- what puts Kael'thas at 20% in the first place.", 328885 },
            },
        },
        {
            headerID = 905250, name = "Shade of Kael'thas", display = 96807, entry = 165805,
            blurb = "Spawns when Kael'thas is healed past 45%, and again past 90%. Add waves stop while a shade is alive -- deal with it first.",
            abilities = {
                { "Fiery Strike", "Turns to a random player and strikes every 15 to 20 seconds.", 326455 },
                { "Blazing Surge", "An energy-gated hit on a random player, followed three seconds later by three missiles scattered around them.", 329518 },
                { "Ember Blast", "A single cast at a random player ten seconds in.", 325877 },
                { "Smoldering Plumage", "The two phoenixes the shade summons drop burning patches every two and a half seconds while they live.", 328659 },
            },
        },
        {
            headerID = 905260, name = "The add waves",
            blurb = "A new wave every 60 seconds: a Rockbound Vanquisher, four Bleakwing Assassins, several Vile Occultists, Pestering Fiends and Soul Infusers.",
            abilities = {
                { "Summon Essence Font", "A dying Vile Occultist leaves behind the healing font the raid needs to push Kael'thas upward.", 329565 },
                { "Fragmentation", "Heroic only: a dying Pestering Fiend bursts on whoever killed it.", 336398 },
            },
        },
    },
    loot = {},
})

AddDCBoss(CASTLE_NATHRIA, {
    encID = 905005, rootID = 905300, order = 5,
    name = "Artificer Xy'mox", display = 95375, entry = 166644,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-ArtificerXymox",
    lore = "Xy'mox is not one of Denathrius' court. He is a broker, he is here for the vault, and he has had more than enough time to install his own machinery in it before anyone else arrived.",
    overview = "Three stages on health. At 70% the Root and Seed of Extinction come online; at 40% the Root goes and the Edge of Annihilation replaces it.",
    abilities = {
        { "Hyperlight Spark", "Hits every player in the room every 14 to 18 seconds, in all three stages.", 325399 },
        { "Dimensional Tear", "Every 40 seconds two players are marked; their tears detonate eight seconds later.", 328437 },
        { "Glyph of Destruction", "A tank bomb every 30 seconds that builds for several seconds before going off.", 325361 },
        { "Rift Blast", "Every 45 seconds three rifts open at random players, each firing on whoever is nearest.", 335013 },
        { "Crystal of Phantasm", "Every 50 seconds a Fleeting Spirit spawns and fixates the furthest player; letting it reach them means being possessed.", 327887 },
        { "Seed of Extinction", "Stage two, every 45 seconds: four seeds are planted. They can be disarmed by hand -- 18 seconds later they detonate.", 329834 },
        { "Edge of Annihilation", "Stage three's opener: a construct that puts an Aura of Dread over the entire room for the rest of the fight.", 328880 },
        { "Stasis Trap", "Heroic only, every 28 seconds: traps at three players' feet that stun whoever walks into them.", 326271 },
    },
    loot = { 182987, 183004, 183012, 183019, 183038, 184021 },
})

AddDCBoss(CASTLE_NATHRIA, {
    encID = 905006, rootID = 905340, order = 6,
    name = "Lady Inerva Darkvein", display = 96806, entry = 165521,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-LadyInervaDarkvein",
    lore = "Inerva runs the castle's anima reserves and knows exactly what Denathrius has been doing with them. She keeps the secret because she helped build it.",
    overview = "Two repeating cycles rather than health phases: Exposed Cognition every 33 seconds and Exposed Heart every 66, each pulling its own follow-up mechanics in behind it.",
    abilities = {
        { "Expose Desires", "Every 19 seconds, damage plus a Warped Desires debuff on the tank.", 325379 },
        { "Shared Cognition", "The Cognition cycle: the tank eats the desires damage and a random player is linked to them.", 325908 },
        { "Change of Heart", "The Heart cycle: put on the tank if they are not already Warped, and detonating at their feet when it fades.", 340452 },
        { "Bottled Anima", "Every 35 seconds a pool is dropped near every player in the room.", 329620 },
        { "Lingering Anima", "The Cognition follow-up: a second pool per player on top of the bottled anima.", 325718 },
        { "Concentrated Anima", "Roots a player in place and, when it expires, leaves a Harnessed Specter standing where they were.", 332664 },
        { "Highly Concentrated Anima", "The Heart follow-up: everyone still carrying Concentrated Anima gets two mirrored arcs of shadow fragments thrown around them.", 342322 },
        { "Shared Suffering", "Every 50 seconds, three Sins of the Past join the fight. Leave them alive 45 seconds and the whole raid pays for it.", 324983 },
    },
    loot = { 182985, 183015, 183021, 183026, 183037, 184025 },
})

AddDCGroupBoss(CASTLE_NATHRIA, {
    encID = 905007, rootID = 905380, order = 7,
    name = "The Council of Blood",
    lore = "Three of Denathrius' court hold the ballroom, and they are far more interested in the ball than in the intruders. The raid will be attending whether it wants to or not.",
    overview = "Three bosses, one health pool between them in spirit only: killing one heals and empowers the survivors, and the fight ends only when all three are down. Every 60 seconds Danse Macabre stops the fight and makes the raid dance.",
    members = {
        {
            headerID = 905381, name = "Baroness Frieda", display = 96836, entry = 166969,
            icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-TheCouncilOfBlood",
            blurb = "The host. She calls the dance, and she is the one who gains the most from a co-boss dying.",
            abilities = {
                { "Oppressive Atmosphere", "A raid-wide aura reapplied to everyone every ten seconds.", 334909 },
                { "Dreadbolt Volley", "Fired at random players every 20 seconds.", 337110 },
                { "Drain Essence", "Channelled on a random player every 30 seconds, draining them while it runs.", 346654 },
                { "Prideful Eruption", "Unlocked when the first council member dies: every 35 seconds the whole raid is hit.", 346657 },
                { "Soul Spikes", "Unlocked when the second dies: a tank hit every 40 seconds.", 346681 },
                { "Danse Macabre", "Every 60 seconds the council stops fighting and the raid is made to dance for 15 seconds while Frieda calls four steps.", 0 },
                { "Dancing Fever", "Heroic only: a three-stack aura on five random players every 35 seconds.", 347350 },
            },
        },
        {
            headerID = 905390, name = "Castellan Niklaus", display = 96835, entry = 166971,
            blurb = "The duellist. He fights the tank directly and keeps summoning attendants to hide behind.",
            abilities = {
                { "Duelist's Riposte", "A tank hit every 20 seconds.", 346690 },
                { "Undying Shield", "Every 30 seconds he summons a Dutiful Attendant and shields it; the add has to come down.", 346694 },
                { "Castellan's Cadre", "Unlocked when the second council member dies.", 0 },
            },
        },
        {
            headerID = 905400, name = "Lord Stavros", display = 96837, entry = 166970,
            blurb = "The dancer. He will not stay where the raid put him.",
            abilities = {
                { "Evasive Lunge", "Every 20 seconds he teleports to the tank and strikes on arrival.", 327497 },
                { "Dark Recital", "Every 30 seconds, a cast that resolves three seconds later on every player in the room.", 331634 },
            },
        },
    },
    loot = { 182983, 182989, 183011, 183014, 183023, 183030, 183039, 184024 },
})

AddDCBoss(CASTLE_NATHRIA, {
    encID = 905008, rootID = 905440, order = 8,
    name = "Sludgefist", display = 95623, entry = 164407,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Sludgefist",
    lore = "A stone giant chained in the castle's foundations, and the only thing holding the ceiling up is the same set of pillars the raid is about to break.",
    overview = "Locked until the Council of Blood is dead. Sludgefist builds energy and then charges the tank blind -- steer him into a pillar rather than a wall, and never stand alone in front of him.",
    abilities = {
        { "Giant Fists", "A hit on the closest player every two seconds. It lands twice unless somebody else is within ten yards to share it.", 335298 },
        { "Hateful Gaze", "The energy dump: he marks the tank, then charges them six seconds later.", 331209 },
        { "Headless Charge", "Anyone the charge passes within eight yards of is hit on the way through.", 339067 },
        { "Destructive Impact", "Steering the charge into one of the four pillars destroys it -- and drops Crumbling Foundation on the whole raid.", 332969 },
        { "Collapsing Foundation", "Steering the charge into a wall instead: raid-wide damage and no pillar removed. Either way he is stunned for twelve seconds.", 332197 },
        { "Destructive Stomp", "Raid-wide damage every 20 to 25 seconds, announced before it lands.", 332318 },
        { "Falling Rumble", "Five random players every 15 to 18 seconds, each also seeding a stonequake pool underfoot.", 332552 },
        { "Gruesome Rage", "At 30% health he enrages for the rest of the fight.", 341250 },
    },
    loot = { 182981, 182984, 182999, 183005, 183006, 183016, 183022, 184026 },
})

AddDCGroupBoss(CASTLE_NATHRIA, {
    encID = 905009, rootID = 905480, order = 9,
    name = "The Stone Legion Generals",
    lore = "Kaal and Grashaal command the stone legion that has always held Revendreth's walls. They are still holding them, for a master who no longer deserves it, and Prince Renathal has come along to change their minds by force.",
    overview = "Two generals, one on the ground and one in the air, swapping roles twice. Either dropping to 50% locks into Hardened Stoneform -- only Renathal's Shattering Blast breaks it, and it is fuelled by the adds the raid kills.",
    members = {
        {
            headerID = 905481, name = "General Kaal", display = 98155, entry = 168112,
            icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-StoneLegionGenerals",
            blurb = "Starts on the ground. Goes ranged when Grashaal lands, and comes back to the front line in the final phase.",
            abilities = {
                { "Serrated Swipe", "A tank hit every 20 seconds while she is on the front line.", 334929 },
                { "Heart Rend", "Four random players every 25 seconds.", 334765 },
                { "Wicked Blade", "Raid-wide damage every 30 seconds, in every phase.", 333387 },
                { "Ricocheting Shuriken", "Her ranged-phase filler: a random player every 15 seconds.", 343086 },
            },
        },
        {
            headerID = 905490, name = "General Grashaal", display = 98156, entry = 168113,
            blurb = "Starts airborne and bombs the raid from above, then lands and takes the front line for the middle phase.",
            abilities = {
                { "Stone Spike", "Five random players every 15 to 20 seconds while he is in the air.", 170926 },
                { "Crystalize", "Every 60 seconds: a channel on a random player, then a burst on them and everyone within eight yards, then a meteor.", 339690 },
                { "Stone Fist", "His tank hit once he is on the ground.", 342425 },
                { "Seismic Upheaval", "Grounded phase: five waves a second apart across the entire raid, repeating every 30 seconds.", 337595 },
                { "Reverberating Eruption", "Every 35 seconds a mark is placed at a random player; five seconds later it erupts and leaves unstable ground behind.", 344496 },
            },
        },
        {
            headerID = 905500, name = "Prince Renathal", display = 98426, entry = 172652,
            blurb = "Not a boss -- he is the phase mechanic. Renathal is the only thing on the platform that can break a general's stoneform, and the raid has to fuel him to do it.",
            abilities = {
                { "Hardened Stoneform", "At 50% health a general locks itself down and becomes immune, summoning a Goliath and three Commandos three seconds later.", 329636 },
                { "Shattering Blast", "Killing Commandos feeds Renathal anima. At full, he shatters the stoneform -- and both generals swap roles.", 332683 },
                { "Soldier's Oath", "When the first general dies, the survivor takes their oath and fights harder for it.", 336212 },
            },
        },
    },
    loot = { 182991, 183032, 184027 },
})

AddDCBoss(CASTLE_NATHRIA, {
    encID = 905010, rootID = 905540, order = 10,
    name = "Sire Denathrius", display = 96942, entry = 167406,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Denathrius",
    lore = "The master of Revendreth, and the reason every soul in it has been bled. He fights with Remornia in hand -- a living blade, and a member of his court in her own right -- and he does not believe for a moment that this ends with him losing.",
    overview = "Three stages with an intermission. At 70% the March of the Penitent moves the raid to the Sanctum floor and Remornia joins the fight in her own body; at 40% she becomes his sword again. Energy drives a different empowered command in each stage.",
    abilities = {
        { "Burden of Sin", "On the pull every player is given four stacks, ticking damage the whole fight. Cleansing Pain is what removes them.", 326699 },
        { "Cleansing Pain", "A stage-one tank hit every 25 seconds. Each hit strips one stack of Burden of Sin and spawns an Echo of Sin.", 326707 },
        { "Feeding Time", "Stage one: three players marked, then two Echoes of Sin on each of them five seconds later. Heroic replaces this with Night Hunter.", 327039 },
        { "Blood Price", "The whole raid is immobilised, then hit and knocked back several seconds later. Runs in stages one and three.", 326994 },
        { "Command: Ravage", "Stage one's energy dump: Remornia carves a zone of Desolation into the floor at a random player. It stays for the rest of the stage.", 327227 },
        { "Command: Massacre", "Stage two's energy dump, and the fight's signature: twelve telegraphed lines sweep the Sanctum floor. Contact is lethal, not merely damaging.", 330042 },
        { "Command: Sinister Reflection", "Stage three's energy dump: a reflection of the Sire himself is summoned to be tanked.", 333979 },
        { "Wracking Pain", "A stage-two tank cleave every 20 seconds.", 329181 },
        { "Hand of Destruction", "Every 45 seconds in stages two and three: a hand is summoned and detonates six seconds later.", 333932 },
        { "Impale", "Remornia's own kit in stage two: three or four players marked every 25 seconds and impaled six seconds later. On heroic each impact leaves a zone of Rancor.", 329951 },
        { "Crimson Chorus", "The four Crimson Cabalists that spawn in stage two channel it from the moment they arrive.", 329711 },
        { "Indignation", "Opens stage three.", 326005 },
        { "Shattering Pain", "Stage three, every 25 seconds: a hit on the tank followed by a knockback three seconds later.", 332619 },
        { "Fatal Finesse", "Stage three, every 30 seconds on three or four players. Heroic adds Smoldering Ire zones behind it.", 332797 },
    },
    loot = { 183036, 184030, 184031 },
})

DCJournal.AddBossModel(905010, {
    name = "Remornia", creatureDisplayID = 96665, creatureEntry = 168156,
})

-- =====================================================================
--  The Lordaeron-extension clones -- maps 821, 822 and 2921.
--
--  These three are copies of instances the base journal already documents in
--  full, running on private map ids so their exits can land on map 751 and
--  their tuning can move without touching the shared stock dungeon. Their
--  bosses, ability text, spell icons and models are therefore CLONED from the
--  base data rather than retyped -- see DCJournal.CloneInstance above.
--
--  Loot handling differs per instance and the difference is not cosmetic:
--    821 / 822  were raised to the level of their zones on 2026-12-26 and drop
--               the gear of that level instead of stock's: copyLoot is off, the
--               generator brings the live lists (DCJournal.SetMapLoot).
--    2921       Naxxramas (160) carries its own loot templates
--               (351000-351036, the classic 60 Naxx set -- Desecrated tokens,
--               Splinter of Atiesh), which have nothing to do with the WotLK
--               10/25 lists the base Naxxramas entry documents. Its loot is
--               therefore copied OFF and rebuilt below from the live DB.
-- =====================================================================

-- ---------------------------------------------------------------------
--  Stratholme (DC) -- map 821, 5-player dungeon. Level 150, heroic 158; the
--  Mythic row in dungeon_access_template is shut on purpose.
-- ---------------------------------------------------------------------
local STRATHOLME_DC = 906000

DCJournal.CloneInstance(236, {
    id             = STRATHOLME_DC,
    tier           = 81,
    name           = "Stratholme (DC)",
    lore           = "The Dark Chaos cut of the plagued city, standing in the Eastern Plaguelands of the Lordaeron extension rather than on the shared realm map. The Scarlet Crusade still holds the western districts and Baron Rivendare still holds the Slaughterhouse. The city is as strong as the zone around it: level 150 to enter, and a Heroic mode for groups of level 160.",
    mapID          = 821,
    order          = 4,
    copyLoot       = false,
    difficulties   = { players = 5, modes = { "Normal", "Heroic" } },
})

-- WorldMapArea 1277 is map 821's own row (stock Stratholme's is 765), so this is
-- what tells the two "Stratholme"s apart when the journal opens on the instance
-- the player is standing in.
DCJournal.RegisterInstanceWorldMapArea(1277, STRATHOLME_DC)

-- ---------------------------------------------------------------------
--  Scholomance (DC) -- map 822, 5-player dungeon. Same shape as 821.
-- ---------------------------------------------------------------------
local SCHOLOMANCE_DC = 907000

DCJournal.CloneInstance(767, {
    id             = SCHOLOMANCE_DC,
    tier           = 81,
    name           = "Scholomance (DC)",
    lore           = "The necromantic academy beneath Caer Darrow, cloned onto Dark Chaos' own map so that its four exits open onto the Western Plaguelands of the Lordaeron extension. The Barov estate, the crypts and Darkmaster Gandling's lesson plan are unchanged -- this is the classic school, not the later remodel. It is as strong as the zone around it: level 146 to enter, and a Heroic mode for groups of level 160.",
    mapID          = 822,
    order          = 5,
    copyLoot       = false,
    difficulties   = { players = 5, modes = { "Normal", "Heroic" } },
})

DCJournal.RegisterInstanceWorldMapArea(1278, SCHOLOMANCE_DC)  -- stock Scholomance is 763

-- ---------------------------------------------------------------------
--  Naxxramas (160) -- map 2921, raid for 10 to 40 players.
--
--  Entered from the Plaguewood runestone on map 751. `dungeon_access_template`
--  has one row (difficulty 2, level 160), so no difficulty selector.
--
--  The rooms and the fifteen bosses are those of the base entry, so places and
--  pins are cloned. The fights are our own since 2026-12-26: what stands here
--  is what the scripts in src/server/scripts/DC/Naxx40/ do, with their timings.
--  Icons use the stock spells, which every client has. No amounts on purpose.
--
--  The LOOT is level 160 since 2026-12-26 (items 506000 to 506388): the classic
--  items under their old names, and tokens for nineteen Tier 3 sets.
-- ---------------------------------------------------------------------
local NAXXRAMAS_160 = 908000

local NAXX160 = DCJournal.CloneInstance(754, {
    id             = NAXXRAMAS_160,
    tier           = 81,
    isRaid         = true,
    name           = "Naxxramas (160)",
    lore           = "Kel'Thuzad's necropolis hangs over the Plaguewood again, and its gate stands open. Four wings, fifteen masters, and a lich who has had years to mend what the last raid broke: Patchwerk sews himself back together, Razuvious has chained his students to crystals, and the dead of the four wings answer when Kel'Thuzad calls them. Any raid from ten to forty players may enter; the bosses match its size.",
    mapID          = 2921,
    order          = 5,
    hideDifficulty = true,
    copyLoot       = false,
    copyAbilities  = false,
})

DCJournal.RegisterInstanceWorldMapArea(1223, NAXXRAMAS_160)  -- stock Naxxramas is 535

SetClonedBoss(NAXXRAMAS_160, NAXX160, "Anub'Rekhan", {
    rootID = 908200, display = 15931, entry = 351009,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-AnubRekhan",
    overview = "A beetle lord with two Crypt Guards at his side. His tank leads him around the edge of the room when the swarm comes, everybody else keeps out of it. At 66% and 33% health he dives below the floor, and his spikes hunt one player.",
    abilities = {
        { "Impale", "Every 20 seconds spikes break out of the floor in a line towards a random player and throw everybody on that line into the air.", 28783 },
        { "Locust Swarm", "First after one to two minutes, then every 90 seconds. A cloud of locusts surrounds him, silences everybody near him and hurts them more the longer they stay. The tank keeps walking, the raid stays well away, and another Crypt Guard joins the fight.", 28785 },
        { "Burrow", "At 66% and 33% health he disappears below the floor for 20 seconds. Corpse Scarabs crawl out in three groups until he comes back up: kill them in that time.", 26381 },
        { "Pursuing Spikes", "While he is below the floor his spikes hunt one player, two in a large raid. They start slowly and get faster, and after half the time they choose somebody else. If they hunt you, run, and lead them away from the others.", 67574 },
        { "Corpse Scarabs", "Every dead player and every dead Crypt Guard bursts into a swarm of scarabs.", 28785 },
    },
})

SetClonedBoss(NAXXRAMAS_160, NAXX160, "Grand Widow Faerlina", {
    rootID = 908220, display = 15940, entry = 351007,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Grand Widow Faerlina",
    overview = "Faerlina frenzies about once a minute, and only the death of a Worshipper takes the frenzy away. Keep the Worshippers alive and kill one of them each time she frenzies.",
    abilities = {
        { "Frenzy", "First after 60 to 80 seconds, then every minute. Her blows come much faster and harder until Widow's Embrace ends it.", 28798 },
        { "Widow's Embrace", "What a dying Worshipper leaves behind. After a frenzy it calms her for a full minute; without one it only wins 30 seconds. Her Poison Bolt Volley pauses as well.", 28732 },
        { "Poison Bolt Volley", "Every 7 to 15 seconds poison strikes about a third of the raid. Cleanse it.", 28796 },
        { "Rain of Fire", "Every 8 to 18 seconds fire falls on a random player. Leave the area.", 28794 },
    },
})

SetClonedBoss(NAXXRAMAS_160, NAXX160, "Maexxna", {
    rootID = 908240, display = 15928, entry = 351006,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Maexxna",
    overview = "The fight runs in steps of 40 seconds: Web Wrap, spiderlings, Web Spray. Free the player in the cocoon quickly, and have the tank at full health when the spray comes. Below 30% she frenzies.",
    abilities = {
        { "Web Wrap", "Every 40 seconds one player is thrown into the web on the wall and wrapped in a cocoon; two from 15 players, three from 30. Attack the cocoon from a distance to free him.", 28622 },
        { "Hatching Cocoon", "A cocoon that nobody opens hatches after 20 seconds: four spiderlings climb out of it, and four more every 20 seconds until the player is free.", 28622 },
        { "Web Spray", "Every 40 seconds everybody is stunned for some seconds. Heal over time and shields on the tank carry him through it.", 29484 },
        { "Summon Spiderlings", "Ten seconds before each Web Spray eight spiderlings appear. Kill them before the spray holds the raid.", 28622 },
        { "Poison Shock", "Every 10 seconds poison bursts out in front of her. Only the tank stands there.", 28741 },
        { "Necrotic Poison", "Every 30 seconds on the tank: he can hardly be healed until somebody cures the poison.", 54121 },
        { "Frenzy", "Below 30% health she strikes faster and harder until the end.", 54123 },
    },
})

SetClonedBoss(NAXXRAMAS_160, NAXX160, "Noth the Plaguebringer", {
    rootID = 908260, display = 16590, entry = 351008,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Noth the Plaguebringer",
    overview = "Noth fights on the floor for 110 seconds, then watches from his balcony for 70 seconds while his champions attack. When he returns from the balcony for the third time he goes berserk.",
    abilities = {
        { "Curse of the Plaguebringer", "Fifteen seconds after he comes down and about every minute from then on. If the curse is not removed within ten seconds, the plague breaks out and spreads to everybody nearby.", 29213 },
        { "Blink", "Every 30 seconds he cripples those around him, blinks away and forgets whom he was fighting. The tanks have to catch him again.", 29208 },
        { "Plagued Warriors", "Three of them rise every 30 seconds while he is on the floor.", 52611 },
        { "Balcony", "Four champions or guardians rise twice each time he is up there. Guardians cast Arcane Explosion: fight them away from the healers.", 29216 },
    },
})

SetClonedBoss(NAXXRAMAS_160, NAXX160, "Heigan the Unclean", {
    rootID = 908280, display = 16309, entry = 351005,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Heigan the Unclean",
    overview = "The floor of his room is divided into four parts, and all but one of them erupt at the same time. Move with the safe part. It starts at the entrance, walks to the far end and back again.",
    abilities = {
        { "Eruption", "Slime shoots out of three of the four parts of the floor. In the first phase every 10 seconds, in the dance every 4 seconds. The first safe part is always the one next to the entrance.", 29371 },
        { "Decrepit Fever", "Every 22 to 25 seconds: a disease that takes half of the health of everybody near him. Cure it, and stay out of its reach.", 29998 },
        { "Spell Disruption", "Every 10 seconds everybody near him casts much more slowly for a while. Casters stay on the platform.", 29310 },
        { "Safety Dance", "After 90 seconds he goes to his platform and wraps it in a Plague Cloud for 45 seconds. Nobody can stay there: the whole raid dances on the floor.", 29350 },
    },
})

SetClonedBoss(NAXXRAMAS_160, NAXX160, "Loatheb", {
    rootID = 908300, display = 16110, entry = 351020,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Loatheb",
    overview = "Healing works for five seconds out of twenty. Everybody who can heal does so in that time; shields always work. The spores decide how fast the fight ends, and Inevitable Doom decides when it has to.",
    abilities = {
        { "Necrotic Aura", "For 15 seconds no healing works on anybody. A warning comes three seconds before it ends, then there are five seconds to heal. Start long spells during the warning, so that they land when the aura is gone.", 55593 },
        { "Summon Spore", "A spore every 30 seconds in a small raid, every 13 in the largest. Its death helps five players next to it: more critical strikes, and no threat.", 32079 },
        { "Deathbloom", "Every 6 seconds poison bursts out around him.", 29865 },
        { "Inevitable Doom", "First after two minutes, then every 30 seconds, and every 15 seconds after the sixth: everybody is struck by shadow ten seconds later. Go into it with full health.", 29204 },
    },
})

SetClonedBoss(NAXXRAMAS_160, NAXX160, "Instructor Razuvious", {
    rootID = 908320, display = 16582, entry = 351036,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Instructor Razuvious",
    overview = "No player can withstand his blows, only his own students can. Each of them is chained to a crystal at the east wall: whoever touches it steers a student for 90 seconds. Taunt with one, let the next one take over, and keep them alive. No priest is needed.",
    abilities = {
        { "Obedience Crystals", "Two students and two crystals for a small raid, three from 20 players, four from 30. Use a crystal and a student obeys you: he can taunt his teacher, protect himself and strike. When he gets free, somebody has to take him again.", 55520 },
        { "Taunt (student)", "Forces Razuvious to attack the student for 20 seconds. Take turns.", 29060 },
        { "Bone Barrier (student)", "The student takes much less damage for 20 seconds. Use it right before the taunt.", 29061 },
        { "Unbalancing Strike", "Every 30 seconds a blow that would kill any tank.", 26613 },
        { "Disrupting Shout", "Every 25 seconds a shout strikes everybody in the room. Heal the raid up again.", 55543 },
        { "Jagged Knife", "Every 10 to 20 seconds a random player bleeds heavily for a few seconds.", 55550 },
    },
})

SetClonedBoss(NAXXRAMAS_160, NAXX160, "Gothik the Harvester", {
    rootID = 908340, display = 16279, entry = 351035,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Gothik the Harvester",
    overview = "A gate divides the room into a living and a dead side. Gothik sends his students to the living side, and each one that dies rises again as a spirit on the dead side. After his last wave he comes down himself. A raid that stays together on one side gets the gate opened after two minutes.",
    abilities = {
        { "Living Students", "Trainees with Death Plague, death knights with Shadow Mark, and riders whose Shadow Bolt Volley finds everybody who carries that mark. Kill the riders first.", 27825 },
        { "Spectral Students", "What dies on the living side comes back here: trainees with Arcane Explosion, death knights with Whirlwind, riders that drain life, and their horses.", 27989 },
        { "Harvest Soul", "Every 15 seconds he harvests the souls of the raid and lowers everybody's attributes. It adds up: do not take too long.", 28679 },
        { "Shadow Bolt", "He casts it at his target without a pause.", 29317 },
        { "Teleport", "Every 20 seconds he changes the side of the gate. At 30% health the gate opens and he stays where he is.", 29216 },
    },
})

SetClonedBoss(NAXXRAMAS_160, NAXX160, "The Four Horsemen", {
    rootID = 908360,
    lore = "The four strongest death knights of Naxxramas, and Kel'Thuzad's own guard. Thane Korth'azz fights with fire, Lady Blaumeux with shadow, Highlord Mograine with the runeblade he earned in death, and Sir Zeliek with the Light, which still answers him although he begs the living to run.",
    overview = "Four bosses in four corners, and each of them marks everybody near him. Marks add up: the third one hurts, the fourth is dangerous, the fifth kills. Two tanks are enough. They hold Korth'azz and Mograine in their corners and change places at three marks. Near each of the two casters at least one player has to stand all the time, and these players take turns as well. At 50% and at 20% health each horseman takes much less damage for 20 seconds.",
    members = {
        { headerID = 908361, name = "Thane Korth'azz", display = 16155, entry = 351039,
          blurb = "Needs a tank and a group that stays close to share his meteor.",
          abilities = {
            { "Mark of Korth'azz", "On everybody near him, every 20 seconds in a small raid, every 12 in the largest. It lasts 25 seconds, so somebody who leaves loses his marks.", 28832 },
            { "Meteor", "Every 15 seconds on his target. The damage is shared by everybody within reach: stand together.", 28884 },
        } },
        { headerID = 908365, name = "Highlord Mograine", display = 16139, entry = 351037,
          icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Four Horseman",
          blurb = "Needs a tank, who changes places with the one at Korth'azz.",
          abilities = {
            { "Mark of Mograine", "On everybody near him, as often as the marks of the others.", 28834 },
            { "Unholy Shadow", "Every 15 seconds his target is struck by shadow, which goes on burning for a while.", 28882 },
        } },
        { headerID = 908369, name = "Lady Blaumeux", display = 16153, entry = 351040,
          blurb = "Stays in her corner and casts. A healer or a caster near her is enough, no tank.",
          abilities = {
            { "Mark of Blaumeux", "On everybody near her, as often as the marks of the others.", 28833 },
            { "Shadow Bolt", "At the nearest player.", 57374 },
            { "Void Zone", "Every 15 seconds a dark area opens below a player. Leave it at once.", 28863 },
            { "Unyielding Pain", "If nobody stands within 45 yards of her, the whole raid is struck again and again.", 57381 },
        } },
        { headerID = 908375, name = "Sir Zeliek", display = 16154, entry = 351038,
          blurb = "Stays in his corner and casts, as Blaumeux does.",
          abilities = {
            { "Mark of Zeliek", "On everybody near him, as often as the marks of the others.", 28835 },
            { "Holy Bolt", "At the nearest player.", 57376 },
            { "Holy Wrath", "Every 15 seconds. It jumps from player to player and gets stronger with each jump: keep apart near him.", 28883 },
            { "Condemnation", "If nobody stands within 45 yards of him, the whole raid is struck again and again.", 57377 },
        } },
    },
})

SetClonedBoss(NAXXRAMAS_160, NAXX160, "Patchwerk", {
    rootID = 908400, display = 16174, entry = 351028,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Patchwerk",
    overview = "He hits hard and he hits fast, and three times he stops for four seconds to sew on a new part: at 75%, 50% and 25% health. Each part gives him one more attack, and he keeps them all. After seven minutes he goes berserk.",
    abilities = {
        { "Hateful Strike", "About every second he strikes one of the two players next to his tank who has the most health. A second tank next to the first one takes these blows.", 22859 },
        { "Meat Cleaver", "From 75% health on: every 10 seconds he cuts everybody in front of him. Only the tanks stand there.", 29665 },
        { "Bile Gland", "From 50% health on: every 15 seconds a puddle of bile below a random player, two from 25 players. Leave it.", 27807 },
        { "Flesh Hook", "From 25% health on: every 20 seconds he pulls a player who keeps away from him to his feet, and stomps a moment later. Run away from him as soon as you land.", 63301 },
        { "Frenzy", "At 5% health he attacks faster and harder.", 28131 },
        { "Slime Bolt", "After seven minutes he is berserk and covers the raid with slime.", 32309 },
    },
})

SetClonedBoss(NAXXRAMAS_160, NAXX160, "Grobbulus", {
    rootID = 908420, display = 16035, entry = 351003,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Grobbulus",
    overview = "He leaves poison clouds behind him that keep growing. The tank leads him slowly around the room, so that there is always clean floor to stand on. After nine minutes he goes berserk.",
    abilities = {
        { "Poison Cloud", "Every 15 seconds he drops a cloud where he stands. It grows for more than a minute.", 28240 },
        { "Mutating Injection", "A random player bursts after ten seconds and leaves another cloud. Run to the edge of the room behind the boss. It comes faster the less health Grobbulus has left.", 28169 },
        { "Slime Spray", "Every 20 seconds he sprays slime in front of him. Everybody who is hit brings a Fallout Slime into the fight: only the tank stands in front.", 28157 },
    },
})

SetClonedBoss(NAXXRAMAS_160, NAXX160, "Gluth", {
    rootID = 908440, display = 16064, entry = 351004,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Gluth",
    overview = "Zombies come out of the gratings all the time, and each one that reaches Gluth heals him by 5%. Keep them away from him, and kill them quickly after each Decimate. Two tanks change places because of Mortal Wound.",
    abilities = {
        { "Mortal Wound", "Every 10 seconds: his target can be healed less and less. The tanks change places after four wounds.", 25646 },
        { "Decimate", "First after 110 seconds, then every 105 seconds. All players and all zombies drop to 5% health, and the zombies walk to Gluth. Kill them on the way.", 28374 },
        { "Zombie Chow", "One every 12 seconds in a small raid, two every 6 seconds in the largest. Their blows make the victim take more damage.", 28353 },
        { "Enrage", "Every 10 seconds he attacks faster and harder until somebody takes it from him.", 28371 },
        { "Terrifying Roar", "Every 20 seconds everybody near him flees in fear.", 29685 },
    },
})

SetClonedBoss(NAXXRAMAS_160, NAXX160, "Thaddius", {
    rootID = 908460, display = 16137, entry = 351000,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Thaddius",
    overview = "First Stalagg and Feugen, each on his own platform and both dead within five seconds of each other. Then jump down to Thaddius himself. From there on everything turns on the charge you carry: stand with those who have the same one. After six minutes he goes berserk.",
    abilities = {
        { "Stalagg: Power Surge", "Every 19 seconds he attacks much faster for a while.", 28134 },
        { "Feugen: Static Field", "Every 3 seconds he burns the mana of everybody near him, and what he burned comes back as damage.", 28135 },
        { "Magnetic Pull", "Every 20 seconds the two tanks fly to the other platform and change their enemy.", 28337 },
        { "Tesla Coils", "If one of the two is led too far away from his platform, his coil strikes players of the raid with lightning.", 28297 },
        { "Polarity Shift", "Every 30 seconds everybody gets a positive or a negative charge. Players with different charges hurt each other when they stand close; every neighbour with the same charge raises your damage.", 28089 },
        { "Chain Lightning", "Every 15 seconds lightning jumps from player to player.", 28167 },
        { "Ball Lightning", "If nobody stands in his reach he throws it at his target. Keep a tank at his feet.", 28299 },
    },
})

SetClonedBoss(NAXXRAMAS_160, NAXX160, "Sapphiron", {
    rootID = 908480, display = 16033, entry = 351018,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Sapphiron",
    overview = "A frost wyrm who takes to the air every 80 seconds. When he draws breath, Frozen Runes light up on the floor: stand in one of them or behind the ice of a frozen player, or the breath kills you. Below 11% health he stays on the ground. Resistance to frost is not needed.",
    abilities = {
        { "Frost Aura", "The cold hurts the whole raid all the time, at every moment of the fight.", 28531 },
        { "Cleave and Tail Sweep", "Every 10 seconds he strikes everybody in front of him and everybody behind him. Fight at his sides.", 55697 },
        { "Life Drain", "Every 24 seconds a curse on two to five players that hurts them and heals him. Remove it.", 28542 },
        { "Blizzard", "A storm drifts through the room, another one every few seconds. Walk out of its way.", 28560 },
        { "Icebolt", "In the air he freezes two players, up to four in a large raid. The ice bursts on everybody who stands close to them, so keep apart. The frozen players are safe from the breath.", 28526 },
        { "Frozen Runes", "They light up when the breath is announced. You have eight seconds to reach one. The runes and the blocks of ice are gone when he lands.", 56432 },
        { "Frost Breath", "The blast kills everybody in the room who has no protection.", 28524 },
    },
})

SetClonedBoss(NAXXRAMAS_160, NAXX160, "Kel'Thuzad", {
    rootID = 908500, display = 15945, entry = 351019,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-KelThuzad",
    lore = "Kel'Thuzad was the first of the Lich King's servants among the living, and the one who carried the plague of undeath to Lordaeron. Arthas killed him and brought him back as a lich. From Naxxramas he commanded the Scourge in the Plaguelands, and he has come back to it: his phylactery was never destroyed.",
    overview = "For almost four minutes his army comes out of the rooms around him: hold the middle. Then he fights himself, and everybody keeps ten yards away from the others. At 45% health he calls for help: Guardians of Icecrown, and one after the other the shades of four bosses that you have beaten in the wings.",
    abilities = {
        { "Army of the Dead", "Soldiers of the Frozen Wastes burst when they touch somebody: shoot them on their way. Abominations belong to the tanks, Soul Weavers have to be kept away from the group. The smaller the raid, the fewer of them come.", 17473 },
        { "Frostbolt", "Every 2 to 10 seconds a very hard one at the tank. Interrupt it.", 28478 },
        { "Frostbolt Volley", "Every 15 to 30 seconds at the whole raid.", 28479 },
        { "Shadow Fissure", "Every 25 seconds below a random player. It kills everybody who still stands in it when it bursts.", 27810 },
        { "Frost Blast", "Every 45 seconds a player freezes, and others within ten yards as well: two players in a raid of ten, up to twelve in a raid of forty. The frozen ones lose all their health in a few seconds: heal them at once.", 27808 },
        { "Detonate Mana", "Every 30 seconds the mana of a random player bursts and strikes everybody around him.", 27819 },
        { "Chains of Kel'Thuzad", "Every 90 seconds, only in raids of 25 players or more: he takes control of one to three players.", 28410 },
        { "Guardians of Icecrown", "One of them comes after the call for help at 45% health, up to four in a large raid. The second tank holds them away from the raid.", 28470 },
        { "Shades of the Wings", "Then the shade of one boss from each wing, 40 seconds apart. The Spider Wing sends Anub'Rekhan or Faerlina, the Plague Wing Noth or Heigan, the Construct Wing Patchwerk or Thaddius, the Military Wing Razuvious or Mograine, and each brings the attack he is known for. Kill a shade before the next one comes.", 22650 },
    },
})

-- Loot: Naxx40/15_level_160_loot.sql, epics first, then the tokens for Tier 3 (made by journal2.py from the same data, not by hand).
-- The chest of the Four Horsemen belongs to all four.
DCJournal.AddClonedLoot(NAXX160, "Anub'Rekhan", {
    506052, 506053, 506054, 506055, 506056, 506006, 506013, 506020, 22726 })
DCJournal.AddClonedLoot(NAXX160, "Grand Widow Faerlina", {
    506038, 506057, 506058, 506059, 506060, 506006, 506013, 506020, 22726 })
DCJournal.AddClonedLoot(NAXX160, "Maexxna", {
    506037, 506039, 506061, 506062, 506117, 506008, 506015, 506022, 22726 })
DCJournal.AddClonedLoot(NAXX160, "Noth the Plaguebringer", {
    506047, 506074, 506075, 506086, 506087, 506088, 506089, 506007, 506014, 506021, 22726 })
DCJournal.AddClonedLoot(NAXX160, "Heigan the Unclean", {
    506080, 506091, 506092, 506093, 506111, 506007, 506014, 506021, 22726 })
DCJournal.AddClonedLoot(NAXX160, "Loatheb", {
    506033, 506094, 506095, 506096, 506099, 506003, 506010, 506017, 22726 })
DCJournal.AddClonedLoot(NAXX160, "Instructor Razuvious", {
    506073, 506076, 506077, 506078, 506079, 506116, 506009, 506016, 506023, 22726 })
DCJournal.AddClonedLoot(NAXX160, "Gothik the Harvester", {
    506081, 506082, 506083, 506090, 506114, 506009, 506016, 506023, 22726 })
DCJournal.AddClonedLoot(NAXX160, "The Four Horsemen", {
    506030, 506041, 506043, 506084, 506085, 506113, 506000, 506001, 506002, 22726 })
DCJournal.AddClonedLoot(NAXX160, "Patchwerk", {
    506046, 506048, 506050, 506063, 506064, 506005, 506012, 506019, 22726 })
DCJournal.AddClonedLoot(NAXX160, "Grobbulus", {
    506036, 506042, 506065, 506066, 506069, 506005, 506012, 506019, 22726 })
DCJournal.AddClonedLoot(NAXX160, "Gluth", {
    506045, 506067, 506068, 506070, 506115, 506005, 506006, 506007, 506009, 506012, 506013, 506014,
    506016, 506019, 506020, 506021, 506023, 22726 })
DCJournal.AddClonedLoot(NAXX160, "Thaddius", {
    506034, 506040, 506071, 506072, 506112, 506004, 506011, 506018, 22726 })
DCJournal.AddClonedLoot(NAXX160, "Sapphiron", {
    506097, 506098, 506100, 506101, 506102, 506103, 506104, 506105, 506106, 506118, 23545, 23547,
    23548, 23549 })
DCJournal.AddClonedLoot(NAXX160, "Kel'Thuzad", {
    506031, 506032, 506035, 506044, 506049, 506051, 506107, 506108, 506109, 506110, 506119, 506024,
    506025, 506026, 506027 })

-- The Tier 3 sets of level 160, one per role. Spec flags: 1 first, 2 second, 4 third talent tree. The page has room
-- for eight pieces; the ninth is the ring.
for _, set in ipairs({
    { "Dreadnaught's Battlegear", 1, 4, 506200 },
    { "Dreadnaught's Warplate", 1, 3, 506210 },
    { "Redemption Armor", 2, 1, 506220 },
    { "Redemption Bulwark", 2, 2, 506230 },
    { "Redemption Battlegear", 2, 4, 506240 },
    { "Cryptstalker Armor", 3, 7, 506250 },
    { "Bonescythe Armor", 4, 7, 506260 },
    { "Vestments of Faith", 5, 3, 506270 },
    { "Vestments of Lost Faith", 5, 4, 506280 },
    { "Gravelord Battlegear", 6, 7, 506290 },
    { "Gravelord Bulwark", 6, 7, 506300 },
    { "The Earthshatterer", 7, 4, 506310 },
    { "The Earthshatterer's Storm", 7, 1, 506320 },
    { "The Earthshatterer's Fury", 7, 2, 506330 },
    { "Frostfire Regalia", 8, 7, 506340 },
    { "Plagueheart Raiment", 9, 7, 506350 },
    { "Dreamwalker Raiment", 11, 4, 506360 },
    { "Dreamwalker Starlight", 11, 1, 506370 },
    { "Dreamwalker Wildhide", 11, 2, 506380 },
}) do
    local pieces = {}
    for i = 0, 7 do
        pieces[i + 1] = set[4] + i
    end
    DCJournal.AddLootSet({
        name = set[1], itemLevel = 568, tierLabel = "T3", classID = set[2], specFlags = set[3], items = pieces,
        source = "Made at Light's Hope Chapel on the level 160 map from the Desecrated tokens and Wartorn scraps of Naxxramas (160). Kel'Thuzad holds the ring, the ninth piece.",
    })
end

-- ---------------------------------------------------------------------
--  Shadowfang Keep (Cataclysm) -- map 825, 5-player dungeon.
--
--  NOT a clone. The base journal's "Shadowfang Keep" (instance 64, map 33) is
--  the CLASSIC keep -- Rethilgore, Fenrus, Archmage Arugal. Map 825 is the
--  Cataclysm remake fought by the Forsaken and the Gilnean survivors, and only
--  two bosses (Silverlaine, Springvale) even appear in both. Cloning it would
--  have listed three bosses that are not in the instance and omitted three
--  that are, so this one is written out.
--
--  Every spell id below is read from the live boss scripts in
--  src/server/scripts/DC/ShadowfangKeepCata/, not from retail trivia, and the
--  timings are the ones those scripts schedule. Where a mechanic is
--  heroic-only the text says so, because a single normal-mode row would be
--  wrong for two of the three difficulties this instance ships with.
--
--  LOOT: the live lists, brought by the generator (DCJournal.SetMapLoot).
--  Level 132, heroic 158 since 2026-12-26; the Mythic row is shut on purpose.
--
--  Art: all five UI-EJ-BOSS-*.blp files ship in
--  Custom/Client patches needed/Interface/EncounterJournal/ (verified), so the
--  icons are set explicitly -- without one the boss list falls back to
--  SetPortrait on a display id with no baked portrait and draws a red "?".
-- ---------------------------------------------------------------------
local SFK_CATA = 909000

DCJournal.AddInstance({
    id             = SFK_CATA,
    tier           = 81,
    name           = "Shadowfang Keep (Cataclysm)",
    lore           = "Arugal is long dead and his keep has changed hands. Lord Godfrey and the Gilnean nobles who murdered Sylvanas fled here, and the Forsaken came after them -- so the halls above Pyrewood are now held by traitors, their hired dead, and the worgen spirits that never left. The walk in is the same doorway in Silverpine Forest; almost nothing behind it is.",
    buttonIcon     = "Interface\\EncounterJournal\\UI-EJ-DUNGEONBUTTON-ShadowfangKeep",
    smallIcon      = "Interface\\LFGFrame\\LFGIcon-ShadowfangKeep",
    background     = "Interface\\EncounterJournal\\UI-EJ-BACKGROUND-ShadowfangKeep",
    loreBackground = "Interface\\EncounterJournal\\UI-EJ-LOREBG-ShadowfangKeep",
    mapID          = 825,
    order          = 3,
    difficulties   = { players = 5, modes = { "Normal", "Heroic" } },
})

DCJournal.RegisterInstanceWorldMapArea(1276, SFK_CATA)  -- stock Shadowfang Keep is 764

AddDCBoss(SFK_CATA, {
    encID = 909001, rootID = 909100, order = 1,
    name = "Baron Ashbury", display = 34610, entry = 5046962,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Baron Ashbury",
    lore = "One of Godfrey's fellow conspirators, and the one who took to undeath best. Ashbury does not fight for the keep so much as demonstrate, on whoever walks in, what he has learned about how long a body can be kept from dying.",
    overview = "A healing check built on a single repeating trick: the party is dropped to almost nothing, then handed the health back. On heroic he changes form at 25% and stops giving it back.",
    abilities = {
        { "Asphyxiate", "Every 15 seconds (20 on heroic) the whole party is choked down towards 1 health. It does not kill by itself -- what follows it does.", 93423 },
        { "Stay of Execution", "Cast seven seconds after every Asphyxiate, healing the party back up. Interrupting it is the mistake: the party is at 1 health when it goes out.", 93468 },
        { "Pain and Suffering", "A channel on a random player every 6 seconds, and his steady damage between the Asphyxiate cycles.", 93605 },
        { "Wracking Pain", "Heroic only: an extra party-wide hit slotted in eight seconds after Pain and Suffering, but only when the next Asphyxiate is still far enough away.", 93720 },
        { "Dark Archangel", "Heroic only, at 25% health. He takes the archangel form and the Stay of Execution safety net ends with it.", 93757 },
    },
})

AddDCBoss(SFK_CATA, {
    encID = 909002, rootID = 909120, order = 2,
    name = "Baron Silverlaine", display = 37288, entry = 5003887,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Baron Silverlaine",
    lore = "The keep's rightful lord, murdered in his own hall and never allowed to leave it. The worgen that Arugal loosed on his household are still here too, and Silverlaine can call them back one at a time.",
    overview = "A summoning fight. He is not dangerous on his own -- the danger is which of the old worgen he pulls out of the walls, and the set is chosen at random each pull.",
    abilities = {
        { "Veil of Shadow", "A healing-reduction curse on the tank every few seconds. Heroic replaces it with Cursed Veil, which hits the whole party instead.", 23224 },
        { "Summon Worgen Spirit", "At 75% and 35% (90/60/30 on heroic, so three spirits instead of two) he raises one of Arugal's old lieutenants. Which ones is randomised on pull.", 93857 },
        { "Spirit of Wolf Master Nandos", "Howling Rage every 5 seconds -- a party-wide howl that has to be healed through.", 93899 },
        { "Spirit of Odo the Blindwatcher", "Blinding Shadows on the tank every 5 seconds.", 93864 },
        { "Spirit of Razorclaw the Butcher", "Spectral Rush, a charge at a random player every 4 seconds.", 93924 },
        { "Spirit of Rethilgore", "Soul Drain on the tank every 8 seconds.", 93927 },
        { "Lupine Spectre", "Heroic only: the summoned spirit brings a spectral wolf of its own, which claws whatever the spirit is on.", 94199 },
    },
})

AddDCBoss(SFK_CATA, {
    encID = 909003, rootID = 909140, order = 3,
    name = "Commander Springvale", display = 37287, entry = 5004278,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Commander Springvale",
    lore = "Springvale broke his own paladin oaths to hold this place and was rewarded with something that keeps him standing. He fights like a Light-sworn commander still, only nothing he casts is the Light any more.",
    overview = "A shield fight. He empowers himself on a timer and the party has to deal with what the empowerment turns into -- on heroic, with his own guard alive and feeding him.",
    abilities = {
        { "Malefic Strike", "His opening melee ability, from 5 seconds and repeating.", 93685 },
        { "Desecration", "Dropped on a random player from 9.5 seconds. Ground that must not be stood in.", 93687 },
        { "Shield of the Perfidious", "The absorb he wraps himself in once Unholy Power builds. Heroic also puts it on his summoned guard.", 93693 },
        { "Word of Shame", "Heroic only: a debuff on a random player, immediately followed by another Shield of the Perfidious.", 93852 },
        { "Unholy Empowerment", "Heroic only: his Wailing Guardsman and Tormented Officer feed him this every 28-30 seconds. Killing the adds is what stops the shields.", 93844 },
        { "Screams of the Past", "Heroic only, from the Wailing Guardsman: a party-wide scream every 14 seconds.", 7074 },
        { "Shield Wall", "Heroic only: the Tormented Officer drops to a shield wall at 20% health rather than dying quietly.", 91463 },
    },
})

AddDCBoss(SFK_CATA, {
    encID = 909004, rootID = 909160, order = 4,
    name = "Lord Walden", display = 34612, entry = 5046963,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Lord Walden",
    lore = "The least martial of Godfrey's circle and by far the most inventive. Walden has spent his exile in the keep's laboratory brewing things, and the fight is essentially a demonstration of what he has bottled.",
    overview = "A mixture fight: he conjures one potion after another and the party's job is to not be standing where each one lands.",
    abilities = {
        { "Conjure Frost Mixture", "From 8 seconds and repeating -- his most frequent cast and the one the floor fills with.", 93505 },
        { "Ice Shards", "A self-centred burst of shards, on a 22-second cycle in normal. On heroic it is slaved to the Mystery Toxin instead of running on its own timer.", 93527 },
        { "Conjure Poisonous Mixture", "Thrown at a random player from 31 seconds.", 93697 },
        { "Conjure Mystery Toxin", "Heroic only, from 10 seconds: an unknown brew that also pulls the next Ice Shards forward to 12 seconds.", 93695 },
        { "Toxic Coagulant", "The lingering result of his mixtures -- stacking it to Fully Coagulated is what freezes a player in place.", 93572 },
    },
})

AddDCBoss(SFK_CATA, {
    encID = 909005, rootID = 909180, order = 5,
    name = "Lord Godfrey", display = 34611, entry = 5046964,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-Lord Godfrey",
    lore = "The man who shot Sylvanas Windrunner in the back and then ran here to be out of reach of what she became. He is out of allies, out of the keep's upper halls, and entirely unrepentant.",
    overview = "A ranged fight with adds. He shoots, he raises ghouls out of the floor, and at intervals he stops shooting single targets and empties both pistols into the room.",
    abilities = {
        { "Mortal Wound", "A stacking tank debuff from 3-4 seconds. It is what makes the fight a healing problem rather than a damage one.", 93675 },
        { "Cursed Bullets", "Aimed at a random player. Heroic uses a stronger version.", 93629 },
        { "Summon Bloodthirsty Ghouls", "From 6 seconds: he raises ghouls to hold the party while he keeps his distance.", 93707 },
        { "Pistol Barrage", "He turns on the spot and sprays the room. Announced before it starts -- the whole party has to be out of the arc, not just the tank.", 93520 },
    },
})

-- ---------------------------------------------------------------------
--  Gilneas City -- map 815, 5-player dungeon, level 130 to 136, one mode.
--  Turtle WoW's dungeon with fights of our own; spell ids and timings are
--  those of src/server/scripts/DC/GilneasCity/ and GilneasCity/05 (SmartAI).
--  Loot: DCJournal.SetMapLoot at the end of DarkChaos_Instances.lua.
-- ---------------------------------------------------------------------
local GILNEAS_CITY = 910000

DCJournal.AddInstance({
    id             = GILNEAS_CITY,
    tier           = 81,
    name           = "Gilneas City",
    lore           = "Behind the Greymane Wall the capital of Gilneas has gone on without the world. King Genn Greymane shut the gates and let nobody in or out, and in the years that followed the worgen took whole streets of the city. What is left is ruled by a king who trusts no one, by the Regent-Lords who whisper to him, and by packs that hunt between the houses. The way in is a gate at the Greymane Wall in Silverpine Forest.",
    buttonIcon     = "Interface\\EncounterJournal\\UI-EJ-DUNGEONBUTTON-DC-GilneasCity",
    smallIcon      = "Interface\\LFGFrame\\LFGIcon-ShadowfangKeep",
    background     = "Interface\\EncounterJournal\\UI-EJ-BACKGROUND-DC-GilneasCity",
    loreBackground = "Interface\\EncounterJournal\\UI-EJ-LOREBG-DC-GilneasCity",
    mapID          = 815,
    order          = 1,
    hideDifficulty = true,
})

DCJournal.RegisterInstanceWorldMapArea(3235, GILNEAS_CITY)

AddDCBoss(GILNEAS_CITY, {
    encID = 910001, rootID = 910100, order = 1,
    name = "Matthias Holtz", display = 17386, entry = 5840003,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-DC-17386",
    lore = "Holtz hunted worgen for a living until there were more of them than of him. He holds the first streets behind the gate, and he no longer asks what comes through it before he shoots.",
    overview = "A hunter who fights at the tank's side. Nothing here needs more than steady healing on the tank.",
    abilities = {
        { "Net", "Thrown at the tank every 14 seconds. It holds in place, so do not leave the tank with an open flank of enemies.", 31290 },
        { "Fire Blast", "A burst of fire at the tank every 11 seconds, his hardest hit.", 47721 },
        { "Multi-Shot", "Every 13 seconds, and it finds everyone who stands beside the tank.", 18651 },
    },
})

AddDCBoss(GILNEAS_CITY, {
    encID = 910002, rootID = 910120, order = 2,
    name = "Packmaster Ragetooth", display = 736, entry = 5840004,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-DC-736",
    lore = "The largest worgen of the southern streets, and the one the others wait for. The people who lived here are gone, and the pack has kept their houses.",
    overview = "Two spells, and one of them scatters the group. Clear the street around him first: a feared player runs into whatever is left.",
    abilities = {
        { "Howl of Terror", "Every 30 seconds everyone close to him flees in fear. Fear Ward, Tremor Totem or a few steps of distance beat it.", 39048 },
        { "Shadow Bolt", "Shot at the tank every 12 seconds.", 16410 },
    },
})

AddDCBoss(GILNEAS_CITY, {
    encID = 910003, rootID = 910140, order = 3,
    name = "Judge Sutherland", display = 5830, entry = 5840005,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-DC-5830",
    lore = "Sutherland passes sentence for the king. There have been no acquittals since the wall was closed, and the court sees no reason to begin with strangers.",
    overview = "A caster who hardly pauses. Every spell but Blast Wave goes at the tank; interrupt what you can and stay out of close range otherwise.",
    abilities = {
        { "Fireball", "His opener, then every 8 seconds at the tank.", 37329 },
        { "Mind Blast", "Every 10 seconds at the tank.", 41374 },
        { "Holy Smite", "Every 9 seconds at the tank.", 20696 },
        { "Blast Wave", "Every 25 seconds fire bursts out around him, hurting and slowing everyone close.", 20229 },
    },
})

AddDCBoss(GILNEAS_CITY, {
    encID = 910004, rootID = 910160, order = 4,
    name = "Dustivan Blackcowl", display = 2045, entry = 5840006,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-DC-2045",
    lore = "Blackcowl hunts from the shadows, and he will tell you that these streets were cleared by his hand alone. He has stopped asking whether what he clears away still walks on two legs.",
    overview = "He waits in stealth. A melee fight with a bleed to heal through, and at half health he is hard to hit for a while.",
    abilities = {
        { "Sinister Strike", "His strike against the tank, every 8 seconds.", 46558 },
        { "Rend", "A bleed on the tank, renewed every 15 seconds.", 17153 },
        { "Gouge", "Takes the tank out of the fight for a moment about every half minute. He turns to someone else until it ends.", 12540 },
        { "Evasion", "Once, at 50% health: he dodges most melee blows. Spells still hit.", 5277 },
    },
})

AddDCBoss(GILNEAS_CITY, {
    encID = 910005, rootID = 910180, order = 5,
    name = "Marshal Magnus Greystone", display = 1689, entry = 5840007,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-DC-1689",
    lore = "Greystone commands what remains of the royal guard and has walled himself in with it before the keep. He has orders to let nobody pass, and he is the last man in Gilneas who still follows orders.",
    overview = "The hardest melee hits before the keep. Let the armour debuff run out between hits if the group has a second tank.",
    abilities = {
        { "Sunder Armor", "Every 12 seconds the tank's armour drops a little further. It stacks.", 25051 },
        { "Slam", "A heavy blow at the tank every 10 seconds.", 52026 },
        { "Holy Fire", "Every 25 seconds a random player burns, with damage over time after the hit.", 29522 },
    },
})

AddDCGroupBoss(GILNEAS_CITY, {
    encID = 910006, rootID = 910200, order = 6,
    name = "Regent-Lady Celia and Regent-Lord Mortimer Harlow",
    lore = "The Harlows are the king's oldest friends and the reason he has no others. They keep his house, answer his letters and stand in every doorway between him and his people. Nobody in the city remembers a time when they looked any older.",
    overview = "Both fight together, wherever you begin. At half health each one drops the human shape: from then on that one only sends out Blast Waves. Bring them down one after the other, so that only one dragonkin burns the room at a time. The Harlow Family Chest opens when both are dead.",
    members = {
        {
            headerID = 910201, name = "Regent-Lady Celia Harlow", display = 8769, entry = 5840001,
            icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-DC-8769",
            blurb = "She curses random players from a distance. The three effects add up on a player who is unlucky: dispel what you can.",
            abilities = {
                { "Corruption", "On a random player every 6 seconds.", 60016 },
                { "Immolate", "On a random player every 8 seconds: a hit, then fire over time.", 29928 },
                { "Shadow Word: Pain", "On a random player every 11 seconds.", 30854 },
                { "Blast Wave", "Below 50% health, as a dragonkin: every 25 seconds fire hits and slows everyone near her. She casts nothing else then.", 20229 },
            },
        },
        {
            headerID = 910220, name = "Regent-Lord Mortimer Harlow", display = 2051, entry = 5840002,
            icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-DC-2051",
            blurb = "He stays on the tank and burns the floor under the melee fighters.",
            abilities = {
                { "Holy Strike", "A strike against the tank every 9 seconds.", 17284 },
                { "Consecration", "Every 12 seconds the ground around him burns. Step out of it, and pull him out of it.", 69930 },
                { "Blast Wave", "Below 50% health, as a dragonkin: every 25 seconds fire hits and slows everyone near him. He casts nothing else then.", 20229 },
            },
        },
    },
})

AddDCBoss(GILNEAS_CITY, {
    encID = 910007, rootID = 910240, order = 7,
    name = "Genn Greymane", display = 29613, entry = 5840000,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-DC-29613",
    lore = "The king of Gilneas built a wall against the world and found out that he had locked the worst of it in with him. He waits at the top of his keep, long past listening, with every advisor he trusted dead on the floors below.",
    overview = "A single target fight that asks for a healer who keeps the tank and one cursed player alive at the same time. Remove Curse helps a lot.",
    abilities = {
        { "Curse of Agony", "On a random player every 10 to 15 seconds. Remove it as soon as you can.", 37334 },
        { "Mortal Strike", "Every 17 to 20 seconds at the tank: a heavy hit that halves healing for a while.", 16856 },
        { "Drain Life", "Every 20 to 25 seconds he draws life out of the tank and heals himself. Interrupt it.", 17620 },
        { "Fear", "Once, at 50% health: a random player close to him flees.", 22678 },
    },
})

-- ---------------------------------------------------------------------
--  Scarlet Citadel -- map 816, 5-player dungeon, level 132 to 136, Heroic
--  and Mythic at 230. Our own dungeon in the first Monastery that stock never
--  opened; names from Turtle WoW. Spell ids and timings are those of
--  src/server/scripts/DC/ScarletCitadel/. Loot of Normal: SetMapLoot; on
--  Heroic and Mythic the bosses pay the level 230 band instead.
-- ---------------------------------------------------------------------
local SCARLET_CITADEL = 911000

DCJournal.AddInstance({
    id             = SCARLET_CITADEL,
    tier           = 81,
    name           = "Scarlet Citadel",
    lore           = "Beneath the halls that adventurers know lies the older monastery, which the Scarlet Crusade kept shut and spoke of to no one. While the wings above fell again and again, High General Abbendis gathered what was left of the Crusade down here: its fist fighters, its sorcerers, and an inquisition that has begun to use the very magic it burns others for. The way in is the old armory door in the foyer of the Scarlet Monastery. Heroic and Mythic open at level 230, where every boss leaves gear of that level instead of the items listed for Normal.",
    buttonIcon     = "Interface\\EncounterJournal\\UI-EJ-DUNGEONBUTTON-ScarletMonastery",
    smallIcon      = "Interface\\LFGFrame\\LFGIcon-ScarletMonastery",
    background     = "Interface\\EncounterJournal\\UI-EJ-BACKGROUND-ScarletMonastery",
    loreBackground = "Interface\\EncounterJournal\\UI-EJ-LOREBG-ScarletMonastery",
    mapID          = 816,
    order          = 2,
    difficulties   = { players = 5, modes = { "Normal", "Heroic", "Mythic" } },
})

AddDCBoss(SCARLET_CITADEL, {
    encID = 911001, rootID = 911100, order = 1,
    name = "Sacred Fist Daelus", display = 2603, entry = 5842000,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-DC-2603",
    lore = "Daelus teaches the Crusade to fight without weapons, because the Light needs none. His disciples would die for him, and he has made that part of the lesson.",
    overview = "Kill the disciples first: while one of them stands, Daelus takes half the damage.",
    abilities = {
        { "Call Disciples", "At 70% and at 35% health two Sacred Fist Disciples join the fight. He takes half the damage until both are dead.", 0 },
        { "Uppercut", "Every 13 to 17 seconds he knocks the tank away. Fight him with a wall behind the tank.", 18072 },
        { "Ground Smash", "Every 18 to 22 seconds he stuns everyone close to him.", 12734 },
        { "Frenzy", "At 20% health he strikes faster until the end.", 8269 },
    },
})

AddDCBoss(SCARLET_CITADEL, {
    encID = 911002, rootID = 911120, order = 2,
    name = "Darkcaller Rayn", display = 10404, entry = 5842001,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-DC-10404",
    lore = "The Crusade burned Rayn's books and kept Rayn. What is practised in the small cloister is not in any prayer book, and the guards at its door have been told not to ask.",
    overview = "An optional boss in the small cloister off the courtyard. The way on does not lead past Rayn, and Abbendis does not wait for this death.",
    abilities = {
        { "Shadow Shock", "At a random player within 20 yards every 6 to 8 seconds.", 17234 },
        { "Shadow Word: Pain", "On a random player every 11 to 14 seconds. Dispel it.", 17146 },
        { "Shadow Bolt Volley", "Every 15 to 19 seconds at everyone nearby.", 17228 },
        { "Summon Felhunters", "At 60% health two Bound Felhunters come in. Pick them up before they reach the healer.", 0 },
    },
})

AddDCBoss(SCARLET_CITADEL, {
    encID = 911003, rootID = 911140, order = 3,
    name = "Grand Sorcerer Ardaeus", display = 10413, entry = 5842002,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-DC-10413",
    lore = "Heroes of the Crusade stand in stone around the chamber of Ardaeus. He has found a way to make them serve a little longer, and he is not sentimental about what is left of them.",
    overview = "Three times two statues wake. Kill them as they come, or the last third of the fight is against five.",
    abilities = {
        { "Awaken Statues", "At 75%, 50% and 25% health a knight and a magister step down from their pedestals.", 0 },
        { "Arcane Bolt", "Shot at the tank every 4 to 5 seconds. Interrupts give the healer room.", 15254 },
        { "Flamestrike", "Every 13 to 16 seconds under a random player. Leave the fire.", 16102 },
        { "Arcane Explosion", "Every 14 to 18 seconds around him.", 15253 },
    },
})

AddDCBoss(SCARLET_CITADEL, {
    encID = 911004, rootID = 911160, order = 4,
    name = "High Inquisitor Mariella", display = 16014, entry = 5842003,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-DC-16014",
    lore = "Mariella has drawn confessions out of the innocent for so long that she no longer needs the tools. She holds court in the upper courtyard behind the cages.",
    overview = "An interrupt fight. Keep Mind Blast for the interrupts and expect a hard finish when she turns to shadow.",
    abilities = {
        { "Mind Blast", "Cast at the tank every 11 to 14 seconds, her hardest hit. Interrupt it.", 17287 },
        { "Shadow Word: Pain", "On a random player every 10 to 13 seconds. Dispel it.", 17146 },
        { "Shadow Bolt Volley", "Every 16 to 20 seconds at everyone nearby.", 17228 },
        { "Psychic Scream", "Every 30 to 36 seconds the players close to her flee in fear.", 22884 },
        { "Summon Felhunters", "At 60% health two Bound Felhunters come in from both sides.", 0 },
        { "Shadowform", "At 35% health: she takes less physical damage and her shadow spells hit harder.", 22917 },
    },
})

AddDCBoss(SCARLET_CITADEL, {
    encID = 911005, rootID = 911180, order = 5,
    name = "High General Abbendis", display = 10431, entry = 5842004,
    icon = "Interface\\EncounterJournal\\UI-EJ-BOSS-DC-10431",
    lore = "Abbendis has lost every wing, every captain and every battle above ground, and calls it a test. She waits before the altar of the cathedral with the last of her guard in the chapel behind her.",
    overview = "She cannot be attacked before Daelus, Ardaeus and Mariella are dead. Then it is a fight about her helpers: a guard and a chaplain, twice.",
    abilities = {
        { "To Arms", "At 66% and at 33% health a guard and a chaplain come out of the chapel behind the altar. Kill the chaplain first.", 0 },
        { "Cleave", "Every 7 to 10 seconds. Only the tank belongs in front of her.", 40504 },
        { "Holy Fire", "On a random player every 14 to 18 seconds: a hit, then fire over time.", 17142 },
        { "Hammer of Justice", "Every 24 to 30 seconds she stuns a player near her, never the tank.", 13005 },
        { "Consecration", "Every 20 to 24 seconds the ground around her burns. Pull her out of it.", 20922 },
        { "Frenzy", "At 20% health she strikes faster until the end.", 8269 },
    },
})

--[[  Template for adding more (copy & adapt) ---------------------------

-- Use openWorld=true to list under the "Open World" tab (like the Giant Isles),
-- or tier=<existing tier id> to list under a normal expansion in Dungeon/Raid.
DCJournal.AddInstance({ id = 900200, openWorld = true, name = "My World Bosses", lore = "...",
    buttonIcon = "Interface\\EncounterJournal\\UI-EJ-DUNGEONBUTTON-Default",
    background = "Interface\\EncounterJournal\\UI-EJ-BACKGROUND-Default" })
DCJournal.AddBoss(900200, { id = 900201, name = "My Boss", lore = "...", firstSectionID = 900301 })
DCJournal.AddAbility({ id = 900301, name = "Cleave", description = "Hits everyone in front.",
    encounterID = 900201, iconSpellID = 845 })
DCJournal.AddBossModel(900201, { name = "My Boss", creatureDisplayID = 14403, creatureEntry = 12345 })
DCJournal.AddLoot(900201, 19019)
DCJournal.AddLootSet({ name = "My Set", itemLevel = 200, tierLabel = "DC1", source = "Drops from My Boss.",
    classID = 1, items = { 19019 } })

------------------------------------------------------------------- ]]
