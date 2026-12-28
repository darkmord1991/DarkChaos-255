--[[
    DC-CharacterFrame / Pet.lua
    ===========================
    Sidebar pane 5: the pet that is out, of any class. While the pane is open, the pet stands in the place of the
    character on the left side, as in WoW Forever. The bottom tab "Pets" leads here as well (Core.lua).

    What the pet is (temperament, quirks, size, favorite food, bond, trophies) comes from the server
    (AddonExtension/dc_addon_pets.cpp), most of it as spell ids; names, icons and texts are those of the spells. The
    numbers below are the client's own.
]]

local DCCF = DCCharacterFrame

local Page = { traits = {} }
DCCF.PetPage = Page

local CLASS_ICONS = {
    HUNTER = "Ability_Hunter_BeastCall",
    WARLOCK = "Spell_Shadow_SummonImp",
    DEATHKNIGHT = "Spell_Shadow_AnimateDead",
    MAGE = "Spell_Frost_SummonWaterElemental_2",
}

-- The bonus of a meal, of the favorite food (tools/pets/gen_pet_feeding.py) and of a dish (gen_pet_dishes.py)
local FIRST_FED, LAST_FED = 970161, 970166
local FIRST_FAVOURITE, LAST_FAVOURITE = 970171, 970176
local FIRST_DISH, LAST_DISH = 970221, 970240
local FEED_PET = 6991

-- tools/pets/gen_pet_abilities.py: the ability of its kind, and the first signature of a rare beast
local ABILITY_LEVEL = 100
local FIRST_SIGNATURE = 970451
local ROLES = { Ferocity = "Damage", Tenacity = "Tank", Cunning = "Support" }

-- tools/pets/gen_pet_bond.py
local GLOW = 970201
local MAX_BOND = 10
local NAME_WIDTH = 270

local TONIC_ITEM = 910000
local TONIC_NAME = "Temperament Tonic"      -- until the client has seen the item

local CONTENT_W = 191
local TRAIT_H = 34
local REFRESH_SECONDS = 0.5
local ASK_AGAIN_SECONDS = 5                 -- no answer: the server does not know this, or was busy
local ANSWER_TIMEOUT = 2
local ASK_BOND_SECONDS = 15                 -- it grows while the page is open

-- DCPets::RerollAnswer (DC/Pets/dc_pet_identity.h), DCPets::BondAnswer (DC/Pets/dc_pet_bond.h)
local ANSWERS = {
    [30] = "You have no pet with you.",
    [31] = "Your pet is dead.",
    [32] = "Not in combat.",
    [33] = "This pet has no temperament.",
    [34] = "You have no " .. TONIC_NAME .. ".",
    [35] = "Not in an arena.",
    [36] = "Your bond is not strong enough yet.",
    [37] = "That name cannot be used.",
}

local protocol, opcodes, class, tabIndex

-- ---------------------------------------------------------------------------
-- Data
-- ---------------------------------------------------------------------------

-- { guid, n, q1, q2, s, b, f, c, a, w, v, own = { p, lo, hi, k, bk, d, m, t, o, at, glow, name } }. The answers to
-- the tooltips of other pets come by here as well.
function Page:OnTraits(data)
    if type(data) ~= "table" or not data.guid or data.guid ~= UnitGUID("pet") then
        return
    end
    self.traits = {
        guid = data.guid, nature = tonumber(data.n) or 0, quirk1 = tonumber(data.q1) or 0,
        quirk2 = tonumber(data.q2) or 0, size = tonumber(data.s) or 100,
        food = tonumber(data.f) or 0, companion = tonumber(data.c) or 0, bond = tonumber(data.b) or 0,
        ability = tonumber(data.a) or 0, beast = tonumber(data.w) or 0, variant = tonumber(data.v) or 0,
        abilityDamage = DCCF.ReadDamage(data.ad),
    }
    -- A server without a bond, or with it turned off, sends no "own"
    if type(data.own) == "table" then
        local own = {}
        for _, key in ipairs({ "p", "lo", "hi", "k", "bk", "d", "m", "t", "o", "at", "glow" }) do
            own[key] = tonumber(data.own[key]) or 0
        end
        own.canName = data.own.name and data.own.name ~= 0 or false
        self.traits.own = own
    end
    self.isStale = false
    self:Refresh()

    -- The answer to a click, or new numbers, while the mouse is still there
    for _, owner in ipairs(self.side and { self.side.glow, self.side.bond } or {}) do
        if owner:IsShown() and GameTooltip:IsOwned(owner) then
            owner:GetScript("OnEnter")(owner)
        end
    end
end

