--[[
    DC-Collection Core.lua
    ======================
    
    Main addon initialization, settings, and slash commands.
    Handles DCAddonProtocol integration and event management.
    
    Author: DarkChaos-255
    Version: 1.0.0
]]

-- Global namespace
DCCollection = DCCollection or {}
local DC = DCCollection
local L = DC.L

-- ============================================================================
-- VERSION & CONSTANTS
-- ============================================================================

DC.VERSION = "1.0.0"
DC.MODULE_ID = "COLL"  -- DCAddonProtocol module identifier

-- ============================================================================
-- C_TIMER
-- ============================================================================
-- Provided by DC-AddonProtocol/DCCompat.lua, which this addon hard-depends on
-- (## Dependencies: DC-AddonProtocol) and which therefore always loads first.
--
-- The private polyfill that used to live here installed After and NewTimer but
-- no NewTicker. Because addons load alphabetically, it reached DC-HinterlandBG
-- first, whose shim guarded with `if not C_Timer then` and so skipped itself
-- entirely -- leaving C_Timer.NewTicker nil and silently killing that addon's
-- battleground queue auto-refresh. DCCompat installs each function
-- independently, so a partial table from any source still ends up complete.

-- Collection types
DC.CollectionType = {
    MOUNT = "mount",
    PET = "pet",
    TOY = "toy",
    HEIRLOOM = "heirloom",
    TRANSMOG = "transmog",
    TITLE = "title",
}

-- Rarity colors
DC.RarityColors = {
    [0] = { r = 0.62, g = 0.62, b = 0.62, hex = "|cff9d9d9d" },  -- Poor/Common
    [1] = { r = 1.00, g = 1.00, b = 1.00, hex = "|cffffffff" },  -- Common
    [2] = { r = 0.12, g = 1.00, b = 0.00, hex = "|cff1eff00" },  -- Uncommon
    [3] = { r = 0.00, g = 0.44, b = 0.87, hex = "|cff0070dd" },  -- Rare
    [4] = { r = 0.64, g = 0.21, b = 0.93, hex = "|cffa335ee" },  -- Epic
    [5] = { r = 1.00, g = 0.50, b = 0.00, hex = "|cffff8000" },  -- Legendary
}

-- Mount types
DC.MountType = {
    GROUND = 0,
    FLYING = 1,
    AQUATIC = 2,
    ALL = 3,
}

-- ============================================================================
-- SAVED VARIABLES DEFAULTS
-- ============================================================================

local defaults = {
    -- Display settings
    showMinimapButton = true,
    minimapButtonAngle = 180,
    showCollectionNotifications = true,
    showWishlistAlerts = true,
    playSounds = true,
    -- New-item notifications use the toast frame (burst-coalesced) rather than
    -- one chat line per item; see UI/ToastFrame.lua.
    showNewItemToast = true,
    
    -- Filter settings
    defaultFilter = "all",
    rememberFilters = true,
    
    -- Grid settings
    gridColumns = 5,
    gridIconSize = 48,
    showTooltips = true,
    
    -- Communication
    enableServerSync = true,
    autoSyncOnLogin = true,
    debugMode = false,

    -- Wardrobe/transmog background sync
    -- When enabled, the addon will periodically check for transmog updates and allow paging
    -- to continue even if the UI is not open.
    backgroundWardrobeSync = true,

    -- Network error/timeout log (SavedVariables ring buffer)
    -- Stores only recent events to help diagnose refresh failures.
    netEventLogMaxEntries = 200,
    
    -- Cache
    lastSyncTime = 0,
    syncVersion = 0,

    -- Transmog outfits storage scope: "char" (per-character) or "account" (account-wide)
    outfitsScope = "char",
}

local charDefaults = {
    -- Last viewed tab per character
    lastTab = "mounts",
    
    -- Filter states (if rememberFilters)
    filters = {},
    
    -- UI state
    framePosition = nil,
}

-- ============================================================================
-- COLLECTION DATA
-- ============================================================================

-- Cached collection data
DC.collections = {
    mounts = {},
    pets = {},
    toys = {},
    heirlooms = {},
    transmog = {},
    titles = {},
    forms = {},
}

-- Definition data (from server)
DC.definitions = {
    mounts = {},
    pets = {},
    toys = {},
    heirlooms = {},
    transmog = {},
    titles = {},
    itemSets = {},
    sets = {},
}

-- Statistics
DC.stats = {
    mounts = { owned = 0, total = 0 },
    pets = { owned = 0, total = 0 },
    toys = { owned = 0, total = 0 },
    heirlooms = { owned = 0, total = 0 },
    transmog = { owned = 0, total = 0 },
    titles = { owned = 0, total = 0 },
}

-- Collection stats for My Collection overview (dynamic from server)
DC.collectionStats = {}

-- Recent additions for My Collection overview
DC.recentAdditions = {}

local QUESTION_MARK_ICON = "Interface\\Icons\\INV_Misc_QuestionMark"

local function ToPositiveNumber(value)
    local numericValue = tonumber(value)
    if numericValue and numericValue > 0 then
        return numericValue
    end
    return nil
end

local function NormalizeRecentCollectionType(rawType)
    if rawType == nil then
        return nil
    end

    if type(DC.NormalizeCollectionType) == "function" then
        return DC:NormalizeCollectionType(rawType)
    end

    if type(rawType) == "number" and type(DC.GetTypeNameFromId) == "function" then
        return DC:GetTypeNameFromId(rawType)
    end

    local collType = string.lower(tostring(rawType))
    if collType == "companion" or collType == "companions" then
        return "pets"
    end
    if collType == "mount" then
        return "mounts"
    end
    if collType == "pet" then
        return "pets"
    end
    if collType == "toy" then
        return "toys"
    end
    if collType == "heirloom" then
        return "heirlooms"
    end
    if collType == "title" then
        return "titles"
    end
    if collType == "appearance" or collType == "appearances" then
        return "transmog"
    end

    return collType
end

local function ResolveRecentDefinitionForCache(entry)
    if type(entry) ~= "table" then
        return nil, nil
    end

    local collType = NormalizeRecentCollectionType(entry.type)
    if not collType or type(DC.GetDefinition) ~= "function" then
        return nil, collType
    end

    local candidates = {
        ToPositiveNumber(entry.id),
        ToPositiveNumber(entry.itemId),
        ToPositiveNumber(entry.spellId),
    }

    for _, candidate in ipairs(candidates) do
        if candidate then
            local definition = DC:GetDefinition(collType, candidate)
            if definition then
                return definition, collType
            end
        end
    end

    return nil, collType
end

function DC:RehydrateRecentAdditions()
    if type(self.recentAdditions) ~= "table" then
        return false
    end

    local changed = false

    for _, entry in ipairs(self.recentAdditions) do
        if type(entry) == "table" then
            local definition, collType = ResolveRecentDefinitionForCache(entry)
            local itemId = ToPositiveNumber(entry.itemId)
            local spellId = ToPositiveNumber(entry.spellId)

            if collType and entry.type ~= collType then
                entry.type = collType
                changed = true
            end

            if type(definition) == "table" then
                local definitionItemId = ToPositiveNumber(
                    definition.itemId or definition.item_id or definition.itemID)
                local definitionSpellId = ToPositiveNumber(
                    definition.spellId or definition.spell_id or definition.spellID)
                local definitionRarity = tonumber(definition.rarity)

                if (not entry.name or entry.name == "" or entry.name == "Unknown") and
                   type(definition.name) == "string" and definition.name ~= "" then
                    entry.name = definition.name
                    changed = true
                end

                if not itemId and definitionItemId then
                    entry.itemId = definitionItemId
                    itemId = definitionItemId
                    changed = true
                end

                if not spellId and definitionSpellId then
                    entry.spellId = definitionSpellId
                    spellId = definitionSpellId
                    changed = true
                end

                if (not entry.rarity or tonumber(entry.rarity) <= 0) and
                   definitionRarity and definitionRarity > 0 then
                    entry.rarity = definitionRarity
                    changed = true
                end
            end

            local currentIcon = entry.icon
            if (type(currentIcon) ~= "string" or currentIcon == "" or
                currentIcon == QUESTION_MARK_ICON) and
               type(self.ResolveDefinitionIcon) == "function" and collType then
                local resolveId = ToPositiveNumber(entry.id) or itemId or spellId
                local resolvedIcon = self:ResolveDefinitionIcon(
                    collType,
                    resolveId,
                    definition)
                if type(resolvedIcon) == "string" and resolvedIcon ~= "" and
                   resolvedIcon ~= QUESTION_MARK_ICON then
                    entry.icon = resolvedIcon
                    changed = true
                end
            end
        end
    end

    if changed and DCCollectionDB then
        DCCollectionDB.recentAdditions = self.recentAdditions
        DCCollectionDB.recentAdditionsUpdatedAt = time()
    end

    if changed and self.MyCollection and
       type(self.MyCollection.UpdateRecentIcons) == "function" and
       self.MyCollection.frame and self.MyCollection.frame:IsShown() then
        self.MyCollection:UpdateRecentIcons()
    end

    return changed
end

function DC:SetRecentAdditions(recent)
    if type(recent) ~= "table" then
        return
    end

    self.recentAdditions = recent
    self:RehydrateRecentAdditions()

    if DCCollectionDB then
        DCCollectionDB.recentAdditions = self.recentAdditions
        DCCollectionDB.recentAdditionsUpdatedAt = time()
    end
end

-- Currency
DC.currency = {
    tokens = 0,
    emblems = 0,
}

-- Wishlist
DC.wishlist = {}

-- ============================================================================
-- AUTHORITATIVE SLOT MAPPINGS
-- ============================================================================

-- Standard WoW Equipment Slot IDs (0-based, used for server communication and inventory APIs)
DC.EquipmentSlots = {
    HEAD = 0,
    NECK = 1,
    SHOULDER = 2,
    SHIRT = 3,
    CHEST = 4,
    WAIST = 5,
    LEGS = 6,
    FEET = 7,
    WRIST = 8,
    HANDS = 9,
    FINGER1 = 10,
    FINGER2 = 11,
    TRINKET1 = 12,
    TRINKET2 = 13,
    BACK = 14,
    MAINHAND = 15,
    OFFHAND = 16,
    RANGED = 17,
    TABARD = 18,
}

-- Standard WoW Inventory Types (from item_template.InventoryType)
DC.InventoryTypes = {
    HEAD = 1,
    NECK = 2,
    SHOULDER = 3,
    SHIRT = 4,
    CHEST = 5,
    WAIST = 6,
    LEGS = 7,
    FEET = 8,
    WRIST = 9,
    HANDS = 10,
    FINGER = 11,
    TRINKET = 12,
    WEAPON = 13,
    SHIELD = 14,
    RANGED = 15,
    CLOAK = 16,
    TWOHWEAPON = 17,
    BAG = 18,
    TABARD = 19,
    ROBE = 20,
    WEAPONMAINHAND = 21,
    WEAPONOFFHAND = 22,
    HOLDABLE = 23,
    AMMO = 24,
    THROWN = 25,
    RANGEDRIGHT = 26,
    QUIVER = 27,
    RELIC = 28,
}

-- Mount speed bonus
DC.mountSpeedBonus = 0

-- Per-character applied transmog (slot -> appearanceId/displayId)
DC.transmogState = {}

-- Track last applied outfit so we can re-apply it after login if needed.
-- Stored as equipment slot (0-based) -> appearanceId (displayId).
function DC:StoreLastAppliedOutfit(slotsByEquipSlot, name, source)
    if type(slotsByEquipSlot) ~= "table" then
        return
    end

    DCCollectionCharDB = DCCollectionCharDB or {}
    DCCollectionCharDB.lastAppliedOutfit = {
        name = tostring(name or ""),
        source = tostring(source or ""),
        slots = slotsByEquipSlot,
        savedAt = time(),
    }
end

function DC:_LoginOutfitStateMatches(savedSlots, currentState)
    if type(savedSlots) ~= "table" then
        return true
    end

    local state = currentState or self.transmogState or {}
    for slotStr, savedVal in pairs(savedSlots) do
        local slotKey = tostring(slotStr)
        local saved = tonumber(savedVal) or 0
        local current = tonumber(state[slotKey]) or 0
        if current ~= saved then
            return false
        end
    end
    return true
end

function DC:MaybeApplyLastOutfitOnLogin(currentState)
    if not self._pendingLoginOutfitApply or self._loginOutfitApplied then
        return
    end

    local now = (GetTime and GetTime()) or time()
    if self._loginOutfitApplyExpiresAt and now > self._loginOutfitApplyExpiresAt then
        self._pendingLoginOutfitApply = nil
        return
    end

    if not (self.IsProtocolReady and self:IsProtocolReady()) then
        return
    end

    local saved = DCCollectionCharDB and DCCollectionCharDB.lastAppliedOutfit
    if not (saved and type(saved.slots) == "table") then
        self._pendingLoginOutfitApply = nil
        return
    end

    local filteredSlots = {}
    for slotStr, appearanceId in pairs(saved.slots) do
        local equipSlot = tonumber(slotStr)
        if equipSlot ~= nil then
            local invSlotId = equipSlot + 1
            if GetInventoryItemID("player", invSlotId) then
                local n = tonumber(appearanceId) or 0
                if n <= 0 then
                    filteredSlots[tostring(equipSlot)] = n
                else
                    local isCompatible = true
                    if self.Wardrobe and
                        type(self.Wardrobe.IsOutfitAppearanceCompatibleWithEquipped) == "function" then
                        isCompatible = self.Wardrobe:IsOutfitAppearanceCompatibleWithEquipped(invSlotId, equipSlot, n)
                    end

                    if isCompatible then
                        filteredSlots[tostring(equipSlot)] = n
                    end
                end
            end
        end
    end

    saved.slots = filteredSlots
    DCCollectionCharDB.lastAppliedOutfit = saved

    if self:_LoginOutfitStateMatches(filteredSlots, currentState) then
        self._pendingLoginOutfitApply = nil
        self._loginOutfitApplied = true
        return
    end

    local entries
    local canBatch = type(self.ApplyTransmogBatchByEquipmentSlot) == "function"
    if canBatch then
        entries = {}
    end

    for slotStr, appearanceId in pairs(filteredSlots) do
        local equipSlot = tonumber(slotStr)
        if equipSlot ~= nil then
            local invSlotId = equipSlot + 1
            if GetInventoryItemID("player", invSlotId) then
                local n = tonumber(appearanceId) or 0
                if canBatch then
                    if n <= 0 then
                        table.insert(entries, { slot = equipSlot, clear = true })
                    else
                        table.insert(entries, { slot = equipSlot, appearanceId = n, clear = false })
                    end
                else
                    if n <= 0 then
                        if self.RequestClearTransmogByEquipmentSlot then
                            self:RequestClearTransmogByEquipmentSlot(equipSlot)
                        end
                    else
                        if self.RequestSetTransmogByEquipmentSlot then
                            self:RequestSetTransmogByEquipmentSlot(equipSlot, n)
                        end
                    end
                end
            end
        end
    end

    if canBatch and entries and #entries > 0 then
        -- HandleError drops the slots the server refuses from the saved outfit, else they fail at every login.
        self._loginOutfitApplySentAt = now
        self:ApplyTransmogBatchByEquipmentSlot(entries)
    end

    self._loginOutfitApplied = true
    self._pendingLoginOutfitApply = nil
end

-- Refusals that will repeat on every login: the appearance is unknown, locked or does not fit the equipped item.
local LOGIN_OUTFIT_DROP_REASONS = {
    no_compatible_variant = true,
    not_unlocked = true,
    invalid_slot = true,
}

-- Called with the per-slot reasons of a refused or partial batch. Returns how many slots left the saved outfit, or
-- nil when the reply does not belong to the login re-apply (it is answered within seconds).
function DC:PruneLastOutfitAfterLoginApply(perSlot)
    local sentAt = self._loginOutfitApplySentAt
    self._loginOutfitApplySentAt = nil
    if not sentAt or type(perSlot) ~= "table" then
        return nil
    end

    local now = (GetTime and GetTime()) or time()
    if now - sentAt > 15 then
        return nil
    end

    local saved = DCCollectionCharDB and DCCollectionCharDB.lastAppliedOutfit
    local slots = saved and saved.slots
    if type(slots) ~= "table" then
        return 0
    end

    local dropped = 0
    for slotKey, reason in pairs(perSlot) do
        if type(reason) == "table" then
            reason = reason.reason or reason.status
        end
        if LOGIN_OUTFIT_DROP_REASONS[tostring(reason)] then
            local key = tostring(slotKey)
            local numericKey = tonumber(slotKey)
            if slots[key] ~= nil or (numericKey and slots[numericKey] ~= nil) then
                slots[key] = nil
                if numericKey then
                    slots[numericKey] = nil
                end
                dropped = dropped + 1
            end
        end
    end
    return dropped
end

-- ============================================================================
-- STATE MANAGEMENT
-- ============================================================================

DC.isLoaded = false
DC.isDataReady = false

-- Creating chat windows too early (during ADDON_LOADED/cache init) can explode inside
-- FrameXML's chat fade code on some clients. Only attempt after the UI is fully in-world.
DC._chatUiReady = false

-- ============================================================================
-- UTILITY FUNCTIONS
-- ============================================================================

function DC:Print(msg)
    if DEFAULT_CHAT_FRAME then
        DEFAULT_CHAT_FRAME:AddMessage("|cff00ff00[DC-Collection]|r " .. tostring(msg or ""))
    end
end

local function FindChatWindowIndexByName(windowName)
    if not windowName or windowName == "" then return nil end
    if not GetChatWindowInfo then return nil end
    for i = 1, NUM_CHAT_WINDOWS do
        local name = GetChatWindowInfo(i)
        if name == windowName then
            return i
        end
    end
    return nil
end

function DC:GetChatFrameByWindowName(windowName)
    local index = FindChatWindowIndexByName(windowName)
    if not index then return nil end
    return _G["ChatFrame" .. index]
end

function DC:EnsureChatWindow(windowName)
    if not windowName or windowName == "" then return nil end
    local frame = self:GetChatFrameByWindowName(windowName)
    if frame then
        return frame
    end
    if not self._chatUiReady then
        return nil
    end
    if FCF_OpenNewWindow then
        -- Protect against FrameXML errors inside FCF_OpenNewWindow/FCF_FadeInChatFrame.
        pcall(FCF_OpenNewWindow, windowName)
    end
    frame = self:GetChatFrameByWindowName(windowName)
    -- A new tab gets stock's default chat set (Say, Guild, Party, ...); a debug tab
    -- must not duplicate that chat.
    if frame and ChatFrame_RemoveAllMessageGroups and ChatFrame_RemoveAllChannels then
        pcall(ChatFrame_RemoveAllMessageGroups, frame)
        pcall(ChatFrame_RemoveAllChannels, frame)
    end
    return frame
end

function DC:GetDcDebugChatFrame()
    -- Prefer DC-QoS' configured debug tab if present.
    local qos = rawget(_G, "DCQOS")
    if qos and type(qos.GetDcDebugChatFrame) == "function" then
        local ok, frame = pcall(qos.GetDcDebugChatFrame, qos)
        if ok and frame then
            return frame
        end
    end

    local name = (DCCollectionDB and DCCollectionDB.dcDebugTabName) or "DCDebug"
    return self:GetChatFrameByWindowName(name)
end

function DC:Debug(msg)
    if DCCollectionDB and DCCollectionDB.debugMode then
        local line = "|cff888888[DC-Collection Debug]|r " .. tostring(msg or "")

        local target = nil
        if DCCollectionDB and DCCollectionDB.routeDcDebugToTab ~= false then
            target = self:GetDcDebugChatFrame() or self:EnsureChatWindow((DCCollectionDB and DCCollectionDB.dcDebugTabName) or "DCDebug")
        end

        if target and target.AddMessage then
            target:AddMessage(line)
            return
        end

        if DEFAULT_CHAT_FRAME and DEFAULT_CHAT_FRAME.AddMessage then
            DEFAULT_CHAT_FRAME:AddMessage(line)
        end
    end
end

function DC:GetRarityColor(rarity)
    return self.RarityColors[rarity] or self.RarityColors[0]
end

function DC:FormatNumber(num)
    if not num then return "0" end
    if num >= 1000000 then
        return string.format("%.1fM", num / 1000000)
    elseif num >= 1000 then
        return string.format("%.1fK", num / 1000)
    end
    return tostring(num)
end

function DC:FormatCurrency(tokens, emblems)
    local parts = {}
    if tokens and tokens > 0 then
        table.insert(parts, "|cffffd700" .. self:FormatNumber(tokens) .. "|r " .. L.CURRENCY_TOKENS)
    end
    if emblems and emblems > 0 then
        table.insert(parts, "|cffa335ee" .. self:FormatNumber(emblems) .. "|r " .. L.CURRENCY_EMBLEMS)
    end
    return table.concat(parts, " + ")
end

-- Centralized currency getter.
-- Prefers DCAddonProtocol's shared balance (when present), falls back to DC.currency.
function DC:GetCurrencyBalances()
    local tokens, essence

    local central = rawget(_G, "DCAddonProtocol")
    if central then
        -- Common patterns used across DC addons.
        local getters = {
            central.GetServerCurrencyBalance,
            central.GetCurrencyBalance,
            central.GetCurrencyBalances,
        }

        for _, getter in ipairs(getters) do
            if type(getter) == "function" then
                local ok, a, b = pcall(getter, central)
                if ok then
                    if type(a) == "table" then
                        local byItem = a.byItemId or a.by_item_id
                        tokens = a.tokens or a.token or (byItem and byItem[central.TOKEN_ITEM_ID or 300311])
                        essence = a.emblems or a.essence or (byItem and byItem[central.ESSENCE_ITEM_ID or 300312])
                    else
                        tokens = a
                        essence = b
                    end
                    break
                end
            end
        end

        -- Some builds expose the helpers under central.DCCentral.
        if (tokens == nil or essence == nil) and type(central.DCCentral) == "table" then
            local c = central.DCCentral
            local getter = c.GetServerCurrencyBalance or c.GetCurrencyBalance or c.GetCurrencyBalances
            if type(getter) == "function" then
                local ok, a, b = pcall(getter, c)
                if ok then
                    if type(a) == "table" then
                        local byItem = a.byItemId or a.by_item_id
                        tokens = tokens or a.tokens or a.token or (byItem and byItem[central.TOKEN_ITEM_ID or 300311])
                        essence = essence or a.emblems or a.essence or (byItem and byItem[central.ESSENCE_ITEM_ID or 300312])
                    else
                        tokens = tokens or a
                        essence = essence or b
                    end
                end
            end
        end
    end

    tokens = tonumber(tokens) or (self.currency and self.currency.tokens) or 0
    essence = tonumber(essence) or (self.currency and self.currency.emblems) or 0
    return tokens, essence
end

-- Normalize texture paths across 3.3.5a APIs.
-- Some servers/helpers provide icon names like "INV_Misc_QuestionMark" instead of full paths.
function DC:NormalizeTexturePath(texture, fallback)
    if type(texture) ~= "string" then
        return fallback
    end

    local tex = texture
    if tex == "" then
        return fallback
    end

    -- Already a full path (Interface\\Icons\\...) or any other path.
    if string.find(tex, "\\", 1, true) or string.find(tex, "/", 1, true) then
        return tex
    end

    -- Common icon name -> full path
    return "Interface\\Icons\\" .. tex
end

function DC:CreateCenteredPagerFrame(parent, options)
    if not parent then
        return nil
    end

    options = options or {}

    local frame = CreateFrame("Frame", nil, parent)
    frame:ClearAllPoints()

    local frameHeight = options.height or 25
    local hasInsets =
        options.leftInset ~= nil or
        options.rightInset ~= nil or
        options.bottomInset ~= nil

    if hasInsets then
        frame:SetPoint(
            "BOTTOMLEFT",
            parent,
            "BOTTOMLEFT",
            options.leftInset or 0,
            options.bottomInset or 0)
        frame:SetPoint(
            "BOTTOMRIGHT",
            parent,
            "BOTTOMRIGHT",
            -(options.rightInset or 0),
            options.bottomInset or 0)
        frame:SetHeight(frameHeight)
    else
        frame:SetSize(options.width or 200, frameHeight)
        frame:SetPoint(
            options.point or "CENTER",
            options.relativeTo or parent,
            options.relativePoint or options.point or "CENTER",
            options.xOffset or 0,
            options.yOffset or 0)
    end

    if options.frameStrata then
        frame:SetFrameStrata(options.frameStrata)
    end

    if options.frameLevel then
        frame:SetFrameLevel(options.frameLevel)
    end

    if (options.leftGroupWidth or 0) > 0 then
        local leftGroup = CreateFrame("Frame", nil, frame)
        leftGroup:SetPoint(
            "LEFT",
            frame,
            "LEFT",
            options.leftGroupInset or 0,
            0)
        leftGroup:SetSize(options.leftGroupWidth, frameHeight)
        frame.leftGroup = leftGroup
    end

    if (options.rightGroupWidth or 0) > 0 then
        local rightGroup = CreateFrame("Frame", nil, frame)
        rightGroup:SetPoint(
            "RIGHT",
            frame,
            "RIGHT",
            -(options.rightGroupInset or 0),
            0)
        rightGroup:SetSize(options.rightGroupWidth, frameHeight)
        frame.rightGroup = rightGroup
    end

    local pagerWidth = options.pagerWidth or options.width or 110
    local pagerHeight = options.pagerHeight or math.min(frameHeight, 22)
    local pager = CreateFrame("Frame", nil, frame)
    pager:SetSize(pagerWidth, pagerHeight)
    pager:SetPoint(
        "CENTER",
        frame,
        "CENTER",
        options.pagerOffsetX or 0,
        options.pagerOffsetY or 0)

    local pageText = pager:CreateFontString(
        nil,
        "OVERLAY",
        options.pageFontObject or "GameFontNormal")
    pageText:SetPoint("CENTER", pager, "CENTER", 0, 0)
    pageText:SetText(options.pageText or "Page 1 of 1")

    local function CreatePagerButton()
        if options.buttonTemplate then
            return CreateFrame("Button", nil, pager, options.buttonTemplate)
        end

        return CreateFrame("Button", nil, pager)
    end

    local buttonWidth = options.buttonWidth or 30
    local buttonHeight = options.buttonHeight or 20
    local prevBtn = CreatePagerButton()
    prevBtn:SetSize(buttonWidth, buttonHeight)

    local nextBtn = CreatePagerButton()
    nextBtn:SetSize(buttonWidth, buttonHeight)

    if options.buttonLayout == "adjacent" then
        local buttonGap = options.buttonGap or 5
        prevBtn:SetPoint("RIGHT", pageText, "LEFT", -buttonGap, 0)
        nextBtn:SetPoint("LEFT", pageText, "RIGHT", buttonGap, 0)
    else
        local edgePadding = options.pagerEdgePadding
        if edgePadding == nil then
            edgePadding = 5
        end

        prevBtn:SetPoint("LEFT", pager, "LEFT", edgePadding, 0)
        nextBtn:SetPoint("RIGHT", pager, "RIGHT", -edgePadding, 0)
    end

    if options.prevText ~= false then
        prevBtn:SetText(options.prevText or "<")
    end

    if options.nextText ~= false then
        nextBtn:SetText(options.nextText or ">")
    end

    if type(options.onPrev) == "function" then
        prevBtn:SetScript("OnClick", options.onPrev)
    end

    if type(options.onNext) == "function" then
        nextBtn:SetScript("OnClick", options.onNext)
    end

    if type(options.configurePrevButton) == "function" then
        options.configurePrevButton(prevBtn)
    end

    if type(options.configureNextButton) == "function" then
        options.configureNextButton(nextBtn)
    end

    frame.pager = pager
    frame.pageText = pageText
    frame.prevBtn = prevBtn
    frame.nextBtn = nextBtn

    return frame
end

-- ============================================================================
-- SOURCE FORMATTING
-- ============================================================================

local function DecodeStructuredSourceStringValue(value)
    if type(value) ~= "string" then
        return value
    end

    local decoded = value
    decoded = decoded:gsub('\\n', ' ')
    decoded = decoded:gsub('\\r', ' ')
    decoded = decoded:gsub('\\t', ' ')
    decoded = decoded:gsub('\\"', '"')
    decoded = decoded:gsub('\\/', '/')
    decoded = decoded:gsub('\\\\', '\\')
    return decoded
end

local function ParseStructuredSourceString(source)
    if type(source) ~= "string" then
        return nil
    end

    local trimmed = source:match('^%s*(.-)%s*$') or ""
    if trimmed == "" then
        return ""
    end

    local first = trimmed:sub(1, 1)
    if first ~= "{" and first ~= "[" then
        return nil
    end

    if not trimmed:find('"type"', 1, true) and
       not trimmed:find('"sourceText"', 1, true) and
       not trimmed:find('"name"', 1, true) then
        return nil
    end

    local function ReadStringField(key)
        local raw = trimmed:match('"' .. key .. '"%s*:%s*"(.-)"')
        if raw and raw ~= "" then
            return DecodeStructuredSourceStringValue(raw)
        end
        return nil
    end

    local function ReadNumberField(key)
        return tonumber(trimmed:match('"' .. key .. '"%s*:%s*(%d+)'))
    end

    local sourceType = ReadStringField("type")
    if type(sourceType) == "string" then
        sourceType = string.lower(sourceType)
    end

    local sourceText = ReadStringField("sourceText") or ReadStringField("text")
    if sourceText and sourceText ~= "" then
        return sourceText
    end

    local sourceName =
        ReadStringField("name") or
        ReadStringField("sourceName") or
        ReadStringField("npc") or
        ReadStringField("vendor") or
        ReadStringField("boss")

    if sourceType == "vendor" then
        return sourceName and ("Vendor: " .. sourceName) or "Vendor"
    end

    if sourceType == "drop" then
        return sourceName and ("Drop: " .. sourceName) or "Drop"
    end

    if sourceType == "quest" then
        local questId = ReadNumberField("questId") or ReadNumberField("id")
        if questId then
            return "Quest: #" .. tostring(questId)
        end
        return sourceName and ("Quest: " .. sourceName) or "Quest"
    end

    if sourceType == "item" then
        if sourceName and sourceName ~= "" then
            return "Item: " .. sourceName
        end

        local itemId = ReadNumberField("itemId") or ReadNumberField("id")
        if itemId then
            local itemName, itemLink = GetItemInfo(itemId)
            if itemLink then
                return "Item: " .. itemLink
            elseif itemName then
                return "Item: " .. itemName
            end
            return "Item ID: " .. tostring(itemId)
        end

        return "Item"
    end

    if sourceType == "spell" then
        local spellId = ReadNumberField("spellId") or ReadNumberField("id")
        if spellId then
            local spellName = GetSpellInfo(spellId)
            if spellName then
                return "Spell: " .. spellName
            end
            return "Spell ID: " .. tostring(spellId)
        end
        return sourceName and ("Spell: " .. sourceName) or "Spell"
    end

    if sourceName and sourceName ~= "" then
        return sourceName
    end

    return nil
end

function DC:FormatSource(source)
    if not source then
        return ""
    end

    local t = type(source)
    if t == "string" then
        local parsed = ParseStructuredSourceString(source)
        return parsed or source
    end

    if t ~= "table" then
        return tostring(source)
    end

    local sourceType = source.type or source.Type
    if type(sourceType) ~= "string" then
        sourceType = "unknown"
    end

    if sourceType == "vendor" then
        local npc = source.npc or source.vendor or source.name
        if type(npc) == "string" and npc ~= "" then
            return "Vendor: " .. npc
        end
        local npcEntry = source.npcEntry or source.npc_entry or source.creatureEntry
        if npcEntry then
            return "Vendor (NPC " .. tostring(npcEntry) .. ")"
        end
        return "Vendor"
    end

    if sourceType == "drop" then
        local boss = source.boss or source.creature
        local dropRate = source.dropRate or source.chance
        local text = "Drop"
        if type(boss) == "string" and boss ~= "" then
            text = text .. ": " .. boss
        end
        if type(dropRate) == "number" then
            text = text .. string.format(" (%.1f%%)", dropRate)
        end
        return text
    end

    if sourceType == "quest" then
        local questId = source.questId or source.quest_id or source.id
        if questId then
            return "Quest: #" .. tostring(questId)
        end
        return "Quest"
    end

    if sourceType == "unknown" then
        local itemId = source.itemId or source.item_id or source.itemID
        if itemId then
            local itemName, itemLink = GetItemInfo(itemId)
            if itemLink then
                return "Item: " .. itemLink
            elseif itemName then
                return "Item: " .. itemName
            else
                -- If item info is not cached, return a placeholder that doesn't look like an error
                return "Item ID: " .. tostring(itemId)
            end
        end
        return "Unknown Source"
    end

    -- Fallback: display the type string.
    return tostring(sourceType)
end

function DC:GetSourceSortKey(source)
    local s = self:FormatSource(source) or ""
    return string.lower(s)
end

-- ============================================================================
-- SETTINGS MANAGEMENT
-- ============================================================================

function DC:LoadSettings()
    -- Account-wide settings
    DCCollectionDB = DCCollectionDB or {}
    for key, value in pairs(defaults) do
        if DCCollectionDB[key] == nil then
            DCCollectionDB[key] = value
        end
    end

    -- Restore cached recent additions (My Collection overview)
    if type(DCCollectionDB.recentAdditions) == "table" then
        self.recentAdditions = DCCollectionDB.recentAdditions
        self:RehydrateRecentAdditions()
    end
    
    -- Character-specific settings
    DCCollectionCharDB = DCCollectionCharDB or {}
    for key, value in pairs(charDefaults) do
        if DCCollectionCharDB[key] == nil then
            DCCollectionCharDB[key] = value
        end
    end
end

function DC:SaveSetting(key, value, isCharacter)
    if isCharacter then
        DCCollectionCharDB = DCCollectionCharDB or {}
        DCCollectionCharDB[key] = value
    else
        DCCollectionDB = DCCollectionDB or {}
        DCCollectionDB[key] = value
    end
end

function DC:GetSetting(key, isCharacter)
    if isCharacter then
        return DCCollectionCharDB and DCCollectionCharDB[key]
    else
        return DCCollectionDB and DCCollectionDB[key]
    end
end

-- ============================================================================
-- COLLECTION DATA ACCESS
-- ============================================================================

function DC:GetCollectionCount(collectionType)
    local stats = self.stats[collectionType]
    if stats then
        return stats.owned, stats.total
    end
    return 0, 0
end

function DC:GetTotalCount()
    local owned, total = 0, 0
    for _, stats in pairs(self.stats) do
        owned = owned + stats.owned
        total = total + stats.total
    end
    return owned, total
end

function DC:IsCollected(collectionType, id)
    local collection = self.collections[collectionType]
    return collection and collection[id] ~= nil
end

function DC:IsFavorite(collectionType, id)
    local collection = self.collections[collectionType]
    local item = collection and collection[id]
    return item and item.is_favorite
end

function DC:IsOnWishlist(collectionType, id)
    local normalizedTypeId = nil
    local normalizedTypeName = nil

    if type(collectionType) == "number" then
        normalizedTypeId = collectionType
        if type(self.GetTypeNameFromId) == "function" then
            normalizedTypeName = self:GetTypeNameFromId(collectionType)
        end
    elseif type(collectionType) == "string" then
        normalizedTypeName = string.lower(collectionType)
        if type(self.GetTypeIdFromName) == "function" then
            normalizedTypeId = self:GetTypeIdFromName(collectionType)
        end
    end

    local normalizedEntryId = tonumber(id) or id

    for _, item in ipairs(self.wishlist) do
        local wishTypeId = tonumber(item.typeId or item.type_id or item.type)
        local wishTypeName = item.type or item.collection_type
        if type(wishTypeName) == "string" then
            wishTypeName = string.lower(wishTypeName)
        elseif wishTypeId and type(self.GetTypeNameFromId) == "function" then
            wishTypeName = self:GetTypeNameFromId(wishTypeId)
        end

        local wishEntryId = tonumber(item.itemId or item.item_id or item.entryId or item.entry_id) or
            (item.itemId or item.item_id or item.entryId or item.entry_id)

        if wishEntryId == normalizedEntryId and
           ((normalizedTypeId and wishTypeId == normalizedTypeId) or
            (normalizedTypeName and wishTypeName == normalizedTypeName)) then
            return true
        end
    end
    return false
end

-- ============================================================================
-- MAIN FRAME TOGGLE
-- ============================================================================

function DC:Toggle()
    -- Always go through the MainFrame show/hide helpers so the UI
    -- performs initial data requests and tab/layout selection.
    if type(self.ToggleMainFrame) == "function" then
        self:ToggleMainFrame()
        return
    end

    -- Fallback (shouldn't happen): keep previous behavior.
    if self.MainFrame then
        if self.MainFrame:IsShown() then
            self.MainFrame:Hide()
        else
            self.MainFrame:Show()
        end
    else
        self:CreateMainFrame()
        if self.MainFrame then
            self.MainFrame:Show()
        end
    end
end

function DC:Show()
    -- Prefer the managed show path so the frame isn't displayed "half-initialized".
    if type(self.ShowMainFrame) == "function" then
        self:ShowMainFrame()
        return
    end

    -- Fallback
    if not self.MainFrame then
        self:CreateMainFrame()
    end
    if self.MainFrame then
        self.MainFrame:Show()
    end
end

function DC:Hide()
    if type(self.HideMainFrame) == "function" then
        self:HideMainFrame()
        return
    end

    if self.MainFrame then
        self.MainFrame:Hide()
    end
end

function DC:OpenTab(tabName)
    self:Show()
    if self.MainFrame and self.MainFrame.SelectTab then
        self.MainFrame:SelectTab(tabName)
    end
end

function DC:OpenSettings()
    -- Open Interface Options panel
    if self.optionsPanel then
        InterfaceOptionsFrame_OpenToCategory(self.optionsPanel)
        InterfaceOptionsFrame_OpenToCategory(self.optionsPanel)  -- WoW bug workaround
    else
        self:CreateOptionsPanel()
        if self.optionsPanel then
            InterfaceOptionsFrame_OpenToCategory(self.optionsPanel)
            InterfaceOptionsFrame_OpenToCategory(self.optionsPanel)
        else
            self:Print("Settings panel could not be created.")
        end
    end
end

function DC:CreateOptionsPanel()
    if self.optionsPanel then
        return self.optionsPanel
    end

    if not InterfaceOptions_AddCategory then
        return nil
    end

    local panel = CreateFrame("Frame", "DCCollectionOptionsPanel", InterfaceOptionsFramePanelContainer)
    panel.name = "DC-Collection"

    local title = panel:CreateFontString(nil, "ARTWORK", "GameFontNormalLarge")
    title:SetPoint("TOPLEFT", 16, -16)
    title:SetText("DC-Collection")

    local subtitle = panel:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    subtitle:SetPoint("TOPLEFT", title, "BOTTOMLEFT", 0, -8)
    subtitle:SetText("Account-wide collection UI settings")

    local optionIndex = 0
    local function NextOptionName(prefix)
        optionIndex = optionIndex + 1
        return panel:GetName() .. prefix .. tostring(optionIndex)
    end

    local function CreateCheckbox(text, tooltip, offsetY, getValue, setValue)
        local cb = CreateFrame("CheckButton", NextOptionName("Check"), panel, "InterfaceOptionsCheckButtonTemplate")
        cb:SetPoint("TOPLEFT", 16, offsetY)

        local label = cb.Text or _G[cb:GetName() .. "Text"]
        if label then
            label:SetText(text)
        end
        cb.tooltipText = tooltip
        cb:SetScript("OnShow", function(self)
            self:SetChecked(getValue() and true or false)
        end)
        cb:SetScript("OnClick", function(self)
            setValue(self:GetChecked() and true or false)
        end)
        return cb
    end

    local function CreateSlider(text, tooltip, offsetY, minVal, maxVal, step, getValue, setValue, formatFunc)
        local s = CreateFrame("Slider", NextOptionName("Slider"), panel, "OptionsSliderTemplate")
        s:SetPoint("TOPLEFT", 16, offsetY)
        s:SetMinMaxValues(minVal, maxVal)
        s:SetValueStep(step)
        if type(s.SetObeyStepOnDrag) == "function" then
            s:SetObeyStepOnDrag(true)
        end
        s.tooltipText = tooltip

        local textFS = s.Text or _G[s:GetName() .. "Text"]
        local lowFS = s.Low or _G[s:GetName() .. "Low"]
        local highFS = s.High or _G[s:GetName() .. "High"]

        if textFS then textFS:SetText(text) end
        if lowFS then lowFS:SetText(tostring(minVal)) end
        if highFS then highFS:SetText(tostring(maxVal)) end

        local valueText = panel:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
        valueText:SetPoint("TOPLEFT", s, "TOPRIGHT", 12, -2)

        local function UpdateLabel(val)
            if formatFunc then
                valueText:SetText(formatFunc(val))
            else
                valueText:SetText(tostring(val))
            end
        end

        s:SetScript("OnShow", function(self)
            local v = getValue()
            if type(v) ~= "number" then v = minVal end
            self:SetValue(v)
            UpdateLabel(v)
        end)
        s:SetScript("OnValueChanged", function(self, value)
            value = math.floor((value / step) + 0.5) * step
            setValue(value)
            UpdateLabel(value)
        end)

        return s
    end

    local function CreateButton(text, tooltip, offsetY, onClick)
        local b = CreateFrame("Button", NextOptionName("Button"), panel, "UIPanelButtonTemplate")
        b:SetPoint("TOPLEFT", 16, offsetY)
        b:SetSize(160, 22)
        b:SetText(text)
        b.tooltipText = tooltip
        b:SetScript("OnClick", function()
            if type(onClick) == "function" then
                onClick()
            end
        end)
        return b
    end

    -- Checkboxes
    CreateCheckbox(
        "Enable server sync",
        "When enabled, the addon requests updates from the server.",
        -60,
        function() return self:GetSetting("enableServerSync") end,
        function(v) self:SaveSetting("enableServerSync", v) end
    )

    CreateCheckbox(
        "Show collection notifications",
        "Show chat notifications when new items are learned.",
        -90,
        function() return self:GetSetting("showCollectionNotifications") end,
        function(v) self:SaveSetting("showCollectionNotifications", v) end
    )

    CreateCheckbox(
        "Show wishlist alerts",
        "Show alerts when an item on your wishlist becomes available.",
        -120,
        function() return self:GetSetting("showWishlistAlerts") end,
        function(v) self:SaveSetting("showWishlistAlerts", v) end
    )

    CreateCheckbox(
        "Play sounds",
        "Play UI sounds for certain collection events.",
        -150,
        function() return self:GetSetting("playSounds") end,
        function(v) self:SaveSetting("playSounds", v) end
    )

    CreateCheckbox(
        "Show tooltips",
        "Show tooltips when hovering collection items.",
        -180,
        function() return self:GetSetting("showTooltips") end,
        function(v) self:SaveSetting("showTooltips", v) end
    )

    CreateCheckbox(
        "Remember filters",
        "Remember your last used filters per character.",
        -210,
        function() return self:GetSetting("rememberFilters") end,
        function(v) self:SaveSetting("rememberFilters", v) end
    )

    CreateCheckbox(
        "Debug mode",
        "Enables verbose debug output in chat.",
        -240,
        function() return self:GetSetting("debugMode") end,
        function(v) self:SaveSetting("debugMode", v) end
    )

    CreateButton(
        "Refresh cache",
        "Clears local cache and requests fresh data from the server.",
        -270,
        function() self:RefreshCacheNow() end
    )

    CreateButton(
        "Test server collections",
        "Requests definitions + collection per type and prints counts in chat.",
        -295,
        function() self:RunServerCollectionsTest() end
    )

    -- Sliders
    CreateSlider(
        "Grid columns",
        "How many columns are shown in the collection grid.",
        -325,
        3, 10, 1,
        function() return self:GetSetting("gridColumns") end,
        function(v)
            self:SaveSetting("gridColumns", v)
            if self.MainFrame and self.MainFrame:IsShown() and self.RefreshGrid then
                self:RefreshGrid()
            end
        end
    )

    CreateSlider(
        "Grid icon size",
        "Icon size (in pixels) for items in the grid.",
        -375,
        32, 64, 1,
        function() return self:GetSetting("gridIconSize") end,
        function(v)
            self:SaveSetting("gridIconSize", v)
            if self.MainFrame and self.MainFrame:IsShown() and self.RefreshGrid then
                self:RefreshGrid()
            end
        end
    )

    InterfaceOptions_AddCategory(panel)
    self.optionsPanel = panel

    -- Communication sub-panel (looks like other DC addons: separate category)
    local comm = CreateFrame("Frame", "DCCollectionOptionsPanelComm", InterfaceOptionsFramePanelContainer)
    comm.name = "Communication"
    comm.parent = panel.name

    local commTitle = comm:CreateFontString(nil, "ARTWORK", "GameFontNormalLarge")
    commTitle:SetPoint("TOPLEFT", 16, -16)
    commTitle:SetText("DC-Collection")

    local commSubtitle = comm:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    commSubtitle:SetPoint("TOPLEFT", commTitle, "BOTTOMLEFT", 0, -8)
    commSubtitle:SetText("Communication settings")

    local commIndex = 0
    local function NextCommName(prefix)
        commIndex = commIndex + 1
        return comm:GetName() .. prefix .. tostring(commIndex)
    end

    local function CommCheckbox(text, tooltip, offsetY, getValue, setValue)
        local cb = CreateFrame("CheckButton", NextCommName("Check"), comm, "InterfaceOptionsCheckButtonTemplate")
        cb:SetPoint("TOPLEFT", 16, offsetY)

        local label = cb.Text or _G[cb:GetName() .. "Text"]
        if label then
            label:SetText(text)
        end
        cb.tooltipText = tooltip
        cb:SetScript("OnShow", function(self)
            self:SetChecked(getValue() and true or false)
        end)
        cb:SetScript("OnClick", function(self)
            setValue(self:GetChecked() and true or false)
        end)
        return cb
    end

    CommCheckbox(
        "Enable server sync",
        "When disabled, the addon will not request data from the server.",
        -60,
        function() return self:GetSetting("enableServerSync") end,
        function(v) self:SaveSetting("enableServerSync", v) end
    )

    CommCheckbox(
        "Auto sync on login",
        "When enabled, the addon automatically requests data shortly after login.",
        -90,
        function() return self:GetSetting("autoSyncOnLogin") end,
        function(v) self:SaveSetting("autoSyncOnLogin", v) end
    )

    CommCheckbox(
        "Background wardrobe sync",
        "When enabled, transmog (wardrobe) data can sync in the background (even if the UI is closed).",
        -120,
        function() return self:GetSetting("backgroundWardrobeSync") end,
        function(v)
            self:SaveSetting("backgroundWardrobeSync", v)
            if v then
                self:StartBackgroundWardrobeSync()
            end
        end
    )

    CommCheckbox(
        "Debug mode",
        "Enables verbose debug output in chat.",
        -150,
        function() return self:GetSetting("debugMode") end,
        function(v) self:SaveSetting("debugMode", v) end
    )

    InterfaceOptions_AddCategory(comm)
    self.optionsPanelComm = comm
    return panel
end

-- ============================================================================
-- SERVER TEST / DIAGNOSTICS
-- ============================================================================

local function CountMap(t)
    if type(t) ~= "table" then
        return 0
    end
    local n = 0
    for _ in pairs(t) do
        n = n + 1
    end
    return n
end

function DC:RunServerCollectionsTest()
    if type(self.IsProtocolReady) == "function" and not self:IsProtocolReady() then
        self:Print("Server protocol not ready.")
        return
    end

    self._serverCollectionsTestActive = true
    self._serverCollectionsTestStarted = time()

    self:Print("[DC-Collection] Running server collections test...")

    if type(self.RequestStats) == "function" then
        self:RequestStats()
    end

    local types = { "mounts", "pets", "toys", "heirlooms", "titles" }
    for _, t in ipairs(types) do
        if type(self.RequestDefinitions) == "function" then
            self:RequestDefinitions(t)
        end
        if type(self.RequestCollection) == "function" then
            self:RequestCollection(t)
        end
    end

    -- Transmog definitions can be huge; fetch a single page only.
    self._serverTestNoTransmogPaging = true
    if type(self.SendMessage) == "function" and self.Opcodes and self.Opcodes.CMSG_GET_DEFINITIONS then
        self:SendMessage(self.Opcodes.CMSG_GET_DEFINITIONS, { type = "transmog", offset = 0, limit = 200 })
    elseif type(self.RequestDefinitions) == "function" then
        self:RequestDefinitions("transmog")
    end
    if type(self.RequestCollection) == "function" then
        self:RequestCollection("transmog")
    end

    -- Also test the slot-based transmog endpoint for the reported problem slots.
    if type(self.SendMessage) == "function" and self.Opcodes and self.Opcodes.CMSG_GET_TRANSMOG_SLOT_ITEMS then
        self:SendMessage(self.Opcodes.CMSG_GET_TRANSMOG_SLOT_ITEMS, { slot = 283, page = 1 }) -- Head
        self:SendMessage(self.Opcodes.CMSG_GET_TRANSMOG_SLOT_ITEMS, { slot = 287, page = 1 }) -- Shoulder
        self:SendMessage(self.Opcodes.CMSG_GET_TRANSMOG_SLOT_ITEMS, { slot = 311, page = 1 }) -- Back
    end

    if type(self.After) == "function" then
        self.After(3, function()
            local reportTypes = { "mounts", "pets", "toys", "heirlooms", "titles", "transmog" }
            self:Print("[DC-Collection] Server test results (client cache snapshot):")
            for _, t in ipairs(reportTypes) do
                local defs = self.definitions and self.definitions[t]
                local coll = self.collections and self.collections[t]
                local stats = self.stats and self.stats[t]

                local defsCount = CountMap(defs)
                local collCount = CountMap(coll)

                local statsOwned = stats and (stats.owned or stats.collected) or nil
                local statsTotal = stats and stats.total or nil

                if statsOwned ~= nil and statsTotal ~= nil then
                    self:Print(string.format("  %s: defs=%d, coll=%d, stats=%d/%d", t, defsCount, collCount, statsOwned or 0, statsTotal or 0))
                else
                    self:Print(string.format("  %s: defs=%d, coll=%d", t, defsCount, collCount))
                end
            end

            self._serverCollectionsTestActive = nil
        end)
    else
        self._serverCollectionsTestActive = nil
    end
end

function DC:RefreshCacheNow()
    DCCollectionDB = DCCollectionDB or {}

    if type(self.ClearCache) == "function" then
        self:ClearCache()
    end

    if not self:IsProtocolReady() then
        self:Print("Server sync is disabled or not ready.")
        return
    end

    self:Print("Refreshing cache from server...")
    self:RequestFullSync()

    if self.MainFrame and self.MainFrame:IsShown() and type(self.RefreshCurrentTab) == "function" then
        self:RefreshCurrentTab()
    end
end

-- ============================================================================
-- SLASH COMMANDS
-- ============================================================================

SLASH_DCCOLLECTION1 = "/dccollection"
SLASH_DCCOLLECTION2 = "/dcc"
SLASH_DCCOLLECTION3 = "/collection"

SlashCmdList["DCCOLLECTION"] = function(msg)
    local cmd = string.lower(msg or "")
    
    if cmd == "" or cmd == "show" then
        DC:Toggle()
    elseif cmd == "mounts" then
        DC:OpenTab("mounts")
    elseif cmd == "pets" then
        DC:OpenTab("pets")
    elseif cmd == "toys" then
        -- DC:OpenTab looks for SelectTab on the frame, which has none, so on its
        -- own it only opens the window; select the tab directly.
        DC:Show()
        if DC.MainFrame and type(DC.SelectTab) == "function" then
            DC:SelectTab("toys")
        end
    elseif cmd == "heirlooms" then
        DC:OpenTab("heirlooms")
    elseif cmd == "transmog" then
        DC:OpenTab("transmog")
    elseif cmd == "titles" then
        DC:OpenTab("titles")
    elseif cmd == "shop" then
        DC:OpenTab("shop")
    elseif cmd == "wishlist" then
        DC:OpenTab("wishlist")
    elseif cmd == "settings" or cmd == "options" then
        DC:OpenSettings()
    elseif cmd == "sync" then
        DC:Print("Requesting full sync from server...")
        DC:RequestFullSync()
    elseif cmd == "debug" then
        DCCollectionDB.debugMode = not DCCollectionDB.debugMode
        DC:Print("Debug mode: " .. (DCCollectionDB.debugMode and "ON" or "OFF"))
    elseif cmd:match("^mountmodels") then
        local arg = cmd:match("^mountmodels%s+(%S+)")
        if arg == "on" then
            DCCollectionDB.mountModelPreview = true
        elseif arg == "off" then
            DCCollectionDB.mountModelPreview = false
        else
            DCCollectionDB.mountModelPreview = not DCCollectionDB.mountModelPreview
        end
        DC:Print("Mount model preview (SetModel): "
            .. (DCCollectionDB.mountModelPreview and "ON" or "OFF")
            .. " - WARNING: a malformed/unconverted custom mount .m2 will crash the client.")
    elseif cmd:match("^netlog") then
        local n = cmd:match("^netlog%s+(%d+)")
        if type(DC.DumpNetEventLog) == "function" then
            DC:DumpNetEventLog(tonumber(n) or 30)
        else
            DC:Print("Net log is not available in this build.")
        end
    elseif cmd == "netclear" then
        if type(DC.ClearNetEventLog) == "function" then
            DC:ClearNetEventLog()
            DC:Print("[NetLog] Cleared")
        end
    elseif cmd == "stats" then
        local owned, total = DC:GetTotalCount()
        DC:Print("Collection Statistics:")
        DC:Print(string.format("  Mounts: %d / %d", DC.stats.mounts.owned, DC.stats.mounts.total))
        DC:Print(string.format("  Pets: %d / %d", DC.stats.pets.owned, DC.stats.pets.total))
        local toyStats = DC.stats.toys or {}
        DC:Print(string.format("  Toys: %d / %d", tonumber(toyStats.owned) or 0, tonumber(toyStats.total) or 0))
        DC:Print(string.format("  Heirlooms: %d / %d", DC.stats.heirlooms.owned, DC.stats.heirlooms.total))
        DC:Print(string.format("  Total: %d / %d (%.1f%%)", owned, total, total > 0 and (owned/total*100) or 0))
        DC:Print(string.format("  Mount Speed Bonus: +%d%%", DC.mountSpeedBonus))
    elseif cmd == "currency" then
        DC:Print("Currency: " .. DC:FormatCurrency(DC.currency.tokens, DC.currency.emblems))
    elseif cmd == "help" then
        DC:Print("Available commands:")
        DC:Print("  /dcc - Toggle collection window")
        DC:Print("  /dcc mounts|pets|toys|heirlooms|transmog|titles - Open specific tab")
        DC:Print("  /dcc shop - Open collection shop")
        DC:Print("  /dcc wishlist - Open wishlist")
        DC:Print("  /dcc settings - Open settings panel")
        DC:Print("  /dcc sync - Request full data sync")
        DC:Print("  /dcc stats - Show collection statistics")
        DC:Print("  /dcc currency - Show current currency")
        DC:Print("  /dcc debug - Toggle debug mode")
        DC:Print("  /dcc netlog [N] - Show last N net events")
        DC:Print("  /dcc netclear - Clear net event log")
        DC:Print("  /dcc transport [refresh] - Show transport diagnostics or issue one-shot native refreshes")
        DC:Print("  /dcc cdbcprobe - Print static manifest and native loader probe")
    else
        DC:Print("Unknown command. Type /dcc help for a list of commands.")
    end
end

-- ============================================================================
-- EVENT HANDLING
-- ============================================================================

local eventFrame = CreateFrame("Frame", "DCCollectionEventFrame", UIParent)
local events = {}

-- WoW 3.3.5a compatibility: C_Timer does not exist.
local function After(seconds, callback)
    if type(C_Timer) == "table" and type(C_Timer.After) == "function" then
        return C_Timer.After(seconds, callback)
    end

    local f = CreateFrame("Frame")
    local elapsed = 0
    f:SetScript("OnUpdate", function(self, delta)
        elapsed = elapsed + (delta or 0)
        if elapsed >= (seconds or 0) then
            self:SetScript("OnUpdate", nil)
            local ok, err = pcall(callback)
            if not ok and DEFAULT_CHAT_FRAME then
                DEFAULT_CHAT_FRAME:AddMessage("|cffff0000[DC-Collection] Timer error:|r " .. tostring(err))
            end
        end
    end)
end

-- Expose After function for other modules (e.g., Protocol.lua)
DC.After = After

-- ============================================================================
-- BACKGROUND WARDROBE SYNC
-- ============================================================================

function DC:IsBackgroundWardrobeSyncEnabled()
    -- Treat nil as enabled (default-on) to keep wardrobe data warm in the background.
    -- Explicitly setting it to false in SavedVariables still disables the loop.
    if not DCCollectionDB then
        return true
    end
    if DCCollectionDB.backgroundWardrobeSync == nil then
        return true
    end
    return DCCollectionDB.backgroundWardrobeSync and true or false
end

function DC:StartBackgroundWardrobeSync()
    if self._bgWardrobeSyncLoopActive then
        return
    end

    self._bgWardrobeSyncLoopActive = true

    local function Tick()
        -- Stop the loop if the setting was disabled.
        if not self:IsBackgroundWardrobeSyncEnabled() then
            self._bgWardrobeSyncLoopActive = nil
            return
        end

        -- Default cadence when fully idle: keep it conservative.
        -- When there is pending wardrobe work, we run short out-of-combat ticks.
        local delaySeconds = 30 * 60

        local function IsInCombat()
            if type(InCombatLockdown) == "function" then
                return InCombatLockdown() and true or false
            end
            if type(UnitAffectingCombat) == "function" then
                return UnitAffectingCombat("player") and true or false
            end
            return false
        end

        if not self:IsProtocolReady() then
            -- Retry sooner while waiting for protocol readiness.
            delaySeconds = 30
        else
            -- Never do background sync work in combat.
            if IsInCombat() then
                delaySeconds = 20
                After(delaySeconds, Tick)
                return
            end

            -- Avoid stacking requests while a paged transmog download is already running.
            local pagingBusy = (self._transmogDefLoading ~= nil)
                or (self._transmogPagingDelayFrame and self._transmogPagingDelayFrame.pendingRequest ~= nil)

            -- Do one small unit of work per tick (keeps spikes down).
            local didWork = false

            -- 1) Resume / start transmog definitions paging
            if not pagingBusy then
                DCCollectionDB = DCCollectionDB or {}
                local hasTransmogDefs = false
                local hasLocalTransmogDefs = false
                if type(self._HasAnyTransmogDefinitions) == "function" then
                    hasTransmogDefs = self:_HasAnyTransmogDefinitions() and true or false
                elseif type(self.definitions) == "table" and
                    type(self.definitions.transmog) == "table" then
                    hasTransmogDefs = next(self.definitions.transmog) ~= nil
                end
                if type(self.HasLocalCollectionDefinitions) == "function" then
                    hasLocalTransmogDefs =
                        self:HasLocalCollectionDefinitions("transmog") and true or false
                end

                if hasLocalTransmogDefs and DCCollectionDB.transmogDefsIncomplete then
                    DCCollectionDB.transmogDefsIncomplete = nil
                    DCCollectionDB.transmogDefsResumeOffset = nil
                    DCCollectionDB.transmogDefsResumeLimit = nil
                    DCCollectionDB.transmogDefsResumeTotal = nil
                    DCCollectionDB.transmogDefsResumeUpdatedAt = nil
                end

                if (not hasLocalTransmogDefs) and
                    DCCollectionDB.transmogDefsIncomplete and
                    type(self.ResumeTransmogDefinitions) == "function" then
                    self:Debug("Background wardrobe sync: resume transmog defs")
                    self:ResumeTransmogDefinitions("bg_sync")
                    didWork = true
                elseif (not hasLocalTransmogDefs) and
                    (not hasTransmogDefs) and
                    type(self.RequestDefinitions) == "function" then
                    self:Debug("Background wardrobe sync: request transmog defs")
                    self:RequestDefinitions("transmog")
                    didWork = true
                end
            else
                -- If we're already paging, poll more frequently so we can continue once the run finishes.
                delaySeconds = 10
            end

            -- 2) Saved outfits (small page)
            if not didWork and DC and DC.Protocol and type(DC.Protocol.RequestSavedOutfitsPage) == "function" then
                DC.db = DC.db or {}
                if type(DC.db.outfits) ~= "table" then
                    self:Debug("Background wardrobe sync: request saved outfits")
                    DC.Protocol:RequestSavedOutfitsPage(0, 6)
                    didWork = true
                end
            end

            -- 3) Light collection refresh (cheap)
            if not didWork and type(self.RequestCollection) == "function" then
                local now = (type(GetTime) == "function" and GetTime()) or
                    (type(time) == "function" and time()) or 0
                local minInterval = 15 * 60
                local last = tonumber(self._bgLastTransmogCollectionRequestAt) or 0

                if now <= 0 or (now - last) >= minInterval then
                    self._bgLastTransmogCollectionRequestAt = now
                    self:RequestCollection("transmog")
                    didWork = true
                end
            end

            -- While there is work to do, keep a short cadence.
            if didWork then
                delaySeconds = 12
            end
        end

        -- Add small jitter so multiple clients don't sync at exactly the same time.
        if type(self.Rand) == "function" then
            local jitter = (self:Rand(21) - 11) -- [-10..+10]
            delaySeconds = delaySeconds + jitter
        end
        if delaySeconds < 10 then
            delaySeconds = 10
        end

        After(delaySeconds, Tick)
    end

    -- Start shortly after enabling/login.
    After(5, Tick)
