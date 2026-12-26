--[[
    DC-Collection UI/Wardrobe/WardrobeCore.lua
    ==========================================

    Wardrobe core: constants, state, shared helpers, slash commands, and events.
    
    Advanced Features:
    - Per-slot camera positioning (race/gender specific)
    - Mouse drag rotation
    - Mouse wheel zoom (0.3x - 3.0x)
    - Ctrl+Click slot to link item
    - Right-click slot for options
    - Enhanced visual feedback and highlighting

    This file is loaded after UI/WardrobeFrame.lua (entrypoint).
]]

local DC = DCCollection
if not DC then return end

local L = DC.L or {}

DC.Wardrobe = DC.Wardrobe or {}
local Wardrobe = DC.Wardrobe

-- ============================================================================
-- UNSAVED CHANGES (WARDROBE LOOK)
-- ============================================================================

function Wardrobe:MarkUnsavedChanges()
    self._unsavedChanges = true
end

function Wardrobe:ClearUnsavedChanges()
    self._unsavedChanges = nil
end

function Wardrobe:_HideImmediate()
    if self.frame then
        self._suppressUnsavedOnHide = true
        self.frame:Hide()
    end
end

function Wardrobe:_EnsureUnsavedChangesPopup()
    if not StaticPopupDialogs or StaticPopupDialogs["DC_WARDROBE_UNSAVED_CHANGES"] then
        return
    end

    StaticPopupDialogs["DC_WARDROBE_UNSAVED_CHANGES"] = {
        text = "You have unsaved changes. Save this look as an outfit?",
        button1 = "Save",
        button2 = "Discard",
        button3 = "Cancel",
        OnAccept = function()
            local action = Wardrobe._pendingUnsavedAction
            Wardrobe._pendingUnsavedAction = nil
            Wardrobe._afterSaveAction = action
            if type(Wardrobe.ShowSaveOutfitDialog) == "function" then
                Wardrobe:ShowSaveOutfitDialog()
            end
        end,
        OnCancel = function()
            local action = Wardrobe._pendingUnsavedAction
            Wardrobe._pendingUnsavedAction = nil
            Wardrobe:ClearUnsavedChanges()
            if action then
                pcall(action)
            end
        end,
        OnAlt = function()
            Wardrobe._pendingUnsavedAction = nil
            Wardrobe._afterSaveAction = nil
        end,
        timeout = 0,
        whileDead = true,
        hideOnEscape = true,
        -- Escape must behave like the Cancel button (button3), not like
        -- "Discard": StaticPopup's escape handling runs OnCancel, which here
        -- discards the changes and executes the pending action.
        noCancelOnEscape = 1,
        preferredIndex = 3,
    }
end

function Wardrobe:ConfirmUnsavedChanges(nextAction)
    if not self._unsavedChanges then
        if nextAction then
            nextAction()
        end
        return
    end

    self:_EnsureUnsavedChangesPopup()
    self._pendingUnsavedAction = nextAction
    StaticPopup_Show("DC_WARDROBE_UNSAVED_CHANGES")
end

-- ============================================================================
-- CONSTANTS / DATA TABLES
-- ============================================================================

Wardrobe.FRAME_WIDTH = 1120
Wardrobe.FRAME_HEIGHT = 720
Wardrobe.MODEL_WIDTH = 250
Wardrobe.SLOT_SIZE = 36
Wardrobe.GRID_ICON_SIZE = 46
Wardrobe.GRID_COLS = 6
Wardrobe.GRID_ROWS = 6
Wardrobe.ITEMS_PER_PAGE = Wardrobe.GRID_COLS * Wardrobe.GRID_ROWS

-- Camera control constants
Wardrobe.CAMERA_ZOOM_MIN = 0.3
Wardrobe.CAMERA_ZOOM_MAX = 3.0
Wardrobe.CAMERA_ZOOM_STEP = 0.1
Wardrobe.CAMERA_ROTATION_SPEED = 0.01
Wardrobe.PREVIEW_IDLE_SEQUENCE = 0
Wardrobe.HIDDEN_SLOT_ICON = "Interface\\Buttons\\UI-GroupLoot-Pass-Up"

Wardrobe.EQUIPMENT_SLOTS = {
    -- Left column (top to bottom)
    { key = "HeadSlot",      label = "Head",      invType = DC.InventoryTypes.HEAD,       side = "left",  row = 1 },
    { key = "ShoulderSlot",  label = "Shoulder",  invType = DC.InventoryTypes.SHOULDER,   side = "left",  row = 2 },
    { key = "BackSlot",      label = "Back",      invType = DC.InventoryTypes.CLOAK,      side = "left",  row = 3 },
    { key = "ChestSlot",     label = "Chest",     invType = DC.InventoryTypes.CHEST,      side = "left",  row = 4 },
    { key = "ShirtSlot",     label = "Shirt",     invType = DC.InventoryTypes.SHIRT,      side = "left",  row = 5 },
    { key = "TabardSlot",    label = "Tabard",    invType = DC.InventoryTypes.TABARD,     side = "left",  row = 6 },
    { key = "WristSlot",     label = "Wrist",     invType = DC.InventoryTypes.WRIST,      side = "left",  row = 7 },

    -- Right column (top to bottom)
    { key = "HandsSlot",     label = "Hands",     invType = DC.InventoryTypes.HANDS,      side = "right", row = 1 },
    { key = "WaistSlot",     label = "Waist",     invType = DC.InventoryTypes.WAIST,      side = "right", row = 2 },
    { key = "LegsSlot",      label = "Legs",      invType = DC.InventoryTypes.LEGS,       side = "right", row = 3 },
    { key = "FeetSlot",      label = "Feet",      invType = DC.InventoryTypes.FEET,       side = "right", row = 4 },

    -- Bottom (weapons)
    { key = "MainHandSlot",      label = "Main Hand", invType = DC.InventoryTypes.WEAPON, side = "bottom", row = 1 },
    { key = "SecondaryHandSlot", label = "Off Hand",  invType = DC.InventoryTypes.SHIELD, side = "bottom", row = 2 },
    { key = "RangedSlot",        label = "Ranged",    invType = DC.InventoryTypes.RANGED, side = "bottom", row = 3 },
}

Wardrobe.SLOT_FILTERS = {
    { label = "Head",      icon = "Interface\\PaperDoll\\UI-PaperDoll-Slot-Head",     invTypes = { [DC.InventoryTypes.HEAD] = true } },
    { label = "Shoulder",  icon = "Interface\\PaperDoll\\UI-PaperDoll-Slot-Shoulder", invTypes = { [DC.InventoryTypes.SHOULDER] = true } },
    { label = "Chest",     icon = "Interface\\PaperDoll\\UI-PaperDoll-Slot-Chest",    invTypes = { [DC.InventoryTypes.CHEST] = true, [DC.InventoryTypes.ROBE] = true } },
    { label = "Shirt",     icon = "Interface\\PaperDoll\\UI-PaperDoll-Slot-Shirt",    invTypes = { [DC.InventoryTypes.SHIRT] = true } },
    { label = "Tabard",    icon = "Interface\\PaperDoll\\UI-PaperDoll-Slot-Tabard",   invTypes = { [DC.InventoryTypes.TABARD] = true } },
    { label = "Wrist",     icon = "Interface\\PaperDoll\\UI-PaperDoll-Slot-Wrists",   invTypes = { [DC.InventoryTypes.WRIST] = true } },
    { label = "Hands",     icon = "Interface\\PaperDoll\\UI-PaperDoll-Slot-Hands",    invTypes = { [DC.InventoryTypes.HANDS] = true } },
    { label = "Waist",     icon = "Interface\\PaperDoll\\UI-PaperDoll-Slot-Waist",    invTypes = { [DC.InventoryTypes.WAIST] = true } },
    { label = "Legs",      icon = "Interface\\PaperDoll\\UI-PaperDoll-Slot-Legs",     invTypes = { [DC.InventoryTypes.LEGS] = true } },
    { label = "Feet",      icon = "Interface\\PaperDoll\\UI-PaperDoll-Slot-Feet",     invTypes = { [DC.InventoryTypes.FEET] = true } },
    { label = "Back",      icon = "Interface\\PaperDoll\\UI-PaperDoll-Slot-Chest",    invTypes = { [DC.InventoryTypes.CLOAK] = true } }, -- Back uses chest icon
    { weapon = true, label = "Main Hand", icon = "Interface\\PaperDoll\\UI-PaperDoll-Slot-MainHand", invTypes = { [DC.InventoryTypes.WEAPON] = true, [DC.InventoryTypes.TWOHWEAPON] = true, [DC.InventoryTypes.WEAPONMAINHAND] = true } }, -- Weapon, 2H, MainHand
    { weapon = true, label = "Off Hand",  icon = "Interface\\PaperDoll\\UI-PaperDoll-Slot-SecondaryHand", invTypes = { [DC.InventoryTypes.WEAPON] = true, [DC.InventoryTypes.SHIELD] = true, [DC.InventoryTypes.TWOHWEAPON] = true, [DC.InventoryTypes.WEAPONOFFHAND] = true, [DC.InventoryTypes.HOLDABLE] = true } }, -- Weapon, Shield, 2H, OffHand, Holdable
    { weapon = true, label = "Ranged",    icon = "Interface\\PaperDoll\\UI-PaperDoll-Slot-Ranged",   invTypes = { [DC.InventoryTypes.RANGED] = true, [DC.InventoryTypes.THROWN] = true, [DC.InventoryTypes.RANGEDRIGHT] = true, [DC.InventoryTypes.RELIC] = true } }, -- Ranged, Thrown, RangedRight, Relic
}

