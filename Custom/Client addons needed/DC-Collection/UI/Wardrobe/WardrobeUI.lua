--[[
    DC-Collection UI/Wardrobe/WardrobeUI.lua
    =======================================

    Frame creation and static UI layout for Wardrobe.
]]

local DC = DCCollection
if not DC then return end

DC.Wardrobe = DC.Wardrobe or {}
local Wardrobe = DC.Wardrobe

local BG_FELLEATHER = "Interface\\DC\\Shared\\FelLeather_512.tga"
local BG_TINT_ALPHA = 0.60
local DEFAULT_WARDROBE_Y_OFFSET = 40

local function GetLeftPanelWidth(modelWidth, slotSize)
    local slotColumnWidth = slotSize + 10
    local modelLayoutWidth = slotColumnWidth + modelWidth + slotColumnWidth + 40
    local topButtonBarWidth = 110 + 120 + 110 + (2 * 3)
    return math.max(modelLayoutWidth, topButtonBarWidth)
end

local function ApplyLeaderboardsStyle(frame)
    if not frame or frame.__dcLeaderboardsStyled then
        return
    end
    frame.__dcLeaderboardsStyled = true

    if frame.SetBackdropColor then
        frame:SetBackdropColor(0, 0, 0, 0)
    end

    frame.bg = frame.bg or frame:CreateTexture(nil, "BACKGROUND", nil, -8)
    frame.bg:SetAllPoints()
    frame.bg:SetTexture(BG_FELLEATHER)

    frame.bgTint = frame.bgTint or frame:CreateTexture(nil, "BACKGROUND", nil, -7)
    frame.bgTint:SetAllPoints(frame.bg)
    frame.bgTint:SetTexture(0, 0, 0, BG_TINT_ALPHA)
end

local INVTYPE_LABELS = {
    [0]  = "Unknown",
    [1]  = "Head",
    [3]  = "Shoulder",
    [4]  = "Shirt",
    [5]  = "Chest",
    [6]  = "Waist",
    [7]  = "Legs",
    [8]  = "Feet",
    [9]  = "Wrist",
    [10] = "Hands",
    [13] = "One-Hand",
    [14] = "Off-Hand",
    [15] = "Ranged",
    [16] = "Back",
    [17] = "Two-Hand",
    [19] = "Tabard",
    [20] = "Robe",
    [21] = "Main Hand",
    [22] = "Off Hand",
    [23] = "Held In Off-hand",
    [25] = "Thrown",
    [26] = "Ranged",
    [28] = "Relic",
}

local function GetInvTypeLabel(invType)
    return INVTYPE_LABELS[invType] or ("InvType " .. tostring(invType))
end

local function SetSpecialFrameRegistered(frameName, shouldRegister)
    if type(frameName) ~= "string" or frameName == "" or not UISpecialFrames then
        return
    end

    local foundIndex = nil
    for i = 1, #UISpecialFrames do
        if UISpecialFrames[i] == frameName then
            foundIndex = i
            break
        end
    end

    if shouldRegister then
        if not foundIndex then
            tinsert(UISpecialFrames, frameName)
        end
    else
        if foundIndex then
            table.remove(UISpecialFrames, foundIndex)
        end
    end
end

-- ============================================================================
-- FRAME CREATION
-- ============================================================================

function Wardrobe:CreateFrame()
    if self.frame then
        return self.frame
    end

    local FRAME_WIDTH = self.FRAME_WIDTH
    local FRAME_HEIGHT = self.FRAME_HEIGHT

    local frame = CreateFrame("Frame", "DCWardrobeFrame", UIParent)
    frame:SetSize(FRAME_WIDTH, FRAME_HEIGHT)
    frame:SetPoint("CENTER", UIParent, "CENTER", 0,
        DEFAULT_WARDROBE_Y_OFFSET)
    frame:SetMovable(true)
    frame:SetClampedToScreen(true)
    frame:EnableMouse(true)
    frame:RegisterForDrag("LeftButton")
    frame:SetScript("OnDragStart", frame.StartMoving)
    frame:SetScript("OnDragStop", frame.StopMovingOrSizing)
    frame:SetScript("OnHide", function()
        if Wardrobe._suppressUnsavedOnHide then
            Wardrobe._suppressUnsavedOnHide = nil
            return
        end

        if Wardrobe._unsavedChanges then
            frame:Show()
            if type(Wardrobe.ConfirmUnsavedChanges) == "function" then
                Wardrobe:ConfirmUnsavedChanges(function()
                    Wardrobe:_HideImmediate()
                end)
            end
        end
    end)
    frame:Hide()

    local BG_FELLEATHER = "Interface\\DC\\Shared\\FelLeather_512.tga"
    local BG_TINT_ALPHA = 0.60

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

    frame.bgTint = frame:CreateTexture(nil, "BACKGROUND", nil, -7)
    frame.bgTint:SetAllPoints(frame.bg)
    frame.bgTint:SetTexture(0, 0, 0, BG_TINT_ALPHA)

    frame.portrait = frame:CreateTexture(nil, "ARTWORK")
    frame.portrait:SetSize(38, 38)
    frame.portrait:SetPoint("TOPLEFT", frame, "TOPLEFT", 6, -6)
    frame.portrait:SetTexture("Interface\\Icons\\INV_Chest_Cloth_17")

    frame.portraitBorder = frame:CreateTexture(nil, "OVERLAY")
    frame.portraitBorder:SetSize(52, 52)
    frame.portraitBorder:SetPoint("CENTER", frame.portrait, "CENTER", 0, 0)
    frame.portraitBorder:SetTexture("Interface\\Minimap\\MiniMap-TrackingBorder")

    frame.title = frame:CreateFontString(nil, "OVERLAY", "GameFontHighlightLarge")
    frame.title:SetPoint("TOP", frame, "TOP", 0, -12)
    frame.title:SetText("Wardrobe")

    frame.closeBtn = CreateFrame("Button", nil, frame, "UIPanelCloseButton")
    frame.closeBtn:SetPoint("TOPRIGHT", frame, "TOPRIGHT", -3, -3)
    frame.closeBtn:SetScript("OnClick", function() Wardrobe:Hide() end)

    frame.backBtn = CreateFrame("Button", nil, frame, "UIPanelButtonTemplate")
    frame.backBtn:SetSize(80, 22)
    frame.backBtn:SetPoint("TOPLEFT", frame, "TOPLEFT", 10, -10)
    frame.backBtn:SetText("Back")
    frame.backBtn:SetScript("OnClick", function()
        Wardrobe:Hide()
        if DC.ShowMainFrame then
            DC:ShowMainFrame()
        end
    end)

    self:CreateLeftPanel(frame)
    self:CreateRightPanel(frame)
    self:CreateBottomBar(frame)

    SetSpecialFrameRegistered("DCWardrobeFrame", true)

    self:HookItemTooltip()

    self.frame = frame
    return frame
end

function Wardrobe:SetEmbeddedMode(isEmbedded, host)
    local frame = self.frame
    if not frame then
        return
    end

    self.isEmbedded = isEmbedded and true or false

    if self.isEmbedded then
        if host then
            frame:SetParent(host)
            frame:ClearAllPoints()
            frame:SetAllPoints(host)
        end

        frame:SetMovable(false)
        frame:RegisterForDrag(nil)
        frame:SetScript("OnDragStart", nil)
        frame:SetScript("OnDragStop", nil)

        -- Hide standalone window chrome when embedded.
        if frame.closeBtn then frame.closeBtn:Hide() end
        if frame.backBtn then frame.backBtn:Hide() end
        if frame.title then frame.title:Hide() end
        if frame.portrait then frame.portrait:Hide() end
        if frame.portraitBorder then frame.portraitBorder:Hide() end
        if frame.bg then frame.bg:Hide() end
        if frame.bgTint then frame.bgTint:Hide() end

        frame:SetBackdrop(nil)

        -- Embedded: don't treat as a special frame (ESC should close main frame, not just the embedded sub-frame).
        SetSpecialFrameRegistered("DCWardrobeFrame", false)

        if self._ApplyEmbeddedLayout then
            self:_ApplyEmbeddedLayout()
        end
    else
        frame:SetParent(UIParent)
        frame:ClearAllPoints()
        frame:SetPoint("CENTER", UIParent, "CENTER", 0,
            DEFAULT_WARDROBE_Y_OFFSET)
        frame:SetSize(self.FRAME_WIDTH, self.FRAME_HEIGHT)

        frame:SetMovable(true)
        frame:RegisterForDrag("LeftButton")
        frame:SetScript("OnDragStart", frame.StartMoving)
        frame:SetScript("OnDragStop", frame.StopMovingOrSizing)

        if frame.closeBtn then frame.closeBtn:Show() end
        if frame.backBtn then frame.backBtn:Show() end
        if frame.title then frame.title:Show() end
        if frame.portrait then frame.portrait:Show() end
        if frame.portraitBorder then frame.portraitBorder:Show() end
        if frame.bg then frame.bg:Show() end

        frame:SetBackdrop({
            bgFile = "Interface\\Buttons\\WHITE8X8",
            edgeFile = "Interface\\DialogFrame\\UI-DialogBox-Border",
            tile = true, tileSize = 32, edgeSize = 32,
            insets = { left = 11, right = 12, top = 12, bottom = 11 }
        })
        frame:SetBackdropColor(0, 0, 0, 0)

        ApplyLeaderboardsStyle(frame)

        SetSpecialFrameRegistered("DCWardrobeFrame", true)

        if self._ApplyStandaloneLayout then
            self:_ApplyStandaloneLayout()
        end
    end
end

function Wardrobe:_EnsurePreviewHost()
    if not self.frame then return end
    if self.frame.previewHost then return end

    local host = CreateFrame("Frame", nil, self.frame)
    host:SetFrameStrata("HIGH")
    host:Hide()

    self.frame.previewHost = host
end