end

function DC:MaybeResumeTransmogDefinitionsOnLogin()
    DCCollectionDB = DCCollectionDB or {}
    if not DCCollectionDB.transmogDefsIncomplete then
        return
    end

    if type(self.HasLocalCollectionDefinitions) == "function" and
       self:HasLocalCollectionDefinitions("transmog") then
        DCCollectionDB.transmogDefsIncomplete = nil
        DCCollectionDB.transmogDefsResumeOffset = nil
        DCCollectionDB.transmogDefsResumeLimit = nil
        DCCollectionDB.transmogDefsResumeTotal = nil
        DCCollectionDB.transmogDefsResumeUpdatedAt = nil
        return
    end

    if not self:IsProtocolReady() then
        return
    end

    -- Don't interrupt an already-running paging run.
    if self._transmogDefLoading then
        return
    end

    if type(self.ResumeTransmogDefinitions) == "function" then
        self:ResumeTransmogDefinitions("login_resume")
    elseif type(self.RequestDefinitions) == "function" then
        -- Fallback: restart from scratch (forced) if the resume helper isn't available.
        self:RequestDefinitions("transmog", 0)
    end
end

-- ============================================================================
-- RNG (DEFENSIVE)
-- ============================================================================

-- WoW 3.3.5a normally exposes math.randomseed, but some UIs/sandboxes/addons can
-- clobber it. Provide an addon-local PRNG so random features still work.
local function SeedFallbackRNG()
    if DC._prngSeed and DC._prngSeed > 0 then
        return
    end

    local t = 0
    if type(time) == "function" then
        t = time() or 0
    end
    local gt = 0
    if type(GetTime) == "function" then
        gt = GetTime() or 0
    end

    local seed = math.floor((t * 1000) + (gt * 1000))
    seed = seed % 2147483647
    if seed <= 0 then
        seed = 1234567
    end
    DC._prngSeed = seed
