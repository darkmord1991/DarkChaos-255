--[[
    DC-Collection Wishlist.lua
    ===========================
    
    Wishlist functionality for tracking desired collectibles.
    
    Author: DarkChaos-255
    Version: 1.0.0
]]

local DC = DCCollection
local L = DC.L
local addonNameGlobal = ...
local ADDON_PATH = "Interface\\AddOns\\" .. (addonNameGlobal or "DC-Collection") .. "\\"
local BG_FELLEATHER = "Interface\\DC\\Shared\\FelLeather_512.tga"
local BG_TINT_ALPHA = 0.60

-- ============================================================================
-- WISHLIST UI
-- ============================================================================

function DC:CreateWishlistUI()
    if self.WishlistUI then
        return self.WishlistUI
    end
    
    local frame = CreateFrame("Frame", "DCCollectionWishlistFrame", UIParent)
    frame:SetSize(400, 350)
    frame:SetPoint("CENTER", UIParent, "CENTER", 200, 0)
    frame:SetFrameStrata("DIALOG")
    frame:SetToplevel(true)
    frame:SetMovable(true)
    frame:SetClampedToScreen(true)
    frame:EnableMouse(true)
    frame:RegisterForDrag("LeftButton")
    frame:SetScript("OnDragStart", frame.StartMoving)
    frame:SetScript("OnDragStop", frame.StopMovingOrSizing)
    frame:SetScript("OnMouseDown", function(self)
        self:Raise()
    end)
    frame:SetScript("OnShow", function(self)
        self:SetFrameStrata("DIALOG")
        if DC and DC.MainFrame and DC.MainFrame:IsShown() then
            self:SetFrameLevel((DC.MainFrame:GetFrameLevel() or 0) + 30)
        end
        self:Raise()
    end)
    frame:Hide()

    frame:SetBackdrop({
        bgFile = "Interface\\Buttons\\WHITE8X8",
        edgeFile = "Interface\\DialogFrame\\UI-DialogBox-Border",
        tile = true, tileSize = 32, edgeSize = 32,
        insets = { left = 11, right = 12, top = 12, bottom = 11 }
    })
    frame:SetBackdropColor(0, 0, 0, 0)

    frame.bg = frame:CreateTexture(nil, "BACKGROUND", nil, -8)
    frame.bg:SetAllPoints()
    frame.bg:SetTexture(BG_FELLEATHER)
    if frame.bg.SetHorizTile then frame.bg:SetHorizTile(false) end
    if frame.bg.SetVertTile then frame.bg:SetVertTile(false) end

    frame.bgTint = frame:CreateTexture(nil, "BACKGROUND", nil, -7)
    frame.bgTint:SetAllPoints(frame.bg)
    frame.bgTint:SetTexture(0, 0, 0, BG_TINT_ALPHA)

    local contentInset = CreateFrame("Frame", nil, frame)
    contentInset:SetPoint("TOPLEFT", frame, "TOPLEFT", 16, -36)
    contentInset:SetPoint("BOTTOMRIGHT", frame, "BOTTOMRIGHT", -16, 44)
    contentInset:SetBackdrop({
        bgFile = "Interface\\Buttons\\WHITE8X8",
        edgeFile = "Interface\\Tooltips\\UI-Tooltip-Border",
        edgeSize = 12,
        insets = { left = 3, right = 3, top = 3, bottom = 3 }
    })
    contentInset:SetBackdropColor(0, 0, 0, 0.35)
    contentInset:SetBackdropBorderColor(0.30, 0.30, 0.30, 1)
    frame.contentInset = contentInset
    
    -- Title
    frame.title = frame:CreateFontString(nil, "OVERLAY", "GameFontHighlightLarge")
    frame.title:SetPoint("TOP", frame, "TOP", 0, -12)
    frame.title:SetText(L["WISHLIST"] or "Wishlist")
    
    -- Close button
    local closeBtn = CreateFrame("Button", nil, frame, "UIPanelCloseButton")
    closeBtn:SetPoint("TOPRIGHT", frame, "TOPRIGHT", -4, -4)
    closeBtn:SetScript("OnClick", function()
        frame:Hide()
    end)
    frame.closeBtn = closeBtn
    
    -- Content area
    local content = CreateFrame("Frame", nil, frame)
    content:SetPoint("TOPLEFT", frame.contentInset, "TOPLEFT", 8, -8)
    content:SetPoint("BOTTOMRIGHT", frame.contentInset, "BOTTOMRIGHT", -8, 8)
    
    -- Scroll frame
    local scrollFrame = CreateFrame("ScrollFrame", "DCWishlistScrollFrame", content, "UIPanelScrollFrameTemplate")
    scrollFrame:SetPoint("TOPLEFT", content, "TOPLEFT", 5, -5)
    scrollFrame:SetPoint("BOTTOMRIGHT", content, "BOTTOMRIGHT", -25, 5)
    
    local scrollChild = CreateFrame("Frame", nil, scrollFrame)
    scrollChild:SetSize(scrollFrame:GetWidth(), 1)
    scrollFrame:SetScrollChild(scrollChild)
    
    frame.scrollFrame = scrollFrame
    frame.scrollChild = scrollChild
    
    -- Empty state text
    frame.emptyText = content:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    frame.emptyText:SetPoint("CENTER", content, "CENTER", 0, 0)
    frame.emptyText:SetText(L["WISHLIST_EMPTY"] or "Your wishlist is empty.\nRight-click items to add them!")
    frame.emptyText:SetTextColor(0.5, 0.5, 0.5)
    
    -- Footer
    local footer = CreateFrame("Frame", nil, frame)
    footer:SetPoint("BOTTOMLEFT", frame, "BOTTOMLEFT", 10, 10)
    footer:SetPoint("BOTTOMRIGHT", frame, "BOTTOMRIGHT", -10, 10)
    footer:SetHeight(25)
    
    local clearBtn = CreateFrame("Button", nil, footer, "UIPanelButtonTemplate")
    clearBtn:SetSize(80, 22)
    clearBtn:SetPoint("LEFT", footer, "LEFT", 5, 0)
    clearBtn:SetText(L["CLEAR_ALL"] or "Clear All")
    clearBtn:SetScript("OnClick", function()
        DC:ClearWishlist()
    end)
    
    local refreshBtn = CreateFrame("Button", nil, footer, "UIPanelButtonTemplate")
    refreshBtn:SetSize(80, 22)
    refreshBtn:SetPoint("RIGHT", footer, "RIGHT", -5, 0)
    refreshBtn:SetText(L["REFRESH"] or "Refresh")
    refreshBtn:SetScript("OnClick", function()
        DC:RequestWishlist()
    end)
    
    -- ESC to close
    tinsert(UISpecialFrames, frame:GetName())
    
    self.WishlistUI = frame
    return frame
