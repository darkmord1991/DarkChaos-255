-- DC-Collection: "Hide Slot" (transmog appearance 0) for every equipment slot but the weapons.
--   * The first grid cell of each slot is "Hide Slot", with an icon; until 2026-12-26 only head, shoulder,
--     shirt, cloak and tabard had it, without an icon, and a left click did nothing.
--   * A click stages the hidden slot, the slot's right-click menu offers the same, Apply sends appearanceId 0.
--   * A hidden slot is marked on its button, renders empty on the model and can be reset.
--   * Weapons always show: no cell, no menu entry, and no outfit can hide them.
--   * Quick outfits (TransmogModule) keep hidden slots.
dofile("wowsim.lua")
local ROOT = arg and arg[1] or "../"
local pass, fail = 0, 0
local function ok(c, m)
    if c then pass = pass + 1 else fail = fail + 1; print("  FAIL " .. m) end
end

_G.unpack = _G.unpack or table.unpack
_G.loadstring = _G.loadstring or load
math.pow = math.pow or function(a, b) return a ^ b end
_G.UIParent = CreateFrame("Frame")
_G.SlashCmdList = {}
_G.time, _G.date = os.time, os.date
_G.GetLocale = function() return "enUS" end
_G.UnitName = function() return "Tester" end
_G.UnitGUID = function() return "0x123" end
_G.UnitExists = function() return true end
_G.GetRealmName = function() return "DC" end
_G.GetBuildInfo = function() return "3.3.5", "12340", "date", 30300 end
_G.GetAddOnMetadata = function() return "2.0.0" end
_G.IsAddOnLoaded = function() return false end
_G.LoadAddOn = function() return false, 2 end
_G.RegisterAddonMessagePrefix = function() end
_G.InterfaceOptions_AddCategory = function() end
_G.GameTooltip = CreateFrame("Frame")
_G.tinsert, _G.tremove = table.insert, table.remove
_G.strtrim = function(s) return (s:gsub("^%s+", ""):gsub("%s+$", "")) end
_G.strlower = string.lower
_G.hooksecurefunc = function() end
_G.SendAddonMessage = function() end
_G.GetItemInfo = function(id)
    if not id or tonumber(id) == 0 then return nil end
    return "Item " .. id, "link", 4, 200, 1, "Armor", "Cloth", 1, "", "icon" .. id
end
_G.GetItemIcon = function() return nil end
_G.InCombatLockdown = function() return false end
_G.UnitAffectingCombat = function() return false end
_G.UnitClass = function() return "Mage", "MAGE" end
_G.UnitRace = function() return "Human", "Human" end
_G.UnitLevel = function() return 80 end
_G.UnitFactionGroup = function() return "Alliance" end
_G.GetNumCompanions = function() return 0 end
local shift = false
_G.IsShiftKeyDown = function() return shift end
_G.IsAltKeyDown = function() return false end

local INV = { HeadSlot = 1, ShoulderSlot = 3, ShirtSlot = 4, ChestSlot = 5, WaistSlot = 6, LegsSlot = 7, FeetSlot = 8,
    WristSlot = 9, HandsSlot = 10, BackSlot = 15, MainHandSlot = 16, SecondaryHandSlot = 17, RangedSlot = 18,
    TabardSlot = 19 }
_G.GetInventorySlotInfo = function(key) return INV[key], "empty-" .. key end
local worn = {}
for _, slot in pairs(INV) do worn[slot] = 40000 + slot end
_G.GetInventoryItemID = function(_, slot) return worn[slot] end
_G.GetInventoryItemTexture = function(_, slot) return worn[slot] and "icon" .. worn[slot] end

local lastMenu
_G.EasyMenu = function(menu) lastMenu = menu end
local function menuEntry(label)
    for _, entry in ipairs(lastMenu or {}) do
        if entry.text == label then return entry end
    end
end

for _, file in ipairs({ "DCCompat.lua", "DCAddonProtocol.lua", "DCOpcodes.lua" }) do
    dofile(ROOT .. "DC-AddonProtocol/" .. file)