-- { op, id, code, cd }
function Page:OnResult(data)
    local op = type(data) == "table" and tonumber(data.op)
    if not op or op ~= opcodes.CMSG_REROLL and op ~= opcodes.CMSG_SET_NAME and op ~= opcodes.CMSG_SET_GLOW then
        return
    end
    local code = tonumber(data.code) or 0
    if op == opcodes.CMSG_REROLL then
        self.waitingSince = nil
    end
    if code ~= 0 then
        UIErrorsFrame:AddMessage(ANSWERS[code] or "That did not work.", 1, 0.1, 0.1, 1)
    elseif op == opcodes.CMSG_REROLL then
        PlaySound("igQuestListComplete")
    end
    self:Refresh()
end

-- A pet can drink the tonic from the bags as well, and one that has just come may get its traits a moment later
function Page:Ask()
    local guid, tonics = UnitGUID("pet"), GetItemCount(TONIC_ITEM) or 0
    if tonics < (self.tonics or 0) then
        self.isStale, self.askedGuid = true, nil
    end
    self.tonics = tonics
    local isOld = self.traits.own and GetTime() - (self.askedAt or 0) >= ASK_BOND_SECONDS
    if not protocol or not guid or self:GetTraits() and not self.isStale and not isOld then
        return
    end
    if self.askedGuid == guid and GetTime() - self.askedAt < ASK_AGAIN_SECONDS then
        return
    end
    self.askedGuid, self.askedAt = guid, GetTime()
    protocol:Request(protocol.Module.PETS, opcodes.CMSG_GET_TRAITS, { guid = guid })
end

-- The traits of the pet that is out now, or nil
function Page:GetTraits()
    local traits = self.traits
    return traits.guid and traits.guid == UnitGUID("pet") and traits.nature ~= 0 and traits or nil
end

function Page:WhyNoTonic()
    if self.waitingSince and GetTime() - self.waitingSince < ANSWER_TIMEOUT then
        return "Wait a moment."
    elseif not self:GetTraits() then
        return ANSWERS[33]
    elseif UnitIsDead("pet") then
        return ANSWERS[31]
    elseif UnitAffectingCombat("player") or UnitAffectingCombat("pet") then
        return ANSWERS[32]
    elseif (GetItemCount(TONIC_ITEM) or 0) == 0 then
        return ANSWERS[34]
    end
end

StaticPopupDialogs["DCCF_PET_TONIC"] = {
    text = "Give %s a " .. TONIC_NAME .. "?\n\nIt gets a new temperament and new quirks. The old ones are lost.",
    button1 = YES,
    button2 = NO,
    OnAccept = function(_, guid)
        if guid == UnitGUID("pet") and not Page:WhyNoTonic() then
            Page.waitingSince = GetTime()
            protocol:Request(protocol.Module.PETS, opcodes.CMSG_REROLL, {})
            Page:Refresh()
        end
    end,
    timeout = 0,
    whileDead = 1,
    hideOnEscape = 1,
}

-- Bond and trophies of the pet that is out now, or nil
function Page:GetBond()
    local traits = self.traits
    return traits.guid and traits.guid == UnitGUID("pet") and traits.own or nil
end

function Page:SetName(name)
    name = strtrim(name or "")
    if name ~= "" and name ~= UnitName("pet") and self:GetBond() then
        protocol:Request(protocol.Module.PETS, opcodes.CMSG_SET_NAME, { name = name })
    end
end

StaticPopupDialogs["DCCF_PET_NAME"] = {
    text = "What is %s to be called?",
    button1 = ACCEPT,
    button2 = CANCEL,
    hasEditBox = 1,
    maxLetters = 12,
    OnShow = function(self)
        self.editBox:SetText(UnitName("pet") or "")
        self.editBox:HighlightText()
        self.editBox:SetFocus()
    end,
    OnAccept = function(self, guid)
        if guid == UnitGUID("pet") then
            Page:SetName(self.editBox:GetText())
        end
    end,
    EditBoxOnEnterPressed = function(self)
        local dialog = self:GetParent()
        if dialog.data == UnitGUID("pet") then
            Page:SetName(self:GetText())
        end
        dialog:Hide()
    end,
    EditBoxOnEscapePressed = function(self)
        self:GetParent():Hide()
    end,
    timeout = 0,
    whileDead = 1,
    hideOnEscape = 1,
}

-- ---------------------------------------------------------------------------
-- Left side
-- ---------------------------------------------------------------------------

local function CreateButton(parent, name, text, width, onClick)
    local button = CreateFrame("Button", name, parent, "UIPanelButtonTemplate")
    button:SetWidth(width)
    button:SetHeight(22)
    button:SetText(text)
    button:SetScript("OnClick", onClick)
    return button
end

