-- ============================================================
-- DC-QoS: Talent Manager Module
-- ============================================================
-- Full-featured talent build manager with templates, save/load,
-- glyph support, inspect hook, and import/export
-- Inspired by Talented addon for WoW 3.3.5a
-- ============================================================

local addon = DCQOS

local function NotifyTalent(message, level, opts)
    if addon.Notify then
        addon:Notify(message, level or "info", opts or { title = "Talents" })
    else
        addon:Print(message, true)
    end
end

-- 3.3.5 StaticPopup frames do not expose a .editBox member; resolve it
-- from the frame name so the name/import/export dialogs work everywhere.
local function GetPopupEditBox(dialog)
    if not dialog then return nil end
    if dialog.editBox then return dialog.editBox end
    local name = dialog.GetName and dialog:GetName()
    return name and _G[name .. "EditBox"] or nil
end

-- ============================================================
-- Module Configuration
-- ============================================================
local TalentManager = {
    displayName = "Talent Manager",
    settingKey = "talentManager",
    icon = "Interface\\Icons\\Ability_Marksmanship",
    defaults = {
        talentManager = {
            enabled = true,
            showGlyphs = true,
            confirmLearning = true,
            stageChanges = true,
            frameScale = 1.0,
            lockFrame = false,
            autoBackup = true,
            showLevelReq = false,
            alwaysEdit = false,
            hookInspect = true,
            replaceBlizzardFrame = true,
            framePos = {},
            glyphFramePos = {},
        },
    },
}

addon:MergeModuleDefaults(TalentManager.defaults)

-- ============================================================
-- Local Data Storage
-- ============================================================
local templates = {}        -- Saved talent templates
local inspections = {}      -- Inspected player templates
local mainFrame = nil       -- Main UI frame
local glyphFrame = nil      -- Glyph management frame
local isInitialized = false
local currentMode = "view"  -- view | edit | apply
local targetTemplate = nil  -- Template to compare against
local stagedPoints = nil    -- pending (unapplied) points: [tab][index] = added ranks
local searchText = ""       -- lowercased talent-search filter

-- Class-specific talent tree names and icons
local TALENT_TREE_DATA = {
    WARRIOR = {
        names = { "Arms", "Fury", "Protection" },
        icons = { "Ability_Rogue_Eviscerate", "Ability_Warrior_InnerRage", "INV_Shield_06" },
        backgrounds = { "WarriorArms", "WarriorFury", "WarriorProtection" },
    },
    PALADIN = {
        names = { "Holy", "Protection", "Retribution" },
        icons = { "Spell_Holy_HolyBolt", "Spell_Holy_DevotionAura", "Spell_Holy_AuraOfLight" },
        backgrounds = { "PaladinHoly", "PaladinProtection", "PaladinCombat" },
    },
    HUNTER = {
        names = { "Beast Mastery", "Marksmanship", "Survival" },
        icons = { "Ability_Hunter_BeastTaming", "Ability_Marksmanship", "Ability_Hunter_SwiftStrike" },
        backgrounds = { "HunterBeastMastery", "HunterMarksmanship", "HunterSurvival" },
    },
    ROGUE = {
        names = { "Assassination", "Combat", "Subtlety" },
        icons = { "Ability_Rogue_Eviscerate", "Ability_BackStab", "Ability_Stealth" },
        backgrounds = { "RogueAssassination", "RogueCombat", "RogueSubtlety" },
    },
    PRIEST = {
        names = { "Discipline", "Holy", "Shadow" },
        icons = { "Spell_Holy_WordFortitude", "Spell_Holy_HolyBolt", "Spell_Shadow_ShadowWordPain" },
        backgrounds = { "PriestDiscipline", "PriestHoly", "PriestShadow" },
    },
    DEATHKNIGHT = {
        names = { "Blood", "Frost", "Unholy" },
        icons = { "Spell_Deathknight_BloodPresence", "Spell_Deathknight_FrostPresence", "Spell_Deathknight_UnholyPresence" },
        backgrounds = { "DeathKnightBlood", "DeathKnightFrost", "DeathKnightUnholy" },
    },
    SHAMAN = {
        names = { "Elemental", "Enhancement", "Restoration" },
        icons = { "Spell_Nature_Lightning", "Spell_Nature_LightningShield", "Spell_Nature_MagicImmunity" },
        backgrounds = { "ShamanElementalCombat", "ShamanEnhancement", "ShamanRestoration" },
    },
    MAGE = {
        names = { "Arcane", "Fire", "Frost" },
        icons = { "Spell_Holy_MagicalSentry", "Spell_Fire_FireBolt02", "Spell_Frost_FrostBolt02" },
        backgrounds = { "MageArcane", "MageFire", "MageFrost" },
    },
    WARLOCK = {
        names = { "Affliction", "Demonology", "Destruction" },
        icons = { "Spell_Shadow_DeathCoil", "Spell_Shadow_Metamorphosis", "Spell_Shadow_RainOfFire" },
        backgrounds = { "WarlockAffliction", "WarlockDemonology", "WarlockDestruction" },
    },
    DRUID = {
        names = { "Balance", "Feral Combat", "Restoration" },
        icons = { "Spell_Nature_StarFall", "Ability_Racial_BearForm", "Spell_Nature_HealingTouch" },
        backgrounds = { "DruidBalance", "DruidFeralCombat", "DruidRestoration" },
    },
}

-- Pet talent families
local PET_TALENT_DATA = {
    Ferocity = { names = { "Ferocity" }, icons = { "Ability_Druid_PrimalTenacity" } },
    Cunning = { names = { "Cunning" }, icons = { "Ability_Eyeoftheowl" } },
    Tenacity = { names = { "Tenacity" }, icons = { "Ability_Druid_DemoralizingRoar" } },
}

-- Talent prerequisite data cache
local talentPrereqs = {}

-- Encode maps for various sites
local TALENTED_MAP = "012345abcdefABCDEFmnopqrMNOPQRtuvwxy*"
local WOWHEAD_MAP = "0zMcmVokRsaqbdrfwihuGINALpTjnyxtgevE"
local BG_FELLEATHER = "Interface\\DC\\Shared\\FelLeather_512.tga"
local DCQOS_ICON = "Interface\\AddOns\\DC-QOS\\Textures\\Icon_64.tga"

-- Class to code mapping
local CLASS_CODES = {
    DRUID = 1, HUNTER = 2, MAGE = 3, PALADIN = 4, PRIEST = 5,
    ROGUE = 6, SHAMAN = 7, WARLOCK = 8, WARRIOR = 9, DEATHKNIGHT = 10,
}

local CODE_CLASSES = {}
for class, code in pairs(CLASS_CODES) do
    CODE_CLASSES[code] = class
end

-- ============================================================
-- 3.3.5a Compatibility Helpers
-- ============================================================

local function SafeGetActiveTalentGroup(isInspect, isPet)
    if GetActiveTalentGroup then
        local group = GetActiveTalentGroup(isInspect, isPet)
        return group or 1
    end
    return 1
end

local function SafeGetNumTalentGroups()
    if GetNumTalentGroups then
        return GetNumTalentGroups() or 1
    end
    return 1
end

local function SafeSetActiveTalentGroup(index)
    if SetActiveTalentGroup then
        SetActiveTalentGroup(index)
        return true
    end
    return false
end

local function SafeGetNumTalentTabs(inspect, pet)
    if GetNumTalentTabs then
        return GetNumTalentTabs(inspect, pet) or 0
    end
    return 0
end

local function SafeGetNumTalents(tab, inspect, pet)
    if GetNumTalents then
        return GetNumTalents(tab, inspect, pet) or 0
    end
    return 0
end

local function SafeGetTalentInfo(tab, index, inspect, pet, talentGroup)
    if GetTalentInfo then
        return GetTalentInfo(tab, index, inspect, pet, talentGroup)
    end
end

local function SafeGetTalentPrereqs(tab, index, inspect, pet, talentGroup)
    if GetTalentPrereqs then
        return GetTalentPrereqs(tab, index, inspect, pet, talentGroup)
    end
    return nil
end

local function NormalizeTalentIconPath(iconPath)
    if not iconPath then return nil end
    if type(iconPath) == "number" then
        return iconPath
    end
    if type(iconPath) ~= "string" then
        return nil
    end
    local path = iconPath
    path = path:gsub("/", "\\")
    if not path:find("\\") then
        path = "Interface\\Icons\\" .. path
    end
    return path
end

-- Simple vertex color approach for talent icons (no shader dependency)
local function SetTalentButtonDesaturated(button, desaturated, r, g, b)
    if not button or not button.icon then return end
    local icon = button.icon
    
    -- Try shader desaturation first
    if desaturated then
        local shaderOk = pcall(function() icon:SetDesaturated(true) end)
        if not shaderOk then
            icon:SetDesaturated(nil)  -- Fallback: clear any bad state
        end
        -- Apply color tint as fallback/overlay
        r = r or 0.5
        g = g or 0.5
        b = b or 0.5
    else
        pcall(function() icon:SetDesaturated(false) end)
        r = 1.0
        g = 1.0
        b = 1.0
    end
    
    icon:SetVertexColor(r, g, b)
end

local function SafeGetNumGlyphSockets()
    if GetNumGlyphSockets then
        return GetNumGlyphSockets() or 0
    end
    return 0
end

local function SafeGetGlyphSocketInfo(index, talentGroup)
    if GetGlyphSocketInfo then
        return GetGlyphSocketInfo(index, talentGroup)
    end
end

local function SafeGetUnspentTalentPoints(talentGroup, isPet)
    if GetUnspentTalentPoints then
        return GetUnspentTalentPoints(talentGroup, isPet) or 0
    end
    return 0
end

-- ============================================================
-- Utility Functions
-- ============================================================

local function GetPlayerClass()
    local _, class = UnitClass("player")
    return class
end

local function GetTreeData(class)
    class = class or GetPlayerClass()
    return TALENT_TREE_DATA[class] or PET_TALENT_DATA[class]
end

local function GetTreeNames(class)
    local data = GetTreeData(class)
    return data and data.names or { "Tree 1", "Tree 2", "Tree 3" }
end

local function GetTreeIcons(class)
    local data = GetTreeData(class)
    return data and data.icons or {}
end

-- Get current player talents
local function GetCurrentTalents(pet, talentGroup)
    local talents = {}
    local totalPoints = 0
    talentGroup = talentGroup or SafeGetActiveTalentGroup(nil, pet)
    
    for tab = 1, SafeGetNumTalentTabs(nil, pet) do
        talents[tab] = {}
        local numTalents = SafeGetNumTalents(tab, nil, pet)
        for i = 1, numTalents do
            local _, _, _, _, rank = SafeGetTalentInfo(tab, i, nil, pet, talentGroup)
            talents[tab][i] = rank or 0
            totalPoints = totalPoints + (rank or 0)
        end
    end
    
    talents.totalPoints = totalPoints
    talents.class = GetPlayerClass()
    talents.pet = pet
    talents.talentGroup = talentGroup
    return talents
end

-- Count points in a talent tree
local function GetTreePoints(talents, tab)
    local count = 0
    if talents and talents[tab] then
        for _, rank in ipairs(talents[tab]) do
            count = count + (rank or 0)
        end
    end
    return count
end

-- Get total points in a template
local function GetTotalPoints(talents)
    local total = 0
    for tab = 1, 3 do
        total = total + GetTreePoints(talents, tab)
    end
    return total
end

-- Get point summary string (e.g., "51/20/0")
local function GetPointSummary(talents)
    local parts = {}
    for tab = 1, 3 do
        table.insert(parts, tostring(GetTreePoints(talents, tab)))
    end
    return table.concat(parts, "/")
end

-- Get primary tree (most points)
local function GetPrimaryTree(talents)
    local maxPoints = 0
    local primary = 1
    for tab = 1, 3 do
        local points = GetTreePoints(talents, tab)
        if points > maxPoints then
            maxPoints = points
            primary = tab
        end
    end
    return primary
end

-- Get required level for point count (DC-255: clamp to realm max level)
local DC_MAX_LEVEL = 255

local function GetRequiredLevel(points, pet)
    if pet then
        if points == 0 then return 10 end
        if points > 16 then
            return math.min(60 + (points - 15) * 4, DC_MAX_LEVEL) -- Beast Mastery required
        end
        return math.min(16 + points * 4, DC_MAX_LEVEL)
    end
    return points == 0 and 1 or math.min(points + 9, DC_MAX_LEVEL)
end

-- Build prerequisite cache for a class
local function BuildPrereqCache(class, pet)
    local key = (class or GetPlayerClass()) .. (pet and "_pet" or "")
    if talentPrereqs[key] then return talentPrereqs[key] end
    
    talentPrereqs[key] = {}
    for tab = 1, SafeGetNumTalentTabs(nil, pet) do
        talentPrereqs[key][tab] = {}
        local numTalents = SafeGetNumTalents(tab, nil, pet)
        for i = 1, numTalents do
            local _, _, tier, column, _, maxRank, _, prereqTab, prereqTalent = SafeGetTalentInfo(tab, i, nil, pet)
            talentPrereqs[key][tab][i] = {
                tier = tier,
                column = column,
                maxRank = maxRank,
                prereqTab = prereqTab,
                prereqTalent = prereqTalent,
            }
        end
    end
    return talentPrereqs[key]
end

-- Check if talent is available (tier unlocked, prereqs met)
local function IsTalentAvailable(talents, tab, index, pet)
    local class = talents.class or GetPlayerClass()
    local prereqs = BuildPrereqCache(class, pet)
    local info = prereqs[tab] and prereqs[tab][index]
    if not info then return false end
    
    -- Check tier requirement (5 points per tier for players, 3 for pets)
    local pointsPerTier = pet and 3 or 5
    local tierReq = (info.tier - 1) * pointsPerTier
    local treePoints = GetTreePoints(talents, tab)
    if treePoints < tierReq then return false end
    
    -- Check prerequisite talent
    if info.prereqTab and info.prereqTalent and info.prereqTab > 0 and info.prereqTalent > 0 then
        local prereqInfo = prereqs[info.prereqTab] and prereqs[info.prereqTab][info.prereqTalent]
        local prereqRank = talents[info.prereqTab] and talents[info.prereqTab][info.prereqTalent] or 0
        if prereqRank < (prereqInfo and prereqInfo.maxRank or 0) then
            return false
        end
    end
    
    return true
end

-- Get talent state: "available", "maxed", "locked", "partial"
local function GetTalentState(talents, tab, index, pet)
    local currentRank = talents[tab] and talents[tab][index] or 0
    local class = talents.class or GetPlayerClass()
    local prereqs = BuildPrereqCache(class, pet)
    local info = prereqs[tab] and prereqs[tab][index]
    local maxRank = info and info.maxRank or 0
    
    if currentRank >= maxRank then
        return "maxed"
    elseif not IsTalentAvailable(talents, tab, index, pet) then
        return "locked"
    elseif currentRank > 0 then
        return "partial"
    else
        return "available"
    end
end

-- ============================================================
-- Pending (staged) points — retail-style "Apply Changes" flow
-- ============================================================

local function GetStagedRank(tab, index)
    return stagedPoints and stagedPoints[tab] and stagedPoints[tab][index] or 0
end

local function GetStagedTotal(tab)
    if not stagedPoints then return 0 end
    local total = 0
    for t = 1, 3 do
        if not tab or t == tab then
            for _, add in pairs(stagedPoints[t] or {}) do
                total = total + add
            end
        end
    end
    return total
end

-- Current build plus staged points
local function GetEffectiveTalents(pet)
    local talents = GetCurrentTalents(pet)
    if stagedPoints then
        for t = 1, 3 do
            for i, add in pairs(stagedPoints[t] or {}) do
                talents[t] = talents[t] or {}
                talents[t][i] = (talents[t][i] or 0) + add
                talents.totalPoints = (talents.totalPoints or 0) + add
            end
        end
    end
    return talents
end

-- Wave-simulate the target ranks from the real build; false when a
-- staged point can no longer be reached (used to veto un-staging a
-- prerequisite out from under a dependent staged point).
local function CanReachTargets(targets, pet)
    local sim = GetCurrentTalents(pet)
    local class = sim.class or GetPlayerClass()
    local prereqs = BuildPrereqCache(class, pet)
    for _ = 1, 200 do
        local granted = 0
        for tab = 1, 3 do
            sim[tab] = sim[tab] or {}
            for i in pairs(prereqs[tab] or {}) do
                local target = targets[tab] and targets[tab][i] or 0
                local rank = sim[tab][i] or 0
                if rank < target and IsTalentAvailable(sim, tab, i, pet) then
                    sim[tab][i] = rank + 1
                    granted = granted + 1
                end
            end
        end
        local missing = 0
        for tab = 1, 3 do
            for i in pairs(prereqs[tab] or {}) do
                local target = targets[tab] and targets[tab][i] or 0
                if (sim[tab][i] or 0) < target then
                    missing = missing + (target - (sim[tab][i] or 0))
                end
            end
        end
        if missing == 0 then return true end
        if granted == 0 then return false end
    end
    return false
end

function TalentManager:GetStagedCount()
    return GetStagedTotal()
end

function TalentManager:ClearStagedPoints()
    if not stagedPoints then return end
    stagedPoints = nil
    self:UpdateTalentDisplay()
end

function TalentManager:StageTalent(tab, index, delta, pet)
    local prereqs = BuildPrereqCache(GetPlayerClass(), pet)
    local info = prereqs[tab] and prereqs[tab][index]
    if not info then return end

    if delta > 0 then
        local unspent = SafeGetUnspentTalentPoints(nil, pet)
        if GetStagedTotal() >= unspent then
            NotifyTalent("No unspent talent points left to stage", "warning", { title = "Talents" })
            return
        end
        local effective = GetEffectiveTalents(pet)
        local effRank = effective[tab] and effective[tab][index] or 0
        if effRank >= (info.maxRank or 0) then return end
        if not IsTalentAvailable(effective, tab, index, pet) then
            NotifyTalent("Requirements not met for that talent", "warning", { title = "Talents" })
            return
        end
        stagedPoints = stagedPoints or {}
        stagedPoints[tab] = stagedPoints[tab] or {}
        stagedPoints[tab][index] = (stagedPoints[tab][index] or 0) + 1
    else
        local staged = GetStagedRank(tab, index)
        if staged <= 0 then return end
        stagedPoints[tab][index] = (staged - 1 > 0) and (staged - 1) or nil
        if not CanReachTargets(GetEffectiveTalents(pet), pet) then
            stagedPoints[tab][index] = staged
            NotifyTalent("Remove dependent staged points first", "warning", { title = "Talents" })
            return
        end
        if GetStagedTotal() == 0 then stagedPoints = nil end
    end

    self:UpdateTalentDisplay()
