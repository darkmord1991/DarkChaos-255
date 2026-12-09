--[[
    DC-Progression Prestige\Feats.lua
    =================================

    Feats: the achievements that pay prestige talent points, counted once per account however
    many characters earned them. The server calls them challenges (world table
    dc_prestige_talent_challenges); this page names them feats so they are not taken for the
    Challenge Modes or the Iron, Speed and Solo prestige challenges.

    A feat earned since the page was last looked at is marked NEW, and its category and the tab
    carry the "something new" mark until the category has been shown.

    Servers since the feats moved into the Path of Chaos book list them there, as tasks that pay
    talent points, and the page steps aside: it shows only while the book carries none.
]]

local P = DCProgression
local UI = P.UI
local PT = P.Prestige

local CONTENT_WIDTH = PT.CONTENT_WIDTH
local CONTENT_HEIGHT = PT.CONTENT_HEIGHT
local CATEGORY_WIDTH = 190
local ROW_HEIGHT = 46

local ShowIf = UI.ShowIf

local content

local function CreatePage(page)
    content = CreateFrame("Frame", nil, page)
    content:SetPoint("TOPLEFT", page, "TOPLEFT", PT.CONTENT_LEFT, PT.CONTENT_TOP)
    content:SetSize(CONTENT_WIDTH, CONTENT_HEIGHT)
    page.content = content

    local summary = UI.CreatePanel(content, 0.5)
    summary:SetSize(CONTENT_WIDTH, 50)
    summary:SetPoint("TOPLEFT")
    summary.text = summary:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    summary.text:SetPoint("TOPLEFT", 12, -10)

    summary.bar = CreateFrame("StatusBar", nil, summary)
    summary.bar:SetSize(CONTENT_WIDTH - 24, 10)
    summary.bar:SetPoint("BOTTOMLEFT", 12, 9)
    summary.bar:SetStatusBarTexture(UI.BAR_TEXTURE)
    summary.bar:SetStatusBarColor(0.9, 0.7, 0.1)
    summary.bar.bg = summary.bar:CreateTexture(nil, "BACKGROUND")
    summary.bar.bg:SetAllPoints()
    summary.bar.bg:SetTexture(0, 0, 0, 0.6)
    content.summary = summary

    local categories = UI.CreatePanel(content, 0.45)
    categories:SetSize(CATEGORY_WIDTH, CONTENT_HEIGHT - 60)
    categories:SetPoint("TOPLEFT", 0, -60)
    content.categories = categories
    content.categoryButtons = {}

    local listFrame = UI.CreatePanel(content, 0.45)
    listFrame:SetSize(CONTENT_WIDTH - CATEGORY_WIDTH - 10, CONTENT_HEIGHT - 60)
    listFrame:SetPoint("TOPLEFT", CATEGORY_WIDTH + 10, -60)

    local scroll = CreateFrame("ScrollFrame", "DCProgressionFeatScroll", listFrame, "UIPanelScrollFrameTemplate")
    scroll:SetPoint("TOPLEFT", 8, -8)
    scroll:SetPoint("BOTTOMRIGHT", -28, 8)
    local child = CreateFrame("Frame", nil, scroll)
    child:SetSize(listFrame:GetWidth() - 40, 10)
    scroll:SetScrollChild(child)
    content.scroll = scroll
    content.scrollChild = child
    content.rows = {}
end

local function GetCategoryButton(index)
    local buttons = content.categoryButtons
    local button = buttons[index]
    if button then
        return button
    end

    button = CreateFrame("Button", nil, content.categories)
    button:SetSize(CATEGORY_WIDTH - 16, 26)
    button:SetPoint("TOPLEFT", 8, -8 - (index - 1) * 28)
    button:SetHighlightTexture("Interface\\QuestFrame\\UI-QuestTitleHighlight", "ADD")

    button.selected = button:CreateTexture(nil, "BACKGROUND")
    button.selected:SetAllPoints()
    button.selected:SetTexture(1, 0.82, 0, 0.18)

    button.text = button:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    button.text:SetPoint("LEFT", 8, 0)

    button.count = button:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    button.count:SetPoint("RIGHT", -8, 0)

    button.badge = button:CreateTexture(nil, "OVERLAY")
    button.badge:SetTexture(UI.BADGE_TEXTURE)
    button.badge:SetSize(14, 14)
    button.badge:SetPoint("RIGHT", button.count, "LEFT", -4, 0)
    button.badge:Hide()

    button:SetScript("OnClick", function(self)
        PT.selectedCategory = self.category and self.category.name
        P:RefreshWindow()
    end)

    buttons[index] = button
    return button
end

