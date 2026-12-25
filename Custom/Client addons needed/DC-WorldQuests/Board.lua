--[[
    DC-WorldQuests Board.lua
    ========================

    The weekly quest "The World Awaits" as retail's emissary board (WorldMapBountyBoard) in the corner of the map, and
    beside it a second board of the same make for the Legion Assault.

    Retail has a tab for each of three factions and a marker for each quest a faction wants, four of them. We have one
    weekly quest and fifteen markers, so they are smaller; retail's row would end at seven. The assault's board has
    fewer markers and says how long the assault goes on or, between two of them, where the next one starts and when.
]]

local _, WQ = ...
local L = WQ.L

local ICON = "Interface\\Icons\\Spell_Arcane_TeleportDalaran"     -- the Kirin Tor give it
local MARKER_ROW = 192                  -- the room for the markers on the board
local MARKER_STEP = 25                  -- and their distance where there is more than enough of it
local TIME_GAP = 6                      -- between the assault's markers and its time
local BOARD_WIDTH, BOARD_STEP = 244, 250

local weeklyBoard, assaultBoard

-- ----------------------------------------------------------------------------
-- What both have
-- ----------------------------------------------------------------------------

-- getQuest returns what the board shows now, tooltip names its tooltip.
local function CreateBoard(name, tooltip, getQuest)
    local board = CreateFrame("Button", name, WorldMapFrame)
    board:SetWidth(BOARD_WIDTH)
    board:SetHeight(103)
    board:SetHitRectInsets(35, 35, 5, 5)
    board.markers = {}

    local plate = WQ.NewTexture(board, "BACKGROUND", "board")
    plate:SetPoint("BOTTOM")
    board.plate = plate

    -- The tab: icon, ring, check mark
    board.icon = board:CreateTexture(nil, "BORDER")
    board.icon:SetWidth(30)
    board.icon:SetHeight(30)
    board.icon:SetPoint("CENTER", plate, "CENTER", 0, 44)
    local ring = WQ.NewTexture(board, "ARTWORK", "board-ring-selected")
    ring:SetPoint("CENTER", plate, "CENTER", 0, 43)
    board.check = WQ.NewTexture(board, "OVERLAY", "check-big")
    board.check:SetPoint("CENTER", ring, "CENTER")

    board.name = board:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    board.name:SetFont("Fonts\\FRIZQT__.TTF", 13, "OUTLINE")
    board.name:SetWidth(170)
    board.name:SetHeight(14)
    board.name:SetPoint("CENTER", plate, "CENTER", 0, 17)

    board:SetScript("OnClick", function()
        local quest = getQuest()
        if quest and quest.st == WQ.READY and #quest.ch > 0 then
            WQ:OpenChoice(quest.q, quest.t, quest.ch)
        end
    end)
    board:SetScript("OnEnter", function(self)
        WQ.ShowTooltip(self, tooltip, getQuest(), "ANCHOR_RIGHT", 0, -50)
    end)
    board:SetScript("OnLeave", WQ.HideTooltip)
    board:Hide()
    return board
end

-- have of need markers, their middle at x, all of them within row
local function DrawMarkers(board, have, need, x, row)
    local step = need > 1 and math.min(MARKER_STEP, row / (need - 1)) or MARKER_STEP
    local size = math.min(25, math.floor(step * 1.35 + 0.5))
    local markers = board.markers
    for index = 1, need do
        local marker = markers[index]
        if not marker then
            marker = {
                disc = WQ.NewTexture(board, "ARTWORK", "board-marker"),
                check = board:CreateTexture(nil, "OVERLAY"),
            }
            markers[index] = marker
        end
        local done = index <= have
        local place = x + (index - (need + 1) / 2) * step
        WQ.SetAtlas(marker.disc, done and "board-marker" or "board-marker-gray", size, size)
        marker.disc:SetPoint("CENTER", board.plate, "CENTER", place, -11)
        marker.disc:Show()
        WQ.SetAtlas(marker.check, "check-big", size * 0.95, size * 0.83)
        marker.check:SetPoint("CENTER", board.plate, "CENTER", place + 1, -10)
        WQ.SetShown(marker.check, done)
    end
    for index = need + 1, #markers do
        markers[index].disc:Hide()
        markers[index].check:Hide()
    end
    return need > 0 and (need - 1) * step + size or 0