end

-- Park–Miller minimal standard PRNG step (mod 2^31-1).
local function NextFallbackRand()
    SeedFallbackRNG()

    local seed = DC._prngSeed or 1
    local hi = math.floor(seed / 127773)
    local lo = seed - hi * 127773
    local test = 16807 * lo - 2836 * hi
    if test <= 0 then
        test = test + 2147483647
    end
    DC._prngSeed = test
    return test
end

-- Returns integer in [1, max].
function DC:Rand(max)
    max = tonumber(max)
    if not max or max < 1 then
        return 1
    end

    -- Prefer WoW/Lua's RNG when available.
    if type(math) == "table" and type(math.random) == "function" then
        return math.random(1, max)
    end

    local r = NextFallbackRand()
    return (r % max) + 1
end

function events:ADDON_LOADED(addonName)
    if addonName == "DC-Collection" then
        -- Ensure math.random is not deterministic across sessions.
        -- Some client environments may not expose math.randomseed; guard it.
        if not DC._rngSeeded then
            DC._rngSeeded = true
            if type(math) == "table" and type(math.randomseed) == "function" then
                math.randomseed(time())
                -- Warm-up calls improve distribution in some Lua implementations.
                if type(math.random) == "function" then
                    math.random(); math.random(); math.random()
                end
            end
        end

        DC:LoadSettings()
        DC:CreateOptionsPanel()
        DC:InitializeCache()
        DC:InitializeProtocol()

        if type(DC.InitializeModules) == "function" then
            DC:InitializeModules()
        end
        
        DC.isLoaded = true
        DC:Print(string.format(L.ADDON_LOADED, DC.VERSION))

        -- Background wardrobe sync can be enabled independently of autoSyncOnLogin.
        -- Start its loop here; it will no-op until protocol becomes ready.
        After(2, function()
            if DC:IsBackgroundWardrobeSyncEnabled() then
                DC:StartBackgroundWardrobeSync()
            end
        end)
        
        -- If cache is fresh (recent reload), skip the heavy server requests entirely.
        local cacheFresh = (type(DC.IsCacheFresh) == "function") and DC:IsCacheFresh()
        local hasDefs = (type(DC.HasCachedDefinitions) == "function") and DC:HasCachedDefinitions()
        
        if cacheFresh and hasDefs then
            DC:Debug("Cache is fresh on ADDON_LOADED; using cached data")
            DC._initialDataRequested = true
            -- Still run the normal lightweight init path so handshake metadata
            -- can suppress unchanged runtime ownership refreshes.
            After(0.5, function()
                if DC._initialDataLastRequestAt then
                    return
                end
                if not DC:GetSetting("autoSyncOnLogin") then
                    if DC:IsProtocolReady() then
                        DC:RequestCurrency()
                        DC:RequestStats()
                    end
                    return
                end

                if type(DC.RequestInitialDataWithRetry) == "function" then
                    DC:RequestInitialDataWithRetry(8, 1)
                elseif DC:IsProtocolReady() then
                    DC:RequestInitialData(false)
                end
            end)
            return
        end
        
        -- Request initial data after a short delay (reduced from 2s to 1s)
        After(1, function()
            if DC._initialDataLastRequestAt then
                return
            end
            if not DC:GetSetting("autoSyncOnLogin") then
                return
            end
            if type(DC.RequestInitialDataWithRetry) == "function" then
                DC._initialDataRequested = true
                DC:RequestInitialDataWithRetry(8, 1)
            elseif DC:IsProtocolReady() then
                DC._initialDataRequested = true
                DC:RequestInitialData()
            end
        end)
    end
