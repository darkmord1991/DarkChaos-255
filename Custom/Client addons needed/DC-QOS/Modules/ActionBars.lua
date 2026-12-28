-- ============================================================
-- DC-QoS: Action Bars Module
-- ============================================================

local addon = DCQOS

local ActionBars = {
    displayName = "Action Bars",
    settingKey = "actionBars",
    icon = "Interface\\Icons\\Ability_Warrior_BattleShout",
}

local function GetSetting()
    return addon.settings.actionBars or {}
end

local function SetBarFrameSize(frame, columns, rows, size, spacing)
    if not frame then return end
    local width = columns * size + (columns - 1) * spacing
    local height = rows * size + (rows - 1) * spacing
    frame:SetSize(width, height)
end

local ApplyActionBars

local function QueueLayoutRefresh(delay)
    if ActionBars._layoutRefreshQueued then return end
    ActionBars._layoutRefreshQueued = true
    addon:DelayedCall(delay or 0.05, function()
        ActionBars._layoutRefreshQueued = nil
        local s = GetSetting()
        if s.enabled and type(ApplyActionBars) == "function" then
            ApplyActionBars()
        end
    end)
end

local function HookAnchorFrameSetPoint(frame)
    if not frame or frame._dcqosActionBarsPointHooked or not frame.SetPoint then
        return
    end
    frame._dcqosActionBarsPointHooked = true
    hooksecurefunc(frame, "SetPoint", function()
        -- The layout pass ends in the stock UIParent_ManageFramePositions, which anchors these frames again. A pass
        -- that answers its own anchoring queues the next one, 20 times a second for as long as the game runs.
        if ActionBars._applyingAt ~= GetTime() then
            QueueLayoutRefresh(0.05)
        end
    end)
end

-- True when `frame` hangs by exactly one anchor that is already the one given:
-- setting it again would only cost a layout pass.
local function HasOnlyAnchor(frame, point, relativeTo, relativePoint, x, y)
    if type(frame.GetNumPoints) ~= "function" or frame:GetNumPoints() ~= 1 then
        return false
    end

    local p, rel, relPoint, px, py = frame:GetPoint(1)
    return p == point and rel == relativeTo and relPoint == relativePoint
        and math.abs((px or 0) - (x or 0)) < 0.01 and math.abs((py or 0) - (y or 0)) < 0.01
end

-- GetScale reports the client's 32-bit float, hence the tolerance.
local function SetScaleIfChanged(frame, scale)
    if math.abs((frame:GetScale() or 0) - scale) > 0.0001 then
        frame:SetScale(scale)
    end
end

local function IsBarActive(bar)
    if not bar or not bar.IsShown or not bar:IsShown() then
        return false
    end
    if bar.GetAlpha and bar:GetAlpha() <= 0.05 then
        return false
    end
    if bar.IsVisible and not bar:IsVisible() then
        return false
    end
    return true
end

local function IsVehicleOverrideActive()
    if type(UnitHasVehicleUI) == "function" and UnitHasVehicleUI("player") then
        return true
    end
    if type(UnitInVehicle) == "function" and UnitInVehicle("player") then
        return true
    end
    return IsBarActive(_G.PossessBarFrame)
end

local function HideCustomBarFrames()
    if not ActionBars.customFrames then
        return
    end

    for _, key in ipairs({"main", "bottomLeft", "bottomRight", "right1", "right2"}) do
        local frame = ActionBars.customFrames[key]
        if frame then
            frame:Hide()
        end
    end
end

local function AnchorBarAbove(bar, stack, yOffset, leftAlign)
    if not bar or not stack then
        return false
    end
    local point, relativePoint = "BOTTOM", "TOP"
    if leftAlign then
        point, relativePoint = "BOTTOMLEFT", "TOPLEFT"
    end
    if not HasOnlyAnchor(bar, point, stack, relativePoint, 0, yOffset) then
        bar:ClearAllPoints()
        bar:SetPoint(point, stack, relativePoint, 0, yOffset)
    end
    return IsBarActive(bar)