end

-- ============================================================================
-- WISHLIST DISPLAY
-- ============================================================================

-- ============================================================================
-- WIDGET POOLS
-- ============================================================================
-- WoW never garbage-collects a Frame: once created it stays in the client's
-- frame registry for the session whether or not Lua still references it. The
-- previous clear-down here did
--
--     child:Hide(); child:SetParent(nil)
--
-- which orphans a widget without freeing it, then rebuilt every header and row
-- from scratch. Frame count therefore climbed on every add, every remove, and
-- every server-pushed wishlist update, for as long as the player used the
-- feature.
--
-- Pools reuse the widgets instead. Structure is built once in the factory;
-- per-refresh work is pure population.

function DC:_EnsureWishlistPools()
    local ui = self.WishlistUI
    if not ui or ui._headerPool then
        return ui and ui._headerPool ~= nil
    end

    local compat = _G.DCCompat
    if not compat or type(compat.CreatePool) ~= "function" then
        -- DC-AddonProtocol is a hard dependency, so this should be unreachable.
        -- Say so rather than silently reverting to the leaking path.
        self:Print("|cffff4444Wishlist:|r DCCompat unavailable - widget pooling disabled.")
        return false
    end

    local scrollChild = ui.scrollChild

    ui._headerPool = compat.CreatePool(function()
        local f = CreateFrame("Frame", nil, scrollChild)
        f.text = f:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
        f.text:SetPoint("LEFT", f, "LEFT", 2, 0)
        f.text:SetTextColor(0.8, 0.8, 0.8)
        return f
    end)

    ui._rowPool = compat.CreatePool(function()
        local f = CreateFrame("Frame", nil, scrollChild)

        f.bg = f:CreateTexture(nil, "BACKGROUND")
        f.bg:SetAllPoints()
        -- 3.3.5: solid-color fills go through SetTexture (SetColorTexture is
        -- WoD+ and only exists here because DCCompat polyfills it).
        f.bg:SetTexture(0.1, 0.1, 0.1, 0.8)

        f.icon = f:CreateTexture(nil, "ARTWORK")
        f.icon:SetSize(40, 40)
        f.icon:SetPoint("LEFT", f, "LEFT", 5, 0)

        f.name = f:CreateFontString(nil, "OVERLAY", "GameFontNormal")
        f.name:SetPoint("TOPLEFT", f.icon, "TOPRIGHT", 10, -5)

        f.info = f:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
        f.info:SetPoint("TOPLEFT", f.name, "BOTTOMLEFT", 0, -3)
        f.info:SetTextColor(0.5, 0.5, 0.5)

        f.removeBtn = CreateFrame("Button", nil, f, "UIPanelCloseButton")
        f.removeBtn:SetSize(24, 24)
        f.removeBtn:SetPoint("RIGHT", f, "RIGHT", -5, 0)
        -- Read the row's CURRENT entry at click time. A pooled row outlives the
        -- entry it was first populated with, so capturing `wish` in this closure
        -- would remove whatever happened to be here on the first refresh.
        f.removeBtn:SetScript("OnClick", function()
            local entry = f.wish
            if entry then
                DC:RequestRemoveWishlist(entry.type, entry.itemId)
            end
        end)

        return f
    end)

    return true