end

function events:PLAYER_LOGIN()
    -- Allow a one-time attempt to re-apply the last outfit after login.
    DC._pendingLoginOutfitApply = true
    DC._loginOutfitApplied = nil
    local now = (GetTime and GetTime()) or time()
    DC._loginOutfitApplyExpiresAt = now + 30

    -- Apply mount speed bonus on login
    DC:ApplyMountSpeedBonus()

    -- Fallback: some clients/protocols only become ready after PLAYER_LOGIN.
    -- Reduced delay from 2s to 1s.
    After(1, function()
        if not DC:GetSetting("autoSyncOnLogin") then
            return
        end
        if DC._initialDataRequested or DC._initialDataRetryInProgress then
            return
        end
        if type(DC.RequestInitialDataWithRetry) == "function" then
            DC._initialDataRequested = true
            DC:RequestInitialDataWithRetry(8, 1)
        elseif DC:IsProtocolReady() then
            DC._initialDataRequested = true
            DC:RequestInitialData(false)
        end
    end)

    -- Fallback: ensure background wardrobe sync loop starts even if ADDON_LOADED path early-returned.
    After(3, function()
        if DC:IsBackgroundWardrobeSyncEnabled() then
            DC:StartBackgroundWardrobeSync()
        end
    end)

    -- Automatic resume for interrupted transmog paging runs.
    After(6, function()
        if DC:IsProtocolReady() then
            DC:MaybeResumeTransmogDefinitionsOnLogin()
        end
    end)

    -- Fallback: ensure protocol registration actually happened.
    After(0.5, function()
        if not DC.isConnected and type(DC.InitializeProtocol) == "function" then
            DC:InitializeProtocol()
        end
    end)

    -- Ensure transmog visuals (slot icons/borders) reflect persisted server state after relog.
    -- This is lightweight and should not be tied to the full autoSyncOnLogin flow.
    After(2, function()
        if type(DC.RequestTransmogStateWithRetry) == "function" then
            DC:RequestTransmogStateWithRetry(6, 1)
        elseif type(DC.RequestTransmogState) == "function" and DC:IsProtocolReady() then
            DC:RequestTransmogState()
        end
    end)