end

local function ReanchorAuxiliaryBars(anchorFrame, gap)
    if not anchorFrame then return end

    local baseSpacing = math.max(10, gap or 0)
    local stack = anchorFrame
    local seen = {}

    local bars = {
        _G.PossessBarFrame,
        -- Keep stance/presence/pet bars on Blizzard's default overlay anchor.
        -- Reanchoring these frames moves warrior stances, DK presences, and
        -- the hunter/warlock pet bar away from their expected blizzlike position.
    }

    for _, bar in ipairs(bars) do
        if bar and not seen[bar] and AnchorBarAbove(bar, stack, baseSpacing, false) then
            seen[bar] = true
            stack = bar
        end
    end
end

local function ApplyButtonLayout(prefix, parent, anchorPoint, relPoint, startX, startY, size, spacing, columns, rows)
    local index = 1
    for r = 1, rows do
        for c = 1, columns do
            local btn = _G[prefix .. index]
            if btn then
                btn:SetParent(parent)
                btn:ClearAllPoints()
                btn:SetSize(size, size)
                local x = startX + (c - 1) * (size + spacing)
                local y = startY - (r - 1) * (size + spacing)
                btn:SetPoint(anchorPoint, parent, relPoint, x, y)
                btn:Show()
            end
            index = index + 1
        end
    end
end

local function HideMainMenuArt()
    if MainMenuBarArtFrame then MainMenuBarArtFrame:Hide() end
    if MainMenuBarLeftEndCap then MainMenuBarLeftEndCap:Hide() end
    if MainMenuBarRightEndCap then MainMenuBarRightEndCap:Hide() end
    if MainMenuBarLeftEndCap and MainMenuBarRightEndCap then
        MainMenuBarLeftEndCap:Hide()
        MainMenuBarRightEndCap:Hide()
    end
end

local function CaptureBlizzardFormBarAnchors()
    if ActionBars._blizzardFormBarAnchors then
        return
    end

    local anchors = {}
    for _, frameName in ipairs({"StanceBarFrame", "ShapeshiftBarFrame", "PetActionBarFrame"}) do
        local frame = _G[frameName]
        if frame and frame.GetPoint then
            local point, relativeTo, relativePoint, xOfs, yOfs = frame:GetPoint(1)
            if point and relativePoint then
                anchors[frameName] = {
                    point = point,
                    relativeTo = relativeTo,
                    relativePoint = relativePoint,
                    xOfs = xOfs or 0,
                    yOfs = yOfs or 0,
                }
            end
        end
    end

    if next(anchors) then
        ActionBars._blizzardFormBarAnchors = anchors
    end
end

local function RestoreBlizzardFormBarAnchors()
    local anchors = ActionBars._blizzardFormBarAnchors
    if not anchors then
        return
    end

    for frameName, anchor in pairs(anchors) do
        local frame = _G[frameName]
        if frame and frame.ClearAllPoints and frame.SetPoint
            and not HasOnlyAnchor(frame, anchor.point, anchor.relativeTo,
                anchor.relativePoint, anchor.xOfs, anchor.yOfs) then
            frame:ClearAllPoints()
            frame:SetPoint(anchor.point, anchor.relativeTo, anchor.relativePoint, anchor.xOfs, anchor.yOfs)
        end
    end

    if type(StanceBar_Update) == "function" then
        StanceBar_Update()
    end
    if type(ShapeshiftBar_Update) == "function" then
        ShapeshiftBar_Update()
    end
    if type(PetActionBar_Update) == "function" then
        PetActionBar_Update()
    end
end

-- The DC option can hide an extra bar; which ones exist at all is the player's choice in the Blizzard options.
local function ApplyExtraBar(bar, dcOption, blizzardOption)
    if not bar then return end
    if dcOption == false then
        bar:Hide()
    elseif blizzardOption then
        bar:Show()
    end
end