local function CreateIcon(parent, name, onEnter)
    local icon = CreateFrame("Button", name, parent)
    icon:SetWidth(32)
    icon:SetHeight(32)
    icon:Hide()
    icon.texture = icon:CreateTexture(nil, "ARTWORK")
    icon.texture:SetAllPoints(icon)
    icon.time = icon:CreateFontString(nil, "OVERLAY", "NumberFontNormalSmall")
    icon.time:SetPoint("BOTTOMRIGHT", -1, 2)
    icon:SetScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
        onEnter(self)
        GameTooltip:Show()
    end)
    icon:SetScript("OnLeave", function()
        GameTooltip:Hide()
    end)
    return icon
end

-- Number, icon and seconds left of the bonus the pet has from its food, or nil
local function GetFedBonus()
    for i = 1, 40 do
        local name, _, icon, _, _, _, expires, _, _, _, spell = UnitBuff("pet", i)
        if not name then
            return
        elseif spell and (spell >= FIRST_FED and spell <= LAST_FED or
            spell >= FIRST_FAVOURITE and spell <= LAST_FAVOURITE or spell >= FIRST_DISH and spell <= LAST_DISH) then
            return i, icon, math.max(0, (expires or 0) - GetTime())
        end
    end
end

local function ShowFoodTooltip()
    local fed, traits = GetFedBonus(), Page:GetTraits()
    if fed then
        GameTooltip:SetUnitBuff("pet", fed)
    else
        GameTooltip:SetText("Not fed", 1, 1, 1)
        GameTooltip:AddLine("Feed your pet to give it a bonus for an hour. Each kind of food gives another one.",
            1, 0.82, 0, true)
        GameTooltip:AddLine("Po Fullbasket in Thunderpaw Refuge also sells special dishes, which every pet eats.",
            1, 0.82, 0, true)
    end
    GameTooltip:AddLine("Only one food effect can be active at a time. A new meal takes the place of the last one.",
        1, 1, 1, true)
    if traits and DCCF.DescribeFood(traits.food) then
        GameTooltip:AddDoubleLine("Favorite food:", DCCF.DescribeFood(traits.food), 1, 0.82, 0, 0.1, 1, 0.1)
    end
    local diet = { GetPetFoodTypes() }
    if #diet > 0 then
        GameTooltip:AddDoubleLine("Eats:", table.concat(diet, ", "), 1, 0.82, 0, 1, 1, 1)
    end
end

local function ShowGlowTooltip()
    local bond = Page:GetBond()
    local off = bond and bond.glow == 1
    GameTooltip:SetText(GetSpellInfo(GLOW) or "Glow", 1, 1, 1)
    GameTooltip:AddLine(off and "Sparks can circle your pet, for all to see." or "Sparks circle your pet, for all to see.",
        1, 0.82, 0, true)
    GameTooltip:AddLine(off and "Click to turn it on." or "Click to turn it off.", 0.1, 1, 0.1)
end

-- What a bond level brings (DCPets::BondReward, DC/Pets/dc_pet_bond.h)
local function GetReward(level)
    if level == 2 or level == 8 then
        return level == 2 and "a title" or "another title"
    elseif level == 3 then
        return "a second quirk"
    elseif level == 5 then
        return class == "HUNTER" and "a " .. TONIC_NAME or "a name of your choice"
    elseif level == 7 then
        return "sparks around your pet"
    elseif level == 10 and class == "HUNTER" then
        return "one more talent point"
    end
end

local function DescribeSeconds(seconds)
    if seconds >= 86400 then
        return string.format("%d d %d h", seconds / 86400, seconds % 86400 / 3600)
    elseif seconds >= 3600 then
        return string.format("%d h %d min", seconds / 3600, seconds % 3600 / 60)
    end
    return string.format("%d min", seconds / 60)
end

-- By DarkChaos::PetOrigin (DC/PetIdentity.h). A pet from before this system has no day.
local ORIGINS = { "Tamed:", "With you since:", "First summoned:" }

local function ShowBondTooltip()
    local bond, traits = Page:GetBond(), Page.traits
    if not bond then
        return
    end
    GameTooltip:SetText(string.format("Bond level %d of %d", traits.bond, MAX_BOND), 1, 1, 1)
    GameTooltip:AddLine(class == "HUNTER" and
        "It grows with what you kill together and with meals. Easy prey does not count." or
        "It grows with what you kill together. Easy prey does not count.", 1, 0.82, 0, true)
    for level = traits.bond + 1, MAX_BOND do
        if GetReward(level) then
            GameTooltip:AddLine(string.format("At level %d: %s", level, GetReward(level)), 0.1, 1, 0.1, true)
            break
        end
    end
    GameTooltip:AddLine(" ")
    local function AddTrophy(label, text)
        GameTooltip:AddDoubleLine(label, text, 1, 0.82, 0, 1, 1, 1)
    end
    AddTrophy("Kills:", bond.k)
    AddTrophy("Bosses:", bond.bk)
    if class == "HUNTER" then
        AddTrophy("Meals:", bond.m)
    end
    AddTrophy("Deaths:", bond.d)
    AddTrophy("Time together:", DescribeSeconds(bond.t))
    if ORIGINS[bond.o] and bond.at > 0 then
        AddTrophy(ORIGINS[bond.o], date("%d %b %Y", bond.at))
    end