end

function events:PLAYER_ENTERING_WORLD()
    DC._chatUiReady = true

    -- If debug routing is enabled, create the tab lazily now that chat UI is safe.
    After(0.25, function()
        if DCCollectionDB and DCCollectionDB.debugMode and (DCCollectionDB.routeDcDebugToTab ~= false) then
            DC:EnsureChatWindow((DCCollectionDB and DCCollectionDB.dcDebugTabName) or "DCDebug")
        end
    end)

    -- PLAYER_ENTERING_WORLD can fire multiple times; throttle requests.
    After(1, function()
        if type(DC.RequestTransmogStateWithRetry) == "function" then
            DC:RequestTransmogStateWithRetry(6, 1)
        elseif type(DC.RequestTransmogState) == "function" and DC:IsProtocolReady() then
            DC:RequestTransmogState()
        end
    end)
end

function events:PLAYER_EQUIPMENT_CHANGED(slotId, hasItem)
    -- When the player swaps an item, the server resets the visual natively.
    -- Send a transmog state sync request to intelligently re-apply overrides.
    -- Coalesce bursts: a full gear swap (equipment manager / dual spec) fires
    -- up to ~18 of these events at once — send one request, not eighteen.
    if DC._equipChangedSyncPending then
        return
    end
    DC._equipChangedSyncPending = true
    After(0.5, function()
        DC._equipChangedSyncPending = nil
        if type(DC.RequestTransmogState) == "function" and DC:IsProtocolReady() then
            DC:RequestTransmogState()
        end
    end)