end

function TalentManager:ApplyStagedChanges(pet)
    local count = GetStagedTotal()
    if count == 0 then return end

    local template = { talents = GetEffectiveTalents(pet), class = GetPlayerClass() }
    local function Go()
        stagedPoints = nil
        TalentManager:DoApplyTemplate(template, pet)
    end

    if addon.settings.talentManager.confirmLearning then
        StaticPopupDialogs["DCQOS_APPLY_STAGED"] = StaticPopupDialogs["DCQOS_APPLY_STAGED"] or {
            button1 = ACCEPT,
            button2 = CANCEL,
            OnAccept = function(self, data) data.go() end,
            timeout = 0, whileDead = 1, hideOnEscape = 1, preferredIndex = 3,
        }
        StaticPopupDialogs["DCQOS_APPLY_STAGED"].text =
            "Spend " .. count .. " pending talent point(s)?\nPoints cannot be unlearned without a respec."
        local dialog = StaticPopup_Show("DCQOS_APPLY_STAGED")
        if dialog then dialog.data = { go = Go } end
    else
        Go()
    end
end

function TalentManager:SetSearchText(text)
    text = (text or ""):lower():gsub("^%s+", ""):gsub("%s+$", "")
    if text == searchText then return end
    searchText = text
    self:UpdateTalentDisplay()
end

-- ============================================================
-- Loadout State (per character)
-- ============================================================
-- Tracks which saved build is "active" per talent group, plus
-- per-character favorites. Lives in the account-wide DB keyed
-- by character so builds themselves stay shared per class.

local function GetLoadoutState()
    if not addon.db then return nil end
    addon.db.talentLoadoutState = addon.db.talentLoadoutState or {}
    local key = addon.GetCharacterKey and addon:GetCharacterKey() or (UnitName("player") or "Unknown")
    local state = addon.db.talentLoadoutState[key]
    if not state then
        state = { activeBySpec = {}, favorites = {} }
        addon.db.talentLoadoutState[key] = state
    end
    state.activeBySpec = state.activeBySpec or {}
    state.favorites = state.favorites or {}
    return state
end

function TalentManager:GetActiveLoadoutName(spec)
    local state = GetLoadoutState()
    if not state then return nil end
    spec = spec or SafeGetActiveTalentGroup()
    local name = state.activeBySpec[spec]
    if name and not self:GetTemplate(name) then
        -- Loadout was deleted; clear the stale pointer
        state.activeBySpec[spec] = nil
        return nil
    end
    return name
end

function TalentManager:SetActiveLoadout(name, spec)
    local state = GetLoadoutState()
    if not state then return end
    spec = spec or SafeGetActiveTalentGroup()
    state.activeBySpec[spec] = name
end

function TalentManager:IsFavorite(name)
    local state = GetLoadoutState()
    return (state and state.favorites[name]) and true or false
end

function TalentManager:ToggleFavorite(name)
    local state = GetLoadoutState()
    if not state then return end
    if state.favorites[name] then
        state.favorites[name] = nil
    else
        state.favorites[name] = true
    end
end

