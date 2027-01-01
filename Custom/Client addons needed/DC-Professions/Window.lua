--[[
    DC-Professions Window.lua
    =========================

    The window, dressed as the other DC windows are (DC-Progression, DC-Leaderboards): fel leather
    under a dark tint, the dialog border, a portrait in the tracking ring, side tabs down the right
    edge: the overview, and the crafting page (Crafting.lua).

    Built the first time it is opened. A page is built the first time it shows, into a frame that
    covers the window. Nothing is drawn while the window is closed; events only mark it stale.
]]

local P = DCProfessions
local UI = {}
P.UI = UI

local WINDOW_WIDTH, WINDOW_HEIGHT = 760, 540
local TAB_TOP = 48
local TAB_SPACING = 50
local BORDER_LEVEL = 20

P.WINDOW_WIDTH = WINDOW_WIDTH
P.WINDOW_HEIGHT = WINDOW_HEIGHT

UI.BAR_TEXTURE = "Interface\\TargetingFrame\\UI-StatusBar"
UI.BG_FELLEATHER = "Interface\\DC\\Shared\\FelLeather_512.tga"
UI.BG_TINT_ALPHA = 0.60
UI.GOLD = { 1, 0.82, 0 }
UI.WHITE = { 1, 1, 1 }
UI.GREY = { 0.6, 0.6, 0.6 }
UI.GREEN = { 0.25, 1, 0.25 }

-- 3.3.5 has neither Region:SetShown nor Button:SetEnabled.
function UI.ShowIf(region, shown)
    if shown then
        region:Show()
    else
        region:Hide()
    end
end

function UI.SetColor(region, color)
    region:SetTextColor(color[1], color[2], color[3])
end

function UI.ApplyLeatherStyle(window)
    window.bg = window:CreateTexture(nil, "BACKGROUND")
    window.bg:SetAllPoints()
    window.bg:SetTexture(UI.BG_FELLEATHER)

    window.bgTint = window:CreateTexture(nil, "BACKGROUND")
    window.bgTint:SetAllPoints()
    window.bgTint:SetTexture(0, 0, 0, UI.BG_TINT_ALPHA)

    window.border = CreateFrame("Frame", nil, window)
    window.border:SetAllPoints()
    window.border:SetBackdrop({
        edgeFile = "Interface\\DialogFrame\\UI-DialogBox-Border",
        edgeSize = 32,
        insets = { left = 11, right = 12, top = 12, bottom = 11 },
    })
end

-- The tooltip-edged panel cards are drawn on.
function UI.CreatePanel(parent, bgAlpha)
    local frame = CreateFrame("Frame", nil, parent)
    frame:SetBackdrop({
        bgFile = "Interface\\Tooltips\\UI-Tooltip-Background",
        edgeFile = "Interface\\Tooltips\\UI-Tooltip-Border",
        tile = true, tileSize = 16, edgeSize = 16,
        insets = { left = 4, right = 4, top = 4, bottom = 4 },
    })
    frame:SetBackdropColor(0, 0, 0, bgAlpha or 0.55)
    frame:SetBackdropBorderColor(0.5, 0.5, 0.5, 0.9)
    return frame
end

-- An icon without the bevel stock icons carry, on a black edge. Returns the edge to anchor by.
function UI.CreateIcon(parent, size)
    local edge = parent:CreateTexture(nil, "BORDER")
    edge:SetSize(size + 2, size + 2)
    edge:SetTexture(0, 0, 0, 1)

    local icon = parent:CreateTexture(nil, "ARTWORK")
    icon:SetSize(size, size)
    icon:SetPoint("CENTER", edge, "CENTER", 0, 0)
    icon:SetTexCoord(0.08, 0.92, 0.08, 0.92)
    return icon, edge
end

function UI.CreateHeading(parent, text)
    local heading = parent:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    heading:SetText(text)
    UI.SetColor(heading, UI.GOLD)
    return heading
end

-- ============================================================================
-- The kit row: a label, three icons lit for the pieces in the bags, and a count
-- ============================================================================

local KIT_ICON = 18
local UNKNOWN_ICON = "Interface\\Icons\\INV_Misc_QuestionMark"