end

function events:PLAYER_LOGOUT()
    -- Ensure cache is marked for save and saved on logout
    DC.cacheNeedsSave = true
    DC:SaveCache()
end

function events:COMPANION_LEARNED()
    -- A mount or pet was learned
    DC:Debug("COMPANION_LEARNED event")
    DC:RequestCollectionUpdate(DC.CollectionType.MOUNT)
    DC:RequestCollectionUpdate(DC.CollectionType.PET)
end

-- COMPANION_UPDATE is deliberately not handled. The client fires it far more
-- often than mounts actually change (about once a second in a populated area),
-- and the handler here only logged it, so debug mode drowned in
-- "COMPANION_UPDATE: MOUNT" lines. COMPANION_LEARNED above covers new mounts.

function events:KNOWN_TITLES_UPDATE()
    DC:Debug("KNOWN_TITLES_UPDATE event")
    -- Titles changed, refresh if needed
end

-- Register events
eventFrame:SetScript("OnEvent", function(self, event, ...)
    if events[event] then
        events[event](self, ...)
    end
end)

for event in pairs(events) do
    eventFrame:RegisterEvent(event)
end

-- ============================================================================
-- INITIALIZATION HELPERS
-- ============================================================================

function DC:InitializeCache()
    -- Load cached data from SavedVariables
    if self.LoadCache then
        self:LoadCache()
    end

    if type(self.BootstrapLocalCollectionCDBC) == "function" then
        self:BootstrapLocalCollectionCDBC()
    end