local function TalentsMatchTemplate(template, pet)
    if not template or not template.talents then return false end
    local current = GetCurrentTalents(pet)
    for tab = 1, 3 do
        local tree = template.talents[tab] or {}
        local curTree = current[tab] or {}
        local count = math.max(#tree, #curTree)
        for i = 1, count do
            if (tree[i] or 0) ~= (curTree[i] or 0) then
                return false
            end
        end
    end
    return true
end

-- Has the character's actual build drifted from the active loadout?
function TalentManager:IsActiveLoadoutDirty()
    local name = self:GetActiveLoadoutName()
    if not name then return false end
    local template = self:GetTemplate(name)
    if not template then return false end
    return not TalentsMatchTemplate(template)
end

-- ============================================================
-- Encoding/Decoding for Templates
-- ============================================================

-- Simple encode: just concatenate ranks with - separator
local function EncodeTalentsSimple(talents)
    local encoded = ""
    for tab = 1, 3 do
        local tree = talents[tab] or {}
        for i = 1, #tree do
            encoded = encoded .. tostring(tree[i] or 0)
        end
        if tab < 3 then
            encoded = encoded .. "-"
        end
    end
    return encoded
end

-- Simple decode
local function DecodeTalentsSimple(encoded)
    local talents = {}
    local trees = { strsplit("-", encoded) }
    for tab = 1, 3 do
        talents[tab] = {}
        local treeStr = trees[tab] or ""
        for i = 1, #treeStr do
            talents[tab][i] = tonumber(treeStr:sub(i, i)) or 0
        end
    end
    return talents
end

-- Talented-style encoding (compact)
local function EncodeTalented(talents, class)
    class = class or talents.class or GetPlayerClass()
    local classCode = CLASS_CODES[class]
    if not classCode then return nil end
    
    local code = TALENTED_MAP:sub((classCode - 1) * 3 + 1, (classCode - 1) * 3 + 1)
    
    for tab = 1, 3 do
        local tree = talents[tab] or {}
        local i = 1
        while i <= #tree do
            local r1 = tree[i] or 0
            local r2 = tree[i + 1] or 0
            local v = r1 * 6 + r2 + 1
            code = code .. TALENTED_MAP:sub(v, v)
            i = i + 2
        end
    end
    
    -- Trim trailing zeros (represented as '0' or 'Z')
    code = code:gsub("0+$", ""):gsub("Z+$", "")
    
    return code
end

-- Talented-style decoding
local function DecodeTalented(code)
    if not code or code == "" then return nil end
    
    local classIdx = math.floor((TALENTED_MAP:find(code:sub(1, 1), nil, true) - 1) / 3) + 1
    local class = CODE_CLASSES[classIdx]
    if not class then return nil end
    
    local talents = { class = class }
    local pos = 2
    
    for tab = 1, 3 do
        talents[tab] = {}
        local numTalents = SafeGetNumTalents(tab) > 0 and SafeGetNumTalents(tab) or 30 -- Fallback
        local i = 1
        while i <= numTalents and pos <= #code do
            local charIdx = TALENTED_MAP:find(code:sub(pos, pos), nil, true)
            if not charIdx then break end
            local v = charIdx - 1
            talents[tab][i] = math.floor(v / 6)
            talents[tab][i + 1] = v % 6
            i = i + 2
            pos = pos + 1
        end
    end
    
    return talents
end

-- WoWhead URL encode
local function EncodeWowhead(talents, class)
    class = class or talents.class or GetPlayerClass()
    local classNames = {
        WARRIOR = "warrior", PALADIN = "paladin", HUNTER = "hunter",
        ROGUE = "rogue", PRIEST = "priest", DEATHKNIGHT = "death-knight",
        SHAMAN = "shaman", MAGE = "mage", WARLOCK = "warlock", DRUID = "druid",
    }
    
    local talentStr = ""
    for tab = 1, 3 do
        for _, rank in ipairs(talents[tab] or {}) do
            talentStr = talentStr .. tostring(rank or 0)
        end
    end
    talentStr = talentStr:gsub("0+$", "")
    
    return "https://www.wowhead.com/wotlk/talent-calc/" .. (classNames[class] or "warrior") .. "/" .. talentStr
end

-- WoTLKDB URL encode
local function EncodeWotlkdb(talents, class)
    class = class or talents.class or GetPlayerClass()
    return "https://wotlk.evowow.com/?talent#" .. EncodeTalented(talents, class)
end

-- Parse various URL formats
local function ParseURL(url)
    local talents = nil
    local class = nil
    
    -- WoWhead format: /talent-calc/CLASS/TALENTS
    local wowheadClass, wowheadTalents = url:match("talent%-calc/([^/]+)/([0-9]+)")
    if wowheadClass and wowheadTalents then
        local classMap = {
            warrior = "WARRIOR", paladin = "PALADIN", hunter = "HUNTER",
            rogue = "ROGUE", priest = "PRIEST", ["death-knight"] = "DEATHKNIGHT",
            shaman = "SHAMAN", mage = "MAGE", warlock = "WARLOCK", druid = "DRUID",
        }
        class = classMap[wowheadClass:lower()]
        if class then
            talents = { class = class }
            local pos = 1
            for tab = 1, 3 do
                talents[tab] = {}
                local numTalents = SafeGetNumTalents(tab) > 0 and SafeGetNumTalents(tab) or 30
                for i = 1, numTalents do
                    if pos <= #wowheadTalents then
                        talents[tab][i] = tonumber(wowheadTalents:sub(pos, pos)) or 0
                        pos = pos + 1
                    else
                        talents[tab][i] = 0
                    end
                end
            end
        end
    end
    
    -- Talented format: ?talent#CODE
    if not talents then
        local talentedCode = url:match("[%?#]talent#([%w%*]+)")
        if talentedCode then
            talents = DecodeTalented(talentedCode)
        end
    end
    
    -- Simple format: CLASS/TALENTS (e.g., WARRIOR/3050300130000000000000000000000325000103000000000000000000000000000)
    if not talents then
        local simpleClass, simpleTalents = url:match("([A-Z]+)/([0-9%-]+)")
        if simpleClass and simpleTalents then
            talents = DecodeTalentsSimple(simpleTalents)
            talents.class = simpleClass
        end
    end
    
    return talents
end

-- ============================================================
-- Template Management
-- ============================================================

function TalentManager:LoadTemplates()
    if not addon.db then return end
    
    addon.db.talentTemplates = addon.db.talentTemplates or {}
    templates = addon.db.talentTemplates
    
    local class = GetPlayerClass()
    templates[class] = templates[class] or {}
    
    return templates[class]
end

function TalentManager:SaveTemplates()
    if not addon.db then return end
    addon.db.talentTemplates = templates
end

function TalentManager:CreateTemplate(name, talents, class)
    class = class or GetPlayerClass()
    templates[class] = templates[class] or {}
    
    if templates[class][name] then
        return false, "Template already exists"
    end

    -- Only snapshot glyphs when saving the character's own current build
    local fromCurrent = (talents == nil)
    talents = talents or GetCurrentTalents()

    templates[class][name] = {
        name = name,
        class = class,
        talents = talents,
        glyphs = fromCurrent and self:SnapshotGlyphs() or nil,
        encoded = EncodeTalentsSimple(talents),
        talentedCode = EncodeTalented(talents, class),
        summary = GetPointSummary(talents),
        totalPoints = GetTotalPoints(talents),
        primaryTree = GetPrimaryTree(talents),
        created = time(),
        modified = time(),
    }

    self:SaveTemplates()
    NotifyTalent("Loadout saved: " .. name .. " (" .. GetPointSummary(talents) .. ")", "success", { title = "Talents" })
    self:RefreshLoadoutUI()
    return true
end

function TalentManager:UpdateTemplate(name, talents, class)
    class = class or GetPlayerClass()
    if not templates[class] or not templates[class][name] then
        return self:CreateTemplate(name, talents, class)
    end

    local fromCurrent = (talents == nil)
    talents = talents or GetCurrentTalents()

    templates[class][name].talents = talents
    if fromCurrent then
        templates[class][name].glyphs = self:SnapshotGlyphs()
    end
    templates[class][name].encoded = EncodeTalentsSimple(talents)
    templates[class][name].talentedCode = EncodeTalented(talents, class)
    templates[class][name].summary = GetPointSummary(talents)
    templates[class][name].totalPoints = GetTotalPoints(talents)
    templates[class][name].primaryTree = GetPrimaryTree(talents)
    templates[class][name].modified = time()

    self:SaveTemplates()
    NotifyTalent("Loadout updated: " .. name, "success", { title = "Talents" })
    self:RefreshLoadoutUI()
    return true
end

function TalentManager:DeleteTemplate(name, class)
    class = class or GetPlayerClass()
    if templates[class] and templates[class][name] then
        templates[class][name] = nil
        local state = GetLoadoutState()
        if state then
            state.favorites[name] = nil
            for spec, active in pairs(state.activeBySpec) do
                if active == name then
                    state.activeBySpec[spec] = nil
                end
            end
        end
        self:SaveTemplates()
        NotifyTalent("Loadout deleted: " .. name, "info", { title = "Talents" })
        self:RefreshLoadoutUI()
        return true
    end
    return false, "Template not found"
end

function TalentManager:RenameTemplate(oldName, newName, class)
    class = class or GetPlayerClass()
    if not templates[class] or not templates[class][oldName] then
        return false, "Template not found"
    end
    if templates[class][newName] then
        return false, "New name already exists"
    end
    
    templates[class][newName] = templates[class][oldName]
    templates[class][newName].name = newName
    templates[class][newName].modified = time()
    templates[class][oldName] = nil

    local state = GetLoadoutState()
    if state then
        if state.favorites[oldName] then
            state.favorites[oldName] = nil
            state.favorites[newName] = true
        end
        for spec, active in pairs(state.activeBySpec) do
            if active == oldName then
                state.activeBySpec[spec] = newName
            end
        end
    end

    self:SaveTemplates()
    NotifyTalent("Loadout renamed: " .. oldName .. " -> " .. newName, "success", { title = "Talents" })
    self:RefreshLoadoutUI()
    return true
end

function TalentManager:CopyTemplate(name, class)
    class = class or GetPlayerClass()
    if not templates[class] or not templates[class][name] then
        return false, "Template not found"
    end
    
    local count = 1
    local newName = "Copy of " .. name
    while templates[class][newName] do
        count = count + 1
        newName = "Copy of " .. name .. " (" .. count .. ")"
    end
    
    local src = templates[class][name]
    local copyTalents = {}
    for tab = 1, 3 do
        copyTalents[tab] = {}
        for i, rank in ipairs(src.talents[tab] or {}) do
            copyTalents[tab][i] = rank
        end
    end
    copyTalents.class = src.class

    local ok, msg = self:CreateTemplate(newName, copyTalents, class)
    if ok and src.glyphs then
        local glyphCopy = { major = {}, minor = {} }
        for i = 1, 3 do
            glyphCopy.major[i] = src.glyphs.major and src.glyphs.major[i] or 0
            glyphCopy.minor[i] = src.glyphs.minor and src.glyphs.minor[i] or 0
        end
        templates[class][newName].glyphs = glyphCopy
        self:SaveTemplates()
    end
    return ok, msg
end

function TalentManager:GetTemplate(name, class)
    class = class or GetPlayerClass()
    return templates[class] and templates[class][name]
end

function TalentManager:GetTemplateList(class)
    class = class or GetPlayerClass()
    local list = {}
    if templates[class] then
        for name, data in pairs(templates[class]) do
            table.insert(list, {
                name = name,
                summary = data.summary,
                totalPoints = data.totalPoints,
                primaryTree = data.primaryTree,
                modified = data.modified,
                isBackup = data.isBackup,
                favorite = self:IsFavorite(name),
                hasGlyphs = data.glyphs and true or false,
            })
        end
    end
    -- Favorites first, automatic backups last, alphabetical within groups
    table.sort(list, function(a, b)
        if (a.isBackup and true or false) ~= (b.isBackup and true or false) then
            return not a.isBackup
        end
        if a.favorite ~= b.favorite then
            return a.favorite
        end
        return a.name < b.name
    end)
    return list
end

-- ============================================================
-- Template Application
-- ============================================================

function TalentManager:CanApplyTemplate(template, pet)
    if not template then return false, "No template" end

    local current = GetCurrentTalents(pet)
    local available = SafeGetUnspentTalentPoints(nil, pet)
    local needed = 0
    local conflicts = 0

    for tab = 1, 3 do
        for i = 1, #(template.talents[tab] or {}) do
            local targetRank = template.talents[tab][i] or 0
            local currentRank = current[tab] and current[tab][i] or 0
            if targetRank > currentRank then
                needed = needed + (targetRank - currentRank)
            elseif targetRank < currentRank then
                conflicts = conflicts + (currentRank - targetRank)
            end
        end
    end

    if conflicts > 0 then
        return false, conflicts .. " spent points conflict with this loadout. Unlearn your talents first, then activate it."
    end

    if needed == 0 then
        -- Build already matches the loadout exactly
        return false, "match"
    end

    if needed > available then
        return false, "Need " .. needed .. " unspent points, have " .. available
    end

    return true, needed
end

function TalentManager:ApplyTemplate(templateName, pet)
    local template = self:GetTemplate(templateName)
    if not template then
        NotifyTalent("Template not found: " .. templateName, "warning", { title = "Talents" })
        return false
    end
    
    local canApply, info = self:CanApplyTemplate(template, pet)
    if not canApply then
        if info == "match" then
            -- Nothing to learn: the build already matches, just mark it active
            self:SetActiveLoadout(templateName)
            NotifyTalent("Loadout active: " .. templateName, "success", { title = "Talents" })
            self:NotifyGlyphDiff(template)
            self:RefreshLoadoutUI()
            self:UpdateTalentDisplay()
            return true
        end
        NotifyTalent("Cannot activate loadout: " .. info, "warning", { title = "Talents" })
        return false
    end
    
    local settings = addon.settings.talentManager
    
    if settings.confirmLearning then
        StaticPopupDialogs["DCQOS_APPLY_TALENTS"] = StaticPopupDialogs["DCQOS_APPLY_TALENTS"] or {
            text = "Apply talent template '%s'?\n%d points will be spent.",
            button1 = ACCEPT,
            button2 = CANCEL,
            OnAccept = function(self, data)
                TalentManager:DoApplyTemplate(data.template, data.pet)
            end,
            timeout = 0,
            whileDead = 1,
            hideOnEscape = 1,
            preferredIndex = 3,
        }
        
        StaticPopupDialogs["DCQOS_APPLY_TALENTS"].text = 
            "Apply talent template '" .. templateName .. "'?\n" .. info .. " points will be spent."
        
        local dialog = StaticPopup_Show("DCQOS_APPLY_TALENTS")
        if dialog then
            dialog.data = { template = template, pet = pet }
        end
    else
        self:DoApplyTemplate(template, pet)
    end
    
    return true
end

-- Applying a build is asynchronous: LearnTalent() computes the requested
-- rank from client-known data, which only advances after the server
-- confirms the previous point. A synchronous loop can therefore only
-- grant ONE rank per talent no matter how often it calls LearnTalent.
-- Instead we send one "wave" (at most one new rank per talent, in tier
-- order) and continue on talent-update events until the build matches
-- or stops making progress.
local pendingApply = nil

function TalentManager:DoApplyTemplate(template, pet)
    stagedPoints = nil
    if not pet then
        self:BackupCurrentSpec()
    end
    pendingApply = { template = template, pet = pet, passes = 0 }
    self:ContinueApply()
end

function TalentManager:ContinueApply()
    if not pendingApply then return end
    local template, pet = pendingApply.template, pendingApply.pet
    local current = GetCurrentTalents(pet)
    local class = template.class or template.talents.class or GetPlayerClass()
    local prereqs = BuildPrereqCache(class, pet)

    -- Determine the highest tier present (DC-255 trees may exceed stock 11)
    local maxTier = 1
    for tab = 1, 3 do
        for _, info in pairs(prereqs[tab] or {}) do
            if info.tier and info.tier > maxTier then
                maxTier = info.tier
            end
        end
    end

    local missing, requested = 0, 0
    for tier = 1, maxTier do
        for tab = 1, 3 do
            for i = 1, #(template.talents[tab] or {}) do
                local info = prereqs[tab] and prereqs[tab][i]
                if info and info.tier == tier then
                    local targetRank = template.talents[tab][i] or 0
                    local currentRank = current[tab] and current[tab][i] or 0
                    if currentRank < targetRank then
                        missing = missing + (targetRank - currentRank)
                        if IsTalentAvailable(current, tab, i, pet) then
                            LearnTalent(tab, i, pet)
                            requested = requested + 1
                        end
                    end
                end
            end
        end
    end

    if missing == 0 then
        local name = template.name
        pendingApply = nil
        if not pet and name then
            self:SetActiveLoadout(name)
        end
        NotifyTalent(name and ("Loadout applied: " .. name) or "Talent changes applied", "success", { title = "Talents" })
        if name then
            self:NotifyGlyphDiff(template)
        end
        self:RefreshLoadoutUI()
        self:UpdateTalentDisplay()
        return
    end

    pendingApply.passes = pendingApply.passes + 1
    if requested == 0 or pendingApply.passes > 150 then
        pendingApply = nil
        NotifyTalent("Loadout partially applied: " .. missing .. " point(s) could not be learned", "warning", { title = "Talents" })
        self:RefreshLoadoutUI()
        self:UpdateTalentDisplay()
    end
end

-- Debounced continuation, driven by talent-update events
function TalentManager:QueueContinueApply()
    if not pendingApply then return end
    if addon.DelayedCall then
        if pendingApply.queued then return end
        pendingApply.queued = true
        local snapshot = pendingApply
        addon:DelayedCall(0.15, function()
            if pendingApply == snapshot then
                pendingApply.queued = nil
                TalentManager:ContinueApply()
            end
        end)
    else
        self:ContinueApply()
    end
end

-- ============================================================
-- Import/Export
-- ============================================================

function TalentManager:ExportToURL(templateName, site)
    local template = templateName and self:GetTemplate(templateName) or { talents = GetCurrentTalents() }
    local class = template.class or template.talents.class or GetPlayerClass()
    
    site = site or "wowhead"
    
    if site == "wowhead" then
        return EncodeWowhead(template.talents, class)
    elseif site == "wotlkdb" or site == "evowow" then
        return EncodeWotlkdb(template.talents, class)
    elseif site == "talented" then
        return EncodeTalented(template.talents, class)
    end
    
    return EncodeWowhead(template.talents, class)
end

function TalentManager:ExportToString(templateName)
    local template = templateName and self:GetTemplate(templateName) or { 
        talents = GetCurrentTalents(),
        name = "Current"
    }
    local class = template.class or template.talents.class or GetPlayerClass()
    
    return class .. ":" .. (template.name or "Unnamed") .. ":" .. EncodeTalentsSimple(template.talents)
end

function TalentManager:ImportFromString(importStr)
    -- Try DC format: CLASS:NAME:TALENTS
    local parts = { strsplit(":", importStr) }
    if #parts >= 3 then
        local class = parts[1]
        local name = parts[2]
        local encoded = parts[3]
        
        if class ~= GetPlayerClass() then
            return false, "Wrong class (expected " .. GetPlayerClass() .. ", got " .. class .. ")"
        end
        
        local talents = DecodeTalentsSimple(encoded)
        talents.class = class
        
        return self:CreateTemplate(name, talents)
    end
    
    -- Try URL format
    local talents = ParseURL(importStr)
    if talents then
        if talents.class ~= GetPlayerClass() then
            return false, "Wrong class"
        end
        return self:CreateTemplate("Imported " .. date("%H:%M:%S"), talents)
    end
    
    -- Try Talented code
    local decoded = DecodeTalented(importStr)
    if decoded then
        if decoded.class ~= GetPlayerClass() then
            return false, "Wrong class"
        end
        return self:CreateTemplate("Imported " .. date("%H:%M:%S"), decoded)
    end
    
    return false, "Could not parse import string"
end

-- ============================================================
-- Inspect Hook
-- ============================================================

function TalentManager:SaveInspection(unit)
    if not UnitExists(unit) or not UnitIsPlayer(unit) then return end
    
    local name = UnitName(unit)
    local _, class = UnitClass(unit)
    if not name or not class then return end
    
    local talents = { class = class }
    
    for tab = 1, SafeGetNumTalentTabs(true) do
        talents[tab] = {}
        local numTalents = SafeGetNumTalents(tab, true)
        for i = 1, numTalents do
            local _, _, _, _, rank = SafeGetTalentInfo(tab, i, true)
            talents[tab][i] = rank or 0
        end
    end
    
    talents.totalPoints = GetTotalPoints(talents)
    
    inspections[name] = {
        name = name,
        class = class,
        talents = talents,
        summary = GetPointSummary(talents),
        time = time(),
    }
    
    NotifyTalent("Saved inspection: " .. name .. " (" .. class .. " " .. GetPointSummary(talents) .. ")", "info", { title = "Talents" })
    
    return inspections[name]
end

function TalentManager:GetInspection(name)
    return inspections[name]
end

function TalentManager:GetInspectionList()
    local list = {}
    for name, data in pairs(inspections) do
        table.insert(list, {
            name = name,
            class = data.class,
            summary = data.summary,
            time = data.time,
        })
    end
    table.sort(list, function(a, b) return (a.time or 0) > (b.time or 0) end)
    return list
end

function TalentManager:SaveInspectionAsTemplate(inspectName)
    local inspection = inspections[inspectName]
    if not inspection then
        return false, "Inspection not found"
    end
    
    if inspection.class ~= GetPlayerClass() then
        return false, "Wrong class (this is a " .. inspection.class .. " build)"
    end
    
    return self:CreateTemplate(inspectName .. "'s build", inspection.talents)
end

-- ============================================================
-- Whisper Send/Receive
-- ============================================================

local COMM_PREFIX = "DCQOS_TM"

function TalentManager:SendTemplateToPlayer(templateName, targetPlayer)
    if not targetPlayer or targetPlayer == "" then return false end
    
    local template = self:GetTemplate(templateName)
    if not template then
        template = { talents = GetCurrentTalents(), name = "Current" }
    end
    
    local msg = COMM_PREFIX .. ":" .. self:ExportToString(templateName)
    
    -- Use addon channel if available, otherwise whisper
    if ChatThrottleLib and ChatThrottleLib.SendAddonMessage then
        ChatThrottleLib:SendAddonMessage("NORMAL", COMM_PREFIX, msg, "WHISPER", targetPlayer)
    else
        SendAddonMessage(COMM_PREFIX, msg, "WHISPER", targetPlayer)
    end
    
    NotifyTalent("Sent template to " .. targetPlayer, "success", { title = "Talents" })
    return true
end

-- A template is only ever sent as a whisper (SendTemplateToPlayer). Taken from
-- GUILD/RAID/BATTLEGROUND as well, one message popped the prompt for every
-- member at once; the cooldown stops one sender from re-popping it in a loop.
local TEMPLATE_RECEIVE_COOLDOWN = 15
local lastTemplateFrom = {}

function TalentManager:OnAddonMessage(prefix, msg, channel, sender)
    if prefix ~= COMM_PREFIX then return end
    if channel ~= "WHISPER" then return end
    if not sender or sender == "" or sender == UnitName("player") then return end

    local now = GetTime()
    local last = lastTemplateFrom[sender]
    if last and now - last < TEMPLATE_RECEIVE_COOLDOWN then
        return
    end
    for name, at in pairs(lastTemplateFrom) do
        if now - at >= TEMPLATE_RECEIVE_COOLDOWN then
            lastTemplateFrom[name] = nil
        end
    end
    lastTemplateFrom[sender] = now

    -- Parse: DCQOS_TM:CLASS:NAME:TALENTS
    local data = msg:gsub("^" .. COMM_PREFIX .. ":", "")
    local parts = { strsplit(":", data) }

    if #parts >= 3 then
        -- Shown in the prompt (the name also becomes the template name): no
        -- escape sequences (|T textures, |H links) from another player's text.
        local class = string.gsub(parts[1], "|", "")
        local name = string.gsub(parts[2], "|", "")
        local encoded = parts[3]

        -- Show confirmation dialog
        StaticPopupDialogs["DCQOS_RECEIVE_TEMPLATE"] = StaticPopupDialogs["DCQOS_RECEIVE_TEMPLATE"] or {
            text = "%s sent you a %s talent template: %s\n\nSave it?",
            button1 = ACCEPT,
            button2 = CANCEL,
            OnAccept = function(self, data)
                if data.class == GetPlayerClass() then
                    local talents = DecodeTalentsSimple(data.encoded)
                    talents.class = data.class
                    TalentManager:CreateTemplate(data.name .. " (from " .. data.sender .. ")", talents)
                else
                    NotifyTalent("Cannot save template: wrong class (" .. data.class .. ")", "warning", { title = "Talents" })
                end
            end,
            timeout = 60,
            whileDead = 1,
            hideOnEscape = 1,
        }
        
        local dialog = StaticPopup_Show("DCQOS_RECEIVE_TEMPLATE", sender, class, name)
        if dialog then
            dialog.data = {
                sender = sender,
                class = class,
                name = name,
                encoded = encoded,
            }
        end
    end
end

-- ============================================================
-- Glyph Management
-- ============================================================

function TalentManager:EnsureGlyphUI()
    -- WotLK may not have glyph APIs available until the Blizzard UI is loaded.
    if GetNumGlyphSockets and GetGlyphSocketInfo then
        return true
    end

    local loader = UIParentLoadAddOn or LoadAddOn
    if loader then
        pcall(loader, "Blizzard_TalentUI")
        pcall(loader, "Blizzard_GlyphUI")
    end

    return GetNumGlyphSockets ~= nil and GetGlyphSocketInfo ~= nil
end

function TalentManager:GetCurrentGlyphs(talentGroup)
    local glyphs = { major = {}, minor = {} }
    talentGroup = talentGroup or SafeGetActiveTalentGroup()

    -- We keep a stable 1..3 index per type so the UI can always render 3 slots
    -- even if some are empty/locked.
    local majorIndex, minorIndex = 0, 0

    for i = 1, SafeGetNumGlyphSockets() do
        local enabled, glyphType, glyphSpellId, socketIcon = SafeGetGlyphSocketInfo(i, talentGroup)
        local name, _, spellIcon
        if glyphSpellId then
            name, _, spellIcon = GetSpellInfo(glyphSpellId)
        end

        local glyphData = {
            socket = i,
            enabled = enabled and true or false,
            glyphType = glyphType,
            spellId = glyphSpellId,
            name = name,
            icon = socketIcon or spellIcon,
        }

        if glyphType == 1 then
            majorIndex = majorIndex + 1
            if majorIndex <= 3 then
                glyphs.major[majorIndex] = glyphData
            end
        elseif glyphType == 2 then
            minorIndex = minorIndex + 1
            if minorIndex <= 3 then
                glyphs.minor[minorIndex] = glyphData
            end
        end
    end
    
    return glyphs
end

function TalentManager:GetAvailableGlyphs()
    local available = { major = {}, minor = {} }
    
    for bag = 0, 4 do
        local numSlots = GetContainerNumSlots(bag)
        for slot = 1, numSlots do
            local itemLink = GetContainerItemLink(bag, slot)
            if itemLink then
                local itemId = tonumber(itemLink:match("item:(%d+)"))
                if itemId then
                    local name, _, _, _, _, itemType, itemSubType = GetItemInfo(itemLink)
                    if itemType == "Glyph" or (itemSubType and itemSubType:find("Glyph")) then
                        local glyphData = {
                            itemId = itemId,
                            itemLink = itemLink,
                            name = name,
                            bag = bag,
                            slot = slot,
                        }
                        if itemLink:find("Major") or (itemSubType and itemSubType:find("Major")) then
                            table.insert(available.major, glyphData)
                        else
                            table.insert(available.minor, glyphData)
                        end
                    end
                end
            end
        end
    end
    
    return available
end

-- Capture the current glyph set as plain spell ids (0 = empty socket)
function TalentManager:SnapshotGlyphs(talentGroup)
    if not self:EnsureGlyphUI() then return nil end

    local current = self:GetCurrentGlyphs(talentGroup)
    local snapshot = { major = {}, minor = {} }
    for i = 1, 3 do
        local major = current.major[i]
        snapshot.major[i] = (major and major.spellId) or 0
        local minor = current.minor[i]
        snapshot.minor[i] = (minor and minor.spellId) or 0
    end
    return snapshot
end

-- List sockets where the loadout's saved glyphs differ from what is inscribed
function TalentManager:GetGlyphDiff(template, talentGroup)
    if not template or not template.glyphs then return nil end
    if not self:EnsureGlyphUI() then return nil end

    local current = self:GetCurrentGlyphs(talentGroup)
    local diff = {}
    for _, kind in ipairs({ "major", "minor" }) do
        local saved = template.glyphs[kind] or {}
        for i = 1, 3 do
            local want = saved[i] or 0
            local socketData = current[kind][i]
            local have = (socketData and socketData.spellId) or 0
            if want ~= 0 and want ~= have and socketData and socketData.enabled then
                table.insert(diff, {
                    kind = kind,
                    index = i,
                    socket = socketData.socket,
                    spellId = want,
                    name = GetSpellInfo(want),
                })
            end
        end
    end
    return diff
end

function TalentManager:NotifyGlyphDiff(template)
    local diff = self:GetGlyphDiff(template)
    if diff and #diff > 0 then
        NotifyTalent(#diff .. " glyph(s) differ from this loadout - open Glyphs to apply them", "info", { title = "Talents" })
    end
end

-- Apply the next missing glyph from bags (one per click: glyph use is a
-- hardware-event-bound item use, so we cannot batch them reliably)
function TalentManager:ApplyLoadoutGlyphs()
    local name = self:GetActiveLoadoutName()
    local template = name and self:GetTemplate(name)
    if not template then
        NotifyTalent("No active loadout for this spec", "warning", { title = "Talents" })
        return
    end
    if not template.glyphs then
        NotifyTalent("Loadout '" .. name .. "' has no glyph set saved", "info", { title = "Talents" })
        return
    end
    if glyphFrame and glyphFrame.viewingGroup and glyphFrame.viewingGroup ~= self:GetActiveSpec() then
        NotifyTalent("Glyphs can only be applied to the active spec", "warning", { title = "Talents" })
        return
    end

    local diff = self:GetGlyphDiff(template)
    if not diff or #diff == 0 then
        NotifyTalent("Glyphs already match loadout: " .. name, "success", { title = "Talents" })
        return
    end

    local entry = diff[1]
    local wantName = entry.name
    if not wantName then
        NotifyTalent("Glyph spell " .. entry.spellId .. " is unknown (not in client cache)", "warning", { title = "Talents" })
        return
    end

    for bag = 0, 4 do
        for slot = 1, GetContainerNumSlots(bag) do
            local link = GetContainerItemLink(bag, slot)
            if link then
                local itemName = GetItemInfo(link)
                if itemName == wantName then
                    UseContainerItem(bag, slot)
                    if PlaceGlyphInSocket then
                        pcall(PlaceGlyphInSocket, entry.socket)
                    end
                    local remaining = #diff - 1
                    if remaining > 0 then
                        NotifyTalent("Applied " .. wantName .. " - " .. remaining .. " glyph(s) left, click again", "info", { title = "Talents" })
                    else
                        NotifyTalent("Applied " .. wantName, "success", { title = "Talents" })
                    end
                    self:UpdateGlyphDisplay()
                    return
                end
            end
        end
    end

    NotifyTalent("Missing glyph in bags: " .. wantName, "warning", { title = "Talents" })
end

-- ============================================================
-- Dual Spec Support
-- ============================================================

function TalentManager:GetActiveSpec()
    return SafeGetActiveTalentGroup()
end

function TalentManager:GetNumSpecs()
    return SafeGetNumTalentGroups()
end

function TalentManager:SwitchSpec(specIndex)
    if specIndex <= self:GetNumSpecs() then
        if not SafeSetActiveTalentGroup(specIndex) then return false end
        NotifyTalent("Switched to spec " .. specIndex, "success", { title = "Talents" })
        return true
    end
    return false
end

-- Quiet rolling backup (one per spec) taken right before a loadout is applied
function TalentManager:BackupCurrentSpec()
    local settings = addon.settings.talentManager
    if not settings.autoBackup then return end

    local talents = GetCurrentTalents()
    if GetTotalPoints(talents) == 0 then return end

    local class = GetPlayerClass()
    templates[class] = templates[class] or {}
    local backupName = "Backup (Spec " .. self:GetActiveSpec() .. ")"
    local existing = templates[class][backupName]

    templates[class][backupName] = {
        name = backupName,
        class = class,
        talents = talents,
        glyphs = self:SnapshotGlyphs(),
        encoded = EncodeTalentsSimple(talents),
        talentedCode = EncodeTalented(talents, class),
        summary = GetPointSummary(talents),
        totalPoints = GetTotalPoints(talents),
        primaryTree = GetPrimaryTree(talents),
        created = existing and existing.created or time(),
        modified = time(),
        isBackup = true,
    }

    self:SaveTemplates()
end

-- ============================================================
-- UI Constants
-- ============================================================

local TALENT_BUTTON_SIZE = 34
local TALENT_SPACING_X = 44
local TALENT_SPACING_Y = 44
local TREE_WIDTH = 210
local TREE_HEIGHT = 480
local TREE_TOP_OFFSET = 35
local HEADER_HEIGHT = 64
local FOOTER_HEIGHT = 40

local FLAT_TEXTURE = "Interface\\Buttons\\WHITE8x8"

-- Retail (Dragonflight-style) dark palette
local C_GOLD     = { 1.00, 0.78, 0.15 }   -- invested nodes, filled edges
local C_GREEN    = { 0.30, 0.90, 0.35 }   -- staged (pending) points
local C_AVAIL    = { 0.52, 0.54, 0.60 }   -- pickable, no points yet
local C_LOCKED   = { 0.20, 0.21, 0.25 }   -- requirements not met
local C_FRAME_BG = { 0.051, 0.058, 0.072 }
local C_PANEL_BG = { 0.028, 0.033, 0.044 }
local C_BORDER   = { 0.21, 0.23, 0.28 }

-- Real Dragonflight node-frame art sliced from retail's
-- Interface/TalentFrame/Talents atlas (see Textures/Talents/).
-- node-circle-cornermask fakes circular icon cropping: opaque
-- C_PANEL_BG-coloured corners with a transparent hole matched to the
-- ring's inner radius (3.3.5 has no texture masking).
local TEX_TALENTS = "Interface\\AddOns\\DC-QOS\\Textures\\Talents\\"
local NODE_FRAME_SIZE = TALENT_BUTTON_SIZE + 8

local hasNodeArt = nil
local function HasNodeArt(anyFrame)
    if hasNodeArt == nil then
        local probe = anyFrame:CreateTexture(nil, "BACKGROUND")
        hasNodeArt = probe:SetTexture(TEX_TALENTS .. "node-square-gray.tga") and true or false
        probe:SetTexture(nil)
        probe:Hide()
    end
    return hasNodeArt
end

-- ============================================================
-- UI: Drawing Lines (Prerequisites)
-- ============================================================

local linePool = {}

local function GetLine(parent)
    local line = table.remove(linePool)
    if not line then
        line = parent:CreateTexture(nil, "ARTWORK")
        line:SetTexture("Interface\\Buttons\\WHITE8X8")
    end
    line:SetParent(parent)
    line:Show()
    return line
end

local function ReleaseLine(line)
    line:Hide()
    line:ClearAllPoints()
    table.insert(linePool, line)
end

local function DrawPrereqLine(parent, fromButton, toButton, color)
    if not fromButton or not toButton then return nil end
    if not parent:IsVisible() then return nil end
    
    local lines = {}
    
    -- Get button centers
    local fromX = fromButton:GetLeft() and (fromButton:GetLeft() + TALENT_BUTTON_SIZE / 2) or nil
    local fromY = fromButton:GetTop() and (fromButton:GetTop() - TALENT_BUTTON_SIZE / 2) or nil
    local toX = toButton:GetLeft() and (toButton:GetLeft() + TALENT_BUTTON_SIZE / 2) or nil
    local toY = toButton:GetTop() and (toButton:GetTop() - TALENT_BUTTON_SIZE / 2) or nil
    
    if not fromX or not fromY or not toX or not toY then return nil end
    
    local parentLeft = parent:GetLeft() or 0
    local parentTop = parent:GetTop() or 0
    
    -- Convert to parent-relative coords (down-positive)
    local x1 = fromX - parentLeft
    local y1 = parentTop - fromY + TALENT_BUTTON_SIZE / 2  -- bottom edge of prereq button
    local x2 = toX - parentLeft
    local y2 = parentTop - toY - TALENT_BUTTON_SIZE / 2    -- top edge of target button

    -- Draw vertical line from bottom of prereq down
    local vLine1 = GetLine(parent)
    local midY = (y1 + y2) / 2
    vLine1:SetSize(2, math.max(1, midY - y1))
    vLine1:SetPoint("TOPLEFT", parent, "TOPLEFT", x1 - 1, -y1)
    vLine1:SetVertexColor(color.r, color.g, color.b, color.a or 1)
    table.insert(lines, vLine1)

    -- If columns differ, draw horizontal connector
    if math.abs(x1 - x2) > 4 then
        local hLine = GetLine(parent)
        hLine:SetSize(math.abs(x2 - x1) + 2, 2)
        hLine:SetPoint("TOPLEFT", parent, "TOPLEFT", math.min(x1, x2) - 1, -midY)
        hLine:SetVertexColor(color.r, color.g, color.b, color.a or 1)
        table.insert(lines, hLine)
    end

    -- Draw vertical line to top of target
    local vLine2 = GetLine(parent)
    vLine2:SetSize(2, math.max(1, y2 - midY))
    vLine2:SetPoint("TOPLEFT", parent, "TOPLEFT", x2 - 1, -midY)
    vLine2:SetVertexColor(color.r, color.g, color.b, color.a or 1)
    table.insert(lines, vLine2)
    
    return lines
end

-- ============================================================
-- UI: Talent Button Visual Update
-- ============================================================

local function UpdateTalentButtonVisual(button, state, currentRank, maxRank, targetRank, stagedRank)
    if not button then return end

    stagedRank = stagedRank or 0
    currentRank = currentRank or 0
    local effRank = currentRank + stagedRank
    local prereqsSet = (state ~= "locked")

    -- Node colour follows retail Dragonflight semantics: green =
    -- pending points, gold = invested, grey = pickable, dark = locked.
    local color
    if stagedRank > 0 then
        color = C_GREEN
    elseif not prereqsSet then
        color = C_LOCKED
    elseif effRank > 0 then
        color = C_GOLD
    else
        color = C_AVAIL
    end

    if button.nodeFrame then
        -- Real DF art: swap the frame variant, keep the 1px border off
        local variant
        if stagedRank > 0 then
            variant = "green"
        elseif not prereqsSet then
            variant = "locked"
        elseif effRank > 0 then
            variant = "yellow"
        else
            variant = "gray"
        end
        button.nodeFrame:SetTexture(TEX_TALENTS .. "node-" .. button.shape .. "-" .. variant .. ".tga")
        button:SetBackdropBorderColor(0, 0, 0, 0)
    else
        button:SetBackdropBorderColor(color[1], color[2], color[3], 1)
    end
    if button.ring then
        -- Fallback ring on single-rank "active ability" nodes
        button.ring:SetVertexColor(color[1], color[2], color[3])
        button.ring:SetAlpha(effRank > 0 and 1 or (prereqsSet and 0.75 or 0.45))
    end

    -- Icon treatment
    if prereqsSet or effRank > 0 then
        SetTalentButtonDesaturated(button, false)
        if button.icon then
            if effRank > 0 then
                button.icon:SetVertexColor(1, 1, 1)
            else
                button.icon:SetVertexColor(0.80, 0.80, 0.80)
            end
        end
    else
        SetTalentButtonDesaturated(button, true, 0.40, 0.40, 0.45)
    end

    -- Rank pill under the node ("n/max", retail style)
    if button.pill then
        if effRank > 0 then
            button.pill:Show()
            button.pill:SetBackdropBorderColor(color[1], color[2], color[3], 1)
            if button.pillText then
                button.pillText:SetText(effRank .. "/" .. maxRank)
                if stagedRank > 0 then
                    button.pillText:SetTextColor(C_GREEN[1], C_GREEN[2], C_GREEN[3])
                elseif effRank >= maxRank then
                    button.pillText:SetTextColor(C_GOLD[1], C_GOLD[2], C_GOLD[3])
                else
                    button.pillText:SetTextColor(0.95, 0.95, 0.95)
                end
            end
        else
            button.pill:Hide()
        end
    end
    
    -- Show target indicator if different from current
    if button.targetIndicator then
        if targetRank and targetRank ~= currentRank then
            button.targetIndicator:Show()
            local diff = targetRank - currentRank
            if diff > 0 then
                button.targetIndicator:SetVertexColor(0, 1, 0)
                if button.targetText then
                    button.targetText:SetText("+" .. diff)
                    button.targetText:SetTextColor(0, 1, 0)
                end
            else
                button.targetIndicator:SetVertexColor(1, 0, 0)
                if button.targetText then
                    button.targetText:SetText(tostring(diff))
                    button.targetText:SetTextColor(1, 0, 0)
                end
            end
        else
            button.targetIndicator:Hide()
            if button.targetText then
                button.targetText:SetText("")
            end
        end
    end
end

-- ============================================================
-- UI: Create Talent Button
-- ============================================================

local function CreateTalentButton(parent, tab, index, pet)
    local name, iconPath, tier, column, currentRank, maxRank, _, prereqTab, prereqTalent = SafeGetTalentInfo(tab, index, nil, pet)
    if not name then return nil end
    
    local button = CreateFrame("Button", nil, parent)
    button:SetSize(TALENT_BUTTON_SIZE, TALENT_BUTTON_SIZE)

    -- Flat retail-style node: dark plate with a 1px state-coloured border
    button:SetBackdrop({ bgFile = FLAT_TEXTURE, edgeFile = FLAT_TEXTURE, edgeSize = 1 })
    button:SetBackdropColor(0, 0, 0, 0.88)
    button:SetBackdropBorderColor(C_AVAIL[1], C_AVAIL[2], C_AVAIL[3], 1)

    -- Icon texture (main artwork)
    local icon = button:CreateTexture(nil, "ARTWORK")
    icon:SetSize(TALENT_BUTTON_SIZE - 4, TALENT_BUTTON_SIZE - 4)
    icon:SetPoint("CENTER")
    local normalizedPath = NormalizeTalentIconPath(iconPath)
    if normalizedPath then
        icon:SetTexture(normalizedPath)
    else
        icon:SetTexture("Interface\\Icons\\INV_Misc_QuestionMark")
    end
    icon:SetTexCoord(0.07, 0.93, 0.07, 0.93)
    icon:SetVertexColor(1, 1, 1)
    button.icon = icon

    -- Single-rank talents are (almost always) active abilities and get
    -- the round retail node; multi-rank passives get the square one.
    button.shape = (maxRank == 1) and "circle" or "square"
    if HasNodeArt(button) then
        -- Real DF frame art replaces the flat 1px border
        button:SetBackdropBorderColor(0, 0, 0, 0)
        if button.shape == "circle" then
            -- Round nodes: no square plate, corner mask crops the icon
            button:SetBackdropColor(0, 0, 0, 0)
            local mask = button:CreateTexture(nil, "OVERLAY", nil, 0)
            mask:SetSize(NODE_FRAME_SIZE, NODE_FRAME_SIZE)
            mask:SetPoint("CENTER")
            mask:SetTexture(TEX_TALENTS .. "node-circle-cornermask.tga")
            button.cornerMask = mask
        end
        local nodeFrame = button:CreateTexture(nil, "OVERLAY", nil, 1)
        nodeFrame:SetSize(NODE_FRAME_SIZE, NODE_FRAME_SIZE)
        nodeFrame:SetPoint("CENTER")
        nodeFrame:SetTexture(TEX_TALENTS .. "node-" .. button.shape .. "-gray.tga")
        button.nodeFrame = nodeFrame
    elseif maxRank == 1 then
        -- Fallback without the texture pack: recoloured quickslot ring
        local ring = button:CreateTexture(nil, "OVERLAY", nil, 1)
        ring:SetSize(TALENT_BUTTON_SIZE + 26, TALENT_BUTTON_SIZE + 26)
        ring:SetPoint("CENTER")
        ring:SetTexture("Interface\\Buttons\\UI-Quickslot2")
        ring:SetVertexColor(C_AVAIL[1], C_AVAIL[2], C_AVAIL[3])
        button.ring = ring
    end

    -- Rank pill ("n/max") straddling the bottom edge, retail style
    local pill = CreateFrame("Frame", nil, button)
    pill:SetSize(30, 14)
    pill:SetPoint("CENTER", button, "BOTTOM", 0, -1)
    pill:SetFrameLevel(button:GetFrameLevel() + 2)
    pill:SetBackdrop({ bgFile = FLAT_TEXTURE, edgeFile = FLAT_TEXTURE, edgeSize = 1 })
    pill:SetBackdropColor(0.02, 0.02, 0.03, 0.95)
    pill:Hide()
    button.pill = pill

    local pillText = pill:CreateFontString(nil, "OVERLAY", "NumberFontNormalSmall")
    pillText:SetPoint("CENTER", 0, 0)
    button.pillText = pillText

    -- Highlight texture (on mouseover)
    local highlight = button:CreateTexture(nil, "HIGHLIGHT")
    highlight:SetSize(TALENT_BUTTON_SIZE, TALENT_BUTTON_SIZE)
    highlight:SetPoint("CENTER")
    highlight:SetTexture("Interface\\Buttons\\ButtonHilight-Square")
    highlight:SetBlendMode("ADD")
    button.highlight = highlight
    
    -- Pushed texture (when clicking)
    local pushed = button:CreateTexture(nil, "OVERLAY")
    pushed:SetSize(TALENT_BUTTON_SIZE, TALENT_BUTTON_SIZE)
    pushed:SetPoint("CENTER")
    pushed:SetTexture("Interface\\Buttons\\UI-Quickslot-Depress")
    pushed:Hide()
    button.pushed = pushed
    
    -- Target indicator (for diff view)
    local targetIndicator = button:CreateTexture(nil, "OVERLAY")
    targetIndicator:SetSize(14, 14)
    targetIndicator:SetPoint("TOPRIGHT", 3, 3)
    targetIndicator:SetTexture("Interface\\BUTTONS\\UI-GroupLoot-Coin-Up")
    targetIndicator:Hide()
    button.targetIndicator = targetIndicator
    
    local targetText = button:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    targetText:SetPoint("TOP", button, "TOP", 0, 12)
    targetText:SetText("")
    button.targetText = targetText
    
    -- Store data
    button.tab = tab
    button.index = index
    button.name = name
    button.maxRank = maxRank
    button.currentRank = currentRank
    button.tier = tier
    button.column = column
    button.prereqTab = prereqTab
    button.prereqTalent = prereqTalent
    button.pet = pet
    
    -- Tooltip
    button:SetScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
        GameTooltip:SetTalent(self.tab, self.index, nil, self.pet)
        local staged = GetStagedRank(self.tab, self.index)
        if staged > 0 then
            GameTooltip:AddLine("Pending: +" .. staged .. " point(s) — right-click to remove", 0.3, 0.9, 0.35)
        end
        GameTooltip:Show()
    end)

    button:SetScript("OnLeave", function()
        GameTooltip:Hide()
    end)
    
    -- Push/release visual effects
    button:SetScript("OnMouseDown", function(self)
        if self.icon then
            self.icon:SetPoint("CENTER", 1, -1)
        end
        if self.pushed then
            self.pushed:Show()
        end
    end)
    
    button:SetScript("OnMouseUp", function(self)
        if self.icon then
            self.icon:SetPoint("CENTER", 0, 0)
        end
        if self.pushed then
            self.pushed:Hide()
        end
    end)
    
    -- Click handling: left stages a point, right removes a staged one
    -- (retail flow); instant learning when stageChanges is disabled.
    button:RegisterForClicks("LeftButtonUp", "RightButtonUp")
    button:SetScript("OnClick", function(self, mouseButton)
        if IsShiftKeyDown() then
            -- Link to chat
            local link = GetTalentLink(self.tab, self.index, nil, self.pet)
            if link then
                ChatEdit_InsertLink(link)
            end
        elseif addon.settings.talentManager.stageChanges then
            TalentManager:StageTalent(self.tab, self.index, mouseButton == "RightButton" and -1 or 1, self.pet)
        elseif currentMode == "apply" or mouseButton == "LeftButton" then
            -- Learn talent
            LearnTalent(self.tab, self.index, self.pet)
            TalentManager:UpdateTalentDisplay()
        end
    end)
    
    return button
end

-- ============================================================
-- UI: Create Tree Frame
-- ============================================================

-- WotLK ships each tree's background as four tiles (320x384 total:
-- TopLeft 256x256, TopRight 64x256, BottomLeft 256x128, BottomRight
-- 64x128); a single-file path renders nothing. Sizes are recomputed
-- here so the art follows the panel when trees grow past 11 tiers.
local function LayoutTreeBackground(frame)
    if not frame.bgPieces then return end
    local w = (frame:GetWidth() or TREE_WIDTH) - 2
    local h = (frame:GetHeight() or (TREE_HEIGHT + TREE_TOP_OFFSET)) - TREE_TOP_OFFSET - 1
    if w <= 0 or h <= 0 then return end
    local leftW = w * (256 / 320)
    local topH = h * (256 / 384)
    for _, tex in ipairs(frame.bgPieces) do
        local p = tex.piece
        tex:SetSize(w * p.wf, h * p.hf)
        tex:ClearAllPoints()
        tex:SetPoint("TOPLEFT", frame, "TOPLEFT",
            1 + (p.col == 1 and leftW or 0),
            -(TREE_TOP_OFFSET + (p.row == 1 and topH or 0)))
    end