end

-- The tooltip of the pet's own spellbook where it has the spell: that one knows the pet's level, a link does not
local function SetPetSpell(spell, damage)
    for slot = 1, HasPetSpells() or 0 do
        if (GetSpellLink(slot, BOOKTYPE_PET) or ""):find("spell:" .. spell .. "|", 1, true) then
            GameTooltip:SetSpell(slot, BOOKTYPE_PET)
            return
        end
    end
    DCCF.SetPetSpellTooltip(spell, damage)
end

local function ShowAbilityTooltip(self)
    local traits = Page:GetTraits()
    SetPetSpell(self.spell, traits and traits.abilityDamage)
    if (UnitLevel("pet") or 0) < ABILITY_LEVEL then
        GameTooltip:AddLine(string.format("Your pet learns this at level %d.", ABILITY_LEVEL), 1, 0.1, 0.1, true)
    end
end

local function ShowBeastTooltip(self)
    SetPetSpell(self.spell)
    GameTooltip:AddLine(self.spell >= FIRST_SIGNATURE and "Only this rare beast knows it." or
        "Your pet knows this from the wild.", 0.1, 1, 0.1, true)
end

local function CreateBar(parent, name, red, green, blue)
    local bar = CreateFrame("StatusBar", name, parent)
    bar:SetWidth(240)
    bar:SetHeight(12)
    bar:SetStatusBarTexture("Interface\\TargetingFrame\\UI-StatusBar")
    bar:SetStatusBarColor(red, green, blue)
    local back = bar:CreateTexture(nil, "BACKGROUND")
    back:SetTexture(0, 0, 0, 0.6)
    back:SetAllPoints(bar)
    bar.text = bar:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    bar.text:SetPoint("CENTER")
    return bar
end

