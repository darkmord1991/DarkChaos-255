-- DC-MythicPlus Settings.lua
-- Saved-variable defaults and the Interface Options page (protocol status and test requests)

local addonName = "DC-MythicPlus"
local namespace = _G.DCMythicPlusHUD or {}
_G.DCMythicPlusHUD = namespace

-- Texture:SetColorTexture is polyfilled once in DC-AddonProtocol/DCCompat.lua.
-- The copy that used to live here set the colour via SetTexture(r,g,b,a); the
-- shared one uses WHITE8x8 + SetVertexColor, matching Core.lua and DC-InfoBar.
-- Both render an identical solid fill on 3.3.5.

-- Default settings
namespace.DefaultSettings = {
    locked = false,
    hidden = false,
    position = { point = "CENTER", relativePoint = "CENTER", x = 0, y = 120 },
}

-- Load saved settings or apply defaults
function namespace.LoadSettings()
    DCMythicPlusHUDDB = DCMythicPlusHUDDB or {}
    for setting, defaultValue in pairs(namespace.DefaultSettings) do
        if DCMythicPlusHUDDB[setting] == nil then
            DCMythicPlusHUDDB[setting] = defaultValue
        end
    end
end

-- Print helper
local function Print(msg)
    if DEFAULT_CHAT_FRAME then
        DEFAULT_CHAT_FRAME:AddMessage("|cff32c4ffMythic+ HUD:|r " .. (msg or ""))
    end
end

-- =====================================================================
-- Interface Options Panel
-- =====================================================================

if type(InterfaceOptions_AddCategory) == 'function' then
    local panel = CreateFrame('Frame', 'DCMythicPlus_InterfaceOptions', UIParent)
    panel.name = 'DC Mythic+'
    panel:Hide()
    
    local title = panel:CreateFontString(nil, 'OVERLAY', 'GameFontNormalLarge')
    title:SetPoint('TOPLEFT', 16, -16)
    title:SetText('DC Mythic+')
    
    local subtitle = panel:CreateFontString(nil, 'OVERLAY', 'GameFontHighlight')
    subtitle:SetPoint('TOPLEFT', title, 'BOTTOMLEFT', 0, -8)
    subtitle:SetText('Protocol status and test requests. Type /dcm help for commands.')
    
    -- Create controls on first show
    panel:SetScript('OnShow', function(self)
        if self._controlsCreated then return end
        self._controlsCreated = true

        local y = -70
        local DC = rawget(_G, "DCAddonProtocol")

        -- Protocol Status
        local statusHeader = panel:CreateFontString(nil, 'OVERLAY', 'GameFontNormalLarge')
        statusHeader:SetPoint('TOPLEFT', 16, y)
        statusHeader:SetText('Protocol Status')
        y = y - 22

        local dcStatus = panel:CreateFontString(nil, 'OVERLAY', 'GameFontHighlight')
        dcStatus:SetPoint('TOPLEFT', 24, y)
        dcStatus:SetText('DCAddonProtocol: ' .. (DC and '|cFF00FF00Available|r' or '|cFFFF0000Not Loaded|r'))
        y = y - 26
        
        -- Test Buttons Section
        local testHeader = panel:CreateFontString(nil, 'OVERLAY', 'GameFontNormalLarge')
        testHeader:SetPoint('TOPLEFT', 16, y)
        testHeader:SetText('Test Communication')
        
        local testDesc = panel:CreateFontString(nil, 'OVERLAY', 'GameFontHighlightSmall')
        testDesc:SetPoint('TOPLEFT', testHeader, 'TOPRIGHT', 10, 0)
        testDesc:SetText('(results appear in chat)')
        testDesc:SetTextColor(0.6, 0.6, 0.6)
        y = y - 26
        
        -- Button dimensions for 2-column layout
        local btnWidth = 160
        local btnHeight = 24
        local colSpacing = 170
        local rowSpacing = 28
        local col1X = 24
        local col2X = col1X + colSpacing
        local btnRow = 0
        
        -- Helper to create test buttons in 2 columns
        local function makeTestButton(text, tooltip, onClick, column)
            local btn = CreateFrame("Button", nil, panel, "UIPanelButtonTemplate")
            btn:SetSize(btnWidth, btnHeight)
            local xPos = (column == 2) and col2X or col1X
            local yPos = y - (btnRow * rowSpacing)
            btn:SetPoint("TOPLEFT", xPos, yPos)
            btn:SetText(text)
            btn:SetScript("OnClick", function()
                Print("Testing: " .. text .. "...")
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
        makeTestButton("Request Keystone Info", "Send CMSG_GET_KEY_INFO (0x01) JSON", function()
            if DC then DC:Request("MPLUS", 0x01, { action = "keyinfo" }) else Print("|cFFFF0000DCAddonProtocol not available|r") end
        end, 1)
        makeTestButton("Request Weekly Affixes", "Send CMSG_GET_AFFIXES (0x02) JSON", function()
            namespace.printAffixes = true
            if DC then DC:Request("MPLUS", 0x02, { action = "affixes" }) else Print("|cFFFF0000DCAddonProtocol not available|r") end
        end, 2)
        btnRow = btnRow + 1
        
        -- Row 2
        makeTestButton("Request Best Runs", "Send CMSG_GET_BEST_RUNS (0x03) JSON", function()
            if DC then DC:Request("MPLUS", 0x03, { action = "bestruns" }) else Print("|cFFFF0000DCAddonProtocol not available|r") end
        end, 1)
        makeTestButton("Ping Server (Handshake)", "Send CMSG_HANDSHAKE to test connectivity (JSON)", function()
            if DC then DC:Request("CORE", 0x01, { ping = true }); Print("Sent handshake (JSON)") else Print("|cFFFF0000DCAddonProtocol not available|r") end
        end, 2)
        btnRow = btnRow + 1
        
        y = y - (btnRow * rowSpacing) - 20
        
        -- Results/Log Section
        local logHeader = panel:CreateFontString(nil, 'OVERLAY', 'GameFontNormalLarge')
        logHeader:SetPoint('TOPLEFT', 16, y)
        logHeader:SetText('Test Results')
        y = y - 18
        
        local logDesc = panel:CreateFontString(nil, 'OVERLAY', 'GameFontHighlightSmall')
        logDesc:SetPoint('TOPLEFT', 24, y)
        logDesc:SetText('Results will appear in the chat window.')
        logDesc:SetTextColor(0.7, 0.7, 0.7)
        y = y - 28
        
        -- Refresh Status Button
        local refreshBtn = CreateFrame("Button", nil, panel, "UIPanelButtonTemplate")
        refreshBtn:SetSize(140, 24)
        refreshBtn:SetPoint("TOPLEFT", 24, y)
        refreshBtn:SetText("Refresh Status")
        refreshBtn:SetScript("OnClick", function()
            local dc = rawget(_G, "DCAddonProtocol")
            dcStatus:SetText('DCAddonProtocol: ' .. (dc and '|cFF00FF00Available|r' or '|cFFFF0000Not Loaded|r'))
            Print("Status refreshed")
        end)
    end)
    
    InterfaceOptions_AddCategory(panel)
end

-- Initialize settings on load
namespace.LoadSettings()