end

local function CreateTalentTreeFrame(parent, tab, pet)
    local treeNames = GetTreeNames()
    local treeIcons = GetTreeIcons()
    local treeData = GetTreeData()
    
    local frame = CreateFrame("Frame", nil, parent)
    frame:SetSize(TREE_WIDTH, TREE_HEIGHT + TREE_TOP_OFFSET)

    -- Dark slate inset panel (retail Dragonflight look)
    frame:SetBackdrop({
        bgFile = FLAT_TEXTURE,
        edgeFile = FLAT_TEXTURE,
        edgeSize = 1,
    })
    frame:SetBackdropColor(C_PANEL_BG[1], C_PANEL_BG[2], C_PANEL_BG[3], 0.92)
    frame:SetBackdropBorderColor(C_BORDER[1], C_BORDER[2], C_BORDER[3], 1)

    -- Header strip behind icon/title
    local headerBg = frame:CreateTexture(nil, "BACKGROUND", nil, 1)
    headerBg:SetPoint("TOPLEFT", 1, -1)
    headerBg:SetPoint("TOPRIGHT", -1, -1)
    headerBg:SetHeight(TREE_TOP_OFFSET - 2)
    headerBg:SetTexture("Interface\\Buttons\\WHITE8x8")
    headerBg:SetVertexColor(0, 0, 0, 0.35)

    -- Tree background (WotLK four-tile tree art, dimmed)
    local baseArt = treeData and treeData.backgrounds and treeData.backgrounds[tab]
    if baseArt then
        local prefix = "Interface\\TalentFrame\\" .. baseArt
        frame.bgPieces = {}
        local pieces = {
            { suffix = "-TopLeft",     wf = 256 / 320, hf = 256 / 384, col = 0, row = 0 },
            { suffix = "-TopRight",    wf = 64 / 320,  hf = 256 / 384, col = 1, row = 0 },
            { suffix = "-BottomLeft",  wf = 256 / 320, hf = 128 / 384, col = 0, row = 1 },
            { suffix = "-BottomRight", wf = 64 / 320,  hf = 128 / 384, col = 1, row = 1 },
        }
        for _, p in ipairs(pieces) do
            local tex = frame:CreateTexture(nil, "BACKGROUND", nil, 2)
            tex:SetTexture(prefix .. p.suffix)
            tex:SetAlpha(0.28)
            tex.piece = p
            table.insert(frame.bgPieces, tex)
        end
        LayoutTreeBackground(frame)
    else
        local bg = frame:CreateTexture(nil, "BACKGROUND", nil, 2)
        bg:SetPoint("TOPLEFT", 1, -TREE_TOP_OFFSET)
        bg:SetPoint("BOTTOMRIGHT", -1, 1)
        bg:SetTexture(BG_FELLEATHER)
        bg:SetAlpha(0.20)
        frame.bg = bg
    end

    -- Tree icon
    local treeIcon = frame:CreateTexture(nil, "ARTWORK")
    treeIcon:SetSize(22, 22)
    treeIcon:SetPoint("TOPLEFT", 6, -6)
    if treeIcons[tab] then
        treeIcon:SetTexture("Interface\\Icons\\" .. treeIcons[tab])
    end
    treeIcon:SetTexCoord(0.07, 0.93, 0.07, 0.93)
    frame.treeIcon = treeIcon
    
    -- Tree title
    local title = frame:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    title:SetPoint("LEFT", treeIcon, "RIGHT", 4, 0)
    title:SetText(treeNames[tab] or "Tree " .. tab)
    frame.title = title
    
    -- Point counter
    local points = frame:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    points:SetPoint("TOPRIGHT", -4, -8)
    points:SetText("0 pts")
    frame.pointsText = points
    
    -- Talent buttons container - starts below header
    local container = CreateFrame("Frame", nil, frame)
    container:SetPoint("TOPLEFT", 8, -(TREE_TOP_OFFSET + 2))
    container:SetPoint("BOTTOMRIGHT", -8, 5)
    frame.container = container
    
    frame.talentButtons = {}
    frame.prereqLines = {}
    frame.tab = tab
    frame.pet = pet
    
    return frame
