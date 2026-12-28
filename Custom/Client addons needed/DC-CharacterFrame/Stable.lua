--[[
    DC-CharacterFrame / Stable.lua
    ==============================
    The hunter's stable: 50 slots, five favourites, search.

    At a stable master the window opens in place of the client's own one, which has four slots. Pets are stored, taken
    out and released there. Anywhere else /dcpets opens the same window as a list, where a favourite can be called.

    The server (AddonExtension/dc_addon_pets.cpp) decides everything; this file shows its list and sends requests. A
    server without the PETS module never answers, and then the client's own window stays as it was.
]]

local DCCF = DCCharacterFrame

local Stable = { pets = {}, byId = {}, bySlot = {}, families = {}, known = false, npc = "", maxFavourites = 0 }
DCCF.Stable = Stable

local FIRST_REQUEST_DELAY = 6       -- seconds after the login: the handshake of DC-AddonProtocol comes first
local ANSWER_TIMEOUT = 2            -- seconds after which the buttons work again without an answer, and after which
                                    -- the client's own window opens for a visit before the first list

local WIDTH, HEIGHT = 676, 472
local LEFT_WIDTH = 216
local NUM_SLOTS, SLOTS_PER_ROW = 50, 10
local MAX_FAVOURITES = 8            -- as many as fit beside each other; the server allows no more
local SLOT_SIZE, SLOT_STEP = 37, 43
local TRAIT_H = 30

-- Where a pet is
local SLOT_ACTIVE, SLOT_DISMISSED = 0, 100

-- Flags of a pet (PetFlags in dc_addon_pets.cpp)
local FAVOURITE, NEEDS_MASTERY, IS_OUT, IS_DEAD = 1, 2, 4, 8

local TREES = { [0] = "Ferocity", [1] = "Tenacity", [2] = "Cunning" }

-- CreatureFamily.dbc, IconFile. Update it with that file.
local ICONS = {
    [1] = "Ability_Hunter_Pet_Wolf", [2] = "Ability_Hunter_Pet_Cat", [3] = "Ability_Hunter_Pet_Spider",
    [4] = "Ability_Hunter_Pet_Bear", [5] = "Ability_Hunter_Pet_Boar", [6] = "Ability_Hunter_Pet_Crocolisk",
    [7] = "Ability_Hunter_Pet_Vulture", [8] = "Ability_Hunter_Pet_Crab", [9] = "Ability_Hunter_Pet_Gorilla",
    [11] = "Ability_Hunter_Pet_Raptor", [12] = "Ability_Hunter_Pet_TallStrider", [20] = "Ability_Hunter_Pet_Scorpid",
    [21] = "Ability_Hunter_Pet_Turtle", [24] = "Ability_Hunter_Pet_Bat", [25] = "Ability_Hunter_Pet_Hyena",
    [26] = "Ability_Hunter_Pet_Owl", [27] = "Ability_Hunter_Pet_WindSerpent", [30] = "Ability_Hunter_Pet_DragonHawk",
    [31] = "Ability_Hunter_Pet_Ravager", [32] = "Ability_Hunter_Pet_WarpStalker", [33] = "Ability_Hunter_Pet_Sporebat",
    [34] = "Ability_Hunter_Pet_NetherRay", [35] = "Spell_Nature_GuardianWard", [37] = "Ability_Hunter_Pet_Moth",
    [38] = "Ability_Hunter_Pet_Chimera", [39] = "Ability_Hunter_Pet_Devilsaur", [41] = "Ability_Hunter_Pet_Silithid",
    [42] = "Ability_Hunter_Pet_Worm", [43] = "Ability_Hunter_Pet_Rhino", [44] = "Ability_Hunter_Pet_Wasp",
    [45] = "Ability_Hunter_Pet_CoreHound", [46] = "Ability_Druid_PrimalPrecision", [50] = "inv_misc_monstertail_07",
    [52] = "inv_jewelry_necklace_22", [55] = "ability_hunter_pet_spider", [56] = "Ability_Hunter_Pet_Devilsaur",
    [57] = "Ability_Hunter_Pet_Vulture", [58] = "INV_Misc_EngGizmos_27", [59] = "Ability_Mount_QuilenMount",
    [60] = "Ability_Hunter_Pet_Ravager",
    -- tools/pets/gen_pet_new_families.py
    [61] = "Ability_Hunter_AspectOfTheMonkey", [62] = "INV_Misc_MonsterSpiderCarapace_01",
    [63] = "INV_Misc_MonsterHead_02", [64] = "INV_Feather_14", [65] = "Ability_Shaman_WaterShield",
    [66] = "INV_Pet_Mouse", [67] = "Ability_Mount_MountainRam", [68] = "Spell_Nature_StoneSkinTotem",
    [69] = "INV_Misc_MonsterFang_02", [70] = "INV_Misc_MonsterHorn_04", [71] = "INV_Misc_MonsterScales_15", [72] = "INV_Misc_Foot_Kodo",
    [73] = "INV_Misc_MonsterScales_17", [74] = "INV_Misc_MonsterScales_13", [75] = "Spell_Nature_InsectSwarm",
    [76] = "INV_Misc_Shell_02", [77] = "INV_Misc_Foot_Centaur", [78] = "Ability_Mount_RidingHorse",
    [79] = "Ability_Mount_Mammoth_Brown", [80] = "INV_Misc_Head_Dragon_Green",
    [81] = "INV_Misc_MonsterTail_03",
}
local DEFAULT_ICON = "Ability_Hunter_BeastCall"

