-- ============================================================
-- DC-QoS: Mail Module
-- ============================================================
-- Enhanced mail features (Collect Gold button)
-- ============================================================

local addon = DCQOS

-- ============================================================
-- Module Configuration
-- ============================================================
local Mail = {
    displayName = "Mail Enhancements",
    settingKey = "mail",
    icon = "Interface\\Icons\\INV_Letter_15",
}

-- ============================================================
-- Constants & Variables
-- ============================================================
local mailFrame
local collectBtn
local waitingUntil = 0 -- one request per two seconds

-- ============================================================
-- UI Creation
-- ============================================================
-- The button sits between PREV and NEXT under the inbox list, the count in the stone strip above it: both places
-- are empty in the stock window. As a child of InboxFrame it is not on the Send Mail page.
local function CreateMailUI()
    if mailFrame then return end

    mailFrame = CreateFrame("Frame", "DCEnhancedMail", InboxFrame)
    mailFrame:SetAllPoints(InboxFrame)

    collectBtn = CreateFrame("Button", nil, mailFrame, "UIPanelButtonTemplate")
    collectBtn:SetSize(110, 22)
    collectBtn:SetPoint("CENTER", InboxFrame, "BOTTOM", -10, 104)
    collectBtn:SetText("Collect Gold")

    local countText = mailFrame:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    countText:SetPoint("RIGHT", InboxFrame, "TOPRIGHT", -52, -54)

    local function UpdateMailCount()
        local count = GetInboxNumItems()
        countText:SetText(count > 0 and (count .. (count == 1 and " mail" or " mails")) or "Empty")
        if count > 0 and GetTime() >= waitingUntil then
            collectBtn:Enable()
        else
            collectBtn:Disable()
        end
    end

    collectBtn:SetScript("OnClick", function()
        if not addon:IsConnected() then
            addon:Notify("Cannot collect mail: not connected to the server.", "warning", { title = "Mail" })
            return
        end

        -- The server answers with the amount, or says that there is nothing to collect
        addon.protocol:RequestCollectAllMail()
        waitingUntil = GetTime() + 2
        UpdateMailCount()
        addon:DelayedCall(2.1, UpdateMailCount)
    end)

    mailFrame:RegisterEvent("MAIL_INBOX_UPDATE")
    mailFrame:RegisterEvent("MAIL_SHOW")
    mailFrame:SetScript("OnEvent", UpdateMailCount)

    UpdateMailCount()
end

-- ============================================================
-- Module Callbacks
-- ============================================================
function Mail.OnEnable()
    -- The mail window is part of the stock interface in 3.3.5, not a load-on-demand addon
    CreateMailUI()
    mailFrame:Show()
end

function Mail.OnDisable()
    if mailFrame then
        mailFrame:Hide()
    end
end

-- ============================================================
-- Settings Panel Creation
-- ============================================================
function Mail.CreateSettings(parent)
    -- Start with "Mail Enhancements" being enabled/disabled via the main module toggle.
    -- If we add more specific options later (like Open All speed), we can add checkboxes here.
    
    local title = parent:CreateFontString(nil, "ARTWORK", "GameFontNormalLarge")
    title:SetPoint("TOPLEFT", 16, -16)
    title:SetText("Mail Settings")
    
    local desc = parent:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    desc:SetPoint("TOPLEFT", title, "BOTTOMLEFT", 0, -8)
    desc:SetText("Adds a 'Collect Gold' button to the mailbox: takes the money out of all mails at once. Items stay.")
    
    return -50
end

-- ============================================================
-- Register Module
-- ============================================================
addon:RegisterModule("Mail", Mail)
