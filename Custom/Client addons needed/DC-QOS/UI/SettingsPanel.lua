-- ============================================================
-- DC-QoS: Settings Panel (Dashboard Layout)
-- ============================================================
-- Hub & Spoke interface: Main dashboard with buttons -> Module settings
-- ============================================================

local addon = DCQOS

-- ============================================================
-- Panel References
-- ============================================================
addon.settingsPanel = nil
addon.moduleFrames = {}   -- Content frames for each module
addon.dashboardFrame = nil -- Main dashboard frame
addon.backButton = nil
addon.currentView = "Dashboard"

-- ============================================================
-- Module lists (Organized for Dashboard)
-- ============================================================
-- A module whose page is registered but not listed here is added under "Other".
local moduleCategories = {
    {
        name = "Core & Automation",
        modules = { "Experience", "Automation", "Interface", "Chat", "Tooltips", "DruidFix" }
    },
    {
        name = "Combat",
        modules = { "NameplatesPlus", "CombatLog", "GTFO" }
    },
    {
        name = "Items & Inventory",
        modules = { "Bags", "VendorPlus", "ItemScore" }
    },
    {
        name = "UI Customization",
        modules = { "FrameMover", "Cooldowns", "ExtendedStats", "ActionBars", "Minimap", "Navigation", "QuestMapPins", "PingSystem", "Keybinds", "WeakAuras" }
    },
    {
        name = "Social & System",
        modules = { "SocialEnhancements", "Layers", "Mail", "Communication", "Profiles" }
    }
}

-- Display names for buttons
local moduleDisplayNames = {
    ["Experience"] = "Experience Shell",
    ["Automation"] = "Automation",
    ["Interface"] = "Interface",
    ["Chat"] = "Chat Enhancements",
    ["Tooltips"] = "Tooltip Info",
    ["DruidFix"] = "Druid Fix",
    ["NameplatesPlus"] = "Nameplates",
    ["CombatLog"] = "Combat Log",
    ["GTFO"] = "GTFO Alerts",
    ["Bags"] = "Bag & Bank",
    ["VendorPlus"] = "Vendor",
    ["ItemScore"] = "Item Score / Pawn",
    ["FrameMover"] = "Move Frames",
    ["WeakAuras"] = "WeakAuras",
    ["Cooldowns"] = "Cooldown Text",
    ["ExtendedStats"] = "Extended Stats",
    ["ActionBars"] = "Action Bars",
    ["Minimap"] = "Minimap",
    ["Navigation"] = "Navigation",
    ["QuestMapPins"] = "Quest Map",
    ["PingSystem"] = "Ping System",
    ["Keybinds"] = "Keybinds",
    ["SocialEnhancements"] = "Social",
    ["Layers"] = "Layers",
    ["Mail"] = "Mail",
    ["Communication"] = "Sync & Server",
    ["Profiles"] = "Profiles",
    ["QuestFrames"] = "Quest Frames",
    ["QuestPopups"] = "Quest Popups",
    ["MapPOIMinimap"] = "Minimap POIs",
    ["WorldMapWindow"] = "World Map Window",
    ["WorldMapZoom"] = "World Map Zoom",
}