end

function DC:ShowWishlist()
    if not self.WishlistUI then
        self:CreateWishlistUI()
    end

    self.WishlistUI:Show()
    self.WishlistUI:Raise()
    self:RefreshWishlistUI()
end

function DC:RefreshWishlistUI()
    if not self.WishlistUI or not self.WishlistUI:IsShown() then
        return
    end

    local scrollChild = self.WishlistUI.scrollChild
    local pooled = self:_EnsureWishlistPools()

    -- Return every widget to its pool. Replaces the old Hide()/SetParent(nil)
    -- loop; the widgets stay parented and hidden, ready to be handed back out.
    if pooled then
        self.WishlistUI._headerPool:ReleaseAll()
        self.WishlistUI._rowPool:ReleaseAll()
    end

    local wishlist = self.wishlist or {}

    if #wishlist == 0 then
        self.WishlistUI.emptyText:Show()
        self.WishlistUI.scrollFrame:Hide()
        return
    end

    self.WishlistUI.emptyText:Hide()
    self.WishlistUI.scrollFrame:Show()

    -- Lay out wishlist items grouped by type (category)
    local yOffset = 0
    local headerHeight = 18
    local itemHeight = 50

    local grouped = {}
    local typeOrder = { "transmog", "pets", "mounts", "toys", "heirlooms", "titles" }
    local typeSeen = {}

    for _, wish in ipairs(wishlist) do
        local t = wish.type or "unknown"
        grouped[t] = grouped[t] or {}
        table.insert(grouped[t], wish)
        typeSeen[t] = true
    end

    -- Append any unknown types deterministically
    for t in pairs(typeSeen) do
        local known = false
        for _, ot in ipairs(typeOrder) do
            if ot == t then
                known = true
                break
            end
        end
        if not known then
            table.insert(typeOrder, t)
        end
    end

    for _, t in ipairs(typeOrder) do
        local list = grouped[t]
        if list and #list > 0 then
            table.sort(list, function(a, b)
                return tostring(a.itemId or a.entryId or "") < tostring(b.itemId or b.entryId or "")
            end)

            -- Header
            local header = self:AcquireWishlistHeader(scrollChild, yOffset)
            if header then
                header.text:SetText((L and (L["TAB_" .. string.upper(t)] or L[string.upper(t)])) or t)
            end

            yOffset = yOffset + headerHeight + 4

            for _, wish in ipairs(list) do
                self:CreateWishlistItemFrame(scrollChild, wish, yOffset)
                yOffset = yOffset + itemHeight + 5
            end

            yOffset = yOffset + 6
        end
    end

    scrollChild:SetHeight(yOffset)
