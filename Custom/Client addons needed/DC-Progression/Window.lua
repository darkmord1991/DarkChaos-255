--[[
    DC-Progression Window.lua
    =========================

    The window every page lives in: the DC leather, a title that follows the page, the portrait
    ring, a status line, and side tabs down the right edge as the spellbook and WoW Forever's
    Legacy window have them. A tab carries a mark while its page has something waiting.

    Built the first time it is opened. A page is built the first time it is shown, into a frame
    that covers the whole window, so a page lays itself out in window coordinates and draws over
    the leather and under the border.
]]

local P = DCProgression
local UI = P.UI

local WINDOW_WIDTH, WINDOW_HEIGHT = 860, 580
local TAB_TOP = 48
local TAB_SPACING = 50
-- Above anything a page nests: the talent tree's nodes sit six levels over the window.
local BORDER_LEVEL = 20

P.WINDOW_WIDTH = WINDOW_WIDTH
P.WINDOW_HEIGHT = WINDOW_HEIGHT

local window

-- A page with an `available` function shows only while it answers true.
function P:IsPageAvailable(id)
    local def = self.pages[id]
    return def ~= nil and (def.available == nil or def.available() == true)
end

-- Available tabs stack from the top without gaps.
local function LayoutTabs()
    local index = 0
    for _, def in ipairs(P.pageOrder) do
        local tab = window.tabs[def.id]
        if P:IsPageAvailable(def.id) then
            index = index + 1
            tab:ClearAllPoints()
            tab:SetPoint("TOPLEFT", window, "TOPRIGHT", -4, -TAB_TOP - (index - 1) * TAB_SPACING)
            tab:Show()
        else
            tab:Hide()
        end
    end
end

local function CreateTab(def, index)
    local tab = CreateFrame("CheckButton", "DCProgressionTab" .. index, window, "SpellBookSkillLineTabTemplate")
    tab:SetPoint("TOPLEFT", window, "TOPRIGHT", -4, -TAB_TOP - (index - 1) * TAB_SPACING)
    tab:SetNormalTexture(UI.IconPath(def.icon))
    tab.tooltip = def.tabTooltip or def.title
    tab.pageId = def.id
    tab:SetScript("OnClick", function(self)
        PlaySound("igCharacterInfoTab")
        P:SelectPage(self.pageId)
    end)

    tab.badge = tab:CreateTexture(nil, "OVERLAY")
    tab.badge:SetTexture(UI.BADGE_TEXTURE)
    tab.badge:SetSize(16, 16)
    tab.badge:SetPoint("TOPRIGHT", tab, "TOPRIGHT", 4, 4)
    tab.badge:Hide()

    tab:Show()
    return tab
end

local function CreateWindow()
    window = CreateFrame("Frame", "DCProgressionFrame", UIParent)
    window:SetSize(WINDOW_WIDTH, WINDOW_HEIGHT)
    window:SetPoint("CENTER", UIParent, "CENTER", 0, 20)
    window:SetFrameStrata("HIGH")
    window:EnableMouse(true)
    window:SetMovable(true)
    window:RegisterForDrag("LeftButton")
    window:SetClampedToScreen(true)
    window:SetScript("OnDragStart", window.StartMoving)
    window:SetScript("OnDragStop", window.StopMovingOrSizing)
    window:Hide()

    -- Closes with Escape, as the stock panels do.
    tinsert(UISpecialFrames, "DCProgressionFrame")

    UI.ApplyLeatherStyle(window)

    local titleBar = window:CreateTexture(nil, "BORDER")
    titleBar:SetPoint("TOPLEFT", window, "TOPLEFT", 12, -12)
    titleBar:SetPoint("BOTTOMRIGHT", window, "TOPRIGHT", -12, -38)
    titleBar:SetTexture(0.15, 0.15, 0.15, 0.5)

    -- Portrait, as DC-Collection wears it: an icon in the tracking ring, drawn over the icon so
    -- that the ring hides its corners. It shows the page's icon.
    window.portrait = window:CreateTexture(nil, "ARTWORK")
    window.portrait:SetSize(30, 30)
    window.portrait:SetPoint("TOPLEFT", window, "TOPLEFT", 21, -20)
    window.portrait:SetTexCoord(0.08, 0.92, 0.08, 0.92)

    local portraitRing = window:CreateTexture(nil, "OVERLAY")
    portraitRing:SetSize(52, 52)
    portraitRing:SetPoint("TOPLEFT", window, "TOPLEFT", 10, -10)
    portraitRing:SetTexture("Interface\\Minimap\\MiniMap-TrackingBorder")
    portraitRing:SetTexCoord(0, 0.50, 0, 0.50)

    window.title = window:CreateFontString(nil, "OVERLAY", "GameFontNormalLarge")
    window.title:SetPoint("TOP", window, "TOP", 0, -17)

    local close = CreateFrame("Button", nil, window, "UIPanelCloseButton")
    close:SetPoint("TOPRIGHT", window, "TOPRIGHT", -5, -5)

    -- What the server said about the last action that did not go through.
    window.status = window:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    window.status:SetPoint("BOTTOM", window, "BOTTOM", 0, 22)
    window.status:SetTextColor(1, 0.3, 0.3)

    -- Pages are children of the window as the border is, at the same level, which leaves their
    -- order to chance. The border goes above every page, as it was above DC-Path's own window;
    -- the tabs tuck their inner edge over it, as they did on the prestige window.
    window.border:SetFrameLevel(window:GetFrameLevel() + BORDER_LEVEL)

    window.pages = {}
    window.tabs = {}
    for index, def in ipairs(P.pageOrder) do
        local tab = CreateTab(def, index)
        tab:SetFrameLevel(window.border:GetFrameLevel() + 1)
        window.tabs[def.id] = tab
    end

    window:SetScript("OnShow", function()
        P:RunOpenHooks()
    end)