end

local function BoardsShown()
    local map = WQ.GetMapToDraw()
    return WQ.db.showBoard and not WQ.disabled and map ~= nil and map.map == WQ.Continent.map
end

-- ----------------------------------------------------------------------------
-- The weekly quest
-- ----------------------------------------------------------------------------

function WQ:RefreshBoard()
    if not weeklyBoard or not self.IsMapOpen() then
        return
    end

    local weekly = self.weekly
    local shown = weekly and BoardsShown()
    WQ.SetShown(weeklyBoard, shown)
    if not shown then
        return
    end

    WQ.RaiseAboveMap(weeklyBoard)
    weeklyBoard.name:SetText(weekly.t)
    WQ.SetShown(weeklyBoard.check, weekly.st == WQ.DONE)
    DrawMarkers(weeklyBoard, weekly.st == WQ.DONE and weekly.need or weekly.have, weekly.need, 0, MARKER_ROW)
    WQ.RefreshTooltip(weeklyBoard)
end

-- ----------------------------------------------------------------------------
-- The Legion Assault
-- ----------------------------------------------------------------------------

function WQ:RefreshAssaultBoard()
    if not assaultBoard or not self.IsMapOpen() then
        return
    end

    local assault, phase = self.assault, self.GetAssaultPhase()
    local shown = phase and BoardsShown()
    WQ.SetShown(assaultBoard, shown)
    if not shown then
        return
    end

    WQ.RaiseAboveMap(assaultBoard)
    assaultBoard:ClearAllPoints()       -- alone it takes the corner
    assaultBoard:SetPoint("BOTTOMLEFT", WorldMapDetailFrame, "BOTTOMLEFT", weeklyBoard:IsShown() and BOARD_STEP or 0,
        12)

    local time = assaultBoard.time
    time:ClearAllPoints()
    if phase == "running" then
        local done = assault.st == WQ.DONE
        assaultBoard.name:SetText(assault.t)
        WQ.SetShown(assaultBoard.check, done)
        time:SetText(WQ.FormatTime(assault.ends - GetTime()))
        local room = time:GetStringWidth() + TIME_GAP
        local width = DrawMarkers(assaultBoard, done and assault.need or assault.have, assault.need, -room / 2,
            math.max(MARKER_ROW - room, 60))
        time:SetPoint("LEFT", assaultBoard.plate, "CENTER", width / 2 - room / 2 + TIME_GAP, -11)
    else
        assaultBoard.name:SetText(L.ASSAULT)
        assaultBoard.check:Hide()
        DrawMarkers(assaultBoard, 0, 0, 0, MARKER_ROW)
        time:SetText(WQ.NextAssaultText())
        time:SetPoint("CENTER", assaultBoard.plate, "CENTER", 0, -11)
    end
    WQ.RefreshTooltip(assaultBoard)
end

-- ----------------------------------------------------------------------------

WQ:Listen("READY", function()
    if not WorldMapFrame or weeklyBoard then
        return
    end
    weeklyBoard = CreateBoard("DCWorldQuestsBoard", "weekly", function()
        return WQ.weekly
    end)
    weeklyBoard:SetPoint("BOTTOMLEFT", WorldMapDetailFrame, "BOTTOMLEFT", 0, 12)
    SetPortraitToTexture(weeklyBoard.icon, ICON)

    assaultBoard = CreateBoard("DCWorldQuestsAssaultBoard", "assault", function()
        return WQ.assault
    end)
    WQ.SetAtlas(assaultBoard.icon, "portal", 33, 34)
    assaultBoard.time = assaultBoard:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    WQ:RefreshBoard()
    WQ:RefreshAssaultBoard()
end)

local function Refresh()
    WQ:RefreshBoard()
    WQ:RefreshAssaultBoard()
end
WQ:Listen("WEEKLY", Refresh)
WQ:Listen("OPTIONS", Refresh)