end

function DC:AcquireWishlistHeader(parent, yOffset)
    local ui = self.WishlistUI
    if not ui or not ui._headerPool then
        return nil
    end

    local header = ui._headerPool:Acquire()
    header:SetSize(parent:GetWidth() - 10, 18)
    header:SetPoint("TOPLEFT", parent, "TOPLEFT", 5, -yOffset)
    return header
end

-- Populates a pooled row. Kept under the original name and signature: it is
-- called from RefreshWishlistUI above and returns the frame, exactly as before.
function DC:CreateWishlistItemFrame(parent, wish, yOffset)
    local ui = self.WishlistUI
    if not ui or not ui._rowPool then
        return nil
    end

    local frame = ui._rowPool:Acquire()
    frame.wish = wish
    frame:SetSize(parent:GetWidth() - 10, 50)
    frame:SetPoint("TOPLEFT", parent, "TOPLEFT", 5, -yOffset)

    -- Get definition
    local def = self:GetDefinition(wish.type, wish.itemId)

    -- Icon
    local resolvedIcon = nil
    if type(self.ResolveDefinitionIcon) == "function" then
        resolvedIcon = self:ResolveDefinitionIcon(wish.type, wish.itemId, def)
    elseif def then
        resolvedIcon = def.icon
    end

    frame.icon:SetTexture(resolvedIcon or "Interface\\Icons\\INV_Misc_QuestionMark")

    -- Name
    local rarity = def and def.rarity or 1
    local rarityColor = nil
    if type(self.GetRarityColor) == "function" then
        rarityColor = self:GetRarityColor(rarity)
    elseif type(self.RarityColors) == "table" then
        rarityColor = self.RarityColors[rarity] or self.RarityColors[0]
    elseif type(self.RARITY_COLORS) == "table" then
        rarityColor = self.RARITY_COLORS[rarity] or self.RARITY_COLORS[0]
    end

    -- Rarity colors are keyed tables ({ r=, g=, b=, hex= }), not arrays, so
    -- unpack() would return nothing and feed nil into SetTextColor.
    local r = (rarityColor and rarityColor.r) or 1
    local g = (rarityColor and rarityColor.g) or 1
    local b = (rarityColor and rarityColor.b) or 1

    frame.name:SetText(def and def.name or "Unknown")
    frame.name:SetTextColor(r, g, b)

    -- Type and source
    local typeStr = L["TAB_" .. string.upper(wish.type)] or wish.type
    local sourceStr = def and self:FormatSource(def.source) or "Unknown"
    frame.info:SetText(typeStr .. " - " .. sourceStr)

    return frame
end

-- ============================================================================
-- WISHLIST MANAGEMENT
-- ============================================================================

function DC:AddToWishlist(collectionType, itemId)
    -- Check if already in wishlist
    if type(self.IsOnWishlist) == "function" and self:IsOnWishlist(collectionType, itemId) then
        self:Print(L["ALREADY_IN_WISHLIST"] or "Item is already in wishlist")
        return
    end
    
    self:RequestAddWishlist(collectionType, itemId)
