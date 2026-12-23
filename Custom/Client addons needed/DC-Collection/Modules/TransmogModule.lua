--[[
    DC-Collection Modules/TransmogModule.lua
    ========================================
    
    Transmog appearance collection handling.
    Note: Requires mod_transmog or similar transmogrification module.
    
    Author: DarkChaos-255
    Version: 1.0.0
]]

local DC = DCCollection
local L = DC.L

-- ============================================================================
-- TRANSMOG MODULE
-- ============================================================================

local TransmogModule = {}
DC.TransmogModule = TransmogModule



-- ============================================================================
-- INITIALIZATION
-- ============================================================================

function TransmogModule:Init()
    DC:Debug("TransmogModule initialized")
end

-- ============================================================================
-- TRANSMOG COLLECTION ACCESS
-- ============================================================================

function TransmogModule:GetAppearances()
    return DC.collections.transmog or {}
end

function TransmogModule:GetAppearanceDefinitions()
    return DC.definitions.transmog or {}
end

function TransmogModule:GetAppearance(appearanceId)
    return DC.collections.transmog and DC.collections.transmog[appearanceId]
end

function TransmogModule:GetAppearanceDefinition(appearanceId)
    if type(DC.GetDefinition) == "function" then
        return DC:GetDefinition("transmog", appearanceId)
    end
    return DC.definitions.transmog and DC.definitions.transmog[appearanceId]
end

function TransmogModule:IsAppearanceCollected(appearanceId)
    return DC.collections.transmog and DC.collections.transmog[appearanceId] ~= nil
end

-- ============================================================================
-- FILTERING
-- ============================================================================

function TransmogModule:GetFilteredAppearances(filters)
    filters = filters or {}
    local results = {}
    
    local definitions = self:GetAppearanceDefinitions()
    local collection = self:GetAppearances()
    
    for appearanceId, def in pairs(definitions) do
        local collected = collection[appearanceId] ~= nil
        local collData = collection[appearanceId]
        
        local include = true
        
        if filters.collected ~= nil then
            if filters.collected and not collected then include = false end
            if not filters.collected and collected then include = false end
        end
        
        if filters.slot and def.inventoryType ~= filters.slot then
            include = false
        end
        
        if filters.armorType and def.armorType ~= filters.armorType then
            include = false
        end
        
        if filters.weaponType and def.weaponType ~= filters.weaponType then
            include = false
        end
        
        if filters.rarity and def.rarity ~= filters.rarity then
            include = false
        end
        
        if filters.favoritesOnly and (not collData or not collData.is_favorite) then
            include = false
        end
        
        if filters.search and filters.search ~= "" then
            local searchLower = string.lower(filters.search)
            local nameLower = string.lower(def.name or "")
            if not string.find(nameLower, searchLower, 1, true) then
                include = false
            end
        end
        
        if include then
            table.insert(results, {
                id = appearanceId,
                itemId = def.itemId,
                name = def.name,
                icon = def.icon,
                rarity = def.rarity,
                slot = def.inventoryType,
                armorType = def.armorType,
                weaponType = def.weaponType,
                source = def.source,
                collected = collected,
                is_favorite = collData and collData.is_favorite,
                definition = def,
            })
        end
    end
    
    return results
end

-- ============================================================================
-- FAVORITES
-- ============================================================================

-- appearanceId is the display id, the key of collections.transmog and of the
-- server's wardrobe. Goes through the common favorite request (CMSG_SET_FAVORITE,
-- type 6), which updates the cache at once and is confirmed on SMSG_DELTA_SYNC.
function TransmogModule:ToggleFavorite(appearanceId)
    if type(DC.RequestToggleAppearanceFavorite) == "function" then
        return DC:RequestToggleAppearanceFavorite(appearanceId)
    end
    return DC:RequestToggleFavorite("transmog", tonumber(appearanceId) or appearanceId)
end

function TransmogModule:IsFavorite(appearanceId)
    if type(DC.IsAppearanceFavorite) == "function" then
        return DC:IsAppearanceFavorite(appearanceId)
    end
    local entry = self:GetAppearance(tonumber(appearanceId) or appearanceId)
    return type(entry) == "table" and entry.is_favorite == true
end

