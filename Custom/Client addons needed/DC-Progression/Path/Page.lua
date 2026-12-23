--[[
    DC-Progression Path\Page.lua
    ============================

    The Path of Chaos page: categories on the left, the selected category's tasks on the right,
    the Shop Points balance and overall progress above them. Rows are pooled, so moving between
    categories allocates nothing once each has been seen.

    The page covers the whole window and is laid out in window coordinates; the title bar, the
    portrait and the tabs are the window's.
]]

local P = DCProgression
local UI = P.UI
local Path = DCPath

local WINDOW_WIDTH = P.WINDOW_WIDTH
-- Clear of the dialog border, which is 32 wide and draws about 12 of that.
local MARGIN = 18
local LEFT_WIDTH = 224
local PANEL_LEFT = MARGIN + LEFT_WIDTH + 12
local SCROLLBAR_WIDTH = 26
local LIST_WIDTH = WINDOW_WIDTH - PANEL_LEFT - MARGIN - SCROLLBAR_WIDTH
local HEADER_BOTTOM = 68
local CATEGORY_TOP = 90
local CATEGORY_WIDTH = LEFT_WIDTH - 8
-- Shrinks when the book has more categories than fit; the window's border is 18 at the bottom.
local CATEGORY_HEIGHT = 50
local CATEGORY_AREA = P.WINDOW_HEIGHT - CATEGORY_TOP - 18
local CATEGORY_GAP = 2
local CATEGORY_TEXT_LEFT = 46
local ROW_HEIGHT = 70
local ROW_GAP = 4
local ROW_TEXT_LEFT = 66
-- Task text stops short of the reward and the Claim button. The book's longest description
-- measures 384 in the client's font, and one line is all a row has.
local ROW_TEXT_WIDTH = LIST_WIDTH - ROW_TEXT_LEFT - 94
local NAME_HEIGHT = UI.NAME_HEIGHT
local SMALL_LINE_HEIGHT = UI.SMALL_LINE_HEIGHT

local POINTS_ICON = "INV_Misc_Coin_16"

local GOLD, WHITE, GREY, FEL_GREEN = UI.GOLD, UI.WHITE, UI.GREY, UI.FEL_GREEN
local SetColor, IconPath, FormatNumber = UI.SetColor, UI.IconPath, UI.FormatNumber

local page
local selectedCategory

-- ============================================================================
-- Task rows
-- ============================================================================

-- Prestige talent points wear the prestige purple.
local TALENT_COLOR = { 0.78, 0.55, 1 }