Wardrobe.VISUAL_SLOTS = {
    HeadSlot = 283,
    ShoulderSlot = 287,
    ShirtSlot = 289,
    ChestSlot = 291,
    WaistSlot = 293,
    LegsSlot = 295,
    FeetSlot = 297,
    WristSlot = 299,
    HandsSlot = 301,
    BackSlot = 311,
    MainHandSlot = 313,
    SecondaryHandSlot = 315,
    RangedSlot = 317,
    TabardSlot = 319,
}

-- ============================================================================
-- ARMOR / WEAPON TYPE FILTER
-- ============================================================================
-- Keyed on item_template.class and .subclass. Subclass numbering only means
-- something inside one class (armor 1-4 are cloth/leather/mail/plate, weapon
-- 0-20 are the weapon families), so every option carries both. The native
-- catalog query takes them as optional args 10/11; the Lua fallback filters on
-- the same two fields.

Wardrobe.ITEM_CLASS_WEAPON = 2
Wardrobe.ITEM_CLASS_ARMOR = 4

Wardrobe.SUBTYPE_OPTIONS = {
    cloth    = { text = "Cloth",            class = 4, subclasses = { 1 } },
    leather  = { text = "Leather",          class = 4, subclasses = { 2 } },
    mail     = { text = "Mail",             class = 4, subclasses = { 3 } },
    plate    = { text = "Plate",            class = 4, subclasses = { 4 } },
    misc     = { text = "Miscellaneous",    class = 4, subclasses = { 0 } },
    shield   = { text = "Shield",           class = 4, subclasses = { 6 } },
    holdable = { text = "Held In Off-hand", class = 4, subclasses = { 0 } },
    relic    = { text = "Relic",            class = 4, subclasses = { 7, 8, 9, 10 } },
    axe1h    = { text = "Axe (1H)",         class = 2, subclasses = { 0 } },
    axe2h    = { text = "Axe (2H)",         class = 2, subclasses = { 1 } },
    bow      = { text = "Bow",              class = 2, subclasses = { 2 } },
    gun      = { text = "Gun",              class = 2, subclasses = { 3 } },
    mace1h   = { text = "Mace (1H)",        class = 2, subclasses = { 4 } },
    mace2h   = { text = "Mace (2H)",        class = 2, subclasses = { 5 } },
    polearm  = { text = "Polearm",          class = 2, subclasses = { 6 } },
    sword1h  = { text = "Sword (1H)",       class = 2, subclasses = { 7 } },
    sword2h  = { text = "Sword (2H)",       class = 2, subclasses = { 8 } },
    staff    = { text = "Staff",            class = 2, subclasses = { 10 } },
    fist     = { text = "Fist Weapon",      class = 2, subclasses = { 13 } },
    dagger   = { text = "Dagger",           class = 2, subclasses = { 15 } },
    thrown   = { text = "Thrown",           class = 2, subclasses = { 16 } },
    crossbow = { text = "Crossbow",         class = 2, subclasses = { 18 } },
    wand     = { text = "Wand",             class = 2, subclasses = { 19 } },
}

-- Which options make sense for which slot. Anything not listed gets the armor
-- set, which is the right answer for every wearable slot.
Wardrobe.SUBTYPE_ARMOR_SET = { "cloth", "leather", "mail", "plate", "misc" }

Wardrobe.SUBTYPE_SET_BY_SLOT = {
    ["Main Hand"] = { "axe1h", "axe2h", "sword1h", "sword2h", "mace1h", "mace2h",
                      "dagger", "fist", "polearm", "staff" },
    ["Off Hand"]  = { "shield", "holdable", "axe1h", "sword1h", "mace1h",
                      "dagger", "fist" },
    ["Ranged"]    = { "bow", "gun", "crossbow", "thrown", "wand", "relic" },
}

-- True when the deployed client library honours the itemClass/subclass args and
-- returns class/subclass/itemLevel on each row. Old libraries ignore extra
-- arguments silently, so the alias is the only reliable probe.
function Wardrobe:HasNativeSubtypeFilter()
    return type(QueryDCCollectionTransmogEx2) == "function"
end

-- Option ids valid for the slot filter currently selected.
function Wardrobe:GetSubtypeOptionIdsForCurrentSlot()
    local label = self.selectedSlotFilter and self.selectedSlotFilter.label
    return (label and self.SUBTYPE_SET_BY_SLOT[label]) or self.SUBTYPE_ARMOR_SET
end

-- Drop a subtype selection that does not apply to the newly selected slot
-- (picking "Plate" then switching to Ranged would otherwise show nothing).
-- Returns true when the selection was reset.
function Wardrobe:ResetSubtypeFilterForSlot()
    local current = self.selectedSubtypeFilter
    if not current or current == "all" then
        return false
    end

    for _, optId in ipairs(self:GetSubtypeOptionIdsForCurrentSlot()) do
        if optId == current then
            return false
        end
    end

    self.selectedSubtypeFilter = "all"
    local dropdown = self.frame and self.frame.subtypeDropdown
    if dropdown and UIDropDownMenu_SetText then
        UIDropDownMenu_SetText(dropdown, "All Types")
    end
    return true
end