function Wardrobe:_ApplyEmbeddedLayout()
    local frame = self.frame
    if not frame then return end

    self:_EnsurePreviewHost()

    local left = frame.leftPanel
    local right = frame.rightPanel
    local bottom = frame.bottomBar
    local previewHost = frame.previewHost
    local previewModeFrame = frame.previewModeFrame

    if not left or not right or not bottom or not previewHost then
        return
    end

    local insetX = 15
    local topInset = 0      -- Move content UP to the top edge
    local bottomInset = 40  -- Move bottom bar UP from the bottom edge
    local gap = 15
    local bottomBarHeight = 50
    local previewWidth = 280  -- Larger preview area to match bigger tooltip preview
    local leftPanelWidth = GetLeftPanelWidth(self.MODEL_WIDTH, self.SLOT_SIZE)
    local usesPreviewSidebar = (self.currentTab == nil or self.currentTab == "items")

    if usesPreviewSidebar then
        -- Right-side reserved area for tooltip/model preview.
        previewHost:ClearAllPoints()
        previewHost:SetPoint("TOPRIGHT", frame, "TOPRIGHT", -insetX, -topInset)
        previewHost:SetPoint("BOTTOMRIGHT", frame, "BOTTOMRIGHT", -insetX, bottomInset)
        previewHost:SetWidth(previewWidth)
        previewHost:Show()
    else
        previewHost:Hide()
    end

    -- Left panel: slots + model + slots arrangement
    left:ClearAllPoints()
    left:SetPoint("TOPLEFT", frame, "TOPLEFT", insetX, -topInset)
    left:SetPoint("BOTTOMLEFT", frame, "BOTTOMLEFT", insetX, bottomInset + bottomBarHeight + gap)
    left:SetWidth(leftPanelWidth)

    -- Bottom bar: keep fully inside the frame, aligned to the left panel width.
    bottom:ClearAllPoints()
    bottom:SetPoint("BOTTOMLEFT", frame, "BOTTOMLEFT", insetX, bottomInset)
    bottom:SetPoint("BOTTOMRIGHT", left, "BOTTOMRIGHT", 0, bottomInset)
    bottom:SetHeight(bottomBarHeight)

    -- Right panel: fill the space between left panel and preview host.
    right:ClearAllPoints()
    right:SetPoint("TOPLEFT", left, "TOPRIGHT", gap, 0)
    if usesPreviewSidebar then
        right:SetPoint("BOTTOMRIGHT", previewHost, "BOTTOMLEFT", -gap, 0)
    else
        right:SetPoint("BOTTOMRIGHT", frame, "BOTTOMRIGHT", -insetX, bottomInset)
    end

    -- Pager and preview-mode toggle stack below the grid. Anchoring the toggle
    -- to the pager itself (instead of the panel edge) guarantees the two rows
    -- can never overlap, whatever the panel/grid widths end up being.
    if frame.pageFrame and frame.gridContainer then
        frame.pageFrame:ClearAllPoints()
        frame.pageFrame:SetPoint("TOP", frame.gridContainer, "BOTTOM", 0, -8)
    end
    if previewModeFrame then
        previewModeFrame:ClearAllPoints()
        previewModeFrame:SetParent(frame)
        if frame.pageFrame then
            previewModeFrame:SetPoint("TOP", frame.pageFrame, "BOTTOM", 0, -4)
        else
            previewModeFrame:SetPoint("BOTTOMRIGHT", right, "BOTTOMRIGHT", 0, -10)
        end
        previewModeFrame:SetFrameStrata("HIGH")
    end

    if frame.RefreshOutfitGridAnchors then
        frame.RefreshOutfitGridAnchors()
    end

    -- If the tooltip preview already exists, re-parent + re-anchor it.
    if usesPreviewSidebar and self.tooltipPreview and self.tooltipPreview.SetParent then
        self.tooltipPreview:SetParent(previewHost)
        self.tooltipPreview:ClearAllPoints()
        -- Bottom of preview host for embedded mode
        self.tooltipPreview:SetPoint("BOTTOM", previewHost, "BOTTOM", 0, 10)
    elseif self.tooltipPreview then
        self.tooltipPreview:Hide()
    end
end

function Wardrobe:_ApplyStandaloneLayout()
    local frame = self.frame
    if not frame then return end

    self:_EnsurePreviewHost()
    if frame.previewHost then
        frame.previewHost:Hide()
    end

    local left = frame.leftPanel
    local right = frame.rightPanel
    local bottom = frame.bottomBar
    local previewModeFrame = frame.previewModeFrame

    if not left or not right or not bottom then
        return
    end

    -- Restore original standalone anchors/sizes.
    local panelWidth = GetLeftPanelWidth(self.MODEL_WIDTH, self.SLOT_SIZE)
    left:ClearAllPoints()
    left:SetPoint("TOPLEFT", frame, "TOPLEFT", 15, -20)
    left:SetSize(panelWidth, self.FRAME_HEIGHT - 100)

    right:ClearAllPoints()
    right:SetPoint("TOPLEFT", left, "TOPRIGHT", 15, 0)
    right:SetPoint("BOTTOMRIGHT", frame, "BOTTOMRIGHT", -20, 70)

    bottom:ClearAllPoints()
    bottom:SetPoint("BOTTOMLEFT", left, "BOTTOMLEFT", 45, 10)
    bottom:SetSize(self.MODEL_WIDTH + 50, 50)

    if frame.pageFrame then
        frame.pageFrame:ClearAllPoints()
        frame.pageFrame:SetPoint("BOTTOM", right, "BOTTOM", 0, -58)
    end

    -- Keep the preview toggle attached to the pager so the two never overlap.
    if previewModeFrame then
        previewModeFrame:SetParent(right)
        previewModeFrame:ClearAllPoints()
        if frame.pageFrame then
            previewModeFrame:SetPoint("LEFT", frame.pageFrame, "RIGHT", 12, 0)
        else
            previewModeFrame:SetPoint("BOTTOMRIGHT", right, "BOTTOMRIGHT", 0, -58)
        end
    end

    if frame.RefreshOutfitGridAnchors then
        frame.RefreshOutfitGridAnchors()
    end

    if self.tooltipPreview and self.tooltipPreview.SetParent then
        self.tooltipPreview:SetParent(frame)
        self.tooltipPreview:ClearAllPoints()
        -- Bottom-right position to avoid overlapping with slot icons
        self.tooltipPreview:SetPoint("BOTTOMRIGHT", frame, "BOTTOMRIGHT", -20, 80)
    end
end

-- ============================================================================
-- TOOLTIP HELPERS (Wardrobe)
-- ============================================================================

function Wardrobe:_GetFixedTooltipAnchor()
    -- Prefer anchoring to the Wardrobe frame so tooltip stays near the UI.
    return (self.frame and self.frame.IsShown and self.frame:IsShown() and self.frame) or UIParent
end

function Wardrobe:ShowFixedItemTooltip(owner, itemId, extraLineFn)
    if not itemId then
        return
    end

    local anchor = self:_GetFixedTooltipAnchor()

    GameTooltip:Hide()
    GameTooltip:SetOwner(anchor, "ANCHOR_NONE")
    GameTooltip:ClearAllPoints()
    -- Position tooltip in the lower-center area to avoid overlapping with slot icons
    GameTooltip:SetPoint("BOTTOM", anchor, "BOTTOM", 0, 80)
    GameTooltip:SetClampedToScreen(true)

    GameTooltip:SetHyperlink("item:" .. tostring(itemId))
    if type(extraLineFn) == "function" then
        extraLineFn(GameTooltip)
    end
    GameTooltip:Show()
end

function Wardrobe:ShowSortMenu(anchorButton)
    if not anchorButton then
        return
    end

    -- Reuse one dropdown host frame; creating one per click leaks frames.
    self._sortMenuDropdown = self._sortMenuDropdown or
        CreateFrame("Frame", "DCWardrobeSortMenu", UIParent, "UIDropDownMenuTemplate")
    local dropdown = self._sortMenuDropdown
    local menu = {}

    for _, mode in ipairs(self.SORT_MODES or {}) do
        table.insert(menu, {
            text = mode.text,
            checked = (self.sortMode == mode.id),
            func = function()
                self.sortMode = mode.id
                self.currentPage = 1
                -- Order affects both the Items grid and the Sets grid.
                if self.currentTab == "sets" and type(self.RefreshSetsGrid) == "function" then
                    self:RefreshSetsGrid()
                else
                    self:RefreshGrid()
                end
            end,
        })
    end

    EasyMenu(menu, dropdown, anchorButton, 0, 0, "MENU")
end

function Wardrobe:ShowSlotFilterMenu(anchorButton)
    if not anchorButton then
        return
    end

    -- Reuse one dropdown host frame; creating one per click leaks frames.
    self._slotFilterMenuDropdown = self._slotFilterMenuDropdown or
        CreateFrame("Frame", "DCWardrobeSlotFilterMenu", UIParent, "UIDropDownMenuTemplate")
    local dropdown = self._slotFilterMenuDropdown
    local menu = {}

    local function GetSlotFilterMenuLabel(filter)
        if type(filter) == "table" and type(filter.label) == "string" and filter.label ~= "" then
            return filter.label
        end

        local invTypes = {}
        for invType in pairs((filter and filter.invTypes) or {}) do
            table.insert(invTypes, invType)
        end
        table.sort(invTypes)

        if #invTypes == 0 then
            return "Misc / Cosmetic"
        end

        if #invTypes == 1 then
            return GetInvTypeLabel(invTypes[1])
        end

        -- If multiple invTypes map to the same slot category, prefer a concise label.
        return GetInvTypeLabel(invTypes[1])
    end

    -- Favorites only: an Items-grid filter, combined with the slot picked below.
    if not self.currentTab or self.currentTab == "items" then
        table.insert(menu, {
            text = "Favorites only",
            checked = self.showFavoritesOnly and true or false,
            isNotRadio = true,
            keepShownOnClick = true,
            func = function()
                self:SetShowFavoritesOnly(not self.showFavoritesOnly)
            end,
        })
        table.insert(menu, { text = "Slot", isTitle = true, notCheckable = true })
    end

    table.insert(menu, {
        text = "All Slots",
        notCheckable = true,
        func = function()
            self.selectedSlotFilter = nil
            if self.frame and self.frame.slotFilterButtons then
                for _, b in ipairs(self.frame.slotFilterButtons) do
                    if b.selected then b.selected:Hide() end
                end
            end
            self:ResetSubtypeFilterForSlot()
            self.currentPage = 1
            self:RefreshActiveGrid()
        end,
    })

    for i, filter in ipairs(self.SLOT_FILTERS or {}) do
        table.insert(menu, {
            text = GetSlotFilterMenuLabel(filter),
            notCheckable = true,
            func = function()
                self.selectedSlotFilter = filter
                if self.frame and self.frame.slotFilterButtons then
                    for j, b in ipairs(self.frame.slotFilterButtons) do
                        if b.selected then
                            if j == i then b.selected:Show() else b.selected:Hide() end
                        end
                    end
                end
                self:ResetSubtypeFilterForSlot()
                self.currentPage = 1
                self:RefreshActiveGrid()
            end,
        })
    end

    EasyMenu(menu, dropdown, anchorButton, 0, 0, "MENU")
end

-- ============================================================================
-- LEFT PANEL
-- ============================================================================