local function RewardText(task)
    local parts = {}
    if (task.points or 0) > 0 then
        parts[#parts + 1] = FormatNumber(task.points) .. " pts"
    end
    if task.itemId then
        parts[#parts + 1] = "item"
    end
    if task.collectionType then
        parts[#parts + 1] = "collectible"
    end
    return table.concat(parts, " + ")
end

local function TalentText(task)
    local talent = task.talentPoints or 0
    if talent <= 0 then
        return ""
    end
    return ("+%d talent %s"):format(talent, talent == 1 and "pt" or "pts")
end

local function ShowRowTooltip(row)
    local task = row.task
    if not task then
        return
    end

    GameTooltip:SetOwner(row, "ANCHOR_RIGHT")
    GameTooltip:AddLine(task.name, 1, 0.82, 0)
    GameTooltip:AddLine(task.description, 1, 1, 1, true)

    local talent = task.talentPoints or 0
    if talent > 0 then
        GameTooltip:AddLine(("Adds %d prestige talent %s to your account as it completes."):format(
            talent, talent == 1 and "point" or "points"), TALENT_COLOR[1], TALENT_COLOR[2], TALENT_COLOR[3], true)
    end

    if Path:IsLocked(task) then
        local prev = Path.taskById[task.prev]
        GameTooltip:AddLine("Requires: " .. prev.name, 1, 0.3, 0.3, true)
    end

    GameTooltip:Show()
end

local function CreateRow(index)
    local row = CreateFrame("Frame", nil, page.listChild)
    row:SetSize(LIST_WIDTH, ROW_HEIGHT)
    row:SetPoint("TOPLEFT", page.listChild, "TOPLEFT", 0, -((index - 1) * (ROW_HEIGHT + ROW_GAP)))
    row:EnableMouse(true)
    row:SetScript("OnEnter", function(self)
        self.hover:Show()
        ShowRowTooltip(self)
    end)
    row:SetScript("OnLeave", function(self)
        self.hover:Hide()
        GameTooltip:Hide()
    end)

    row.background = row:CreateTexture(nil, "BACKGROUND")
    row.background:SetAllPoints()

    -- A warm wash on a row with something to collect.
    row.glow = row:CreateTexture(nil, "BORDER")
    row.glow:SetAllPoints()
    row.glow:SetTexture(GOLD[1], GOLD[2], GOLD[3], 0.10)
    row.glow:SetBlendMode("ADD")

    row.hover = row:CreateTexture(nil, "BORDER")
    row.hover:SetAllPoints()
    row.hover:SetTexture(1, 1, 1, 0.05)
    row.hover:Hide()

    -- The state stripe DC-Collection's toasts wear down their left edge.
    row.stripe = row:CreateTexture(nil, "ARTWORK")
    row.stripe:SetPoint("TOPLEFT", row, "TOPLEFT", 0, 0)
    row.stripe:SetPoint("BOTTOMRIGHT", row, "BOTTOMLEFT", 3, 0)

    local iconEdge
    row.icon, iconEdge = UI.CreateIcon(row, 46)
    iconEdge:SetPoint("LEFT", row, "LEFT", 10, 0)

    row.name = row:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    row.name:SetPoint("TOPLEFT", row, "TOPLEFT", ROW_TEXT_LEFT, -8)
    row.name:SetSize(ROW_TEXT_WIDTH, NAME_HEIGHT)
    row.name:SetJustifyH("LEFT")

    row.description = row:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    row.description:SetPoint("TOPLEFT", row.name, "BOTTOMLEFT", 0, -1)
    row.description:SetSize(ROW_TEXT_WIDTH, SMALL_LINE_HEIGHT)
    row.description:SetJustifyH("LEFT")

    row.bar = UI.CreateProgressBar(row)
    row.bar:SetSize(ROW_TEXT_WIDTH, 12)
    row.bar:SetPoint("BOTTOMLEFT", row, "BOTTOMLEFT", ROW_TEXT_LEFT, 10)
    row.barText = row.bar.text

    row.reward = row:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    row.reward:SetPoint("TOPRIGHT", row, "TOPRIGHT", -12, -10)
    row.reward:SetJustifyH("RIGHT")

    -- Talent points under the Shop Points, beside the description's tail.
    row.talent = row:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    row.talent:SetPoint("TOPRIGHT", row.reward, "BOTTOMRIGHT", 0, -2)
    row.talent:SetJustifyH("RIGHT")
    SetColor(row.talent, TALENT_COLOR)

    row.claim = CreateFrame("Button", nil, row, "UIPanelButtonTemplate")
    row.claim:SetSize(78, 22)
    row.claim:SetPoint("BOTTOMRIGHT", row, "BOTTOMRIGHT", -10, 8)
    row.claim:SetText("Claim")
    row.claim:SetScript("OnClick", function(button)
        if row.task then
            button:Disable()
            Path:Claim(row.task.id)
        end
    end)

    row.status = row:CreateFontString(nil, "OVERLAY", "GameFontDisableSmall")
    row.status:SetPoint("BOTTOMRIGHT", row, "BOTTOMRIGHT", -12, 10)
    row.status:SetJustifyH("RIGHT")

    row.check = row:CreateTexture(nil, "OVERLAY")
    row.check:SetSize(16, 16)
    row.check:SetPoint("RIGHT", row.status, "LEFT", -3, 0)
    row.check:SetTexture(UI.READY_TEXTURE)

    return row
end

local function UpdateRow(row, task)
    row.task = task

    local claimed = Path:IsClaimed(task.id)
    local completed = Path:IsCompleted(task.id)
    local locked = Path:IsLocked(task)
    local canClaim = Path:CanClaim(task)
    local progress, target = Path:GetProgress(task)

    row.icon:SetTexture(IconPath(task.icon))
    row.icon:SetDesaturated(locked and 1 or nil)
    row.name:SetText(task.name)
    row.description:SetText(task.description)

    -- A task that pays only talent points shows them on the top line.
    local reward, talent = RewardText(task), TalentText(task)
    if reward == "" then
        row.reward:SetText(talent)
        SetColor(row.reward, TALENT_COLOR)
        row.talent:SetText("")
    else
        row.reward:SetText(reward)
        SetColor(row.reward, GOLD)
        row.talent:SetText(talent)
    end

    SetColor(row.name, locked and GREY or GOLD)
    SetColor(row.description, locked and GREY or WHITE)

    local barColor = completed and FEL_GREEN or GOLD
    row.bar:SetMinMaxValues(0, target)
    row.bar:SetValue(progress)
    row.bar:SetStatusBarColor(barColor[1], barColor[2], barColor[3])
    row.barText:SetText(("%s / %s"):format(FormatNumber(progress), FormatNumber(target)))

    row.claim:Hide()
    row.check:Hide()
    row.glow:Hide()
    row.stripe:Hide()
    row.status:SetText("")

    if canClaim then
        row.background:SetTexture(0, 0, 0, 0.45)
        row.glow:Show()
        row.stripe:SetTexture(GOLD[1], GOLD[2], GOLD[3], 1)
        row.stripe:Show()
        row.claim:Show()
        row.claim:Enable()
    elseif claimed then
        row.background:SetTexture(0.04, 0.16, 0.04, 0.55)
        row.stripe:SetTexture(FEL_GREEN[1], FEL_GREEN[2], FEL_GREEN[3], 1)
        row.stripe:Show()
        row.check:Show()
        -- Nothing was there to collect: its talent points counted as it completed.
        row.status:SetText(Path:HasClaimable(task) and "Collected" or "Complete")
    else
        row.background:SetTexture(0, 0, 0, 0.45)
        if locked then
            row.status:SetText("Locked")
        end
    end

    row:Show()
end

local function DrawTasks()
    local tasks = Path.tasksByCategory[selectedCategory] or {}

    for index, task in ipairs(tasks) do
        local row = page.rows[index]
        if not row then
            row = CreateRow(index)
            page.rows[index] = row
        end
        UpdateRow(row, task)
    end

    for index = #tasks + 1, #page.rows do
        page.rows[index].task = nil
        page.rows[index]:Hide()
    end

    page.listChild:SetHeight(math.max(1, #tasks * (ROW_HEIGHT + ROW_GAP)))
end

-- ============================================================================
-- Category buttons
-- ============================================================================

local function SelectCategory(categoryId)
    selectedCategory = categoryId
    page.list:SetVerticalScroll(0)
    P:RefreshWindow()
end

local function CreateCategoryButton()
    local button = CreateFrame("Button", nil, page)
    button.background = button:CreateTexture(nil, "BACKGROUND")
    button.background:SetAllPoints()

    button.highlight = button:CreateTexture(nil, "HIGHLIGHT")
    button.highlight:SetAllPoints()
    button.highlight:SetTexture(1, 1, 1, 0.08)

    button.icon, button.iconEdge = UI.CreateIcon(button, 32)
    button.iconEdge:SetPoint("LEFT", button, "LEFT", 5, 0)

    button.name = button:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    button.name:SetSize(CATEGORY_WIDTH - CATEGORY_TEXT_LEFT - 8, NAME_HEIGHT)
    button.name:SetJustifyH("LEFT")

    button.count = button:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")

    button.pending = button:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    button.pending:SetJustifyH("RIGHT")

    button:SetScript("OnClick", function(self)
        SelectCategory(self.categoryId)
    end)

    return button
end

local function PlaceCategoryButton(button, index, height)
    if button.height == height then
        return
    end
    button.height = height
    -- The two text lines keep 8 and 9 to the edges at full height and move in with it.
    local inset = math.max(1, 8 - math.ceil((CATEGORY_HEIGHT - height) / 2))
    button:SetSize(CATEGORY_WIDTH, height)
    button:ClearAllPoints()
    button:SetPoint("TOPLEFT", page, "TOPLEFT", MARGIN + 4, -CATEGORY_TOP - (index - 1) * (height + CATEGORY_GAP))
    button.name:ClearAllPoints()
    button.name:SetPoint("TOPLEFT", button, "TOPLEFT", CATEGORY_TEXT_LEFT, -inset)
    button.count:ClearAllPoints()
    button.count:SetPoint("BOTTOMLEFT", button, "BOTTOMLEFT", CATEGORY_TEXT_LEFT, inset + 1)
    button.pending:ClearAllPoints()
    button.pending:SetPoint("BOTTOMRIGHT", button, "BOTTOMRIGHT", -8, inset + 1)
end

local function DrawCategories()
    local height = math.min(CATEGORY_HEIGHT,
        math.floor(CATEGORY_AREA / math.max(1, #Path.categories)) - CATEGORY_GAP)
    for index, category in ipairs(Path.categories) do
        local button = page.categoryButtons[index]
        if not button then
            button = CreateCategoryButton()
            page.categoryButtons[index] = button
        end
        PlaceCategoryButton(button, index, height)

        local claimed, total, claimable = Path:GetCategoryProgress(category.id)
        button.categoryId = category.id
        button.icon:SetTexture(IconPath(category.icon))
        button.name:SetText(category.name)
        button.count:SetText(("%d / %d"):format(claimed, total))
        button.pending:SetText(claimable > 0 and (claimable .. " to claim") or "")

        if category.id == selectedCategory then
            button.background:SetTexture(0.3, 0.5, 0.3, 0.8)
        else
            button.background:SetTexture(0.2, 0.2, 0.2, 0.8)
        end

        button:Show()
    end

    for index = #Path.categories + 1, #page.categoryButtons do
        page.categoryButtons[index]:Hide()
    end
end

-- ============================================================================
-- The page
-- ============================================================================

local function OpenShop()
    local collection = rawget(_G, "DCCollection")
    if collection and type(collection.ShowMainFrame) == "function" then
        collection:ShowMainFrame()
        if type(collection.SelectTab) == "function" then
            collection:SelectTab("shop")
        end
    else
        Path.Print("The Collection addon is not loaded.")
    end
end

local function CreatePage(frame)
    page = frame
    page.rows = {}
    page.categoryButtons = {}

    local sidebar = page:CreateTexture(nil, "BORDER")
    sidebar:SetPoint("TOPLEFT", page, "TOPLEFT", MARGIN, -HEADER_BOTTOM)
    sidebar:SetPoint("BOTTOMRIGHT", page, "BOTTOMLEFT", MARGIN + LEFT_WIDTH, 14)
    sidebar:SetTexture(0, 0, 0, 0.3)

    -- Overall progress, beside the portrait.
    page.total = UI.CreateProgressBar(page)
    page.total:SetSize(MARGIN + LEFT_WIDTH - 70, 16)
    page.total:SetPoint("TOPLEFT", page, "TOPLEFT", 70, -45)
    page.total:SetStatusBarColor(GOLD[1], GOLD[2], GOLD[3])
    page.totalText = page.total.text

    -- Shop Points
    local pointsIcon, pointsEdge = UI.CreateIcon(page, 20)
    pointsEdge:SetPoint("TOPLEFT", page, "TOPLEFT", PANEL_LEFT, -44)
    pointsIcon:SetTexture(IconPath(POINTS_ICON))

    page.points = page:CreateFontString(nil, "OVERLAY", "GameFontHighlight")
    page.points:SetPoint("LEFT", pointsEdge, "RIGHT", 6, 0)

    page.shopButton = CreateFrame("Button", nil, page, "UIPanelButtonTemplate")
    page.shopButton:SetSize(96, 22)
    page.shopButton:SetPoint("TOPRIGHT", page, "TOPRIGHT", -MARGIN, -43)
    page.shopButton:SetText("Open Shop")
    page.shopButton:SetScript("OnClick", OpenShop)

    page.claimAll = CreateFrame("Button", nil, page, "UIPanelButtonTemplate")
    page.claimAll:SetSize(96, 22)
    page.claimAll:SetPoint("RIGHT", page.shopButton, "LEFT", -6, 0)
    page.claimAll:SetText("Claim All")
    page.claimAll:SetScript("OnClick", function(button)
        button:Disable()
        Path:ClaimAll()
    end)

    local categoriesTitle = page:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    categoriesTitle:SetPoint("TOP", page, "TOPLEFT", MARGIN + LEFT_WIDTH / 2, -73)
    categoriesTitle:SetText("Categories")

    -- Selected category
    page.categoryName = page:CreateFontString(nil, "OVERLAY", "GameFontNormalLarge")
    page.categoryName:SetPoint("TOPLEFT", page, "TOPLEFT", PANEL_LEFT, -72)

    page.categoryDescription = page:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    page.categoryDescription:SetPoint("TOPLEFT", page.categoryName, "BOTTOMLEFT", 0, -3)

    local rule = page:CreateTexture(nil, "ARTWORK")
    rule:SetPoint("TOPLEFT", page, "TOPLEFT", PANEL_LEFT, -107)
    rule:SetPoint("BOTTOMRIGHT", page, "TOPRIGHT", -MARGIN, -108)
    rule:SetTexture(GOLD[1], GOLD[2], GOLD[3], 0.35)

    page.list = CreateFrame("ScrollFrame", "DCPathTaskList", page, "UIPanelScrollFrameTemplate")
    page.list:SetPoint("TOPLEFT", page, "TOPLEFT", PANEL_LEFT, -112)
    page.list:SetPoint("BOTTOMRIGHT", page, "BOTTOMRIGHT", -(MARGIN + SCROLLBAR_WIDTH), 14)

    page.listChild = CreateFrame("Frame", nil, page.list)
    page.listChild:SetSize(LIST_WIDTH, 1)
    page.list:SetScrollChild(page.listChild)

    page.empty = page:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    page.empty:SetPoint("CENTER", page.list, "CENTER", 0, 0)
    page.empty:SetWidth(LIST_WIDTH - 40)
end

local function DrawEmpty()
    local message
    if not Path.enabled then
        message = "The Path of Chaos is not available on this server right now."
    elseif #Path.tasks == 0 then
        message = "Loading the Path of Chaos..."
    end

    page.empty:SetText(message or "")
    UI.ShowIf(page.empty, message ~= nil)
    return message ~= nil
end

-- Opens on the first category with something to collect, or the first of all.
local function DefaultCategory()
    for _, category in ipairs(Path.categories) do
        local _, _, claimable = Path:GetCategoryProgress(category.id)
        if claimable > 0 then
            return category.id
        end
    end
    return Path.categories[1] and Path.categories[1].id
end

local function SelectedCategoryExists()
    for _, category in ipairs(Path.categories) do
        if category.id == selectedCategory then
            return category
        end
    end
    return nil
end

local function Draw()
    DrawEmpty()

    if not SelectedCategoryExists() then
        selectedCategory = DefaultCategory()
    end

    local claimed, total, claimable = Path:GetTotals()
    page.total:SetMinMaxValues(0, math.max(total, 1))
    page.total:SetValue(claimed)
    page.totalText:SetText(("%d / %d"):format(claimed, total))
    page.points:SetText(FormatNumber(Path.points) .. " Shop Points")
    UI.EnableIf(page.claimAll, claimable > 0)

    local category = SelectedCategoryExists()
    page.categoryName:SetText(category and category.name or "")
    page.categoryDescription:SetText(category and category.description or "")

    DrawCategories()
    DrawTasks()
end

-- Opens the window on the Path with that category selected, as the overview's task rows do.
function Path:ShowCategory(categoryId)
    selectedCategory = categoryId
    if page then
        page.list:SetVerticalScroll(0)
    end
    P:Open("path")
end

P:RegisterPage({
    id = "path",
    order = 2,
    title = "Path of Chaos",
    tabTooltip = "Path of Chaos",
    icon = "Spell_Fire_FelFlameRing",
    create = CreatePage,
    refresh = Draw,
    badge = function()
        local _, _, claimable = Path:GetTotals()
        return Path.enabled and claimable > 0
    end,
})