end

-- ============================================================
-- UI: Flat (retail-style) widgets
-- ============================================================

local function CreateFlatButton(parent, text, width, height)
    if addon.CreateActionButton then
        return addon:CreateActionButton(parent, text, width, height)
    end
    local button = CreateFrame("Button", nil, parent, "UIPanelButtonTemplate")
    button:SetSize(width or 100, height or 22)
    button:SetText(text or "")
    return button
end

-- ============================================================
-- UI: Loadout Dialogs
-- ============================================================

function TalentManager:ShowSaveDialog()
    StaticPopupDialogs["DCQOS_SAVE_TEMPLATE"] = StaticPopupDialogs["DCQOS_SAVE_TEMPLATE"] or {
        text = "Name the new loadout:",
        hasEditBox = 1,
        button1 = ACCEPT,
        button2 = CANCEL,
        OnAccept = function(dialog)
            local editBox = GetPopupEditBox(dialog)
            local name = editBox and editBox:GetText()
            if name and name ~= "" then
                local ok, msg = TalentManager:CreateTemplate(name)
                if ok then
                    -- The new loadout is the current build by definition
                    TalentManager:SetActiveLoadout(name)
                    TalentManager:RefreshLoadoutUI()
                elseif msg then
                    NotifyTalent("Cannot save loadout: " .. msg, "warning", { title = "Talents" })
                end
            end
        end,
        EditBoxOnEnterPressed = function(editBox)
            local parent = editBox:GetParent()
            StaticPopupDialogs["DCQOS_SAVE_TEMPLATE"].OnAccept(parent)
            parent:Hide()
        end,
        EditBoxOnEscapePressed = function(editBox) editBox:GetParent():Hide() end,
        timeout = 0, whileDead = 1, hideOnEscape = 1,
    }
    StaticPopup_Show("DCQOS_SAVE_TEMPLATE")
end

function TalentManager:ShowRenameDialog(name)
    StaticPopupDialogs["DCQOS_RENAME_TEMPLATE"] = StaticPopupDialogs["DCQOS_RENAME_TEMPLATE"] or {
        text = "Rename loadout '%s' to:",
        hasEditBox = 1,
        button1 = ACCEPT,
        button2 = CANCEL,
        OnAccept = function(dialog)
            local editBox = GetPopupEditBox(dialog)
            local newName = editBox and editBox:GetText()
            if newName and newName ~= "" and dialog.data then
                local ok, msg = TalentManager:RenameTemplate(dialog.data, newName)
                if not ok and msg then
                    NotifyTalent("Cannot rename: " .. msg, "warning", { title = "Talents" })
                end
            end
        end,
        EditBoxOnEnterPressed = function(editBox)
            local parent = editBox:GetParent()
            StaticPopupDialogs["DCQOS_RENAME_TEMPLATE"].OnAccept(parent)
            parent:Hide()
        end,
        EditBoxOnEscapePressed = function(editBox) editBox:GetParent():Hide() end,
        timeout = 0, whileDead = 1, hideOnEscape = 1,
    }
    local dialog = StaticPopup_Show("DCQOS_RENAME_TEMPLATE", name)
    if dialog then
        dialog.data = name
    end
end

function TalentManager:ShowDeleteDialog(name)
    StaticPopupDialogs["DCQOS_DELETE_TEMPLATE"] = StaticPopupDialogs["DCQOS_DELETE_TEMPLATE"] or {
        text = "Delete loadout '%s'?",
        button1 = ACCEPT,
        button2 = CANCEL,
        OnAccept = function(dialog)
            if dialog.data then
                TalentManager:DeleteTemplate(dialog.data)
            end
        end,
        timeout = 0, whileDead = 1, hideOnEscape = 1,
        showAlert = 1,
    }
    local dialog = StaticPopup_Show("DCQOS_DELETE_TEMPLATE", name)
    if dialog then
        dialog.data = name
    end
end

function TalentManager:ShowSendDialog(name)
    StaticPopupDialogs["DCQOS_SEND_TEMPLATE"] = StaticPopupDialogs["DCQOS_SEND_TEMPLATE"] or {
        text = "Send loadout '%s' to player:",
        hasEditBox = 1,
        button1 = ACCEPT,
        button2 = CANCEL,
        OnAccept = function(dialog)
            local editBox = GetPopupEditBox(dialog)
            local target = editBox and editBox:GetText()
            if target and target ~= "" and dialog.data then
                TalentManager:SendTemplateToPlayer(dialog.data, target)
            end
        end,
        EditBoxOnEnterPressed = function(editBox)
            local parent = editBox:GetParent()
            StaticPopupDialogs["DCQOS_SEND_TEMPLATE"].OnAccept(parent)
            parent:Hide()
        end,
        EditBoxOnEscapePressed = function(editBox) editBox:GetParent():Hide() end,
        timeout = 0, whileDead = 1, hideOnEscape = 1,
    }
    local dialog = StaticPopup_Show("DCQOS_SEND_TEMPLATE", name)
    if dialog then
        dialog.data = name
    end
end

-- ============================================================
-- UI: Loadout Dropdown Menu (retail-style loadout picker)
-- ============================================================

local loadoutMenuHost

local function BuildLoadoutMenu(menuSelf, level)
    level = level or 1
    local info

    if level == 1 then
        info = UIDropDownMenu_CreateInfo()
        info.text = "Talent Loadouts"
        info.isTitle = true
        info.notCheckable = true
        UIDropDownMenu_AddButton(info, level)

        local activeName = TalentManager:GetActiveLoadoutName()
        local dirty = TalentManager:IsActiveLoadoutDirty()
        local list = TalentManager:GetTemplateList()

        if #list == 0 then
            info = UIDropDownMenu_CreateInfo()
            info.text = "|cff888888No loadouts saved yet|r"
            info.disabled = true
            info.notCheckable = true
            UIDropDownMenu_AddButton(info, level)
        end

        for _, entry in ipairs(list) do
            info = UIDropDownMenu_CreateInfo()
            local label = entry.name
            if entry.favorite then
                label = "|cffffd200" .. label .. "|r"
            elseif entry.isBackup then
                label = "|cff999999" .. label .. "|r"
            end
            label = label .. " |cff666666(" .. (entry.summary or "?") .. ")|r"
            if entry.name == activeName and dirty then
                label = label .. " |cffff5533*|r"
            end
            info.text = label
            info.checked = (entry.name == activeName)
            info.hasArrow = true
            info.value = entry.name
            local loadoutName = entry.name
            info.func = function()
                TalentManager:ApplyTemplate(loadoutName)
                CloseDropDownMenus()
            end
            UIDropDownMenu_AddButton(info, level)
        end

        info = UIDropDownMenu_CreateInfo()
        info.text = " "
        info.disabled = true
        info.notCheckable = true
        UIDropDownMenu_AddButton(info, level)

        info = UIDropDownMenu_CreateInfo()
        info.text = "Save current build as loadout..."
        info.notCheckable = true
        info.func = function() TalentManager:ShowSaveDialog() end
        UIDropDownMenu_AddButton(info, level)

        info = UIDropDownMenu_CreateInfo()
        info.text = "Import from string / URL..."
        info.notCheckable = true
        info.func = function() TalentManager:ShowImportDialog() end
        UIDropDownMenu_AddButton(info, level)

        if #TalentManager:GetInspectionList() > 0 then
            info = UIDropDownMenu_CreateInfo()
            info.text = "Inspected players"
            info.notCheckable = true
            info.hasArrow = true
            info.value = "__INSPECTIONS__"
            UIDropDownMenu_AddButton(info, level)
        end

        if targetTemplate then
            info = UIDropDownMenu_CreateInfo()
            info.text = "Clear comparison (" .. (targetTemplate.name or "?") .. ")"
            info.notCheckable = true
            info.func = function()
                targetTemplate = nil
                TalentManager:UpdateTalentDisplay()
            end
            UIDropDownMenu_AddButton(info, level)
        end

    elseif level == 2 then
        local value = UIDROPDOWNMENU_MENU_VALUE

        if value == "__INSPECTIONS__" then
            for _, insp in ipairs(TalentManager:GetInspectionList()) do
                info = UIDropDownMenu_CreateInfo()
                info.text = insp.name .. " |cff888888(" .. insp.class .. " " .. (insp.summary or "?") .. ")|r"
                info.notCheckable = true
                local inspName = insp.name
                info.func = function()
                    local ok, msg = TalentManager:SaveInspectionAsTemplate(inspName)
                    if not ok and msg then
                        NotifyTalent("Cannot save inspection: " .. msg, "warning", { title = "Talents" })
                    end
                end
                UIDropDownMenu_AddButton(info, level)
            end
            return
        end

        local name = value
        if not TalentManager:GetTemplate(name) then return end

        info = UIDropDownMenu_CreateInfo()
        info.text = "Activate"
        info.notCheckable = true
        info.func = function()
            TalentManager:ApplyTemplate(name)
            CloseDropDownMenus()
        end
        UIDropDownMenu_AddButton(info, level)

        info = UIDropDownMenu_CreateInfo()
        info.text = "Overwrite with current build"
        info.notCheckable = true
        info.func = function()
            TalentManager:UpdateTemplate(name)
            CloseDropDownMenus()
        end
        UIDropDownMenu_AddButton(info, level)

        info = UIDropDownMenu_CreateInfo()
        info.text = "Duplicate"
        info.notCheckable = true
        info.func = function()
            TalentManager:CopyTemplate(name)
            CloseDropDownMenus()
        end
        UIDropDownMenu_AddButton(info, level)

        info = UIDropDownMenu_CreateInfo()
        info.text = "Favorite"
        info.checked = TalentManager:IsFavorite(name)
        info.func = function()
            TalentManager:ToggleFavorite(name)
            CloseDropDownMenus()
        end
        UIDropDownMenu_AddButton(info, level)

        info = UIDropDownMenu_CreateInfo()
        info.text = "Compare with current"
        info.notCheckable = true
        info.func = function()
            targetTemplate = TalentManager:GetTemplate(name)
            TalentManager:UpdateTalentDisplay()
            CloseDropDownMenus()
        end
        UIDropDownMenu_AddButton(info, level)

        info = UIDropDownMenu_CreateInfo()
        info.text = "Rename..."
        info.notCheckable = true
        info.func = function()
            TalentManager:ShowRenameDialog(name)
            CloseDropDownMenus()
        end
        UIDropDownMenu_AddButton(info, level)

        info = UIDropDownMenu_CreateInfo()
        info.text = "Export string..."
        info.notCheckable = true
        info.func = function()
            TalentManager:ShowExportDialog(TalentManager:ExportToString(name), "Loadout String")
            CloseDropDownMenus()
        end
        UIDropDownMenu_AddButton(info, level)

        info = UIDropDownMenu_CreateInfo()
        info.text = "WoWHead link..."
        info.notCheckable = true
        info.func = function()
            TalentManager:ShowExportDialog(TalentManager:ExportToURL(name, "wowhead"), "WoWHead URL")
            CloseDropDownMenus()
        end
        UIDropDownMenu_AddButton(info, level)

        info = UIDropDownMenu_CreateInfo()
        info.text = "Send to player..."
        info.notCheckable = true
        info.func = function()
            TalentManager:ShowSendDialog(name)
            CloseDropDownMenus()
        end
        UIDropDownMenu_AddButton(info, level)

        info = UIDropDownMenu_CreateInfo()
        info.text = "|cffff5533Delete...|r"
        info.notCheckable = true
        info.func = function()
            TalentManager:ShowDeleteDialog(name)
            CloseDropDownMenus()
        end
        UIDropDownMenu_AddButton(info, level)
    end
end

local function GetLoadoutMenuHost()
    if not loadoutMenuHost then
        loadoutMenuHost = CreateFrame("Frame", "DCQoSLoadoutMenuHost", UIParent, "UIDropDownMenuTemplate")
    end
    UIDropDownMenu_Initialize(loadoutMenuHost, BuildLoadoutMenu, "MENU")
    return loadoutMenuHost
end

-- Refresh header widgets (loadout button text, spec buttons)
function TalentManager:RefreshLoadoutUI()
    if not mainFrame then return end

    local loadoutBtn = mainFrame.loadoutButton
    if loadoutBtn and loadoutBtn.text then
        local activeName = self:GetActiveLoadoutName()
        if activeName then
            local dirty = self:IsActiveLoadoutDirty()
            loadoutBtn.text:SetText("|cffffd200" .. activeName .. "|r" .. (dirty and " |cffff5533(modified)|r" or ""))
        else
            loadoutBtn.text:SetText("|cff999999Select loadout...|r")
        end
    end

    local activeSpec = self:GetActiveSpec()
    local numSpecs = self:GetNumSpecs()
    for i = 1, 2 do
        local specBtn = mainFrame["specBtn" .. i]
        if specBtn then
            if i <= numSpecs then
                specBtn:Enable()
            else
                specBtn:Disable()
            end
            if i == activeSpec then
                specBtn:SetText("|cffffd200Spec " .. i .. "|r")
            else
                specBtn:SetText("Spec " .. i)
            end
        end
    end
end

-- ============================================================
-- UI: Main Frame
-- ============================================================