function Wardrobe:CreateLeftPanel(parent)
    local MODEL_WIDTH = self.MODEL_WIDTH
    local SLOT_SIZE = self.SLOT_SIZE
    local SLOT_GAP = 6  -- Gap between slots
    local LEFT_SLOTS = 7  -- HeadSlot through WristSlot
    local RIGHT_SLOTS = 4 -- HandsSlot through FeetSlot
    local SLOT_COLUMN_WIDTH = SLOT_SIZE + 10
    local PANEL_WIDTH = GetLeftPanelWidth(MODEL_WIDTH, SLOT_SIZE)

    local left = CreateFrame("Frame", nil, parent)
    left:SetPoint("TOPLEFT", parent, "TOPLEFT", 15, -35)
    left:SetSize(PANEL_WIDTH, self.FRAME_HEIGHT - 80)

    -- Button bar at very top of left panel
    local disableTransmogBtn = CreateFrame("Button", nil, left, "UIPanelButtonTemplate")
    disableTransmogBtn:SetSize(110, 20)
    disableTransmogBtn:SetPoint("TOPLEFT", left, "TOPLEFT", 0, 0)
    disableTransmogBtn:SetText("Disable Appearances")
    disableTransmogBtn:SetScript("OnClick", function()
        Wardrobe.transmogDisabled = not Wardrobe.transmogDisabled
        if Wardrobe.transmogDisabled then
            disableTransmogBtn:SetText("Enable Appearances")
            if DC and DC.SendTransmogCommand then
                DC:SendTransmogCommand("DISABLE_ALL")
            end
        else
            disableTransmogBtn:SetText("Disable Appearances")
            if DC and DC.SendTransmogCommand then
                DC:SendTransmogCommand("ENABLE_ALL")
            end
        end
        Wardrobe:UpdateModel()
    end)
    parent.disableTransmogBtn = disableTransmogBtn

    local disableVisualsBtn = CreateFrame("Button", nil, left, "UIPanelButtonTemplate")
    disableVisualsBtn:SetSize(120, 20)
    disableVisualsBtn:SetPoint("LEFT", disableTransmogBtn, "RIGHT", 3, 0)
    disableVisualsBtn:SetText("Disable Spell Visuals")
    disableVisualsBtn:SetScript("OnClick", function()
        Wardrobe.spellVisualsDisabled = not Wardrobe.spellVisualsDisabled
        if Wardrobe.spellVisualsDisabled then
            disableVisualsBtn:SetText("Enable Spell Visuals")
        else
            disableVisualsBtn:SetText("Disable Spell Visuals")
        end
        Wardrobe:UpdateModel()
    end)
    parent.disableVisualsBtn = disableVisualsBtn

    Wardrobe.previewUnit = "player"
    
    local targetBtn = CreateFrame("Button", nil, left, "UIPanelButtonTemplate")
    targetBtn:SetSize(110, 20)
    targetBtn:SetPoint("LEFT", disableVisualsBtn, "RIGHT", 3, 0)
    targetBtn:SetText("Target: Player")
    targetBtn:SetScript("OnClick", function()
        if Wardrobe.previewUnit == "player" then
            if UnitExists("target") then
                Wardrobe.previewUnit = "target"
                targetBtn:SetText("Target: Target")
            else
                if DC and DC.Print then DC:Print("You don't have a target to preview on.") end
                return
            end
        else
            Wardrobe.previewUnit = "player"
            targetBtn:SetText("Target: Player")
        end
        Wardrobe:UpdateModel()
    end)
    parent.targetBtn = targetBtn
    parent.refreshBtn = nil
    
    -- Add loading text below buttons
    local refreshStatus = left:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    refreshStatus:SetPoint("TOPLEFT", disableTransmogBtn, "BOTTOMLEFT", 0, -5)
    refreshStatus:SetTextColor(1, 0.82, 0)
    refreshStatus:Hide()
    parent.refreshStatus = refreshStatus

    -- Transmog definitions loading progress bar
    local loadBar = CreateFrame("StatusBar", nil, left)
    loadBar:SetSize(PANEL_WIDTH - 10, 12)
    loadBar:SetPoint("TOPLEFT", refreshStatus, "BOTTOMLEFT", 0, -4)
    loadBar:SetStatusBarTexture("Interface\\TargetingFrame\\UI-StatusBar")
    loadBar:SetMinMaxValues(0, 1)
    loadBar:SetValue(0)
    loadBar:Hide()
    loadBar:SetFrameLevel((left:GetFrameLevel() or 1) + 20)
    parent.loadBar = loadBar

    local loadBarBg = loadBar:CreateTexture(nil, "BACKGROUND")
    loadBarBg:SetAllPoints(loadBar)
    loadBarBg:SetTexture(0, 0, 0, 0.45)
    loadBar.bg = loadBarBg

    local loadText = loadBar:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    loadText:SetPoint("CENTER", loadBar, "CENTER", 0, 0)
    loadText:SetTextColor(1, 0.82, 0)
    loadText:SetText("")
    parent.loadText = loadText

    -- Center the model between left and right slot columns
    local modelX = SLOT_COLUMN_WIDTH + 10  -- After left slot column
    local modelHeight = 320  -- Slightly smaller model height
    local modelFrame = CreateFrame("Frame", nil, left)
    modelFrame:SetPoint("TOPLEFT", left, "TOPLEFT", modelX, -28)
    modelFrame:SetSize(MODEL_WIDTH, modelHeight)

    local modelTitle = left:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    modelTitle:SetPoint("BOTTOM", modelFrame, "TOP", 0, 6)
    modelTitle:SetText("")
    parent.modelTitle = modelTitle

    modelFrame.bg = modelFrame:CreateTexture(nil, "BACKGROUND")
    modelFrame.bg:SetAllPoints()
    modelFrame.bg:SetTexture(0, 0, 0, 0.5)

    local model = CreateFrame("DressUpModel", "DCWardrobeModel", modelFrame)
    model:SetAllPoints()
    model:SetUnit("player")
    model:SetLight(1, 0, 0, 0, -1, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0)
    model._dcPreviewSequence = Wardrobe.PREVIEW_IDLE_SEQUENCE or 0
    if type(Wardrobe.StabilizePreviewModel) == "function" then
        Wardrobe:StabilizePreviewModel(model, model._dcPreviewSequence)
    end

    -- Rotate (with release momentum), additive wheel zoom, and right-drag pan.
    -- Defined in CameraDB.lua; initializes a full-body framing so zoom/pan work
    -- before any slot is selected.
    Wardrobe:_SetupModelController(model)

    parent.model = model
    parent.modelFrame = modelFrame

    parent.slotButtons = {}

    -- Calculate vertical positions for slots distributed along model height
    -- Left slots: 7 slots evenly spaced from top to bottom of model
    -- Right slots: 4 slots evenly spaced in the upper portion
    local slotStartY = 0  -- Start at top of model

    for _, slotDef in ipairs(self.EQUIPMENT_SLOTS or {}) do
        local btn = CreateFrame("Button", nil, left)
        btn:SetSize(SLOT_SIZE, SLOT_SIZE)
        btn.slotDef = slotDef

        if slotDef.side == "left" then
            -- Left column: 7 slots distributed vertically along model left edge
            -- Spacing: (modelHeight - SLOT_SIZE) / (7-1) = even distribution
            local spacing = (modelHeight - SLOT_SIZE - 20) / 6
            local yPos = -(slotDef.row - 1) * spacing - 10
            btn:SetPoint("TOPRIGHT", modelFrame, "TOPLEFT", -5, yPos)
        elseif slotDef.side == "right" then
            -- Right column: 4 slots distributed in upper portion of model
            local spacing = (modelHeight - SLOT_SIZE - 20) / 4
            local yPos = -(slotDef.row - 1) * spacing - 10
            btn:SetPoint("TOPLEFT", modelFrame, "TOPRIGHT", 5, yPos)
        elseif slotDef.side == "bottom" then
            -- Weapons: packed together horizontally centered under the model
            local weaponGap = 4  -- Gap between weapon slots
            local totalWidth = (SLOT_SIZE * 3) + (weaponGap * 2)  -- 3 slots + 2 gaps
            local startX = -(totalWidth / 2) + (SLOT_SIZE / 2)  -- Center offset
            if slotDef.key == "MainHandSlot" then
                btn:SetPoint("TOP", modelFrame, "BOTTOM", startX, -8)
            elseif slotDef.key == "SecondaryHandSlot" then
                btn:SetPoint("TOP", modelFrame, "BOTTOM", 0, -8)
            else
                -- Ranged slot
                btn:SetPoint("TOP", modelFrame, "BOTTOM", -startX, -8)
            end
        end

        btn.bg = btn:CreateTexture(nil, "BACKGROUND")
        btn.bg:SetAllPoints()
        btn.bg:SetTexture("Interface\\PaperDoll\\UI-Backpack-EmptySlot")

        btn.icon = btn:CreateTexture(nil, "ARTWORK")
        btn.icon:SetPoint("TOPLEFT", 2, -2)
        btn.icon:SetPoint("BOTTOMRIGHT", -2, 2)
        btn.icon:SetTexture(Wardrobe:GetSlotIcon(slotDef.key))

        btn.highlight = btn:CreateTexture(nil, "OVERLAY")
        btn.highlight:SetAllPoints()
        btn.highlight:SetTexture(1, 0.82, 0, 0.3)
        btn.highlight:Hide()
        
        btn.hoverGlow = btn:CreateTexture(nil, "HIGHLIGHT")
        btn.hoverGlow:SetAllPoints()
        btn.hoverGlow:SetTexture(1, 1, 1, 0.2)
        btn.hoverGlow:SetBlendMode("ADD")

        btn.transmogApplied = btn:CreateTexture(nil, "BORDER")
        btn.transmogApplied:SetPoint("TOPLEFT", -2, 2)
        btn.transmogApplied:SetPoint("BOTTOMRIGHT", 2, -2)
        btn.transmogApplied:SetTexture("Interface\\Buttons\\UI-ActionButton-Border")
        btn.transmogApplied:SetBlendMode("ADD")
        btn.transmogApplied:SetVertexColor(1, 0.6, 0)
        btn.transmogApplied:Hide()

        btn:RegisterForClicks("LeftButtonUp", "RightButtonUp")

        btn:SetScript("OnClick", function(selfBtn, button)
            if button == "LeftButton" then
                -- Ctrl+Click: Show Wowhead link
                if IsControlKeyDown and IsControlKeyDown() then
                    local invSlotId = GetInventorySlotInfo(slotDef.key)
                    if invSlotId then
                        local itemId = GetInventoryItemID("player", invSlotId)
                        if itemId then
                            local _, itemLink = GetItemInfo(itemId)
                            if itemLink then
                                if ChatEdit_GetActiveWindow and ChatEdit_GetActiveWindow() then
                                    ChatEdit_InsertLink(itemLink)
                                else
                                    DEFAULT_CHAT_FRAME.editBox:Show()
                                    ChatEdit_InsertLink(itemLink)
                                end
                            end
                        end
                    end
                else
                    -- Regular click: Select slot and update camera
                    if Wardrobe.currentTab ~= "items" then
                        Wardrobe:SelectTab("items")
                    end
                    Wardrobe:SelectSlot(slotDef)
                end
            elseif button == "RightButton" then
                -- Right-click: Reset transmog for this slot
                Wardrobe:ShowSlotContextMenu(slotDef)
            end
        end)

        btn:SetScript("OnEnter", function(selfBtn)
            GameTooltip:SetOwner(selfBtn, "ANCHOR_RIGHT")
            local invSlotId, occupied = Wardrobe:GetSlotOccupancy(slotDef.key)
            if invSlotId and occupied then
                -- SetInventoryItem is slot-based, so it resolves the item even for
                -- upgrade-clone items whose entry GetInventoryItemID/Link cannot
                -- return (this is how the paperdoll shows their tooltip).
                if not GameTooltip:SetInventoryItem("player", invSlotId) then
                    GameTooltip:AddLine(slotDef.label, 1, 1, 1)
                end
                GameTooltip:AddLine(" ")

                -- Show transmog status
                local eqSlot = invSlotId - 1
                local state = DC.transmogState or {}
                local applied = state[tostring(eqSlot)] and tonumber(state[tostring(eqSlot)]) ~= 0
                if Wardrobe:IsSlotHidden(eqSlot) then
                    GameTooltip:AddLine("Slot hidden", 1, 0.4, 0)
                elseif applied then
                    GameTooltip:AddLine("Appearance applied", 1, 0.82, 0)
                end
            else
                GameTooltip:AddLine(slotDef.label, 1, 1, 1)
                GameTooltip:AddLine("No item equipped", 0.8, 0.8, 0.8)
            end
            GameTooltip:AddLine(" ")
            GameTooltip:AddLine("Click to select and preview", 0.7, 0.7, 0.7)
            GameTooltip:AddLine("Ctrl+Click to link item", 0.7, 0.7, 0.7)
            GameTooltip:AddLine("Right-click for options", 0.7, 0.7, 0.7)
            GameTooltip:Show()
        end)
        btn:SetScript("OnLeave", function()
            GameTooltip:Hide()
        end)

        table.insert(parent.slotButtons, btn)
    end

    parent.leftPanel = left
end

-- ============================================================================
-- RIGHT PANEL
-- ============================================================================