local function ApplyBlizzardMode()
    local s = GetSetting()
    if not s.enabled then return end

    -- SetScale only where it differs: re-setting the same scale on 61 frames
    -- still dirtied all of them on every relayout.
    local scale = s.scale or 1
    SetScaleIfChanged(MainMenuBar, scale)

    local buttons = {
        "ActionButton",
        "MultiBarBottomLeftButton",
        "MultiBarBottomRightButton",
        "MultiBarRightButton",
        "MultiBarLeftButton",
    }

    for _, prefix in ipairs(buttons) do
        for i = 1, 12 do
            local btn = _G[prefix .. i]
            if btn then
                SetScaleIfChanged(btn, scale)
            end
        end
    end

    -- Vehicle and possess bars already manage the bottom action bar state.
    -- Forcing the regular bars visible here recreates duplicate menus.
    if IsVehicleOverrideActive() then
        RestoreBlizzardFormBarAnchors()
        return
    end

    if s.showMainBar == false then MainMenuBar:Hide() else MainMenuBar:Show() end
    ApplyExtraBar(MultiBarBottomLeft, s.showBottomLeft, SHOW_MULTI_ACTIONBAR_1)
    ApplyExtraBar(MultiBarBottomRight, s.showBottomRight, SHOW_MULTI_ACTIONBAR_2)
    ApplyExtraBar(MultiBarRight, s.showRightBar1, SHOW_MULTI_ACTIONBAR_3)
    ApplyExtraBar(MultiBarLeft, s.showRightBar2, SHOW_MULTI_ACTIONBAR_3 and SHOW_MULTI_ACTIONBAR_4)

    local auxAnchor = MainMenuBar
    if s.showMainBar == false then
        if s.showBottomLeft ~= false and MultiBarBottomLeft then
            auxAnchor = MultiBarBottomLeft
        elseif s.showBottomRight ~= false and MultiBarBottomRight then
            auxAnchor = MultiBarBottomRight
        end
    end

    local btn = _G.ActionButton1
    local baseHeight = btn and btn:GetHeight() or 36
    local scaledHeight = baseHeight * scale
    local gap = math.floor(math.max(6, 6 + (scaledHeight - baseHeight)))
    ReanchorAuxiliaryBars(auxAnchor, gap)
    RestoreBlizzardFormBarAnchors()
end

