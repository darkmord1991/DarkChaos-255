--[[
    DC-WorldQuests Tracker.lua
    ==========================

    The "World Quests" block (retail: Blizzard_WorldQuestObjectiveTracker). It shows every world quest in the quest
    log and the one that is tracked by its pin, and stands below the quest list as on retail, in the look DC-Journal
    gives the list's own heading.

    The quest list (WatchFrame) fills the column down to its bottom edge and leaves out what does not fit. So the
    block takes its height off that edge first and then stands right below the last line. Where the list does not
    stretch - a player moved it - and there is no room below, the block goes beside it. WatchFrame's own lines and
    its anchors at the top are never touched: DC-QOS and DC-Journal work on those.
]]

local _, WQ = ...
local L = WQ.L

local HEADER_HEIGHT = 26
local BLOCK_GAP = 10
local TITLE_INDENT = 26                 -- the pin stands left of the title
local LINE_GAP = 2
local COLUMN_GAP = 8                    -- between the last line of the quest list and the block
local LIST_MINIMUM = 130                -- what the quest list keeps in any case
local MAX_BLOCKS = 5
local CLOCK_SECONDS = 10
local DEFAULT_WIDTH = 204

-- OBJECTIVE_TRACKER_COLOR
local COLORS = {
    title = { 0.75, 0.61, 0 },
    titleHover = { 1, 0.82, 0 },
    goal = { 0.8, 0.8, 0.8 },
    goalHover = { 1, 1, 1 },
    done = { 0.6, 0.6, 0.6 },
    time = { 0.8, 0.8, 0.8 },
    critical = { 1, 0.1, 0.1 },
}

local tracker, placer
local blocks = {}

local function SetColor(text, color)
    text:SetTextColor(color[1], color[2], color[3])
end

-- ----------------------------------------------------------------------------
-- Place
-- ----------------------------------------------------------------------------

local reserving = false
local reserved = 0

local function ListStretches()
    return WatchFrame ~= nil and not (WatchFrame.IsUserPlaced and WatchFrame:IsUserPlaced())
end

-- WatchFrame's bottom edge: where the stock manager puts it, higher by what the block needs.
local function ReserveRoom(height)
    if not ListStretches() then
        return
    end

    local offset
    for index = 1, WatchFrame:GetNumPoints() do
        local point, _, _, x = WatchFrame:GetPoint(index)
        if point == "BOTTOMRIGHT" then
            offset = x
        end
    end
    if not offset then
        return
    end

    local bottom = CONTAINER_OFFSET_Y or 85
    local top = WatchFrame:GetTop()
    if height > 0 and top then
        height = math.max(math.min(height, top - bottom - LIST_MINIMUM), 0)
    end
    reserving = true
    WatchFrame:SetPoint("BOTTOMRIGHT", UIParent, "BOTTOMRIGHT", offset, bottom + height)
    reserving = false
end

-- The lowest line of the quest list; its heading when the list is closed or empty; nil when nothing is drawn.
local function LowestLine()
    if not WatchFrame or not WatchFrame:IsVisible() then
        return nil
    end
    local lowest
    if WatchFrameLines and WatchFrameLines:IsVisible() then
        for _, line in ipairs({ WatchFrameLines:GetChildren() }) do
            local bottom = line:IsShown() and line:GetHeight() > 0 and line:GetBottom()
            if bottom and (not lowest or bottom < lowest) then
                lowest = bottom
            end
        end
    end
    if not lowest and WatchFrameHeader and WatchFrameHeader:IsVisible() then
        lowest = WatchFrame:GetTop() - HEADER_HEIGHT
    end
    return lowest
end

local function Place()
    tracker:ClearAllPoints()
    if not WatchFrame or not WatchFrame:GetTop() then
        tracker:SetPoint("TOPRIGHT", MinimapCluster or UIParent, "BOTTOMRIGHT", -(CONTAINER_OFFSET_X or 0), 0)
        return
    end

    local scale = tracker:GetEffectiveScale() / WatchFrame:GetEffectiveScale()
    local top = WatchFrame:GetTop()
    local lowest = LowestLine()
    local down = lowest and top - lowest + COLUMN_GAP or 0
    local room = top - down
    if room < tracker:GetHeight() * scale and WatchFrame:GetLeft() then
        tracker:SetPoint("TOPRIGHT", WatchFrame, "TOPLEFT", -50, 0)
    else
        tracker:SetPoint("TOPRIGHT", WatchFrame, "TOPRIGHT", 0, -down / scale)
    end