function Wardrobe:CreateRightPanel(parent)
    local GRID_ICON_SIZE = self.GRID_ICON_SIZE
    local GRID_COLS = self.GRID_COLS
    local GRID_ROWS = self.GRID_ROWS
    local ITEMS_PER_PAGE = self.ITEMS_PER_PAGE

    local right = CreateFrame("Frame", nil, parent)
    -- Anchor against the current left panel bounds so button rows cannot intrude.
    if parent.leftPanel then
        right:SetPoint("TOPLEFT", parent.leftPanel, "TOPRIGHT", 15, -15)
    else
        right:SetPoint("TOPLEFT", parent, "TOPLEFT", 380, -50)
    end
    right:SetPoint("BOTTOMRIGHT", parent, "BOTTOMRIGHT", -20, 70)

    local tabs = {
        { key = "items", label = "Items" },
        { key = "sets", label = "Sets" },
        { key = "outfits", label = "Outfits" },
        { key = "community", label = "Community" },
    }

    parent.tabButtons = {}

    for i, tabDef in ipairs(tabs) do
        local tab = CreateFrame("Button", nil, right)
        tab:SetSize(80, 25)
        tab:SetPoint("TOPLEFT", right, "TOPLEFT", (i - 1) * 90, 0)
        tab.key = tabDef.key

        tab.bg = tab:CreateTexture(nil, "BACKGROUND")
        tab.bg:SetAllPoints()
        tab.bg:SetTexture(0.2, 0.2, 0.2, 0.8)

        tab.selected = tab:CreateTexture(nil, "BORDER")
        tab.selected:SetAllPoints()
        tab.selected:SetTexture(1, 0.82, 0, 0.2)
        tab.selected:Hide()

        tab.text = tab:CreateFontString(nil, "OVERLAY", "GameFontNormal")
        tab.text:SetPoint("CENTER")
        tab.text:SetText(tabDef.label)

        tab:SetScript("OnClick", function()
            Wardrobe:SelectTab(tabDef.key)
        end)

        tab:SetScript("OnEnter", function(selfTab)
            selfTab.bg:SetTexture(0.3, 0.3, 0.3, 0.8)
        end)
        tab:SetScript("OnLeave", function(selfTab)
            selfTab.bg:SetTexture(0.2, 0.2, 0.2, 0.8)
        end)

        table.insert(parent.tabButtons, tab)
    end

    -- Save Outfit Button
    local newOutfitBtn = CreateFrame("Button", nil, right, "UIPanelButtonTemplate")
    newOutfitBtn:SetSize(60, 25)
    newOutfitBtn:SetPoint("LEFT", parent.tabButtons[#parent.tabButtons], "RIGHT", 5, 0)
    newOutfitBtn:SetText("Save")
    newOutfitBtn:SetScript("OnClick", function()
        if Wardrobe.ShowSaveOutfitDialog then
            Wardrobe:ShowSaveOutfitDialog()
        end
    end)
    newOutfitBtn:SetScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
        GameTooltip:SetText("Save Current Outfit")
        GameTooltip:Show()
    end)
    newOutfitBtn:SetScript("OnLeave", function() GameTooltip:Hide() end)
    parent.newOutfitBtn = newOutfitBtn

    -- Randomize Outfit Button (Dice)
    local randomOutfitBtn = CreateFrame("Button", nil, right, "UIPanelButtonTemplate")
    randomOutfitBtn:SetSize(25, 25)
    randomOutfitBtn:SetPoint("LEFT", newOutfitBtn, "RIGHT", 5, 0)
    randomOutfitBtn:SetText("R") -- Placeholder text, maybe replace with Dice icon if available
    randomOutfitBtn:SetScript("OnClick", function()
        if Wardrobe.RandomizeOutfit then
            Wardrobe:RandomizeOutfit()
        end
    end)
    randomOutfitBtn:SetScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
        GameTooltip:SetText("Randomize Outfit")
        GameTooltip:AddLine("Gives you a random look from your collected items.", 1, 1, 1)
        GameTooltip:Show()
    end)
    randomOutfitBtn:SetScript("OnLeave", function() GameTooltip:Hide() end)
    parent.randomOutfitBtn = randomOutfitBtn

    -- Filter controls row (Order By, Filter, Quality dropdown, Search box)
    local filterControlsY = -30  -- Position below tabs
    
    local orderBtn = CreateFrame("Button", nil, right, "UIPanelButtonTemplate")
    orderBtn:SetSize(70, 22)
    orderBtn:SetPoint("TOPLEFT", right, "TOPLEFT", 0, filterControlsY)
    orderBtn:SetText("Order By")
    orderBtn:SetScript("OnClick", function()
        Wardrobe:ShowSortMenu(orderBtn)
    end)
    orderBtn:SetScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_TOP")
        GameTooltip:SetText("Order By", 1, 0.82, 0)
        GameTooltip:AddLine("Current: " .. Wardrobe:GetSortModeText(Wardrobe.sortMode), 1, 1, 1)
        GameTooltip:Show()
    end)
    orderBtn:SetScript("OnLeave", function() GameTooltip:Hide() end)
    parent.orderBtn = orderBtn

    local filterBtn = CreateFrame("Button", nil, right, "UIPanelButtonTemplate")
    filterBtn:SetSize(55, 22)
    filterBtn:SetPoint("LEFT", orderBtn, "RIGHT", 5, 0)
    filterBtn:SetText("Filter")
    filterBtn:SetScript("OnClick", function()
        Wardrobe:ShowSlotFilterMenu(filterBtn)
    end)
    parent.filterBtn = filterBtn

    -- Quality filter dropdown
    local qualityDropdown = CreateFrame("Frame", "DCWardrobeQualityDropdown", right, "UIDropDownMenuTemplate")
    qualityDropdown:SetPoint("LEFT", filterBtn, "RIGHT", -5, -2)
    UIDropDownMenu_SetWidth(qualityDropdown, 90)
    
    UIDropDownMenu_Initialize(qualityDropdown, function(self, level)
        for _, qualInfo in ipairs(Wardrobe.QUALITY_FILTERS or {}) do
            local info = UIDropDownMenu_CreateInfo()
            info.text = qualInfo.text
            info.value = qualInfo.id
            info.func = function(btn)
                Wardrobe.selectedQualityFilter = btn.value
                UIDropDownMenu_SetText(qualityDropdown, btn:GetText())
                CloseDropDownMenus()
                Wardrobe.currentPage = 1
                Wardrobe:RefreshActiveGrid()
            end
            info.checked = (Wardrobe.selectedQualityFilter == qualInfo.id)
            if qualInfo.color then
                info.colorCode = string.format("|cff%02x%02x%02x", 
                    (qualInfo.color.r or 1) * 255, 
                    (qualInfo.color.g or 1) * 255, 
                    (qualInfo.color.b or 1) * 255)
            end
            UIDropDownMenu_AddButton(info, level)
        end
    end)
    
    Wardrobe.selectedQualityFilter = Wardrobe.selectedQualityFilter or 0
    UIDropDownMenu_SetText(qualityDropdown, "All Qualities")
    parent.qualityDropdown = qualityDropdown

    -- Expansion filter dropdown (stock WotLK items vs retail downports)
    local expansionDropdown = CreateFrame("Frame", "DCWardrobeExpansionDropdown", right, "UIDropDownMenuTemplate")
    expansionDropdown:SetPoint("LEFT", qualityDropdown, "RIGHT", -24, 0)
    UIDropDownMenu_SetWidth(expansionDropdown, 100)

    UIDropDownMenu_Initialize(expansionDropdown, function(self, level)
        for _, expInfo in ipairs(Wardrobe.EXPANSION_FILTERS or {}) do
            local info = UIDropDownMenu_CreateInfo()
            info.text = expInfo.text
            info.value = expInfo.id
            info.func = function(btn)
                Wardrobe.selectedExpansionFilter = btn.value
                UIDropDownMenu_SetText(expansionDropdown, btn:GetText())
                CloseDropDownMenus()
                Wardrobe.currentPage = 1
                Wardrobe:RefreshGrid()
            end
            info.checked = ((Wardrobe.selectedExpansionFilter or "all") == expInfo.id)
            UIDropDownMenu_AddButton(info, level)
        end
    end)

    Wardrobe.selectedExpansionFilter = Wardrobe.selectedExpansionFilter or "all"
    UIDropDownMenu_SetText(expansionDropdown, "All Expansions")
    parent.expansionDropdown = expansionDropdown

    -- Armor/weapon type filter. The options depend on the selected slot, so the
    -- menu is rebuilt on open rather than baked once.
    local subtypeDropdown = CreateFrame("Frame", "DCWardrobeSubtypeDropdown", right, "UIDropDownMenuTemplate")
    subtypeDropdown:SetPoint("LEFT", expansionDropdown, "RIGHT", -24, 0)
    UIDropDownMenu_SetWidth(subtypeDropdown, 95)

    UIDropDownMenu_Initialize(subtypeDropdown, function(self, level)
        local info = UIDropDownMenu_CreateInfo()
        info.text = "All Types"
        info.value = "all"
        info.func = function(btn)
            Wardrobe.selectedSubtypeFilter = "all"
            UIDropDownMenu_SetText(subtypeDropdown, btn:GetText())
            CloseDropDownMenus()
            Wardrobe.currentPage = 1
            Wardrobe:RefreshGrid()
        end
        info.checked = ((Wardrobe.selectedSubtypeFilter or "all") == "all")
        UIDropDownMenu_AddButton(info, level)

        for _, optId in ipairs(Wardrobe:GetSubtypeOptionIdsForCurrentSlot()) do
            local opt = Wardrobe.SUBTYPE_OPTIONS[optId]
            if opt then
                local entry = UIDropDownMenu_CreateInfo()
                entry.text = opt.text
                entry.value = optId
                entry.func = function(btn)
                    Wardrobe.selectedSubtypeFilter = btn.value
                    UIDropDownMenu_SetText(subtypeDropdown, btn:GetText())
                    CloseDropDownMenus()
                    Wardrobe.currentPage = 1
                    Wardrobe:RefreshGrid()
                end
                entry.checked = (Wardrobe.selectedSubtypeFilter == optId)
                UIDropDownMenu_AddButton(entry, level)
            end
        end
    end)

    subtypeDropdown:SetScript("OnEnter", function(selfFrame)
        GameTooltip:SetOwner(selfFrame, "ANCHOR_TOP")
        GameTooltip:SetText("Armor / Weapon Type", 1, 0.82, 0)
        if Wardrobe:HasNativeSubtypeFilter() then
            GameTooltip:AddLine("Options follow the selected slot.", 1, 1, 1)
        else
            GameTooltip:AddLine("Your client library is older than this filter.", 1, 0.5, 0.5)
            GameTooltip:AddLine("Filtering still works but browsing is slower.", 0.7, 0.7, 0.7)
        end
        GameTooltip:Show()
    end)
    subtypeDropdown:SetScript("OnLeave", function() GameTooltip:Hide() end)

    Wardrobe.selectedSubtypeFilter = Wardrobe.selectedSubtypeFilter or "all"
    UIDropDownMenu_SetText(subtypeDropdown, "All Types")
    parent.subtypeDropdown = subtypeDropdown

    -- Universal search box (searches name, itemID, and displayID simultaneously)
    local searchBox = CreateFrame("EditBox", "DCWardrobeSearchBox", right, "InputBoxTemplate")
    searchBox:SetSize(110, 20)
    searchBox:SetPoint("LEFT", subtypeDropdown, "RIGHT", -10, 2)
    searchBox:SetAutoFocus(false)
    searchBox:SetMaxLetters(50)

    local searchIcon = searchBox:CreateTexture(nil, "OVERLAY")
    searchIcon:SetSize(14, 14)
    searchIcon:SetPoint("LEFT", searchBox, "LEFT", -16, 0)
    searchIcon:SetTexture("Interface\\Common\\UI-Searchbox-Icon")

    searchBox:SetScript("OnTextChanged", function(selfBox)
        Wardrobe.searchText = selfBox:GetText() or ""
    end)
    searchBox:SetScript("OnEnterPressed", function(selfBox)
        selfBox:ClearFocus()
        Wardrobe.currentPage = 1
        Wardrobe:RefreshActiveGrid()
    end)
    searchBox:SetScript("OnEscapePressed", function(selfBox)
        selfBox:SetText("")
        selfBox:ClearFocus()
        Wardrobe.searchText = ""
        Wardrobe.currentPage = 1
        Wardrobe:RefreshActiveGrid()
    end)
    searchBox:SetScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_TOP")
        GameTooltip:SetText("Universal Search:", 1, 0.82, 0)
        GameTooltip:AddLine("Searches across all fields:", 1, 1, 1)
        GameTooltip:AddLine("• Item Name", 1, 1, 1)
        GameTooltip:AddLine("• Item ID", 1, 1, 1)
        GameTooltip:AddLine("• Display ID", 1, 1, 1)
        GameTooltip:AddLine(" ")
        GameTooltip:AddLine("Press Enter to search", 0.7, 0.7, 0.7)
        GameTooltip:Show()
    end)
    searchBox:SetScript("OnLeave", function() GameTooltip:Hide() end)
    parent.searchBox = searchBox

    -- Host for the Community Outfits UI (separate grid + paging)
    local communityHost = CreateFrame("Frame", nil, right)
    communityHost:SetPoint("TOPLEFT", right, "TOPLEFT", 0, filterControlsY)
    communityHost:SetPoint("BOTTOMRIGHT", right, "BOTTOMRIGHT", 0, 0)
    communityHost:Hide()
    parent.communityHost = communityHost

    -- For the desired Community layout, we use the full right panel for the outfits grid/list.
    parent.communityListHost = communityHost

    -- Slot filter icons (below the filter controls row)
    local slotFilterFrame = CreateFrame("Frame", nil, right)
    slotFilterFrame:SetPoint("TOPLEFT", right, "TOPLEFT", 0, -60)
    slotFilterFrame:SetSize(right:GetWidth(), 32)

    parent.slotFilterButtons = {}
    local filterIconSize = 28

    for i, filter in ipairs(self.SLOT_FILTERS or {}) do
        local btn = CreateFrame("Button", nil, slotFilterFrame)
        btn:SetSize(filterIconSize, filterIconSize)
        btn:SetPoint("LEFT", slotFilterFrame, "LEFT", (i - 1) * (filterIconSize + 4), 0)
        btn.filterDef = filter

        btn.icon = btn:CreateTexture(nil, "ARTWORK")
        btn.icon:SetAllPoints()
        btn.icon:SetTexture(filter.icon)
        btn.icon:SetTexCoord(0.08, 0.92, 0.08, 0.92)

        btn.selected = btn:CreateTexture(nil, "OVERLAY")
        btn.selected:SetAllPoints()
        btn.selected:SetTexture(1, 0.82, 0, 0.4)
        btn.selected:Hide()

        btn:SetScript("OnClick", function()
            if Wardrobe.selectedSlotFilter == filter then
                Wardrobe.selectedSlotFilter = nil
                btn.selected:Hide()
            else
                for _, b in ipairs(parent.slotFilterButtons) do
                    b.selected:Hide()
                end
                Wardrobe.selectedSlotFilter = filter
                btn.selected:Show()
            end
            Wardrobe:ResetSubtypeFilterForSlot()
            Wardrobe.currentPage = 1
            Wardrobe:RefreshGrid()
        end)

        btn:SetScript("OnEnter", function(selfBtn)
            GameTooltip:SetOwner(selfBtn, "ANCHOR_RIGHT")
            GameTooltip:AddLine("Slot Filter", 1, 0.82, 0)

            local invTypes = {}
            for invType in pairs(filter.invTypes or {}) do
                table.insert(invTypes, invType)
            end
            table.sort(invTypes)

            if #invTypes == 0 then
                GameTooltip:AddLine("Misc / Cosmetic", 1, 1, 1)
            else
                for _, invType in ipairs(invTypes) do
                    local label = GetInvTypeLabel(invType)
                    if invType == 0 then label = "Misc / Cosmetic" end
                    GameTooltip:AddLine(string.format("%s", label), 1, 1, 1)
                end
            end

            GameTooltip:Show()
        end)
        btn:SetScript("OnLeave", function()
            GameTooltip:Hide()
        end)

        table.insert(parent.slotFilterButtons, btn)
    end

    local collectedFrame = CreateFrame("Frame", nil, right)
    collectedFrame:SetPoint("TOPLEFT", slotFilterFrame, "BOTTOMLEFT", 0, -10)
    collectedFrame:SetSize(right:GetWidth(), 20)

    collectedFrame.bar = CreateFrame("StatusBar", nil, collectedFrame)
    collectedFrame.bar:SetSize(200, 12)
    collectedFrame.bar:SetPoint("LEFT", collectedFrame, "LEFT", 0, 0)
    collectedFrame.bar:SetStatusBarTexture("Interface\\TargetingFrame\\UI-StatusBar")
    collectedFrame.bar:SetStatusBarColor(0.1, 0.8, 0.1)
    collectedFrame.bar:SetMinMaxValues(0, 1)
    collectedFrame.bar:SetValue(0)

    collectedFrame.bar.bg = collectedFrame.bar:CreateTexture(nil, "BACKGROUND")
    collectedFrame.bar.bg:SetAllPoints()
    collectedFrame.bar.bg:SetTexture(0, 0, 0, 0.5)

    collectedFrame.text = collectedFrame:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    collectedFrame.text:SetPoint("LEFT", collectedFrame.bar, "RIGHT", 10, 0)
    collectedFrame.text:SetText("Collected 0 / 0")

    parent.collectedFrame = collectedFrame

    local showUncollectedCheck = CreateFrame("CheckButton", "DCWardrobeShowUncollectedCheck", right, "UICheckButtonTemplate")
    showUncollectedCheck:SetPoint("LEFT", collectedFrame.text, "RIGHT", 18, 0)
    showUncollectedCheck:SetChecked(Wardrobe.showUncollected and true or false)
    if _G["DCWardrobeShowUncollectedCheckText"] then
        _G["DCWardrobeShowUncollectedCheckText"]:SetText("Show uncollected")
    end
    showUncollectedCheck:SetScript("OnClick", function(btn)
        Wardrobe.showUncollected = btn:GetChecked() and true or false
        Wardrobe.currentPage = 1
        Wardrobe:RefreshGrid()
    end)
    parent.showUncollectedCheck = showUncollectedCheck

    -- "3D" toggle: render a live model per grid cell instead of a flat icon.
    local gridPreviewCheck = CreateFrame("CheckButton", "DCWardrobeGridPreviewCheck", right, "UICheckButtonTemplate")
    gridPreviewCheck:SetPoint("LEFT", showUncollectedCheck, "RIGHT", 90, 0)
    gridPreviewCheck:SetChecked(Wardrobe.gridPreviewMode and true or false)
    if _G["DCWardrobeGridPreviewCheckText"] then
        _G["DCWardrobeGridPreviewCheckText"]:SetText("3D")
    end
    gridPreviewCheck:SetScript("OnClick", function(btn)
        Wardrobe.gridPreviewMode = btn:GetChecked() and true or false
        Wardrobe:RefreshActiveGrid()
    end)
    gridPreviewCheck:SetScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_TOP")
        GameTooltip:SetText("3D Appearance Grid", 1, 0.82, 0)
        GameTooltip:AddLine("Show each appearance on a live character model", 1, 1, 1)
        GameTooltip:AddLine("instead of a flat item icon.", 1, 1, 1)
        GameTooltip:AddLine(" ")
        GameTooltip:AddLine("Heavier on the GPU; turn off if the grid feels slow.", 0.7, 0.7, 0.7)
        GameTooltip:Show()
    end)
    gridPreviewCheck:SetScript("OnLeave", function() GameTooltip:Hide() end)
    parent.gridPreviewCheck = gridPreviewCheck

    -- Create a decorative frame around the grid area (snug fit around the icon grid)
    local gridContainer = CreateFrame("Frame", nil, right)
    gridContainer:SetPoint("TOPLEFT", collectedFrame, "BOTTOMLEFT", 0, -5)

    local gridGap = 8
    local gridPad = 16
    local gridWidth = (GRID_COLS * GRID_ICON_SIZE) + ((GRID_COLS - 1) * gridGap)
    local gridHeight = (GRID_ROWS * GRID_ICON_SIZE) + ((GRID_ROWS - 1) * gridGap)
    gridContainer:SetSize(gridWidth + (gridPad * 2), gridHeight + (gridPad * 2))
    
    -- Add backdrop for visual separation
    gridContainer:SetBackdrop({
        bgFile = "Interface\\Buttons\\WHITE8X8",
        edgeFile = "Interface\\DialogFrame\\UI-DialogBox-Border",
        tile = true, tileSize = 32, edgeSize = 32,
        insets = { left = 11, right = 12, top = 12, bottom = 11 }
    })
    gridContainer:SetBackdropColor(0, 0, 0, 0)

    ApplyLeaderboardsStyle(gridContainer)
    parent.gridContainer = gridContainer

    local gridFrame = CreateFrame("Frame", nil, gridContainer)
    gridFrame:SetPoint("TOPLEFT", gridContainer, "TOPLEFT", gridPad, -gridPad)
    gridFrame:SetPoint("BOTTOMRIGHT", gridContainer, "BOTTOMRIGHT", -gridPad, gridPad)

    parent.gridButtons = {}

    for i = 1, ITEMS_PER_PAGE do
        local btn = CreateFrame("Button", nil, gridFrame)
        btn:SetSize(GRID_ICON_SIZE, GRID_ICON_SIZE)

        local row = math.floor((i - 1) / GRID_COLS)
        local col = (i - 1) % GRID_COLS
        btn:SetPoint("TOPLEFT", gridFrame, "TOPLEFT", col * (GRID_ICON_SIZE + gridGap), -row * (GRID_ICON_SIZE + gridGap))

        btn.bg = btn:CreateTexture(nil, "BACKGROUND")
        btn.bg:SetAllPoints()
        btn.bg:SetTexture(0, 0, 0, 0.6)

        btn.icon = btn:CreateTexture(nil, "ARTWORK")
        btn.icon:SetPoint("TOPLEFT", 3, -3)
        btn.icon:SetPoint("BOTTOMRIGHT", -3, 3)
        btn.icon:SetTexture("Interface\\Icons\\INV_Misc_QuestionMark")
        
        btn.hoverHighlight = btn:CreateTexture(nil, "HIGHLIGHT")
        btn.hoverHighlight:SetAllPoints()
        btn.hoverHighlight:SetTexture(1, 1, 1, 0.3)
        btn.hoverHighlight:SetBlendMode("ADD")

        btn.selected = btn:CreateTexture(nil, "OVERLAY")
        btn.selected:SetPoint("TOPLEFT", -2, 2)
        btn.selected:SetPoint("BOTTOMRIGHT", 2, -2)
        btn.selected:SetTexture("Interface\\Buttons\\UI-ActionButton-Border")
        btn.selected:SetBlendMode("ADD")
        btn.selected:SetVertexColor(1, 0.82, 0)
        btn.selected:Hide()

        btn.notCollected = btn:CreateTexture(nil, "OVERLAY")
        btn.notCollected:SetAllPoints()
        btn.notCollected:SetTexture(0, 0, 0, 0.6)
        btn.notCollected:Hide()

        btn.wishOverlay = btn:CreateTexture(nil, "OVERLAY")
        btn.wishOverlay:SetAllPoints()
        btn.wishOverlay:SetTexture(1, 0.82, 0, 0.18)
        btn.wishOverlay:Hide()

        btn:RegisterForClicks("LeftButtonUp", "RightButtonUp")

        btn:SetScript("OnClick", function(selfBtn, button)
            if not selfBtn.itemData then return end

            if IsShiftKeyDown and IsShiftKeyDown() and button == "LeftButton" then
                local itemId = selfBtn.itemData.itemId
                if itemId then
                    local _, link = GetItemInfo(itemId)
                    if not link then
                        -- Fallback link
                         link = "\124cffff8000\124Hitem:" .. itemId .. ":0:0:0:0:0:0:0:0\124h[Item " .. itemId .. "]\124h\124r"
                    end
                    if ChatEdit_InsertLink then
                        if not ChatEdit_GetActiveWindow() then
                            DEFAULT_CHAT_FRAME.editBox:Show()
                            DEFAULT_CHAT_FRAME.editBox:SetText("")
                        end
                        ChatEdit_InsertLink(link)
                    end
                end
                return
            end

            if IsAltKeyDown and IsAltKeyDown() and button == "LeftButton" then
                local itemId = selfBtn.itemData.itemId
                if not itemId then return end
                if DC and DC.RequestAddWishlist and DC.RequestRemoveWishlist then
                    if Wardrobe:IsWishlistedTransmog(itemId) then
                        DC:RequestRemoveWishlist("transmog", itemId)
                    else
                        DC:RequestAddWishlist("transmog", itemId)
                    end
                end
                return
            end

            if button == "LeftButton" then
                -- Preview on left-click and keep tooltip visible
                if selfBtn.itemData.itemId then
                    selfBtn.keepPreviewOnClick = true
                    Wardrobe:PreviewAppearance(selfBtn.itemData.itemId)
                    -- Keep showing the tooltip preview
                    Wardrobe:ShowTooltipPreview(selfBtn.itemData.itemId)
                end
                -- Note: Don't auto-apply, let user apply manually to avoid confusion
            else
                -- Hide preview on right-click for context menu
                selfBtn.keepPreviewOnClick = false
                Wardrobe:HideTooltipPreview()
                Wardrobe:ShowAppearanceContextMenu(selfBtn.itemData)
            end
        end)

        btn:SetScript("OnEnter", function(selfBtn)
            if not selfBtn.itemData then return end
            
            -- Show tooltip preview
            if selfBtn.itemData.itemId then
                Wardrobe:ShowTooltipPreview(selfBtn.itemData.itemId)
            end
            
            Wardrobe:ShowFixedItemTooltip(selfBtn, selfBtn.itemData.itemId, function(tip)
                tip:AddLine(" ")

                if selfBtn.itemData.displayId then
                    tip:AddLine("DisplayId: " .. tostring(selfBtn.itemData.displayId), 0.85, 0.85, 0.85)
                end

                local ids = selfBtn.itemData.itemIds
                local idsTotal = selfBtn.itemData.itemIdsTotal
                if type(idsTotal) == "string" then idsTotal = tonumber(idsTotal) end
                if type(ids) == "table" and (#ids > 0 or idsTotal) then
                    local shown = {}
                    local maxShow = 10
                    local n = 0
                    for _, v in ipairs(ids) do
                        if n >= maxShow then break end
                        local iv = type(v) == "string" and tonumber(v) or v
                        if iv and not shown[iv] then
                            shown[iv] = true
                            n = n + 1
                        end
                    end

                    local list = {}
                    for iv in pairs(shown) do
                        table.insert(list, iv)
                    end
                    table.sort(list)

                    local line = "Variants: "
                    if #list > 0 then
                        for i = 1, #list do
                            if i > 1 then line = line .. ", " end
                            line = line .. tostring(list[i])
                        end
                    end

                    if idsTotal and idsTotal > #ids then
                        line = line .. string.format(" (+%d more)", (idsTotal - #ids))
                    end
                    tip:AddLine(line, 0.85, 0.85, 0.85)
                end

                if selfBtn.itemData.collected then
                    tip:AddLine("Appearance collected", 0.1, 1, 0.1)
                else
                    if Wardrobe:IsWishlistedTransmog(selfBtn.itemData.itemId) then
                        tip:AddLine("Wishlisted", 1, 0.82, 0)
                    end
                end
                tip:AddLine("Left-click to preview", 0.7, 0.7, 0.7)
                tip:AddLine("Right-click to apply or add to wishlist", 0.7, 0.7, 0.7)
                tip:AddLine("Shift-click to toggle wishlist", 0.7, 0.7, 0.7)
            end)
        end)
        btn:SetScript("OnLeave", function(selfBtn) 
            GameTooltip:Hide() 
            if Wardrobe.HideTooltipPreview then
                -- Don't hide preview if it was clicked (keepPreviewOnClick flag)
                if not selfBtn.keepPreviewOnClick then
                    Wardrobe:HideTooltipPreview()
                end
            end
        end)

        btn:Hide()
        table.insert(parent.gridButtons, btn)
    end

    parent.gridFrame = gridFrame

    parent.pageFrame = DC:CreateCenteredPagerFrame(right, {
        point = "BOTTOM",
        relativeTo = right,
        relativePoint = "BOTTOM",
        xOffset = 0,
        yOffset = -45,
        width = 260,
        height = 25,
        pagerWidth = 260,
        pagerHeight = 24,
        buttonWidth = 24,
        buttonHeight = 24,
        buttonLayout = "adjacent",
        buttonGap = 5,
        prevText = false,
        nextText = false,
        pageText = "Page 1 / 1",
        frameStrata = "HIGH",
        frameLevel = gridContainer:GetFrameLevel() + 10,
        onPrev = function()
            if Wardrobe.currentPage > 1 then
                Wardrobe.currentPage = Wardrobe.currentPage - 1
                if Wardrobe.currentTab == "sets" then
                    Wardrobe:RefreshSetsGrid()
                elseif Wardrobe.currentTab == "outfits" then
                    Wardrobe:RefreshOutfitsGrid()
                elseif Wardrobe.currentTab == "community" then
                    if Wardrobe.RefreshCommunityGrid then
                        Wardrobe:RefreshCommunityGrid()
                    end
                else
                    Wardrobe:RefreshGrid()
                end
            end
        end,
        onNext = function()
            if Wardrobe.currentPage < Wardrobe.totalPages then
                Wardrobe.currentPage = Wardrobe.currentPage + 1
                if Wardrobe.currentTab == "sets" then
                    Wardrobe:RefreshSetsGrid()
                elseif Wardrobe.currentTab == "outfits" then
                    Wardrobe:RefreshOutfitsGrid()
                elseif Wardrobe.currentTab == "community" then
                    if Wardrobe.RefreshCommunityGrid then
                        Wardrobe:RefreshCommunityGrid()
                    end
                else
                    Wardrobe:RefreshGrid()
                end
            end
        end,
        configurePrevButton = function(button)
            button:SetNormalTexture(
                "Interface\\Buttons\\UI-SpellbookIcon-PrevPage-Up")
            button:SetPushedTexture(
                "Interface\\Buttons\\UI-SpellbookIcon-PrevPage-Down")
            button:SetDisabledTexture(
                "Interface\\Buttons\\UI-SpellbookIcon-PrevPage-Disabled")
        end,
        configureNextButton = function(button)
            button:SetNormalTexture(
                "Interface\\Buttons\\UI-SpellbookIcon-NextPage-Up")
            button:SetPushedTexture(
                "Interface\\Buttons\\UI-SpellbookIcon-NextPage-Down")
            button:SetDisabledTexture(
                "Interface\\Buttons\\UI-SpellbookIcon-NextPage-Disabled")
        end,
    })
    parent.pageText = parent.pageFrame.pageText
    parent.prevBtn = parent.pageFrame.prevBtn
    parent.nextBtn = parent.pageFrame.nextBtn

    self:CreateOutfitsGrid(parent, right)

    parent.rightPanel = right
end

function Wardrobe:CreateOutfitsGrid(root, rightPanel)
    local OUTFIT_COLS = 3
    local OUTFIT_ROWS = 2
    local OUTFIT_WIDTH = 180
    local OUTFIT_HEIGHT = 210
    local GAP_X = 12
    local GAP_Y = 12
    local OUTFIT_MAX_SCALE = 1.55

    local container = CreateFrame("Frame", nil, rightPanel)
    if container.SetClipsChildren then
        container:SetClipsChildren(true)
    end
    container:Hide()

    local function RefreshOutfitGridAnchors()
        container:ClearAllPoints()

        local topAnchor = root.tabButtons and root.tabButtons[1] or nil
        if topAnchor then
            container:SetPoint("TOPLEFT", topAnchor, "BOTTOMLEFT", 0, -8)
        else
            container:SetPoint("TOPLEFT", rightPanel, "TOPLEFT", 0, -34)
        end

        -- Reserve vertical room for the preview toggle without anchoring to it:
        -- the toggle is horizontally centered now, so anchoring BOTTOMRIGHT to
        -- it would drag the grid's right edge away from the panel edge.
        local bottomAnchor = root.previewModeFrame
        local reserve = 0
        if bottomAnchor and bottomAnchor.IsShown and bottomAnchor:IsShown() then
            local anchorTop = bottomAnchor.GetTop and bottomAnchor:GetTop()
            local panelBottom = rightPanel.GetBottom and rightPanel:GetBottom()
            if anchorTop and panelBottom then
                reserve = math.max(0, (anchorTop - panelBottom) + 8)
            end
        end
        container:SetPoint("BOTTOMRIGHT", rightPanel, "BOTTOMRIGHT", 0, reserve)
    end

    root.RefreshOutfitGridAnchors = RefreshOutfitGridAnchors
    RefreshOutfitGridAnchors()

    -- Store on the main frame (root) to match how the rest of the Wardrobe code accesses widgets.
    root.outfitGridContainer = container
    root.outfitButtons = {}

    -- Dedicated outfits pager (Outfits tab only).
    local pager = DC:CreateCenteredPagerFrame(container, {
        point = "BOTTOM",
        relativeTo = container,
        relativePoint = "BOTTOM",
        xOffset = 0,
        yOffset = 4,
        width = 200,
        height = 25,
        pagerWidth = 200,
        pagerHeight = 22,
        buttonTemplate = "UIPanelButtonTemplate",
        buttonWidth = 50,
        buttonHeight = 22,
        pagerEdgePadding = 0,
        pageText = "Page 1 / 1",
        onPrev = function()
            if Wardrobe.currentPage and Wardrobe.currentPage > 1 then
                Wardrobe.currentPage = Wardrobe.currentPage - 1
                Wardrobe:RefreshOutfitsGrid()
            end
        end,
        onNext = function()
            if Wardrobe.currentPage and Wardrobe.totalPages and Wardrobe.currentPage < Wardrobe.totalPages then
                Wardrobe.currentPage = Wardrobe.currentPage + 1
                Wardrobe:RefreshOutfitsGrid()
            end
        end,
    })
    pager:Hide()
    root.outfitsPageFrame = pager
    root.outfitsPrevBtn = pager.prevBtn
    root.outfitsNextBtn = pager.nextBtn
    root.outfitsPageText = pager.pageText

    local function LayoutOutfitButtons()
        local w = container:GetWidth()
        local h = container:GetHeight()
        if not w or w <= 1 then
            w = rightPanel:GetWidth()
        end
        if not h or h <= 1 then
            h = rightPanel:GetHeight()
        end
        if not w or w <= 1 then
            w = (OUTFIT_COLS * OUTFIT_WIDTH) + ((OUTFIT_COLS - 1) * GAP_X)
        end
        if not h or h <= 1 then
            h = (OUTFIT_ROWS * OUTFIT_HEIGHT) + ((OUTFIT_ROWS - 1) * GAP_Y) + 40
        end

        -- Reserve space for the dedicated outfits pager at the bottom.
        local pagerReserve = 32
        local sidePadding = 6
        local topPadding = 2
        local usableWidth = math.max(1, w - (sidePadding * 2))
        local usableHeight = math.max(1, h - pagerReserve - topPadding)

        local baseLayoutWidth = (OUTFIT_COLS * OUTFIT_WIDTH) + ((OUTFIT_COLS - 1) * GAP_X)
        local baseLayoutHeight = (OUTFIT_ROWS * OUTFIT_HEIGHT) + ((OUTFIT_ROWS - 1) * GAP_Y)

        local scaleW = usableWidth / baseLayoutWidth
        local scaleH = usableHeight / baseLayoutHeight
        local scale = math.min(OUTFIT_MAX_SCALE, scaleW, scaleH)

        local cardWidth = math.max(72, math.floor((OUTFIT_WIDTH * scale) + 0.5))
        local cardHeight = math.max(84, math.floor((OUTFIT_HEIGHT * scale) + 0.5))
        local gapX = math.max(2, math.floor((GAP_X * scale) + 0.5))
        local gapY = math.max(2, math.floor((GAP_Y * scale) + 0.5))

        local layoutWidth = (OUTFIT_COLS * cardWidth) + ((OUTFIT_COLS - 1) * gapX)
        local layoutHeight = (OUTFIT_ROWS * cardHeight) + ((OUTFIT_ROWS - 1) * gapY)

        local startX = sidePadding
        local startY = topPadding

        local inset = math.max(3, math.floor((8 * scale) + 0.5))
        local titleTop = math.max(3, math.floor((8 * scale) + 0.5))
        local titleHeight = math.max(12, math.floor((20 * scale) + 0.5))
        local modelTopOffset = titleTop + titleHeight + math.max(2, math.floor((2 * scale) + 0.5))
        local iconSize = math.max(64, math.floor((cardWidth * 0.38) + 0.5))

        for i, btn in ipairs(root.outfitButtons) do
            local row = math.floor((i - 1) / OUTFIT_COLS)
            local col = (i - 1) % OUTFIT_COLS

            btn:ClearAllPoints()
            btn:SetSize(cardWidth, cardHeight)
            btn:SetPoint("TOPLEFT", container, "TOPLEFT", startX + (col * (cardWidth + gapX)), -startY - (row * (cardHeight + gapY)))

            btn.name:ClearAllPoints()
            btn.name:SetPoint("TOPLEFT", inset, -titleTop)
            btn.name:SetPoint("TOPRIGHT", -inset, -titleTop)
            btn.name:SetHeight(titleHeight)

            btn.model:ClearAllPoints()
            btn.model:SetPoint("TOPLEFT", inset, -modelTopOffset)
            btn.model:SetPoint("BOTTOMRIGHT", -inset, inset)

            btn.icon:SetSize(iconSize, iconSize)
        end
    end

    root.LayoutOutfitButtons = LayoutOutfitButtons

    for i = 1, (OUTFIT_COLS * OUTFIT_ROWS) do
        local btn = CreateFrame("Button", nil, container)
        btn:SetSize(OUTFIT_WIDTH, OUTFIT_HEIGHT)

        local row = math.floor((i - 1) / OUTFIT_COLS)
        local col = (i - 1) % OUTFIT_COLS

        -- Layout is applied after creation (widths may be 0 right now)

        -- Background/Border
        btn.bg = btn:CreateTexture(nil, "BACKGROUND")
        btn.bg:SetAllPoints()
        btn.bg:SetTexture(0, 0, 0, 0.4)
        
        btn:SetBackdrop({
            edgeFile = "Interface\\DialogFrame\\UI-DialogBox-Border",
            tile = true, tileSize = 32, edgeSize = 16,
            insets = { left = 5, right = 5, top = 5, bottom = 5 }
        })

        -- Initial highlight (selection/hover)
        btn.highlight = btn:CreateTexture(nil, "HIGHLIGHT")
        btn.highlight:SetAllPoints()
        btn.highlight:SetTexture("Interface\\QuestFrame\\UI-QuestTitleHighlight")
        btn.highlight:SetBlendMode("ADD")
        btn.highlight:SetAlpha(0.3)

        -- Name Text (At Top)
        btn.name = btn:CreateFontString(nil, "OVERLAY", "GameFontNormalLarge")
        btn.name:SetPoint("TOPLEFT", 8, -8)
        btn.name:SetPoint("TOPRIGHT", -8, -8)
        btn.name:SetHeight(20)
        btn.name:SetJustifyH("CENTER")
        btn.name:SetText("Outfit Name")

        -- Model Preview (Middle/Filling)
        btn.model = CreateFrame("DressUpModel", nil, btn)
        btn.model:SetPoint("TOPLEFT", 8, -30)
        btn.model:SetPoint("BOTTOMRIGHT", -8, 8)
        btn.model:SetUnit("player")
        btn.model._dcPreviewSequence = Wardrobe.PREVIEW_IDLE_SEQUENCE or 0
        if type(Wardrobe.StabilizePreviewModel) == "function" then
            Wardrobe:StabilizePreviewModel(btn.model, btn.model._dcPreviewSequence)
        end
        btn.model:SetLight(1, 0, 0, 0, -1, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0)
        
        -- Fallback Icon (if model is heavy or disabled)
        btn.icon = btn:CreateTexture(nil, "ARTWORK")
        btn.icon:SetPoint("CENTER")
        btn.icon:SetSize(64, 64)
        btn.icon:SetTexture("Interface\\Icons\\INV_Chest_Cloth_17")
        btn.icon:Hide()

        -- Attach to root's outfitButtons array
        table.insert(root.outfitButtons, btn)
    end

    container:SetScript("OnShow", LayoutOutfitButtons)
    container:SetScript("OnSizeChanged", LayoutOutfitButtons)
    LayoutOutfitButtons()
end

-- ============================================================================
-- BOTTOM BAR
-- ============================================================================

function Wardrobe:CreateBottomBar(parent)
    local bottom = CreateFrame("Frame", nil, parent)
    bottom:SetPoint("BOTTOMLEFT", parent.leftPanel, "BOTTOMLEFT", 50, 0)
    bottom:SetSize(self.MODEL_WIDTH, 50)
    
    -- Preview mode slider (Grid vs Full 3D Model)
    local previewModeFrame = CreateFrame("Frame", nil, parent.rightPanel or bottom)
    previewModeFrame:SetSize(150, 20)
    previewModeFrame:ClearAllPoints()
    
    if parent.pageFrame then
        previewModeFrame:SetPoint("LEFT", parent.pageFrame, "RIGHT", 10, 0)
    elseif parent.rightPanel then
        -- Fallback if pageFrame isn't ready
        previewModeFrame:SetPoint("BOTTOMRIGHT", parent.rightPanel, "BOTTOMRIGHT", 0, -45)
    else
        previewModeFrame:SetPoint("BOTTOM", parent.rightPanel or bottom, "BOTTOM", 0, 5)
    end
    
    if parent.gridContainer then
        previewModeFrame:SetFrameLevel(parent.gridContainer:GetFrameLevel() + 10)
    end
    previewModeFrame:SetFrameStrata("HIGH")
    
    previewModeFrame.label = previewModeFrame:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    previewModeFrame.label:SetPoint("LEFT", previewModeFrame, "LEFT", 0, 0)
    previewModeFrame.label:SetText("Preview:")
    
    local slider = CreateFrame("Slider", nil, previewModeFrame)
    slider:SetSize(80, 12)
    slider:SetPoint("LEFT", previewModeFrame.label, "RIGHT", 8, 0)
    slider:SetOrientation("HORIZONTAL")
    slider:SetMinMaxValues(0, 1)
    slider:SetValueStep(1)
    slider:SetValue(Wardrobe.previewMode == "grid" and 0 or 1)
    
    slider.bg = slider:CreateTexture(nil, "BACKGROUND")
    slider.bg:SetAllPoints()
    slider.bg:SetTexture(0, 0, 0, 0.5)
    
    local thumb = slider:CreateTexture(nil, "OVERLAY")
    thumb:SetTexture("Interface\\Buttons\\UI-ScrollBar-Knob")
    thumb:SetSize(18, 18)
    slider:SetThumbTexture(thumb)
    
    slider.lowText = slider:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    slider.lowText:SetPoint("LEFT", slider, "LEFT", 0, 0)
    slider.lowText:SetText("Grid")
    slider.lowText:SetTextColor(0.7, 0.7, 0.7)
    
    slider.highText = slider:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    slider.highText:SetPoint("RIGHT", slider, "RIGHT", 0, 0)
    slider.highText:SetText("Full 3D")
    slider.highText:SetTextColor(0.7, 0.7, 0.7)
    
    slider:SetScript("OnValueChanged", function(self, value)
        if value == 0 then
            Wardrobe.previewMode = "grid"
            slider.lowText:SetTextColor(1, 0.82, 0)
            slider.highText:SetTextColor(0.7, 0.7, 0.7)
        else
            Wardrobe.previewMode = "full"
            slider.lowText:SetTextColor(0.7, 0.7, 0.7)
            slider.highText:SetTextColor(1, 0.82, 0)
        end
    end)
    
    slider:SetScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_TOP")
        GameTooltip:SetText("Item Preview Mode", 1, 0.82, 0)
        GameTooltip:AddLine(" ")
        GameTooltip:AddLine("Click on an item in the grid to preview it.", 1, 1, 1)
        GameTooltip:AddLine(" ")
        GameTooltip:AddLine("Grid: Zoomed camera on the equipment slot", 0.7, 1, 0.7)
        GameTooltip:AddLine("Full 3D: Full character view with item", 0.7, 1, 0.7)
        GameTooltip:Show()
    end)
    slider:SetScript("OnLeave", function() GameTooltip:Hide() end)
    
    parent.previewModeSlider = slider
    parent.previewModeFrame = previewModeFrame
    Wardrobe.previewMode = Wardrobe.previewMode or "full"

    -- Staged-changes bar. Picking an appearance stages it; this is where the
    -- player sees how many slots are waiting and commits or discards them.
    local pendingBar = CreateFrame("Frame", nil, bottom)
    pendingBar:SetPoint("BOTTOMLEFT", bottom, "BOTTOMLEFT", 0, 0)
    pendingBar:SetSize(Wardrobe.MODEL_WIDTH, 26)

    pendingBar.status = pendingBar:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    pendingBar.status:SetPoint("LEFT", pendingBar, "LEFT", 0, 0)
    pendingBar.status:SetText("")

    local applyBtn = CreateFrame("Button", nil, pendingBar, "UIPanelButtonTemplate")
    applyBtn:SetSize(64, 22)
    applyBtn:SetPoint("RIGHT", pendingBar, "RIGHT", 0, 0)
    applyBtn:SetText("Apply")
    applyBtn:SetScript("OnClick", function()
        Wardrobe:ApplyPendingChanges()
    end)
    applyBtn:SetScript("OnEnter", function(selfBtn)
        GameTooltip:SetOwner(selfBtn, "ANCHOR_TOP")
        GameTooltip:SetText("Apply Changes", 1, 0.82, 0)
        GameTooltip:AddLine("Commits every staged slot in one request.", 1, 1, 1)
        GameTooltip:AddLine("If any slot cannot be applied, nothing changes.", 0.7, 0.7, 0.7)
        GameTooltip:Show()
    end)
    applyBtn:SetScript("OnLeave", function() GameTooltip:Hide() end)
    pendingBar.applyBtn = applyBtn

    local revertBtn = CreateFrame("Button", nil, pendingBar, "UIPanelButtonTemplate")
    revertBtn:SetSize(64, 22)
    revertBtn:SetPoint("RIGHT", applyBtn, "LEFT", -4, 0)
    revertBtn:SetText("Discard")
    revertBtn:SetScript("OnClick", function()
        Wardrobe:DiscardPendingChanges()
    end)
    revertBtn:SetScript("OnEnter", function(selfBtn)
        GameTooltip:SetOwner(selfBtn, "ANCHOR_TOP")
        GameTooltip:SetText("Discard Changes", 1, 0.82, 0)
        GameTooltip:AddLine("Drops every staged slot and returns the preview", 1, 1, 1)
        GameTooltip:AddLine("to what you are currently wearing.", 1, 1, 1)
        GameTooltip:Show()
    end)
    revertBtn:SetScript("OnLeave", function() GameTooltip:Hide() end)
    pendingBar.revertBtn = revertBtn

    parent.pendingBar = pendingBar
    parent.bottomBar = bottom

    -- Nothing can be staged yet, and Wardrobe.frame is not assigned until after
    -- this builder returns, so UpdatePendingBar cannot reach the bar here. Set
    -- the resting state directly.
    applyBtn:Disable()
    revertBtn:Disable()
end

-- Reflect the staged set in the bottom bar. Buttons are disabled rather than
-- hidden so the bar does not jump around as slots are staged and discarded.
function Wardrobe:UpdatePendingBar()
    local bar = self.frame and self.frame.pendingBar
    if not bar then return end

    local count = self:CountPendingChanges()

    if count == 0 then
        bar.status:SetText("")
        bar.applyBtn:Disable()
        bar.revertBtn:Disable()
        return
    end

    bar.status:SetText(string.format("|cffFFCC00%d|r %s staged",
        count, count == 1 and "slot" or "slots"))
    bar.applyBtn:Enable()
    bar.revertBtn:Enable()
end

-- ============================================================================
-- TOOLTIP PREVIEW
-- ============================================================================

function Wardrobe:ShowTooltipPreview(itemId)
    if not itemId then return end
    
    -- Create the preview frame if it doesn't exist
    if not self.tooltipPreview then
        local parent = (self.isEmbedded and self.frame and self.frame.previewHost) or self.frame or UIParent
        local frame = CreateFrame("Frame", "DCWardrobeTooltipPreview", parent)
        frame:SetSize(200, 240)  -- Smaller preview
        frame:SetFrameStrata("TOOLTIP")

        frame:SetBackdrop({
            bgFile = "Interface\\Buttons\\WHITE8X8",
            edgeFile = "Interface\\DialogFrame\\UI-DialogBox-Border",
            tile = true, tileSize = 32, edgeSize = 32,
            insets = { left = 11, right = 12, top = 12, bottom = 11 }
        })
        frame:SetBackdropColor(0, 0, 0, 0)

        ApplyLeaderboardsStyle(frame)

        -- Preview model
        local model = CreateFrame("DressUpModel", nil, frame)
        model:SetPoint("TOPLEFT", 12, -12)
        model:SetPoint("BOTTOMRIGHT", -12, 12)
        model:SetUnit("player")
        model._dcPreviewSequence = Wardrobe.PREVIEW_IDLE_SEQUENCE or 0
        if type(Wardrobe.StabilizePreviewModel) == "function" then
            Wardrobe:StabilizePreviewModel(model, model._dcPreviewSequence)
        end
        model:SetLight(1, 0, 0, 0, -1, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0)
        
        frame.model = model
        
        self.tooltipPreview = frame
    end
    
    local frame = self.tooltipPreview
    frame:Show()
    
    -- Position the preview just right of the items grid, with the bottom edges
    -- aligned to the grid's bottom border.
    frame:ClearAllPoints()
    local gridContainer = self.frame and self.frame.gridContainer
    if gridContainer then
        frame:SetParent(self.frame)
        frame:SetPoint("BOTTOMLEFT", gridContainer, "BOTTOMRIGHT", 8, 0)
    elseif self.isEmbedded and self.frame and self.frame.previewHost then
        frame:SetParent(self.frame.previewHost)
        frame:SetPoint("BOTTOMRIGHT", self.frame.previewHost, "BOTTOMRIGHT", -5, 10)
    else
        frame:SetParent(self.frame or UIParent)
        if self.frame and self.frame.pageFrame then
            frame:SetPoint("BOTTOMLEFT", self.frame.pageFrame, "BOTTOMRIGHT", 10, -6)
        else
            frame:SetPoint("BOTTOMRIGHT", self.frame, "BOTTOMRIGHT", -10, 70)
        end
    end
    
    -- Show item on model
    frame.model:Show()
    frame.model:SetUnit("player")
    frame.model:Undress()
    if type(self.StabilizePreviewModel) == "function" then
        self:StabilizePreviewModel(frame.model, frame.model._dcPreviewSequence)
    end
    
    -- Try on item with error protection
    pcall(function()
        local link = "item:" .. tostring(itemId) .. ":0:0:0:0:0:0:0"
        frame.model:TryOn(link)
    end)
    if type(self.StabilizePreviewModel) == "function" then
        self:StabilizePreviewModel(frame.model, frame.model._dcPreviewSequence)
    end
    
    -- Apply camera based on preview mode
    if self.previewMode == "grid" then
        -- Grid mode: Zoomed view of slot area using CameraDB
        local selectedSlot = self.selectedSlot
        if selectedSlot and selectedSlot.label and type(self.GetCameraPosition) == "function" and type(self.ApplyCameraPosition) == "function" then
            local cameraPos = self:GetCameraPosition(selectedSlot.label)
            if cameraPos then
                self:ApplyCameraPosition(frame.model, cameraPos)
            else
                -- Fallback: zoomed in close-up
                if frame.model.SetPosition then
                    frame.model:SetPosition(0.5, 0, 0)
                end
                frame.model:SetFacing(0)
            end
        else
            -- Fallback to close-up view if no slot selected
            if frame.model.SetPosition then
                frame.model:SetPosition(0.5, 0, 0)
            end
            frame.model:SetFacing(0)
        end
    else
        -- Full 3D mode: Show complete character from distance
        if frame.model.SetPosition then
            frame.model:SetPosition(1.5, 0, 0)
        end
        frame.model:SetFacing(0)
    end
end

function Wardrobe:HideTooltipPreview()
    if self.tooltipPreview then
        self.tooltipPreview:Hide()
    end
end
-- ============================================================================
-- SLOT CONTEXT MENU
-- ============================================================================

function Wardrobe:ShowSlotContextMenu(slotDef)
    if not slotDef then return end
    
    local invSlotId = GetInventorySlotInfo(slotDef.key)
    if not invSlotId then return end
    
    local itemId = GetInventoryItemID("player", invSlotId)
    local eqSlot = invSlotId - 1
    local state = DC.transmogState or {}
    -- 0 is a hidden slot: that can be reset as well.
    local hasTransmog = state[tostring(eqSlot)] ~= nil
    
    local menu = {
        { text = slotDef.label, isTitle = true, notCheckable = true },
    }

    -- The server hides a slot only while an item is worn in it.
    local _, occupied = Wardrobe:GetSlotOccupancy(slotDef.key)
    if occupied and Wardrobe:CanHideSlot(eqSlot) and not Wardrobe:IsSlotHidden(eqSlot) then
        table.insert(menu, {
            text = "Hide This Slot",
            notCheckable = true,
            func = function()
                Wardrobe:StageHide(eqSlot)
            end,
        })
    end

    if hasTransmog then
        table.insert(menu, {
            text = "Reset Appearance",
            notCheckable = true,
            func = function()
                -- Stage the removal so it commits with everything else the
                -- player has staged. This used to call
                -- DC.Protocol:RequestTransmogSlotReset, which is not defined
                -- anywhere; guarded by an existence check, the menu entry
                -- silently did nothing.
                Wardrobe:StageClear(eqSlot)
            end,
        })
    end

    if Wardrobe:IsSlotStaged(eqSlot) then
        table.insert(menu, {
            text = "Unstage This Slot",
            notCheckable = true,
            func = function()
                Wardrobe:UnstageSlot(eqSlot)
            end,
        })
    end
    
    -- Cosmetic weapon enchant glow. Weapon slots only; the server rejects anything else.
    if eqSlot == 15 or eqSlot == 16 or eqSlot == 17 then
        local options = DC.enchantVisualOptions
        local current = (DC.enchantVisualState or {})[tostring(eqSlot)]

        if DC.enchantVisualEnabled ~= false and type(options) == "table" and #options > 0 then
            local submenu = {}

            table.insert(submenu, {
                text = "None",
                checked = not current or current == 0,
                func = function()
                    if DC.SetEnchantVisual then
                        DC:SetEnchantVisual(eqSlot, 0)
                    end
                end,
            })

            for _, option in ipairs(options) do
                table.insert(submenu, {
                    text = (option.name ~= "" and option.name) or ("Enchant " .. option.id),
                    checked = current == option.id,
                    func = function()
                        if DC.SetEnchantVisual then
                            DC:SetEnchantVisual(eqSlot, option.id)
                        end
                    end,
                })
            end

            table.insert(menu, {
                text = "Enchant Glow",
                notCheckable = true,
                hasArrow = true,
                menuList = submenu,
            })
        end
    end

    if itemId then
        table.insert(menu, {
            text = "Link Item",
            notCheckable = true,
            func = function()
                local _, itemLink = GetItemInfo(itemId)
                if itemLink then
                    if ChatEdit_GetActiveWindow and ChatEdit_GetActiveWindow() then
                        ChatEdit_InsertLink(itemLink)
                    else
                        DEFAULT_CHAT_FRAME.editBox:Show()
                        ChatEdit_InsertLink(itemLink)
                    end
                end
            end,
        })
    end
    
    table.insert(menu, {
        text = "Reset Camera",
        notCheckable = true,
        func = function()
            if self.frame and self.frame.model then
                self:ResetCameraPosition(self.frame.model)
            end
        end,
    })
    
    table.insert(menu, { text = "Cancel", notCheckable = true })
    
    -- Reuse one dropdown host frame; creating one per click leaks frames.
    self._slotContextMenuDropdown = self._slotContextMenuDropdown or
        CreateFrame("Frame", "DCWardrobeSlotContextMenu", UIParent, "UIDropDownMenuTemplate")
    EasyMenu(menu, self._slotContextMenuDropdown, "cursor", 0, 0, "MENU")
end