local function ApplyCustomMode()
    local s = GetSetting()
    if not s.enabled then return end

    local size = s.buttonSize or 32
    local spacing = s.spacing or 4

    if not ActionBars.customFrames then
        ActionBars.customFrames = {}
    end

    -- Keep Blizzard-owned vehicle UI unobstructed in custom mode.
    if IsVehicleOverrideActive() then
        HideCustomBarFrames()
        return
    end

    local anchor = s.customAnchor or { point = "BOTTOM", relPoint = "BOTTOM", x = 0, y = 40 }

    if not ActionBars.customFrames.main then
        ActionBars.customFrames.main = CreateFrame("Frame", "DCQOS_CustomBar_Main", UIParent)
    end
    local main = ActionBars.customFrames.main
    main:ClearAllPoints()
    main:SetPoint(anchor.point, UIParent, anchor.relPoint, anchor.x, anchor.y)
    SetBarFrameSize(main, 12, 1, size, spacing)

    HideMainMenuArt()

    if s.showMainBar ~= false then
        ApplyButtonLayout("ActionButton", main, "BOTTOMLEFT", "BOTTOMLEFT", 0, 0, size, spacing, 12, 1)
        main:Show()
    else
        main:Hide()
    end

    if not ActionBars.customFrames.bottomLeft then
        ActionBars.customFrames.bottomLeft = CreateFrame("Frame", "DCQOS_CustomBar_BottomLeft", UIParent)
    end
    local bottomLeft = ActionBars.customFrames.bottomLeft
    bottomLeft:ClearAllPoints()
    bottomLeft:SetPoint("TOPLEFT", main, "BOTTOMLEFT", 0, -spacing)
    SetBarFrameSize(bottomLeft, 12, 1, size, spacing)

    if s.showBottomLeft ~= false then
        ApplyButtonLayout("MultiBarBottomLeftButton", bottomLeft, "BOTTOMLEFT", "BOTTOMLEFT", 0, 0, size, spacing, 12, 1)
        bottomLeft:Show()
    else
        bottomLeft:Hide()
    end

    if not ActionBars.customFrames.bottomRight then
        ActionBars.customFrames.bottomRight = CreateFrame("Frame", "DCQOS_CustomBar_BottomRight", UIParent)
    end
    local bottomRight = ActionBars.customFrames.bottomRight
    bottomRight:ClearAllPoints()
    bottomRight:SetPoint("TOPLEFT", bottomLeft, "BOTTOMLEFT", 0, -spacing)
    SetBarFrameSize(bottomRight, 12, 1, size, spacing)

    if s.showBottomRight ~= false then
        ApplyButtonLayout("MultiBarBottomRightButton", bottomRight, "BOTTOMLEFT", "BOTTOMLEFT", 0, 0, size, spacing, 12, 1)
        bottomRight:Show()
    else
        bottomRight:Hide()
    end

    if not ActionBars.customFrames.right1 then
        ActionBars.customFrames.right1 = CreateFrame("Frame", "DCQOS_CustomBar_Right1", UIParent)
    end
    local right1 = ActionBars.customFrames.right1
    right1:ClearAllPoints()
    right1:SetPoint("RIGHT", UIParent, "RIGHT", -10, 0)
    SetBarFrameSize(right1, 1, 12, size, spacing)

    if s.showRightBar1 ~= false then
        ApplyButtonLayout("MultiBarRightButton", right1, "TOPLEFT", "TOPLEFT", 0, 0, size, spacing, 1, 12)
        right1:Show()
    else
        right1:Hide()
    end

    if not ActionBars.customFrames.right2 then
        ActionBars.customFrames.right2 = CreateFrame("Frame", "DCQOS_CustomBar_Right2", UIParent)
    end
    local right2 = ActionBars.customFrames.right2
    right2:ClearAllPoints()
    right2:SetPoint("RIGHT", right1, "LEFT", -(size + spacing), 0)
    SetBarFrameSize(right2, 1, 12, size, spacing)

    if s.showRightBar2 ~= false then
        ApplyButtonLayout("MultiBarLeftButton", right2, "TOPLEFT", "TOPLEFT", 0, 0, size, spacing, 1, 12)
        right2:Show()
    else
        right2:Hide()
    end

    local auxAnchor = main
    if s.showMainBar == false then
        if s.showBottomLeft ~= false then
            auxAnchor = bottomLeft
        elseif s.showBottomRight ~= false then
            auxAnchor = bottomRight
        end
    end

    local gap = math.max(8, spacing + math.floor(size * 0.2))
    ReanchorAuxiliaryBars(auxAnchor, gap)
end

ApplyActionBars = function()
    local s = GetSetting()
    if not s.enabled then return end
    -- What the ACTIONBAR_UPDATE_* filter in OnEnable compares against.
    ActionBars._lastOverrideActive = IsVehicleOverrideActive()
    -- The bars are protected: the client refuses every change in combat. PLAYER_REGEN_ENABLED makes up for it.
    if InCombatLockdown() then
        ActionBars._layoutPending = true
        return
    end
    ActionBars._layoutPending = nil
    -- The frame's time, not a plain flag: one an error left behind is out of date a frame later.
    ActionBars._applyingAt = GetTime()
    if s.mode == "custom" then
        ApplyCustomMode()
    else
        ApplyBlizzardMode()
    end
    ActionBars._applyingAt = nil
end

