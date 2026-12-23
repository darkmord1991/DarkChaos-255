--[[
    DC-Professions Crafting.lua
    ===========================

    The crafting page: the open trade skill's recipes on the left, the selected recipe on the right,
    the profession, its rank and its kit across the top. It runs on the 3.3.5 trade skill functions
    (GetTradeSkillInfo, DoTradeSkill, ...), so it works on both clients and needs nothing from the
    server.

    It opens in place of the stock trade skill window. UIParent opens that window on
    TRADE_SKILL_SHOW; this file takes the event off UIParent and opens the crafting page instead.
    The stock window still opens:
        - with Shift held while the profession opens;
        - with the page's "Default window" button;
        - while it is already open (it keeps the next profession too);
        - always, after /professions stock (UIParent gets the event back).

    The trade skill stays open while the window is; closing the window (Escape, the close button)
    closes it, as closing the stock window does. A trade skill that closes on its own
    (TRADE_SKILL_CLOSE) closes the window when it shows the crafting page.

    Filters:
        - search: the client's name filter (SetTradeSkillItemNameFilter);
        - categories: the client's subclass filter, and the list's own headers (click to fold);
        - "Have materials": the client's TradeSkillOnlyShowMakeable;
        - "Skill-ups": done here, by leaving out grey recipes and the headers left empty.

    No secure buttons: a protected child would make the window protected, and it could no longer
    open or close in combat. A profession is opened from the spellbook or the action bars.
]]

local P = DCProfessions
local UI = P.UI

local HEADER_TOP, HEADER_HEIGHT = -44, 62
local PANEL_TOP = -112
local PANEL_HEIGHT = 412
local LIST_X, LIST_WIDTH = 22, 330
local DETAIL_X, DETAIL_WIDTH = 362, 376
local ROW_HEIGHT = 16
local ROWS = 21
local ROWS_TOP = -62
local MAX_REAGENTS = 8
local MAX_QUANTITY = 999
local REAGENT_WIDTH, REAGENT_HEIGHT = 172, 38
local PAGE_ICON = "Interface\\Icons\\Trade_BlackSmithing"
local UNKNOWN_ICON = "Interface\\Icons\\INV_Misc_QuestionMark"

-- The recipe colours of the stock window, and what each means for skill points.
local DIFFICULTY = {
    optimal = { color = { 1, 0.5, 0.25 }, text = "Orange: always a skill point" },
    medium = { color = { 1, 1, 0 }, text = "Yellow: usually a skill point" },
    easy = { color = { 0.25, 0.75, 0.25 }, text = "Green: now and then a skill point" },
    trivial = { color = { 0.5, 0.5, 0.5 }, text = "Grey: no more skill points" },
}
local HEADER_COLOR = { 1, 0.82, 0 }
local RED = { 1, 0.25, 0.25 }

-- The spell that opens a profession's trade skill, where it is not the profession's own.
local OPENED_BY = { [186] = "Smelting" }

--[[
    The open trade skill, as the events report it:
        open            a trade skill is open (TRADE_SKILL_SHOW until TRADE_SKILL_CLOSE)
        owned           the crafting page opened it: closing the window closes it
        line            the profession it showed last; a new one resets the filters
        category        the subclass filter: 0 for all, else the GetTradeSkillSubClasses position
        search          the name filter
        offset          the list's scroll position
        filterChanged   the list was filtered: select the first recipe, scroll to the top
        resetPage       a trade skill opened: the page clears its search box and quantity
        crafting        a repeat (Create with a quantity, Create All) is under way
]]
local craft = {
    open = false, owned = false, category = 0, search = "", offset = 0, filterChanged = false,
    resetPage = false, crafting = false,
}
P.craft = craft

local function Call(func, ...)
    if func then
        return func(...)
    end
end

function P:UsesStockCrafting()
    return self:GetDB().stockCrafting == true
end

function P:IsTradeSkillOpen()
    return craft.open and GetNumTradeSkills ~= nil
end

-- UIParent opens the stock window on TRADE_SKILL_SHOW unless the crafting page takes it.
function P:ApplyCraftingTakeover()
    if self:UsesStockCrafting() then
        UIParent:RegisterEvent("TRADE_SKILL_SHOW")
    else
        UIParent:UnregisterEvent("TRADE_SKILL_SHOW")
    end
end

-- What UIParent does on TRADE_SKILL_SHOW.
function P:OpenStockCrafting()
    Call(TradeSkillFrame_LoadUI)
    Call(TradeSkillFrame_Show)
end

function P:OnWindowHidden()
    if craft.owned then
        craft.owned = false
        craft.open = false
        craft.crafting = false
        Call(CloseTradeSkill)
    end
end

-- ============================================================================
-- Reads
-- ============================================================================