end

function DC:RemoveFromWishlist(collectionType, itemId)
    self:RequestRemoveWishlist(collectionType, itemId)
end

function DC:ClearWishlist()
    -- Confirm with user
    StaticPopupDialogs["DC_CLEAR_WISHLIST"] = {
        text = L["CONFIRM_CLEAR_WISHLIST"] or "Are you sure you want to clear your entire wishlist?",
        button1 = YES,
        button2 = NO,
        OnAccept = function()
            -- Remove all items
            for _, wish in ipairs(DC.wishlist) do
                DC:RequestRemoveWishlist(wish.type, wish.itemId)
            end
            DC.wishlist = {}
            DC:RefreshWishlistUI()
        end,
        timeout = 0,
        whileDead = true,
        hideOnEscape = true,
    }
    StaticPopup_Show("DC_CLEAR_WISHLIST")
end

function DC:IsInWishlist(collectionType, itemId)
    if type(self.IsOnWishlist) == "function" then
        return self:IsOnWishlist(collectionType, itemId)
    end
    return false
end
-- ============================================================================
-- ZONE NOTIFICATIONS
-- ============================================================================

-- Register zone change events
local zoneEventFrame = CreateFrame("Frame")
zoneEventFrame:RegisterEvent("ZONE_CHANGED_NEW_AREA")
zoneEventFrame:SetScript("OnEvent", function(self, event)
    -- Once per zone and session.
    local zone = GetRealZoneText() or ""
    self.reported = self.reported or {}
    if zone ~= "" and not self.reported[zone] and DC:GetSetting("showWishlistAlerts") and
        DC:CheckWishlistZoneNotifications() then
        self.reported[zone] = true
    end
end)

function DC:CheckWishlistZoneNotifications()
    if not self.wishlist or #self.wishlist == 0 then
        return
    end

    local currentZone = GetRealZoneText() or ""
    local currentSubZone = GetSubZoneText() or ""
    local currentMapId = GetCurrentMapAreaID and GetCurrentMapAreaID() or 0

    local zoneLC = currentZone:lower()
    local subZoneLC = currentSubZone:lower()

    local matchingItems = {}

    for _, wish in ipairs(self.wishlist) do
        local def = self:GetDefinition(wish.type, wish.itemId)
        if def and def.source then
            local sourceText = self:FormatSource(def.source) or ""
            local sourceLC = sourceText:lower()

            -- Check if source mentions current zone or subzone
            if (zoneLC ~= "" and sourceLC:find(zoneLC, 1, true)) or
               (subZoneLC ~= "" and sourceLC:find(subZoneLC, 1, true)) then
                table.insert(matchingItems, {
                    name = def.name or "Unknown",
                    type = wish.type,
                    source = sourceText,
                })
            end
        end
    end

    if #matchingItems > 0 then
        self:ShowZoneWishlistNotification(matchingItems, currentZone)
        return true
    end
end

function DC:ShowZoneWishlistNotification(items, zone)
    if self:GetSetting("playSounds") then
        -- 3.3.5 PlaySound takes a sound NAME, not a numeric kit id.
        PlaySound("igMainMenuOpen")
    end

    -- Show in chat
    self:Print(string.format("|cff00ff00%s|r %s:", 
        L["WISHLIST_ZONE_ALERT"] or "Wishlist items available in",
        zone))
    
    for _, item in ipairs(items) do
        local typeStr = L["TAB_" .. string.upper(item.type)] or item.type
        self:Print(string.format("  |cffffd700%s|r (%s) - %s", item.name, typeStr, item.source))
    end

    -- Show toast notification if enabled
    if self:GetSetting("showNewItemToast") then
        local count = #items
        local msg = string.format(L["WISHLIST_ITEMS_HERE"] or "%d wishlist item(s) available here!", count)
        self:ShowToast("wishlist", msg, "Interface\\Icons\\INV_Misc_Map02")
    end
end