-- Icons for buttons (standard WoW icons)
local moduleIcons = {
    ["Experience"] = "Interface\\Icons\\Ability_Hunter_MasterMarksman",
    ["Automation"] = "Interface\\Icons\\Inv_Gizmo_02",
    ["Interface"] = "Interface\\Icons\\Inv_Misc_Book_09",
    ["Chat"] = "Interface\\Icons\\Spell_Holy_Dizzy",
    ["Tooltips"] = "Interface\\Icons\\Inv_Misc_Note_02",
    ["DruidFix"] = "Interface\\Icons\\Ability_Druid_TwilightsWrath",
    ["NameplatesPlus"] = "Interface\\Icons\\Ability_Creature_Cursed_01",
    ["CombatLog"] = "Interface\\Icons\\Ability_Warrior_OffensiveStance",
    ["GTFO"] = "Interface\\Icons\\Spell_Fire_Fire",
    ["Bags"] = "Interface\\Icons\\Inv_Misc_Bag_10",
    ["VendorPlus"] = "Interface\\Icons\\Inv_Misc_Coin_02",
    ["ItemScore"] = "Interface\\Icons\\Inv_Sword_04",
    ["FrameMover"] = "Interface\\Icons\\Inv_Misc_Map_01",
    ["WeakAuras"] = "Interface\\Icons\\Spell_Nature_WispSplode",
    ["Cooldowns"] = "Interface\\Icons\\Spell_Nature_TimeStop",
    ["ExtendedStats"] = "Interface\\Icons\\Spell_Holy_PowerWordShield",
    ["ActionBars"] = "Interface\\Icons\\Ability_Warrior_BattleShout",
    ["Minimap"] = "Interface\\Icons\\INV_Misc_Map_01",
    ["Navigation"] = "Interface\\Icons\\INV_Misc_Map_01",
    ["QuestMapPins"] = "Interface\\Icons\\INV_Misc_Map_01",
    ["PingSystem"] = "Interface\\Icons\\Ability_Hunter_MasterMarksman",
    ["Keybinds"] = "Interface\\Icons\\INV_Misc_Key_14",
    ["SocialEnhancements"] = "Interface\\Icons\\Spell_Holy_Stoicism",
    ["Layers"] = "Interface\\Icons\\Spell_Arcane_PortalDalaran",
    ["Mail"] = "Interface\\Icons\\Inv_Letter_02",
    ["Communication"] = "Interface\\Icons\\Spell_Holy_DivineProvidence",
    ["Profiles"] = "Interface\\Icons\\INV_Misc_Note_02",
}

addon.dashboardDisplayNames = moduleDisplayNames

local function CreateEmptyDashboardLabel(parent)
    local label = parent:CreateFontString(nil, "ARTWORK", "GameFontHighlight")
    label:SetPoint("TOPLEFT", parent, "TOPLEFT", 14, -18)
    label:SetWidth(480)
    label:SetJustifyH("LEFT")
    label:SetText("No modules matched the current search.")
    label:Hide()
    return label
end

-- ============================================================
-- Helper Functions
-- ============================================================

local function CreateDashboardButton(parent, moduleName, x, y)
    local displayName = moduleDisplayNames[moduleName] or moduleName
    local iconPath = moduleIcons[moduleName] or "Interface\\Icons\\Inv_Misc_QuestionMark"
    
    local button = CreateFrame("Button", "DCQoSBtn_" .. moduleName, parent, "UIPanelButtonTemplate")
    button:SetSize(150, 26)
    button:SetPoint("TOPLEFT", parent, "TOPLEFT", x, y)
    
    -- Icon
    button.icon = button:CreateTexture(nil, "ARTWORK")
    button.icon:SetSize(20, 20)
    button.icon:SetPoint("LEFT", 4, 0)
    button.icon:SetTexture(iconPath)
    
    -- Text
    button.text = button:CreateFontString(nil, "ARTWORK", "GameFontHighlight")
    button.text:SetPoint("LEFT", button.icon, "RIGHT", 6, 0)
    button.text:SetPoint("RIGHT", -5, 0)
    button.text:SetText(displayName)
    button.text:SetJustifyH("LEFT")
    
    button:SetScript("OnClick", function()
        addon:ShowModule(moduleName)
    end)

    button.moduleName = moduleName

    if addon.StyleActionButton then
        addon:StyleActionButton(button)
    end
    
    return button
end

local function CreateModuleFrame(parent, name)
    local frame = CreateFrame("Frame", "DCQoSFrame_" .. name, parent)
    -- Position: Below title/back button area
    frame:SetPoint("TOPLEFT", parent, "TOPLEFT", 10, -50)
    frame:SetPoint("BOTTOMRIGHT", parent, "BOTTOMRIGHT", -10, 10)
    frame:Hide()
    
    -- Background for content area
    frame.bg = frame:CreateTexture(nil, "BACKGROUND")
    frame.bg:SetAllPoints()
    frame.bg:SetTexture(0, 0, 0, 0.3)
    
    -- Scroll Frame
    local safeName = tostring(name or ""):gsub("[^%w_]", "")
    local scroll = CreateFrame("ScrollFrame", "DCQoSScroll_" .. safeName, frame, "UIPanelScrollFrameTemplate")
    scroll:SetPoint("TOPLEFT", frame, "TOPLEFT", 6, -6)
    scroll:SetPoint("BOTTOMRIGHT", frame, "BOTTOMRIGHT", -28, 6)
    
    local content = CreateFrame("Frame", nil, scroll)
    content:SetPoint("TOPLEFT", scroll, "TOPLEFT", 0, 0)
    content:SetSize(1, 1) -- Autosize later
    scroll:SetScrollChild(content)
    
    frame.scrollFrame = scroll
    frame.content = content

    local function SyncContentWidth()
        if not frame.content or not frame.scrollFrame then return end
        local w = frame.scrollFrame:GetWidth()
        if w and w > 0 then
            frame.content:SetWidth(w)
        end
    end
    
    frame:SetScript("OnSizeChanged", function(self)
        if not self.content or not self.scrollFrame then return end
        local w = self.scrollFrame:GetWidth()
        if w and w > 0 then
            self.content:SetWidth(w)
        end
    end)

    if scroll and scroll.HookScript then
        scroll:HookScript("OnSizeChanged", SyncContentWidth)
    end
    if frame and frame.HookScript then
        frame:HookScript("OnShow", SyncContentWidth)
    end
    
    return frame