end

function DC:InitializeModules()
    -- Initialize collection modules after all addon files are loaded.
    local modules = {
        self.MountModule,
        self.PetModule,
        self.HeirloomModule,
        self.TitleModule,
        self.ToyModule,
        self.TransmogModule,
        self.FormModule,
    }

    for _, module in ipairs(modules) do
        if module and type(module.Init) == "function" then
            local ok, err = pcall(module.Init, module)
            if not ok then
                self:Debug("Module init error: " .. tostring(err))
            end
        end
    end
end

function DC:IsProtocolReady()
    -- Check if we can communicate with server
    if not DCAddonProtocol then
        return false
    end

    if not self:GetSetting("enableServerSync") then
        return false
    end

    -- DCAddonProtocol in 3.3.5a does not expose IsReady(); assume ready if Request/SendJSON exists
    if self.isConnected then
        return true
    end

    return type(DCAddonProtocol.Request) == "function" or type(DCAddonProtocol.SendJSON) == "function" or type(DCAddonProtocol.Send) == "function"
end

function DC:RequestInitialData(skipHandshake, forceRefresh)
    DC:Debug("Requesting initial collection data...")

    if not self:IsProtocolReady() then
        self:Debug("Protocol not ready (or server sync disabled)")
        return
    end

    -- Ensure handshake happens first when supported so startup can use the
    -- server's lightweight ownership sync versions.
    if not skipHandshake and type(self.RequestHandshake) == "function" and
       not self._handshakeAcked then
        self._pendingInitialDataAfterHandshake = {
            forceRefresh = forceRefresh == true,
        }

        if not self._handshakeRequested then
            self._handshakeRequested = true
            self:Debug("Sending handshake...")
            if type(self.BeginSyncProgress) == "function" then
                self:BeginSyncProgress("initial-handshake", {
                    { key = "handshake", label = "handshake" },
                })
            end
            self:RequestHandshake()
        end
        return
    end

    -- Guard against duplicate triggers (ADDON_LOADED, PLAYER_LOGIN, UI open, handshake ack).
    -- These can stack in the same second and spam the addon channel.
    if not forceRefresh then
        local now = 0
        if type(GetTime) == "function" then
            now = GetTime() or 0
        elseif type(time) == "function" then
            now = time() or 0
        end
        if now > 0 and self._initialDataLastRequestAt and (now - self._initialDataLastRequestAt) < 2.0 then
            self:Debug("Initial data request throttled (recent request)")
            return
        end
        if now > 0 then
            self._initialDataLastRequestAt = now
        end
    end

    self._pendingInitialDataAfterHandshake = nil
    self._initialDataRequested = true

    -- If cache is fresh and we have definitions, skip heavy requests on reload/relog.
    -- This dramatically speeds up /reload scenarios.
    local cacheFresh = (type(self.IsCacheFresh) == "function") and self:IsCacheFresh()
    local hasDefs = (type(self.HasCachedDefinitions) == "function") and self:HasCachedDefinitions()

    if cacheFresh and hasDefs and not forceRefresh then
        self:Debug("Cache is fresh; skipping heavy server requests (definitions/collections)")

        if type(self.BeginSyncProgress) == "function" then
            self:BeginSyncProgress("initial-cache", {
                { key = "currency", label = "currency" },
                { key = "stats", label = "stats" },
                { key = "coll:transmog", label = "collection: transmog" },
                { key = "coll:titles", label = "collection: titles" },
                { key = "coll:toys", label = "collection: toys" },
                { key = "shop", label = "shop data" },
            })
        end

        -- Only request lightweight data that is not already covered by fresh cache.
        if type(DCCollectionDB) == "table" and type(DCCollectionDB.currencyCache) == "table" then
            if type(self._syncProgress) == "table" then
                self:CompleteSyncProgressStep("currency", "currency")
            end
            self:Debug("Currency cache is fresh; skipping refresh")
        else
            self:RequestCurrency()
        end
        if type(DCCollectionDB) == "table" and type(DCCollectionDB.statsCache) == "table" then
            if type(self._syncProgress) == "table" then
                self:CompleteSyncProgressStep("stats", "stats")
            end
            self:Debug("Stats cache is fresh; skipping refresh")
        else
            self:RequestStats()
        end

        -- Titles can desync if local cache kept stale ownership entries.
        -- Always refresh title ownership from server even on fresh cache loads.
        if type(self.RequestCollection) == "function" then
            if type(self.HasCurrentTransmogOwnedState) == "function" and
               self:HasCurrentTransmogOwnedState() then
                if type(self._syncProgress) == "table" then
                    self:CompleteSyncProgressStep("coll:transmog", "collection: transmog")
                end
                self:Debug("Collected appearances are up to date; skipping transmog refresh")
            else
                self:RequestCollection("transmog")
            end

            if self._titleCollectionAuthoritative == true then
                if type(self._syncProgress) == "table" then
                    self:CompleteSyncProgressStep("coll:titles", "collection: titles")
                end
                self:Debug("Title collection cache is authoritative; skipping refresh")
            else
                self:RequestCollection("title")
            end

            -- Toys are outside the handshake hash, so an in-sync handshake says
            -- nothing about them: always refresh the owned toys, and fetch the
            -- catalog when none is cached (toys never come from a local CDBC).
            self:RequestCollection("toy")
            local toyDefs = self.definitions and self.definitions.toys
            if type(toyDefs) ~= "table" or next(toyDefs) == nil then
                if type(self.RequestDefinitions) == "function" then
                    self:RequestDefinitions("toy")
                end
            end
        end

        if type(self.RequestShopData) == "function" then
            if type(self.shopItems) == "table" and next(self.shopItems) ~= nil then
                if type(self._syncProgress) == "table" then
                    self:CompleteSyncProgressStep("shop", "shop data")
                end
                self:Debug("Shop cache is fresh; skipping refresh")
            else
                self:RequestShopData()
            end
        end
        return
    end

    if type(self.BeginSyncProgress) == "function" then
        local plan = {
            { key = "currency", label = "currency" },
            { key = "stats", label = "stats" },
            { key = "defs:mounts", label = "definitions: mounts" },
            { key = "defs:pets", label = "definitions: pets" },
            { key = "defs:toys", label = "definitions: toys" },
            { key = "defs:heirlooms", label = "definitions: heirlooms" },
            { key = "defs:titles", label = "definitions: titles" },
            -- Toys are not part of the full collection, so their collection
            -- request is planned even when the full collection skips the rest.
            { key = "coll:toys", label = "collection: toys" },
        }
        local skipColl = false
        do
            local nowT = (type(GetTime) == "function" and GetTime()) or (type(time) == "function" and time()) or 0
            if self._fullCollectionReceivedAt and nowT > 0 and (nowT - self._fullCollectionReceivedAt) < 5.0 then
                skipColl = true
            end
        end
        if not skipColl then
            table.insert(plan, { key = "coll:mounts", label = "collection: mounts" })
            table.insert(plan, { key = "coll:pets", label = "collection: pets" })
            table.insert(plan, { key = "coll:heirlooms", label = "collection: heirlooms" })
            table.insert(plan, { key = "coll:titles", label = "collection: titles" })
            table.insert(plan, { key = "coll:transmog", label = "collection: transmog" })
        end
        table.insert(plan, { key = "shop", label = "shop data" })
        self:BeginSyncProgress("initial-full", plan)
    end
    
    -- Request currency first
    self:RequestCurrency()
    
    -- Request collection counts
    self:RequestStats()
    
    -- Request definitions (for uncollected items)
    self:RequestDefinitions()
    
    -- Request player collections
    -- Skip if a SMSG_FULL_COLLECTION was received within the last ~5s
    -- (handshake ack with needsSync=true path) -- it already carried every
    -- per-type collection payload, so firing 5x CMSG_GET_COLLECTION here
    -- would just duplicate the server round-trip.
    local nowT = (type(GetTime) == "function" and GetTime()) or (type(time) == "function" and time()) or 0
    if self._fullCollectionReceivedAt and nowT > 0 and (nowT - self._fullCollectionReceivedAt) < 5.0 then
        self:Debug("Skipping RequestCollections() -- full collection already received")
        -- The full collection carries no toys; RequestCollection returns at
        -- once if one that did arrived in the last few seconds.
        if type(self.RequestCollection) == "function" then
            self:RequestCollection("toy")
        end
    else
        self:RequestCollections()
    end
    
    -- Request shop data
    self:RequestShopData()