local function GetRow(index)
    local row = content.rows[index]
    if row then
        return row
    end

    local child = content.scrollChild
    row = CreateFrame("Button", nil, child)
    row:SetSize(child:GetWidth(), ROW_HEIGHT - 4)
    row:SetPoint("TOPLEFT", 0, -(index - 1) * ROW_HEIGHT)
    row:SetHighlightTexture("Interface\\QuestFrame\\UI-QuestTitleHighlight", "ADD")

    row.bg = row:CreateTexture(nil, "BACKGROUND")
    row.bg:SetAllPoints()

    row.icon = row:CreateTexture(nil, "ARTWORK")
    row.icon:SetSize(36, 36)
    row.icon:SetPoint("LEFT", 4, 0)

    row.check = row:CreateTexture(nil, "OVERLAY")
    row.check:SetTexture(UI.READY_TEXTURE)
    row.check:SetSize(18, 18)
    row.check:SetPoint("BOTTOMRIGHT", row.icon, "BOTTOMRIGHT", 4, -4)

    row.name = row:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    row.name:SetPoint("TOPLEFT", row.icon, "TOPRIGHT", 8, -2)
    row.name:SetJustifyH("LEFT")

    row.desc = row:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    row.desc:SetPoint("TOPLEFT", row.name, "BOTTOMLEFT", 0, -3)
    row.desc:SetWidth(row:GetWidth() - 140)
    row.desc:SetJustifyH("LEFT")

    row.points = row:CreateFontString(nil, "OVERLAY", "GameFontNormalLarge")
    row.points:SetPoint("RIGHT", -12, 0)

    row.newBadge = row:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    row.newBadge:SetPoint("RIGHT", row.points, "LEFT", -10, 0)
    row.newBadge:SetText("NEW")
    row.newBadge:SetTextColor(0.3, 1, 0.3)

    row:SetScript("OnEnter", function(self)
        if not self.featId then
            return
        end
        local link = GetAchievementLink(self.featId)
        if link then
            GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
            GameTooltip:SetHyperlink(link)
            GameTooltip:AddLine(" ")
            GameTooltip:AddLine("Shift-click to link in chat", 0.6, 0.6, 0.6)
            GameTooltip:Show()
        end
    end)
    row:SetScript("OnLeave", function()
        GameTooltip:Hide()
    end)
    row:SetScript("OnClick", function(self)
        if self.featId and IsModifiedClick("CHATLINK") then
            local link = GetAchievementLink(self.featId)
            if link then
                ChatEdit_InsertLink(link)
            end
        end
    end)

    content.rows[index] = row
    return row
end

local function Draw()
    local c = PT.challenges

    local earned, available = 0, 0
    for _, item in ipairs(c.list) do
        available = available + item.points
        if item.completed then
            earned = earned + item.points
        end
    end

    if not c.loaded then
        content.summary.text:SetText("Loading...")
    else
        content.summary.text:SetText(string.format(
            "Feat points: |cff54ff9a%d|r / %d    Prestige level points: %d    |cffffd100Account total: %d|r",
            earned, available, PT.state.prestigePoints, earned + PT.state.prestigePoints))
    end
    content.summary.bar:SetMinMaxValues(0, math.max(available, 1))
    content.summary.bar:SetValue(earned)

    -- Category list.
    if not PT.selectedCategory and c.categories[1] then
        PT.selectedCategory = c.categories[1].name
    end

    local selected
    for i, category in ipairs(c.categories) do
        local button = GetCategoryButton(i)
        button.category = category
        local done = 0
        for _, item in ipairs(category.items) do
            if item.completed then
                done = done + 1
            end
        end
        button.text:SetText(category.name)
        button.count:SetText(string.format("%d/%d", done, #category.items))
        ShowIf(button.selected, category.name == PT.selectedCategory)
        -- The category on screen is not marked: its rows say NEW, and showing them clears it.
        ShowIf(button.badge, category.name ~= PT.selectedCategory and PT:HasUnviewed(category))
        button:Show()
        if category.name == PT.selectedCategory then
            selected = category
        end
    end
    for i = #c.categories + 1, #content.categoryButtons do
        content.categoryButtons[i]:Hide()
    end

    -- Feat rows of the selected category.
    local items = selected and selected.items or {}
    for i, item in ipairs(items) do
        local row = GetRow(i)
        row.featId = item.id

        local _, name, _, _, _, _, _, description, _, icon = GetAchievementInfo(item.id)
        row.icon:SetTexture(UI.IconPath(icon))
        row.name:SetText(name or ("Achievement #" .. item.id))
        row.desc:SetText(description or "")
        row.points:SetText("+" .. item.points)
        ShowIf(row.check, item.completed)
        ShowIf(row.newBadge, PT:IsUnviewed(item.id))

        if item.completed then
            row.bg:SetTexture(0.1, 0.35, 0.1, 0.35)
            row.icon:SetDesaturated(nil)
            row.name:SetTextColor(1, 0.82, 0)
            row.points:SetTextColor(0.33, 1, 0.6)
        else
            row.bg:SetTexture(0.1, 0.1, 0.1, 0.35)
            row.icon:SetDesaturated(1)
            row.name:SetTextColor(0.7, 0.7, 0.7)
            row.points:SetTextColor(0.6, 0.6, 0.6)
        end
        row:Show()
    end
    for i = #items + 1, #content.rows do
        content.rows[i]:Hide()
    end
    content.scrollChild:SetHeight(math.max(#items * ROW_HEIGHT, 10))

    -- Viewing a category clears its "new" marks, after this draw showed them.
    if selected then
        PT:MarkCategoryViewed(selected)
    end
end

P:RegisterPage({
    id = "feats",
    order = 5,
    title = "Prestige Feats",
    tabTooltip = "Prestige Feats",
    icon = "Achievement_Quests_Completed_08",
    create = CreatePage,
    refresh = Draw,
    badge = function()
        return PT:HasUnviewed(nil)
    end,
    available = function()
        return not DCPath:CarriesTalentPoints()
    end,
})