end

-- ============================================================
-- Create Communication Settings (Legacy helper)
-- ============================================================
local function CreateCommunicationSettings(parent)
    local settings = addon.settings.communication or {}
    
    local title = parent:CreateFontString(nil, "ARTWORK", "GameFontNormalLarge")
    title:SetPoint("TOPLEFT", 16, -16)
    title:SetText("Communication Settings")
    
    local desc = parent:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    desc:SetPoint("TOPLEFT", title, "BOTTOMLEFT", 0, -8)
    desc:SetText("Configure server communication and synchronization options.")
    
    local yOffset = -70
    
    -- Auto Sync
    local autoSyncCb = addon:CreateCheckbox(parent, "DCQoSAutoSync")
    autoSyncCb:SetPoint("TOPLEFT", 16, yOffset)
    autoSyncCb.Text:SetText("Auto-sync Settings with Server")
    autoSyncCb:SetChecked(settings.autoSync ~= false)
    autoSyncCb:SetScript("OnClick", function(self)
        addon:SetSetting("communication.autoSync", self:GetChecked())
    end)
    yOffset = yOffset - 25

    -- Debug mode
    local debugModeCb = addon:CreateCheckbox(parent, "DCQoSDebugMode")
    debugModeCb:SetPoint("TOPLEFT", 16, yOffset)
    debugModeCb.Text:SetText("Enable debug mode")
    debugModeCb:SetChecked(settings.debugMode == true)
    debugModeCb:SetScript("OnClick", function(self)
        addon:SetSetting("communication.debugMode", self:GetChecked())
    end)
    yOffset = yOffset - 25

    -- Route DC debug to its own chat tab
    local routeDebugCb = addon:CreateCheckbox(parent, "DCQoSRouteDebugToTab")
    routeDebugCb:SetPoint("TOPLEFT", 16, yOffset)
    routeDebugCb.Text:SetText("Send DC debug messages to 'DCDebug' chat tab")
    routeDebugCb:SetChecked(settings.routeDcDebugToTab == true)
    routeDebugCb:SetScript("OnClick", function(self)
        local enabled = self:GetChecked()
        addon:SetSetting("communication.routeDcDebugToTab", enabled)
        if enabled then
            addon:EnsureChatWindow((addon.settings.communication and addon.settings.communication.dcDebugTabName) or "DCDebug")
            addon:Print("DC debug tab enabled (chat tab: DCDebug)", true)
        end
    end)
    yOffset = yOffset - 25

    -- Capture other DC addon debug messages too
    local captureOtherCb = addon:CreateCheckbox(parent, "DCQoSCaptureOtherDcDebug")
    captureOtherCb:SetPoint("TOPLEFT", 34, yOffset)
    captureOtherCb.Text:SetText("Also capture other DC addons' debug lines ([Debug]/[DEBUG]/Protocol/DC_DebugUtils)")
    captureOtherCb:SetChecked(settings.captureDcDebugFromOtherAddons ~= false)
    captureOtherCb:SetScript("OnClick", function(self)
        addon:SetSetting("communication.captureDcDebugFromOtherAddons", self:GetChecked())
    end)
    yOffset = yOffset - 25
    
    -- Sync Now
    local syncButton = CreateFrame("Button", nil, parent, "UIPanelButtonTemplate")
    syncButton:SetSize(120, 24)
    syncButton:SetPoint("TOPLEFT", 16, yOffset)
    syncButton:SetText("Sync Now")
    syncButton:SetScript("OnClick", function()
        if addon:SyncWithServer() then
            addon:Print("Requesting settings sync from server...", true)
        else
            addon:Print("Not connected to server", true)
        end
    end)
    yOffset = yOffset - 40
    
    -- Connection status
    local statusText = parent:CreateFontString(nil, "ARTWORK", "GameFontHighlight")
    statusText:SetPoint("TOPLEFT", 16, yOffset)
    
    local function UpdateStatus()
        if addon.protocol and addon.protocol.connected then
            statusText:SetText("|cff00ff00Connected|r to DCAddonProtocol")
        else
            statusText:SetText("|cffff0000Not Connected|r")
        end
    end
    UpdateStatus()
    yOffset = yOffset - 40
    
    return yOffset - 50