local function BuildLeftSide()
    local side = CreateFrame("Frame", "DCCFPetSide", PaperDollFrame)
    side:Hide()
    side:SetAllPoints(DCCF.inset)
    -- Above the equipment slots and the outfit list, and it takes their clicks
    side:SetFrameLevel(PaperDollFrame:GetFrameLevel() + 20)
    side:EnableMouse(true)
    DCCF.AddMarble(side)
    DCCF.AddInsetBorder(side, "BORDER")

    local model = CreateFrame("PlayerModel", "DCCFPetModel", side)
    model:SetPoint("TOPLEFT", 6, -6)
    model:SetPoint("BOTTOMRIGHT", -6, 116)
    model:EnableMouse(true)
    DCCF.EnableModelDrag(model)
    side.model = model
    local shade = side:CreateTexture(nil, "ARTWORK")
    shade:SetTexture(0, 0, 0, 0.45)
    shade:SetAllPoints(model)

    side.food = CreateIcon(side, "DCCFPetFood", ShowFoodTooltip)
    side.food:SetPoint("TOPLEFT", model, "TOPLEFT", 6, -6)
    side.food:SetFrameLevel(model:GetFrameLevel() + 2)
    side.companion = CreateIcon(side, "DCCFPetCompanion", function(self)
        GameTooltip:SetHyperlink("spell:" .. self.spell)
    end)
    side.companion:SetPoint("TOP", side.food, "BOTTOM", 0, -4)
    side.companion:SetFrameLevel(model:GetFrameLevel() + 2)

    side.glow = CreateIcon(side, "DCCFPetGlow", ShowGlowTooltip)
    side.glow:SetFrameLevel(model:GetFrameLevel() + 2)
    side.glow:SetScript("OnClick", function()
        local bond = Page:GetBond()
        if bond then
            protocol:Request(protocol.Module.PETS, opcodes.CMSG_SET_GLOW, { on = bond.glow == 1 })
        end
    end)

    side.ability = CreateIcon(side, "DCCFPetAbility", ShowAbilityTooltip)
    side.ability:SetPoint("TOPRIGHT", model, "TOPRIGHT", -6, -6)
    side.ability:SetFrameLevel(model:GetFrameLevel() + 2)
    side.beast = CreateIcon(side, "DCCFPetBeastSpell", ShowBeastTooltip)
    side.beast:SetFrameLevel(model:GetFrameLevel() + 2)

    side.name = side:CreateFontString(nil, "OVERLAY", "GameFontNormalLarge")
    side.name:SetPoint("TOP", model, "BOTTOM", 0, -6)
    side.name:SetWidth(NAME_WIDTH)
    side.name:SetHeight(16)
    side.rename = CreateFrame("Button", "DCCFPetRename", side)
    side.rename:SetWidth(16)
    side.rename:SetHeight(16)
    side.rename:SetPoint("LEFT", side.name, "RIGHT", 2, 0)
    side.rename:SetNormalTexture("Interface\\Buttons\\UI-GuildButton-PublicNote-Up")
    side.rename:SetHighlightTexture("Interface\\Buttons\\UI-GuildButton-PublicNote-Up", "ADD")
    side.rename:SetScript("OnClick", function()
        StaticPopup_Show("DCCF_PET_NAME", UnitName("pet"), nil, UnitGUID("pet"))
    end)
    side.rename:SetScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
        GameTooltip:SetText("Give it another name")
        GameTooltip:Show()
    end)
    side.rename:SetScript("OnLeave", function()
        GameTooltip:Hide()
    end)
    side.rename:Hide()
    side.kind = side:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    side.kind:SetPoint("TOP", side.name, "BOTTOM", 0, -3)

    side.experience = CreateBar(side, "DCCFPetExperience", 0.6, 0, 0.6)
    side.experience:SetPoint("TOP", side.kind, "BOTTOM", 0, -6)
    side.bond = CreateBar(side, "DCCFPetBond", 0.75, 0.45, 0.1)
    side.bond:EnableMouse(true)
    side.bond:SetScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
        ShowBondTooltip()
        GameTooltip:Show()
    end)
    side.bond:SetScript("OnLeave", function()
        GameTooltip:Hide()
    end)
    side.bond:Hide()

    -- The three tabs of the stock pet window, in the place of the character's level and guild
    side.tabs = {}
    for i, text in ipairs({ PET or "Pet", COMPANIONS or "Companions", MOUNTS or "Mounts" }) do
        local tab = CreateFrame("Button", "DCCFPetTab" .. i, side, "TabButtonTemplate")
        tab:SetText(text)
        PanelTemplates_TabResize(tab, 8)
        if i == 1 then PanelTemplates_SelectTab(tab) else PanelTemplates_DeselectTab(tab) end
        tab:SetScript("OnClick", function()
            PlaySound("igMainMenuOptionCheckBoxOn")
            DCCF:ShowCompanions(i)
        end)
        side.tabs[i] = tab
    end
    side.tabs[1]:SetPoint("BOTTOMLEFT", side, "TOPLEFT", 66, -1)

    -- Only beasts have talents and a stable
    if class == "HUNTER" then
        side.stable = CreateButton(side, "DCCFPetStable", "Stable", 110, function()
            DCCF.Stable:Toggle()
        end)
        side.stable:SetPoint("BOTTOMLEFT", 46, 8)
        side.talents = CreateButton(side, "DCCFPetTalents", "Pet Talents", 110, function()
            if SlashCmdList.DCTALENTS then
                SlashCmdList.DCTALENTS("pet")
            else
                ToggleTalentFrame()
            end
        end)
        side.talents:SetPoint("BOTTOMRIGHT", -46, 8)
    end

    side:SetScript("OnUpdate", function(self, elapsed)
        self.sinceRefresh = (self.sinceRefresh or 0) + elapsed
        if self.sinceRefresh >= REFRESH_SECONDS then
            self.sinceRefresh = 0
            Page:Refresh()
        end
    end)
    return side
end

local function ShowSpellIcon(icon, spell)
    if not spell or spell == 0 then
        icon:Hide()
        return
    end
    icon.spell = spell
    icon.texture:SetTexture(select(3, GetSpellInfo(spell)) or "Interface\\Icons\\INV_Misc_QuestionMark")
    icon:Show()
end

-- Left: what the pet has from its food, what the hunter has from the pet, and the glow of the bond. Right: the ability
-- of its kind and what it knows from the wild. A server without them says nothing.
function Page:RefreshIcons()
    local food, companion = self.side.food, self.side.companion
    -- Not GetTraits: a server without temperaments can still have these two
    local traits = self.traits.guid and self.traits.guid == UnitGUID("pet") and self.traits
    local fed, icon, seconds = GetFedBonus()
    if fed or traits and traits.food ~= 0 then
        food.texture:SetTexture(icon or select(3, GetSpellInfo(FEED_PET)))
        food.texture:SetDesaturated(not fed)
        food.time:SetText(fed and string.format("%dm", math.ceil(seconds / 60)) or "")
        food:Show()
    else
        food:Hide()
    end
    ShowSpellIcon(companion, traits and traits.companion)
    ShowSpellIcon(self.side.ability, traits and traits.ability)
    ShowSpellIcon(self.side.beast, traits and traits.beast)
    self.side.ability.texture:SetDesaturated((UnitLevel("pet") or 0) < ABILITY_LEVEL)
    self.side.beast:ClearAllPoints()
    if self.side.ability:IsShown() then
        self.side.beast:SetPoint("TOP", self.side.ability, "BOTTOM", 0, -4)
    else
        self.side.beast:SetPoint("TOPRIGHT", self.side.ability, "TOPRIGHT")
    end

    local bond, glow = self:GetBond(), self.side.glow
    if bond and bond.glow ~= 0 then
        glow.texture:SetTexture(select(3, GetSpellInfo(GLOW)) or "Interface\\Icons\\INV_Misc_QuestionMark")
        glow.texture:SetDesaturated(bond.glow == 1)
        glow:ClearAllPoints()
        if companion:IsShown() then
            glow:SetPoint("TOP", companion, "BOTTOM", 0, -4)
        elseif food:IsShown() then
            glow:SetPoint("TOP", food, "BOTTOM", 0, -4)
        else
            glow:SetPoint("TOPLEFT", food, "TOPLEFT")
        end
        glow:Show()
    else
        glow:Hide()
    end