-- DCPets::StableAnswer (DC/Pets/dc_pets.h)
local COOLDOWN = 25
local ANSWERS = {
    [1] = "Only hunters have a stable.",
    [2] = "Your pets wait for you until you are level 10.",
    [3] = "Your pet is put away. Dismount first.",
    [4] = "Your pet is dead. Revive it first.",
    [5] = "You have no pet with you.",
    [6] = "This pet is not in your stable.",
    [7] = "Your stable is full.",
    [8] = "Exotic beasts need the Beast Mastery talent.",
    [9] = "This pet was stored a moment ago. Try again.",
    [10] = "That did not work.",
    [20] = "You have to be at a stable master.",
    [21] = "You are in combat.",
    [22] = "Not in battlegrounds and arenas.",
    [23] = "Not during a boss fight.",
    [24] = "Not in a running Mythic+ dungeon.",
    [COOLDOWN] = "You cannot call another favorite yet.",
    [26] = "Only favorites come when you call.",
    [27] = "You have no room for another favorite.",
    [28] = "The large stable is closed right now.",
}

local STAR = "Interface\\TargetingFrame\\UI-RaidTargetingIcon_1"

local protocol, opcodes, frame

-- ---------------------------------------------------------------------------
-- Data
-- ---------------------------------------------------------------------------

local function Has(pet, flag)
    return math.floor(pet.flags / flag) % 2 == 1
end

local function Number(value)
    return tonumber(value) or 0
end

local function IsTrue(value)
    return value == true or value == 1
end

local function IconOf(pet)
    return "Interface\\Icons\\" .. (ICONS[pet.family] or DEFAULT_ICON)
end

function Stable:FamilyName(pet)
    local family = self.families[pet.family]
    return family and family.name or ""
end

-- Rolled between 90 and 110, with a rare runt and a rare giant (PetRolls.h)
function DCCF.DescribePetSize(percent)
    if percent <= 85 then
        return "Runt"
    elseif percent >= 118 then
        return "Giant"
    end
    return percent .. "%"
end

-- What it was before it was tamed: "Alpha", "Elder", "Runt", or nil. The server sends the spell of that name.
function DCCF.GetPetVariantName(spell)
    return (spell or 0) ~= 0 and GetSpellInfo(spell) or nil
end

-- By item_template.FoodType
local FOODS = { "Meat", "Fish", "Cheese", "Bread", "Fungus", "Fruit" }

function DCCF.DescribeFood(foodType)
    return FOODS[foodType]
end

-- "Fang the Fierce" from bond level 2 on, "Faithful Fang the Fierce" from 8 on, as in DCPets::GetNameWithTitle
function DCCF.GetPetTitle(name, nature, bond)
    local temperament = bond >= 2 and nature ~= 0 and GetSpellInfo(nature)
    return (temperament and bond >= 8 and "Faithful " or "") .. name .. (temperament and " the " .. temperament or "")
end

-- One line, in the largest of the three fonts in which the text fits
local TITLE_FONTS = { "GameFontNormalLarge", "GameFontNormal", "GameFontNormalSmall" }

function DCCF.SetFittingText(line, text, width)
    line:SetWidth(0)
    line:SetText(text)
    for _, font in ipairs(TITLE_FONTS) do
        line:SetFontObject(font)
        if line:GetStringWidth() <= width then
            break
        end
    end
    line:SetWidth(width)
end

-- The name of a wild variant stands in the place of its size
local function DescribeSize(pet)
    return DCCF.GetPetVariantName(pet.variant) or DCCF.DescribePetSize(pet.size)
end

-- "Tenacity, Giant" or "Tenacity, size 104%"; without a size for a pet that has not been out since pets have one
local function DescribeKind(pet)
    local family = Stable.families[pet.family]
    local tree = family and family.tree or ""
    if pet.nature == 0 then
        return tree
    end
    local size = DescribeSize(pet)
    return tree .. ", " .. (string.find(size, "%", 1, true) and "size " or "") .. size
end

-- What a spell does, as its tooltip says it: the client has no function for the text alone. Name, for some spells costs
-- and range, the text, which is the longest of them. { text = , lines = { { left, right } } }; without a text while the
-- client does not know the spell.
local reader, knownSpells = nil, {}

local function ReadSpell(spell)
    if knownSpells[spell] then
        return knownSpells[spell]
    end
    if not reader then
        reader = CreateFrame("GameTooltip", "DCCFSpellReader", UIParent, "GameTooltipTemplate")
    end
    reader:SetOwner(UIParent, "ANCHOR_NONE")
    reader:SetHyperlink("spell:" .. spell)
    local known = { text = "", lines = {} }
    for i = 1, reader:NumLines() do
        local left, right = _G["DCCFSpellReaderTextLeft" .. i], _G["DCCFSpellReaderTextRight" .. i]
        local line = left:GetText() or ""
        known.lines[i] = { line, right and right:IsShown() and right:GetText() or nil }
        if i > 1 and #line > #known.text then
            known.text = line
        end
    end
    reader:Hide()
    if known.text ~= "" then
        knownSpells[spell] = known
    end
    return known
end

-- The damage in the text of a pet's ability grows with the pet, and the client only knows it for the pet that is out:
-- for the others it has the amounts the spell starts with. The server sends the real ones in the order of the text.
-- They are the numbers that are no percentage, distance or time.
local NO_DAMAGE = { yard = true, yards = true, sec = true, min = true }