-- Resolved (itemClass, subclassesCsv, subclassLookup) for the active subtype
-- filter. Returns -1, "" and nil when the filter is off.
function Wardrobe:GetSubtypeFilterArgs()
    local id = self.selectedSubtypeFilter
    if not id or id == "all" then
        return -1, "", nil
    end

    local opt = self.SUBTYPE_OPTIONS[id]
    if not opt then
        return -1, "", nil
    end

    local lookup = {}
    local parts = {}
    for _, sub in ipairs(opt.subclasses or {}) do
        lookup[sub] = true
        parts[#parts + 1] = tostring(sub)
    end

    return opt.class or -1, table.concat(parts, ","), lookup
end

-- ============================================================================
-- STAGED (PENDING) TRANSMOG CHANGES
-- ============================================================================
-- Picking an appearance stages it instead of sending it. The player then sees
-- the whole outfit on the model and commits every slot in one request, which is
-- both fewer round trips and the only way a preview can honestly show what
-- Apply will produce.
--
-- pending[equipmentSlot] = { mode = "item"|"hide"|"clear", displayId, itemId }
--   item  - show this appearance
--   hide  - show nothing in the slot
--   clear - drop the transmog and show the real equipped item again

function Wardrobe:GetPending()
    self.pending = self.pending or {}
    return self.pending
end

function Wardrobe:CountPendingChanges()
    local n = 0
    for _ in pairs(self:GetPending()) do
        n = n + 1
    end
    return n
end

function Wardrobe:HasPendingChanges()
    return next(self:GetPending()) ~= nil
end

function Wardrobe:IsSlotStaged(equipmentSlot)
    return self:GetPending()[equipmentSlot] ~= nil
end

-- Weapons always show: a character fighting with empty hands looks wrong (owner, 2026-12-26).
-- 15 to 17 are main hand, off hand and ranged.
function Wardrobe:CanHideSlot(equipmentSlot)
    return equipmentSlot ~= nil and (equipmentSlot < 15 or equipmentSlot > 17)
end

-- True when the slot shows nothing although an item may be worn in it: staged as
-- hidden, or hidden on the server (state 0) with no other change staged.
function Wardrobe:IsSlotHidden(equipmentSlot)
    if not equipmentSlot then return false end
    local staged = self:GetPending()[equipmentSlot]
    if staged then
        return staged.mode == "hide"
    end
    local state = DC.transmogState or {}
    return tonumber(state[tostring(equipmentSlot)] or state[equipmentSlot]) == 0
end

function Wardrobe:StageAppearance(equipmentSlot, displayId, itemId)
    if not equipmentSlot then return end
    self:GetPending()[equipmentSlot] = {
        mode = "item",
        displayId = tonumber(displayId),
        itemId = tonumber(itemId),
    }
    self:OnPendingChanged()
end

function Wardrobe:StageHide(equipmentSlot)
    if not self:CanHideSlot(equipmentSlot) then return end
    self:GetPending()[equipmentSlot] = { mode = "hide" }
    self:OnPendingChanged()
end

function Wardrobe:StageClear(equipmentSlot)
    if not equipmentSlot then return end
    self:GetPending()[equipmentSlot] = { mode = "clear" }
    self:OnPendingChanged()
end

function Wardrobe:UnstageSlot(equipmentSlot)
    if not equipmentSlot then return end
    local pending = self:GetPending()
    if pending[equipmentSlot] == nil then return end
    pending[equipmentSlot] = nil
    self:OnPendingChanged()
end

function Wardrobe:DiscardPendingChanges()
    if not self:HasPendingChanges() then return end
    self.pending = {}
    self:OnPendingChanged()
end

-- Redraw everything that reflects staged state. Called after any staging edit.
function Wardrobe:OnPendingChanged()
    if self:HasPendingChanges() then
        self:MarkUnsavedChanges()
    end
    if type(self.UpdateModel) == "function" then
        self:UpdateModel()
    end
    if type(self.UpdateSlotButtons) == "function" then
        self:UpdateSlotButtons()
    end
    if type(self.UpdatePendingBar) == "function" then
        self:UpdatePendingBar()
    end
end

-- The appearance a slot should render right now: staged change first, then the
-- transmog the server has applied, then the real equipped item. Returns the
-- itemId to try on, or nil when the slot should render empty (hidden, or no
-- item equipped).
function Wardrobe:GetEffectiveAppearanceItemId(equipmentSlot, unit)
    unit = unit or self.previewUnit or "player"

    -- Staged changes and DC.transmogState both describe the player. Previewing
    -- on someone else's model must show their real gear, not our wardrobe.
    if unit ~= "player" then
        return GetInventoryItemID(unit, equipmentSlot + 1)
    end

    local staged = self:GetPending()[equipmentSlot]
    if staged then
        if staged.mode == "hide" then
            return nil
        end
        if staged.mode == "item" then
            local itemId = staged.itemId
            if not itemId and staged.displayId then
                itemId = self:GetRepresentativeItemIdForDisplayId(staged.displayId)
                staged.itemId = itemId
            end
            if itemId and itemId > 0 then
                return itemId
            end
        end
        -- "clear", or an appearance we cannot resolve, falls through to the
        -- real equipped item below.
        return GetInventoryItemID(unit, equipmentSlot + 1)
    end

    -- The server keeps a slot's look while nothing is equipped there; it shows again with the next item.
    local invSlotId = equipmentSlot + 1
    if not GetInventoryItemID(unit, invSlotId) and not GetInventoryItemTexture(unit, invSlotId) then
        return nil
    end

    -- No staged change: use whatever the server says is applied.
    local state = DC.transmogState or {}
    local slotKey = tostring(equipmentSlot)
    local applied = tonumber(state[slotKey] or state[equipmentSlot])
    if applied then
        if applied == 0 then
            -- Server stores fake_entry 0 for "hide this slot".
            return nil
        end
        local itemIds = DC.transmogItemIds or {}
        local fakeEntry = tonumber(itemIds[equipmentSlot] or itemIds[slotKey])
        if fakeEntry and fakeEntry > 0 then
            return fakeEntry
        end
    end

    return GetInventoryItemID(unit, equipmentSlot + 1)
end

-- Build the batch payload for every staged slot.
function Wardrobe:BuildPendingEntries()
    local entries = {}
    for equipmentSlot, change in pairs(self:GetPending()) do
        if change.mode == "clear" then
            entries[#entries + 1] = { slot = equipmentSlot, clear = true }
        elseif change.mode == "hide" then
            entries[#entries + 1] = { slot = equipmentSlot, appearanceId = 0, clear = false }
        elseif change.displayId and change.displayId > 0 then
            entries[#entries + 1] = {
                slot = equipmentSlot,
                appearanceId = change.displayId,
                clear = false,
            }
        end
    end
    return entries
end

-- ============================================================================
-- STATE DEFAULTS
-- ============================================================================

Wardrobe.currentTab = Wardrobe.currentTab or "items" -- "items", "sets", "community"
Wardrobe.selectedSlot = Wardrobe.selectedSlot or nil
Wardrobe.selectedSlotFilter = Wardrobe.selectedSlotFilter or nil
Wardrobe.selectedQualityFilter = Wardrobe.selectedQualityFilter or -1  -- -1 = all qualities
Wardrobe.selectedSubtypeFilter = Wardrobe.selectedSubtypeFilter or "all"
Wardrobe.pending = Wardrobe.pending or {}
Wardrobe.currentPage = Wardrobe.currentPage or 1
Wardrobe.totalPages = Wardrobe.totalPages or 1
Wardrobe.searchText = Wardrobe.searchText or ""
Wardrobe.sortMode = Wardrobe.sortMode or "default"  -- see Wardrobe.SORT_MODES
-- When true, the items grid renders a live 3D model per cell (each appearance
-- shown on the character) instead of a flat icon. Toggled by the "3D" check.
Wardrobe.gridPreviewMode = Wardrobe.gridPreviewMode or false

function Wardrobe:StabilizePreviewModel(model, sequence)
    if not model then
        return
    end

    local previewSequence = tonumber(sequence)
    if previewSequence == nil then
        previewSequence = tonumber(model._dcPreviewSequence)
    end
    if previewSequence == nil then
        previewSequence = self.PREVIEW_IDLE_SEQUENCE or 0
    end

    model._dcPreviewSequence = previewSequence

    if type(model.SetAnimation) == "function" then
        pcall(function()
            model:SetAnimation(previewSequence)
        end)
    end
end
Wardrobe.appearanceList = Wardrobe.appearanceList or {}
Wardrobe.collectedCount = Wardrobe.collectedCount or 0
Wardrobe.totalCount = Wardrobe.totalCount or 0
Wardrobe.transmogDisabled = Wardrobe.transmogDisabled or false
Wardrobe.spellVisualsDisabled = Wardrobe.spellVisualsDisabled or false
-- Not `x and y or true`: that idiom can never yield a stored `false`.
if Wardrobe.showUncollected == nil then
    Wardrobe.showUncollected = true
end

-- Stub functions to avoid nil-call errors before WardrobeOutfits.lua loads.
-- Real implementations are in WardrobeOutfits.lua.
if type(Wardrobe.UpdateOutfitSlots) ~= "function" then
    function Wardrobe:UpdateOutfitSlots() end
end
if type(Wardrobe.ShowSaveOutfitDialog) ~= "function" then
    function Wardrobe:ShowSaveOutfitDialog() end
end
if type(Wardrobe.LoadOutfit) ~= "function" then
    function Wardrobe:LoadOutfit() end
end

-- Quality filter constants (id == server-side ITEM_QUALITY; -1 = no filter).
-- Each entry is an exact-match filter for a single quality so heirlooms,
-- artifacts, etc. each get their own bucket instead of leaking into "Legendary".
Wardrobe.QUALITY_FILTER_ALL = -1
Wardrobe.QUALITY_FILTERS = {
    { id = -1, text = "All Qualities", color = { r = 1, g = 1, b = 1 } },
    { id = 0,  text = "Poor",      color = { r = 0.62, g = 0.62, b = 0.62 } }, -- Grey
    { id = 1,  text = "Common",    color = { r = 1, g = 1, b = 1 } },          -- White
    { id = 2,  text = "Uncommon",  color = { r = 0.12, g = 1, b = 0 } },       -- Green
    { id = 3,  text = "Rare",      color = { r = 0, g = 0.44, b = 0.87 } },    -- Blue
    { id = 4,  text = "Epic",      color = { r = 0.64, g = 0.21, b = 0.93 } }, -- Purple
    { id = 5,  text = "Legendary", color = { r = 1, g = 0.5, b = 0 } },        -- Orange
    { id = 6,  text = "Artifact",  color = { r = 0.9, g = 0.8, b = 0.5 } },    -- Gold
    { id = 7,  text = "Heirloom",  color = { r = 0.9, g = 0.8, b = 0.5 } },    -- Light gold
}

-- Expansion filter for the Items grid. Stock 3.3.5a item entries end at
-- 56806; the retail downport pipeline keeps original retail entry ids, so
-- every downported (Cata and later) appearance item sits above this bound.
Wardrobe.WOTLK_MAX_ITEM_ID = 56806
-- Appearance shells imported from the Ascension client (retroport_tools/_asc_items, 2026-11-29) own the item band
-- 360000-399999 (14,876 items 360000-374875). The native query takes one item id range, so "WotLK+ (Downports)"
-- cannot cut this band out of the middle and keeps listing it; "Ascension" lists only the band.
Wardrobe.ASCENSION_ITEM_MIN = 360000
Wardrobe.ASCENSION_ITEM_MAX = 399999
-- "Forever" lists the looks of the World of Warcraft Forever items, including looks that older items share. Their
-- item ids lie between those of other downports, so it goes by the look list in Data/ForeverAppearances.lua instead of
-- an item id range. The other options keep listing these looks as well.
Wardrobe.EXPANSION_FILTERS = {
    { id = "all",       text = "All Expansions" },
    { id = "classic",   text = "Classic - WotLK" },
    { id = "wotlkplus", text = "WotLK+ (Downports)" },
    { id = "ascension", text = "Ascension" },
    { id = "forever",   text = "Forever" },
}

-- Sort modes for the "Order By" button (Items/Sets grid).
-- "default" preserves the legacy behavior (collected first, then name A-Z).
Wardrobe.SORT_MODES = {
    { id = "default",      text = "Default (Collected, Name)" },
    { id = "name",         text = "Name (A-Z)" },
    { id = "quality",      text = "Quality (High to Low)" },
    { id = "itemId",       text = "Item ID" },
    { id = "collected",    text = "Collected First" },
    { id = "uncollected",  text = "Uncollected First" },
}

function Wardrobe:GetSortModeText(id)
    for _, mode in ipairs(self.SORT_MODES) do
        if mode.id == id then
            return mode.text
        end
    end
    return "Order By"
end

-- ============================================================================
-- SHARED HELPERS
-- ============================================================================

function Wardrobe:SafeGetText(key, fallback)
    if L and L[key] and L[key] ~= "" then
        return L[key]
    end
    return fallback
end

-- Resolve equipment-slot occupancy in a way that also handles DarkChaos
-- item-upgrade clones (e.g. 50736/50737). Those items equip and render normally,
-- but the client cannot resolve their entry: GetInventoryItemID and
-- GetInventoryItemLink both return nil, while GetInventoryItemTexture still
-- returns the item's icon (which is how Blizzard's own paperdoll draws them).
-- Detect occupancy from the texture so such items are not misreported as empty.
-- Returns: invSlotId (or nil), occupied (bool), itemId (number|nil), texture (string|nil)
function Wardrobe:GetSlotOccupancy(slotKey)
    local invSlotId = GetInventorySlotInfo(slotKey)
    if not invSlotId then
        return nil, false, nil, nil
    end
    local itemId = GetInventoryItemID("player", invSlotId)
    local texture = GetInventoryItemTexture("player", invSlotId)
    local occupied = (itemId ~= nil) or (texture ~= nil)
    return invSlotId, occupied, itemId, texture
end

function Wardrobe:GetSlotIcon(slotKey)
    local invSlotId, textureName = GetInventorySlotInfo(slotKey)
    if invSlotId then
        local itemId = GetInventoryItemID("player", invSlotId)
        if itemId then
            local _, _, _, _, _, _, _, _, _, texture = GetItemInfo(itemId)
            if texture then
                return texture
            end
        end
        -- Upgrade-clone items have no resolvable entry but the client still
        -- exposes their icon via GetInventoryItemTexture.
        local invTexture = GetInventoryItemTexture("player", invSlotId)
        if invTexture then
            return invTexture
        end
        -- Return the default slot texture if no item is equipped
        if textureName then
            return textureName
        end
    end
    return "Interface\\Icons\\INV_Misc_QuestionMark"
end

function Wardrobe:GetTransmogDefinitionsLoadedCount()
    if not DC then
        return 0
    end

    if type(DC.HasNativeTransmogCatalog) == "function" and
       DC:HasNativeTransmogCatalog() then
        return tonumber(DC._transmogDefTotal) or 0
    end

    local defs = DC._transmogDefinitions
    if type(defs) ~= "table" then
        defs = (DC.definitions and DC.definitions.transmog) or nil
    end

    if type(DC.TableCount) == "function" and type(defs) == "table" then
        return DC:TableCount(defs)
    end

    if type(defs) == "table" then
        local c = 0
        for _ in pairs(defs) do c = c + 1 end
        return c
    end

    return 0
end

function Wardrobe:GetTransmogDefinitionsTotalCount()
    if not DC then
        return nil
    end

    local total = tonumber(DC._transmogDefTotal)
    if total and total > 0 then
        return total
    end

    local statsTotal = DC.stats and DC.stats.transmog and (DC.stats.transmog.total or DC.stats.transmog.count)
    statsTotal = tonumber(statsTotal)
    if statsTotal and statsTotal > 0 then
        return statsTotal
    end

    return nil
end

function Wardrobe:UpdateTransmogLoadingProgressUI(forceShow)
    local bar, text
    local usingMainFrameBar = false
    if DC and DC.MainFrame and DC.MainFrame.topLoadBar and DC.MainFrame.topLoadText then
        bar, text = DC.MainFrame.topLoadBar, DC.MainFrame.topLoadText
        usingMainFrameBar = true
    elseif self.frame and self.frame.loadBar and self.frame.loadText then
        bar, text = self.frame.loadBar, self.frame.loadText
    else
        return
    end

    if not DC then
        bar:Hide()
        return
    end

    if type(DC.GetSyncProgressSnapshot) == "function" and type(DC.RefreshSyncProgressUI) == "function" then
        local snapshot = DC:GetSyncProgressSnapshot()
        if snapshot and snapshot.active then
            DC:RefreshSyncProgressUI(true)
            return
        end
    end

    local pending = DC._transmogPagingDelayFrame and DC._transmogPagingDelayFrame.pendingRequest
    local isLoading = (DC._transmogDefLoading and true or false) or (pending and true or false)

    -- When rendering into the main collection frame, show this bar only on
    -- wardrobe/transmog contexts to avoid implying mount/pet sync is in progress.
    if usingMainFrameBar and not forceShow then
        local activeTab = DC and DC.activeTab or nil
        if activeTab ~= "wardrobe" and activeTab ~= "transmog" then
            bar:Hide()
            return
        end
    end

    if not isLoading and not forceShow then
        bar:Hide()
        return
    end

    local loaded = self:GetTransmogDefinitionsLoadedCount()
    local total = self:GetTransmogDefinitionsTotalCount()

    bar:Show()

    if total and total > 0 then
        if loaded > total then
            total = loaded
        end
        bar:SetMinMaxValues(0, total)
        bar:SetValue(math.min(loaded, total))
        local pct = math.floor((loaded / total) * 100)
        text:SetText(string.format("Appearances Sync: %d/%d (%d%%)", loaded, total, pct))
    else
        bar:SetMinMaxValues(0, math.max(loaded, 1))
        bar:SetValue(math.max(loaded, 1))
        text:SetText(string.format("Appearances Sync: %d (total unknown)", loaded))
    end
end

function Wardrobe:IsAppearanceCollected(itemId)
    if not DC or not DC.collections or not DC.collections.transmog then
        return false
    end
    return DC.collections.transmog[itemId] ~= nil
end

-- Unfiltered collected/total counts straight from the native (DLL) catalog —
-- the same source the Wardrobe grid itself queries. The "My Collection"
-- overview card uses this (when available) instead of the server's
-- dc_collection_items/dc_collection_definitions tally, which can drift out
-- of sync with the DLL catalog and show a different number than what the
-- Wardrobe tab actually displays.
function Wardrobe:GetOverviewStats()
    if not (DC and type(DC.HasNativeTransmogCatalog) == "function" and
        DC:HasNativeTransmogCatalog() and type(QueryDCCollectionTransmog) == "function") then
        return nil
    end

    if type(DC._SyncNativeTransmogCollected) == "function" then
        DC:_SyncNativeTransmogCollected(false)
    end

    -- invCsv="", quality=-1, search="", showUncollected=1, sortMode="default",
    -- offset=0, need=1 (just enough to force a full scan without building a page),
    -- expMin/expMax=0 (unbounded) -> counts the whole catalog, ignoring whatever
    -- slot/quality/expansion filter the Wardrobe UI currently has selected.
    local ok, _, total, collected = pcall(QueryDCCollectionTransmog,
        "", -1, "", 1, "default", 0, 1, 0, 0)
    if not ok then
        return nil
    end

    total = tonumber(total) or 0
    if total <= 0 then
        return nil
    end

    return { collected = tonumber(collected) or 0, total = total }
end

-- Clear the itemId -> displayId cache. Call this when definitions are reloaded.
function Wardrobe:ClearItemIdToDisplayIdCache()
    self.itemIdToDisplayId = nil
    self.itemIdToDisplayIdBuilt = nil
end

function Wardrobe:GetAppearanceDisplayIdForItemId(itemId)
    if not itemId or itemId == 0 or not DC then
        return nil
    end

    self.itemIdToDisplayId = self.itemIdToDisplayId or {}
    if self.itemIdToDisplayId[itemId] ~= nil then
        return self.itemIdToDisplayId[itemId]
    end

    -- Native catalog: resolve directly from the DLL (O(1)); never build the
    -- full reverse map in Lua.
    if type(DC.HasNativeTransmogCatalog) == "function" and
       DC:HasNativeTransmogCatalog() then
        if type(GetDCCollectionTransmogByItemId) == "function" then
            local ok, row = pcall(GetDCCollectionTransmogByItemId, itemId)
            if ok and type(row) == "table" then
                local displayId = tonumber(row.displayId)
                if displayId and displayId > 0 then
                    self.itemIdToDisplayId[itemId] = displayId
                    return displayId
                end
            end
        end
        return nil
    end

    -- Helper to unpack a packed definition string if needed
    local function UnpackDefIfNeeded(id, rawDef)
        if type(rawDef) == "table" then
            return rawDef
        elseif type(rawDef) == "string" then
            -- Definitions are stored as packed strings to save memory.
            -- Use DC:_GetUnpackedTransmogDefinition if available (uses LRU cache).
            if DC and type(DC._GetUnpackedTransmogDefinition) == "function" then
                return DC:_GetUnpackedTransmogDefinition(id, rawDef)
            end
            -- Fallback: parse inline using DC:ParsePackedTransmogDefinition
            if DC and type(DC.ParsePackedTransmogDefinition) == "function" then
                local name, icon, quality, displayId, invType, class, subclass, visualSlot, defItemId, spellId, itemIdsTotal, itemIdsStr = DC:ParsePackedTransmogDefinition(rawDef)
                local itemIds = nil
                if itemIdsStr and itemIdsStr ~= "" then
                    itemIds = { strsplit(",", itemIdsStr) }
                    for i = 1, #itemIds do
                        itemIds[i] = tonumber(itemIds[i]) or itemIds[i]
                    end
                end
                return {
                    displayId = tonumber(displayId),
                    itemId = tonumber(defItemId),
                    itemIds = itemIds,
                }
            end
        end
        return nil
    end

    local function ExtractDisplayId(def)
        if type(def) ~= "table" then
            return nil
        end
        local displayId = def.displayId or def.displayID or def.display_id or def.itemDisplayId
            or def.appearanceId or def.appearance_id
        if type(displayId) == "string" then
            displayId = tonumber(displayId)
        end
        return displayId
    end

    -- Fast path: some servers key definitions by itemId.
    local defs = DC.definitions and DC.definitions.transmog
    if type(defs) == "table" then
        local directRaw = defs[itemId]
        if directRaw then
            local directDef = UnpackDefIfNeeded(itemId, directRaw)
            local direct = ExtractDisplayId(directDef)
            if direct and direct > 0 then
                self.itemIdToDisplayId[itemId] = direct
                return direct
            end
        end

        -- Build a reverse map once from defs (itemId -> displayId)
        -- This handles both the canonical itemId and the itemIds array.
        if not self.itemIdToDisplayIdBuilt then
            for defId, rawDef in pairs(defs) do
                local def = UnpackDefIfNeeded(defId, rawDef)
                if type(def) == "table" then
                    local displayId = ExtractDisplayId(def)
                    if displayId and displayId > 0 then
                        -- Map the canonical itemId
                        local sourceItemId = def.itemId or def.item_id or def.entryId or def.entry_id
                        if type(sourceItemId) == "string" then
                            sourceItemId = tonumber(sourceItemId)
                        end
                        if sourceItemId then
                            self.itemIdToDisplayId[sourceItemId] = displayId
                        end

                        -- Map all itemIds in the array (server sends itemIds[] with all entries sharing this displayId)
                        local itemIdsArray = def.itemIds or def.item_ids
                        if type(itemIdsArray) == "table" then
                            for _, arrItemId in ipairs(itemIdsArray) do
                                local numId = tonumber(arrItemId)
                                if numId then
                                    self.itemIdToDisplayId[numId] = displayId
                                end
                            end
                        end
                    end
                end
            end
            self.itemIdToDisplayIdBuilt = true

            -- Debug: report how many itemId->displayId mappings were built
            if DC and type(DC.Debug) == "function" then
                local count = 0
                for _ in pairs(self.itemIdToDisplayId) do count = count + 1 end
                DC:Debug("[Wardrobe] Built itemId->displayId map: " .. count .. " entries")
            end
        end
    end

    return self.itemIdToDisplayId[itemId]
end

function Wardrobe:IsWishlistedTransmog(itemId)
    if not itemId or not DC or type(DC.wishlist) ~= "table" then
        return false
    end

    local transmogTypeId = nil
    if type(DC.GetTypeIdFromName) == "function" then
        transmogTypeId = DC:GetTypeIdFromName("transmog")
    end

    local firstItem = DC.wishlist[1] and (DC.wishlist[1].entryId or DC.wishlist[1].entry_id or DC.wishlist[1].itemId or DC.wishlist[1].item_id) or 0
    local lastItem = DC.wishlist[#DC.wishlist] and (DC.wishlist[#DC.wishlist].entryId or DC.wishlist[#DC.wishlist].entry_id or DC.wishlist[#DC.wishlist].itemId or DC.wishlist[#DC.wishlist].item_id) or 0
    local currentHash = #DC.wishlist .. "_" .. tostring(firstItem) .. "_" .. tostring(lastItem) .. "_" .. tostring(DC.wishlist)

    if not self.wishlistCache or self.wishlistCacheHash ~= currentHash then
        self.wishlistCache = {}
        for _, wish in ipairs(DC.wishlist) do
            if type(wish) == "table" then
                local wishEntry = tonumber(wish.entryId or wish.entry_id or wish.itemId or wish.item_id) or (wish.entryId or wish.entry_id or wish.itemId or wish.item_id)
                if wishEntry then
                    if transmogTypeId == nil then
                        self.wishlistCache[wishEntry] = true
                    else
                        local wishType = wish.type or wish.typeId or wish.type_id
                        if wishType == nil or tonumber(wishType) == tonumber(transmogTypeId) then
                            self.wishlistCache[wishEntry] = true
                        end
                    end
                end
            end
        end
        self.wishlistCacheHash = currentHash
    end

    return self.wishlistCache[itemId] == true
end

function Wardrobe:HookItemTooltip()
    if self.tooltipHooked then return end

    if DC and DC.RequestCollectedAppearances then
        local ownedStateCurrent = type(DC.HasCurrentTransmogOwnedState) == "function"
            and DC:HasCurrentTransmogOwnedState()
        if not ownedStateCurrent then
            DC:RequestCollectedAppearances()
        end
    end

    local function TooltipHasLine(tooltip, text)
        local name = tooltip and tooltip.GetName and tooltip:GetName()
        if not name then return false end

        for i = 1, 30 do
            local left = _G[name .. "TextLeft" .. i]
            if left then
                local t = left:GetText()
                if t == text then
                    return true
                end
            end
        end

        return false
    end

    local function AddCollectedLine(tooltip, itemId)
        if not itemId or itemId == 0 then return end

        local displayId = self:GetAppearanceDisplayIdForItemId(itemId)

        local collected = false
        
        -- Method 1: Check server-provided collected appearances (keyed by displayId)
        if displayId and displayId > 0 and DC and DC.IsAppearanceCollected then
            collected = DC:IsAppearanceCollected(displayId) and true or false
        end

        -- Method 2: Check local transmog collection cache (keyed by displayId)
        if not collected and DC and DC.collections and DC.collections.transmog and displayId then
            collected = DC.collections.transmog[displayId] ~= nil
        end

        -- Method 3: Check local transmog collection cache (keyed by itemId - legacy)
        if not collected and DC and DC.collections and DC.collections.transmog then
            collected = DC.collections.transmog[itemId] ~= nil
        end

        -- Method 4: Check via Wardrobe helper (also keyed by itemId)
        if not collected then
            collected = self:IsAppearanceCollected(itemId)
        end

        if collected then
            local text = "Appearance collected"
            if not TooltipHasLine(tooltip, text) then
                tooltip:AddLine(" ")
                tooltip:AddLine(text, 0.1, 1, 0.1)
                tooltip:Show()
            end
        end
    end

    GameTooltip:HookScript("OnTooltipSetItem", function(tip)
        local _, itemLink = tip:GetItem()
        if itemLink then
            local itemId = tonumber(string.match(itemLink, "item:(%d+)"))
            AddCollectedLine(tip, itemId)
        end
    end)

    if ItemRefTooltip then
        ItemRefTooltip:HookScript("OnTooltipSetItem", function(tip)
            local _, itemLink = tip:GetItem()
            if itemLink then
                local itemId = tonumber(string.match(itemLink, "item:(%d+)"))
                AddCollectedLine(tip, itemId)
            end
        end)
    end

    self.tooltipHooked = true
end

-- ============================================================================
-- SHOW / HIDE
-- ============================================================================

-- Called by DC:HandleEnchantVisuals once the server answers. The choices only surface in the
-- slot right-click menu, which is rebuilt each time it opens, so there is nothing to redraw
-- unless the model is showing a weapon whose glow just changed.
function Wardrobe:OnEnchantVisualsUpdated()
    if not self.frame or not self.frame:IsShown() then
        return
    end

    if type(self.UpdateModel) == "function" then
        pcall(function() self:UpdateModel() end)
    end
end

function Wardrobe:RequestTransmogStateDebounced(reason)
    if not DC or type(DC.RequestTransmogState) ~= "function" then
        return
    end

    self._transmogStateDebouncePending = true
    self._transmogStateDebounceReason = reason

    if self._transmogStateDebounceActive then
        return
    end
    self._transmogStateDebounceActive = true

    local function fire()
        self._transmogStateDebounceActive = nil
        if not self._transmogStateDebouncePending then
            return
        end
        self._transmogStateDebouncePending = nil
        DC:RequestTransmogState()

        -- Piggyback the enchant-glow state on the same refresh so the slot context
        -- menu always has an up-to-date list without its own timer.
        if type(DC.RequestEnchantVisuals) == "function" then
            DC:RequestEnchantVisuals()
        end
    end

    if C_Timer and type(C_Timer.After) == "function" then
        C_Timer.After(0.20, fire)
        return
    end

    -- Fallback for environments without C_Timer.
    local f = self._transmogStateDebounceFrame
    if not f then
        f = CreateFrame("Frame")
        self._transmogStateDebounceFrame = f
    end
    f.elapsed = 0
    f:Show()
    f:SetScript("OnUpdate", function(frame, elapsed)
        frame.elapsed = (frame.elapsed or 0) + (elapsed or 0)
        if frame.elapsed < 0.20 then
            return
        end
        frame:Hide()
        frame:SetScript("OnUpdate", nil)
        fire()
    end)
end

function Wardrobe:RequestDataRefreshDebounced(reason)
    if not (self.frame and self.frame:IsShown()) then
        return
    end

    self._dataRefreshDebouncePending = true
    self._dataRefreshDebounceReason = reason

    if self._dataRefreshDebounceActive then
        return
    end
    self._dataRefreshDebounceActive = true

    local function fire()
        self._dataRefreshDebounceActive = nil
        if not self._dataRefreshDebouncePending then
            return
        end

        local refreshReason = self._dataRefreshDebounceReason
        self._dataRefreshDebouncePending = nil
        self._dataRefreshDebounceReason = nil

        if not (self.frame and self.frame:IsShown()) then
            return
        end

        if refreshReason == "definitions_transmog" and DC and DC._transmogDefLoading then
            return
        end

        if self.currentTab == "sets" then
            if type(self.RefreshSetsGrid) == "function" then
                self:RefreshSetsGrid()
            end
            return
        end

        if not self.currentTab or self.currentTab == "items" then
            if type(self.RefreshGrid) == "function" then
                self:RefreshGrid()
            end
        end
    end

    if C_Timer and type(C_Timer.After) == "function" then
        C_Timer.After(0.20, fire)
        return
    end

    local f = self._dataRefreshDebounceFrame
    if not f then
        f = CreateFrame("Frame")
        self._dataRefreshDebounceFrame = f
    end
    f.elapsed = 0
    f:Show()
    f:SetScript("OnUpdate", function(frame, elapsed)
        frame.elapsed = (frame.elapsed or 0) + (elapsed or 0)
        if frame.elapsed < 0.20 then
            return
        end
        frame:Hide()
        frame:SetScript("OnUpdate", nil)
        fire()
    end)
end

function Wardrobe:Show()
    local frame = self:CreateFrame()
    if not frame then return end

    -- Embedded, the wardrobe is a page of the main window.
    if self.isEmbedded then
        DC:OpenTab("wardrobe")
        return
    end

    if DC.MainFrame and DC.MainFrame:IsShown() then
        local point, relativeTo, relativePoint, xOfs, yOfs = DC.MainFrame:GetPoint()
        if point then
            frame:ClearAllPoints()
            frame:SetPoint(point, relativeTo, relativePoint, xOfs, yOfs)
        end
        DC.MainFrame:Hide()
    end

    if DC and type(DC.ApplyCollectionDataFeaturePolicies) == "function" then
        DC:ApplyCollectionDataFeaturePolicies()
    end

    -- Only request definitions on first open or if explicitly refreshing
    if not Wardrobe.definitionsLoaded and DC and DC.RequestDefinitions then
        Wardrobe.definitionsLoaded = true
        -- Definitions changed/loaded: invalidate any cached randomizer pools.
        self.collectedCache = nil
        DC:RequestDefinitions("transmog")
        DC:RequestDefinitions("itemSets")
    end
    if DC and DC.RequestCollection then
        DC:RequestCollection("transmog")
    end
    self:RequestTransmogStateDebounced("show")
    if DC and DC.RequestWishlist then
        DC:RequestWishlist()
    end

    if frame.model then
        frame.model:SetUnit("player")
        frame.model:SetFacing(0)
    end

    self:SelectTab("items")

    self:UpdateSlotButtons()
    self:UpdateOutfitSlots()

    frame:Show()
end

function Wardrobe:ShowEmbedded(host)
    local frame = self:CreateFrame()
    if not frame then return end

    if type(self.SetEmbeddedMode) == "function" then
        self:SetEmbeddedMode(true, host)
    else
        if host then
            frame:SetParent(host)
            frame:ClearAllPoints()
            frame:SetAllPoints(host)
        end
    end

    if DC and type(DC.ApplyCollectionDataFeaturePolicies) == "function" then
        DC:ApplyCollectionDataFeaturePolicies()
    end

    -- Only request definitions on first open or if explicitly refreshing
    if not Wardrobe.definitionsLoaded and DC and DC.RequestDefinitions then
        Wardrobe.definitionsLoaded = true
        -- Definitions changed/loaded: invalidate any cached randomizer pools.
        self.collectedCache = nil
        DC:RequestDefinitions("transmog")
        DC:RequestDefinitions("itemSets")
    end
    if DC and DC.RequestCollection then
        DC:RequestCollection("transmog")
    end
    self:RequestTransmogStateDebounced("show_embedded")
    if DC and DC.RequestWishlist then
        DC:RequestWishlist()
    end

    if frame.model then
        frame.model:SetUnit("player")
        frame.model:SetFacing(0)
    end

    self:SelectTab("items")
    self:UpdateSlotButtons()
    self:UpdateOutfitSlots()

    frame:Show()
end

function Wardrobe:Hide()
    if not self.frame then
        return
    end

    if self._unsavedChanges then
        self:ConfirmUnsavedChanges(function()
            Wardrobe:_HideImmediate()
        end)
        return
    end

    self:_HideImmediate()
end

function Wardrobe:CancelRefresh()
    if not self.isRefreshing then return end
    
    self.isRefreshing = false
    
    -- Stop paging
    if DC and DC._transmogPagingDelayFrame then
        DC._transmogPagingDelayFrame:Hide()
        DC._transmogPagingDelayFrame.pendingRequest = nil
    end
    
    DC._transmogDefLoading = nil
    
    -- Update UI
    if self.frame and self.frame.refreshBtn then
        if type(self.UpdateRefreshButtonForTab) == "function" then
            self:UpdateRefreshButtonForTab()
        else
            self.frame.refreshBtn:SetText("Refresh Data")
        end
        self.frame.refreshBtn:Enable()
    end
    
    if self.frame and self.frame.refreshStatus then
        self.frame.refreshStatus:SetText("Cancelled")
        C_Timer.After(2, function()
            if self.frame and self.frame.refreshStatus then
                self.frame.refreshStatus:Hide()
            end
        end)
    end

    if type(self.UpdateTransmogLoadingProgressUI) == "function" then
        self:UpdateTransmogLoadingProgressUI(false)
    end

    -- Ensure the protocol isn't left in an "inflight" stuck state if the server never replied.
    if DC and type(DC.AbortTransmogDefinitionsPaging) == "function" then
        -- If we cancel, do not allow a later offset=0 response to wipe cached defs.
        DC._transmogClearOnFirstPage = nil
        DC:AbortTransmogDefinitionsPaging("wardrobe_cancel")
    end
    
    DC:Print("[Wardrobe] Refresh cancelled")
    
    -- Refresh grid with whatever we have
    self:RefreshGrid()
end

function Wardrobe:RefreshTransmogDefinitions()
    if not DC then return end

    -- Any refresh potentially changes definitions; invalidate randomizer pools.
    self.collectedCache = nil

    if type(DC.BootstrapLocalCollectionCDBC) == "function" then
        DC:BootstrapLocalCollectionCDBC(true)
    end

    if type(DC.ApplyCollectionDataFeaturePolicies) == "function" then
        DC:ApplyCollectionDataFeaturePolicies()
    end

    if type(DC.GetCollectionDataFeaturePolicy) == "function" then
        local policy = DC:GetCollectionDataFeaturePolicy("transmog")
        if type(policy) == "table" and
           (policy.state == "DISABLED_STALE_CLIENT_DATA" or
            policy.state == "DISABLED_UNSUPPORTED_CLIENT") then
            self.isRefreshing = false
            self.definitionsLoaded = false
            DC.definitionsLoaded = false
            if self.frame and self.frame.refreshBtn then
                if type(self.UpdateRefreshButtonForTab) == "function" then
                    self:UpdateRefreshButtonForTab()
                else
                    self.frame.refreshBtn:SetText("Refresh Data")
                    self.frame.refreshBtn:Enable()
                end
            end
            if self.frame and self.frame.refreshStatus then
                self.frame.refreshStatus:SetText(
                    "Transmog static data disabled for this client")
                self.frame.refreshStatus:Show()
            end
            if type(self.UpdateTransmogLoadingProgressUI) == "function" then
                self:UpdateTransmogLoadingProgressUI(false)
            end
            return
        end
    end

    if type(DC.HasLocalCollectionDefinitions) == "function" and
       DC:HasLocalCollectionDefinitions("transmog") then
        self.isRefreshing = false
        self.definitionsLoaded = true
        DC.definitionsLoaded = true

        if type(self.ClearItemIdToDisplayIdCache) == "function" then
            self:ClearItemIdToDisplayIdCache()
        end

        if self.frame and self.frame.refreshBtn then
            if type(self.UpdateRefreshButtonForTab) == "function" then
                self:UpdateRefreshButtonForTab()
                self.frame.refreshBtn:Enable()
            else
                self.frame.refreshBtn:SetText("Refresh Data")
                self.frame.refreshBtn:Enable()
            end
        end

        if self.frame and self.frame.refreshStatus then
            self.frame.refreshStatus:SetText("Using local static transmog definitions")
            self.frame.refreshStatus:Show()
            C_Timer.After(3, function()
                if Wardrobe.frame and Wardrobe.frame.refreshStatus and not Wardrobe.isRefreshing then
                    Wardrobe.frame.refreshStatus:Hide()
                end
            end)
        end

        if type(self.UpdateTransmogLoadingProgressUI) == "function" then
            self:UpdateTransmogLoadingProgressUI(false)
        end

        self:RefreshGrid()
        return
    end
    
    -- Set refreshing flag
    self.isRefreshing = true
    
    -- Mark that we're doing a manual refresh
    self.definitionsLoaded = true  -- Keep this true to prevent auto-reload on open
    
    -- Update UI
    if self.frame and self.frame.refreshBtn then
        self.frame.refreshBtn:SetText("Cancel")
        self.frame.refreshBtn:Enable()
    end
    
    if self.frame and self.frame.refreshStatus then
        self.frame.refreshStatus:SetText("Starting refresh...")
        self.frame.refreshStatus:Show()
    end

    if type(self.UpdateTransmogLoadingProgressUI) == "function" then
        self:UpdateTransmogLoadingProgressUI(true)
    end
    
    -- IMPORTANT: do NOT wipe local transmog definitions immediately.
    -- If the server doesn't reply, wiping here leaves the user with an empty wardrobe and
    -- can make refresh look "broken".
    -- Instead, request a forced re-download and wipe in-place only when the first page arrives.
    DC._transmogClearOnFirstPage = true
    
    -- Reset any stuck paging/inflight state before requesting.
    if type(DC.AbortTransmogDefinitionsPaging) == "function" then
        DC:AbortTransmogDefinitionsPaging("wardrobe_refresh")
    else
        -- Best-effort fallback.
        DC._transmogDefLoading = nil
        if DC._transmogPagingDelayFrame then
            DC._transmogPagingDelayFrame:Hide()
            DC._transmogPagingDelayFrame.pendingRequest = nil
        end
    end
    
    -- Request fresh data from server.
    -- Force: do NOT send syncVersion here; otherwise server may reply upToDate=true and send nothing,
    -- which looks like a stuck refresh after we just cleared the local cache.
    DC:Print("[Wardrobe] Refreshing transmog definitions from server...")
    local sent = DC:RequestDefinitions("transmog", 0)
    
    -- Set up completion handler (reuse one watcher frame across refreshes;
    -- frames are never garbage-collected).
    self._refreshCheckFrame = self._refreshCheckFrame or CreateFrame("Frame")
    local checkFrame = self._refreshCheckFrame
    checkFrame:Show()
    checkFrame.elapsed = 0
    checkFrame.lastCount = 0
    checkFrame.stableChecks = 0
    checkFrame.totalTime = 0
    checkFrame.maxWaitNoData = 45    -- seconds until we retry if NOTHING arrives
    checkFrame.maxWaitAfterData = 120 -- seconds before we stop waiting but keep background paging
    checkFrame.gotAny = false
    checkFrame.retryCount = 0
    checkFrame.maxRetries = 3
    checkFrame.nextRetryAt = 12
    
    checkFrame:SetScript("OnUpdate", function(frame, elapsed)
        if not Wardrobe.isRefreshing then
            frame:Hide()
            return
        end
        
        frame.elapsed = frame.elapsed + elapsed
        frame.totalTime = frame.totalTime + elapsed

        -- If the initial request couldn't be sent (e.g., protocol not ready), retry periodically.
        if sent == false and frame.totalTime >= frame.nextRetryAt and not frame.gotAny then
            frame.retryCount = frame.retryCount + 1
            frame.nextRetryAt = frame.nextRetryAt + 12
            if type(DC.AbortTransmogDefinitionsPaging) == "function" then
                DC:AbortTransmogDefinitionsPaging("wardrobe_retry_no_send")
            end
            sent = DC:RequestDefinitions("transmog", 0)
        end
        
        -- No-data retry: if nothing arrives for a while, the request may have been dropped.
        -- Abort any stuck inflight state and resend (limited retries).
        if not frame.gotAny and frame.totalTime >= (frame.maxWaitNoData or 45) then
            frame.retryCount = (frame.retryCount or 0) + 1

            if frame.retryCount <= (frame.maxRetries or 3) then
                DC:Print(string.format("[Wardrobe] No data yet; retrying request (%d/%d)", frame.retryCount, frame.maxRetries or 3))
                if type(DC.AbortTransmogDefinitionsPaging) == "function" then
                    DC:AbortTransmogDefinitionsPaging("wardrobe_retry_no_data")
                end
                sent = DC:RequestDefinitions("transmog", 0)
                frame.totalTime = 0
                frame.elapsed = 0
                frame.lastCount = 0
                frame.stableChecks = 0
            else
                if DC and type(DC.LogNetEvent) == "function" then
                    DC:LogNetEvent("timeout", "wardrobe", "Refresh failed (no data received)", {
                        retries = frame.retryCount,
                        maxRetries = frame.maxRetries,
                    })
                end
                DC:Print("[Wardrobe] Refresh failed (no data received)")
                Wardrobe:CancelRefresh()
                frame:Hide()
                return
            end
        end

        -- If we have started receiving data, don't auto-cancel. If it's still paging for a long time,
        -- stop the active 'refresh' UI state but allow paging/progress to continue in the background.
        if frame.gotAny and frame.totalTime >= (frame.maxWaitAfterData or 120) then
            Wardrobe.isRefreshing = false

            if Wardrobe.frame and Wardrobe.frame.refreshBtn then
                if type(Wardrobe.UpdateRefreshButtonForTab) == "function" then
                    Wardrobe:UpdateRefreshButtonForTab()
                else
                    Wardrobe.frame.refreshBtn:SetText("Refresh Data")
                end
                Wardrobe.frame.refreshBtn:Enable()
            end
            if Wardrobe.frame and Wardrobe.frame.refreshStatus then
                Wardrobe.frame.refreshStatus:SetText("Continuing in background...")
                C_Timer.After(4, function()
                    if Wardrobe.frame and Wardrobe.frame.refreshStatus then
                        Wardrobe.frame.refreshStatus:Hide()
                    end
                end)
            end

            -- Keep the protocol progress bar behavior (it will hide when loading completes).
            Wardrobe:RefreshGrid()
            frame:Hide()
            return
        end
        
        -- Check every 0.5 seconds
        if frame.elapsed >= 0.5 then
            frame.elapsed = 0
            
            local currentCount = Wardrobe:GetTransmogDefinitionsLoadedCount()
            if currentCount > 0 then
                frame.gotAny = true
            end
            
            -- Update status
            if Wardrobe.frame and Wardrobe.frame.refreshStatus then
                local total = Wardrobe.GetTransmogDefinitionsTotalCount and Wardrobe:GetTransmogDefinitionsTotalCount() or nil
                if total and total > 0 then
                    local progress = math.floor((currentCount / total) * 100)
                    Wardrobe.frame.refreshStatus:SetText(string.format("Loading: %d/%d (%d%%)", currentCount, total, progress))
                else
                    Wardrobe.frame.refreshStatus:SetText(string.format("Loading: %d...", currentCount))
                end
            end

            if type(Wardrobe.UpdateTransmogLoadingProgressUI) == "function" then
                Wardrobe:UpdateTransmogLoadingProgressUI(true)
            end
            
            -- Check if loading is complete (count hasn't changed and not currently loading)
            if currentCount == frame.lastCount and currentCount > 0 and not DC._transmogDefLoading then
                frame.stableChecks = frame.stableChecks + 1
                
                -- If stable for 3 checks (1.5 seconds), we're done
                if frame.stableChecks >= 3 then
                    Wardrobe.isRefreshing = false
                    
                    if Wardrobe.frame and Wardrobe.frame.refreshBtn then
                        if type(Wardrobe.UpdateRefreshButtonForTab) == "function" then
                            Wardrobe:UpdateRefreshButtonForTab()
                        else
                            Wardrobe.frame.refreshBtn:SetText("Refresh Data")
                        end
                        Wardrobe.frame.refreshBtn:Enable()
                    end
                    
                    if Wardrobe.frame and Wardrobe.frame.refreshStatus then
                        Wardrobe.frame.refreshStatus:SetText(string.format("✓ Complete! %d definitions loaded", currentCount))
                        C_Timer.After(4, function()
                            if Wardrobe.frame and Wardrobe.frame.refreshStatus then
                                Wardrobe.frame.refreshStatus:Hide()
                            end
                        end)
                    end
                    
                    DC:Print(string.format("[Wardrobe] Refresh complete - %d transmog definitions loaded", currentCount))

                    -- New definitions are now active; invalidate randomizer pools.
                    Wardrobe.collectedCache = nil

                    if type(Wardrobe.UpdateTransmogLoadingProgressUI) == "function" then
                        Wardrobe:UpdateTransmogLoadingProgressUI(false)
                    end
                    
                    -- Refresh the grid
                    Wardrobe:RefreshActiveGrid()
                    
                    frame:Hide()
                end
            else
                frame.stableChecks = 0
            end
            
            frame.lastCount = currentCount
        end
    end)
    
    checkFrame:Show()
end

function Wardrobe:UpdateRefreshButtonForTab()
    if not self.frame or not self.frame.refreshBtn then
        return
    end

    -- During transmog refresh, the button acts as Cancel regardless of tab.
    if self.isRefreshing then
        self.frame.refreshBtn:SetText("Cancel")
        return
    end

    local tab = self.currentTab or "items"
    if tab == "outfits" then
        self.frame.refreshBtn:SetText("Refresh Outfits")
    elseif tab == "community" then
        self.frame.refreshBtn:SetText("Refresh Community")
    else
        self.frame.refreshBtn:SetText("Refresh Data")
    end
end

function Wardrobe:Toggle()
    if self.frame and self.frame:IsVisible() then
        if self.isEmbedded then
            DC:Hide()
        else
            self:Hide()
        end
    else
        self:Show()
    end
end

-- ============================================================================
-- SLASH COMMAND
-- ============================================================================

SLASH_DCWARDROBE1 = "/wardrobe"
SLASH_DCWARDROBE2 = "/transmog"
SlashCmdList["DCWARDROBE"] = function(msg)
    msg = tostring(msg or ""):lower():gsub("^%s+", ""):gsub("%s+$", "")
    if msg == "camdebug" then
        Wardrobe:ToggleCameraDebug()
    elseif msg == "camdump" then
        Wardrobe:DumpCameraForSelectedSlot()
    else
        Wardrobe:Toggle()
    end
end

-- ============================================================================
-- EVENT HANDLING
-- ============================================================================

local eventFrame = CreateFrame("Frame")
eventFrame:RegisterEvent("PLAYER_LOGIN")
eventFrame:RegisterEvent("PLAYER_ENTERING_WORLD")
eventFrame:RegisterEvent("PLAYER_EQUIPMENT_CHANGED")
eventFrame:RegisterEvent("UNIT_INVENTORY_CHANGED")
eventFrame:SetScript("OnEvent", function(self, event, unit)
    if event == "UNIT_INVENTORY_CHANGED" and unit ~= "player" then
        return
    end
    if event == "PLAYER_LOGIN" or event == "PLAYER_ENTERING_WORLD" then
        -- Hook item tooltip early so "Appearance collected" shows without needing to open wardrobe first
        -- Try both events in case one fires before the other
        Wardrobe:HookItemTooltip()
    elseif Wardrobe.frame and Wardrobe.frame:IsShown() then
        Wardrobe:UpdateSlotButtons()
        Wardrobe:UpdateModel()
    end
end)