-- The (full-screen) world map otherwise renders on top of / behind the custom bars inconsistently. Push the
-- DCQOS bar holders AND the re-parented Blizzard buttons to BACKGROUND while the map is open, restore on close.
local WORLDMAP_BAR_PREFIXES = {
    "MultiBarBottomLeftButton", "MultiBarBottomRightButton", "MultiBarRightButton", "MultiBarLeftButton",
}
local function SetBarsBehindMap(behind)
    local function apply(f)
        if type(f) ~= "table" or type(f.SetFrameStrata) ~= "function" then return end
        -- Refused in combat; repeated on PLAYER_REGEN_ENABLED
        if InCombatLockdown() and f:IsProtected() then
            ActionBars._strataPending = true
            return
        end
        if behind then
            if not f.dcqosSavedStrata then f.dcqosSavedStrata = f:GetFrameStrata() end
            f:SetFrameStrata("BACKGROUND")
        elseif f.dcqosSavedStrata then
            f:SetFrameStrata(f.dcqosSavedStrata)
            f.dcqosSavedStrata = nil
        end
    end
    if ActionBars.customFrames then
        for _, f in pairs(ActionBars.customFrames) do apply(f) end
    end
    for _, prefix in ipairs(WORLDMAP_BAR_PREFIXES) do
        for i = 1, 12 do apply(getglobal(prefix .. i)) end
    end
end

local function InstallWorldMapStrataHook()
    if ActionBars.worldMapStrataHooked or not WorldMapFrame or type(WorldMapFrame.HookScript) ~= "function" then
        return
    end
    ActionBars.worldMapStrataHooked = true
    WorldMapFrame:HookScript("OnShow", function() SetBarsBehindMap(true) end)
    WorldMapFrame:HookScript("OnHide", function() SetBarsBehindMap(false) end)
end

function ActionBars.OnInitialize()
    addon:Debug("ActionBars module initializing")
end

function ActionBars.OnEnable()
    addon:Debug("ActionBars module enabling")
    CaptureBlizzardFormBarAnchors()
    ApplyActionBars()
    addon.PetBar.SetEnabled(GetSetting().petBar ~= false)

    if not ActionBars.anchorPointHooksInstalled then
        ActionBars.anchorPointHooksInstalled = true
        HookAnchorFrameSetPoint(_G.MainMenuBar)
        HookAnchorFrameSetPoint(_G.MultiBarBottomLeft)
        HookAnchorFrameSetPoint(_G.MultiBarBottomRight)
    end

    InstallWorldMapStrataHook()

    if not ActionBars.eventFrame then
        ActionBars.eventFrame = CreateFrame("Frame")
    end

    local ev = ActionBars.eventFrame
    ev:UnregisterAllEvents()
    ev:RegisterEvent("PLAYER_ENTERING_WORLD")
    ev:RegisterEvent("UNIT_ENTERED_VEHICLE")
    ev:RegisterEvent("UNIT_EXITED_VEHICLE")
    ev:RegisterEvent("UPDATE_SHAPESHIFT_FORM")
    ev:RegisterEvent("UPDATE_SHAPESHIFT_FORMS")
    ev:RegisterEvent("UPDATE_BONUS_ACTIONBAR")
    ev:RegisterEvent("UNIT_PET")
    ev:RegisterEvent("PET_BAR_UPDATE")
    ev:RegisterEvent("PET_BAR_UPDATE_USABLE")
    ev:RegisterEvent("ACTIONBAR_UPDATE_STATE")
    ev:RegisterEvent("ACTIONBAR_UPDATE_USABLE")
    ev:RegisterEvent("PLAYER_REGEN_ENABLED")
    ev:SetScript("OnEvent", function(_, event, unit)
        if event == "PLAYER_REGEN_ENABLED" then
            if ActionBars._strataPending then
                ActionBars._strataPending = nil
                SetBarsBehindMap(WorldMapFrame and WorldMapFrame:IsShown())
            end
            if ActionBars._layoutPending then
                ApplyActionBars()
            end
            return
        end
        if unit and unit ~= "player" then return end
        -- These two fire constantly in combat (every cast, cooldown and
        -- resource tick) and carry no layout information, so they only queue
        -- a relayout when the one thing the layout reads from that moment
        -- changed: the vehicle/possess override. Every other event queues one.
        if (event == "ACTIONBAR_UPDATE_STATE" or event == "ACTIONBAR_UPDATE_USABLE")
            and IsVehicleOverrideActive() == ActionBars._lastOverrideActive then
            return
        end
        QueueLayoutRefresh(0.2)
    end)

    -- FrameMover applies saved bar positions about 1s after load.
    QueueLayoutRefresh(1.25)
    addon:DelayedCall(2.0, function()
        QueueLayoutRefresh(0.01)
    end)