end

-- The quest list is laid out by several addons one after the other; the block looks at it when they are done.
local function PlaceSoon()
    if tracker and tracker:IsShown() then
        placer:Show()
    end
end

-- ----------------------------------------------------------------------------
-- One quest
-- ----------------------------------------------------------------------------

local function BlockOnClick(self, button)
    local quest = self.quest
    if IsModifiedClick("CHATLINK") and ChatEdit_GetActiveWindow and ChatEdit_GetActiveWindow() then
        local index = WQ.GetLogIndex(quest)
        local link = index and GetQuestLink and GetQuestLink(index)
        if link then
            ChatEdit_InsertLink(link)
        end
    elseif IsModifiedClick("QUESTWATCHTOGGLE") then
        WQ:HideFromTracker(quest)
    elseif WQ.GetState(quest) == WQ.READY and #quest.ch > 0 then
        WQ:OpenChoice(quest.q, quest.t, quest.ch)
    elseif button == "LeftButton" then
        PlaySound("igMainMenuOptionCheckBoxOn")
        WQ.OpenMapAt(quest)
    end
end

local function PaintBlock(block)
    local hover = block.hover
    SetColor(block.title, hover and COLORS.titleHover or COLORS.title)
    for _, line in ipairs(block.lines) do
        if line.finished then
            SetColor(line.text, COLORS.done)
        elseif not line.isTime then
            SetColor(line.text, hover and COLORS.goalHover or COLORS.goal)
        end
        SetColor(line.dash, hover and COLORS.goalHover or COLORS.goal)
    end
end

local function CreateBlock(index)
    local block = CreateFrame("Button", "DCWorldQuestsBlock" .. index, tracker)
    block:RegisterForClicks("LeftButtonUp", "RightButtonUp")
    block.lines = {}

    -- The pin of the map, here to track the quest: retail's POI button beside the title
    local pin = CreateFrame("Button", nil, block)
    pin:SetWidth(20)
    pin:SetHeight(20)
    pin:SetPoint("TOPLEFT", block, "TOPLEFT", 1, 2)
    pin.dragon = WQ.NewTexture(pin, "BORDER", "dragon")
    pin.dragon:SetPoint("CENTER")
    pin.disc = WQ.NewTexture(pin, "ARTWORK", "poi")
    pin.disc:SetPoint("CENTER")
    pin.icon = WQ.NewTexture(pin, "OVERLAY", "icon")
    pin.icon:SetPoint("CENTER")
    local shine = WQ.NewTexture(pin, "HIGHLIGHT", "poi-innerglow")
    shine:SetPoint("CENTER")
    shine:SetBlendMode("ADD")
    pin:SetScript("OnClick", function()
        WQ:ToggleTracked(block.quest)
    end)
    pin:SetScript("OnEnter", function(self)
        WQ.ShowTooltip(self, "quest", block.quest, "ANCHOR_LEFT")
    end)
    pin:SetScript("OnLeave", WQ.HideTooltip)
    block.pin = pin

    block.title = block:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    block.title:SetJustifyH("LEFT")
    block.title:SetPoint("TOPLEFT", block, "TOPLEFT", TITLE_INDENT, 0)

    block:SetScript("OnClick", BlockOnClick)
    block:SetScript("OnEnter", function(self)
        self.hover = true
        PaintBlock(self)
        WQ.ShowTooltip(self, "rewards", self.quest, "ANCHOR_LEFT", -10, 0)
    end)
    block:SetScript("OnLeave", function(self)
        self.hover = nil
        PaintBlock(self)
        WQ.HideTooltip()
    end)
    return block
end

local function GetLine(block, index)
    local line = block.lines[index]
    if not line then
        line = {
            dash = block:CreateFontString(nil, "ARTWORK", "GameFontHighlight"),
            text = block:CreateFontString(nil, "ARTWORK", "GameFontHighlight"),
            check = WQ.NewTexture(block, "ARTWORK", "tracker-check", 14, 14),
        }
        line.dash:SetText(QUEST_DASH)
        line.text:SetJustifyH("LEFT")
        line.check:SetPoint("TOPRIGHT", line.text, "TOPLEFT", 0, 1)
        line.dash:SetPoint("TOPRIGHT", line.text, "TOPLEFT", 0, 0)
        block.lines[index] = line
    end
    return line