local function PutDamage(text, damage)
    local at = 0
    return (string.gsub(text, "(%d+)(%%?)( ?)(%a*)", function(number, percent, space, word)
        if percent == "" and not NO_DAMAGE[word] then
            at = at + 1
            number = damage[at] or number
        end
        return number .. percent .. space .. word
    end))
end

function DCCF.GetSpellText(spell, damage)
    local text = ReadSpell(spell).text
    return damage and PutDamage(text, damage) or text
end

-- The tooltip of a pet's spell, with the damage the server sent for it, if any
function DCCF.SetPetSpellTooltip(spell, damage)
    local known = damage and #damage > 0 and ReadSpell(spell)
    if not known or known.text == "" then
        GameTooltip:SetHyperlink("spell:" .. spell)
        return
    end
    GameTooltip:SetText(known.lines[1][1], 1, 1, 1)
    for i = 2, #known.lines do
        local left, right = known.lines[i][1], known.lines[i][2]
        if left == known.text then
            GameTooltip:AddLine(PutDamage(left, damage), 1, 0.82, 0, true)
        elseif right then
            GameTooltip:AddDoubleLine(left, right, 1, 1, 1, 1, 1, 1)
        else
            GameTooltip:AddLine(left, 1, 1, 1)
        end
    end
end

function DCCF.ReadDamage(list)
    local damage = {}
    for i, amount in ipairs(type(list) == "table" and list or {}) do
        damage[i] = tonumber(amount)
    end
    return damage
end

local function IsWithOwner(pet)
    return pet.slot == SLOT_ACTIVE or pet.slot == SLOT_DISMISSED
end

