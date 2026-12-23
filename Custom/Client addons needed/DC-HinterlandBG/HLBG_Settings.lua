-- HLBG_Settings.lua - Settings panel for Hinterland Battleground AddOn
-- This file provides configuration options for the addon
-- Initialize our addon namespace if needed
if not HLBG then HLBG = {} end
local floor = math.floor
-- Default settings
HLBG.DefaultSettings = {
    hudEnabled = true,           -- Enable the HUD overlay
    hudScale = 1.0,              -- Scale of the HUD
    hudPosition = "TOP",         -- Position of the HUD on screen
    devMode = false,             -- Developer mode for debugging
    debugLogging = false         -- Verbose debug logging in chat
}
-- Load saved settings or apply defaults
function HLBG.LoadSettings()
    -- Initialize saved variables if needed
    if not DCHLBGDB then
        DCHLBGDB = {}
    end
    -- Apply defaults for any missing settings
    for setting, defaultValue in pairs(HLBG.DefaultSettings) do
        if DCHLBGDB[setting] == nil then
            DCHLBGDB[setting] = defaultValue
        end
    end
    -- Apply loaded settings to the addon
    for setting, value in pairs(DCHLBGDB) do
        HLBG[setting] = value
    end
    -- Log settings loaded if in dev mode
    if HLBG.devMode and HLBG.Debug then
        HLBG.Debug("Settings loaded", DCHLBGDB)
    end
end
-- Save a setting
function HLBG.SaveSetting(setting, value)
    -- Update saved variables
    if not DCHLBGDB then DCHLBGDB = {} end
    DCHLBGDB[setting] = value
    -- Update current settings
    HLBG[setting] = value
    -- Log if in dev mode
    if HLBG.devMode and HLBG.Debug then
        HLBG.Debug("Setting saved: " .. setting, value)
    end
    -- Apply setting changes
    HLBG.ApplySettings()
    return value
end
-- Apply settings to the addon components
function HLBG.ApplySettings()
    if type(HLBG.ApplyHUDSettings) == "function" then
        HLBG.ApplyHUDSettings()
        HLBG.UpdateHUDVisibility()
    end
    -- Apply debug mode
    if HLBG.devMode and HLBG.Debug then
        HLBG.Debug("Dev mode enabled")
    end
    -- Additional settings applications can be added here
end
-- Register slash command for settings
SLASH_HLBGCONFIG1 = "/hlbgconfig"
SlashCmdList["HLBGCONFIG"] = function(msg)
    -- Open Interface Options panel for HLBG settings
    local panel = _G["DCHLBG_InterfaceOptions"]
    if panel then
        InterfaceOptionsFrame_OpenToCategory(panel)
        InterfaceOptionsFrame_OpenToCategory(panel)  -- Call twice for WoW bug
    else
        if DEFAULT_CHAT_FRAME then
            DEFAULT_CHAT_FRAME:AddMessage("|cffff0000[HLBG]|r Settings panel not available yet. Open Esc -> Interface -> AddOns -> DC HLBG Addon.")
        end
    end