function TransmogModule:GetFavorites()
    return self:GetFilteredAppearances({ favoritesOnly = true })
end

-- ============================================================================
-- STATISTICS
-- ============================================================================

function TransmogModule:GetStats()
    local owned = 0
    local total = 0
    local bySlot = {}
    
    local definitions = self:GetAppearanceDefinitions()
    local collection = self:GetAppearances()
    
    for appearanceId, def in pairs(definitions) do
        total = total + 1
        
        local slot = def.inventoryType or 0
        bySlot[slot] = bySlot[slot] or { owned = 0, total = 0 }
        bySlot[slot].total = bySlot[slot].total + 1
        
        if collection[appearanceId] then
            owned = owned + 1
            bySlot[slot].owned = bySlot[slot].owned + 1
        end
    end
    
    return {
        owned = owned,
        total = total,
        percentage = total > 0 and math.floor((owned / total) * 100) or 0,
        bySlot = bySlot,
    }
end

-- ============================================================================
-- SLOT UTILITIES
-- ============================================================================

-- Equipment-slot id -> display name (module-owned; the similarly named table
-- in Protocol.lua is a local there and not visible here).
local SLOT_NAMES = {
    [0]  = "Head",
    [2]  = "Shoulders",
    [3]  = "Body",
    [4]  = "Chest",
    [5]  = "Waist",
    [6]  = "Legs",
    [7]  = "Feet",
    [8]  = "Wrists",
    [9]  = "Hands",
    [14] = "Back",
    [15] = "Main Hand",
    [16] = "Off Hand",
    [17] = "Ranged",
    [18] = "Tabard",
}

function TransmogModule:GetSlotName(slotId)
    return SLOT_NAMES[slotId] or "Unknown"
end