end

-- Returns the height of the block.
local function DrawBlock(block, quest, width)
    block.quest = quest
    local kind = WQ.KINDS[quest.k]
    local state = WQ.GetState(quest)
    WQ.SetAtlas(block.pin.disc, WQ.IsTracked(quest) and "poi-tracked" or "poi")
    WQ.SetKindIcon(block.pin.icon, quest)
    WQ.SetShown(block.pin.dragon, kind.elite)

    local textWidth = width - TITLE_INDENT
    block.title:SetWidth(textWidth)
    block.title:SetText(quest.t)
    local height = block.title:GetHeight()

    local count = 0
    local function AddLine(text, finished, dash)
        count = count + 1
        local line = GetLine(block, count)
        line.finished, line.isTime = finished, nil
        line.text:ClearAllPoints()
        line.text:SetPoint("TOPLEFT", block, "TOPLEFT", TITLE_INDENT + 12, -height - LINE_GAP)
        line.text:SetWidth(textWidth - 12)
        line.text:SetText(text)
        line.text:Show()
        WQ.SetShown(line.check, finished)
        WQ.SetShown(line.dash, dash and not finished)
        height = height + LINE_GAP + line.text:GetHeight()
        return line
    end

    if state == WQ.READY and #quest.ch > 0 then
        AddLine(L.READY, false, true)
    else
        for _, goal in ipairs(WQ.GetGoals(quest)) do
            AddLine(WQ.GoalText(goal), goal.finished, true)
        end
    end
    local left = WQ.SecondsLeft(quest)
    if left and left <= WQ.TIME_LOW and state ~= WQ.READY then
        local line = AddLine(L.TIME_LEFT:format(WQ.FormatTime(left)), false, false)
        line.isTime = true
        SetColor(line.text, left <= WQ.TIME_CRITICAL and COLORS.critical or COLORS.time)
    end

    for index = count + 1, #block.lines do
        local line = block.lines[index]
        line.finished = nil
        line.text:Hide()
        line.dash:Hide()
        line.check:Hide()
    end
    PaintBlock(block)
    height = math.max(height, 20)
    block:SetWidth(width)
    block:SetHeight(height)
    return height
end

-- ----------------------------------------------------------------------------
-- The block as a whole
-- ----------------------------------------------------------------------------

local function PaintToggle()
    local name = WQ.db.collapsed and "button-expand" or "button-collapse"
    WQ.SetAtlas(tracker.toggle.face, name .. (tracker.toggle.pressed and "-pressed" or ""))
end

local function CreateTracker()
    tracker = CreateFrame("Frame", "DCWorldQuestsTracker", UIParent)
    tracker:SetFrameStrata("LOW")
    tracker:SetWidth(DEFAULT_WIDTH)
    tracker:Hide()

    -- Retail's 300 wide bar on a narrower heading: it hangs over by 20 on both sides.
    local bar = WQ.NewTexture(tracker, "BACKGROUND", "tracker-header", false)
    bar:SetHeight(30)
    bar:SetPoint("TOPLEFT", tracker, "TOPLEFT", -20, 2)
    bar:SetPoint("TOPRIGHT", tracker, "TOPRIGHT", 20, 2)

    local title = tracker:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    title:SetFont("Fonts\\FRIZQT__.TTF", 15)
    title:SetShadowOffset(1, -1)
    title:SetShadowColor(0, 0, 0)
    title:SetPoint("LEFT", tracker, "TOPLEFT", 7, -HEADER_HEIGHT / 2)
    title:SetText(L.HEADER)

    local toggle = CreateFrame("Button", "DCWorldQuestsTrackerToggle", tracker)
    toggle:SetWidth(16)
    toggle:SetHeight(16)
    toggle:SetHitRectInsets(-4, -4, -4, -4)
    toggle:SetPoint("RIGHT", tracker, "TOPRIGHT", -12, -HEADER_HEIGHT / 2)     -- below the quest list's own button
    toggle.face = WQ.NewTexture(toggle, "ARTWORK", "button-collapse")
    toggle.face:SetPoint("CENTER")
    local shine = WQ.NewTexture(toggle, "HIGHLIGHT", "button-highlight")
    shine:SetPoint("CENTER")
    shine:SetBlendMode("ADD")
    toggle:SetScript("OnMouseDown", function()
        toggle.pressed = true
        PaintToggle()
    end)
    toggle:SetScript("OnMouseUp", function()
        toggle.pressed = nil
        PaintToggle()
    end)
    toggle:SetScript("OnClick", function()
        PlaySound("igMainMenuOptionCheckBoxOn")
        WQ:SetOption("collapsed", not WQ.db.collapsed)
    end)
    tracker.toggle = toggle

    -- The time lines, while the block is up.
    local elapsedTotal = 0
    tracker:SetScript("OnUpdate", function(_, elapsed)
        elapsedTotal = elapsedTotal + elapsed
        if elapsedTotal >= CLOCK_SECONDS then
            elapsedTotal = 0
            WQ:RefreshTracker()
        end
    end)

    placer = CreateFrame("Frame")
    placer:Hide()
    placer:SetScript("OnUpdate", function(self)
        self:Hide()
        if tracker:IsShown() then
            Place()
        end
    end)

    if WatchFrame then
        if WatchFrame_Update then
            hooksecurefunc("WatchFrame_Update", PlaceSoon)
        end
        hooksecurefunc(WatchFrame, "SetPoint", function(_, point)
            if point == "BOTTOMRIGHT" and reserved > 0 and not reserving then
                ReserveRoom(reserved)
            end
            PlaceSoon()
        end)
    end