end

-- ============================================================
-- Navigation
-- ============================================================

function addon:ShowDashboard()
    -- Hide all modules
    for _, frame in pairs(self.moduleFrames) do
        frame:Hide()
    end
    
    -- Show dashboard
    if self.dashboardFrame then
        self.dashboardFrame:Show()
    end
    
    -- Hide back button
    if self.backButton then
        self.backButton:Hide()
    end
    
    self.currentView = "Dashboard"
end

function addon:ShowModule(moduleName)
    -- Hide dashboard
    if self.dashboardFrame then
        self.dashboardFrame:Hide()
    end
    
    -- Hide all other modules
    for name, frame in pairs(self.moduleFrames) do
        if name == moduleName then
            frame:Show()
        else
            frame:Hide()
        end
    end
    
    -- Show back button
    if self.backButton then
        self.backButton:Show()
    end
    
    self.currentView = moduleName
end

-- ============================================================
-- Construction
-- ============================================================

-- Pages the dashboard would otherwise never show. The video pages have their own
-- entry (UI/VideoOptions.lua).
local function AddUnlistedModules()
    local listed = { BagEnhancements = true }
    for _, category in ipairs(moduleCategories) do
        for _, modName in ipairs(category.modules) do
            listed[modName] = true
        end
    end
    for _, modName in ipairs(addon.videoOptionsModules or {}) do
        listed[modName] = true
    end

    local other = {}
    for _, modName in ipairs(addon.moduleOrder) do
        local module = addon.modules[modName]
        if not listed[modName] and module and module.CreateSettings then
            table.insert(other, modName)
        end
    end
    if #other > 0 then
        table.insert(moduleCategories, { name = "Other", modules = other })
    end
end