function TransmogModule:GetSlots()
    local slots = {}
    for slotId in pairs(SLOT_NAMES) do
        slots[#slots + 1] = slotId
    end
    table.sort(slots)
    return slots
end

-- ============================================================================
-- ITEM SOURCES FOR APPEARANCES
-- ============================================================================

function TransmogModule:GetSourceItems(appearanceId)
    local def = self:GetAppearanceDefinition(appearanceId)
    if def and def.sourceItems then
        return def.sourceItems
    end
    return {}
end

-- Returns the primary item that unlocks this appearance
function TransmogModule:GetPrimarySourceItem(appearanceId)
    local def = self:GetAppearanceDefinition(appearanceId)
    return def and def.itemId
end

-- ============================================================================
-- PREVIEW (DRESSING ROOM)
-- ============================================================================

local function TryDressUpItemId(itemId)
    if not itemId or itemId == 0 then
        return
    end

    local link = "item:" .. tostring(itemId)

    if DressUpModel and DressUpModel.TryOn then
        if DressUpFrame and DressUpFrame.Show then
            DressUpFrame:Show()
        end
        DressUpModel:TryOn(link)
        return
    end

    if DressUpItemLink then
        DressUpItemLink(link)
    end
end

-- The default WotLK Dressing Room (DressUpFrame) is not draggable. Make it
-- movable so outfit/link previews can be repositioned. Idempotent.
local function EnsureDressUpFrameMovable()
    local f = DressUpFrame
    if not f or f._dcMovable then
        return
    end
    f._dcMovable = true
    f:SetMovable(true)
    f:SetClampedToScreen(true)
    f:EnableMouse(true)
    f:RegisterForDrag("LeftButton")
    f:SetScript("OnDragStart", function(self) self:StartMoving() end)
    f:SetScript("OnDragStop", function(self) self:StopMovingOrSizing() end)
end
DC._EnsureDressUpFrameMovable = EnsureDressUpFrameMovable

function DC:PreviewTransmogAppearance(appearanceId)
    local def = self.TransmogModule and self.TransmogModule:GetAppearanceDefinition(appearanceId)
    if not def then
        return
    end

    local itemId = def.itemId
    if not itemId and def.sourceItems and def.sourceItems[1] then
        itemId = def.sourceItems[1]
    end

    TryDressUpItemId(itemId)
end

function DC:PreviewShopTransmogItem(shopItem)
    if not shopItem then return end

    if shopItem.itemId then
        TryDressUpItemId(shopItem.itemId)
        return
    end

    if shopItem.appearanceId then
        self:PreviewTransmogAppearance(shopItem.appearanceId)
    end
end

-- ============================================================================
-- OUTFITS (TRANSMOG SETS)
-- Saved in either DCCollectionCharDB.outfits (per-character) or DCCollectionDB.outfits (account-wide)
-- ============================================================================

local function EnsureOutfitsTable()
    local scope = (DCCollectionDB and DCCollectionDB.outfitsScope) or "char"
    if scope == "account" then
        DCCollectionDB = DCCollectionDB or {}
        DCCollectionDB.outfits = DCCollectionDB.outfits or {}
        DC.outfits = DCCollectionDB.outfits
        return
    end

    DCCollectionCharDB = DCCollectionCharDB or {}
    DCCollectionCharDB.outfits = DCCollectionCharDB.outfits or {}
    DC.outfits = DCCollectionCharDB.outfits
end

function DC:GetOutfitNames()
    EnsureOutfitsTable()
    local names = {}
    for name in pairs(DC.outfits) do
        table.insert(names, name)
    end
    table.sort(names)
    return names
end

function DC:SaveOutfit(name)
    if not name or name == "" then return false end
    EnsureOutfitsTable()

    local snapshot = {}
    for slot, appearanceId in pairs(self.transmogState or {}) do
        local v = tonumber(appearanceId)
        if v and v ~= 0 then
            -- transmogState is keyed by 0-based equipment slots; store 1-based inventory slots.
            local slotNum = tonumber(slot)
            local invSlotId = slotNum and (slotNum + 1) or slot
            snapshot[tostring(invSlotId)] = v
        end
    end

    DC.outfits[name] = {
        state = snapshot,
        savedAt = time(),
    }

    return true
end

function DC:DeleteOutfit(name)
    if not name or name == "" then return false end
    EnsureOutfitsTable()
    if DC.outfits[name] then
        DC.outfits[name] = nil
        return true
    end
    return false
end

function DC:ApplyOutfit(name)
    EnsureOutfitsTable()
    local outfit = DC.outfits[name]
    if not outfit or not outfit.state then
        return false
    end

    local entries = {}
    local canBatch = type(self.ApplyTransmogBatchByEquipmentSlot) == "function"

    -- Clear current applied transmogs first
    for slotStr in pairs(self.transmogState or {}) do
        local slot = tonumber(slotStr)
        if slot ~= nil then
            if canBatch then
                table.insert(entries, { slot = slot, clear = true })
            else
                self:RequestClearTransmogByEquipmentSlot(slot)
            end
        end
    end

    -- Apply outfit
    for slotStr, appearanceId in pairs(outfit.state) do
        local slot = tonumber(slotStr)
        local app = tonumber(appearanceId)
        if slot ~= nil and app and app ~= 0 then
            -- outfit.state uses 1-based inventory slot (preferred). Server expects 0-based equipment slot.
            local equipmentSlot
            if slot >= 1 and slot <= 19 then
                equipmentSlot = slot - 1
            else
                -- Back-compat: treat as already 0-based equipment slot.
                equipmentSlot = slot
            end
            
            if canBatch then
                -- Override clear operation if setting a new transmog for this slot
                local found = false
                for _, entry in ipairs(entries) do
                    if entry.slot == equipmentSlot then
                        entry.clear = false
                        entry.appearanceId = app
                        found = true
                        break
                    end
                end
                
                if not found then
                    table.insert(entries, { slot = equipmentSlot, appearanceId = app, clear = false })
                end
            else
                self:RequestSetTransmogByEquipmentSlot(equipmentSlot, app)
            end
        end
    end

    if canBatch and #entries > 0 then
        self:ApplyTransmogBatchByEquipmentSlot(entries)
    end

    return true
end

function DC:PreviewOutfit(name)
    EnsureOutfitsTable()
    local outfit = DC.outfits[name]
    if not outfit or not outfit.state then
        return false
    end

    if DressUpModel and DressUpModel.Undress then
        if DressUpFrame and DressUpFrame.Show then
            DressUpFrame:Show()
        end
        DressUpModel:Undress()
    end

    for _, appearanceId in pairs(outfit.state) do
        local app = tonumber(appearanceId)
        if app and app ~= 0 then
            local def = self.TransmogModule and self.TransmogModule:GetAppearanceDefinition(app)
            local itemId = def and def.itemId
            TryDressUpItemId(itemId)
        end
    end

    return true
end

-- Popup + menu helpers
local function EnsureOutfitPopup()
    if StaticPopupDialogs and not StaticPopupDialogs["DC_COLLECTION_OUTFIT_SAVE"] then
        StaticPopupDialogs["DC_COLLECTION_OUTFIT_SAVE"] = {
            text = "Save outfit as:",
            button1 = ACCEPT,
            button2 = CANCEL,
            hasEditBox = true,
            maxLetters = 30,
            OnAccept = function(self)
                local name = self.editBox:GetText()
                if DC:SaveOutfit(name) then
                    DC:Print("Outfit saved: " .. tostring(name))
                end
            end,
            EditBoxOnEnterPressed = function(self)
                local parent = self:GetParent()
                local name = self:GetText()
                parent:Hide()
                if DC:SaveOutfit(name) then
                    DC:Print("Outfit saved: " .. tostring(name))
                end
            end,
            timeout = 0,
            whileDead = true,
            hideOnEscape = true,
        }
    end
end

function DC:ShowOutfitMenu(parentMenu)
    EnsureOutfitsTable()
    EnsureOutfitPopup()

    table.insert(parentMenu, { text = "Outfits", isTitle = true, notCheckable = true })

    table.insert(parentMenu, {
        text = "Save current...",
        notCheckable = true,
        func = function() StaticPopup_Show("DC_COLLECTION_OUTFIT_SAVE") end,
    })

    local names = self:GetOutfitNames()
    if #names > 0 then
        local applyList = {}
        local previewList = {}
        local deleteList = {}

        for _, n in ipairs(names) do
            table.insert(applyList, {
                text = n,
                notCheckable = true,
                func = function() DC:ApplyOutfit(n) end,
            })
            table.insert(previewList, {
                text = n,
                notCheckable = true,
                func = function() DC:PreviewOutfit(n) end,
            })
            table.insert(deleteList, {
                text = n,
                notCheckable = true,
                func = function() DC:DeleteOutfit(n) end,
            })
        end

        table.insert(parentMenu, { text = "Apply", hasArrow = true, notCheckable = true, menuList = applyList })
        table.insert(parentMenu, { text = "Preview", hasArrow = true, notCheckable = true, menuList = previewList })
        table.insert(parentMenu, { text = "Delete", hasArrow = true, notCheckable = true, menuList = deleteList })
    end
end

-- ============================================================================
-- OUTFIT SHARING (CHAT LINKS)
-- ============================================================================

-- Serialization Constants
local OUTFIT_LINK_VER = "1"
local OUTFIT_LINK_PREFIX = "dc:outfit"
local SERIALIZATION_ORDER = {
    DC.InventoryTypes.HEAD,
    DC.InventoryTypes.SHOULDER,
    DC.InventoryTypes.SHIRT,
    DC.InventoryTypes.CHEST,
    DC.InventoryTypes.WAIST,
    DC.InventoryTypes.LEGS,
    DC.InventoryTypes.FEET,
    DC.InventoryTypes.WRIST,
    DC.InventoryTypes.HANDS,
    DC.InventoryTypes.CLOAK, -- Back
    DC.InventoryTypes.WEAPONMAINHAND, -- Main hand (16 in old mapping was apparently missing or conflated with cloak... wait, let me check. Old Mapping: MAIN_HAND = 16. But WAIT. In old mapping, BACK was 15, MAIN_HAND was 16. That means Main Hand serialization was 16! That's DC.InventoryTypes.CLOAK!)
    -- Wait, let's keep the exact numbers to not break existing links
    1,  -- Head
    3,  -- Shoulder
    4,  -- Shirt
    5,  -- Chest
    6,  -- Waist
    7,  -- Legs
    8,  -- Feet
    9,  -- Wrist
    10, -- Hands
    15, -- Back (Old DC.TRANSMOG_SLOTS.BACK was 15, even though INVTYPE_CLOAK is 16)
    16, -- Main Hand (Old DC.TRANSMOG_SLOTS.MAIN_HAND was 16)
    17, -- Off Hand (Old DC.TRANSMOG_SLOTS.OFF_HAND was 17)
    18, -- Ranged (Old DC.TRANSMOG_SLOTS.RANGED was 18)
    19, -- Tabard (Old DC.TRANSMOG_SLOTS.TABARD was 19)
}

local function HexEncode(num)
    if not num or num == 0 then return "" end
    return string.format("%x", num)
end

local function HexDecode(str)
    if not str or str == "" then return 0 end
    return tonumber(str, 16) or 0
end

function DC:GenerateOutfitLink(name, outfitData)
    if not name or not outfitData or not outfitData.state then return nil end
    
    local parts = {}
    table.insert(parts, OUTFIT_LINK_VER)
    
    -- Icon (not currently used in link but reserved)
    table.insert(parts, "0")
    
    -- Name (URL encoded-ish to avoid separators)
    local safeName = string.gsub(name, ":", "")
    table.insert(parts, safeName)
    
    -- Slots
    local slotData = {}
    for _, slot in ipairs(SERIALIZATION_ORDER) do
        -- Prefer 1-based inventory slot keys; accept legacy 0-based equipment slot keys.
        local appearanceId = outfitData.state[tostring(slot)]
        if not appearanceId and slot and tonumber(slot) then
            appearanceId = outfitData.state[tostring(tonumber(slot) - 1)]
        end
        appearanceId = appearanceId or 0
        table.insert(slotData, HexEncode(appearanceId))
    end
    
    table.insert(parts, table.concat(slotData, "-"))
    
    -- Format: dc:outfit:VER:ICON:NAME:SLOT-SLOT-SLOT...
    local linkData = table.concat(parts, ":")
    local linkText = string.format("[%s: %s]", L and L.OUTFIT or "Outfit", name)
    local color = "|cff71d5ff" -- Light Blue
    
    return string.format("%s|H%s|h%s|h|r", color, OUTFIT_LINK_PREFIX .. ":" .. linkData, linkText)
end

function DC:ParseOutfitLink(linkData)
    -- remove prefix if present
    linkData = string.gsub(linkData, "^" .. OUTFIT_LINK_PREFIX .. ":", "")
    
    local parts = { strsplit(":", linkData) }
    if #parts < 4 then return nil end
    
    local ver = parts[1]
    -- local icon = parts[2]
    local name = parts[3]
    local slotHexStr = parts[4]
    
    local slotHexs = { strsplit("-", slotHexStr) }
    local state = {}
    
    for i, hex in ipairs(slotHexs) do
        local slot = SERIALIZATION_ORDER[i]
        if slot then
            local val = HexDecode(hex)
            if val and val > 0 then
                state[tostring(slot)] = val
            end
        end
    end
    
    return {
        name = name,
        state = state,
        isShared = true
    }
end

-- Outfit names in links come from whoever posted the link: strip escape codes, brackets and
-- control characters before showing them in chat or in a popup.
local function SafeOutfitLinkName(name)
    name = tostring(name or ""):gsub("[|%[%]%c]", "")
    name = name:gsub("^%s+", ""):gsub("%s+$", "")
    if name == "" then
        name = "Outfit"
    end
    if #name > 40 then
        name = name:sub(1, 40)
    end
    return name
end

-- Shift-click re-link: keeps the link data exactly (so the receiver previews the same look)
-- but uses our own colour and "[Outfit: name]" label, whatever label the poster gave it.
function DC:BuildOutfitChatLink(linkData)
    if type(linkData) ~= "string" or not linkData:find("^dc:outfit:%d+:%d*:[^:|]*:[%x%-]*$") then
        return nil
    end
    local outfit = self:ParseOutfitLink(linkData)
    if not outfit then
        return nil
    end
    local label = string.format("[%s: %s]", (L and L.OUTFIT) or "Outfit", SafeOutfitLinkName(outfit.name))
    return string.format("|cff71d5ff|H%s|h%s|h|r", linkData, label)
end

-- Anyone can post a dc:outfit link, and applying one replaces the whole look, so a link click
-- never applies directly: it asks first, naming the outfit.
function DC:ConfirmApplyOutfitFromLink(linkData)
    local outfit = type(linkData) == "string" and self:ParseOutfitLink(linkData)
    if not outfit then
        self:Print("Invalid outfit link.")
        return false
    end
    if type(StaticPopupDialogs) ~= "table" or type(StaticPopup_Show) ~= "function" then
        return false
    end

    if not StaticPopupDialogs["DC_COLLECTION_APPLY_OUTFIT_LINK"] then
        StaticPopupDialogs["DC_COLLECTION_APPLY_OUTFIT_LINK"] = {
            text = "Apply the outfit \"%s\" from this chat link?\n\n"
                .. "This replaces the transmogrification on all your slots (%s appearances).",
            button1 = ACCEPT or "Accept",
            button2 = CANCEL or "Cancel",
            timeout = 0,
            whileDead = true,
            hideOnEscape = true,
            OnAccept = function(_, data)
                if type(data) == "string" then
                    DC:ApplyOutfitFromLink(data)
                end
            end,
        }
    end

    local count = 0
    for _ in pairs(outfit.state or {}) do
        count = count + 1
    end
    StaticPopup_Show("DC_COLLECTION_APPLY_OUTFIT_LINK", SafeOutfitLinkName(outfit.name), tostring(count), linkData)
    return true
end

function DC:PreviewOutfitFromLink(linkData)
    local outfit = self:ParseOutfitLink(linkData)
    if not outfit then
        self:Print("Invalid outfit link.")
        return
    end
    
    if DressUpFrame and DressUpFrame.Show then
        EnsureDressUpFrameMovable()
        DressUpFrame:Show()
    end

    -- Ensure the model actually has a body before dressing it; calling Undress on
    -- a model with no unit leaves an empty dressing room.
    if DressUpModel and DressUpModel.SetUnit then
        DressUpModel:SetUnit("player")
    end
    if DressUpModel and DressUpModel.Undress then
        DressUpModel:Undress()
    end

    local shown = 0
    for _, appearanceId in pairs(outfit.state) do
        local app = tonumber(appearanceId)
        if app and app ~= 0 then
            -- Link slots store displayIds. DressUpModel:TryOn needs an itemId, so
            -- resolve displayId -> representative itemId. The Wardrobe builder
            -- handles packed defs and itemId-keyed definitions; fall back to the
            -- transmog definition, then finally treat the value as an itemId.
            local itemId
            if DC.Wardrobe and type(DC.Wardrobe.GetRepresentativeItemIdForDisplayId) == "function" then
                itemId = DC.Wardrobe:GetRepresentativeItemIdForDisplayId(app)
            end
            if not itemId or itemId == 0 then
                local def = self.TransmogModule and self.TransmogModule:GetAppearanceDefinition(app)
                itemId = (def and def.itemId) or app
            end
            if itemId and itemId > 0 then
                TryDressUpItemId(itemId)
                shown = shown + 1
            end
        end
    end

    if shown == 0 then
        -- Definitions probably aren't loaded yet; pull them so a retry works.
        if type(self.RequestDefinitions) == "function" then
            self:RequestDefinitions("transmog")
        end
        self:Print("Couldn't resolve this outfit's appearances yet. Open the Wardrobe once to load appearance data, then click the link again.")
    else
        DC:Print("Previewing outfit: " .. SafeOutfitLinkName(outfit.name))
    end
end

function DC:ApplyOutfitFromLink(linkData)
    local outfit = self:ParseOutfitLink(linkData)
    if not outfit then
        self:Print("Invalid outfit link.")
        return false
    end

    -- Apply in one batched request when available (reduces per-slot spam).
    if type(self.ApplyTransmogBatchByEquipmentSlot) == "function" then
        -- One entry per slot: the server refuses a list with more entries than there are equipment slots.
        local lookBySlot = {}
        for invSlotStr, appearanceId in pairs(outfit.state or {}) do
            local inv = tonumber(invSlotStr)
            local app = tonumber(appearanceId)
            if inv and app and app > 0 then
                lookBySlot[inv] = app
            end
        end

        -- Slots the outfit does not name are cleared, so that it replaces the current look. The link order names most
        -- slots twice, and one that is no equipment slot.
        local entries, seen = {}, {}
        for _, invSlotId in ipairs(SERIALIZATION_ORDER) do
            local inv = tonumber(invSlotId)
            if inv and inv >= 1 and inv <= 19 and not seen[inv] then
                seen[inv] = true
                local app = lookBySlot[inv]
                if app then
                    table.insert(entries, { slot = inv - 1, appearanceId = app, clear = false })
                else
                    table.insert(entries, { slot = inv - 1, clear = true })
                end
            end
        end

        self:ApplyTransmogBatchByEquipmentSlot(entries)
    else
        -- Legacy per-slot fallback.
        for _, invSlotId in ipairs(SERIALIZATION_ORDER) do
            local inv = tonumber(invSlotId)
            if inv then
                self:RequestClearTransmogByEquipmentSlot(inv - 1)
            end
        end

        for invSlotStr, appearanceId in pairs(outfit.state or {}) do
            local inv = tonumber(invSlotStr)
            local app = tonumber(appearanceId)
            if inv and app and app > 0 then
                self:RequestSetTransmogByEquipmentSlot(inv - 1, app)
            end
        end
    end

    self:Print("Applying outfit '" .. SafeOutfitLinkName(outfit.name) .. "'...")
    return true
end

function DC:PreviewOutfitRaw(appearanceIds)
    if not appearanceIds then return end
    
    if DressUpModel and DressUpModel.Undress then
        if DressUpFrame and DressUpFrame.Show then
            DressUpFrame:Show()
        end
        DressUpModel:Undress()
    end

    for _, app in ipairs(appearanceIds) do
        DC:PreviewTransmogAppearance(app)
    end
end

function DC:ApplyCommunityOutfit(itemsString)
    -- Parse space-separated appearance IDs
    local apps = {}
    for id in string.gmatch(itemsString, "%d+") do
        table.insert(apps, tonumber(id))
    end
    
    -- Function to map WoW InventoryType directly to WoW EquipmentSlot
    local function GetEquipmentSlotForInvType(invType)
        local it = DC.InventoryTypes
        local eq = DC.EquipmentSlots
        
        if invType == it.HEAD then return eq.HEAD end
        if invType == it.SHOULDER then return eq.SHOULDER end
        if invType == it.SHIRT then return eq.SHIRT end
        if invType == it.CHEST or invType == it.ROBE then return eq.CHEST end
        if invType == it.WAIST then return eq.WAIST end
        if invType == it.LEGS then return eq.LEGS end
        if invType == it.FEET then return eq.FEET end
        if invType == it.WRIST then return eq.WRIST end
        if invType == it.HANDS then return eq.HANDS end
        if invType == it.CLOAK then return eq.BACK end
        if invType == it.WEAPON or invType == it.WEAPONMAINHAND or invType == it.TWOHWEAPON then return eq.MAINHAND end
        if invType == it.WEAPONOFFHAND or invType == it.SHIELD or invType == it.HOLDABLE then return eq.OFFHAND end
        if invType == it.RANGED or invType == it.RANGEDRIGHT or invType == it.THROWN or invType == it.RELIC then return eq.RANGED end
        if invType == it.TABARD then return eq.TABARD end
        
        return nil
    end
    
    local entries = {}
    local count = 0
    
    -- Clear current transmogs first
    for _, equipSlot in pairs(DC.EquipmentSlots) do
        table.insert(entries, { slot = equipSlot, clear = true })
    end
    
    for _, app in ipairs(apps) do
        local def = DC.TransmogModule and DC.TransmogModule:GetAppearanceDefinition(app)
        if def and def.inventoryType then
             local slot = GetEquipmentSlotForInvType(def.inventoryType)
             
             if slot ~= nil then
                  table.insert(entries, { slot = slot, appearanceId = app, clear = false })
                  count = count + 1
             end
        end
    end
    
    if type(self.ApplyTransmogBatchByEquipmentSlot) == "function" then
        self:ApplyTransmogBatchByEquipmentSlot(entries)
    else
        for _, entry in ipairs(entries) do
            if entry.clear then
                self:RequestClearTransmogByEquipmentSlot(entry.slot)
            else
                self:RequestSetTransmogByEquipmentSlot(entry.slot, entry.appearanceId)
            end
        end
    end
    
    DC:Print("Applied " .. count .. " items from community outfit.")
end
