--[[
    DC-WorldQuests Tooltip.lua
    ==========================

    What a quest looks like in a tooltip (retail: TaskPOI_OnEnter, GameTooltip_AddQuest), and the item data for it.

    The stock client knows an item's name only after the server has told it. A tooltip that misses one is drawn again
    until the names are there.
]]

local _, WQ = ...
local L = WQ.L

local REDRAW_SECONDS = 0.2
local REDRAW_TRIES = 25

local GREY, WHITE, GOLD, RED, GREEN = { 0.6, 0.6, 0.6 }, { 1, 1, 1 }, { 1, 0.82, 0 }, { 1, 0.1, 0.1 }, { 0.1, 1, 0.1 }

-- ----------------------------------------------------------------------------
-- Items
-- ----------------------------------------------------------------------------

local scanner
local asked = {}

-- Ask the server for an item, once per session. (SetOwner before every SetHyperlink, or nothing is sent.)
local function AskForItem(itemId)
    if asked[itemId] then
        return
    end
    asked[itemId] = true
    if not scanner then
        scanner = CreateFrame("GameTooltip", "DCWorldQuestsScanTooltip", nil, "GameTooltipTemplate")
    end
    scanner:SetOwner(WorldFrame, "ANCHOR_NONE")
    scanner:SetHyperlink("item:" .. itemId)
    scanner:Hide()
end

-- name, its colour as { r, g, b }, icon, and whether the client knows the item yet
function WQ.GetItem(itemId)
    local name, _, quality = GetItemInfo(itemId)
    local icon = GetItemIcon(itemId) or "Interface\\Icons\\INV_Misc_QuestionMark"
    if not name then
        AskForItem(itemId)
        return L.RETRIEVING, RED, icon, false
    end
    local color = ITEM_QUALITY_COLORS[quality or 1]
    return name, color and { color.r, color.g, color.b } or WHITE, icon, true
end

-- ----------------------------------------------------------------------------
-- Lines
-- ----------------------------------------------------------------------------

local complete      -- false when a line of the tooltip being filled misses its item

local function AddLine(tooltip, text, color, wrap)
    tooltip:AddLine(text, color[1], color[2], color[3], wrap)
end

local function AddItem(tooltip, itemId, count)
    local name, color, icon, known = WQ.GetItem(itemId)
    complete = complete and known
    if (count or 1) > 1 then
        name = name .. " x" .. count
    end
    AddLine(tooltip, ("|T%s:16:16:0:0:64:64:5:59:5:59|t %s"):format(icon, name), color)
end

local function AddRewards(tooltip, quest)
    if (quest.g or 0) > 0 then
        AddLine(tooltip, WQ.FormatMoney(quest.g), WHITE)
    end
    for _, reputation in ipairs(quest.rep or {}) do
        AddLine(tooltip, L.REPUTATION:format(reputation[2], WQ.FactionName(reputation[1])), WHITE)
    end
    for _, item in ipairs(quest.it or {}) do
        AddItem(tooltip, item[1], item[2])
    end
    if quest.ch and #quest.ch > 0 then
        AddLine(tooltip, L.CHOOSE, GOLD)
        for _, item in ipairs(quest.ch) do
            AddItem(tooltip, item[1], item[2])
        end
    end
end

local function AddTimeLeft(tooltip, seconds)
    if seconds then
        local color = seconds <= WQ.TIME_CRITICAL and "|cffff2020" or "|cffffffff"
        AddLine(tooltip, L.TIME_LEFT:format(color .. WQ.FormatTime(seconds) .. "|r"), GOLD)
    end
end

-- Title, kind and zone, faction, time left, goals, rewards.
local function FillQuest(tooltip, quest)
    local kind = WQ.KINDS[quest.k]
    local state = WQ.GetState(quest)
    AddLine(tooltip, quest.t, kind.color)
    local tag = (WQ.PROFESSIONS[quest.sk] or kind).name
    tooltip:AddDoubleLine(tag, WQ.ZoneName(quest), 1, 1, 1, 0.6, 0.6, 0.6)
    if quest.rep[1] then
        AddLine(tooltip, WQ.FactionName(quest.rep[1][1]), GOLD)
    end
    if state ~= WQ.DONE then
        AddTimeLeft(tooltip, WQ.SecondsLeft(quest))
    end
    if quest.p > 1 then
        AddLine(tooltip, L.GROUP:format(quest.p), WHITE)
    end
    local missingLevel = WQ.MissingLevel(quest)
    if missingLevel then
        AddLine(tooltip, L.LEVEL:format(missingLevel), RED)
    end

    for _, goal in ipairs(WQ.GetGoals(quest)) do
        AddLine(tooltip, QUEST_DASH .. WQ.GoalText(goal), goal.finished and GREY or WHITE, true)
    end
    if state == WQ.DONE then
        AddLine(tooltip, L.DONE, GREEN)
    elseif state == WQ.READY and #quest.ch > 0 then
        AddLine(tooltip, L.READY, GREEN)
    end

    if state ~= WQ.DONE then
        tooltip:AddLine(" ")
        AddLine(tooltip, L.REWARDS, GOLD)
        AddRewards(tooltip, quest)
    end
end