end

-- As on the stock page: a tab only for what the player has, and none where there is nothing to choose
function Page:RefreshTabs()
    local tabs = self.side.tabs
    local hasTab = { true, GetNumCompanions("CRITTER") > 0, GetNumCompanions("MOUNT") > 0 }
    hasTab[1] = hasTab[2] or hasTab[3]
    local last
    for i, tab in ipairs(tabs) do
        if hasTab[i] then
            if last then
                tab:ClearAllPoints()
                tab:SetPoint("LEFT", last, "RIGHT", 0, 0)
            end
            last = tab
            tab:Show()
        else
            tab:Hide()
        end
    end
    self:SetHeaderShown(not hasTab[1])
end

function Page:SetHeaderShown(isShown)
    CharacterLevelText:SetAlpha(isShown and 1 or 0)
    CharacterGuildText:SetAlpha(isShown and 1 or 0)
end

function Page:RefreshBond()
    local side, traits, bond = self.side, self.traits, self:GetBond()
    local name = UnitName("pet") or ""
    DCCF.SetFittingText(side.name, bond and DCCF.GetPetTitle(name, traits.nature, traits.bond) or name, NAME_WIDTH)
    if not bond then
        side.bond:Hide()
        side.rename:Hide()
        return
    end
    if bond.canName then side.rename:Show() else side.rename:Hide() end

    -- Without the experience bar it stands in its place
    side.bond:SetPoint("TOP", side.experience:IsShown() and side.experience or side.kind, "BOTTOM", 0,
        side.experience:IsShown() and -4 or -6)
    if traits.bond < MAX_BOND and bond.hi > bond.lo then
        side.bond:SetMinMaxValues(bond.lo, bond.hi)
        side.bond:SetValue(bond.p)
        side.bond.text:SetText(string.format("Bond %d: %d / %d", traits.bond, bond.p, bond.hi))
    else
        side.bond:SetMinMaxValues(0, 1)
        side.bond:SetValue(1)
        side.bond.text:SetText("Bond " .. traits.bond)
    end
    side.bond:Show()
end

function Page:RefreshLeftSide()
    local side = self.side
    local guid = UnitGUID("pet")
    if side.model.shownGuid ~= guid then
        side.model.shownGuid = guid
        side.model:ClearModel()
        side.model.rotation, side.model.dccfZoom = 0, 0
        side.model:SetUnit("pet")
        side.model:SetPosition(0, 0, 0)
        side.model:SetRotation(0)
    end

    local tree = GetPetTalentTree()
    -- "Level 80 Alpha Wolf"
    local traits = self:GetTraits()
    local variant = traits and DCCF.GetPetVariantName(traits.variant)
    side.kind:SetText(string.format("Level %d %s%s", UnitLevel("pet") or 0, variant and variant .. " " or "",
        UnitCreatureFamily("pet") or "") ..
        (tree and " (" .. tree .. (ROLES[tree] and ", " .. ROLES[tree] or "") .. ")" or ""))

    local experience, needed = GetPetExperience()
    if (needed or 0) > 0 and (UnitLevel("pet") or 0) < (UnitLevel("player") or 0) then
        side.experience:SetMinMaxValues(0, needed)
        side.experience:SetValue(experience)
        side.experience.text:SetText(string.format("%s %d / %d", XP or "XP", experience, needed))
        side.experience:Show()
    else
        side.experience:Hide()
    end
    self:RefreshBond()
    self:RefreshIcons()
    self:RefreshTabs()
end

-- ---------------------------------------------------------------------------
-- Right side
-- ---------------------------------------------------------------------------