function TalentManager:CreateMainFrame()
    if mainFrame then return mainFrame end

    local settings = addon.settings.talentManager

    local frame = CreateFrame("Frame", "DCQoSTalentManagerFrame", UIParent)
    frame:SetSize(700, 604)
    frame:SetPoint("CENTER", 50, 0)
    frame:SetMovable(true)
    frame:EnableMouse(true)
    frame:SetClampedToScreen(true)
    frame:RegisterForDrag("LeftButton")
    frame:SetScript("OnDragStart", function(self)
        if not settings.lockFrame then
            self:StartMoving()
        end
    end)
    frame:SetScript("OnDragStop", function(self)
        self:StopMovingOrSizing()
        local point, _, relPoint, x, y = self:GetPoint()
        settings.framePos = { point = point, relPoint = relPoint, x = x, y = y }
    end)
    frame:Hide()

    -- Retail-dark chrome: flat slate panel with a 1px border
    frame:SetBackdrop({
        bgFile = FLAT_TEXTURE,
        edgeFile = FLAT_TEXTURE,
        edgeSize = 1,
    })
    frame:SetBackdropColor(C_FRAME_BG[1], C_FRAME_BG[2], C_FRAME_BG[3], 0.97)
    frame:SetBackdropBorderColor(C_BORDER[1], C_BORDER[2], C_BORDER[3], 1)

    -- Faint FelLeather grain keeps the DC house texture without
    -- fighting the dark retail palette
    local bgTex = frame:CreateTexture(nil, "BACKGROUND", nil, 1)
    bgTex:SetPoint("TOPLEFT", 1, -1)
    bgTex:SetPoint("BOTTOMRIGHT", -1, 1)
    bgTex:SetTexture(BG_FELLEATHER)
    bgTex:SetAlpha(0.05)
    if bgTex.SetHorizTile then bgTex:SetHorizTile(false) end
    if bgTex.SetVertTile then bgTex:SetVertTile(false) end
    frame.bgTex = bgTex

    -- Separator between header and trees
    local headerLine = frame:CreateTexture(nil, "BORDER")
    headerLine:SetPoint("TOPLEFT", 12, -HEADER_HEIGHT)
    headerLine:SetPoint("TOPRIGHT", -12, -HEADER_HEIGHT)
    headerLine:SetHeight(1)
    headerLine:SetTexture(FLAT_TEXTURE)
    headerLine:SetVertexColor(C_BORDER[1], C_BORDER[2], C_BORDER[3], 0.9)

    -- Spec banner: primary-tree icon + class-coloured name (retail style)
    local iconFrame = CreateFrame("Frame", nil, frame)
    iconFrame:SetSize(42, 42)
    iconFrame:SetPoint("TOPLEFT", 14, -11)
    iconFrame:SetBackdrop({ bgFile = FLAT_TEXTURE, edgeFile = FLAT_TEXTURE, edgeSize = 1 })
    iconFrame:SetBackdropColor(0, 0, 0, 0.9)
    iconFrame:SetBackdropBorderColor(C_GOLD[1], C_GOLD[2], C_GOLD[3], 0.7)

    local specIcon = iconFrame:CreateTexture(nil, "ARTWORK")
    specIcon:SetPoint("TOPLEFT", 2, -2)
    specIcon:SetPoint("BOTTOMRIGHT", -2, 2)
    specIcon:SetTexture("Interface\\Icons\\INV_Misc_QuestionMark")
    specIcon:SetTexCoord(0.07, 0.93, 0.07, 0.93)
    frame.specIcon = specIcon

    local specName = frame:CreateFontString(nil, "ARTWORK", "GameFontNormalLarge")
    specName:SetPoint("TOPLEFT", iconFrame, "TOPRIGHT", 10, -3)
    specName:SetText("Talents")
    frame.specName = specName

    local specSub = frame:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    specSub:SetPoint("TOPLEFT", specName, "BOTTOMLEFT", 0, -5)
    specSub:SetText("")
    frame.specSub = specSub

    -- Close button
    local closeBtn = CreateFrame("Button", nil, frame, "UIPanelCloseButton")
    closeBtn:SetPoint("TOPRIGHT", -4, -4)

    -- Header row 1 (right): loadout picker
    local newLoadoutBtn = CreateFlatButton(frame, "+ New", 52, 22)
    newLoadoutBtn:SetPoint("TOPRIGHT", -34, -12)
    newLoadoutBtn:SetScript("OnClick", function() TalentManager:ShowSaveDialog() end)
    newLoadoutBtn:HookScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_TOP")
        GameTooltip:SetText("Save current build as a new loadout")
        GameTooltip:Show()
    end)
    newLoadoutBtn:HookScript("OnLeave", function() GameTooltip:Hide() end)
    frame.newLoadoutButton = newLoadoutBtn

    local loadoutBtn = CreateFrame("Button", "DCQoSLoadoutButton", frame)
    loadoutBtn:SetSize(190, 22)
    loadoutBtn:SetPoint("RIGHT", newLoadoutBtn, "LEFT", -4, 0)
    if addon.StyleActionButton then
        addon:StyleActionButton(loadoutBtn)
    end
    local loadoutText = loadoutBtn:CreateFontString(nil, "OVERLAY", "GameFontHighlight")
    loadoutText:SetPoint("LEFT", 8, 0)
    loadoutText:SetPoint("RIGHT", -20, 0)
    loadoutText:SetJustifyH("LEFT")
    loadoutText:SetText("|cff999999Select loadout...|r")
    loadoutBtn.text = loadoutText
    local loadoutArrow = loadoutBtn:CreateTexture(nil, "OVERLAY")
    loadoutArrow:SetSize(12, 12)
    loadoutArrow:SetPoint("RIGHT", -5, 0)
    loadoutArrow:SetTexture("Interface\\ChatFrame\\ChatFrameExpandArrow")
    -- Rotate the right-arrow 90 degrees clockwise so it points down
    loadoutArrow:SetTexCoord(0, 1, 1, 1, 0, 0, 1, 0)
    loadoutBtn:SetScript("OnClick", function(self)
        ToggleDropDownMenu(1, nil, GetLoadoutMenuHost(), "DCQoSLoadoutButton", 0, 0)
    end)
    frame.loadoutButton = loadoutBtn

    -- Header row 2 (right): search + spec switch + glyphs + prestige
    local prestigeBtn = CreateFlatButton(frame, "Prestige", 64, 22)
    prestigeBtn:SetPoint("TOPRIGHT", -34, -38)
    prestigeBtn:SetScript("OnClick", function() TalentManager:OpenPrestigeTalents() end)
    prestigeBtn:HookScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_TOP")
        GameTooltip:SetText("Prestige Talents")
        GameTooltip:AddLine("Account-wide prestige perks, challenges and the reward track.", 1, 1, 1, true)
        GameTooltip:Show()
    end)
    prestigeBtn:HookScript("OnLeave", function() GameTooltip:Hide() end)
    frame.prestigeButton = prestigeBtn

    local glyphBtn = CreateFlatButton(frame, "Glyphs", 58, 22)
    glyphBtn:SetPoint("RIGHT", prestigeBtn, "LEFT", -4, 0)
    glyphBtn:SetScript("OnClick", function() TalentManager:ToggleGlyphFrame() end)
    frame.glyphButton = glyphBtn

    for i = 2, 1, -1 do
        local specBtn = CreateFlatButton(frame, "Spec " .. i, 52, 22)
        if i == 2 then
            specBtn:SetPoint("RIGHT", glyphBtn, "LEFT", -4, 0)
        else
            specBtn:SetPoint("RIGHT", frame.specBtn2, "LEFT", -4, 0)
        end
        specBtn:SetScript("OnClick", function()
            TalentManager:SwitchSpec(i)
        end)
        frame["specBtn" .. i] = specBtn
    end

    local searchBox = CreateFrame("EditBox", nil, frame)
    searchBox:SetSize(150, 22)
    searchBox:SetPoint("RIGHT", frame.specBtn1, "LEFT", -10, 0)
    searchBox:SetAutoFocus(false)
    searchBox:SetMaxLetters(40)
    searchBox:SetFontObject(GameFontHighlightSmall)
    searchBox:SetTextInsets(6, 6, 0, 0)
    searchBox:SetBackdrop({ bgFile = FLAT_TEXTURE, edgeFile = FLAT_TEXTURE, edgeSize = 1 })
    searchBox:SetBackdropColor(0, 0, 0, 0.55)
    searchBox:SetBackdropBorderColor(C_BORDER[1], C_BORDER[2], C_BORDER[3], 1)
    local searchHint = searchBox:CreateFontString(nil, "OVERLAY", "GameFontDisableSmall")
    searchHint:SetPoint("LEFT", 7, 0)
    searchHint:SetText("Search talents...")
    searchBox:SetScript("OnTextChanged", function(self)
        local text = self:GetText() or ""
        if text == "" then searchHint:Show() else searchHint:Hide() end
        TalentManager:SetSearchText(text)
    end)
    searchBox:SetScript("OnEscapePressed", function(self)
        self:SetText("")
        self:ClearFocus()
    end)
    searchBox:SetScript("OnEnterPressed", function(self) self:ClearFocus() end)
    frame.searchBox = searchBox

    -- Footer: pending-changes bar (retail "Apply Changes")
    local footer = CreateFrame("Frame", nil, frame)
    footer:SetPoint("BOTTOMLEFT", 1, 1)
    footer:SetPoint("BOTTOMRIGHT", -1, 1)
    footer:SetHeight(FOOTER_HEIGHT)
    frame.footer = footer

    local footerBg = footer:CreateTexture(nil, "BACKGROUND")
    footerBg:SetAllPoints()
    footerBg:SetTexture(FLAT_TEXTURE)
    footerBg:SetVertexColor(0, 0, 0, 0.35)

    local footerLine = footer:CreateTexture(nil, "BORDER")
    footerLine:SetPoint("TOPLEFT", 11, 0)
    footerLine:SetPoint("TOPRIGHT", -11, 0)
    footerLine:SetHeight(1)
    footerLine:SetTexture(FLAT_TEXTURE)
    footerLine:SetVertexColor(C_BORDER[1], C_BORDER[2], C_BORDER[3], 0.9)

    local pendingText = footer:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    pendingText:SetPoint("LEFT", 16, 0)
    frame.pendingText = pendingText

    local applyBtn = CreateFlatButton(footer, "Apply Changes", 108, 24)
    applyBtn:SetPoint("RIGHT", -12, 0)
    applyBtn:SetScript("OnClick", function() TalentManager:ApplyStagedChanges() end)
    frame.applyButton = applyBtn

    local undoBtn = CreateFlatButton(footer, "Undo", 56, 24)
    undoBtn:SetPoint("RIGHT", applyBtn, "LEFT", -6, 0)
    undoBtn:SetScript("OnClick", function() TalentManager:ClearStagedPoints() end)
    frame.undoButton = undoBtn

    -- Talent trees container
    local treesFrame = CreateFrame("Frame", nil, frame)
    treesFrame:SetPoint("TOPLEFT", 20, -(HEADER_HEIGHT + 8))
    treesFrame:SetPoint("RIGHT", -8, 0)
    treesFrame:SetHeight(TREE_HEIGHT + TREE_TOP_OFFSET)
    frame.treesFrame = treesFrame

    -- Create 3 tree frames
    frame.trees = {}
    local treeGap = 4
    local totalTreesWidth = (TREE_WIDTH * 3) + (treeGap * 2)
    local availableWidth = frame:GetWidth() - 28 -- left+right padding
    local startX = 0
    if availableWidth and totalTreesWidth and availableWidth > totalTreesWidth then
        startX = math.floor(((availableWidth - totalTreesWidth) / 2) + 0.5)
    end
    for tab = 1, 3 do
        local tree = CreateTalentTreeFrame(treesFrame, tab)
        tree:SetPoint("TOPLEFT", treesFrame, "TOPLEFT", startX + (tab - 1) * (TREE_WIDTH + treeGap), 0)
        frame.trees[tab] = tree
    end

    mainFrame = frame
    tinsert(UISpecialFrames, "DCQoSTalentManagerFrame")

    -- Restore position
    if settings.framePos and settings.framePos.point then
        frame:ClearAllPoints()
        frame:SetPoint(settings.framePos.point, UIParent, settings.framePos.relPoint,
                       settings.framePos.x, settings.framePos.y)
    end

    frame:SetScale(settings.frameScale or 1)

    return frame
end

function TalentManager:AnchorToTalentFrame()
    if not mainFrame then return end
    if PlayerTalentFrame and PlayerTalentFrame:IsShown() then
        mainFrame:ClearAllPoints()
        mainFrame:SetPoint("TOPLEFT", PlayerTalentFrame, "TOPRIGHT", 10, -30)
    elseif addon.settings.talentManager.framePos and addon.settings.talentManager.framePos.point then
        local pos = addon.settings.talentManager.framePos
        mainFrame:ClearAllPoints()
        mainFrame:SetPoint(pos.point, UIParent, pos.relPoint, pos.x, pos.y)
    else
        mainFrame:ClearAllPoints()
        mainFrame:SetPoint("CENTER")
    end
end

function TalentManager:FindTalentFrameRightAnchor(excludeButton)
    if not PlayerTalentFrame or not PlayerTalentFrame.GetChildren then return nil end

    local parentRight = PlayerTalentFrame:GetRight()
    if not parentRight then return nil end

    local bestFrame = nil
    local bestBottom = nil

    local function Consider(frame)
        if not frame or frame == excludeButton then return end
        if not frame.IsShown or not frame:IsShown() then return end
        if frame.GetObjectType and frame:GetObjectType() ~= "Button" then return end

        local w = frame.GetWidth and frame:GetWidth() or 0
        local h = frame.GetHeight and frame:GetHeight() or 0
        if w < 20 or w > 48 or h < 20 or h > 48 then return end

        local right = frame.GetRight and frame:GetRight()
        local bottom = frame.GetBottom and frame:GetBottom()
        if not right or not bottom then return end
        if math.abs(right - parentRight) > 45 then return end

        if not bestBottom or bottom < bestBottom then
            bestBottom = bottom
            bestFrame = frame
        end
    end

    local children = { PlayerTalentFrame:GetChildren() }
    for _, child in ipairs(children) do
        Consider(child)
    end

    return bestFrame
end

function TalentManager:PositionTalentFrameButton(button)
    if not button or not PlayerTalentFrame then return end
    button:ClearAllPoints()
    -- Position below the spec tabs on the right side
    local specTab2 = _G["PlayerSpecTab2"]
    if specTab2 and specTab2:IsShown() then
        button:SetPoint("TOP", specTab2, "BOTTOM", 0, -15)
        return
    end
    local specTab1 = _G["PlayerSpecTab1"] 
    if specTab1 and specTab1:IsShown() then
        button:SetPoint("TOP", specTab1, "BOTTOM", 0, -55)
        return
    end
    -- Fallback: position on right side below close button
    button:SetPoint("TOPRIGHT", PlayerTalentFrame, "TOPRIGHT", -8, -90)
end

function TalentManager:ShowExportDialog(text, title)
    StaticPopupDialogs["DCQOS_EXPORT_TEMPLATE"] = {
        text = (title or "Export") .. ":",
        hasEditBox = 1,
        button1 = OKAY,
        OnShow = function(self)
            local editBox = GetPopupEditBox(self)
            if editBox then
                editBox:SetText(self.data or "")
                editBox:HighlightText()
                editBox:SetFocus()
            end
        end,
        EditBoxOnEscapePressed = function(self) self:GetParent():Hide() end,
        timeout = 0, whileDead = 1, hideOnEscape = 1,
    }
    
    local dialog = StaticPopup_Show("DCQOS_EXPORT_TEMPLATE")
    if dialog then
        dialog.data = text
        local editBox = GetPopupEditBox(dialog)
        if editBox then
            editBox:SetText(text)
            editBox:HighlightText()
        end
    end
end

function TalentManager:ShowImportDialog()
    StaticPopupDialogs["DCQOS_IMPORT_TEMPLATE"] = {
        text = "Paste template string or URL:",
        hasEditBox = 1,
        button1 = ACCEPT, button2 = CANCEL,
        OnAccept = function(self)
            local editBox = GetPopupEditBox(self)
            local str = editBox and editBox:GetText()
            if str and str ~= "" then
                local success, msg = TalentManager:ImportFromString(str)
                if success then
                    TalentManager:UpdateTemplateDropdown()
                else
                    NotifyTalent("Import failed: " .. (msg or "unknown"), "warning", { title = "Talents" })
                end
            end
        end,
        EditBoxOnEnterPressed = function(self)
            local parent = self:GetParent()
            StaticPopupDialogs["DCQOS_IMPORT_TEMPLATE"].OnAccept(parent)
            parent:Hide()
        end,
        EditBoxOnEscapePressed = function(self) self:GetParent():Hide() end,
        timeout = 0, whileDead = 1, hideOnEscape = 1,
    }
    StaticPopup_Show("DCQOS_IMPORT_TEMPLATE")
end

-- Legacy entry points kept for older call sites; the loadout dropdown is
-- built on demand by BuildLoadoutMenu, so a header refresh is all that's left.
function TalentManager:UpdateTemplateDropdown()
    self:RefreshLoadoutUI()
end

function TalentManager:UpdateInspectDropdown()
    self:RefreshLoadoutUI()
end

function TalentManager:UpdateTalentDisplay()
    if not mainFrame or not mainFrame:IsShown() then return end

    local settings = addon.settings.talentManager
    local current = GetCurrentTalents()
    local effective = GetEffectiveTalents()
    local talentGroup = SafeGetActiveTalentGroup(nil, nil)
    local filter = searchText ~= "" and searchText or nil

    for tab = 1, 3 do
        local tree = mainFrame.trees[tab]
        if tree then
            local points = GetTreePoints(current, tab)
            local stagedTree = GetStagedTotal(tab)
            if stagedTree > 0 then
                tree.pointsText:SetText("|cffffc726" .. points .. "|r |cff55e055+" .. stagedTree .. "|r pts")
            elseif points > 0 then
                tree.pointsText:SetText("|cffffc726" .. points .. "|r pts")
            else
                tree.pointsText:SetText("|cff888888" .. points .. " pts|r")
            end

            -- Clear old lines
            for _, lines in pairs(tree.prereqLines or {}) do
                for _, line in ipairs(lines) do
                    ReleaseLine(line)
                end
            end
            tree.prereqLines = {}

            -- Update buttons and draw lines
            for i, button in pairs(tree.talentButtons) do
                if button then
                    local currentRank = current[tab] and current[tab][i] or 0
                    local stagedRank = GetStagedRank(tab, i)
                    local targetRank = targetTemplate and targetTemplate.talents and
                                       targetTemplate.talents[tab] and targetTemplate.talents[tab][i]
                    local state = GetTalentState(effective, tab, i)

                    -- Refresh icon display
                    if button.icon then
                        local _, iconPath = SafeGetTalentInfo(tab, i, nil, button.pet, talentGroup)
                        local normalized = NormalizeTalentIconPath(iconPath)
                        if normalized then
                            button.icon:SetTexture(normalized)
                        else
                            button.icon:SetTexture("Interface\\Icons\\INV_Misc_QuestionMark")
                        end
                        button.icon:SetTexCoord(0.07, 0.93, 0.07, 0.93)
                    end

                    button.currentRank = currentRank
                    UpdateTalentButtonVisual(button, state, currentRank, button.maxRank, targetRank, stagedRank)

                    -- Search filter: dim non-matching nodes
                    if filter and not (button.name and button.name:lower():find(filter, 1, true)) then
                        button:SetAlpha(0.18)
                    else
                        button:SetAlpha(1)
                    end

                    -- Edges: gold once the path is unlocked, dark otherwise
                    local lineColor
                    if state ~= "locked" then
                        lineColor = { r = C_GOLD[1], g = C_GOLD[2], b = C_GOLD[3], a = 0.9 }
                    else
                        lineColor = { r = 0.30, g = 0.31, b = 0.36, a = 0.9 }
                    end

                    -- Draw prereq lines using GetTalentPrereqs API
                    local prereqTier, prereqColumn = SafeGetTalentPrereqs(tab, i, nil, button.pet, talentGroup)
                    if prereqTier and prereqColumn then
                        -- Find the prereq button by tier/column
                        for prereqIdx, prereqBtn in pairs(tree.talentButtons) do
                            if prereqBtn.tier == prereqTier and prereqBtn.column == prereqColumn then
                                local lines = DrawPrereqLine(tree.container, prereqBtn, button, lineColor)
                                if lines then
                                    tree.prereqLines[i] = lines
                                end
                                break
                            end
                        end
                    elseif button.prereqTalent and button.prereqTalent > 0 then
                        -- Fallback to stored prereq index
                        local prereqBtn = tree.talentButtons[button.prereqTalent]
                        if prereqBtn then
                            local lines = DrawPrereqLine(tree.container, prereqBtn, button, lineColor)
                            if lines then
                                tree.prereqLines[i] = lines
                            end
                        end
                    end
                end
            end
        end
    end

    -- Retail-style spec banner: primary tree names the "spec"
    local classLocal, classToken = UnitClass("player")
    local classColor = RAID_CLASS_COLORS and classToken and RAID_CLASS_COLORS[classToken]
    local treeNames = GetTreeNames()
    local treeIcons = GetTreeIcons()
    local primary = GetPrimaryTree(effective)
    if mainFrame.specName then
        local label
        if GetTotalPoints(effective) > 0 then
            label = (treeNames[primary] or "") .. " " .. (classLocal or "")
        else
            label = classLocal or "Talents"
        end
        if classColor then
            mainFrame.specName:SetTextColor(classColor.r, classColor.g, classColor.b)
        end
        mainFrame.specName:SetText(label)
    end
    if mainFrame.specIcon and treeIcons[primary] then
        mainFrame.specIcon:SetTexture("Interface\\Icons\\" .. treeIcons[primary])
    end

    local total = GetTotalPoints(current)
    local unspent = SafeGetUnspentTalentPoints()
    local stagedCount = GetStagedTotal()
    local sub = GetPointSummary(current) .. "  |cff555555•|r  " .. (unspent - stagedCount)
        .. " unspent (Lvl " .. GetRequiredLevel(total) .. "+)"
    if targetTemplate then
        sub = sub .. "  |cff555555•|r  vs |cffffd200" .. (targetTemplate.name or "?") .. "|r"
    end
    if mainFrame.specSub then
        mainFrame.specSub:SetText(sub)
    end

    -- Footer: pending-changes state
    if mainFrame.pendingText then
        if not settings.stageChanges then
            mainFrame.pendingText:SetText("|cff777777Instant mode — clicks learn talents immediately|r")
        elseif stagedCount > 0 then
            mainFrame.pendingText:SetText("|cff55e055" .. stagedCount .. " pending point(s)|r  |cff888888— right-click a talent to remove|r")
        else
            mainFrame.pendingText:SetText("|cff777777No pending changes — click talents to stage points|r")
        end
    end
    if mainFrame.applyButton then
        if stagedCount > 0 then mainFrame.applyButton:Enable() else mainFrame.applyButton:Disable() end
    end
    if mainFrame.undoButton then
        if stagedCount > 0 then mainFrame.undoButton:Enable() else mainFrame.undoButton:Disable() end
    end

    self:RefreshLoadoutUI()