end
for _, file in ipairs({ "Localization.lua", "Core.lua", "Cache.lua", "Protocol.lua", "Modules/TransmogModule.lua",
    "UI/Wardrobe/WardrobeCore.lua", "UI/Wardrobe/WardrobeUI.lua", "UI/Wardrobe/WardrobeItems.lua",
    "UI/Wardrobe/WardrobeOutfits.lua" }) do
    dofile(ROOT .. "DC-Collection/" .. file)
end
local DC = _G.DCCollection
local W = DC.Wardrobe
_G.DCCollectionDB = _G.DCCollectionDB or {}
_G.DCCollectionCharDB = _G.DCCollectionCharDB or {}
DC.Print = function() end
local wished = 0
DC.RequestAddWishlist = function() wished = wished + 1 end
DC.RequestRemoveWishlist = function() wished = wished + 1 end
local sentEntries
DC.ApplyTransmogBatchByEquipmentSlot = function(_, entries) sentEntries = entries end

-- Textures of the stub do not record what these checks read.
local function texture()
    local t = { shown = false }
    t.SetTexture = function(self, path) self.path = path end
    t.SetVertexColor = function(self, r) self.red = r end
    t.Show = function(self) self.shown = true end
    t.Hide = function(self) self.shown = false end
    t.IsShown = function(self) return self.shown end
    return setmetatable(t, { __index = function() return function() end end })
end
local function button()
    local btn = CreateFrame("Button")
    btn.CreateTexture = texture
    for _, name in ipairs({ "icon", "notCollected", "wishOverlay", "selected", "highlight", "transmogApplied" }) do
        btn[name] = texture()
    end
    return btn
end

local frame = CreateFrame("Frame")
frame.gridButtons, frame.slotButtons = {}, {}
for i = 1, 6 do frame.gridButtons[i] = button() end
for i, slotDef in ipairs(W.EQUIPMENT_SLOTS) do
    frame.slotButtons[i] = button()
    frame.slotButtons[i].slotDef = slotDef
end
frame.pageText = CreateFrame("Frame"):CreateTexture()
frame.prevBtn, frame.nextBtn = CreateFrame("Button"), CreateFrame("Button")
W.frame = frame
W.ITEMS_PER_PAGE = 6
W.currentTab = "items"
W.showUncollected = true
W.IsWishlistedTransmog = function() return false end
W.GetSubtypeFilterArgs = function() return -1, "", nil end
W.HasNativeSubtypeFilter = function() return false end
W.SetModelCameraFromSlot = function() end
DC.definitions.transmog = {
    [5001] = { itemId = 5001, displayId = 1001, name = "Cowl", inventoryType = 1, quality = 4 },
    [5002] = { itemId = 5002, displayId = 1002, name = "Robe", inventoryType = 20, quality = 3 },
}

local function buttonOf(key)
    for _, btn in ipairs(frame.slotButtons) do
        if btn.slotDef.key == key then return btn end
    end
end

-- 1. The grid cell, on every slot.
W:RefreshGrid()
ok(not (frame.gridButtons[1].itemData or {}).isHideOption, "without a slot there is no Hide Slot cell")
local WEAPONS = { MainHandSlot = true, SecondaryHandSlot = true, RangedSlot = true }
local armor = 0
for _, slotDef in ipairs(W.EQUIPMENT_SLOTS) do
    W.pending = {}
    W:SelectSlot(slotDef)
    W:RefreshGrid()
    local cell = frame.gridButtons[1]
    if WEAPONS[slotDef.key] then
        ok(not (cell.itemData or {}).isHideOption, slotDef.key .. ": a weapon has no Hide Slot cell")
        W:ShowSlotContextMenu(slotDef)
        ok(lastMenu and menuEntry("Hide This Slot") == nil, slotDef.key .. ": nor the menu entry")
        W:StageHide(INV[slotDef.key] - 1)
        ok(W:CountPendingChanges() == 0, slotDef.key .. ": and cannot be staged as hidden")
    else
        armor = armor + 1
        ok(cell.itemData and cell.itemData.isHideOption, slotDef.key .. ": the first cell is Hide Slot")
        ok(cell.icon.shown and cell.icon.path == W.HIDDEN_SLOT_ICON, slotDef.key .. ": and it has an icon")
        cell._scripts.OnClick(cell, "LeftButton")
        local staged = W.pending[INV[slotDef.key] - 1]
        ok(staged and staged.mode == "hide" and W:CountPendingChanges() == 1, slotDef.key .. ": a left click stages it")
    end
