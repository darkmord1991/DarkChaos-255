-- =====================================================================
--  DarkChaos_WayLines.lua
--  The running path of a dungeon, drawn on a picture of its floor: a line
--  from the entrance to the last boss that changes its colour on the way
--  (blue, green, yellow, red), arrows in the direction of the walk, dashes
--  where a boss is at a dead end and you walk there and back.
--
--  DarkChaos_Ways.lua (generated) has the paths. Two pictures use this file:
--  the map page of the journal (DarkChaos_MapPage.lua) and the client's own
--  map of the dungeon (key M), whose part is at the end of this file. Which
--  bosses are dead the server tells the boss tracker (DCBossTracker.lua); the
--  stretch to the next one is drawn stronger, what lies behind you fades.
--  Where the way is no walk the line ends: DarkChaos_WayMarks.lua.
-- =====================================================================

DCJournal = DCJournal or {}
DCJournal.mapWays = DCJournal.mapWays or {}
DCJournal.encounterBoss = DCJournal.encounterBoss or {}

local L_FLOOR, L_LEG, L_SIDE, L_FROM, L_TO, L_POINTS = 1, 2, 3, 4, 5, 6     -- mapWays[].lines

local LINE = "Interface\\AddOns\\DC-Journal\\Textures\\WayLine"
local ARROW = "Interface\\AddOns\\DC-Journal\\Textures\\WayArrow"
local NUMBERS = "Interface\\WorldMap\\UI-QuestPOI-NumberIcons"
local GLOW = "Interface\\WorldMap\\UI-QuestPOI-IconGlow"

-- In pixels of the journal's picture (560 wide); a larger picture gets them larger.
local WIDTH, RIM, PIECE = 3, 1.3, 30
local DASH, GAP = 7, 6
local ARROW_SIZE, ARROW_STEP = 13, 75
local PICTURE = 560
local MARK = 0.75           -- the marks on the client's own map, against those of the journal

local COLOURS = { { 0.25, 0.65, 1 }, { 0.3, 0.9, 0.4 }, { 1, 0.85, 0.2 }, { 1, 0.25, 0.15 } }