end

-- In the log and not put away by hand, or tracked. The field entered last comes first, then the tracked one.
local function CollectQuests()
    local list = {}
    for position, quest in ipairs(WQ.order) do
        local state = WQ.GetState(quest)
        local inLog = state == WQ.IN_LOG or state == WQ.READY
        if inLog and not WQ.character.hidden[quest.q]
            or WQ.IsTracked(quest) and state ~= WQ.DONE and WQ.IsListed(quest) then
            list[#list + 1] = {
                quest = quest,
                entered = inLog and quest.entered or 0,
                tracked = WQ.IsTracked(quest) and 1 or 0,
                position = position,
            }
        end
    end
    table.sort(list, function(a, b)
        if a.entered ~= b.entered then
            return a.entered > b.entered
        elseif a.tracked ~= b.tracked then
            return a.tracked > b.tracked
        end
        return a.position < b.position
    end)
    return list
end

function WQ:RefreshTracker()
    if not self.character then
        return
    end

    local list = CollectQuests()
    if #list == 0 then
        if tracker and tracker:IsShown() then
            tracker:Hide()
            reserved = 0
            ReserveRoom(0)
        end
        return
    end
    if not tracker then
        CreateTracker()
    end

    local width = WatchFrame and (WatchFrame.collapsed and WATCHFRAME_EXPANDEDWIDTH or WatchFrame:GetWidth()) or 0
    width = width > 100 and width or DEFAULT_WIDTH
    tracker:SetWidth(width)

    local height = HEADER_HEIGHT
    local count = self.db.collapsed and 0 or math.min(#list, MAX_BLOCKS)
    for index = 1, count do
        local block = blocks[index]
        if not block then
            block = CreateBlock(index)
            blocks[index] = block
        end
        block:ClearAllPoints()
        block:SetPoint("TOPLEFT", tracker, "TOPLEFT", 0, -height - (index == 1 and 6 or BLOCK_GAP))
        height = height + (index == 1 and 6 or BLOCK_GAP) + DrawBlock(block, list[index].quest, width)
        block:Show()
    end
    for index = count + 1, #blocks do
        blocks[index]:Hide()
    end
    PaintToggle()

    tracker:SetHeight(height)
    tracker:Show()
    if reserved ~= height + COLUMN_GAP then
        reserved = height + COLUMN_GAP
        ReserveRoom(reserved)
    end
    Place()
    placer:Show()
end

function WQ.GetTracker()
    return tracker, blocks
end

-- Shift-click on the title. The quest comes back when its field is entered again or its pin is clicked.
function WQ:HideFromTracker(quest)
    self.character.hidden[quest.q] = true
    if WQ.IsTracked(quest) then
        self:SetTracked(nil)
    else
        self:RefreshTracker()
    end
end

local function Refresh()
    WQ:RefreshTracker()
end
WQ:Listen("QUESTS", Refresh)
WQ:Listen("PROGRESS", Refresh)
WQ:Listen("TRACKED", Refresh)
WQ:Listen("OPTIONS", Refresh)