local function CreateTraitRow(parent, name)
    local row = CreateFrame("Button", name, parent)
    row:SetWidth(CONTENT_W)
    row:SetHeight(TRAIT_H)
    row.icon = row:CreateTexture(nil, "ARTWORK")
    row.icon:SetWidth(28)
    row.icon:SetHeight(28)
    row.icon:SetPoint("LEFT", 8, 0)
    row.name = row:CreateFontString(nil, "OVERLAY", "GameFontHighlight")
    row.name:SetPoint("TOPLEFT", row.icon, "TOPRIGHT", 8, -1)
    row.kind = row:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    row.kind:SetPoint("BOTTOMLEFT", row.icon, "BOTTOMRIGHT", 8, 1)
    row:SetHighlightTexture("Interface\\QuestFrame\\UI-QuestTitleHighlight", "ADD")
    row:SetScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
        GameTooltip:SetHyperlink("spell:" .. self.spell)
        GameTooltip:Show()
    end)
    row:SetScript("OnLeave", function()
        GameTooltip:Hide()
    end)
    return row
end

local function ShowTrait(row, spell, kind)
    local name, _, icon = GetSpellInfo(spell)
    row.spell = spell
    row.icon:SetTexture(icon or "Interface\\Icons\\INV_Misc_QuestionMark")
    row.name:SetText(name or "?")
    row.kind:SetText(kind)
    row:Show()
end

local function SetText(row, label, text)
    _G[row:GetName() .. "Label"]:SetText(label .. ":")
    _G[row:GetName() .. "StatText"]:SetText(text)
    row.tooltip = HIGHLIGHT_FONT_COLOR_CODE .. label .. " " .. text .. FONT_COLOR_CODE_CLOSE
    row.tooltip2 = nil
end

-- The stock functions take the unit; what they do not know about a pet is set after them.
local STATS = {
    function(row) SetText(row, HEALTH or "Health", UnitHealthMax("pet") or 0) end,
    function(row)
        PaperDollFrame_SetDamage(row, "pet")
        row:SetScript("OnEnter", CharacterDamageFrame_OnEnter)
    end,
    function(row)
        PaperDollFrame_SetAttackSpeed(row, "pet")
        row.tooltip2 = nil                  -- the hunter's own haste rating
    end,
    function(row) PaperDollFrame_SetAttackPower(row, "pet") end,
    function(row) SetText(row, "Spell Bonus", GetPetSpellBonusDamage() or 0) end,
    function(row) PaperDollFrame_SetArmor(row, "pet") end,
}