-- { v, at, max, maxFav, cd, f = { { family, name, tree, companion, ability } },
--   p = { { id, slot, entry, display, level, family, flags, name, nature, quirk1, quirk2, size, food,
--         bond, variant, beast, { damage of beast }, { damage of the family's ability } } } }
function Stable:OnList(data)
    if type(data) ~= "table" or type(data.p) ~= "table" then
        return
    end

    self.pets, self.byId, self.bySlot, self.active = {}, {}, {}, nil
    for _, family in ipairs(type(data.f) == "table" and data.f or {}) do
        self.families[Number(family[1])] = {
            name = tostring(family[2] or ""), tree = TREES[tonumber(family[3])],
            companion = Number(family[4]), ability = Number(family[5]),
        }
    end
    for _, row in ipairs(data.p) do
        local pet = {
            id = Number(row[1]), slot = Number(row[2]), entry = Number(row[3]), display = Number(row[4]),
            level = Number(row[5]), family = Number(row[6]), flags = Number(row[7]), name = tostring(row[8] or ""),
            nature = Number(row[9]), quirk1 = Number(row[10]), quirk2 = Number(row[11]), size = Number(row[12]),
            food = Number(row[13]), bond = Number(row[14]), variant = Number(row[15]), beast = Number(row[16]),
            beastDamage = DCCF.ReadDamage(row[17]), abilityDamage = DCCF.ReadDamage(row[18]),
        }
        table.insert(self.pets, pet)
        self.byId[pet.id] = pet
        if not IsWithOwner(pet) then
            self.bySlot[pet.slot] = pet
        elseif not self.active or pet.slot == SLOT_ACTIVE then
            self.active = pet
        end
    end

    self.known = true
    self.isAtMaster = IsTrue(data.at)
    self.maxPets = Number(data.max)
    self.maxFavourites = Number(data.maxFav)
    self:SetCooldown(data.cd)
    self.waitingSince = nil

    if not self.byId[self.selected or 0] then
        self.selected = nil
    end
    self:Refresh()

    -- The hunter stands at the stable master already
    local npc = self.visit
    self.visit = nil
    if npc then
        self:Open(npc)
    end
end

function Stable:SetCooldown(seconds)
    self.callReadyAt = GetTime() + Number(seconds)
end

function Stable:GetCooldown()
    return math.max(0, math.ceil((self.callReadyAt or 0) - GetTime()))
end

-- { op, id, code, cd }
function Stable:OnResult(data)
    if type(data) ~= "table" then
        return
    end
    local op = Number(data.op)
    if op == opcodes.CMSG_REROLL or op == opcodes.CMSG_SET_NAME or op == opcodes.CMSG_SET_GLOW then
        -- The pet page tells how it went, here only the names change
        if Number(data.code) == 0 and op ~= opcodes.CMSG_SET_GLOW and frame and frame:IsShown() then
            self:RequestList()
        end
        return
    end
    self.waitingSince = nil
    self:SetCooldown(data.cd)

    local code = Number(data.code)
    self:ShowMessage(code ~= 0 and (ANSWERS[code] or ANSWERS[10]) or nil)
end

function Stable:ShowMessage(text)
    self.message = text
    if text and not (frame and frame:IsShown()) then
        UIErrorsFrame:AddMessage(text, 1, 0.1, 0.1, 1)
    end
    self:Refresh()
end

-- ---------------------------------------------------------------------------
-- Requests
-- ---------------------------------------------------------------------------

function Stable:Send(opcode, pet, favourite)
    if not protocol then
        return
    end
    self.message = nil
    self.waitingSince = GetTime()
    protocol:Request(protocol.Module.PETS, opcode, {
        npc = self.npc,
        id = pet and pet.id or 0,
        on = favourite,
    })
    self:Refresh()
end

function Stable:RequestList()
    if protocol then
        protocol:Request(protocol.Module.PETS, opcodes.CMSG_GET_STABLE, { npc = self.npc })
    end
end

function Stable:IsWaiting()
    return self.waitingSince and GetTime() - self.waitingSince < ANSWER_TIMEOUT
end

-- What the large button and a right-click do with a pet: the text, the request, and why not if it is not possible.
function Stable:GetMove(pet)
    if IsWithOwner(pet) then
        return "Store", opcodes.CMSG_STORE, not self.isAtMaster and ANSWERS[20] or nil
    end

    local reason = Has(pet, NEEDS_MASTERY) and ANSWERS[8] or nil
    if self.isAtMaster then
        return "Take Out", opcodes.CMSG_TAKE, reason
    end
    if not Has(pet, FAVOURITE) then
        reason = reason or "Only favorites come when you call. For the others, visit a stable master."
    elseif self:GetCooldown() > 0 then
        reason = reason or ANSWERS[COOLDOWN]
    end
    return "Call", opcodes.CMSG_CALL_FAVOURITE, reason
end

function Stable:Move(pet)
    local _, opcode, reason = self:GetMove(pet)
    if reason then
        self:ShowMessage(reason)
    elseif not self:IsWaiting() then
        self:Send(opcode, pet)
    end
end

function Stable:ToggleFavourite(pet)
    if not self:IsWaiting() then
        self:Send(opcodes.CMSG_SET_FAVOURITE, pet, not Has(pet, FAVOURITE))
    end
end

StaticPopupDialogs["DCCF_RELEASE_PET"] = {
    text = "Release %s?\n\nIt leaves you for good.",
    button1 = YES,
    button2 = NO,
    OnAccept = function(_, petId)
        local pet = Stable.byId[petId]
        if pet and Stable.isAtMaster then
            Stable:Send(opcodes.CMSG_RELEASE, pet)
        end
    end,
    timeout = 0,
    whileDead = 1,
    hideOnEscape = 1,
    showAlert = 1,
}

function Stable:AskRelease(pet)
    StaticPopup_Show("DCCF_RELEASE_PET", string.format("%s (%s, level %d)", pet.name, self:FamilyName(pet), pet.level),
        nil, pet.id)
end

-- ---------------------------------------------------------------------------
-- Window
-- ---------------------------------------------------------------------------

local function ShowPetTooltip(slot)
    local pet = slot.pet
    if not pet then
        return
    end
    GameTooltip:SetOwner(slot, "ANCHOR_RIGHT")
    GameTooltip:SetText(pet.name, 1, 1, 1)
    local family = Stable.families[pet.family]
    GameTooltip:AddDoubleLine("Level " .. pet.level .. " " .. Stable:FamilyName(pet), family and family.tree or " ",
        1, 0.82, 0, 1, 0.82, 0)
    if pet.nature ~= 0 then
        GameTooltip:AddDoubleLine("Size:", DescribeSize(pet), 1, 0.82, 0, 1, 1, 1)
    end
    if pet.bond > 0 then
        GameTooltip:AddDoubleLine("Bond level:", pet.bond, 1, 0.82, 0, 1, 1, 1)
    end
    if DCCF.DescribeFood(pet.food) then
        GameTooltip:AddDoubleLine("Favorite food:", DCCF.DescribeFood(pet.food), 1, 0.82, 0, 1, 1, 1)
    end
    for _, spell in ipairs({ pet.nature, pet.quirk1, pet.quirk2, family and family.companion or 0, pet.beast }) do
        local name = spell ~= 0 and GetSpellInfo(spell)
        if name then
            GameTooltip:AddLine(string.format("|cffffffff%s:|r %s", name,
                DCCF.GetSpellText(spell, spell == pet.beast and pet.beastDamage or nil)), 1, 0.82, 0, true)
        end
    end
    if Has(pet, IS_DEAD) then
        GameTooltip:AddLine("Dead", 1, 0.1, 0.1)
    end
    if pet.slot == SLOT_DISMISSED then
        GameTooltip:AddLine("Dismissed", 0.8, 0.8, 0.8)
    end
    local text, _, reason = Stable:GetMove(pet)
    if reason then
        GameTooltip:AddLine(reason, 1, 0.1, 0.1, true)
    else
        GameTooltip:AddLine("Right-click: " .. text, 0.1, 1, 0.1)
    end
    GameTooltip:Show()
end

local function CreateSlot(parent, name)
    local slot = CreateFrame("Button", name, parent)
    slot:SetWidth(SLOT_SIZE)
    slot:SetHeight(SLOT_SIZE)
    slot:RegisterForClicks("LeftButtonUp", "RightButtonUp")
    slot:SetHighlightTexture("Interface\\Buttons\\ButtonHilight-Square", "ADD")

    local empty = slot:CreateTexture(nil, "BACKGROUND")
    empty:SetTexture("Interface\\Buttons\\UI-EmptySlot")
    empty:SetWidth(64)
    empty:SetHeight(64)
    empty:SetPoint("CENTER", 0, -1)

    slot.icon = slot:CreateTexture(nil, "BORDER")
    slot.icon:SetAllPoints(slot)
    slot.star = slot:CreateTexture(nil, "OVERLAY")
    slot.star:SetTexture(STAR)
    slot.star:SetWidth(14)
    slot.star:SetHeight(14)
    slot.star:SetPoint("TOPLEFT", -1, 1)
    slot.level = slot:CreateFontString(nil, "OVERLAY", "NumberFontNormalSmall")
    slot.level:SetPoint("BOTTOMRIGHT", -2, 2)
    slot.selected = slot:CreateTexture(nil, "OVERLAY")
    slot.selected:SetTexture("Interface\\Buttons\\CheckButtonHilight")
    slot.selected:SetBlendMode("ADD")
    slot.selected:SetAllPoints(slot)

    slot:SetScript("OnClick", function(self, button)
        if not self.pet then
            return
        end
        Stable.selected = self.pet.id
        if button == "RightButton" then
            Stable:Move(self.pet)
        end
        Stable:Refresh()
    end)
    slot:SetScript("OnEnter", ShowPetTooltip)
    slot:SetScript("OnLeave", function()
        GameTooltip:Hide()
    end)
    return slot
end

local function UpdateSlot(slot, pet, dimmed)
    slot.pet = pet
    if not pet then
        slot.icon:Hide()
        slot.star:Hide()
        slot.selected:Hide()
        slot.level:SetText("")
        slot:SetAlpha(1)
        return
    end

    slot.icon:SetTexture(IconOf(pet))
    slot.icon:Show()
    if Has(pet, IS_DEAD) then
        slot.icon:SetVertexColor(0.5, 0.5, 0.5)
    elseif Has(pet, NEEDS_MASTERY) then
        slot.icon:SetVertexColor(1, 0.3, 0.3)
    else
        slot.icon:SetVertexColor(1, 1, 1)
    end
    slot.level:SetText(pet.level)
    if Has(pet, FAVOURITE) then slot.star:Show() else slot.star:Hide() end
    if pet.id == Stable.selected then slot.selected:Show() else slot.selected:Hide() end
    slot:SetAlpha(dimmed and 0.2 or 1)
end

local function CreateButton(parent, name, width)
    local button = CreateFrame("Button", name, parent, "UIPanelButtonTemplate")
    button:SetWidth(width)
    button:SetHeight(22)
    return button
end

local function CreateInset(parent, name)
    local inset = CreateFrame("Frame", name, parent)
    DCCF.AddMarble(inset)
    DCCF.AddInsetBorder(inset, "BORDER")
    return inset
end

local function ShowSpellTooltip(self)
    GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
    DCCF.SetPetSpellTooltip(self.spell, self.damage)
    if self.note then
        GameTooltip:AddLine(self.note, 0.1, 1, 0.1, true)
    end
    GameTooltip:Show()
end

local function HideTooltip()
    GameTooltip:Hide()
end

-- Icon, name and kind, as on the pet page
local function CreateTraitRow(parent, name)
    local row = CreateFrame("Button", name, parent)
    row:SetWidth(LEFT_WIDTH - 16)
    row:SetHeight(TRAIT_H)
    row.icon = row:CreateTexture(nil, "ARTWORK")
    row.icon:SetWidth(26)
    row.icon:SetHeight(26)
    row.icon:SetPoint("LEFT", 14, 0)
    row.name = row:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    row.name:SetPoint("TOPLEFT", row.icon, "TOPRIGHT", 8, -1)
    row.kind = row:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    row.kind:SetPoint("BOTTOMLEFT", row.icon, "BOTTOMRIGHT", 8, 1)
    row:SetHighlightTexture("Interface\\QuestFrame\\UI-QuestTitleHighlight", "ADD")
    row:SetScript("OnEnter", ShowSpellTooltip)
    row:SetScript("OnLeave", HideTooltip)
    row:Hide()
    return row
end

local function CreateSpellIcon(model, name)
    local icon = CreateFrame("Button", name, model)
    icon:SetWidth(26)
    icon:SetHeight(26)
    icon:SetFrameLevel(model:GetFrameLevel() + 2)
    icon.icon = icon:CreateTexture(nil, "ARTWORK")
    icon.icon:SetAllPoints(icon)
    icon:SetScript("OnEnter", ShowSpellTooltip)
    icon:SetScript("OnLeave", HideTooltip)
    icon:Hide()
    return icon
end

local function ShowSpell(button, spell, damage)
    local name, icon, _
    if (spell or 0) ~= 0 then
        name, _, icon = GetSpellInfo(spell)
    end
    if not name then
        button:Hide()
        return
    end
    button.spell, button.damage = spell, damage
    button.icon:SetTexture(icon or "Interface\\Icons\\INV_Misc_QuestionMark")
    if button.name then
        button.name:SetText(name)
    end
    button:Show()
end

-- Left side: the pet that is selected.
local function BuildDetails(parent)
    local inset = CreateInset(parent, "DCCFStableDetails")
    inset:SetPoint("TOPLEFT", 4, -60)
    inset:SetPoint("BOTTOMRIGHT", parent, "BOTTOMLEFT", LEFT_WIDTH, 4)

    -- Not a DressUpModel: that one paints a summoned beast white
    local model = CreateFrame("PlayerModel", "DCCFStableModel", inset)
    model:SetPoint("TOPLEFT", 6, -6)
    model:SetPoint("BOTTOMRIGHT", -6, 206)
    model:EnableMouse(true)
    DCCF.EnableModelDrag(model)
    inset.model = model
    local shade = inset:CreateTexture(nil, "ARTWORK")
    shade:SetTexture(0, 0, 0, 0.45)
    shade:SetAllPoints(model)

    inset.name = inset:CreateFontString(nil, "OVERLAY", "GameFontNormalLarge")
    inset.name:SetPoint("TOP", model, "BOTTOM", 0, -6)
    inset.name:SetWidth(LEFT_WIDTH - 20)
    inset.name:SetHeight(16)
    inset.kind = inset:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    inset.kind:SetPoint("TOP", inset.name, "BOTTOM", 0, -3)
    inset.note = inset:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    inset.note:SetPoint("TOP", inset.kind, "BOTTOM", 0, -3)

    -- What it is: temperament and quirks. On the model as on the pet page: what its hunter has from it, and what it can.
    inset.traits = {}
    for i, name in ipairs({ "DCCFStableNature", "DCCFStableQuirk1", "DCCFStableQuirk2" }) do
        local row = CreateTraitRow(inset, name)
        row:SetPoint("TOP", inset, "BOTTOM", 0, 152 - (i - 1) * TRAIT_H)
        row.kind:SetText(i == 1 and "Temperament" or "Quirk")
        inset.traits[i] = row
    end
    inset.companion = CreateSpellIcon(model, "DCCFStableCompanion")
    inset.companion:SetPoint("TOPLEFT", 4, -4)
    inset.companion.note = "You have this while the pet is with you."
    inset.ability = CreateSpellIcon(model, "DCCFStableAbility")
    inset.ability:SetPoint("TOPRIGHT", -4, -4)
    inset.ability.note = "Its kind learns this at level 100."
    inset.beast = CreateSpellIcon(model, "DCCFStableBeastSpell")
    inset.beast:SetPoint("TOPRIGHT", -4, -34)
    inset.beast.note = "It knows this from the wild."

    inset.release = CreateButton(inset, "DCCFStableRelease", 96)
    inset.release:SetPoint("BOTTOMLEFT", 6, 8)
    inset.release:SetText("Release")
    inset.release:SetScript("OnClick", function()
        Stable:AskRelease(Stable.byId[Stable.selected])
    end)
    inset.favourite = CreateButton(inset, "DCCFStableFavourite", 96)
    inset.favourite:SetPoint("BOTTOMRIGHT", -6, 8)
    inset.favourite:SetScript("OnClick", function()
        Stable:ToggleFavourite(Stable.byId[Stable.selected])
    end)
    inset.move = CreateButton(inset, "DCCFStableMove", LEFT_WIDTH - 16)
    inset.move:SetPoint("BOTTOM", 0, 32)
    inset.move:SetScript("OnClick", function()
        Stable:Move(Stable.byId[Stable.selected])
    end)
    return inset
end

-- Right side: the pet at the hunter's side, the favourites, the 50 slots.
local function BuildSlots(parent)
    local inset = CreateInset(parent, "DCCFStableSlots")
    inset:SetPoint("TOPLEFT", LEFT_WIDTH + 1, -60)
    inset:SetPoint("BOTTOMRIGHT", -4, 4)

    local function Label(text, x, y)
        local label = inset:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
        label:SetPoint("TOPLEFT", x, y)
        label:SetText(text)
        return label
    end

    Label("With you", 16, -14)
    inset.active = CreateSlot(inset, "DCCFStableActive")
    inset.active:SetPoint("TOPLEFT", 16, -30)

    Label("Favorites", 16 + 2 * SLOT_STEP, -14)
    inset.favourites = {}
    for i = 1, MAX_FAVOURITES do
        local slot = CreateSlot(inset, "DCCFStableFavourite" .. i)
        slot:SetPoint("TOPLEFT", 16 + (1 + i) * SLOT_STEP, -30)
        inset.favourites[i] = slot
    end

    inset.count = Label("", 16, -92)
    inset.slots = {}
    for i = 1, NUM_SLOTS do
        local slot = CreateSlot(inset, "DCCFStableSlot" .. i)
        slot:SetPoint("TOPLEFT", 16 + (i - 1) % SLOTS_PER_ROW * SLOT_STEP,
            -108 - math.floor((i - 1) / SLOTS_PER_ROW) * SLOT_STEP)
        inset.slots[i] = slot
    end

    inset.status = inset:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    inset.status:SetPoint("BOTTOM", 0, 20)
    inset.status:SetWidth(WIDTH - LEFT_WIDTH - 30)
    return inset
end

local function BuildSearch(parent)
    local box = CreateFrame("EditBox", "DCCFStableSearch", parent, "InputBoxTemplate")
    box:SetWidth(150)
    box:SetHeight(20)
    box:SetPoint("TOPRIGHT", -14, -32)
    box:SetAutoFocus(false)
    box:SetMaxLetters(30)
    local label = parent:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    label:SetPoint("RIGHT", box, "LEFT", -12, 0)
    label:SetText("Search")
    box:SetScript("OnTextChanged", function()
        Stable:Refresh()
    end)
    box:SetScript("OnEscapePressed", function(self)
        self:SetText("")
        self:ClearFocus()
    end)
    box:SetScript("OnEnterPressed", function(self)
        self:ClearFocus()
    end)
    return box
end

local function SavePosition()
    frame:StopMovingOrSizing()
    DCCF.db.stablePosition = { left = frame:GetLeft(), top = frame:GetTop() }
end

local function BuildWindow()
    frame = CreateFrame("Frame", "DCStableFrame", UIParent)
    frame:Hide()
    frame:SetWidth(WIDTH)
    frame:SetHeight(HEIGHT)
    frame:SetToplevel(true)
    frame:EnableMouse(true)
    frame:SetMovable(true)
    frame:SetClampedToScreen(true)
    frame:RegisterForDrag("LeftButton")
    frame:SetScript("OnDragStart", frame.StartMoving)
    frame:SetScript("OnDragStop", SavePosition)
    local position = DCCF.db.stablePosition
    if position then
        frame:SetPoint("TOPLEFT", UIParent, "BOTTOMLEFT", position.left, position.top)
    else
        frame:SetPoint("CENTER", 0, 40)
    end
    DCCF.AddFrameArt(frame, WIDTH, HEIGHT)

    local title = frame:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    title:SetPoint("TOP", 0, -5)
    title:SetText("Stable")
    local close = CreateFrame("Button", "DCStableFrameCloseButton", frame, "UIPanelCloseButton")
    close:SetPoint("TOPRIGHT", 4, 5)

    frame.details = BuildDetails(frame)
    frame.slots = BuildSlots(frame)
    frame.search = BuildSearch(frame)

    frame:SetScript("OnShow", function()
        PlaySound("igCharacterInfoOpen")
    end)
    frame:SetScript("OnHide", function()
        PlaySound("igCharacterInfoClose")
        StaticPopup_Hide("DCCF_RELEASE_PET")
        Stable.message = nil
        if Stable.npc ~= "" then
            Stable.npc = ""
            Stable.isAtMaster = false
            ClosePetStables()
        end
    end)
    -- The cooldown runs, and the buttons come back when no answer arrives
    frame:SetScript("OnUpdate", function(self, elapsed)
        self.sinceRefresh = (self.sinceRefresh or 0) + elapsed
        if self.sinceRefresh >= 1 then
            self.sinceRefresh = 0
            Stable:RefreshButtons()
        end
    end)
    tinsert(UISpecialFrames, "DCStableFrame")
end

-- ---------------------------------------------------------------------------
-- Refresh
-- ---------------------------------------------------------------------------

local function ShowModel(model, pet)
    if model.shownId == pet.id and model.shownFlags == pet.flags then
        return
    end
    model.shownId, model.shownFlags = pet.id, pet.flags
    model:ClearModel()
    model.rotation, model.dccfZoom = 0, 0
    -- The display is the look this pet has, also in the moment when it was taken out and the client does not know it as a
    -- unit yet. The rest is for clients without the native function; SetCreature takes any look of the creature.
    local ok, shown = false, nil
    if type(SetCreatureDisplay) == "function" then
        ok, shown = pcall(SetCreatureDisplay, model, pet.display)
    end
    if not ok or not (shown == true or shown == 1) then
        if Has(pet, IS_OUT) then
            model:SetUnit("pet")
        else
            model:SetCreature(pet.entry)
        end
    end
    model:SetPosition(0, 0, 0)
    model:SetRotation(0)
end

local function SetEnabled(button, enabled)
    if enabled then button:Enable() else button:Disable() end
end

function Stable:RefreshButtons()
    local details, slots = frame.details, frame.slots
    local pet = self.byId[self.selected or 0]
    local waiting = self:IsWaiting()
    if pet then
        local text, _, reason = self:GetMove(pet)
        details.move:SetText(text)
        details.favourite:SetText(Has(pet, FAVOURITE) and "No Favorite" or "Favorite")
        SetEnabled(details.move, not reason and not waiting)
        SetEnabled(details.favourite, not waiting and (Has(pet, FAVOURITE) or self.maxFavourites > 0))
        SetEnabled(details.release, not waiting and self.isAtMaster and not IsWithOwner(pet))
    end

    local seconds = self:GetCooldown()
    if self.message then
        slots.status:SetText("|cffff2020" .. self.message .. "|r")
    elseif self.isAtMaster then
        slots.status:SetText("Right-click a pet to take it out. The pet with you takes its place.")
    elseif seconds > 0 then
        slots.status:SetText(string.format("You can call the next favorite in %d:%02d.",
            math.floor(seconds / 60), seconds % 60))
    else
        slots.status:SetText("Right-click a favorite to call it. For the others, visit a stable master.")
    end
end

function Stable:Refresh()
    if not frame or not frame:IsShown() then
        return
    end
    local details, slots = frame.details, frame.slots

    local search = string.lower(strtrim(frame.search:GetText() or ""))
    local function IsDimmed(pet)
        return search ~= "" and pet and not string.find(string.lower(pet.name), search, 1, true) and
            not string.find(string.lower(self:FamilyName(pet)), search, 1, true)
    end

    if not self.byId[self.selected or 0] then
        local first = self.active or self.pets[1]
        self.selected = first and first.id or nil
    end

    local stabled, favourites = 0, {}
    for i, slot in ipairs(slots.slots) do
        local pet = self.bySlot[i]
        stabled = stabled + (pet and 1 or 0)
        UpdateSlot(slot, pet, IsDimmed(pet))
    end
    for _, pet in ipairs(self.pets) do
        if Has(pet, FAVOURITE) then
            table.insert(favourites, pet)
        end
    end
    -- By number and not by slot, so that a favourite keeps its place here when pets change places
    table.sort(favourites, function(a, b) return a.id < b.id end)
    for i, slot in ipairs(slots.favourites) do
        UpdateSlot(slot, favourites[i], IsDimmed(favourites[i]))
        if i <= math.max(self.maxFavourites, #favourites) then slot:Show() else slot:Hide() end
    end
    UpdateSlot(slots.active, self.active)
    slots.count:SetText(string.format("In the stable: %d of %d", stabled, self.maxPets or NUM_SLOTS))

    SetPortraitTexture(frame.Portrait, self.isAtMaster and "npc" or "player")
    local pet = self.byId[self.selected or 0]
    if pet then
        local family = self.families[pet.family]
        DCCF.SetFittingText(details.name, DCCF.GetPetTitle(pet.name, pet.nature, pet.bond), LEFT_WIDTH - 20)
        details.kind:SetText(string.format("Level %d %s", pet.level, self:FamilyName(pet)) ..
            (pet.bond > 0 and ", bond " .. pet.bond or ""))
        details.note:SetText(Has(pet, IS_DEAD) and "|cffff2020Dead|r" or
            Has(pet, NEEDS_MASTERY) and "|cffff2020Needs Beast Mastery|r" or DescribeKind(pet))
        ShowSpell(details.companion, family and family.companion)
        ShowSpell(details.ability, family and family.ability, pet.abilityDamage)
        ShowSpell(details.beast, pet.beast, pet.beastDamage)
        details.model:Show()
        ShowModel(details.model, pet)
    else
        details.name:SetText("No pets")
        details.kind:SetText("")
        details.note:SetText("")
        details.model:Hide()
        details.model.shownId = nil
    end
    for i, spell in ipairs({ pet and pet.nature or 0, pet and pet.quirk1 or 0, pet and pet.quirk2 or 0 }) do
        ShowSpell(details.traits[i], spell)
    end
    for _, button in ipairs({ details.move, details.favourite, details.release }) do
        if pet then button:Show() else button:Hide() end
    end
    self:RefreshButtons()
end

-- ---------------------------------------------------------------------------
-- Opening
-- ---------------------------------------------------------------------------

function Stable:Open(npc)
    if not frame then
        BuildWindow()
    end
    self.npc = npc or ""
    self.isAtMaster = self.npc ~= ""
    frame.details.model.shownId = nil           -- a hidden model forgets what it showed
    frame:Show()
    self:Refresh()
    self:RequestList()
end

function Stable:Toggle()
    if frame and frame:IsShown() then
        frame:Hide()
    elseif self.known then
        self:Open()
    else
        DCCF:Print("The server did not send your stable. Only hunters have one.")
        self:RequestList()
    end
end

-- With a protocol to ask the server by, the client's own window does not open by itself. Its other events only fill it.
function Stable:ReplaceStockWindow()
    if protocol and PetStableFrame then
        PetStableFrame:UnregisterEvent("PET_STABLE_SHOW")
    end
end

-- The server did not answer: better the client's own window than none
function Stable:OpenStockWindow()
    self.visit = nil
    local onEvent = PetStableFrame and PetStableFrame:GetScript("OnEvent")
    if onEvent then
        onEvent(PetStableFrame, "PET_STABLE_SHOW")
    end
end

local function Connect()
    local dc = rawget(_G, "DCAddonProtocol")
    if protocol or not (dc and dc.Opcode and dc.Opcode.Pets) then
        return
    end
    protocol, opcodes = dc, dc.Opcode.Pets
    dc:RegisterHandler(dc.Module.PETS, opcodes.SMSG_STABLE, function(data)
        Stable:OnList(data)
    end)
    dc:RegisterHandler(dc.Module.PETS, opcodes.SMSG_RESULT, function(data)
        Stable:OnResult(data)
    end)
end

local events = CreateFrame("Frame")

-- One at a time: a new one takes the place of the last
local function After(seconds, action)
    local left = seconds
    events:SetScript("OnUpdate", function(self, elapsed)
        left = left - elapsed
        if left <= 0 then
            self:SetScript("OnUpdate", nil)
            action()
        end
    end)
end

events:RegisterEvent("PLAYER_LOGIN")
events:SetScript("OnEvent", function(self, event, unit)
    if event == "PLAYER_LOGIN" then
        local _, class = UnitClass("player")
        if class ~= "HUNTER" then
            return
        end
        Connect()
        Stable:ReplaceStockWindow()
        self:RegisterEvent("PET_STABLE_SHOW")
        self:RegisterEvent("PET_STABLE_CLOSED")
        self:RegisterEvent("UNIT_PET")
        After(FIRST_REQUEST_DELAY, function() Stable:RequestList() end)
    elseif event == "PET_STABLE_SHOW" then
        if Stable.known then
            Stable:Open(UnitGUID("npc"))
        elseif protocol then
            -- A visit right after the login: our window opens with the first list
            Stable.visit = UnitGUID("npc") or ""
            Stable:RequestList()
            After(ANSWER_TIMEOUT, function()
                if Stable.visit then
                    Stable:OpenStockWindow()
                end
            end)
        end
    elseif event == "PET_STABLE_CLOSED" then
        Stable.visit = nil
        if frame and frame:IsShown() and Stable.npc ~= "" then
            frame:Hide()
        end
    elseif event == "UNIT_PET" and unit == "player" and frame and frame:IsShown() and not Stable:IsWaiting() then
        Stable:RequestList()
    end
end)

SLASH_DCPETS1 = "/dcpets"
SlashCmdList["DCPETS"] = function()
    Stable:Toggle()
end