--[[
    The list as shown: the client's rows (filtered by name, subclass and materials there), less
    grey recipes and the headers they leave empty when "Skill-ups" is on.
        { index, name, header, expanded } or { index, name, kind, available, altVerb }
]]
local function BuildRows(skillUps)
    local rows = {}
    for index = 1, GetNumTradeSkills() or 0 do
        local name, kind, available, expanded, altVerb = GetTradeSkillInfo(index)
        if kind == "header" then
            rows[#rows + 1] = { index = index, name = name, header = true, expanded = not not expanded }
        elseif name and not (skillUps and kind == "trivial") then
            rows[#rows + 1] = { index = index, name = name, kind = kind, available = available or 0, altVerb = altVerb }
        end
    end
    if not skillUps then
        return rows
    end
    -- An open header with nothing left under it goes; a folded one stays (its recipes are hidden).
    local kept = {}
    for position, row in ipairs(rows) do
        local nextRow = rows[position + 1]
        if not (row.header and row.expanded and (nextRow == nil or nextRow.header)) then
            kept[#kept + 1] = row
        end
    end
    return kept
end

local function FirstRecipe(rows)
    for _, row in ipairs(rows) do
        if not row.header then
            return row
        end
    end
    return nil
end

local function FindRow(rows, index)
    for _, row in ipairs(rows) do
        if not row.header and row.index == index then
            return row
        end
    end
    return nil
end

-- "2 hrs 5 min", "45 min", "30 sec"
local function FormatTime(seconds)
    seconds = math.floor(seconds)
    local days = math.floor(seconds / 86400)
    local hours = math.floor((seconds % 86400) / 3600)
    local minutes = math.floor((seconds % 3600) / 60)
    if days > 0 then
        return days .. " days " .. hours .. " hrs"
    elseif hours > 0 then
        return hours .. " hrs " .. minutes .. " min"
    elseif minutes > 0 then
        return minutes .. " min"
    end
    return seconds .. " sec"
end

-- GetTradeSkillTools: name, has, name, has, ... The missing ones in red.
local function ToolsText(index)
    if not GetTradeSkillTools then
        return nil
    end
    local tools = { GetTradeSkillTools(index) }
    local parts = {}
    for position = 1, #tools, 2 do
        local name = tools[position]
        if name then
            parts[#parts + 1] = tools[position + 1] and name or ("|cffff4040" .. name .. "|r")
        end
    end
    if #parts == 0 then
        return nil
    end
    return "Requires: " .. table.concat(parts, ", ")
end

local function Quantity(page)
    local value = tonumber(page.quantity:GetText()) or 1
    return math.max(1, math.min(MAX_QUANTITY, math.floor(value)))
end

local function IsRepeating()
    return craft.crafting and GetTradeskillRepeatCount ~= nil and (GetTradeskillRepeatCount() or 1) > 1
end

-- ============================================================================
-- Drawing
-- ============================================================================

local function DrawList(page)
    local rows = page.rows or {}
    local maxOffset = math.max(0, #rows - ROWS)
    craft.offset = math.max(0, math.min(craft.offset, maxOffset))

    page.slider.drawing = true
    page.slider:SetMinMaxValues(0, maxOffset)
    page.slider:SetValue(craft.offset)
    page.slider.drawing = false
    UI.ShowIf(page.slider, maxOffset > 0)

    local selected = GetTradeSkillSelectionIndex and GetTradeSkillSelectionIndex() or 0
    for position, button in ipairs(page.rowButtons) do
        local row = rows[craft.offset + position]
        button.row = row
        if not row then
            button:Hide()
        else
            button:SetWidth(maxOffset > 0 and LIST_WIDTH - 36 or LIST_WIDTH - 20)
            if row.header then
                button.expand:SetTexture(row.expanded and "Interface\\Buttons\\UI-MinusButton-Up"
                    or "Interface\\Buttons\\UI-PlusButton-Up")
                button.expand:Show()
                button.text:SetText(row.name)
                button.text:SetTextColor(HEADER_COLOR[1], HEADER_COLOR[2], HEADER_COLOR[3])
                button.count:SetText("")
                button.selected:Hide()
            else
                local color = (DIFFICULTY[row.kind] or DIFFICULTY.trivial).color
                button.expand:Hide()
                button.text:SetText(row.name)
                button.text:SetTextColor(color[1], color[2], color[3])
                button.count:SetText(row.available > 0 and ("[" .. row.available .. "]") or "")
                button.count:SetTextColor(color[1], color[2], color[3])
                UI.ShowIf(button.selected, row.index == selected)
            end
            button:Show()
        end
    end
    UI.ShowIf(page.emptyText, #rows == 0)
end

local function DrawHeader(page, lineName, rank, maxRank, linkedName)
    local header = page.header
    local def = lineName and P:FindDefinition(lineName)
    header.icon:SetTexture(def and P:GetIcon(def) or UNKNOWN_ICON)
    header.name:SetText(lineName or "")
    local rankDef = P.RANKS[P:RankIndex(maxRank or 0)]
    if linkedName then
        header.rank:SetText(linkedName .. "'s recipes: you can look, not craft.")
        UI.SetColor(header.rank, UI.GREY)
    else
        header.rank:SetText(rankDef and rankDef.name or "")
        UI.SetColor(header.rank, UI.WHITE)
    end
    header.bar:SetMinMaxValues(0, math.max(1, maxRank or 0))
    header.bar:SetValue(rank or 0)
    header.bar.text:SetText((rank or 0) .. " / " .. (maxRank or 0))
    UI.ShowKit(header, not linkedName and def or nil, rank)
    UI.ShowIf(header.stock, not linkedName)
    return def
end

local function DrawReagents(page, index)
    local creatable = true
    local count = GetTradeSkillNumReagents and GetTradeSkillNumReagents(index) or 0
    for slot, button in ipairs(page.reagents) do
        local name, texture, needed, have
        if slot <= count then
            name, texture, needed, have = GetTradeSkillReagentInfo(index, slot)
        end
        button.index, button.slot = index, slot
        if not name then
            button:Hide()
        else
            needed, have = needed or 0, have or 0
            button.icon:SetTexture(texture or UNKNOWN_ICON)
            button.name:SetText(name)
            button.count:SetText((have >= 100 and "*" or have) .. "/" .. needed)
            if have < needed then
                creatable = false
                button.icon:SetVertexColor(0.5, 0.5, 0.5)
                UI.SetColor(button.name, UI.GREY)
                UI.SetColor(button.count, RED)
            else
                button.icon:SetVertexColor(1, 1, 1)
                UI.SetColor(button.name, UI.WHITE)
                UI.SetColor(button.count, UI.WHITE)
            end
            button:Show()
        end
    end
    UI.ShowIf(page.reagentHeading, count > 0)
    return creatable
end

local function DrawControls(page, row, creatable, linked)
    local controls = page.controls
    if linked or not row then
        controls:Hide()
        return
    end
    controls:Show()
    local plain = not row.altVerb
    page.create:SetText(row.altVerb or (CREATE or "Create"))
    UI.ShowIf(page.createAll, plain)
    UI.ShowIf(page.quantity, plain)
    UI.ShowIf(page.decrement, plain)
    UI.ShowIf(page.increment, plain)

    if IsRepeating() then
        page.createAll:SetText("Stop")
        page.createAll:Enable()
        page.create:Disable()
        return
    end
    page.createAll:SetText("Create All")
    if creatable then
        page.create:Enable()
        page.createAll:Enable()
    else
        page.create:Disable()
        page.createAll:Disable()
    end
end

local function DrawDetail(page, linked)
    local detail = page.detail
    local index = GetTradeSkillSelectionIndex and GetTradeSkillSelectionIndex() or 0
    local row = FindRow(page.rows or {}, index)
    page.selectedRow = row
    if not row then
        detail.content:Hide()
        detail.none:Show()
        DrawControls(page, nil, false, linked)
        return
    end
    detail.none:Hide()
    detail.content:Show()

    detail.icon:SetTexture(GetTradeSkillIcon and GetTradeSkillIcon(index) or UNKNOWN_ICON)
    local minMade, maxMade = 1, 1
    if GetTradeSkillNumMade then
        minMade, maxMade = GetTradeSkillNumMade(index)
        minMade, maxMade = minMade or 1, maxMade or 1
    end
    if maxMade > 1 then
        detail.made:SetText(minMade == maxMade and minMade or (minMade .. "-" .. maxMade))
    else
        detail.made:SetText("")
    end

    detail.name:SetText(row.name)
    local difficulty = DIFFICULTY[row.kind] or DIFFICULTY.trivial
    detail.difficulty:SetText(difficulty.text)
    detail.difficulty:SetTextColor(difficulty.color[1], difficulty.color[2], difficulty.color[3])

    local cooldown = GetTradeSkillCooldown and GetTradeSkillCooldown(index)
    if cooldown and cooldown > 0 then
        detail.cooldown:SetText("Cooldown: " .. FormatTime(cooldown))
    else
        detail.cooldown:SetText("")
    end
    detail.tools:SetText(ToolsText(index) or "")
    detail.description:SetText(GetTradeSkillDescription and GetTradeSkillDescription(index) or "")

    local creatable = DrawReagents(page, index)
    DrawControls(page, row, creatable, linked)
end

local function ShowHint(page)
    page.body:Hide()
    page.hint:Show()
    local skills = P:ReadSkills()
    local names = {}
    for _, entry in ipairs(skills.primary) do
        if entry.def.crafts then
            local opener = OPENED_BY[entry.def.id]
            names[#names + 1] = entry.name .. (opener and (" (" .. opener .. ")") or "")
        end
    end
    for _, skillId in ipairs(P.SECONDARY_ORDER) do
        local entry = skills.secondary[skillId]
        if entry and entry.def.crafts then
            names[#names + 1] = entry.name
        end
    end
    if #names > 0 then
        page.hint.known:SetText("Your crafting professions: " .. table.concat(names, ", ") .. ".")
    else
        page.hint.known:SetText("You know no crafting profession yet.")
    end
    if P:UsesStockCrafting() then
        page.hint.mode:SetText("Professions open the default window now; /professions stock brings the "
            .. "crafting page back.")
    else
        page.hint.mode:SetText("Hold Shift while you open a profession for the default window; "
            .. "/professions stock always uses it.")
    end
end

local function Refresh(page)
    local window = P:GetWindow()
    local tab = window.tabs.crafting
    if not P:IsTradeSkillOpen() then
        ShowHint(page)
        window.title:SetText("Crafting")
        window.portrait:SetTexture(PAGE_ICON)
        tab:SetNormalTexture(PAGE_ICON)
        return
    end
    page.hint:Hide()
    page.body:Show()
    if craft.resetPage then
        craft.resetPage = false
        page.search:SetText(craft.search)
        page.quantity:SetText("1")
        UIDropDownMenu_SetText(page.category, "All categories")
        page.foldAll.folded = false
        page.foldAll:SetNormalTexture("Interface\\Buttons\\UI-MinusButton-Up")
    end

    local lineName, rank, maxRank = GetTradeSkillLine()
    local linked, linkedName = false, nil
    if IsTradeSkillLinked then
        local isLinked, name = IsTradeSkillLinked()
        linked = not not isLinked
        linkedName = linked and (name or "Someone") or nil
    end
    local def = DrawHeader(page, lineName, rank, maxRank, linkedName)
    local icon = def and P:GetIcon(def) or PAGE_ICON
    window.title:SetText(lineName or "Crafting")
    window.portrait:SetTexture(icon)
    tab:SetNormalTexture(icon)

    local db = P:GetDB()
    page.haveMaterials:SetChecked(db.haveMaterials)
    page.skillUps:SetChecked(db.skillUps)
    page.rows = BuildRows(db.skillUps)

    -- Keep the selected recipe while it is listed; after a filter change, or when it is gone, take
    -- the first one and scroll to the top.
    local selected = GetTradeSkillSelectionIndex and GetTradeSkillSelectionIndex() or 0
    if craft.filterChanged or not FindRow(page.rows, selected) then
        local first = FirstRecipe(page.rows)
        if first and first.index ~= selected then
            SelectTradeSkill(first.index)
        end
        if craft.filterChanged then
            craft.offset = 0
        end
    end
    craft.filterChanged = false

    DrawList(page)
    DrawDetail(page, linked)
end

-- ============================================================================
-- Actions
-- ============================================================================

local function Redraw()
    if P:IsOpen() and P.currentPage == "crafting" then
        P:RefreshWindow()
    end
end

local function Select(index)
    SelectTradeSkill(index)
    local page = P:GetPage("crafting")
    page.quantity:SetText("1")
    Redraw()
end

local function OnRowClick(button)
    local row = button.row
    if not row then
        return
    end
    if row.header then
        if row.expanded then
            CollapseTradeSkillSubClass(row.index)
        else
            ExpandTradeSkillSubClass(row.index)
        end
        Redraw()
        return
    end
    if IsModifiedClick and IsModifiedClick("CHATLINK") and GetTradeSkillRecipeLink then
        local link = GetTradeSkillRecipeLink(row.index)
        if link and ChatEdit_InsertLink then
            ChatEdit_InsertLink(link)
        end
        return
    end
    Select(row.index)
end

local function CreateSelected(page)
    local row = page.selectedRow
    if not row then
        return
    end
    local count = row.altVerb and 1 or Quantity(page)
    page.quantity:SetText(tostring(count))
    craft.crafting = count > 1
    DoTradeSkill(row.index, count)
    Redraw()
end

local function CreateAll(page)
    if IsRepeating() then
        Call(StopTradeSkillRepeat)
        craft.crafting = false
        Redraw()
        return
    end
    local row = page.selectedRow
    if not row then
        return
    end
    local count = math.min(MAX_QUANTITY, math.abs(row.available or 0))
    if count < 1 then
        return
    end
    page.quantity:SetText(tostring(count))
    craft.crafting = count > 1
    DoTradeSkill(row.index, count)
    Redraw()
end

local function Step(page, delta)
    page.quantity:SetText(tostring(math.max(1, math.min(MAX_QUANTITY, Quantity(page) + delta))))
end

-- The default window, from the page: the window closes, the trade skill stays open for the stock one.
local function OpenStockFromPage()
    craft.owned = false
    P:Close()
    P:OpenStockCrafting()
end

-- ============================================================================
-- Building
-- ============================================================================

local function CreateHeader(page)
    local header = UI.CreatePanel(page.body, 0.45)
    header:SetPoint("TOPLEFT", page, "TOPLEFT", LIST_X, HEADER_TOP)
    header:SetSize(DETAIL_X + DETAIL_WIDTH - LIST_X, HEADER_HEIGHT)
    page.header = header

    header.icon, header.iconEdge = UI.CreateIcon(header, 36)
    header.iconEdge:SetPoint("TOPLEFT", header, "TOPLEFT", 12, -12)

    header.name = header:CreateFontString(nil, "OVERLAY", "GameFontNormalLarge")
    header.name:SetPoint("TOPLEFT", header.iconEdge, "TOPRIGHT", 10, -2)
    header.name:SetSize(170, 18)
    header.name:SetJustifyH("LEFT")

    header.rank = header:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    header.rank:SetPoint("TOPLEFT", header.name, "BOTTOMLEFT", 0, -3)
    header.rank:SetSize(260, 14)
    header.rank:SetJustifyH("LEFT")

    local bar = CreateFrame("StatusBar", nil, header)
    bar:SetSize(150, 14)
    bar:SetPoint("TOPLEFT", header, "TOPLEFT", 232, -16)
    bar:SetStatusBarTexture(UI.BAR_TEXTURE)
    bar:SetStatusBarColor(0.85, 0.65, 0.1)
    bar.background = bar:CreateTexture(nil, "BACKGROUND")
    bar.background:SetAllPoints()
    bar.background:SetTexture(0, 0, 0, 0.7)
    bar.text = bar:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    bar.text:SetPoint("CENTER", bar, "CENTER", 0, 0)
    header.bar = bar

    UI.CreateKitRow(header, 396, -22)

    header.stock = CreateFrame("Button", nil, header, "UIPanelButtonTemplate")
    header.stock:SetSize(112, 22)
    header.stock:SetPoint("TOPRIGHT", header, "TOPRIGHT", -12, -20)
    header.stock:SetText("Default window")
    header.stock:SetScript("OnClick", OpenStockFromPage)
    header.stock:SetScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_BOTTOMRIGHT")
        GameTooltip:SetText("Default window", 1, 1, 1)
        GameTooltip:AddLine("Opens this profession in the stock crafting window. Holding Shift while "
            .. "you open a profession does the same.", nil, nil, nil, true)
        GameTooltip:Show()
    end)
    header.stock:SetScript("OnLeave", GameTooltip_Hide)
end

local function CreateCheck(page, name, label, x, key, tooltip)
    local check = CreateFrame("CheckButton", name, page.list, "UICheckButtonTemplate")
    check:SetSize(22, 22)
    check:SetPoint("TOPLEFT", page.list, "TOPLEFT", x, -36)
    check.label = check:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    check.label:SetPoint("LEFT", check, "RIGHT", 2, 1)
    check.label:SetText(label)
    check:SetScript("OnClick", function(self)
        local db = P:GetDB()
        db[key] = not not self:GetChecked()
        if key == "haveMaterials" then
            TradeSkillOnlyShowMakeable(db[key])
        end
        craft.filterChanged = true
        Redraw()
    end)
    check:SetScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
        GameTooltip:SetText(label, 1, 1, 1)
        GameTooltip:AddLine(tooltip, nil, nil, nil, true)
        GameTooltip:Show()
    end)
    check:SetScript("OnLeave", GameTooltip_Hide)
    return check
end

local function CategoryMenu(dropdown, level)
    local subclasses = { GetTradeSkillSubClasses() }
    local entries = { "All categories" }
    for _, name in ipairs(subclasses) do
        entries[#entries + 1] = name
    end
    for position, text in ipairs(entries) do
        local info = UIDropDownMenu_CreateInfo()
        info.text = text
        info.value = position - 1
        info.checked = (craft.category or 0) == position - 1
        info.func = function(button)
            craft.category = button.value
            SetTradeSkillSubClassFilter(button.value, 1, 1)
            UIDropDownMenu_SetText(dropdown, text)
            craft.filterChanged = true
            Redraw()
        end
        UIDropDownMenu_AddButton(info, level)
    end
end

local function CreateRow(page, position)
    local button = CreateFrame("Button", nil, page.list)
    button:SetHeight(ROW_HEIGHT)
    button:SetPoint("TOPLEFT", page.list, "TOPLEFT", 10, ROWS_TOP - (position - 1) * ROW_HEIGHT)
    button:SetHighlightTexture("Interface\\QuestFrame\\UI-QuestTitleHighlight", "ADD")

    button.selected = button:CreateTexture(nil, "BACKGROUND")
    button.selected:SetAllPoints()
    button.selected:SetTexture("Interface\\QuestFrame\\UI-QuestLogTitleHighlight")
    button.selected:SetBlendMode("ADD")
    button.selected:SetVertexColor(0.8, 0.8, 0.8)
    button.selected:Hide()

    button.expand = button:CreateTexture(nil, "ARTWORK")
    button.expand:SetSize(14, 14)
    button.expand:SetPoint("LEFT", button, "LEFT", 0, 0)

    button.text = button:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    button.text:SetPoint("LEFT", button, "LEFT", 18, 0)
    button.text:SetSize(230, ROW_HEIGHT)
    button.text:SetJustifyH("LEFT")

    button.count = button:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    button.count:SetPoint("RIGHT", button, "RIGHT", -4, 0)
    button.count:SetJustifyH("RIGHT")

    button:SetScript("OnClick", OnRowClick)
    button:Hide()
    return button
end

-- Rows are the list panel's children, never a scroll frame's: a stock FauxScrollFrame hides itself,
-- and its children with it, when the list fits.
local function CreateList(page)
    local list = UI.CreatePanel(page.body, 0.45)
    list:SetPoint("TOPLEFT", page, "TOPLEFT", LIST_X, PANEL_TOP)
    list:SetSize(LIST_WIDTH, PANEL_HEIGHT)
    page.list = list

    page.search = CreateFrame("EditBox", "DCProfessionsCraftSearch", list, "InputBoxTemplate")
    page.search:SetSize(150, 20)
    page.search:SetPoint("TOPLEFT", list, "TOPLEFT", 16, -8)
    page.search:SetAutoFocus(false)
    page.search:SetMaxLetters(40)
    page.search.placeholder = page.search:CreateFontString(nil, "OVERLAY", "GameFontDisableSmall")
    page.search.placeholder:SetPoint("LEFT", page.search, "LEFT", 2, 0)
    page.search.placeholder:SetText(SEARCH or "Search")
    page.search:SetScript("OnTextChanged", function(self)
        local text = self:GetText() or ""
        UI.ShowIf(self.placeholder, text == "" and not self:HasFocus())
        if text ~= craft.search then
            craft.search = text
            SetTradeSkillItemNameFilter(text)
            craft.filterChanged = true
            Redraw()
        end
    end)
    page.search:SetScript("OnEditFocusGained", function(self)
        self.placeholder:Hide()
    end)
    page.search:SetScript("OnEditFocusLost", function(self)
        UI.ShowIf(self.placeholder, (self:GetText() or "") == "")
    end)
    page.search:SetScript("OnEscapePressed", function(self)
        self:ClearFocus()
    end)
    page.search:SetScript("OnEnterPressed", function(self)
        self:ClearFocus()
    end)

    page.category = CreateFrame("Frame", "DCProfessionsCraftCategory", list, "UIDropDownMenuTemplate")
    page.category:SetPoint("TOPLEFT", list, "TOPLEFT", 158, -4)
    UIDropDownMenu_SetWidth(page.category, 120)
    UIDropDownMenu_Initialize(page.category, CategoryMenu)
    UIDropDownMenu_SetText(page.category, "All categories")

    page.haveMaterials = CreateCheck(page, "DCProfessionsCraftHaveMaterials", "Have materials", 10,
        "haveMaterials", "Only recipes you have every reagent for.")
    page.skillUps = CreateCheck(page, "DCProfessionsCraftSkillUps", "Skill-ups", 130, "skillUps",
        "Only recipes that can still give a skill point (no grey ones).")

    page.foldAll = CreateFrame("Button", nil, list)
    page.foldAll:SetSize(14, 14)
    page.foldAll:SetPoint("TOPRIGHT", list, "TOPRIGHT", -14, -40)
    page.foldAll:SetNormalTexture("Interface\\Buttons\\UI-MinusButton-Up")
    page.foldAll:SetHighlightTexture("Interface\\Buttons\\UI-PlusButton-Hilight", "ADD")
    page.foldAll:SetScript("OnClick", function(self)
        if self.folded then
            self.folded = false
            self:SetNormalTexture("Interface\\Buttons\\UI-MinusButton-Up")
            ExpandTradeSkillSubClass(0)
        else
            self.folded = true
            self:SetNormalTexture("Interface\\Buttons\\UI-PlusButton-Up")
            craft.offset = 0
            CollapseTradeSkillSubClass(0)
        end
        Redraw()
    end)

    page.rowButtons = {}
    for position = 1, ROWS do
        page.rowButtons[position] = CreateRow(page, position)
    end

    page.emptyText = list:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    page.emptyText:SetPoint("TOP", list, "TOP", 0, ROWS_TOP - 20)
    page.emptyText:SetText("No recipe matches the filters.")
    UI.SetColor(page.emptyText, UI.GREY)
    page.emptyText:Hide()

    local slider = CreateFrame("Slider", nil, list)
    slider:SetOrientation("VERTICAL")
    slider:SetSize(16, ROWS * ROW_HEIGHT)
    slider:SetPoint("TOPRIGHT", list, "TOPRIGHT", -8, ROWS_TOP)
    slider:SetThumbTexture("Interface\\Buttons\\UI-ScrollBar-Knob")
    slider:SetValueStep(1)
    slider.background = slider:CreateTexture(nil, "BACKGROUND")
    slider.background:SetAllPoints()
    slider.background:SetTexture(0, 0, 0, 0.4)
    slider:SetScript("OnValueChanged", function(self, value)
        if self.drawing then
            return
        end
        craft.offset = math.floor(value + 0.5)
        DrawList(page)
    end)
    page.slider = slider

    list:EnableMouseWheel(true)
    list:SetScript("OnMouseWheel", function(_, delta)
        local low, high = slider:GetMinMaxValues()
        slider:SetValue(math.max(low, math.min(high, slider:GetValue() - delta * 3)))
    end)
end

local function ReagentTooltip(button)
    GameTooltip:SetOwner(button, "ANCHOR_RIGHT")
    GameTooltip:SetTradeSkillItem(button.index, button.slot)
    GameTooltip:Show()
end

local function ReagentClick(button)
    if IsModifiedClick and IsModifiedClick("CHATLINK") and GetTradeSkillReagentItemLink and ChatEdit_InsertLink then
        local link = GetTradeSkillReagentItemLink(button.index, button.slot)
        if link then
            ChatEdit_InsertLink(link)
        end
    end
end

local function CreateReagent(content, slot)
    local column, line = (slot - 1) % 2, math.floor((slot - 1) / 2)
    local button = CreateFrame("Button", nil, content)
    button:SetSize(REAGENT_WIDTH, REAGENT_HEIGHT)
    button:SetPoint("TOPLEFT", content, "TOPLEFT", 12 + column * (REAGENT_WIDTH + 8),
        -142 - line * (REAGENT_HEIGHT + 4))

    button.icon, button.iconEdge = UI.CreateIcon(button, 32)
    button.iconEdge:SetPoint("LEFT", button, "LEFT", 0, 0)

    button.count = button:CreateFontString(nil, "OVERLAY", "NumberFontNormal")
    button.count:SetPoint("BOTTOMRIGHT", button.iconEdge, "BOTTOMRIGHT", -2, 2)

    button.name = button:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    button.name:SetPoint("LEFT", button.iconEdge, "RIGHT", 6, 0)
    button.name:SetSize(REAGENT_WIDTH - 42, REAGENT_HEIGHT)
    button.name:SetJustifyH("LEFT")

    button:SetScript("OnEnter", ReagentTooltip)
    button:SetScript("OnLeave", GameTooltip_Hide)
    button:SetScript("OnClick", ReagentClick)
    button:Hide()
    return button
end

local function CreateControls(page)
    local controls = CreateFrame("Frame", nil, page.detail)
    controls:SetPoint("BOTTOMLEFT", page.detail, "BOTTOMLEFT", 12, 10)
    controls:SetSize(DETAIL_WIDTH - 24, 24)
    page.controls = controls

    page.decrement = CreateFrame("Button", nil, controls)
    page.decrement:SetSize(23, 22)
    page.decrement:SetPoint("LEFT", controls, "LEFT", 0, 0)
    page.decrement:SetNormalTexture("Interface\\Buttons\\UI-SpellbookIcon-PrevPage-Up")
    page.decrement:SetPushedTexture("Interface\\Buttons\\UI-SpellbookIcon-PrevPage-Down")
    page.decrement:SetHighlightTexture("Interface\\Buttons\\UI-Common-MouseHilight", "ADD")
    page.decrement:SetScript("OnClick", function()
        Step(page, -1)
    end)

    page.quantity = CreateFrame("EditBox", "DCProfessionsCraftQuantity", controls, "InputBoxTemplate")
    page.quantity:SetSize(34, 20)
    page.quantity:SetPoint("LEFT", page.decrement, "RIGHT", 8, 0)
    page.quantity:SetAutoFocus(false)
    page.quantity:SetNumeric(true)
    page.quantity:SetMaxLetters(3)
    page.quantity:SetJustifyH("CENTER")
    page.quantity:SetText("1")
    page.quantity:SetScript("OnEnterPressed", function(self)
        self:ClearFocus()
    end)
    page.quantity:SetScript("OnEscapePressed", function(self)
        self:ClearFocus()
    end)
    page.quantity:SetScript("OnEditFocusLost", function(self)
        self:SetText(tostring(Quantity(page)))
    end)

    page.increment = CreateFrame("Button", nil, controls)
    page.increment:SetSize(23, 22)
    page.increment:SetPoint("LEFT", page.quantity, "RIGHT", 4, 0)
    page.increment:SetNormalTexture("Interface\\Buttons\\UI-SpellbookIcon-NextPage-Up")
    page.increment:SetPushedTexture("Interface\\Buttons\\UI-SpellbookIcon-NextPage-Down")
    page.increment:SetHighlightTexture("Interface\\Buttons\\UI-Common-MouseHilight", "ADD")
    page.increment:SetScript("OnClick", function()
        Step(page, 1)
    end)

    page.createAll = CreateFrame("Button", nil, controls, "UIPanelButtonTemplate")
    page.createAll:SetSize(96, 22)
    page.createAll:SetPoint("RIGHT", controls, "RIGHT", 0, 0)
    page.createAll:SetText("Create All")
    page.createAll:SetScript("OnClick", function()
        CreateAll(page)
    end)

    page.create = CreateFrame("Button", nil, controls, "UIPanelButtonTemplate")
    page.create:SetSize(96, 22)
    page.create:SetPoint("RIGHT", page.createAll, "LEFT", -6, 0)
    page.create:SetText(CREATE or "Create")
    page.create:SetScript("OnClick", function()
        CreateSelected(page)
    end)
end

local function CreateDetail(page)
    local detail = UI.CreatePanel(page.body, 0.45)
    detail:SetPoint("TOPLEFT", page, "TOPLEFT", DETAIL_X, PANEL_TOP)
    detail:SetSize(DETAIL_WIDTH, PANEL_HEIGHT)
    page.detail = detail

    detail.none = detail:CreateFontString(nil, "OVERLAY", "GameFontHighlight")
    detail.none:SetPoint("CENTER", detail, "CENTER", 0, 20)
    detail.none:SetText("Choose a recipe.")
    UI.SetColor(detail.none, UI.GREY)

    local content = CreateFrame("Frame", nil, detail)
    content:SetAllPoints(detail)
    detail.content = content

    detail.iconButton = CreateFrame("Button", nil, content)
    detail.iconButton:SetSize(40, 40)
    detail.iconButton:SetPoint("TOPLEFT", content, "TOPLEFT", 12, -12)
    detail.icon, detail.iconEdge = UI.CreateIcon(detail.iconButton, 40)
    detail.iconEdge:SetPoint("CENTER", detail.iconButton, "CENTER", 0, 0)
    detail.made = detail.iconButton:CreateFontString(nil, "OVERLAY", "NumberFontNormal")
    detail.made:SetPoint("BOTTOMRIGHT", detail.iconButton, "BOTTOMRIGHT", -2, 2)
    detail.iconButton:SetScript("OnEnter", function(self)
        local row = page.selectedRow
        if row then
            GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
            GameTooltip:SetTradeSkillItem(row.index)
            GameTooltip:Show()
        end
    end)
    detail.iconButton:SetScript("OnLeave", GameTooltip_Hide)
    detail.iconButton:SetScript("OnClick", function()
        local row = page.selectedRow
        local linking = IsModifiedClick and IsModifiedClick("CHATLINK") and ChatEdit_InsertLink
        if row and linking and GetTradeSkillItemLink then
            local link = GetTradeSkillItemLink(row.index)
            if link then
                ChatEdit_InsertLink(link)
            end
        end
    end)

    detail.name = content:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    detail.name:SetPoint("TOPLEFT", detail.iconButton, "TOPRIGHT", 10, -2)
    detail.name:SetSize(DETAIL_WIDTH - 80, 16)
    detail.name:SetJustifyH("LEFT")

    detail.difficulty = content:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    detail.difficulty:SetPoint("TOPLEFT", detail.name, "BOTTOMLEFT", 0, -4)
    detail.difficulty:SetSize(DETAIL_WIDTH - 80, 14)
    detail.difficulty:SetJustifyH("LEFT")

    detail.cooldown = content:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    detail.cooldown:SetPoint("TOPLEFT", content, "TOPLEFT", 12, -60)
    detail.cooldown:SetSize(DETAIL_WIDTH - 24, 14)
    detail.cooldown:SetJustifyH("LEFT")
    UI.SetColor(detail.cooldown, RED)

    detail.tools = content:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    detail.tools:SetPoint("TOPLEFT", content, "TOPLEFT", 12, -76)
    detail.tools:SetSize(DETAIL_WIDTH - 24, 14)
    detail.tools:SetJustifyH("LEFT")

    detail.description = content:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    detail.description:SetPoint("TOPLEFT", content, "TOPLEFT", 12, -94)
    detail.description:SetSize(DETAIL_WIDTH - 24, 28)
    detail.description:SetJustifyH("LEFT")
    detail.description:SetJustifyV("TOP")

    page.reagentHeading = UI.CreateHeading(content, "Reagents")
    page.reagentHeading:SetPoint("TOPLEFT", content, "TOPLEFT", 12, -124)

    page.reagents = {}
    for slot = 1, MAX_REAGENTS do
        page.reagents[slot] = CreateReagent(content, slot)
    end

    CreateControls(page)
end

local function CreateHint(page)
    local hint = UI.CreatePanel(page, 0.45)
    hint:SetPoint("TOPLEFT", page, "TOPLEFT", LIST_X, HEADER_TOP)
    hint:SetSize(DETAIL_X + DETAIL_WIDTH - LIST_X, 160)
    page.hint = hint

    local icon, edge = UI.CreateIcon(hint, 36)
    edge:SetPoint("TOPLEFT", hint, "TOPLEFT", 16, -16)
    icon:SetTexture(PAGE_ICON)

    hint.title = UI.CreateHeading(hint, "No profession is open")
    hint.title:SetPoint("TOPLEFT", edge, "TOPRIGHT", 12, -2)

    hint.text = hint:CreateFontString(nil, "OVERLAY", "GameFontHighlight")
    hint.text:SetPoint("TOPLEFT", hint.title, "BOTTOMLEFT", 0, -6)
    hint.text:SetSize(620, 32)
    hint.text:SetJustifyH("LEFT")
    hint.text:SetText("Open a profession from your spellbook or action bars: its recipes appear here, "
        .. "with search, filters and Create All.")

    hint.known = hint:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    hint.known:SetPoint("TOPLEFT", hint.text, "BOTTOMLEFT", 0, -10)
    hint.known:SetSize(620, 28)
    hint.known:SetJustifyH("LEFT")

    hint.mode = hint:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    hint.mode:SetPoint("TOPLEFT", hint.known, "BOTTOMLEFT", 0, -6)
    hint.mode:SetSize(620, 28)
    hint.mode:SetJustifyH("LEFT")
    UI.SetColor(hint.mode, UI.GREY)
end

local function Build(page)
    page.body = CreateFrame("Frame", nil, page)
    page.body:SetAllPoints(page)
    CreateHeader(page)
    CreateList(page)
    CreateDetail(page)
    CreateHint(page)
end

P:RegisterPage({
    id = "crafting",
    order = 2,
    title = "Crafting",
    icon = PAGE_ICON,
    create = Build,
    refresh = Refresh,
})

-- ============================================================================
-- Events
-- ============================================================================

-- The page takes a trade skill: its filters start over (search, category and slot cleared, the
-- materials filter as the page has it), the list scrolls to the top. Only when the page takes it:
-- the stock window keeps its own filters. A new profession also stops a repeat of the last one, as
-- the stock window does.
local function TakeTradeSkill()
    craft.owned = true
    local lineName = GetTradeSkillLine()
    if craft.line and lineName ~= craft.line then
        Call(StopTradeSkillRepeat)
    end
    craft.line = lineName
    craft.category = 0
    craft.search = ""
    craft.offset = 0
    craft.filterChanged = false
    craft.resetPage = true
    Call(SetTradeSkillSubClassFilter, 0, 1, 1)
    Call(SetTradeSkillInvSlotFilter, 0, 1, 1)
    Call(SetTradeSkillItemNameFilter, "")
    Call(TradeSkillOnlyShowMakeable, P:GetDB().haveMaterials == true)
    if GetTradeSkillSelectionIndex and GetTradeSkillSelectionIndex() == 0 and GetFirstTradeSkill then
        SelectTradeSkill(GetFirstTradeSkill())
    end
    P:Open("crafting")
end

local events = CreateFrame("Frame")
for _, event in ipairs({
    "ADDON_LOADED", "TRADE_SKILL_SHOW", "TRADE_SKILL_CLOSE", "TRADE_SKILL_UPDATE", "TRADE_SKILL_FILTER_UPDATE",
    "UPDATE_TRADESKILL_RECAST", "UNIT_SPELLCAST_INTERRUPTED", "UNIT_SPELLCAST_FAILED",
}) do
    events:RegisterEvent(event)
end
events:SetScript("OnEvent", function(_, event, arg1)
    if event == "ADDON_LOADED" then
        if arg1 == P.ADDON_NAME then
            P:ApplyCraftingTakeover()
        end
    elseif event == "TRADE_SKILL_SHOW" then
        craft.open = true
        craft.crafting = false
        local stockShown = TradeSkillFrame and TradeSkillFrame:IsShown()
        if P:UsesStockCrafting() then
            craft.owned = false -- UIParent opens the stock window
        elseif IsShiftKeyDown() or stockShown then
            craft.owned = false
            P:OpenStockCrafting()
        else
            TakeTradeSkill()
        end
    elseif event == "TRADE_SKILL_CLOSE" then
        craft.open = false
        craft.owned = false
        craft.crafting = false
        if P:IsOpen() and P.currentPage == "crafting" then
            P:Close()
        else
            P:RequestRefresh()
        end
    elseif event == "TRADE_SKILL_FILTER_UPDATE" then
        craft.filterChanged = true
        P:RequestRefresh()
    elseif event == "UNIT_SPELLCAST_INTERRUPTED" or event == "UNIT_SPELLCAST_FAILED" then
        if arg1 == "player" and craft.crafting then
            craft.crafting = false
            P:RequestRefresh()
        end
    elseif craft.open then
        -- TRADE_SKILL_UPDATE, UPDATE_TRADESKILL_RECAST: counts, the repeat left
        if event == "UPDATE_TRADESKILL_RECAST" and GetTradeskillRepeatCount and P:IsOpen() then
            P:GetPage("crafting").quantity:SetText(tostring(GetTradeskillRepeatCount() or 1))
        end
        P:RequestRefresh()
    end
end)