local function BuildPane(parent)
    local pane = CreateFrame("Frame", "DCCharacterPetPane", parent)
    pane:SetPoint("TOPLEFT", parent, "TOPLEFT", 3, -3)
    pane:SetPoint("BOTTOMRIGHT", parent, "BOTTOMRIGHT", -3, 2)
    pane:SetFrameLevel(parent:GetFrameLevel() + 1)
    Page.pane = pane

    pane.identity = DCCF.CreateStatHeader(pane, "Identity")
    pane.identity:SetPoint("TOP", 0, -2)
    pane.nature = CreateTraitRow(pane, "DCCFPetNature")
    pane.nature:SetPoint("TOP", pane.identity, "BOTTOM", 0, 0)
    pane.quirk1 = CreateTraitRow(pane, "DCCFPetQuirk1")
    pane.quirk1:SetPoint("TOP", pane.nature, "BOTTOM", 0, 0)
    pane.quirk2 = CreateTraitRow(pane, "DCCFPetQuirk2")
    pane.quirk2:SetPoint("TOP", pane.quirk1, "BOTTOM", 0, 0)
    pane.none = pane:CreateFontString(nil, "OVERLAY", "GameFontDisableSmall")
    pane.none:SetPoint("TOP", pane.identity, "BOTTOM", 0, -8)
    pane.none:SetWidth(CONTENT_W - 20)
    pane.none:SetText("Nothing is known about this pet.")

    pane.size = DCCF.CreateStatRow(pane, "DCCFPetSize")
    pane.size:SetPoint("TOP", pane.quirk2, "BOTTOM", 0, -2)

    pane.tonic = CreateButton(pane, "DCCFPetTonic", TONIC_NAME, CONTENT_W - 16, function()
        StaticPopup_Show("DCCF_PET_TONIC", UnitName("pet"), nil, UnitGUID("pet"))
    end)
    pane.tonic:SetPoint("TOP", pane.size, "BOTTOM", 0, -5)
    if pane.tonic.SetMotionScriptsWhileDisabled then
        pane.tonic:SetMotionScriptsWhileDisabled(true)
    end
    pane.tonic:SetScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
        GameTooltip:SetHyperlink("item:" .. TONIC_ITEM)
        local reason = Page:WhyNoTonic()
        if reason then
            GameTooltip:AddLine(reason, 1, 0.1, 0.1, true)
        end
        GameTooltip:Show()
    end)
    pane.tonic:SetScript("OnLeave", function()
        GameTooltip:Hide()
    end)

    pane.statsHeader = DCCF.CreateStatHeader(pane, PLAYERSTAT_BASE_STATS or "Attributes")
    pane.statsHeader:SetPoint("TOP", pane.tonic, "BOTTOM", 0, -3)
    pane.stats = {}
    for i = 1, #STATS do
        local row = DCCF.CreateStatRow(pane, "DCCFPetStat" .. i)
        row:SetPoint("TOP", pane.stats[i - 1] or pane.statsHeader, "BOTTOM", 0, 0)
        if i % 2 == 1 then
            row.Background:Hide()
        end
        pane.stats[i] = row
    end
    pane.resistances = DCCF.CreateResistances(pane, "DCCFPetResistances")
    pane.resistances:SetPoint("TOP", pane.stats[#STATS], "BOTTOM", 0, -3)

    Page.side = BuildLeftSide()
    pane:SetScript("OnShow", function()
        Page.side.model.shownGuid = nil     -- a hidden model forgets what it showed
        Page.isStale = true
        CharacterModelFrame:Hide()
        Page.side:Show()
        Page:Refresh()
    end)
    pane:SetScript("OnHide", function()
        Page.side:Hide()
        Page:SetHeaderShown(true)
        CharacterModelFrame:Show()
        StaticPopup_Hide("DCCF_PET_TONIC")
        StaticPopup_Hide("DCCF_PET_NAME")
    end)
    return pane
end

function Page:Refresh()
    local pane = self.pane
    if not pane or not pane:IsVisible() or not HasPetUI() then
        return
    end
    self:Ask()
    self:RefreshLeftSide()

    local traits = self:GetTraits()
    for key, kind in pairs({ nature = "Temperament", quirk1 = "Quirk", quirk2 = "Quirk" }) do
        if traits and traits[key] ~= 0 then
            ShowTrait(pane[key], traits[key], kind)
        else
            pane[key]:Hide()
        end
    end
    if traits then
        pane.none:Hide()
        SetText(pane.size, "Size", DCCF.DescribePetSize(traits.size))
        pane.size:SetPoint("TOP", traits.quirk2 ~= 0 and pane.quirk2 or pane.quirk1, "BOTTOM", 0, -2)
        pane.size:Show()
    else
        pane.none:Show()
        pane.size:Hide()
    end

    pane.tonic:SetText(string.format("%s (%d)", TONIC_NAME, GetItemCount(TONIC_ITEM) or 0))
    if self:WhyNoTonic() then pane.tonic:Disable() else pane.tonic:Enable() end

    for i, row in ipairs(pane.stats) do
        row:SetScript("OnEnter", PaperDollStatTooltip)
        STATS[i](row)
    end
    DCCF.UpdateResistances(pane.resistances, "pet")
end

-- ---------------------------------------------------------------------------
-- Registration
-- ---------------------------------------------------------------------------

class = select(2, UnitClass("player"))
if not CLASS_ICONS[class] then
    return
end

tabIndex = DCCF:RegisterSidebar({
    key = "pet",
    name = PET or "Pet",
    icon = "Interface\\Icons\\" .. CLASS_ICONS[class],
    build = BuildPane,
    IsActive = function() return HasPetUI() and true or false end,
    disabledTooltip = "You have no pet with you.",
    onShow = function() Page:Refresh() end,
})
DCCF.petSidebar = tabIndex

local events = CreateFrame("Frame")
events:RegisterEvent("PLAYER_LOGIN")
events:SetScript("OnEvent", function(self, event, unit)
    if event == "PLAYER_LOGIN" then
        local dc = rawget(_G, "DCAddonProtocol")
        if dc and dc.Opcode and dc.Opcode.Pets and dc.Opcode.Pets.CMSG_REROLL then
            protocol, opcodes = dc, dc.Opcode.Pets
            dc:RegisterHandler(dc.Module.PETS, opcodes.SMSG_TRAITS, function(data)
                Page:OnTraits(data)
            end)
            dc:RegisterHandler(dc.Module.PETS, opcodes.SMSG_RESULT, function(data)
                Page:OnResult(data)
            end)
        end
        self:RegisterEvent("UNIT_PET")
        self:RegisterEvent("PET_UI_UPDATE")
        self:RegisterEvent("PET_BAR_UPDATE")
        self:RegisterEvent("PET_UI_CLOSE")
        self:RegisterEvent("UNIT_MODEL_CHANGED")
    elseif event == "UNIT_MODEL_CHANGED" then
        if unit == "pet" and Page.side then
            Page.side.model.shownGuid = nil
            Page:Refresh()
        end
    elseif (event ~= "UNIT_PET" or unit == "player") and PaperDollFrame:IsVisible() then
        -- The tab comes and goes with the pet, and so does the page
        local tab = DCCF.sidebarTabs[tabIndex]
        local isCurrent, hasPet = DCCF.currentSidebar == tabIndex, HasPetUI() and true or false
        if hasPet ~= (tab.isUsable and true or false) or isCurrent and not hasPet then
            DCCF:RefreshSidebar()
        else
            Page:Refresh()
        end
    end
end)