end

function TalentManager:PopulateTalentTrees(pet)
    if not mainFrame then return end

    local overallMaxTier = 1

    for tab = 1, 3 do
        local tree = mainFrame.trees[tab]
        if tree then
            -- Reuse existing buttons: talent identity is static per class,
            -- ranks/icons are refreshed in UpdateTalentDisplay. Recreating
            -- them on every open/spec switch leaked frames.
            if tree.poolPet ~= (pet and true or false) then
                for _, button in pairs(tree.buttonPool or {}) do
                    button:Hide()
                end
                tree.buttonPool = {}
                tree.poolPet = (pet and true or false)
            end
            for _, button in pairs(tree.buttonPool) do
                button:Hide()
            end
            tree.talentButtons = {}

            for _, lines in pairs(tree.prereqLines or {}) do
                for _, line in ipairs(lines) do ReleaseLine(line) end
            end
            tree.prereqLines = {}

            local numTalents = SafeGetNumTalents(tab, nil, pet)
            local maxColumn = 1
            for i = 1, numTalents do
                local button = tree.buttonPool[i]
                if not button then
                    button = CreateTalentButton(tree.container, tab, i, pet)
                    tree.buttonPool[i] = button
                end
                if button then
                    button:Show()
                    tree.talentButtons[i] = button
                    if button.column and button.column > maxColumn then
                        maxColumn = button.column
                    end
                    if button.tier and button.tier > overallMaxTier then
                        overallMaxTier = button.tier
                    end
                end
            end

            -- Center the talent grid horizontally inside the tree panel
            local containerWidth = tree.container:GetWidth()
            if not containerWidth or containerWidth <= 0 then
                containerWidth = TREE_WIDTH - 16
            end
            local gridWidth = (maxColumn - 1) * TALENT_SPACING_X + TALENT_BUTTON_SIZE
            local xBase = math.max(0, math.floor((containerWidth - gridWidth) / 2 + 0.5))

            for _, button in pairs(tree.talentButtons) do
                local x = xBase + (button.column - 1) * TALENT_SPACING_X
                local y = -(button.tier - 1) * TALENT_SPACING_Y
                button:ClearAllPoints()
                button:SetPoint("TOPLEFT", x, y)
            end
        end
    end

    -- DC-255 trees can exceed the stock 11 tiers; grow the frame to fit
    local neededTreeHeight = TREE_TOP_OFFSET + 2 + (overallMaxTier - 1) * TALENT_SPACING_Y + TALENT_BUTTON_SIZE + 10
    local treeHeight = math.max(TREE_HEIGHT + TREE_TOP_OFFSET, neededTreeHeight)
    for tab = 1, 3 do
        local tree = mainFrame.trees[tab]
        if tree then
            tree:SetHeight(treeHeight)
            LayoutTreeBackground(tree)
        end
    end
    mainFrame.treesFrame:SetHeight(treeHeight)
    mainFrame:SetHeight(HEADER_HEIGHT + 8 + treeHeight + FOOTER_HEIGHT + 6)
end

-- ============================================================
-- UI: Glyph Frame
-- ============================================================

function TalentManager:CreateGlyphFrame()
    if glyphFrame then return glyphFrame end
    
    local settings = addon.settings.talentManager
    
    local frame = CreateFrame("Frame", "DCQoSGlyphFrame", UIParent)
    frame:SetSize(340, 470)
    frame:SetPoint("CENTER", 360, 0)
    frame:SetMovable(true)
    frame:EnableMouse(true)
    frame:SetClampedToScreen(true)
    frame:RegisterForDrag("LeftButton")
    frame:SetScript("OnDragStart", function(self)
        if not settings.lockFrame then self:StartMoving() end
    end)
    frame:SetScript("OnDragStop", function(self)
        self:StopMovingOrSizing()
        local point, _, relPoint, x, y = self:GetPoint()
        settings.glyphFramePos = { point = point, relPoint = relPoint, x = x, y = y }
    end)
    frame:Hide()
    
    -- Retail-dark chrome matching the talent frame
    frame:SetBackdrop({
        bgFile = FLAT_TEXTURE,
        edgeFile = FLAT_TEXTURE,
        edgeSize = 1,
    })
    frame:SetBackdropColor(C_FRAME_BG[1], C_FRAME_BG[2], C_FRAME_BG[3], 0.97)
    frame:SetBackdropBorderColor(C_BORDER[1], C_BORDER[2], C_BORDER[3], 1)

    local glyphBgTex = frame:CreateTexture(nil, "BACKGROUND", nil, 1)
    glyphBgTex:SetPoint("TOPLEFT", 1, -1)
    glyphBgTex:SetPoint("BOTTOMRIGHT", -1, 1)
    glyphBgTex:SetTexture(BG_FELLEATHER)
    glyphBgTex:SetAlpha(0.05)
    if glyphBgTex.SetHorizTile then glyphBgTex:SetHorizTile(false) end
    if glyphBgTex.SetVertTile then glyphBgTex:SetVertTile(false) end

    -- Title
    local title = frame:CreateFontString(nil, "OVERLAY", "GameFontNormalLarge")
    title:SetPoint("TOP", 0, -14)
    title:SetText("Glyphs")

    local titleLine = frame:CreateTexture(nil, "BORDER")
    titleLine:SetPoint("TOPLEFT", 12, -34)
    titleLine:SetPoint("TOPRIGHT", -12, -34)
    titleLine:SetHeight(1)
    titleLine:SetTexture(FLAT_TEXTURE)
    titleLine:SetVertexColor(C_BORDER[1], C_BORDER[2], C_BORDER[3], 0.9)

    local closeBtn = CreateFrame("Button", nil, frame, "UIPanelCloseButton")
    closeBtn:SetPoint("TOPRIGHT", -5, -5)
    
    -- Spec toggle row
    local specRow = CreateFrame("Frame", nil, frame)
    specRow:SetPoint("TOPLEFT", 15, -36)
    specRow:SetSize(310, 22)
    
    local specToggle = CreateFrame("CheckButton", nil, specRow, "UICheckButtonTemplate")
    specToggle:SetSize(20, 20)
    specToggle:SetPoint("LEFT", 0, 0)
    specToggle.text = specToggle:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    specToggle.text:SetPoint("LEFT", specToggle, "RIGHT", 2, 0)
    specToggle.text:SetText("Alt Spec")
    specToggle:SetScript("OnClick", function(self)
        local group = self:GetChecked() and (3 - TalentManager:GetActiveSpec()) or TalentManager:GetActiveSpec()
        frame.viewingGroup = group
        TalentManager:UpdateGlyphDisplay()
    end)
    frame.viewingGroup = self:GetActiveSpec()
    if TalentManager:GetNumSpecs() < 2 then
        specToggle:Disable()
        specToggle:SetChecked(false)
        specToggle.text:SetText("Single Spec")
    end

    local viewText = frame:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    viewText:SetPoint("LEFT", specToggle.text, "RIGHT", 8, 0)
    viewText:SetText("")
    frame.viewText = viewText

    local openBlizz = CreateFlatButton(specRow, "Blizzard UI", 100, 18)
    openBlizz:SetPoint("RIGHT", specRow, "RIGHT", 0, 0)
    openBlizz:SetScript("OnClick", function()
        TalentManager:OpenBlizzardTalentUI(3)
    end)

    -- Helper to create a glyph socket (flat DC style)
    local function CreateGlyphSocket(parent, x, y, glyphType, index)
        local slot = CreateFrame("Button", nil, parent)
        slot:SetSize(56, 56)
        slot:SetPoint("TOP", parent, "TOP", x, y)
        slot.slotIndex = index
        slot.slotKind = glyphType

        -- Colored 1px border (kept as .ring so loadout diff marking works)
        local ring = slot:CreateTexture(nil, "BACKGROUND")
        ring:SetPoint("TOPLEFT", -1, 1)
        ring:SetPoint("BOTTOMRIGHT", 1, -1)
        ring:SetTexture(FLAT_TEXTURE)
        if glyphType == "major" then
            ring:SetVertexColor(1, 0.82, 0, 1)  -- Gold for major
        else
            ring:SetVertexColor(0.5, 0.7, 1, 1)  -- Blue for minor
        end
        slot.ring = ring

        -- Socket backdrop
        local socketBg = slot:CreateTexture(nil, "BACKGROUND", nil, 1)
        socketBg:SetAllPoints(slot)
        socketBg:SetTexture(FLAT_TEXTURE)
        socketBg:SetVertexColor(0.1, 0.1, 0.1, 0.95)
        slot.socketBg = socketBg

        -- Glyph icon
        local glyph = slot:CreateTexture(nil, "ARTWORK")
        glyph:SetSize(48, 48)
        glyph:SetPoint("CENTER")
        glyph:SetTexCoord(0.08, 0.92, 0.08, 0.92)
        slot.glyph = glyph
        slot.icon = glyph

        -- Subtle sheen for filled sockets
        local shine = slot:CreateTexture(nil, "OVERLAY")
        shine:SetAllPoints(slot)
        shine:SetTexture(FLAT_TEXTURE)
        shine:SetBlendMode("ADD")
        shine:SetAlpha(0)
        slot.shine = shine

        -- Name label below the socket
        local nameLabel = slot:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
        nameLabel:SetPoint("TOP", slot, "BOTTOM", 0, -3)
        nameLabel:SetWidth(94)
        nameLabel:SetJustifyH("CENTER")
        nameLabel:SetText("")
        slot.nameLabel = nameLabel

        -- Highlight on mouseover
        local highlight = slot:CreateTexture(nil, "HIGHLIGHT")
        highlight:SetAllPoints(slot)
        highlight:SetTexture("Interface\\Buttons\\ButtonHilight-Square")
        highlight:SetBlendMode("ADD")
        highlight:SetAlpha(0.5)
        slot.highlight = highlight
        
        slot:SetScript("OnEnter", function(self)
            GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
            if self.glyphData and self.glyphData.spellId then
                if GameTooltip.SetSpellByID then
                    GameTooltip:SetSpellByID(self.glyphData.spellId)
                else
                    GameTooltip:SetHyperlink("spell:" .. tostring(self.glyphData.spellId))
                end
            else
                local typeStr = glyphType == "major" and "|cFFFFD100Major|r" or "|cFF8888FFMinor|r"
                GameTooltip:SetText(typeStr .. " Glyph Slot " .. index)
                GameTooltip:AddLine(self.lockedText or "Empty", 0.7, 0.7, 0.7, true)
            end
            if self.expectedGlyph then
                GameTooltip:AddLine("Loadout wants: " .. (self.expectedGlyph.name or ("spell " .. self.expectedGlyph.spellId)), 1, 0.35, 0.3, true)
            end
            GameTooltip:Show()
        end)
        slot:SetScript("OnLeave", GameTooltip_Hide)
        
        return slot
    end
    
    -- Glyph socket container (top-down rows: label, sockets, label, sockets)
    local socketContainer = CreateFrame("Frame", nil, frame)
    socketContainer:SetPoint("TOP", frame, "TOP", 0, -62)
    socketContainer:SetSize(310, 230)
    frame.socketContainer = socketContainer

    local majorLabel = socketContainer:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    majorLabel:SetPoint("TOP", socketContainer, "TOP", 0, 0)
    majorLabel:SetText("|cFFFFD100Major Glyphs|r")

    frame.majorSlots = {}
    for i = 1, 3 do
        local xOffset = (i - 2) * 100  -- -100, 0, 100
        frame.majorSlots[i] = CreateGlyphSocket(socketContainer, xOffset, -20, "major", i)
    end

    local minorLabel = socketContainer:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    minorLabel:SetPoint("TOP", socketContainer, "TOP", 0, -112)
    minorLabel:SetText("|cFF8888FFMinor Glyphs|r")

    frame.minorSlots = {}
    for i = 1, 3 do
        local xOffset = (i - 2) * 100  -- -100, 0, 100
        frame.minorSlots[i] = CreateGlyphSocket(socketContainer, xOffset, -132, "minor", i)
    end

    -- Divider line
    local divider = frame:CreateTexture(nil, "ARTWORK")
    divider:SetTexture(FLAT_TEXTURE)
    divider:SetVertexColor(0.28, 0.28, 0.28, 1)
    divider:SetSize(290, 1)
    divider:SetPoint("TOP", socketContainer, "BOTTOM", 0, 0)

    -- Available in bags section
    local availLabel = frame:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    availLabel:SetPoint("TOP", divider, "BOTTOM", 0, -8)
    availLabel:SetText("|cFF00FF00Glyphs in Bags:|r")
    
    frame.availText = frame:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    frame.availText:SetPoint("TOP", availLabel, "BOTTOM", 0, -5)
    frame.availText:SetWidth(300)
    frame.availText:SetJustifyH("CENTER")

    -- Loadout glyph controls
    local applyGlyphsBtn = CreateFlatButton(frame, "Apply Loadout Glyphs", 170, 22)
    applyGlyphsBtn:SetPoint("BOTTOM", 0, 12)
    applyGlyphsBtn:SetScript("OnClick", function() TalentManager:ApplyLoadoutGlyphs() end)
    frame.applyGlyphsBtn = applyGlyphsBtn

    local loadoutDiffText = frame:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    loadoutDiffText:SetPoint("BOTTOM", applyGlyphsBtn, "TOP", 0, 5)
    loadoutDiffText:SetWidth(310)
    loadoutDiffText:SetJustifyH("CENTER")
    frame.loadoutDiffText = loadoutDiffText

    glyphFrame = frame
    tinsert(UISpecialFrames, "DCQoSGlyphFrame")
    
    if settings.glyphFramePos and settings.glyphFramePos.point then
        frame:ClearAllPoints()
        frame:SetPoint(settings.glyphFramePos.point, UIParent, settings.glyphFramePos.relPoint,
                       settings.glyphFramePos.x, settings.glyphFramePos.y)
    end
    
    return frame
end