local function Colour(done)
    local at = math.min(math.max(done, 0), 1) * (#COLOURS - 1)
    local k = math.min(math.floor(at), #COLOURS - 2)
    local a, b, t = COLOURS[k + 1], COLOURS[k + 2], at - k
    return a[1] + (b[1] - a[1]) * t, a[2] + (b[2] - a[2]) * t, a[3] + (b[3] - a[3]) * t
end

-- Turns a texture around its middle; north is up, angles run against the clock like GetPlayerFacing.
function DCJournal.TurnTexture(texture, angle)
    local c, s = math.cos(angle) / 2, math.sin(angle) / 2
    texture:SetTexCoord(0.5 - c + s, 0.5 - s - c, 0.5 - c - s, 0.5 - s + c, 0.5 + c + s, 0.5 + s - c, 0.5 + c - s, 0.5 + s + c)
end

function DCJournal.PathShown()
    return not (DCJournalDB and DCJournalDB.hidePath)
end

function DCJournal.ShowPath(shown)
    DCJournalDB = DCJournalDB or {}
    DCJournalDB.hidePath = not shown or nil
end

-- The bosses of a page, numbered as the path meets them; those without a place on it, and pages without a path, follow the
-- order of the journal. { id, name, number }
function DCJournal.BossesByNumber(instanceID)
    local way, leg = DCJournal.mapWays[instanceID], {}
    for n, id in ipairs(way and way.bosses or {}) do leg[id] = n end
    local bosses, index = {}, 1
    local name, _, id = EJ_GetEncounterInfoByIndex(index, instanceID)
    while id do
        bosses[index] = { id = id, name = name, number = leg[id] or 1000 + index }
        index = index + 1
        name, _, id = EJ_GetEncounterInfoByIndex(index, instanceID)
    end
    table.sort(bosses, function(a, b) return a.number < b.number end)
    for number, boss in ipairs(bosses) do boss.number = number end
    return bosses
end

-- What the server says about the bosses of a page: { killed = { [encounter] = true }, next = encounter, leg = its place on
-- the path, coming = { [encounter] = true } }. Empty outside of the instance. A boss the server does not report is never the
-- next one. coming = the next one and those who share his report: one of the four of a cache, the champions of both factions.
function DCJournal.Progress(instanceID)
    local progress = { killed = {}, coming = {}, done = 0 }
    local page, tracker = DCJournal.mapPages[instanceID], DCBossTracker and DCBossTracker.state
    if not page or not page.map or not tracker or tracker.mapId ~= page.map or #tracker.bosses == 0 then return progress end

    local known = {}
    for _, boss in ipairs(tracker.bosses) do
        local ids = DCJournal.encounterBoss[boss.id]
        if type(ids) == "number" then ids = { ids } end
        for _, id in ipairs(ids or {}) do
            known[id] = ids
            if boss.killed then progress.killed[id] = true end
        end
    end

    local way, order = DCJournal.mapWays[instanceID], nil
    if way then
        order = way.bosses
    else
        order = {}
        for index, boss in ipairs(JOURNALENCOUNTER[instanceID] or {}) do order[index] = boss end
        table.sort(order, function(a, b) return (a[12] or 0) < (b[12] or 0) end)
        for index, boss in ipairs(order) do order[index] = boss[1] end
    end
    for leg, id in ipairs(order) do
        if progress.killed[id] then
            progress.done = leg
        elseif known[id] and not progress.next then
            progress.next, progress.leg = id, leg
        end
    end
    -- the dead ones behind the next one were killed out of turn: what counts is how far the walk is done
    if progress.next then
        progress.done = 0
        for _, id in ipairs(known[progress.next]) do progress.coming[id] = true end
        for leg = 1, progress.leg - 1 do
            if progress.killed[order[leg]] then progress.done = leg end
        end
    end
    return progress
end

-- "later", "next" or "done": a leg of the path.
local function Stage(progress, leg)
    if leg <= progress.done then return "done" end
    return progress.leg and leg <= progress.leg and "next" or "later"
end

local function Take(canvas, kind)
    local pool = canvas[kind]
    pool.used = pool.used + 1
    local texture = pool[pool.used]
    if not texture then
        texture = canvas:CreateTexture(nil, kind == "rims" and "BORDER" or kind == "lines" and "ARTWORK" or "OVERLAY")
        texture:SetTexture(kind == "arrows" and ARROW or LINE)
        pool[pool.used] = texture
    end
    texture:Show()
    return texture
end

local function Stretch(canvas, ax, ay, bx, by, width, rim, done, alpha)
    local long = math.sqrt((bx - ax) ^ 2 + (by - ay) ^ 2)
    if long < 0.1 then return end
    -- a little too long at both ends: so no gap opens at a corner
    local dx, dy = (bx - ax) / long * width / 3, (by - ay) / long * width / 3
    local under, line = Take(canvas, "rims"), Take(canvas, "lines")
    DrawRouteLine(under, canvas, ax - dx, -ay + dy, bx + dx, -by - dy, width + 2 * rim, "TOPLEFT")
    DrawRouteLine(line, canvas, ax - dx, -ay + dy, bx + dx, -by - dy, width, "TOPLEFT")
    under:SetVertexColor(0.08, 0.04, 0, alpha)
    local r, g, b = Colour(done)
    line:SetVertexColor(r, g, b, alpha)
end

function DCJournal.NewCanvas(parent, level)
    local canvas = CreateFrame("Frame", nil, parent)
    canvas:SetFrameLevel(level)
    canvas.rims, canvas.lines, canvas.arrows = { used = 0 }, { used = 0 }, { used = 0 }
    return canvas
end

-- Draws the path of a page on one floor. The canvas lies over the whole picture, which is width x height.
function DCJournal.DrawWay(canvas, instanceID, floor, width, height, progress)
    for _, kind in ipairs({ "rims", "lines", "arrows" }) do canvas[kind].used = 0 end

    local way = DCJournal.PathShown() and DCJournal.mapWays[instanceID]
    local size = width / PICTURE
    for _, line in ipairs(way and way.lines or {}) do
        if line[L_FLOOR] == floor then
            local stage = Stage(progress, line[L_LEG])
            local alpha = stage == "done" and 0.4 or 1
            local thick, rim = (stage == "next" and WIDTH * 1.5 or WIDTH) * size, RIM * size
            local side = line[L_SIDE] == 1

            local whole = 0
            for i = L_POINTS, #line - 3, 2 do
                whole = whole + math.sqrt(((line[i + 2] - line[i]) * width) ^ 2 + ((line[i + 3] - line[i + 1]) * height) ^ 2)
            end
            local gone, arrow = 0, ARROW_STEP * size / 2
            if whole < ARROW_STEP * size then arrow = whole / 2 end         -- a short line gets its arrow in the middle
            for i = L_POINTS, #line - 3, 2 do
                local ax, ay = line[i] * width, line[i + 1] * height
                local bx, by = line[i + 2] * width, line[i + 3] * height
                local long = math.sqrt((bx - ax) ^ 2 + (by - ay) ^ 2)
                if long > 0 then
                    local function At(d) return ax + (bx - ax) * d / long, ay + (by - ay) * d / long end
                    local function Done(d) return line[L_FROM] + (line[L_TO] - line[L_FROM]) * (gone + d) / whole end
                    if side then
                        -- the dashes run on around the corners
                        local step = (DASH + GAP) * size
                        local from = -(gone % step)
                        while from < long do
                            local a, b = math.max(from, 0), math.min(from + DASH * size, long)
                            if b > a then
                                local px, py = At(a)
                                local qx, qy = At(b)
                                Stretch(canvas, px, py, qx, qy, thick * 0.85, rim, Done((a + b) / 2), alpha)
                            end
                            from = from + step
                        end
                    else
                        local pieces = math.ceil(long / (PIECE * size))
                        for n = 1, pieces do
                            local px, py = At(long * (n - 1) / pieces)
                            local qx, qy = At(long * n / pieces)
                            Stretch(canvas, px, py, qx, qy, thick, rim, Done(long * (n - 0.5) / pieces), alpha)
                        end
                        while arrow <= gone + long do
                            local x, y = At(arrow - gone)
                            if whole > 2 * ARROW_SIZE * size then
                                local tip = Take(canvas, "arrows")
                                tip:SetSize(ARROW_SIZE * size, ARROW_SIZE * size)
                                tip:ClearAllPoints()
                                tip:SetPoint("CENTER", canvas, "TOPLEFT", x, -y)
                                tip:SetAlpha(alpha)
                                DCJournal.TurnTexture(tip, math.atan2(ax - bx, ay - by))
                            end
                            arrow = arrow + ARROW_STEP * size
                        end
                    end
                end
                gone = gone + long
            end
        end
    end
    for _, kind in ipairs({ "rims", "lines", "arrows" }) do
        for i = canvas[kind].used + 1, #canvas[kind] do canvas[kind][i]:Hide() end
    end
end

-- --- the client's own map (key M) --------------------------------------

local board         -- a frame over the picture of the client's map: the path, the numbers of the bosses, the switch

-- The page whose map is shown, and its floor.
local function ShownPage()
    local area, level = GetCurrentMapAreaID(), GetCurrentMapDungeonLevel()
    local id = DCJournal.instanceByUiMapArea and DCJournal.instanceByUiMapArea[area] or DCJournal.GetWing(area, level)
    local page = id and DCJournal.mapPages[id]
    if DCJournal.IsLocked and id and DCJournal.IsLocked(id) then return nil end     -- DarkChaos_Lock.lua
    if page and page.floors and DCJournal.mapWays[id] then return id, DCJournal.FloorOfLevel(page, level) end
    return nil
end

local function BossDisc(index)
    local pin = board.pins[index]
    if not pin then
        pin = CreateFrame("Frame", nil, board)
        pin:SetFrameLevel(board:GetFrameLevel() + 2)
        pin.glow = pin:CreateTexture(nil, "BACKGROUND")
        pin.glow:SetTexture(GLOW)
        pin.glow:SetBlendMode("ADD")
        pin.glow:SetPoint("CENTER")
        pin.disc = pin:CreateTexture(nil, "ARTWORK")
        pin.disc:SetTexture(NUMBERS)
        pin.disc:SetTexCoord(0.375, 0.5, 0.375, 0.5)
        pin.disc:SetAllPoints()
        pin.digits = pin:CreateTexture(nil, "OVERLAY")
        pin.digits:SetTexture(NUMBERS)
        pin.digits:SetAllPoints()
        pin:EnableMouse(true)
        pin:SetScript("OnEnter", function(self)
            WorldMapTooltip:SetOwner(self, "ANCHOR_RIGHT")
            WorldMapTooltip:SetText(self.name, 1, 1, 1)
            if self.line then WorldMapTooltip:AddLine(self.line) end
            WorldMapTooltip:Show()
        end)
        pin:SetScript("OnLeave", function() WorldMapTooltip:Hide() end)
        board.pins[index] = pin
    end
    return pin
end

local function DrawBoard(id, floor)
    local width, height = WorldMapDetailFrame:GetWidth(), WorldMapDetailFrame:GetHeight()
    local progress = DCJournal.Progress(id)
    DCJournal.DrawWay(board.canvas, id, floor, width, height, progress)
    board.switch:SetChecked(DCJournal.PathShown())

    local used, taken = 0, {}
    for _, entry in ipairs(DCJournal.BossesByNumber(id)) do
        local boss = entry.id
        local place = DCJournal.bossPlaces[boss]
        if place and place[1] == floor and DCJournal.PathShown() then
            used = used + 1
            local pin = BossDisc(used)
            local size = 26 * board.size
            pin:SetSize(size, size)
            pin.glow:SetSize(size * 2.4, size * 2.4)
            pin:ClearAllPoints()
            pin:SetPoint("CENTER", WorldMapDetailFrame, "TOPLEFT", place[2] * width, -place[3] * height)
            DCJournal.MarkBoss(pin, boss, entry.number, progress)
            pin.name = entry.name
            pin.line = progress.coming[boss] and DCEJ_MAP_NEXT or progress.killed[boss] and DCEJ_MAP_KILLED or nil
            pin.glow:SetShown(progress.coming[boss] or false)
            pin:Show()
            taken[used] = { place[2] * width, place[3] * height, size / 2, size / 2 }
        end
    end
    for i = used + 1, #board.pins do board.pins[i]:Hide() end

    local out = board.out or {}
    board.out = nil
    DCJournal.DrawMarks(board, id, floor, width, height, width / PICTURE * MARK * board.size, progress, taken, out[1], out[2])
end

-- The number of a boss: grey when he is dead, green when he is the next one.
function DCJournal.MarkBoss(pin, boss, number, progress)
    local column, row = (number - 1) % 8, math.floor((number - 1) / 8)
    pin.digits:SetTexCoord(column / 8, (column + 1) / 8, row / 8, (row + 1) / 8)
    local killed, coming = progress.killed[boss], progress.coming[boss]
    pin.disc:SetDesaturated(killed and 1 or nil)
    pin.digits:SetDesaturated(killed and 1 or nil)
    if coming then
        pin.disc:SetVertexColor(0.35, 1, 0.35)
    elseif killed then
        pin.disc:SetVertexColor(0.55, 0.55, 0.55)
    else
        pin.disc:SetVertexColor(1, 1, 1)
    end
    pin.digits:SetAlpha(killed and 0.6 or 1)
end

local function BuildBoard()
    board = CreateFrame("Frame", "EncounterJournalWorldMapPath", WorldMapButton)
    board:SetAllPoints(WorldMapDetailFrame)
    board:SetFrameLevel(WorldMapButton:GetFrameLevel() + 1)
    board.pins = {}
    board.canvas = DCJournal.NewCanvas(board, board:GetFrameLevel())
    board.canvas:SetAllPoints()
    DCJournal.TakeMarks(board, WorldMapTooltip, board:GetFrameLevel() + 3, function(floor, x, y)
        local level = DCJournal.LevelOfFloor(DCJournal.mapPages[board.markPage], floor)
        board.key, board.out = nil, { x, y }
        SetDungeonMapLevel(level)
    end)

    local switch = CreateFrame("CheckButton", "EncounterJournalWorldMapPathSwitch", board, "UICheckButtonTemplate")
    switch:SetSize(26, 26)
    switch:SetFrameLevel(board:GetFrameLevel() + 3)
    switch:SetPoint("BOTTOMLEFT", 12, 10)
    _G[switch:GetName() .. "Text"]:SetText(DCEJ_MAP_PATH)
    switch:SetScript("OnClick", function(self)
        DCJournal.ShowPath(self:GetChecked() and true or false)
        board.key = nil
    end)
    switch:SetScript("OnEnter", function(self)
        WorldMapTooltip:SetOwner(self, "ANCHOR_RIGHT")
        WorldMapTooltip:SetText(DCEJ_MAP_PATH, 1, 1, 1)
        WorldMapTooltip:AddLine(DCEJ_MAP_PATH_HINT, nil, nil, nil, 1)
        WorldMapTooltip:Show()
    end)
    switch:SetScript("OnLeave", function() WorldMapTooltip:Hide() end)
    board.switch = switch
end

-- Draws again only when something has changed: the map, the size of its window, a boss.
local function Refresh()
    local id, floor = ShownPage()
    if not id then
        if board then board:Hide() board.key = nil end
        return
    end
    if not board then BuildBoard() end
    board:Show()

    -- the small window shows the picture at little more than half its size: lines and numbers grow against that
    local scale = WorldMapDetailFrame:GetEffectiveScale() / UIParent:GetEffectiveScale()
    board.size = math.min(math.max(0.85 / scale, 1), 1.6)
    local dead = {}
    for _, boss in ipairs(DCBossTracker and DCBossTracker.state.bosses or {}) do dead[#dead + 1] = boss.killed and "1" or "0" end
    local key = table.concat({ id, floor, string.format("%.2f", scale), tostring(DCJournal.PathShown()),
        tostring(DCBossTracker and DCBossTracker.state.mapId), table.concat(dead) }, " ")
    if key ~= board.key then
        board.key = key
        DrawBoard(id, floor)
    end
end

local watch = CreateFrame("Frame", nil, WorldMapFrame)
watch:RegisterEvent("WORLD_MAP_UPDATE")
watch:SetScript("OnEvent", function() if WorldMapFrame:IsShown() then Refresh() end end)
watch:SetScript("OnShow", Refresh)
watch:SetScript("OnUpdate", function(self, elapsed)
    self.wait = (self.wait or 0) - elapsed
    if self.wait <= 0 then
        self.wait = 0.5
        Refresh()
    end
end)