function UI.ShowKitTooltip(button)
    local def = button.def
    if not def or not (def.kit or def.kitTool) then
        return
    end
    local slot, tier = button.slot, button.tier
    local labels = def.crafting and P.CRAFT_KIT_SLOTS or P.KIT_SLOTS
    GameTooltip:SetOwner(button, "ANCHOR_RIGHT")
    GameTooltip:SetText(P:GetKitName(button.item), 1, 1, 1)
    GameTooltip:AddLine(labels[slot].label .. " (" .. P.KIT_TIERS[tier].name:lower() .. ")",
        UI.GOLD[1], UI.GOLD[2], UI.GOLD[3])
    GameTooltip:AddLine("Works from your bags: " .. P:KitPerk(def, slot, tier), 1, 1, 1, true)
    if def.crafting then
        GameTooltip:AddLine("Only on recipes past Grand Master.", UI.GREY[1], UI.GREY[2], UI.GREY[3], true)
    end
    if button.waiting then
        GameTooltip:AddLine("The " .. P.KIT_TIERS[button.waiting].name:lower() .. " "
            .. P:GetKitName(P:KitPiece(def, slot, button.waiting)) .. " in your bags works from skill "
            .. P:KitSkill(def, button.waiting) .. " on.", UI.GOLD[1], UI.GOLD[2], UI.GOLD[3], true)
    end
    if button.owned then
        GameTooltip:AddLine("In your bags.", UI.GREEN[1], UI.GREEN[2], UI.GREEN[3])
    elseif not def.kit then
        GameTooltip:AddLine(P:KitToolSource(def), UI.GREY[1], UI.GREY[2], UI.GREY[3], true)
    else
        GameTooltip:AddLine("The Artisan Quartermaster in the Jade Forest sells it for " .. P:KitPrice(def, 1) .. ".",
            UI.GREY[1], UI.GREY[2], UI.GREY[3], true)
    end
    if def.kitRare and tier == 1 then
        local rare = def.kitRare[slot]
        GameTooltip:AddLine("The rare " .. P:GetKitName(rare) .. " (" .. P:KitChance(def, slot, 2) .. "%) costs "
            .. P:KitPrice(def, 2) .. ".", UI.GREY[1], UI.GREY[2], UI.GREY[3], true)
    end
    if def.kitEpic and tier < 3 then
        local epic = def.kitEpic[slot]
        GameTooltip:AddLine("The epic " .. P:GetKitName(epic) .. " (" .. P:KitChance(def, slot, 3) .. "%): "
            .. P:KitEpicSource(def, slot), UI.GREY[1], UI.GREY[2], UI.GREY[3], true)
    end
    -- The legendary piece once it is the next step, or the skill for it is there.
    if tier < 4 and (tier == 3 or not def.kitEpic or (button.skill or 0) >= P:KitSkill(def, 4)) then
        GameTooltip:AddLine("The legendary " .. P:GetKitName(def.kitLegendary[slot]) .. " ("
            .. P:KitChance(def, slot, 4) .. "%, from skill " .. P:KitSkill(def, 4) .. "): "
            .. P:KitEpicSource(def, slot, 4), UI.GREY[1], UI.GREY[2], UI.GREY[3], true)
    end
    -- The artifact piece the same way.
    if tier < 5 and (tier == 4 or (button.skill or 0) >= P:KitSkill(def, 5)) then
        GameTooltip:AddLine("The artifact " .. P:GetKitName(def.kitArtifact[slot]) .. " ("
            .. P:KitChance(def, slot, 5) .. "%, from skill " .. P:KitSkill(def, 5) .. "): "
            .. P:KitEpicSource(def, slot, 5), UI.GREY[1], UI.GREY[2], UI.GREY[3], true)
    end
    GameTooltip:Show()
end

-- Builds owner.kitLabel, owner.kitIcons and owner.kitCount, the label's top left at x, y.
function UI.CreateKitRow(owner, x, y)
    owner.kitLabel = owner:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    owner.kitLabel:SetPoint("TOPLEFT", owner, "TOPLEFT", x, y)
    owner.kitLabel:SetText("Kit")

    owner.kitIcons = {}
    for slot = 1, 3 do
        local button = CreateFrame("Button", nil, owner)
        button:SetSize(KIT_ICON, KIT_ICON)
        button:SetPoint("TOPLEFT", owner, "TOPLEFT", x + 26 + (slot - 1) * (KIT_ICON + 6), y + 3)
        button.slot = slot
        button.icon = button:CreateTexture(nil, "ARTWORK")
        button.icon:SetAllPoints()
        button.icon:SetTexCoord(0.08, 0.92, 0.08, 0.92)
        button:SetScript("OnEnter", UI.ShowKitTooltip)
        button:SetScript("OnLeave", GameTooltip_Hide)
        owner.kitIcons[slot] = button
    end

    owner.kitCount = owner:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
end