end

-- Request initial data, retrying briefly if protocol isn't ready yet.
-- This helps cases where the UI is opened very early on login.
function DC:RequestInitialDataWithRetry(maxAttempts, delaySeconds)
    maxAttempts = maxAttempts or 8
    delaySeconds = delaySeconds or 1

    if self._initialDataRetryInProgress then
        return
    end
    self._initialDataRetryInProgress = true

    local attempt = 0
    local function tryRequest()
        attempt = attempt + 1

        if self:IsProtocolReady() then
            self._initialDataRetryInProgress = nil
            self:RequestInitialData(false)
            return
        end

        if attempt >= maxAttempts then
            self._initialDataRetryInProgress = nil
            self:Debug("Initial data request retry exhausted")
            return
        end

        After(delaySeconds, tryRequest)
    end

    tryRequest()
end

-- Request current transmog state, retrying briefly if protocol isn't ready yet.
-- This keeps slot visuals correct after relog (server reapplies transmogs without inventory events).
function DC:RequestTransmogStateWithRetry(maxAttempts, delaySeconds)
    maxAttempts = maxAttempts or 6
    delaySeconds = delaySeconds or 1

    if not self:GetSetting("enableServerSync") then
        return
    end
    if type(self.RequestTransmogState) ~= "function" then
        return
    end

    -- Throttle: avoid spamming on repeated PLAYER_ENTERING_WORLD triggers.
    local now = 0
    if type(GetTime) == "function" then
        now = GetTime() or 0
    elseif type(time) == "function" then
        now = time() or 0
    end
    if now > 0 and self._transmogStateLastReceivedAt and
       (now - self._transmogStateLastReceivedAt) < 5.0 then
        return
    end
    if now > 0 and self._transmogStateLastRequestAt and (now - self._transmogStateLastRequestAt) < 3.0 then
        return
    end
    if now > 0 then
        self._transmogStateLastRequestAt = now
    end

    local attempt = 0
    local function tryRequest()
        attempt = attempt + 1

        if self:IsProtocolReady() then
            self:RequestTransmogState()
            return
        end

        if attempt >= maxAttempts then
            return
        end

        After(delaySeconds, tryRequest)
    end

    tryRequest()
end

function DC:RequestFullSync()
    -- Force a complete resync
    DCCollectionDB.lastSyncTime = 0
    DCCollectionDB.syncVersion = 0
    DCCollectionDB.syncVersions = nil
    self._handshakeRequested = nil
    self._handshakeAcked = nil
    self:RequestInitialData(false, true)  -- forceRefresh = true
end

-- Placeholder functions (implemented in Protocol.lua)
if type(DC.RequestCurrency) ~= "function" then
    function DC:RequestCurrency() end
end
if type(DC.RequestStats) ~= "function" then
    function DC:RequestStats() end
end
if type(DC.RequestDefinitions) ~= "function" then
    function DC:RequestDefinitions() end
end
if type(DC.RequestCollections) ~= "function" then
    function DC:RequestCollections() end
end
if type(DC.RequestShopData) ~= "function" then
    function DC:RequestShopData() end
end
if type(DC.RequestCollectionUpdate) ~= "function" then
    function DC:RequestCollectionUpdate(collectionType) end
end

-- Placeholder for mount speed bonus (implemented in Bonuses.lua)
if type(DC.ApplyMountSpeedBonus) ~= "function" then
    function DC:ApplyMountSpeedBonus() end
end

-- Placeholder for main frame creation (implemented in UI/MainFrame.lua)
if type(DC.CreateMainFrame) ~= "function" then
    function DC:CreateMainFrame() end
end

-- Placeholder for cache functions (implemented in Cache.lua)
if type(DC.LoadCache) ~= "function" then
    function DC:LoadCache() end
end
if type(DC.SaveCache) ~= "function" then
    function DC:SaveCache() end
end

-- ============================================================================
-- LINK HANDLING
-- ============================================================================

function DC:ConfirmAddWishlistFromLink(itemID)
    if not StaticPopupDialogs["DC_COLLECTION_ADD_WISHLIST_LINK"] then
        StaticPopupDialogs["DC_COLLECTION_ADD_WISHLIST_LINK"] = {
            text = "Add %s to your transmog wishlist?",
            button1 = ACCEPT or "Accept",
            button2 = CANCEL or "Cancel",
            OnAccept = function(_, data)
                if data and DC.RequestAddWishlist then
                    DC:RequestAddWishlist(6, data)
                end
            end,
            timeout = 0,
            whileDead = true,
            hideOnEscape = true,
        }
    end

    local name = type(GetItemInfo) == "function" and GetItemInfo(itemID) or nil
    local label = name and (name:gsub("|", "||")) or ("item " .. tostring(itemID))
    StaticPopup_Show("DC_COLLECTION_ADD_WISHLIST_LINK", label, nil, itemID)
end

local orig_SetItemRef = SetItemRef
function SetItemRef(link, text, button, chatFrame)
    if type(link) == "string" then
        if string.sub(link, 1, 9) == "dc:outfit" then
            -- Shift-click quotes the link into chat (like mount/pet links), a plain click previews,
            -- and right-click asks before applying. Any player can post these links, so nothing
            -- here may change the look without a confirmation (security audit 2026-11-10).
            if type(IsModifiedClick) == "function" and IsModifiedClick("CHATLINK") then
                local chatLink = type(DC.BuildOutfitChatLink) == "function" and DC:BuildOutfitChatLink(link)
                if chatLink and type(DC.InsertLinkToChat) == "function" then
                    DC:InsertLinkToChat(chatLink)
                elseif chatLink and type(ChatEdit_InsertLink) == "function" then
                    ChatEdit_InsertLink(chatLink)
                end
            elseif button == "RightButton" and type(DC.ConfirmApplyOutfitFromLink) == "function" then
                DC:ConfirmApplyOutfitFromLink(link)
            elseif type(DC.PreviewOutfitFromLink) == "function" then
                DC:PreviewOutfitFromLink(link)
            end
            return
        elseif string.sub(link, 1, 8) == "dc:mount" or string.sub(link, 1, 6) == "dc:pet" then
            if type(DC.HandleCollectionLinkClick) == "function" then
                DC:HandleCollectionLinkClick(link, button)
            end
            return
        elseif string.sub(link, 1, 11) == "dc:wishlist" then
            -- Any player can post this link, so a click only asks; nothing is sent until the user accepts
            -- (security audit 2026-11-18). Transmog (type 6) as before.
            local itemID = tonumber(string.match(link, "^dc:wishlist:(%d+)"))
            if itemID and DC.RequestAddWishlist then
                DC:ConfirmAddWishlistFromLink(itemID)
            end
            return
        end
    end
    
    if orig_SetItemRef then
        return orig_SetItemRef(link, text, button, chatFrame)
    end
end

-- ============================================================================
-- UNIT POPUP HOOK (Inspection)
-- ============================================================================

local function HookUnitPopup()
    -- Add button definition
    UnitPopupButtons["INSPECT_TRANSMOG"] = { text = "Inspect Transmog", dist = 0 }

    -- Add to menus
    -- Insert after "INSPECT" if possible, otherwise at end of safe buttons
    for _, menu in pairs(UnitPopupMenus) do
        local inserted = false
        for i, button in ipairs(menu) do
            if button == "INSPECT" then
                table.insert(menu, i + 1, "INSPECT_TRANSMOG")
                inserted = true
                break
            end
        end
        -- If INSPECT not found, maybe add to specific menus like PLAYER
        if not inserted and (menu == UnitPopupMenus["PLAYER"] or menu == UnitPopupMenus["FRIEND"] or menu == UnitPopupMenus["PARTY"] or menu == UnitPopupMenus["RAID"]) then
             -- Add before CANCEL or at end
             table.insert(menu, #menu, "INSPECT_TRANSMOG")
        end
    end

    -- Hook OnClick
    hooksecurefunc("UnitPopup_OnClick", function(self)
        local dropdownFrame = UIDROPDOWNMENU_INIT_MENU
        local button = self.value
        local unit = dropdownFrame.unit
        local name = dropdownFrame.name
        local server = dropdownFrame.server
        
        if button == "INSPECT_TRANSMOG" then
            if unit and UnitExists(unit) and UnitIsPlayer(unit) then
                if DC.RequestInspectTarget then
                    DC:RequestInspectTarget(unit)
                else
                    DC:Print("Inspection not ready.")
                end
            else
                DC:Print("Cannot inspect that target.")
            end
        end
    end)
end

-- Initialize hooks on load
local hookFrame = CreateFrame("Frame")
hookFrame:RegisterEvent("PLAYER_LOGIN")
hookFrame:SetScript("OnEvent", function()
    HookUnitPopup()
end)