end

function ActionBars.OnDisable()
    addon:Debug("ActionBars module disabling")
    if ActionBars.eventFrame then
        ActionBars.eventFrame:UnregisterAllEvents()
        ActionBars.eventFrame:SetScript("OnEvent", nil)
    end
    addon.PetBar.SetEnabled(false)
end

function ActionBars.CreateSettings(parent)
    local settings = addon.settings.actionBars

    local title = parent:CreateFontString(nil, "ARTWORK", "GameFontNormalLarge")
    title:SetPoint("TOPLEFT", 16, -16)
    title:SetText("Action Bars")

    local desc = parent:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    desc:SetPoint("TOPLEFT", title, "BOTTOMLEFT", 0, -8)
    desc:SetText("Configure action bar layout and styling. Changes may require /reload.")
    desc:SetPoint("RIGHT", parent, "RIGHT", -16, 0)
    desc:SetJustifyH("LEFT")

    local yOffset = -70

    local enabledCb = addon:CreateCheckbox(parent)
    enabledCb:SetPoint("TOPLEFT", 16, yOffset)
    enabledCb.Text:SetText("Enable Action Bars module")
    enabledCb:SetChecked(settings.enabled)
    enabledCb:SetScript("OnClick", function(self)
        addon:SetSetting("actionBars.enabled", self:GetChecked())
        addon:PromptReloadUI()
    end)
    yOffset = yOffset - 30

    local modeLabel = parent:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    modeLabel:SetPoint("TOPLEFT", 16, yOffset)
    modeLabel:SetText("Mode: Blizzard or Custom")
    yOffset = yOffset - 22

    local modeInput = CreateFrame("EditBox", nil, parent, "InputBoxTemplate")
    modeInput:SetPoint("TOPLEFT", 16, yOffset)
    modeInput:SetSize(140, 20)
    modeInput:SetAutoFocus(false)
    modeInput:SetText(settings.mode or "blizzard")
    modeInput:SetScript("OnEnterPressed", function(self)
        addon:SetSetting("actionBars.mode", self:GetText())
        self:ClearFocus()
        addon:PromptReloadUI()
    end)
    yOffset = yOffset - 30

    local sizeSlider = addon:CreateSlider(parent)
    sizeSlider:SetPoint("TOPLEFT", 16, yOffset)
    sizeSlider:SetWidth(200)
    sizeSlider:SetMinMaxValues(20, 48)
    sizeSlider:SetValueStep(1)
    sizeSlider.Text:SetText("Button Size")
    sizeSlider.Low:SetText("20")
    sizeSlider.High:SetText("48")
    sizeSlider:SetValue(settings.buttonSize or 32)
    sizeSlider:SetScript("OnValueChanged", function(self, value)
        addon:SetSetting("actionBars.buttonSize", math.floor(value + 0.5))
    end)
    yOffset = yOffset - 50

    local spacingSlider = addon:CreateSlider(parent)
    spacingSlider:SetPoint("TOPLEFT", 16, yOffset)
    spacingSlider:SetWidth(200)
    spacingSlider:SetMinMaxValues(0, 12)
    spacingSlider:SetValueStep(1)
    spacingSlider.Text:SetText("Spacing")
    spacingSlider.Low:SetText("0")
    spacingSlider.High:SetText("12")
    spacingSlider:SetValue(settings.spacing or 4)
    spacingSlider:SetScript("OnValueChanged", function(self, value)
        addon:SetSetting("actionBars.spacing", math.floor(value + 0.5))
    end)
    yOffset = yOffset - 50

    local scaleSlider = addon:CreateSlider(parent)
    scaleSlider:SetPoint("TOPLEFT", 16, yOffset)
    scaleSlider:SetWidth(200)
    scaleSlider:SetMinMaxValues(0.7, 1.5)
    scaleSlider:SetValueStep(0.05)
    scaleSlider.Text:SetText("Bar Scale")
    scaleSlider.Low:SetText("0.7")
    scaleSlider.High:SetText("1.5")
    scaleSlider:SetValue(settings.scale or 1.0)
    scaleSlider:SetScript("OnValueChanged", function(self, value)
        addon:SetSetting("actionBars.scale", value)
    end)
    yOffset = yOffset - 50

    local showMain = addon:CreateCheckbox(parent)
    showMain:SetPoint("TOPLEFT", 16, yOffset)
    showMain.Text:SetText("Show Main Bar")
    showMain:SetChecked(settings.showMainBar ~= false)
    showMain:SetScript("OnClick", function(self)
        addon:SetSetting("actionBars.showMainBar", self:GetChecked())
    end)
    yOffset = yOffset - 22

    local showBL = addon:CreateCheckbox(parent)
    showBL:SetPoint("TOPLEFT", 16, yOffset)
    showBL.Text:SetText("Show Bottom Left Bar")
    showBL:SetChecked(settings.showBottomLeft ~= false)
    showBL:SetScript("OnClick", function(self)
        addon:SetSetting("actionBars.showBottomLeft", self:GetChecked())
    end)
    yOffset = yOffset - 22

    local showBR = addon:CreateCheckbox(parent)
    showBR:SetPoint("TOPLEFT", 16, yOffset)
    showBR.Text:SetText("Show Bottom Right Bar")
    showBR:SetChecked(settings.showBottomRight ~= false)
    showBR:SetScript("OnClick", function(self)
        addon:SetSetting("actionBars.showBottomRight", self:GetChecked())
    end)
    yOffset = yOffset - 22

    local showR1 = addon:CreateCheckbox(parent)
    showR1:SetPoint("TOPLEFT", 16, yOffset)
    showR1.Text:SetText("Show Right Bar 1")
    showR1:SetChecked(settings.showRightBar1 ~= false)
    showR1:SetScript("OnClick", function(self)
        addon:SetSetting("actionBars.showRightBar1", self:GetChecked())
    end)
    yOffset = yOffset - 22

    local showR2 = addon:CreateCheckbox(parent)
    showR2:SetPoint("TOPLEFT", 16, yOffset)
    showR2.Text:SetText("Show Right Bar 2")
    showR2:SetChecked(settings.showRightBar2 ~= false)
    showR2:SetScript("OnClick", function(self)
        addon:SetSetting("actionBars.showRightBar2", self:GetChecked())
    end)
    yOffset = yOffset - 22

    local petBar = addon:CreateCheckbox(parent)
    petBar:SetPoint("TOPLEFT", 16, yOffset)
    petBar.Text:SetText("Show six more pet spells beside the pet bar")
    petBar:SetChecked(settings.petBar ~= false)
    petBar:SetScript("OnClick", function(self)
        addon:SetSetting("actionBars.petBar", self:GetChecked())
        addon.PetBar.SetEnabled(self:GetChecked())
    end)
    yOffset = yOffset - 22

    local petBarSort = addon:CreateCheckbox(parent)
    petBarSort:SetPoint("TOPLEFT", 16, yOffset)
    petBarSort.Text:SetText("Sort the pet's spells (attacks, threat, protection, movement)")
    petBarSort:SetChecked(settings.petBarSort ~= false)
    petBarSort:SetScript("OnClick", function(self)
        addon:SetSetting("actionBars.petBarSort", self:GetChecked())
        addon.PetBar.Sort()
    end)
end

addon:RegisterModule("ActionBars", ActionBars)