end
ok(armor == 11, "eleven slots can be hidden")
W:SelectSlot(W.EQUIPMENT_SLOTS[1])
W:RefreshGrid()
local cell = frame.gridButtons[1]
W.pending = {}
cell._scripts.OnClick(cell, "RightButton")
ok(W:CountPendingChanges() == 1, "a right click stages it too")
shift = true
cell._scripts.OnClick(cell, "LeftButton")
shift = false
ok(wished == 0, "a shift click does not wish for item 0")
ok(pcall(cell._scripts.OnEnter, cell), "the cell's tooltip needs no item")

-- 2. The slot's own menu, the model and the payload.
W.pending = {}
DC.transmogState, DC.transmogItemIds = {}, {}
local chest, chestButton = INV.ChestSlot - 1, buttonOf("ChestSlot")
W:UpdateSlotButtons()
ok(not chestButton.hiddenMark or not chestButton.hiddenMark.shown, "a shown slot has no mark")
W:ShowSlotContextMenu(chestButton.slotDef)
ok(menuEntry("Hide This Slot") ~= nil, "the slot menu offers Hide This Slot")
menuEntry("Hide This Slot").func()
ok(W:GetEffectiveAppearanceItemId(chest) == nil, "the staged slot renders empty")
ok(chestButton.hiddenMark and chestButton.hiddenMark.shown and chestButton.icon.red < 1, "and its button is marked")
W:ShowSlotContextMenu(chestButton.slotDef)
ok(menuEntry("Hide This Slot") == nil, "a hidden slot does not offer it again")
W:ApplyPendingChanges()
ok(sentEntries and #sentEntries == 1 and sentEntries[1].slot == chest and sentEntries[1].appearanceId == 0
    and sentEntries[1].clear == false, "Apply sends appearance 0 for the slot")

-- 3. After the server's answer.
W.pending = {}
DC.transmogState, DC.transmogItemIds = { [tostring(chest)] = 0 }, { [tostring(chest)] = 0 }
W:UpdateSlotButtons()
ok(W:IsSlotHidden(chest) and chestButton.hiddenMark.shown, "a slot hidden on the server is marked")
ok(chestButton.icon.path == "icon" .. worn[chest + 1], "with the icon of the worn item")
W:ShowSlotContextMenu(chestButton.slotDef)
ok(menuEntry("Reset Appearance") ~= nil, "it can be reset")
menuEntry("Reset Appearance").func()
ok(not W:IsSlotHidden(chest) and not chestButton.hiddenMark.shown and chestButton.icon.red == 1,
    "a staged reset takes the mark away")
W.pending = {}
worn[chest + 1] = nil
W:UpdateSlotButtons()
ok(not chestButton.hiddenMark.shown, "an empty slot has no mark")
W:ShowSlotContextMenu(chestButton.slotDef)
ok(menuEntry("Hide This Slot") == nil, "and nothing to hide")

-- 4. Quick outfits.
DC.transmogState = { [tostring(chest)] = 0, ["0"] = 1001 }
ok(DC:SaveOutfit("bare"), "a quick outfit is saved")
DC.transmogState = { [tostring(chest)] = 1002 }
sentEntries = nil
DC:ApplyOutfit("bare")
local bySlot = {}
for _, entry in ipairs(sentEntries or {}) do bySlot[entry.slot] = entry end
ok(bySlot[chest] and bySlot[chest].appearanceId == 0 and bySlot[chest].clear == false, "applying it hides the slot again")
ok(bySlot[0] and bySlot[0].appearanceId == 1001, "and sets the other slot")

-- 5. A saved or shared outfit.
worn[chest + 1] = 40005
sentEntries = nil
W:LoadOutfit({ name = "from another player", slots = { ChestSlot = 0, MainHandSlot = 0, RangedSlot = 0 } })
ok(sentEntries and #sentEntries == 1 and sentEntries[1].slot == chest and sentEntries[1].appearanceId == 0,
    "an outfit hides the chest, but not the weapons")

print(string.format("RESULT %d passed, %d failed", pass, fail))
os.exit(fail == 0 and 0 or 1)