function addon:CreateSettingsPanel()
    if self.settingsPanel then return end

    -- Ensure Interface Options frame is enlarged for better layout space
    if InterfaceOptionsFrame and not InterfaceOptionsFrame.__dcQoSResized then
        InterfaceOptionsFrame.__dcQoSResized = true
        InterfaceOptionsFrame:SetWidth(900)
        InterfaceOptionsFrame:SetHeight(660)

        if InterfaceOptionsFrameCategories then
            InterfaceOptionsFrameCategories:SetHeight(InterfaceOptionsFrame:GetHeight() - 100)
        end

        if InterfaceOptionsFramePanelContainer then
            InterfaceOptionsFramePanelContainer:ClearAllPoints()
            if InterfaceOptionsFrameCategories then
                InterfaceOptionsFramePanelContainer:SetPoint("TOPLEFT", InterfaceOptionsFrameCategories, "TOPRIGHT", 8, -8)
            else
                InterfaceOptionsFramePanelContainer:SetPoint("TOPLEFT", InterfaceOptionsFrame, "TOPLEFT", 160, -72)
            end
            InterfaceOptionsFramePanelContainer:SetPoint("BOTTOMRIGHT", InterfaceOptionsFrame, "BOTTOMRIGHT", -28, 32)

            local leftWidth = InterfaceOptionsFrameCategories and InterfaceOptionsFrameCategories:GetWidth() or 150
            InterfaceOptionsFramePanelContainer:SetWidth(InterfaceOptionsFrame:GetWidth() - leftWidth - 40)
            InterfaceOptionsFramePanelContainer:SetHeight(InterfaceOptionsFrame:GetHeight() - 100)
        end
    end
    
    -- Main Panel
    local panel = CreateFrame("Frame", "DCQoSSettingsPanel", InterfaceOptionsFramePanelContainer)
    panel.name = "DC-QoS"
    panel:Hide()
    if addon.RegisterScalableFrame then
        addon:RegisterScalableFrame(panel)
    end
    
    -- Header
    local title = panel:CreateFontString(nil, "ARTWORK", "GameFontNormalLarge")
    title:SetPoint("TOPLEFT", 16, -16)
    title:SetText("|cff00ff00DC|r-QoS Dashboard")
    
    -- Back Button (Hidden initially)
    local backBtn = CreateFrame("Button", "DCQoSBackBtn", panel, "UIPanelButtonTemplate")
    backBtn:SetSize(80, 22)
    backBtn:SetPoint("TOPRIGHT", panel, "TOPRIGHT", -16, -16)
    backBtn:SetText("< Back")
    backBtn:Hide()
    backBtn:SetScript("OnClick", function()
        addon:ShowDashboard()
    end)
    self.backButton = backBtn

    if addon.StyleActionButton then
        addon:StyleActionButton(backBtn)
    end

    local searchBox
    if addon.CreateSearchBox then
        searchBox = addon:CreateSearchBox(panel, "DCQoSModuleSearch", "Search modules and features...", 220)
    else
        searchBox = CreateFrame("EditBox", "DCQoSModuleSearch", panel, "InputBoxTemplate")
        searchBox:SetSize(220, 20)
        searchBox:SetAutoFocus(false)
    end
    searchBox:SetPoint("RIGHT", backBtn, "LEFT", -10, 1)
    self.settingsSearchBox = searchBox
    
    -- Description (Dashboard only)
    local desc = panel:CreateFontString(nil, "ARTWORK", "GameFontHighlight")
    desc:SetPoint("TOPLEFT", title, "BOTTOMLEFT", 0, -8)
    desc:SetText("Version " .. self.version .. " - Select a module to configure.")
    
    self.settingsPanel = panel
    InterfaceOptions_AddCategory(panel)

    -- 1. Create Dashboard Frame
    local dashboard = CreateFrame("Frame", "DCQoSDashboard", panel)
    dashboard:SetPoint("TOPLEFT", panel, "TOPLEFT", 10, -50)
    dashboard:SetPoint("BOTTOMRIGHT", panel, "BOTTOMRIGHT", -10, 10)
    self.dashboardFrame = dashboard
    dashboard.sections = {}
    dashboard.emptyLabel = CreateEmptyDashboardLabel(dashboard)
    
    -- Populate Dashboard Buttons
    -- Every module below is built in isolation: one that throws is recorded and skipped
    -- instead of aborting the panel. This whole function runs inside the pcall in
    -- addon:DelayedCall, whose only report is addon:Debug (off by default), so an
    -- unguarded failure here used to leave a blank dashboard and no message anywhere.
    local buildFailures = {}
    local startX = 10
    local startY = -4
    local colWidth = 155
    local rowHeight = 30
    
    local currentY = startY
    
    AddUnlistedModules()
    for _, category in ipairs(moduleCategories) do
        local section = {
            name = category.name,
            header = dashboard:CreateFontString(nil, "ARTWORK", "GameFontNormalSmall"),
            buttons = {},
        }
        section.header:SetText(category.name)
        section.header:SetTextColor(1, 0.82, 0)

        for _, modName in ipairs(category.modules) do
            local ok, button = pcall(CreateDashboardButton, dashboard, modName, startX, currentY)
            if ok and button then
                table.insert(section.buttons, button)
            else
                table.insert(buildFailures, modName .. " (dashboard button): " .. tostring(button))
            end
        end

        table.insert(dashboard.sections, section)
    end

    local function LayoutDashboard(query)
        local layoutY = startY
        local anyVisible = false

        for _, section in ipairs(dashboard.sections) do
            local visibleButtons = {}

            for _, button in ipairs(section.buttons) do
                local matched = true
                if addon.SearchMatches then
                    matched = addon:SearchMatches(button.moduleName, query, section.name)
                end

                if matched then
                    table.insert(visibleButtons, button)
                    button:Show()
                else
                    button:Hide()
                end
            end

            if #visibleButtons > 0 then
                anyVisible = true
                section.header:Show()
                section.header:ClearAllPoints()
                section.header:SetPoint("TOPLEFT", startX, layoutY)
                layoutY = layoutY - 18

                local col = 0
                for _, button in ipairs(visibleButtons) do
                    button:ClearAllPoints()
                    button:SetPoint("TOPLEFT", dashboard, "TOPLEFT", startX + (col * colWidth), layoutY)
                    col = col + 1
                    if col >= 3 then
                        col = 0
                        layoutY = layoutY - rowHeight
                    end
                end

                if col > 0 then
                    layoutY = layoutY - rowHeight
                end
                layoutY = layoutY - 8
            else
                section.header:Hide()
            end
        end

        if dashboard.emptyLabel.SetShown then
            dashboard.emptyLabel:SetShown(not anyVisible)
        else
            if anyVisible then
                dashboard.emptyLabel:Hide()
            else
                dashboard.emptyLabel:Show()
            end
        end
    end

    searchBox:SetScript("OnTextChanged", function(self)
        LayoutDashboard(self:GetText())
    end)
    searchBox:SetScript("OnEscapePressed", function(self)
        self:ClearFocus()
        self:SetText("")
    end)
    searchBox:SetScript("OnEnterPressed", function(self)
        local onlyMatch
        local matchCount = 0

        for _, section in ipairs(dashboard.sections) do
            for _, button in ipairs(section.buttons) do
                if button:IsShown() then
                    matchCount = matchCount + 1
                    onlyMatch = onlyMatch or button.moduleName
                end
            end
        end

        if matchCount == 1 and onlyMatch then
            addon:ShowModule(onlyMatch)
        end
        self:ClearFocus()
    end)

    -- 2. Create Frames for ALL known modules
    -- (We iterate category lists to find them all easily)
    for _, category in ipairs(moduleCategories) do
        for _, modName in ipairs(category.modules) do
            local frameOk, frame = pcall(CreateModuleFrame, panel, modName)
            if not frameOk or not frame then
                table.insert(buildFailures, modName .. " (frame): " .. tostring(frame))
            else
                self.moduleFrames[modName] = frame

                local module = self.modules[modName]
                -- Special case for Bags using BagEnhancements
                if not module and modName == "Bags" then module = self.modules["BagEnhancements"] end

                local builder
                if module and module.CreateSettings then
                    builder = module.CreateSettings
                elseif modName == "Communication" then
                    builder = CreateCommunicationSettings
                end

                if builder then
                    -- A module whose settings page depends on data that is not ready one second
                    -- after login (a server profile reply, another addon, a native API) throws
                    -- here and only here; the frame it belongs to still exists, so the rest of
                    -- the panel stays usable and the module can be opened again after a reload.
                    local okSettings, y = pcall(builder, frame.content)
                    if not okSettings then
                        table.insert(buildFailures, modName .. " (settings): " .. tostring(y))
                    elseif type(y) == "number" then
                        frame.content:SetHeight(math.max(1, -y + 30))
                    end
                end
            end
        end
    end

    LayoutDashboard("")
    
    -- 3. Show Dashboard initially
    self:ShowDashboard()

    -- Say so, in chat, without needing debug mode: a silently half-built panel is the exact
    -- failure this guard exists for. Kept on the addon for later inspection as well.
    self.settingsBuildFailures = buildFailures
    if #buildFailures > 0 then
        self:Print("settings panel: " .. #buildFailures .. " module(s) failed to build:", true)
        for _, line in ipairs(buildFailures) do
            self:Print("  " .. line, true)
        end
    end
end

-- ============================================================
-- Toggle
-- ============================================================
function addon:ToggleSettings()
    if not self.settingsPanel then
        self:CreateSettingsPanel()
    end
    InterfaceOptionsFrame_OpenToCategory("DC-QoS")
    InterfaceOptionsFrame_OpenToCategory("DC-QoS")
end

-- ============================================================
-- Init
-- ============================================================
addon:RegisterEvent("PLAYER_LOGIN", function()
    -- Build only once addon:Initialize() has run: every module's CreateSettings reads
    -- addon.settings, which stays the empty placeholder table until LoadSettings() populates it.
    -- Both used to be plain timers whose relative order decided whether the panel had any
    -- settings to show, and the panel is built once per session, so losing that race blanked
    -- every page until the next reload.
    local attempts = 0
    local function build()
        attempts = attempts + 1
        if not addon.initialized and attempts < 40 then
            addon:DelayedCall(0.25, build)
            return
        end
        addon:CreateVideoOptionsPages()
        addon:CreateSettingsPanel()
    end

    addon:DelayedCall(1, build)
end)