end
-- Register a simple Interface -> AddOns panel so settings appear in the Blizzard options
if type(InterfaceOptions_AddCategory) == 'function' then
    local panel = CreateFrame('Frame', 'DCHLBG_InterfaceOptions', UIParent)
    panel.name = 'DC HLBG Addon'
    panel:Hide()
    -- The controls are built while the file loads, before the saved settings
    -- exist: each one adds a function here that shows the current value.
    local refreshers = {}
    local function RefreshControls()
        for _, refresh in ipairs(refreshers) do refresh() end
    end
    panel:SetScript('OnShow', function(self)
        HLBG.LoadSettings()
        RefreshControls()
    end)
    local title = panel:CreateFontString(nil, 'OVERLAY', 'GameFontNormalLarge')
    title:SetPoint('TOPLEFT', 16, -16)
    title:SetText('DC HLBG Addon')
    -- Create Interface Options controls (checkboxes, slider, dropdown)
    if not panel._nativeControlsCreated then
        panel._nativeControlsCreated = true
        local y = -48
        -- Helper: create a checkbutton using the Interface template
        local function makeCheck(name, text, setting)
            local cb = CreateFrame("CheckButton", name, panel, "InterfaceOptionsCheckButtonTemplate")
            cb:SetPoint("TOPLEFT", 16, y)
            cb:SetHitRectInsets(0, -100, 0, 0)
            _G[name .. "Text"]:SetText(text)
            table.insert(refreshers, function() cb:SetChecked(DCHLBGDB[setting] and true or false) end)
            cb:SetScript("OnClick", function(self)
                -- GetChecked answers 1 or nil; a stored nil would become the default again.
                HLBG.SaveSetting(setting, self:GetChecked() and true or false)
            end)
            y = y - 28
            return cb
        end
        -- HUD enabled
        makeCheck("DCHLBG_Opt_HUDEnabled", "Enable HUD", "hudEnabled")
        -- Developer mode
        makeCheck("DCHLBG_Opt_DevMode", "Developer Mode", "devMode")
        -- Debug logging toggle
        makeCheck("DCHLBG_Opt_DebugLogging", "Verbose Debug Logging", "debugLogging")
        -- HUD Scale slider
        local hudScale = CreateFrame("Slider", "DCHLBG_Opt_HUDScale", panel, "OptionsSliderTemplate")
        hudScale:SetPoint("TOPLEFT", 24, y)
        hudScale:SetWidth(220)
        hudScale:SetMinMaxValues(0.5, 2.0)
        hudScale:SetValueStep(0.1)
        hudScale:SetValue(1.0)
        table.insert(refreshers, function() hudScale:SetValue(DCHLBGDB.hudScale or 1.0) end)
        _G[hudScale:GetName().."Text"]:SetText("HUD Scale")
        _G[hudScale:GetName().."Low"]:SetText("0.5")
        _G[hudScale:GetName().."High"]:SetText("2.0")
        local hudScaleVal = hudScale:CreateFontString(nil, "OVERLAY", "GameFontHighlight")
        hudScaleVal:SetPoint("TOP", hudScale, "BOTTOM", 0, 0)
        hudScaleVal:SetText(format("%.1f", hudScale:GetValue()))
        hudScale:SetScript("OnValueChanged", function(self, value)
            value = floor(value * 10 + 0.5) / 10
            HLBG.SaveSetting("hudScale", value)
            hudScaleVal:SetText(format("%.1f", value))
        end)
        y = y - 50
        -- HUD Position dropdown
        local ddName = "DCHLBG_Opt_HUDPosition"
        local dd = CreateFrame("Frame", ddName, panel, "UIDropDownMenuTemplate")
        dd:SetPoint("TOPLEFT", 16, y)
        local posOptions = { ["TOP"] = "Top", ["BOTTOM"] = "Bottom", ["TOPLEFT"] = "Top Left", ["TOPRIGHT"] = "Top Right", ["BOTTOMLEFT"] = "Bottom Left", ["BOTTOMRIGHT"] = "Bottom Right" }
        UIDropDownMenu_SetWidth(dd, 180)
        table.insert(refreshers, function()
            UIDropDownMenu_SetText(dd, posOptions[DCHLBGDB.hudPosition or "TOP"] or "Custom")
        end)
        UIDropDownMenu_Initialize(dd, function(self)
            local info = UIDropDownMenu_CreateInfo()
            for value, name in pairs(posOptions) do
                info.text = name
                info.value = value
                info.func = function(self)
                    UIDropDownMenu_SetText(dd, self:GetText())
                    HLBG.SaveSetting("hudPosition", self.value)
                end
                info.checked = (value == ((DCHLBGDB and DCHLBGDB.hudPosition) or "TOP"))
                UIDropDownMenu_AddButton(info)
            end
        end)
        y = y - 36
        -- Reset button
        local nativeReset = CreateFrame("Button", "DCHLBG_Native_Reset", panel, "UIPanelButtonTemplate")
        nativeReset:SetSize(140, 24)
        nativeReset:SetPoint("TOPLEFT", 16, y)
        nativeReset:SetText("Reset to Defaults")
        nativeReset:SetScript("OnClick", function()
            StaticPopupDialogs["DCHLBG_NATIVE_RESET"] = {
                text = "Reset DC HLBG settings to defaults?",
                button1 = "Yes",
                button2 = "No",
                OnAccept = function()
                    DCHLBGDB = {}
                    for k,v in pairs(HLBG.DefaultSettings) do DCHLBGDB[k] = v end
                    HLBG.LoadSettings(); HLBG.ApplySettings()
                    RefreshControls()
                end,
                timeout = 0,
                whileDead = true,
                hideOnEscape = true,
                preferredIndex = 3
            }
            StaticPopup_Show("DCHLBG_NATIVE_RESET")
        end)
        y = y - 36
    end
    InterfaceOptions_AddCategory(panel)
    
    -- =====================================================================
    -- Communication Sub-Panel (Test Buttons)
    -- =====================================================================
    
    local commPanel = CreateFrame('Frame', 'DCHLBG_CommOptions', panel)
    commPanel.name = 'Communication'
    commPanel.parent = panel.name
    commPanel:Hide()
    
    local commTitle = commPanel:CreateFontString(nil, 'OVERLAY', 'GameFontNormalLarge')
    commTitle:SetPoint('TOPLEFT', 16, -16)
    commTitle:SetText('Communication Settings')
    
    local commSubtitle = commPanel:CreateFontString(nil, 'OVERLAY', 'GameFontHighlight')
    commSubtitle:SetPoint('TOPLEFT', commTitle, 'BOTTOMLEFT', 0, -8)
    commSubtitle:SetText('Test DCAddonProtocol communication for HLBG.')
    
    commPanel:SetScript('OnShow', function(self)
        HLBG.LoadSettings()
        if self._controlsCreated then return end
        self._controlsCreated = true
        
        local y = -70
        local DC = rawget(_G, "DCAddonProtocol")

        local function HLBGPrint(msg)
            if DEFAULT_CHAT_FRAME then
                DEFAULT_CHAT_FRAME:AddMessage("|cFF33FF99HLBG:|r " .. (msg or ""))
            end
        end
        
        -- Protocol Status
        local statusHeader = commPanel:CreateFontString(nil, 'OVERLAY', 'GameFontNormalLarge')
        statusHeader:SetPoint('TOPLEFT', 16, y)
        statusHeader:SetText('Protocol Status')
        y = y - 22
        
        local dcStatus = commPanel:CreateFontString(nil, 'OVERLAY', 'GameFontHighlight')
        dcStatus:SetPoint('TOPLEFT', 24, y)
        dcStatus:SetText('DCAddonProtocol: ' .. (DC and '|cFF00FF00Available|r' or '|cFFFF0000Not Loaded|r'))
        y = y - 26
        
        -- Test Buttons Section
        local testHeader = commPanel:CreateFontString(nil, 'OVERLAY', 'GameFontNormalLarge')
        testHeader:SetPoint('TOPLEFT', 16, y)
        testHeader:SetText('Test Communication')
        
        local testDesc = commPanel:CreateFontString(nil, 'OVERLAY', 'GameFontHighlightSmall')
        testDesc:SetPoint('TOPLEFT', testHeader, 'TOPRIGHT', 10, 0)
        testDesc:SetText('(results appear in chat)')
        testDesc:SetTextColor(0.6, 0.6, 0.6)
        y = y - 26
        
        -- Button dimensions for 2-column layout
        local btnWidth = 150
        local btnHeight = 24
        local colSpacing = 160
        local rowSpacing = 28
        local col1X = 24
        local col2X = col1X + colSpacing
        local btnRow = 0
        
        -- Helper to create test buttons in 2 columns
        local function makeTestButton(text, tooltip, onClick, column)
            local btn = CreateFrame("Button", nil, commPanel, "UIPanelButtonTemplate")
            btn:SetSize(btnWidth, btnHeight)
            local xPos = (column == 2) and col2X or col1X
            local yPos = y - (btnRow * rowSpacing)
            btn:SetPoint("TOPLEFT", xPos, yPos)
            btn:SetText(text)
            btn:SetScript("OnClick", function()
                HLBGPrint("Testing: " .. text .. "...")
                onClick()
            end)
            btn.tooltipText = tooltip
            btn:SetScript("OnEnter", function(self)
                GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
                GameTooltip:SetText(self.tooltipText or text, nil, nil, nil, nil, true)
                GameTooltip:Show()
            end)
            btn:SetScript("OnLeave", function() GameTooltip:Hide() end)
            return btn
        end
        
        -- Row 1
        makeTestButton("Request BG Status", "Send CMSG_REQUEST_STATUS (0x01) JSON", function()
            if DC then DC:Request("HLBG", 0x01, { action = "status" }) else HLBGPrint("|cFFFF0000DCAddonProtocol not available|r") end
        end, 1)
        makeTestButton("Request Resources", "Send CMSG_REQUEST_RESOURCES (0x02) JSON", function()
            if DC then DC:Request("HLBG", 0x02, { action = "resources" }) else HLBGPrint("|cFFFF0000DCAddonProtocol not available|r") end
        end, 2)
        btnRow = btnRow + 1
        
        -- Row 2
        makeTestButton("Quick Queue", "Send CMSG_QUICK_QUEUE (0x04) JSON", function()
            if DC then DC:Request("HLBG", 0x04, { action = "queue" }) else HLBGPrint("|cFFFF0000DCAddonProtocol not available|r") end
        end, 1)
        makeTestButton("Leave Queue", "Send CMSG_LEAVE_QUEUE (0x05) JSON", function()
            if DC then DC:Request("HLBG", 0x05, { action = "leave" }) else HLBGPrint("|cFFFF0000DCAddonProtocol not available|r") end
        end, 2)
        btnRow = btnRow + 1
        
        -- Row 3
        makeTestButton("Request Stats", "Send CMSG_REQUEST_STATS (0x06) JSON", function()
            if DC then DC:Request("HLBG", 0x06, { action = "stats" }) else HLBGPrint("|cFFFF0000DCAddonProtocol not available|r") end
        end, 1)
        makeTestButton("Ping Server", "Send CMSG_HANDSHAKE to test connectivity (JSON)", function()
            if DC then DC:Request("CORE", 0x01, { ping = true }); HLBGPrint("Sent handshake (JSON)") else HLBGPrint("|cFFFF0000DCAddonProtocol not available|r") end
        end, 2)
        btnRow = btnRow + 1
        
        y = y - (btnRow * rowSpacing) - 16

        -- Results/Log Section
        local logHeader = commPanel:CreateFontString(nil, 'OVERLAY', 'GameFontNormalLarge')
        logHeader:SetPoint('TOPLEFT', 16, y)
        logHeader:SetText('Test Results')
        y = y - 18
        
        local logDesc = commPanel:CreateFontString(nil, 'OVERLAY', 'GameFontHighlightSmall')
        logDesc:SetPoint('TOPLEFT', 24, y)
        logDesc:SetText('Results will appear in the chat window. Enable Developer Mode for verbose output.')
        logDesc:SetTextColor(0.7, 0.7, 0.7)
        y = y - 28
        
        -- Refresh Status Button
        local refreshBtn = CreateFrame("Button", nil, commPanel, "UIPanelButtonTemplate")
        refreshBtn:SetSize(140, 24)
        refreshBtn:SetPoint("TOPLEFT", 24, y)
        refreshBtn:SetText("Refresh Status")
        refreshBtn:SetScript("OnClick", function()
            local dc = rawget(_G, "DCAddonProtocol")
            dcStatus:SetText('DCAddonProtocol: ' .. (dc and '|cFF00FF00Available|r' or '|cFFFF0000Not Loaded|r'))
            HLBGPrint("Status refreshed")
        end)
    end)
    
    InterfaceOptions_AddCategory(commPanel)
end