function TalentManager:UpdateGlyphDisplay()
    if not glyphFrame or not glyphFrame:IsShown() then return end

    self:EnsureGlyphUI()

    local group = glyphFrame.viewingGroup or self:GetActiveSpec()
    local current = self:GetCurrentGlyphs(group)

    if glyphFrame.viewText then
        glyphFrame.viewText:SetText("Viewing: Spec " .. tostring(group))
    end

    local function ApplySlot(slot, glyph, kind)
        slot.glyphData = nil
        slot.lockedText = nil
        
        if not glyph then
            -- No glyph data at all
            slot.glyph:Hide()
            slot.shine:SetAlpha(0)
            slot.ring:SetAlpha(0.3)
            slot.lockedText = "Empty"
            if slot.nameLabel then slot.nameLabel:SetText("|cFF666666Empty|r") end
            return
        end

        if not glyph.enabled then
            -- Socket exists but is locked (level requirement)
            slot.glyph:Hide()
            slot.shine:SetAlpha(0)
            slot.ring:SetAlpha(0.2)
            slot.socketBg:SetVertexColor(0.3, 0.3, 0.3, 0.9)
            slot.lockedText = "Locked (level)"
            if slot.nameLabel then slot.nameLabel:SetText("|cFF888888Locked|r") end
            return
        end

        if glyph.spellId then
            -- Has a glyph inscribed
            slot.glyph:Show()
            if glyph.icon then
                slot.glyph:SetTexture(glyph.icon)
            else
                slot.glyph:SetTexture("Interface\\Icons\\INV_Inscription_Tradeskill01")
            end
            slot.shine:SetAlpha(0.06)
            slot.ring:SetAlpha(1)
            slot.socketBg:SetVertexColor(0.1, 0.1, 0.1, 0.9)
            slot.glyphData = glyph
            slot.lockedText = "Inscribed"
            
            -- Show glyph name
            local displayName = glyph.name or "Unknown"
            if #displayName > 14 then
                displayName = displayName:sub(1, 12) .. ".."
            end
            if slot.nameLabel then 
                local color = kind == "major" and "|cFFFFD100" or "|cFF8888FF"
                slot.nameLabel:SetText(color .. displayName .. "|r") 
            end
        else
            -- Socket is open but no glyph
            slot.glyph:Hide()
            slot.shine:SetAlpha(0)
            slot.ring:SetAlpha(0.6)
            slot.socketBg:SetVertexColor(0.1, 0.1, 0.1, 0.9)
            slot.lockedText = "Empty"
            if slot.nameLabel then slot.nameLabel:SetText("|cFF888888Empty|r") end
        end
    end

    for i, slot in ipairs(glyphFrame.majorSlots) do
        ApplySlot(slot, current.major[i], "major")
    end

    for i, slot in ipairs(glyphFrame.minorSlots) do
        ApplySlot(slot, current.minor[i], "minor")
    end

    -- Mark sockets that differ from the active loadout's glyph set
    local activeName = self:GetActiveLoadoutName()
    local activeTemplate = activeName and self:GetTemplate(activeName)
    local diff = activeTemplate and self:GetGlyphDiff(activeTemplate, group)
    local diffByKey = {}
    if diff then
        for _, entry in ipairs(diff) do
            diffByKey[entry.kind .. entry.index] = entry
        end
    end

    local function MarkDiff(slot, kind, index)
        local entry = diffByKey[kind .. index]
        slot.expectedGlyph = entry
        if entry then
            slot.ring:SetVertexColor(1, 0.35, 0.3, 1)
            slot.ring:SetAlpha(1)
        elseif kind == "major" then
            slot.ring:SetVertexColor(1, 0.82, 0, 1)
        else
            slot.ring:SetVertexColor(0.5, 0.7, 1, 1)
        end
    end

    for i, slot in ipairs(glyphFrame.majorSlots) do
        MarkDiff(slot, "major", i)
    end
    for i, slot in ipairs(glyphFrame.minorSlots) do
        MarkDiff(slot, "minor", i)
    end

    if glyphFrame.loadoutDiffText then
        if not activeTemplate then
            glyphFrame.loadoutDiffText:SetText("|cff888888No active loadout for this spec|r")
        elseif not activeTemplate.glyphs then
            glyphFrame.loadoutDiffText:SetText("|cff888888Loadout '" .. activeName .. "' has no glyph set|r")
        elseif diff and #diff > 0 then
            glyphFrame.loadoutDiffText:SetText("|cffff5533" .. #diff .. " glyph(s) differ from '" .. activeName .. "'|r")
        else
            glyphFrame.loadoutDiffText:SetText("|cff44dd44Glyphs match '" .. activeName .. "'|r")
        end
    end

    if glyphFrame.applyGlyphsBtn then
        if diff and #diff > 0 and group == self:GetActiveSpec() then
            glyphFrame.applyGlyphsBtn:Enable()
        else
            glyphFrame.applyGlyphsBtn:Disable()
        end
    end

    local available = self:GetAvailableGlyphs()
    local lines = {}
    if #available.major > 0 then
        local names = {}
        for _, g in ipairs(available.major) do table.insert(names, g.name or "?") end
        table.insert(lines, "|cFFFFD100Major:|r " .. table.concat(names, ", "))
    end
    if #available.minor > 0 then
        local names = {}
        for _, g in ipairs(available.minor) do table.insert(names, g.name or "?") end
        table.insert(lines, "|cFF8888FFMinor:|r " .. table.concat(names, ", "))
    end
    glyphFrame.availText:SetText(#lines > 0 and table.concat(lines, "\n") or "|cFF666666None|r")
end

-- Prestige talents live in DC-Progression's window (DC-Welcome owned them before and
-- still points DCWelcome.PrestigeTalents at it); resolved at click time so addon load
-- order does not matter.
function TalentManager:OpenPrestigeTalents()
    local progression = rawget(_G, "DCProgression")
    local welcome = rawget(_G, "DCWelcome")
    local prestige = welcome and welcome.PrestigeTalents
    if progression and progression.Open then
        progression:Open("talents")
    elseif prestige and prestige.Open then
        prestige:Open(3)
    else
        DEFAULT_CHAT_FRAME:AddMessage("|cffffd200[DC-QoS]|r Prestige Talents need the DC-Progression addon.")
    end
end

function TalentManager:ToggleGlyphFrame()
    self:EnsureGlyphUI()
    local frame = self:CreateGlyphFrame()
    if frame:IsShown() then
        frame:Hide()
    else
        frame:Show()
        self:UpdateGlyphDisplay()
    end
end

-- ============================================================
-- Toggle & Initialize
-- ============================================================

function TalentManager:Toggle()
    self:Initialize()
    local frame = self:CreateMainFrame()
    if frame:IsShown() then
        frame:Hide()
    else
        frame:Show()
        self:AnchorToTalentFrame()
        self:LoadTemplates()
        self:PopulateTalentTrees()
        self:UpdateTalentDisplay()
    end
end

function TalentManager:Initialize()
    if isInitialized then return end
    
    self:LoadTemplates()
    
    local eventFrame = CreateFrame("Frame")
    eventFrame:RegisterEvent("CHARACTER_POINTS_CHANGED")
    eventFrame:RegisterEvent("ACTIVE_TALENT_GROUP_CHANGED")
    eventFrame:RegisterEvent("PLAYER_TALENT_UPDATE")
    eventFrame:RegisterEvent("GLYPH_ADDED")
    eventFrame:RegisterEvent("GLYPH_REMOVED")
    eventFrame:RegisterEvent("GLYPH_UPDATED")
    eventFrame:RegisterEvent("INSPECT_TALENT_READY")
    eventFrame:RegisterEvent("CHAT_MSG_ADDON")
    
    eventFrame:SetScript("OnEvent", function(self, event, ...)
        if event == "CHARACTER_POINTS_CHANGED" or event == "PLAYER_TALENT_UPDATE" then
            TalentManager:QueueContinueApply()
            TalentManager:UpdateTalentDisplay()
        elseif event == "ACTIVE_TALENT_GROUP_CHANGED" then
            stagedPoints = nil  -- staged points belong to the old spec
            TalentManager:UpdateTalentDisplay()
            TalentManager:PopulateTalentTrees()
        elseif event:find("GLYPH") then
            TalentManager:UpdateGlyphDisplay()
        elseif event == "INSPECT_TALENT_READY" then
            if addon.settings.talentManager.hookInspect then
                TalentManager:SaveInspection("target")
                TalentManager:UpdateInspectDropdown()
            end
        elseif event == "CHAT_MSG_ADDON" then
            TalentManager:OnAddonMessage(...)
        end
    end)
    
    if RegisterAddonMessagePrefix then
        RegisterAddonMessagePrefix(COMM_PREFIX)
    end
    
    isInitialized = true
end

-- ============================================================
-- Settings UI
-- ============================================================

function TalentManager.CreateSettings(parent)
    local settings = addon.settings.talentManager
    
    local title = parent:CreateFontString(nil, "ARTWORK", "GameFontNormalLarge")
    title:SetPoint("TOPLEFT", 16, -16)
    title:SetText("Talent Manager")
    
    local desc = parent:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    desc:SetPoint("TOPLEFT", title, "BOTTOMLEFT", 0, -8)
    desc:SetText("Save, load, and share talent builds. Inspect players to copy their builds.")
    desc:SetPoint("RIGHT", parent, "RIGHT", -16, 0)
    desc:SetJustifyH("LEFT")
    
    local yOffset = -70
    
    local openBtn = CreateFrame("Button", nil, parent, "UIPanelButtonTemplate")
    openBtn:SetPoint("TOPLEFT", 16, yOffset)
    openBtn:SetSize(180, 26)
    openBtn:SetText("Open Talent Manager")
    openBtn:SetScript("OnClick", function() TalentManager:Toggle() end)
    yOffset = yOffset - 35
    
    local function AddCheckbox(label, key)
        local cb = addon:CreateCheckbox(parent)
        cb:SetPoint("TOPLEFT", 16, yOffset)
        if cb.Text then
            cb.Text:SetText(label)
        end
        cb:SetChecked(settings[key])
        cb:SetScript("OnClick", function(self)
            addon:SetSetting("talentManager." .. key, self:GetChecked() and true or false)
        end)
        yOffset = yOffset - 26
        return cb
    end

    AddCheckbox("Enabled", "enabled")
    AddCheckbox("Replace Blizzard talent frame (Shift+N opens the original)", "replaceBlizzardFrame")
    AddCheckbox("Confirm before learning talents", "confirmLearning")
    AddCheckbox("Stage talent clicks (retail-style Apply Changes bar)", "stageChanges")
    AddCheckbox("Auto-backup build before applying a loadout", "autoBackup")
    AddCheckbox("Save inspected players' builds", "hookInspect")
    AddCheckbox("Lock frame position", "lockFrame")
    yOffset = yOffset - 9
    
    -- Scale slider
    local scaleLabel = parent:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    scaleLabel:SetPoint("TOPLEFT", 16, yOffset)
    scaleLabel:SetText("Scale: " .. string.format("%.1f", settings.frameScale or 1))
    
    local scaleSlider = CreateFrame("Slider", nil, parent, "OptionsSliderTemplate")
    scaleSlider:SetPoint("TOPLEFT", 16, yOffset - 18)
    scaleSlider:SetSize(180, 16)
    scaleSlider:SetMinMaxValues(0.6, 1.4)
    scaleSlider:SetValueStep(0.1)
    scaleSlider:SetValue(settings.frameScale or 1)
    local sliderName = scaleSlider:GetName()
    if sliderName then
        local scaleLow = _G[sliderName .. "Low"]
        local scaleHigh = _G[sliderName .. "High"]
        if scaleLow then scaleLow:SetText("0.6") end
        if scaleHigh then scaleHigh:SetText("1.4") end
    end
    scaleSlider:SetScript("OnValueChanged", function(self, value)
        settings.frameScale = value
        scaleLabel:SetText("Scale: " .. string.format("%.1f", value))
        if mainFrame then mainFrame:SetScale(value) end
    end)
    yOffset = yOffset - 50
    
    -- Template list
    local listLabel = parent:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    listLabel:SetPoint("TOPLEFT", 16, yOffset)
    listLabel:SetText("Saved Loadouts:")
    yOffset = yOffset - 18

    local listText = parent:CreateFontString(nil, "ARTWORK", "GameFontHighlight")
    listText:SetPoint("TOPLEFT", 16, yOffset)
    listText:SetWidth(380)
    listText:SetJustifyH("LEFT")

    local function UpdateList()
        local list = TalentManager:GetTemplateList()
        if #list == 0 then
            listText:SetText("None saved yet")
        else
            local activeName = TalentManager:GetActiveLoadoutName()
            local lines = {}
            for _, t in ipairs(list) do
                local line = "• " .. t.name .. " (" .. (t.summary or "?") .. ")"
                if t.name == activeName then
                    line = line .. " |cffffd200[active]|r"
                end
                table.insert(lines, line)
            end
            listText:SetText(table.concat(lines, "\n"))
        end
    end
    
    parent:SetScript("OnShow", function()
        TalentManager:Initialize()
        UpdateList()
    end)
    
    return parent
end

-- ============================================================
-- Slash Commands
-- ============================================================

function TalentManager:RegisterSlashCommand()
    if addon.RegisterSubCommand then
        addon:RegisterSubCommand("talents", function(args)
            if args == "inspect" then
                self:SaveInspection("target")
            else
                self:Toggle()
            end
        end, "Open Talent Manager")
        addon:RegisterSubCommand("talent", function() self:Toggle() end)
    end
end

-- ============================================================
-- Module Registration
-- ============================================================

addon:RegisterModule("TalentManager", TalentManager)
TalentManager:RegisterSlashCommand()

-- ============================================================
-- Blizzard Talent Frame Replacement
-- ============================================================
-- The N key (TOGGLETALENTS binding) and the micro menu both route
-- through the global ToggleTalentFrame. Redirect it to the DC
-- manager; hold Shift (or disable the setting) for the original.
local blizzardToggleTalentFrame = ToggleTalentFrame
function ToggleTalentFrame(...)
    local settings = addon.settings and addon.settings.talentManager
    if settings and settings.enabled and settings.replaceBlizzardFrame and not IsShiftKeyDown() then
        TalentManager:Toggle()
        return
    end
    if blizzardToggleTalentFrame then
        return blizzardToggleTalentFrame(...)
    end
end

-- Always opens the original Blizzard frame (used by the Glyphs window
-- and as the Shift-modified fallback)
function TalentManager:OpenBlizzardTalentUI(tab)
    local loader = UIParentLoadAddOn or LoadAddOn
    if loader then
        pcall(loader, "Blizzard_TalentUI")
        pcall(loader, "Blizzard_GlyphUI")
    end
    if blizzardToggleTalentFrame then
        blizzardToggleTalentFrame()
    elseif PlayerTalentFrame and ShowUIPanel then
        ShowUIPanel(PlayerTalentFrame)
    end
    if tab == 3 then
        if PlayerTalentFrameTab3 and PlayerTalentFrameTab3.Click then
            PlayerTalentFrameTab3:Click()
        elseif PlayerTalentFrame_OnTabClicked then
            pcall(PlayerTalentFrame_OnTabClicked, PlayerTalentFrame, 3)
        end
    end
end

-- The bottom micro menu's Talents button: skinned/custom UIs can
-- capture the original ToggleTalentFrame as an upvalue at FrameXML
-- load, which bypasses the wrapped global above. Re-assert our OnClick
-- on the button itself (idempotent; re-applied on a delay in case the
-- skin re-hooks it after login).
local function HookTalentMicroButton()
    local btn = _G.TalentMicroButton
    if not btn or not btn.SetScript then return end
    btn:SetScript("OnClick", function()
        pcall(PlaySound, "igCharacterInfoTab")
        ToggleTalentFrame()  -- wrapped global: DC manager, Shift = original
    end)
end

-- Hook Blizzard talent frame
local hookFrame = CreateFrame("Frame")
hookFrame:RegisterEvent("ADDON_LOADED")
hookFrame:RegisterEvent("PLAYER_ENTERING_WORLD")
hookFrame:SetScript("OnEvent", function(self, event, addonName)
    if event == "PLAYER_ENTERING_WORLD" then
        HookTalentMicroButton()
        if addon.DelayedCall then
            addon:DelayedCall(3, HookTalentMicroButton)
            addon:DelayedCall(10, HookTalentMicroButton)
        end
        return
    end
    if addonName == "Blizzard_TalentUI" and PlayerTalentFrame then
        if _G.DCQoS_TalentFrameButton then return end

        local dcBtn = CreateFrame("Button", "DCQoS_TalentFrameButton", PlayerTalentFrame)
        dcBtn:SetSize(36, 36)
        dcBtn:EnableMouse(true)
        dcBtn:SetFrameStrata("HIGH")
        if PlayerTalentFrame.GetFrameLevel then
            dcBtn:SetFrameLevel((PlayerTalentFrame:GetFrameLevel() or 0) + 25)
        end

        -- Background slot
        local slotBg = dcBtn:CreateTexture(nil, "BACKGROUND")
        slotBg:SetSize(50, 50)
        slotBg:SetPoint("CENTER")
        slotBg:SetTexture("Interface\\Buttons\\UI-Quickslot2")
        dcBtn.slotBg = slotBg
        
        -- DC-QoS Icon - use the addon's actual icon
        local icon = dcBtn:CreateTexture(nil, "ARTWORK")
        icon:SetSize(32, 32)
        icon:SetPoint("CENTER")
        icon:SetTexture(DCQOS_ICON)
        icon:SetTexCoord(0.08, 0.92, 0.08, 0.92)
        icon:SetVertexColor(1, 1, 1)  -- Ensure full color
        dcBtn.icon = icon

        -- Border glow
        local border = dcBtn:CreateTexture(nil, "OVERLAY")
        border:SetSize(52, 52)
        border:SetPoint("CENTER")
        border:SetTexture("Interface\\Buttons\\UI-ActionButton-Border")
        border:SetBlendMode("ADD")
        border:SetVertexColor(0.3, 0.7, 1.0)  -- Blue tint for DC-QoS
        dcBtn.border = border

        local highlight = dcBtn:CreateTexture(nil, "HIGHLIGHT")
        highlight:SetAllPoints()
        highlight:SetTexture("Interface\\Buttons\\ButtonHilight-Square")
        highlight:SetBlendMode("ADD")

        dcBtn:SetScript("OnClick", function() TalentManager:Toggle() end)
        dcBtn:SetScript("OnEnter", function(self)
            GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
            GameTooltip:SetText("DC-QoS Talent Manager")
            GameTooltip:Show()
        end)
        dcBtn:SetScript("OnLeave", GameTooltip_Hide)

        TalentManager:PositionTalentFrameButton(dcBtn)
        dcBtn:Show()

        local prestigeBtn = CreateFrame("Button", "DCQoS_PrestigeTalentButton", PlayerTalentFrame)
        prestigeBtn:SetSize(36, 36)
        prestigeBtn:SetFrameStrata("HIGH")
        prestigeBtn:SetFrameLevel(dcBtn:GetFrameLevel())
        prestigeBtn:SetPoint("TOP", dcBtn, "BOTTOM", 0, -14)

        local prestigeSlot = prestigeBtn:CreateTexture(nil, "BACKGROUND")
        prestigeSlot:SetSize(50, 50)
        prestigeSlot:SetPoint("CENTER")
        prestigeSlot:SetTexture("Interface\\Buttons\\UI-Quickslot2")

        local prestigeIcon = prestigeBtn:CreateTexture(nil, "ARTWORK")
        prestigeIcon:SetSize(32, 32)
        prestigeIcon:SetPoint("CENTER")
        prestigeIcon:SetTexture("Interface\\Icons\\Achievement_Level_80")
        prestigeIcon:SetTexCoord(0.08, 0.92, 0.08, 0.92)

        local prestigeBorder = prestigeBtn:CreateTexture(nil, "OVERLAY")
        prestigeBorder:SetSize(52, 52)
        prestigeBorder:SetPoint("CENTER")
        prestigeBorder:SetTexture("Interface\\Buttons\\UI-ActionButton-Border")
        prestigeBorder:SetBlendMode("ADD")
        prestigeBorder:SetVertexColor(1.0, 0.82, 0.0)  -- gold for prestige

        local prestigeHighlight = prestigeBtn:CreateTexture(nil, "HIGHLIGHT")
        prestigeHighlight:SetAllPoints()
        prestigeHighlight:SetTexture("Interface\\Buttons\\ButtonHilight-Square")
        prestigeHighlight:SetBlendMode("ADD")

        prestigeBtn:SetScript("OnClick", function() TalentManager:OpenPrestigeTalents() end)
        prestigeBtn:SetScript("OnEnter", function(self)
            GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
            GameTooltip:SetText("Prestige Talents")
            GameTooltip:Show()
        end)
        prestigeBtn:SetScript("OnLeave", GameTooltip_Hide)
        prestigeBtn:Show()
        if PlayerTalentFrame.HookScript then
            PlayerTalentFrame:HookScript("OnShow", function()
                TalentManager:PositionTalentFrameButton(dcBtn)
            end)
        end
        if addon.DelayedCall then
            addon:DelayedCall(0.5, function()
                TalentManager:PositionTalentFrameButton(dcBtn)
            end)
        end
    end
end)
