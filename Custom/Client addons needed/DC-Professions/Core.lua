--[[
    DC-Professions Core.lua
    =======================

    The Professions window: professions above Grand Master, as Dark Chaos runs them.

    - Ranks go on past Grand Master (450): Illustrious Grand Master 525 at level 100, Zen Master
      600 at 120, Exalted Master 675 at 140 and Chaos Master 750 at 160.
    - A third primary profession opens at level 80.
    - Mining, Herbalism, Skinning, Alchemy, Enchanting, Jewelcrafting and Inscription have a kit
      that works from the bags: a tool and two accessories, uncommon (5 Artisan's Tokens) or rare
      (15 tokens and two of a zone's signature material), sold by the Artisan Quartermaster in the
      Jade Forest, or epic, crafted by another profession from a pattern the Quartermaster sells
      for 25 tokens. The crafting kits work on recipes past Grand Master only.
    - The Grand Master trainers give one profession daily a day, and trade NPCs in Winterspring
      and Hyjal run supply lines and master's tasks.

    - Chaos Master (750) earns the profession's title (Chaos Alchemist and so on), for the whole
      account. Crafts of the 80-160 tier, gathers from skill 425 up and crafting orders filled count on
      weekly leaderboards; after the weekly reset the top places get Artisan's Tokens by mail.
    - The crafting orders board in the Jade Forest: a player posts an order for a recipe of the 80-160
      tier with its reagents and a tip; a crafter who knows the recipe fills it at the board, and the
      product (with the crafter's name, perhaps a Masterwork) comes by mail. Orders.lua.

    Most of what is shown comes from the client: the skill list, free profession slots
    (UnitCharacterPoints), the bags, the quest log and the open trade skill. The rest comes from
    the server's PROF module (DC-AddonProtocol): the recipes known of those the character can learn,
    the titles held, and this week's crafts, gathers and places. Without the protocol the window
    shows the client's part only.

    This file holds the namespace, the data, the reads the pages draw from, the page registry,
    events and slash commands. Window.lua builds the window, Overview.lua the overview page,
    Crafting.lua the crafting page that opens in place of the stock trade skill window, Orders.lua the
    crafting orders page.
]]

DCProfessions = DCProfessions or {}
local P = DCProfessions

P.VERSION = "1.4.1"
P.ADDON_NAME = "DC-Professions"

-- ============================================================================
-- Data
-- ============================================================================

P.MAX_SKILL = 750
P.TOKEN_ITEM = 380000
-- DC.ThirdProfession.UnlockLevel as the realm ships it
P.THIRD_SLOT_LEVEL = 80
P.MAX_PRIMARY = 3

-- Rank caps, the level a rank is trained at and the skill it needs.
P.RANKS = {
    { cap = 75, name = "Apprentice", level = 5, skill = 0 },
    { cap = 150, name = "Journeyman", level = 10, skill = 50 },
    { cap = 225, name = "Expert", level = 20, skill = 125 },
    { cap = 300, name = "Artisan", level = 35, skill = 200 },
    { cap = 375, name = "Master", level = 50, skill = 275 },
    { cap = 450, name = "Grand Master", level = 65, skill = 350 },
    { cap = 525, name = "Illustrious Grand Master", level = 100, skill = 425 },
    { cap = 600, name = "Zen Master", level = 120, skill = 500 },
    { cap = 675, name = "Exalted Master", level = 140, skill = 575 },
    { cap = 750, name = "Chaos Master", level = 160, skill = 650 },
}

-- The kit: what each piece does while it is in the bags (dc_profession_kit). A gathering kit's tool works on
-- every node or corpse, its accessories only on one that is not grey; a crafting kit only on recipes past Grand
-- Master (dc_professions.cpp: ApplyKitPerks, NewTierYellowSkill). Only the best piece of a kind counts.
P.KIT_SLOTS = {
    { label = "Tool", perk = "%d%% chance of twice the %s from a %s." },
    { label = "First accessory", perk = "%d%% chance of a bonus %s from a %s that is not grey." },
    { label = "Second accessory", perk = "%d%% chance of the zone's signature material from a %s that is not grey." },
}

P.CRAFT_KIT_SLOTS = {
    { label = "Tool", perk = "%d%% chance of one more of a stackable product." },
    { label = "First accessory", perk = "%d%% chance to keep one reagent (up to rare quality)." },
    { label = "Second accessory", perk = "%d%% chance of one more skill point from a recipe that is not grey." },
}

-- Tier 1 (uncommon) and tier 2 (rare): the quality name and what the Quartermaster asks. Tier 3 (epic) is
-- crafted by another profession; the Quartermaster sells its pattern.
P.KIT_TIERS = {
    { name = "Uncommon", tokens = 5 },
    { name = "Rare", tokens = 15, materials = 2 },
    { name = "Epic", tokens = 25 },
}

-- What each crafting profession calls its recipes, for the epic pieces' patterns.
P.PATTERN_WORDS = {
    [164] = "plans", [165] = "pattern", [197] = "pattern", [202] = "schematic", [755] = "design",
    [773] = "technique", [333] = "formula", [171] = "recipe",
}

function P:KitChance(def, slot, tier)
    if not def.kit then
        return def.kitToolChance
    end
    if tier == 3 then
        return def.kitEpicChance[slot]
    elseif tier == 2 then
        return def.kitRareChance[slot]
    end
    return def.kitChance[slot]
end

-- What one kit piece of a profession does, with its chance (tier 1 unless told otherwise).
function P:KitPerk(def, slot, tier)
    local chance = self:KitChance(def, slot, tier or 1)
    if def.crafting then
        if slot == 1 and def.toolPerk then
            return string.format(def.toolPerk, chance)
        end
        return string.format(self.CRAFT_KIT_SLOTS[slot].perk, chance)
    end
    local perk = self.KIT_SLOTS[slot].perk
    if slot == 1 then
        return string.format(perk, chance, def.yield, def.source)
    elseif slot == 2 then
        return string.format(perk, chance, (tier == 3 and def.epicBonus) or def.bonus, def.source)
    end
    return string.format(perk, chance, def.source)
end

--[[
    id          skill line id
    name        the enUS skill line name, as GetSkillLineInfo gives it
    spell       a spell of the profession: its name (other locales) and icon
    icon        the icon when the spell gives none
    primary     counts against the primary profession slots
    kit         the uncommon kit pieces, tool first; a gathering kit says what the tool yields, from
                what, and the first accessory's bonus item
    kitChance   each piece's chance in percent, as dc_profession_kit has it
    kitRare     the rare pieces, with kitRareChance, and kitMaterial: the signature material they cost
    kitEpic     the epic pieces, with kitEpicChance, and kitEpicMakers: the profession that crafts each
                one; epicBonus replaces bonus for a gathering kit's epic first accessory
    kitTool     a kit of one piece instead: the rare tool a capstone quest gives (phase 4.4d: Blacksmithing,
                Engineering, Leatherworking, Tailoring), with kitToolChance, kitToolQuest (the quest's title)
                and kitToolSource (the boss that drops its quest item, and where)
    crafting    the kit works on crafts (Crafting perks); toolPerk replaces the tool's perk text
    crafts      opens a trade skill window: the crafting page lists it
]]
-- The gear crafts' tool: most of their products do not stack, so the tool keeps a reagent instead.
local GEAR_TOOL_PERK = "%d%% chance of one more of a stackable product; anything else keeps a reagent instead."

P.PROFESSIONS = {
    { id = 171, name = "Alchemy", spell = 2259, icon = "Trade_Alchemy", primary = true, crafts = true,
      kit = { 380050, 380051, 380052 }, kitChance = { 5, 5, 5 }, crafting = true,
      kitRare = { 380053, 380054, 380055 }, kitRareChance = { 10, 10, 10 }, kitMaterial = 380031,
      kitEpic = { 380089, 380090, 380091 }, kitEpicChance = { 15, 15, 15 }, kitEpicMakers = { 755, 202, 773 } },
    { id = 164, name = "Blacksmithing", spell = 2018, icon = "Trade_BlackSmithing", primary = true, crafts = true,
      crafting = true, kitTool = 380148, kitToolChance = 10, toolPerk = GEAR_TOOL_PERK,
      kitToolQuest = "Blackfathom Deeps: Swallowed by the Deep", kitToolSource = "Aku'mai in Blackfathom Deeps" },
    { id = 333, name = "Enchanting", spell = 7411, icon = "Trade_Engraving", primary = true, crafts = true,
      kit = { 380056, 380057, 380058 }, kitChance = { 5, 5, 5 }, crafting = true,
      kitRare = { 380059, 380060, 380061 }, kitRareChance = { 10, 10, 10 }, kitMaterial = 380034,
      kitEpic = { 380092, 380093, 380094 }, kitEpicChance = { 15, 15, 15 }, kitEpicMakers = { 164, 197, 773 },
      toolPerk = "%d%% chance of one more of a stackable product; an enchant keeps a reagent instead." },
    { id = 202, name = "Engineering", spell = 4036, icon = "Trade_Engineering", primary = true, crafts = true,
      crafting = true, kitTool = 380150, kitToolChance = 10, toolPerk = GEAR_TOOL_PERK,
      kitToolQuest = "Crescent Grove: Salvaged from the Legion", kitToolSource = "Master Raxxieth in Crescent Grove" },
    { id = 182, name = "Herbalism", spell = 2366, icon = "Spell_Nature_NatureTouchGrow", primary = true,
      kit = { 380013, 380014, 380015 }, kitChance = { 5, 5, 5 }, yield = "herbs", source = "plant",
      bonus = "Volatile Life",
      kitRare = { 380043, 380044, 380045 }, kitRareChance = { 10, 10, 10 }, kitMaterial = 380031,
      kitEpic = { 380083, 380084, 380085 }, kitEpicChance = { 15, 15, 15 }, kitEpicMakers = { 202, 197, 755 },
      epicBonus = "Mote of Harmony" },
    { id = 773, name = "Inscription", spell = 45357, icon = "INV_Inscription_Tradeskill01", primary = true,
      crafts = true, kit = { 380068, 380069, 380070 }, kitChance = { 5, 5, 5 }, crafting = true,
      kitRare = { 380071, 380072, 380073 }, kitRareChance = { 10, 10, 10 }, kitMaterial = 380033,
      kitEpic = { 380098, 380099, 380100 }, kitEpicChance = { 15, 15, 15 }, kitEpicMakers = { 165, 171, 197 } },
    { id = 755, name = "Jewelcrafting", spell = 25229, icon = "INV_Misc_Gem_01", primary = true, crafts = true,
      kit = { 380062, 380063, 380064 }, kitChance = { 5, 5, 5 }, crafting = true,
      kitRare = { 380065, 380066, 380067 }, kitRareChance = { 10, 10, 10 }, kitMaterial = 380030,
      kitEpic = { 380095, 380096, 380097 }, kitEpicChance = { 15, 15, 15 }, kitEpicMakers = { 202, 164, 202 } },
    { id = 165, name = "Leatherworking", spell = 2108, icon = "INV_Misc_ArmorKit_17", primary = true, crafts = true,
      crafting = true, kitTool = 380152, kitToolChance = 10, toolPerk = GEAR_TOOL_PERK,
      kitToolQuest = "Timbermaw Hold: The First Den", kitToolSource = "Ursol in Timbermaw Hold" },
    { id = 186, name = "Mining", spell = 2575, icon = "Trade_Mining", primary = true, crafts = true,
      kit = { 380010, 380011, 380012 }, kitChance = { 5, 5, 5 }, yield = "ore", source = "deposit or vein",
      bonus = "Volatile Earth",
      kitRare = { 380040, 380041, 380042 }, kitRareChance = { 10, 10, 10 }, kitMaterial = 380032,
      kitEpic = { 380080, 380081, 380082 }, kitEpicChance = { 15, 15, 15 }, kitEpicMakers = { 164, 755, 333 },
      epicBonus = "Mote of Harmony" },
    { id = 393, name = "Skinning", spell = 8613, icon = "INV_Misc_Pelt_Wolf_01", primary = true,
      kit = { 380016, 380017, 380018 }, kitChance = { 5, 1, 5 }, yield = "leather", source = "corpse",
      bonus = "Pristine Hide",
      kitRare = { 380046, 380047, 380048 }, kitRareChance = { 10, 2, 10 }, kitMaterial = 380033,
      kitEpic = { 380086, 380087, 380088 }, kitEpicChance = { 15, 3, 15 }, kitEpicMakers = { 164, 165, 333 },
      epicBonus = "Magnificent Hide" },
    { id = 197, name = "Tailoring", spell = 3908, icon = "Trade_Tailoring", primary = true, crafts = true,
      crafting = true, kitTool = 380154, kitToolChance = 10, toolPerk = GEAR_TOOL_PERK,
      kitToolQuest = "Emerald Sanctum: Threads of the Dream", kitToolSource = "the Wakener in the Emerald Sanctum" },
    { id = 185, name = "Cooking", spell = 2550, icon = "INV_Misc_Food_15", crafts = true },
    { id = 129, name = "First Aid", spell = 3273, icon = "Spell_Holy_SealOfSacrifice", crafts = true },
    { id = 356, name = "Fishing", spell = 7620, icon = "Trade_Fishing" },
}

-- Secondary skills in the order the window shows them.
P.SECONDARY_ORDER = { 185, 129, 356 }

-- Quest id ranges the quests panel lists: gathering and crafting dailies, supply lines, master's tasks.
P.QUEST_RANGES = {
    { first = 302000, last = 302089, kind = "daily" },
    { first = 303000, last = 303029, kind = "supply" },
    { first = 303030, last = 303038, kind = "task" },
    { first = 303040, last = 303049, kind = "capstone" },
    { first = 303100, last = 303159, kind = "supply" },
    { first = 303160, last = 303199, kind = "task" },
}

-- Kit piece and signature material names until the item cache has them.
P.KIT_NAMES = {
    [380010] = "Artisan's Mining Pick", [380011] = "Volatile Lodestone", [380012] = "Prospector's Charm",
    [380013] = "Artisan's Herb Sickle", [380014] = "Verdant Seed Pouch", [380015] = "Wildgrower's Charm",
    [380016] = "Artisan's Skinning Knife", [380017] = "Stretched Hide Frame", [380018] = "Huntsman's Charm",
    [380040] = "Elementium Prospector's Pick", [380041] = "Earthbound Lodestone", [380042] = "Seamfinder's Charm",
    [380043] = "Grovewarden's Harvesting Kit", [380044] = "Lifebloom Seed Pouch", [380045] = "Bloomseeker's Charm",
    [380046] = "Rimeblade Skinning Knife", [380047] = "Tanner's Stretching Rack", [380048] = "Trapper's Charm",
    [380050] = "Journeyman's Transmuter Stone", [380051] = "Stoppered Reagent Vials",
    [380052] = "Alchemist's Notebook", [380053] = "Elementium Transmuter Stone",
    [380054] = "Everflowing Vial Rack", [380055] = "Annotated Formulae",
    [380056] = "Etched Elementium Rod", [380057] = "Dust Collector's Pouch", [380058] = "Enchanter's Lexicon",
    [380059] = "Runed Pyrium Rod", [380060] = "Essence Siphon", [380061] = "Arcane Codex",
    [380062] = "Artisan's Jeweler's Kit", [380063] = "Gem Setter's Tweezers", [380064] = "Jeweler's Loupe",
    [380065] = "Elementium Jeweler's Kit", [380066] = "Pyrium Gem Setter", [380067] = "Ruby Monocle",
    [380068] = "Scribe's Inking Set", [380069] = "Pigment Satchel", [380070] = "Scribe's Commonplace Book",
    [380071] = "Master Scribe's Inking Set", [380072] = "Inkwell of Plenty", [380073] = "Illuminated Folio",
    [380080] = "Living Steel Prospector's Pick", [380081] = "Harmonic Lodestone", [380082] = "Leyfinder's Charm",
    [380083] = "Mistcutter Harvesting Kit", [380084] = "Imperial Silk Seed Pouch", [380085] = "Lotusfinder's Charm",
    [380086] = "Living Steel Skinning Knife", [380087] = "Magnificent Stretching Rack",
    [380088] = "Stalker's Charm", [380089] = "Jade Transmuter Stone", [380090] = "Harmonic Vial Rack",
    [380091] = "Formulae of the Four Winds", [380092] = "Runed Living Steel Rod",
    [380093] = "Imperial Silk Essence Pouch", [380094] = "Codex of Harmony", [380095] = "Clockwork Jeweler's Kit",
    [380096] = "Trillium Gem Setter", [380097] = "Serpent's Eye Monocle", [380098] = "Magnificent Inking Set",
    [380099] = "Inkwell of Starlight", [380100] = "Silkbound Folio",
    [380148] = "Fathom-Tempered Smithing Hammer", [380150] = "Infernal Gyro-Spanner",
    [380152] = "Timbermaw Hidecrafter's Kit", [380154] = "Dreamweaver's Spindle",
    [380030] = "Tidewrought Pearl", [380031] = "Wildheart Amber", [380032] = "Felslate Shard",
    [380033] = "Rimefur Pelt", [380034] = "Emberheart Core",
}

P.byId = {}
for _, def in ipairs(P.PROFESSIONS) do
    P.byId[def.id] = def
end

local function Print(text)
    DEFAULT_CHAT_FRAME:AddMessage("|cffFFCC00Professions:|r " .. text)
end
P.Print = Print

--[[
    DCProfessionsDB
        stockCrafting   true: the stock trade skill window opens, not the crafting page
        haveMaterials   the crafting page's "Have materials" filter
        skillUps        the crafting page's "Skill-ups" filter
]]
function P:GetDB()
    if type(DCProfessionsDB) ~= "table" then
        DCProfessionsDB = {}
    end
    return DCProfessionsDB
end

-- ============================================================================
-- Reads
-- ============================================================================

-- Skill line names to definitions: the enUS names, and in other locales the profession
-- spell's name where it matches the skill line (it does for all but Herbalism).
local nameLookup

local function NameLookup()
    if nameLookup then
        return nameLookup
    end
    nameLookup = {}
    for _, def in ipairs(P.PROFESSIONS) do
        nameLookup[def.name] = def
        local spellName = GetSpellInfo and GetSpellInfo(def.spell)
        if spellName and nameLookup[spellName] == nil then
            nameLookup[spellName] = def
        end
    end
    return nameLookup
end

function P:FindDefinition(skillName)
    return NameLookup()[skillName]
end

function P:GetIcon(def)
    local icon
    if GetSpellInfo then
        icon = select(3, GetSpellInfo(def.spell))
    end
    if type(icon) == "string" and icon ~= "" then
        return icon
    end
    return "Interface\\Icons\\" .. def.icon
end

-- The rank a skill cap belongs to (index into RANKS), 0 below Apprentice.
function P:RankIndex(maxRank)
    local index = 0
    for i, rank in ipairs(self.RANKS) do
        if maxRank >= rank.cap then
            index = i
        end
    end
    return index
end

--[[
    The next rank and whether it can be trained now:
        nil                         at the last rank
        rank, "ready"               level and skill are there
        rank, "level"|"skill"|"both"    what is missing
]]
function P:NextRank(skill, maxRank, level)
    local nextRank = self.RANKS[self:RankIndex(maxRank) + 1]
    if not nextRank then
        return nil
    end
    local levelOk = level >= nextRank.level
    local skillOk = skill >= nextRank.skill
    if levelOk and skillOk then
        return nextRank, "ready"
    elseif levelOk then
        return nextRank, "skill"
    elseif skillOk then
        return nextRank, "level"
    end
    return nextRank, "both"
end

--[[
    The professions the character knows, from the skill list:
        { primary = { entry, ... }, secondary = { [skill id] = entry } }
    entry = { def, name, skill, maxRank, abandonable }

    The list hides the skills under a collapsed header, so a collapsed header is opened first.
    It is left open: closing it again would change the list while it is read.
]]
function P:ReadSkills()
    local result = { primary = {}, secondary = {} }
    if not GetNumSkillLines or not GetSkillLineInfo then
        return result
    end

    for _ = 1, 10 do
        local expanded = false
        for index = 1, GetNumSkillLines() do
            local _, isHeader, isExpanded = GetSkillLineInfo(index)
            if isHeader and not isExpanded and ExpandSkillHeader then
                ExpandSkillHeader(index)
                expanded = true
                break
            end
        end
        if not expanded then
            break
        end
    end

    for index = 1, GetNumSkillLines() do
        local name, isHeader, _, skillRank, _, _, skillMaxRank, isAbandonable = GetSkillLineInfo(index)
        local def = not isHeader and name and self:FindDefinition(name)
        if def then
            local entry = {
                def = def, name = name, skill = skillRank or 0, maxRank = skillMaxRank or 0,
                abandonable = not not isAbandonable,
            }
            if def.primary then
                result.primary[#result.primary + 1] = entry
            else
                result.secondary[def.id] = entry
            end
        end
    end
    return result
end

--[[
    Primary profession slots:
        known       primaries learnt
        free        primaries the character may still learn (UnitCharacterPoints' second value)
        locked      true while the third slot waits for P.THIRD_SLOT_LEVEL
]]
function P:PrimarySlots(known)
    local free = 0
    if UnitCharacterPoints then
        local _, professionPoints = UnitCharacterPoints("player")
        free = tonumber(professionPoints) or 0
    end
    free = math.max(0, math.min(free, self.MAX_PRIMARY - known))
    local level = UnitLevel("player") or 1
    local locked = known + free < self.MAX_PRIMARY and level < self.THIRD_SLOT_LEVEL
    return { known = known, free = free, locked = locked }
end

-- Bags only, as the kit counts only there; the bank and keyring do nothing.
function P:HasKitPiece(item)
    if not GetItemCount then
        return false
    end
    return (GetItemCount(item) or 0) > 0
end

--[[
    The piece of a kit slot that counts: the best tier in the bags (epic, then rare, then uncommon).
        item, tier, owned
    With none in the bags: the uncommon piece, tier 1, false.
]]
function P:BestKitPiece(def, slot)
    if def.kitEpic and self:HasKitPiece(def.kitEpic[slot]) then
        return def.kitEpic[slot], 3, true
    end
    if def.kitRare and self:HasKitPiece(def.kitRare[slot]) then
        return def.kitRare[slot], 2, true
    end
    if not def.kit then
        return def.kitTool, 2, self:HasKitPiece(def.kitTool)
    end
    local item = def.kit[slot]
    return item, 1, self:HasKitPiece(item)
end

-- Where a one-piece kit's tool comes from: its capstone quest.
function P:KitToolSource(def)
    return string.format("The %s Grand Master Trainer gives it for the quest \"%s\"; %s drops what it needs.",
        def.name, def.kitToolQuest, def.kitToolSource)
end

function P:GetKitName(item)
    local name = GetItemInfo and GetItemInfo(item)
    return name or self.KIT_NAMES[item] or ("item " .. item)
end

-- What the Quartermaster asks for a piece of a tier.
function P:KitPrice(def, tier)
    local price = self.KIT_TIERS[tier]
    local text = price.tokens .. " Artisan's Tokens"
    if price.materials and def.kitMaterial then
        text = text .. " and " .. price.materials .. " " .. self:GetKitName(def.kitMaterial)
    end
    return text
end

-- Where the epic piece of a slot comes from: the profession that crafts it and what its pattern costs.
function P:KitEpicSource(def, slot)
    local maker = def.kitEpicMakers[slot]
    local makerDef = self.byId[maker]
    return string.format("%s crafts it; the Quartermaster sells the %s for %s.",
        makerDef and makerDef.name or "Another profession", self.PATTERN_WORDS[maker] or "pattern",
        self:KitPrice(def, 3))
end

-- Tokens are a currency: GetItemCount with the bank flag counts the currency slots too.
function P:GetTokenCount()
    if not GetItemCount then
        return 0
    end
    return GetItemCount(self.TOKEN_ITEM, true) or 0
end

-- Profession quests in the quest log: { title, kind, complete }.
function P:ReadQuests()
    local quests = {}
    if not GetNumQuestLogEntries or not GetQuestLogTitle then
        return quests
    end
    for index = 1, GetNumQuestLogEntries() do
        local title, _, _, _, isHeader, _, isComplete, _, questId = GetQuestLogTitle(index)
        if not isHeader and questId then
            for _, range in ipairs(self.QUEST_RANGES) do
                if questId >= range.first and questId <= range.last then
                    quests[#quests + 1] = { title = title, kind = range.kind, complete = isComplete == 1, id = questId }
                    break
                end
            end
        end
    end
    return quests
end

-- Unlearning goes by name: the skill list can change between the click and the answer.
function P:Unlearn(skillName)
    if not AbandonSkill then
        return false
    end
    for index = 1, GetNumSkillLines() do
        local name, isHeader, _, _, _, _, _, isAbandonable = GetSkillLineInfo(index)
        if not isHeader and name == skillName and isAbandonable then
            AbandonSkill(index)
            return true
        end
    end
    return false
end

StaticPopupDialogs["DC_PROFESSIONS_UNLEARN"] = {
    text = "Unlearn %s? The skill and every recipe of it are lost.",
    button1 = ACCEPT or "Accept",
    button2 = CANCEL or "Cancel",
    OnAccept = function(self, data)
        P:Unlearn(data)
    end,
    timeout = 0,
    whileDead = 1,
    hideOnEscape = 1,
    showAlert = 1,
}

-- ============================================================================
-- Pages
-- ============================================================================

--[[
    A page definition, as DC-Progression has them:
        id, order, title, icon, create(page), refresh(page)
]]
P.pages = {}
P.pageOrder = {}

function P:RegisterPage(def)
    self.pages[def.id] = def
    self.pageOrder[#self.pageOrder + 1] = def
    table.sort(self.pageOrder, function(a, b)
        return a.order < b.order
    end)
end

-- ============================================================================
-- Server status (PROF module)
-- ============================================================================

--[[
    P.status, from the server's answer to PROF CMSG_GET_STATUS (dc_professions.cpp):
        enabled
        recipes[skill id]   { known, total }: recipes known of those the character's race and class can
                            learn (trainers, quests, recipe items that drop or are sold, learned with the
                            skill); professions without recipes are left out
        titles[skill id]    { bit, owned }: the title Chaos Master earns (GetTitleName(bit) names it)
        week                { crafts, gathers, orders, craftPlace, gatherPlace, orderPlace, ends, prize }:
                            this week's counts (orders: crafting orders filled), places on the three boards
                            (0 = not on it), when the week ends (server time) and the tokens per place; nil
                            while the weekly boards are off
    nil until the first answer, and always without DC-AddonProtocol.
]]
P.STATUS_MIN_INTERVAL = 5

local function Protocol()
    local protocol = DCAddonProtocol
    if protocol and protocol.Request and protocol.Module and protocol.Module.PROFESSIONS
        and protocol.Opcode and protocol.Opcode.Professions then
        return protocol
    end
    return nil
end
P.Protocol = Protocol

-- At most once per STATUS_MIN_INTERVAL seconds unless forced; the window asks on every show.
function P:RequestStatus(force)
    local protocol = Protocol()
    if not protocol then
        return
    end
    local now = GetTime()
    if not force and self.statusRequestedAt and now - self.statusRequestedAt < self.STATUS_MIN_INTERVAL then
        return
    end
    self.statusRequestedAt = now
    protocol:Request(protocol.Module.PROFESSIONS, protocol.Opcode.Professions.CMSG_GET_STATUS, {})
end

local function OnStatus(data)
    if type(data) ~= "table" then
        return
    end
    local status = { enabled = data.enabled ~= false, recipes = {}, titles = {} }
    for _, row in ipairs(data.p or {}) do
        if type(row) == "table" and row[1] then
            status.recipes[row[1]] = { known = row[2] or 0, total = row[3] or 0 }
        end
    end
    for _, row in ipairs(data.t or {}) do
        if type(row) == "table" and row[1] then
            status.titles[row[1]] = { bit = row[2], owned = row[3] == true }
        end
    end
    local week = data.w
    if type(week) == "table" then
        status.week = {
            crafts = week.c or 0, gathers = week.g or 0, orders = week.o or 0,
            craftPlace = week.cr or 0, gatherPlace = week.gr or 0, orderPlace = week["or"] or 0,
            ends = week.ends, prize = type(week.prize) == "table" and week.prize or {},
        }
    end
    P.status = status
    if P.RequestRefresh then
        P:RequestRefresh()
    end
end

do
    local protocol = Protocol()
    if protocol and protocol.RegisterHandler then
        protocol:RegisterHandler(protocol.Module.PROFESSIONS, protocol.Opcode.Professions.SMSG_STATUS, OnStatus)
    end
end

-- The name of a profession's title, without the player's name ("Chaos Alchemist"), or nil.
function P:GetTitleText(skillId)
    local title = self.status and self.status.titles[skillId]
    local name = title and title.bit and GetTitleName and GetTitleName(title.bit)
    if type(name) ~= "string" then
        return nil
    end
    name = name:gsub("%%s", ""):gsub("^%s+", ""):gsub("%s+$", "")
    return name ~= "" and name or nil
end

-- ============================================================================
-- Events
-- ============================================================================

local REFRESH_EVENTS = {
    "SKILL_LINES_CHANGED", "PLAYER_LEVEL_UP", "BAG_UPDATE", "QUEST_LOG_UPDATE", "CHAT_MSG_SKILL",
    "CHARACTER_POINTS_CHANGED", "CURRENCY_DISPLAY_UPDATE", "LEARNED_SPELL_IN_TAB",
}

-- What changes the server's part: a new recipe, a skill point (which also follows most crafts and gathers).
local STATUS_EVENTS = { CHAT_MSG_SKILL = true, LEARNED_SPELL_IN_TAB = true }

local events = CreateFrame("Frame")
events:RegisterEvent("ADDON_LOADED")
for _, event in ipairs(REFRESH_EVENTS) do
    events:RegisterEvent(event)
end
events:SetScript("OnEvent", function(self, event, arg1)
    if event == "ADDON_LOADED" then
        if arg1 == P.ADDON_NAME then
            P:GetDB()
        end
        return
    end
    -- Bags and the quest log fire in bursts; the window redraws once, on its next frame.
    if P.RequestRefresh then
        P:RequestRefresh()
    end
    if STATUS_EVENTS[event] and P.IsOpen and P:IsOpen() then
        P:RequestStatus()
    end
end)

-- ============================================================================
-- Slash commands
-- ============================================================================

SLASH_DCPROFESSIONS1 = "/professions"
SLASH_DCPROFESSIONS2 = "/dcprof"
SlashCmdList["DCPROFESSIONS"] = function(message)
    local command = strtrim and strtrim((message or ""):lower()) or (message or ""):lower()
    if command == "craft" or command == "crafting" then
        P:Toggle("crafting")
    elseif command == "orders" or command == "order" then
        P:Toggle("orders")
    elseif command == "stock" then
        local db = P:GetDB()
        db.stockCrafting = not db.stockCrafting
        if P.ApplyCraftingTakeover then
            P:ApplyCraftingTakeover()
        end
        if db.stockCrafting then
            Print("professions open the default crafting window. /professions stock switches back.")
        else
            Print("professions open the crafting page (hold Shift for the default window).")
        end
    else
        P:Toggle("overview")
    end
end