end

function P:GetWindow()
    return window
end

-- The page's frame, built on first use. Nil for a page nobody registered.
function P:GetPage(id)
    local def = self.pages[id]
    if not def then
        return nil
    end
    if not window then
        CreateWindow()
    end

    local page = window.pages[id]
    if not page then
        page = CreateFrame("Frame", nil, window)
        page:SetAllPoints(window)
        page:Hide()
        window.pages[id] = page
        def.create(page)
    end
    return page
end

function P:IsOpen()
    return window ~= nil and window:IsShown() and true or false
end

function P:SetStatus(text)
    if window then
        window.status:SetText(text or "")
    end
end

function P:UpdateBadges()
    if not window then
        return
    end
    LayoutTabs()
    for id, tab in pairs(window.tabs) do
        local def = self.pages[id]
        UI.ShowIf(tab.badge, def.badge ~= nil and def.badge() == true)
    end
end

-- Redraws the page on screen and the tab marks. Nothing is drawn while the window is closed;
-- opening it draws.
function P:RefreshWindow()
    if not self:IsOpen() then
        return
    end

    -- A page that stopped being available (the feats once the Path carries them) gives way.
    if not self:IsPageAvailable(self.currentPage) then
        self:SelectPage(self.pageOrder[1].id)
        return
    end

    local def = self.pages[self.currentPage]
    local page = window.pages[self.currentPage]
    if def and page and def.refresh then
        def.refresh(page)
    end
    self:UpdateBadges()
end

function P:SelectPage(id)
    if not self:IsPageAvailable(id) then
        id = self:IsPageAvailable(self.currentPage) and self.currentPage or self.pageOrder[1].id
    end
    local def = self.pages[id]
    if not def then
        return
    end

    local page = self:GetPage(def.id)
    self.currentPage = def.id
    self:GetDB().lastPage = def.id

    for pageId, other in pairs(window.pages) do
        UI.ShowIf(other, pageId == def.id)
    end
    for pageId, tab in pairs(window.tabs) do
        tab:SetChecked(pageId == def.id)
    end

    window.title:SetText(def.title)
    window.portrait:SetTexture(UI.IconPath(def.icon))
    self:SetStatus("")
    self:RefreshWindow()
    return page
end

-- Opens the window on a page: the one named, else the one last shown, else the first.
function P:Open(id)
    if not window then
        CreateWindow()
    end

    id = id or self.currentPage or self:GetDB().lastPage
    if not window:IsShown() then
        window:Show()
    end
    self:SelectPage(id)
end

function P:Close()
    if window then
        window:Hide()
    end
end

-- Closes the window when it already shows that page, otherwise opens it there.
function P:Toggle(id)
    if self:IsOpen() and (id == nil or id == self.currentPage) then
        window:Hide()
    else
        self:Open(id)
    end
end