-- The block's tooltip: what the quest will bring.
local function FillRewards(tooltip, quest)
    AddLine(tooltip, quest.t, WQ.KINDS[quest.k].color)
    AddLine(tooltip, L.REWARD_TOOLTIP, GOLD, true)
    tooltip:AddLine(" ")
    AddRewards(tooltip, quest)
    tooltip:AddLine(" ")
    AddLine(tooltip, L.SHIFT_HIDE, GREY)
end

local function FillWeekly(tooltip, weekly)
    AddLine(tooltip, weekly.t, WHITE)
    if weekly.st ~= WQ.DONE then
        AddTimeLeft(tooltip, WQ.SecondsLeft(weekly))
    end
    AddLine(tooltip, L.BOARD_DESCRIPTION:format(weekly.need), GOLD, true)
    tooltip:AddLine(" ")
    AddLine(tooltip, QUEST_DASH .. ("%d/%d %s"):format(weekly.have, weekly.need, L.BOARD_GOAL),
        weekly.have >= weekly.need and GREY or WHITE)
    if weekly.st == WQ.DONE then
        AddLine(tooltip, L.DONE, GREEN)
    elseif weekly.st == WQ.READY then
        AddLine(tooltip, L.READY, GREEN)
    end
    if weekly.st ~= WQ.DONE then
        tooltip:AddLine(" ")
        AddLine(tooltip, L.REWARDS, GOLD)
        AddRewards(tooltip, weekly)
    end
end

-- The assault that runs, or when and where the next one starts.
local function FillAssault(tooltip, assault)
    local phase = WQ.GetAssaultPhase()
    local running = phase == "running"
    local done = running and assault.st == WQ.DONE
    AddLine(tooltip, running and assault.t or L.ASSAULT, WHITE)
    if running then
        AddTimeLeft(tooltip, assault.ends - GetTime())
        AddLine(tooltip, L.ASSAULT_DESCRIPTION:format(assault.need), GOLD, true)
        tooltip:AddLine(" ")
        AddLine(tooltip, QUEST_DASH .. ("%d/%d %s"):format(done and assault.need or assault.have, assault.need,
            L.ASSAULT_GOAL), (done or assault.have >= assault.need) and GREY or WHITE)
        if done then
            AddLine(tooltip, L.DONE, GREEN)
        elseif assault.st == WQ.READY and #assault.ch > 0 then
            AddLine(tooltip, L.READY, GREEN)
        end
    else
        AddLine(tooltip, L.ASSAULT_NEXT_DESCRIPTION, GOLD, true)
    end
    local following = WQ.NextAssaultText()
    if following then
        tooltip:AddLine(" ")
        AddLine(tooltip, following, WHITE)
    end
    if running and not done and (assault.g > 0 or #assault.ch > 0) then
        tooltip:AddLine(" ")
        AddLine(tooltip, L.REWARDS, GOLD)
        AddRewards(tooltip, assault)
    end
end

-- ----------------------------------------------------------------------------
-- Showing
-- ----------------------------------------------------------------------------

local shown = {}    -- owner, fill, quest, tooltip, tries
local redraw = CreateFrame("Frame")
redraw:Hide()

local function Draw()
    local tooltip = shown.tooltip
    if shown.anchor then
        tooltip:SetOwner(shown.owner, unpack(shown.anchor))
    else
        tooltip:SetOwner(shown.owner, "ANCHOR_RIGHT")
    end
    tooltip:ClearLines()
    complete = true
    shown.fill(tooltip, shown.quest)
    tooltip:Show()
    WQ.SetShown(redraw, not complete and shown.tries < REDRAW_TRIES)
end

redraw:SetScript("OnUpdate", function(self, elapsed)
    self.elapsed = (self.elapsed or 0) + elapsed
    if self.elapsed < REDRAW_SECONDS then
        return
    end
    self.elapsed = 0
    shown.tries = shown.tries + 1
    if shown.owner and shown.owner:IsVisible() and shown.tooltip:IsOwned(shown.owner) then
        Draw()
    else
        self:Hide()
    end
end)

-- The full-screen map of the stock client hides everything under UIParent, GameTooltip too.
local function PickTooltip()
    if WorldMapTooltip and WQ.IsMapOpen() and not UIParent:IsVisible() then
        return WorldMapTooltip
    end
    return GameTooltip
end

local FILLERS = { quest = FillQuest, rewards = FillRewards, weekly = FillWeekly, assault = FillAssault }

function WQ.ShowTooltip(owner, what, quest, ...)
    shown.owner, shown.fill, shown.quest = owner, FILLERS[what], quest
    shown.anchor = select("#", ...) > 0 and { ... } or nil
    shown.tooltip, shown.tries = PickTooltip(), 0
    Draw()
end

function WQ.HideTooltip()
    redraw:Hide()
    if shown.tooltip and shown.tooltip:IsOwned(shown.owner) then
        shown.tooltip:Hide()
    end
    shown.owner = nil
end

-- The same tooltip again with what is true now.
function WQ.RefreshTooltip(owner)
    if shown.owner == owner and shown.tooltip:IsOwned(owner) then
        Draw()
    end
end

-- Several choices are coming up: have their names before the window opens.
function WQ.PrepareItems(items)
    for _, item in ipairs(items) do
        WQ.GetItem(item[1])
    end
end
