--[[
    DC-Progression Toast.lua
    ========================

    The one toast the window's parts share: a finished Path of Chaos task, a prestige feat.
    Clicking it opens the window on the page it came from. A newer toast replaces the one on
    screen.
]]

local P = DCProgression
local UI = P.UI

P.TOAST_SECONDS = 5

local toast

local function CreateToast()
    toast = CreateFrame("Button", "DCProgressionToast", UIParent)
    toast:SetSize(300, 64)
    toast:SetPoint("TOP", UIParent, "TOP", 0, -120)
    toast:SetFrameStrata("DIALOG")
    -- The small DC panel, as DC-QOS draws its quest popups: leather under a thin gold edge.
    toast:SetBackdrop({
        bgFile = UI.BG_FELLEATHER,
        edgeFile = "Interface\\Tooltips\\UI-Tooltip-Border",
        edgeSize = 14,
        insets = { left = 3, right = 3, top = 3, bottom = 3 },
    })
    toast:SetBackdropColor(0.4, 0.4, 0.4, 0.96)
    toast:SetBackdropBorderColor(0.92, 0.74, 0.24, 0.9)
    toast:Hide()

    local iconEdge
    toast.icon, iconEdge = UI.CreateIcon(toast, 40)
    iconEdge:SetPoint("LEFT", toast, "LEFT", 11, 0)

    toast.title = toast:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    toast.title:SetPoint("TOPLEFT", iconEdge, "TOPRIGHT", 8, -3)
    toast.title:SetSize(230, UI.SMALL_LINE_HEIGHT)
    toast.title:SetJustifyH("LEFT")

    toast.text = toast:CreateFontString(nil, "OVERLAY", "GameFontHighlight")
    toast.text:SetPoint("BOTTOMLEFT", iconEdge, "BOTTOMRIGHT", 8, 4)
    toast.text:SetSize(230, UI.NAME_HEIGHT)
    toast.text:SetJustifyH("LEFT")

    toast:SetScript("OnClick", function(self)
        self:Hide()
        if self.pageId and not (P:IsOpen() and P.currentPage == self.pageId) then
            P:Open(self.pageId)
        end
    end)

    toast:SetScript("OnUpdate", function(self, elapsed)
        self.remaining = self.remaining - elapsed
        if self.remaining <= 0 then
            self:Hide()
        end
    end)
end

-- pageId: the page a click on the toast opens.
function P:ShowToast(title, text, icon, pageId)
    if not toast then
        CreateToast()
    end

    toast.icon:SetTexture(UI.IconPath(icon))
    toast.title:SetText(title)
    toast.text:SetText(text)
    toast.pageId = pageId
    toast.remaining = self.TOAST_SECONDS
    toast:Show()

    PlaySound("igQuestListComplete")
end