-- Shows the kit of a profession (nil, or one without a kit, hides the row). Each icon is the piece that
-- counts: the best tier in the bags the skill is enough for, else the uncommon one unlit. A one-piece kit (the
-- capstone tool) shows its tool alone.
function UI.ShowKit(owner, def, skill)
    local shown = def ~= nil and (def.kit ~= nil or def.kitTool ~= nil)
    UI.ShowIf(owner.kitLabel, shown)
    UI.ShowIf(owner.kitCount, shown)
    for _, button in ipairs(owner.kitIcons) do
        UI.ShowIf(button, shown)
    end
    if not shown then
        return
    end

    local pieces = def.kit and #owner.kitIcons or 1
    owner.kitCount:ClearAllPoints()
    owner.kitCount:SetPoint("LEFT", owner.kitIcons[pieces], "RIGHT", 8, 0)
    local owned = 0
    for slot = pieces + 1, #owner.kitIcons do
        owner.kitIcons[slot]:Hide()
    end
    for slot = 1, pieces do
        local button = owner.kitIcons[slot]
        local item, tier, isOwned, waiting = P:BestKitPiece(def, slot, skill)
        button.def, button.item, button.tier, button.owned = def, item, tier, isOwned
        button.skill, button.waiting = skill, waiting
        button.icon:SetTexture(GetItemIcon and GetItemIcon(item) or UNKNOWN_ICON)
        if isOwned then
            owned = owned + 1
            button.icon:SetVertexColor(1, 1, 1)
            button:SetAlpha(1)
        else
            button.icon:SetVertexColor(0.4, 0.4, 0.4)
            button:SetAlpha(0.6)
        end
    end
    owner.kitCount:SetText(owned .. "/" .. pieces .. " in your bags")
end

local window

local function CreateTab(def, index)
    local tab = CreateFrame("CheckButton", "DCProfessionsTab" .. index, window, "SpellBookSkillLineTabTemplate")
    tab:SetPoint("TOPLEFT", window, "TOPRIGHT", -4, -TAB_TOP - (index - 1) * TAB_SPACING)
    tab:SetNormalTexture(def.icon)
    tab.tooltip = def.title
    tab.pageId = def.id
    tab:SetScript("OnClick", function(self)
        PlaySound("igCharacterInfoTab")
        P:SelectPage(self.pageId)
    end)
    tab:Show()
    return tab
end

local function CreateWindow()
    window = CreateFrame("Frame", "DCProfessionsFrame", UIParent)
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
    tinsert(UISpecialFrames, "DCProfessionsFrame")

    UI.ApplyLeatherStyle(window)

    local titleBar = window:CreateTexture(nil, "BORDER")
    titleBar:SetPoint("TOPLEFT", window, "TOPLEFT", 12, -12)
    titleBar:SetPoint("BOTTOMRIGHT", window, "TOPRIGHT", -12, -38)
    titleBar:SetTexture(0.15, 0.15, 0.15, 0.5)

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

    window.border:SetFrameLevel(window:GetFrameLevel() + BORDER_LEVEL)

    window.pages = {}
    window.tabs = {}
    for index, def in ipairs(P.pageOrder) do
        local tab = CreateTab(def, index)
        tab:SetFrameLevel(window.border:GetFrameLevel() + 1)
        window.tabs[def.id] = tab
    end

    -- Events in a burst mark the window stale; it redraws once, on its next frame.
    window:SetScript("OnUpdate", function()
        if P.stale then
            P.stale = false
            P:RefreshWindow()
        end
    end)
    window:SetScript("OnShow", function()
        P.stale = true
        P:RequestStatus()
    end)
    -- Closing the window (Escape, the close button) closes a trade skill the crafting page holds.
    window:SetScript("OnHide", function()
        if P.OnWindowHidden then
            P:OnWindowHidden()
        end
    end)
end

function P:GetWindow()
    return window
end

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
    return window ~= nil and not not window:IsShown()
end

function P:RequestRefresh()
    if self:IsOpen() then
        self.stale = true
    end
end

function P:RefreshWindow()
    if not self:IsOpen() then
        return
    end
    local def = self.pages[self.currentPage]
    local page = window.pages[self.currentPage]
    if def and page and def.refresh then
        def.refresh(page)
    end
end

function P:SelectPage(id)
    local def = self.pages[id] or self.pageOrder[1]
    if not def then
        return
    end
    local page = self:GetPage(def.id)
    self.currentPage = def.id
    for pageId, other in pairs(window.pages) do
        UI.ShowIf(other, pageId == def.id)
    end
    for pageId, tab in pairs(window.tabs) do
        tab:SetChecked(pageId == def.id)
    end
    window.title:SetText(def.title)
    window.portrait:SetTexture(def.icon)
    self:RefreshWindow()
    return page
end

function P:Open(id)
    if not window then
        CreateWindow()
    end
    if not window:IsShown() then
        window:Show()
    end
    self:SelectPage(id or self.currentPage)
end

function P:Close()
    if window then
        window:Hide()
    end
end

function P:Toggle(id)
    if self:IsOpen() and (id == nil or id == self.currentPage) then
        window:Hide()
    else
        self:Open(id)
    end
end
