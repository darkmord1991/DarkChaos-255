-- =====================================================================
--  DarkChaos_WayMarks.lua
--  Where the running path (DarkChaos_WayLines.lua) is no walk: lifts,
--  teleports, jumps down, rides. The line ends there. A mark shows where you
--  leave, a smaller one where you come out; under the mouse both of them
--  shine, and a click goes on to the other floor.
--
--  The marks are the jumps of DarkChaos_Ways.lua. The map page of the journal
--  and the client's own map of the dungeon (key M) both draw them.
-- =====================================================================

DCJournal = DCJournal or {}

-- mapWays[].jumps; a floor is false when no picture shows that end
local J_LEG, J_KIND, J_FLOOR, J_X, J_Y, J_TO, J_TOX, J_TOY = 1, 2, 3, 4, 5, 6, 7, 8

local ICONS = "Interface\\Minimap\\ObjectIconsAtlas"            -- 1024 x 1024
local GLOW = "Interface\\WorldMap\\UI-QuestPOI-IconGlow"
local UP, DOWN = { 806, 819, 115, 129 }, { 806, 819, 99, 113 }
local BOOT, SWIRL, GRYPHON, DOOR = { 591, 619, 963, 992 }, { 693, 721, 520, 550 }, { 863, 891, 416, 450 }, { 0, 27, 992, 1018 }

-- The kinds of _tools/dc-journal/ej_cross.py: name, icon; a lift has two arrows.
local KINDS = {
    { DCEJ_MAP_JUMP, BOOT },
    { DCEJ_MAP_LIFT, UP, DOWN },
    { DCEJ_MAP_PORTAL, SWIRL },
    { DCEJ_MAP_JUMP, BOOT },
    { DCEJ_MAP_RIDE, GRYPHON },
    { DCEJ_MAP_PASSAGE, DOOR },
}

-- In pixels of the journal's picture; a larger picture gets them larger.
local LEAVE, ARRIVE = 20, 14
local SAME, BESIDE = 5, 16          -- nearer than this: one mark; nearer than this: side by side

-- The marks of one floor, those where you leave first.
local function Marks(way, floor, width, height, size, progress)
    local marks = {}
    local function Add(jump, leaves, x, y, to, toX, toY)
        local mark = { jump = jump, leaves = leaves, x = x * width, y = y * height, to = to, toX = toX, toY = toY,
            done = jump[J_LEG] <= progress.done }
        -- a lift that is taken twice: what lies ahead counts more than what is done, leaving more than coming out
        mark.weight = (mark.done and 0 or 2) + (leaves and 1 or 0)
        for i, other in ipairs(marks) do
            if math.abs(other.x - mark.x) < SAME * size and math.abs(other.y - mark.y) < SAME * size then
                if mark.weight > other.weight then marks[i] = mark end
                return
            end
        end
        marks[#marks + 1] = mark
    end
    for _, jump in ipairs(way.jumps or {}) do
        if jump[J_FLOOR] == floor then Add(jump, true, jump[J_X], jump[J_Y], jump[J_TO], jump[J_TOX], jump[J_TOY]) end
    end
    for _, jump in ipairs(way.jumps or {}) do
        if jump[J_TO] == floor then Add(jump, false, jump[J_TOX], jump[J_TOY], jump[J_FLOOR], jump[J_X], jump[J_Y]) end
    end
    return marks
end

-- The boss to whom a leg leads. The path knows the bosses of all difficulties, the journal lists those of the chosen one.
local function NameOfLeg(instanceID, leg)
    local names, bosses = {}, DCJournal.mapWays[instanceID].bosses
    for _, boss in ipairs(DCJournal.BossesByNumber(instanceID)) do names[boss.id] = boss.name end
    for n = leg, #bosses do
        if names[bosses[n]] then return names[bosses[n]] end
    end
end

local function Shine(owner, jump)
    for _, pin in ipairs(owner.marks) do
        pin.glow:SetShown(pin.mark ~= nil and (pin.mark.jump == jump or pin.found) or false)
    end
end

local function OnEnter(self)
    local owner, mark = self:GetParent(), self.mark
    local tip, page = owner.markTip, DCJournal.mapPages[owner.markPage]
    local name = KINDS[mark.jump[J_KIND]][1]
    local away = mark.to and mark.to ~= owner.markFloor

    Shine(owner, mark.jump)
    tip:SetOwner(self, "ANCHOR_RIGHT")
    tip:SetText(mark.leaves and name or DCEJ_MAP_ARRIVAL, 1, 1, 1)
    if mark.leaves then
        local boss = NameOfLeg(owner.markPage, mark.jump[J_LEG])
        if boss then tip:AddLine(DCEJ_MAP_MARK_LEG:format(boss), 0.35, 1, 0.35) end
        if away then tip:AddLine(DCEJ_MAP_STAIR:format(DCJournal.FloorName(page, mark.to))) end
    else
        tip:AddLine(away and DCEJ_MAP_ARRIVAL_FROM:format(name, DCJournal.FloorName(page, mark.to)) or name)
    end
    if away then tip:AddLine(mark.leaves and DCEJ_MAP_STAIR_HINT or DCEJ_MAP_ARRIVAL_HINT) end
    tip:Show()
end

local function OnLeave(self)
    Shine(self:GetParent())
    self:GetParent().markTip:Hide()
end

local function OnClick(self)
    local owner, mark = self:GetParent(), self.mark
    if mark.to and mark.to ~= owner.markFloor then
        owner.markTip:Hide()
        owner.markGo(mark.to, mark.toX, mark.toY)
    end
end

local function Cell(texture, cell)
    texture:SetTexCoord(cell[1] / 1024, cell[2] / 1024, cell[3] / 1024, cell[4] / 1024)
end

local function Pin(owner, index)
    local pin = owner.marks[index]
    if not pin then
        pin = CreateFrame("Button", nil, owner)
        pin.glow = pin:CreateTexture(nil, "BACKGROUND")
        pin.glow:SetTexture(GLOW)
        pin.glow:SetBlendMode("ADD")
        pin.glow:SetPoint("CENTER")
        pin.icon, pin.second = pin:CreateTexture(nil, "ARTWORK"), pin:CreateTexture(nil, "ARTWORK")
        pin.icon:SetTexture(ICONS)
        pin.second:SetTexture(ICONS)
        pin:SetScript("OnEnter", OnEnter)
        pin:SetScript("OnLeave", OnLeave)
        pin:SetScript("OnClick", OnClick)
        owner.marks[index] = pin
    end
    return pin
end

local function SetIcon(pin, kind, edge)
    local _, first, second = unpack(KINDS[kind])
    pin.icon:ClearAllPoints()
    Cell(pin.icon, first)
    pin.second:SetShown(second ~= nil)
    if second then
        pin.icon:SetSize(edge * 0.62, edge * 0.62)
        pin.icon:SetPoint("BOTTOM", pin, "CENTER")
        pin.second:SetSize(edge * 0.62, edge * 0.62)
        pin.second:ClearAllPoints()
        pin.second:SetPoint("TOP", pin, "CENTER")
        Cell(pin.second, second)
    else
        pin.icon:SetSize(edge * (first[2] - first[1]) / (first[4] - first[3]), edge)
        pin.icon:SetPoint("CENTER")
    end
end

-- The place of a mark, or the nearest one beside it that no boss and no mark before it has.
local SIDES = { { 0, 1 }, { 1, 0 }, { -1, 0 }, { 0, -1 }, { 1, 1 }, { -1, 1 }, { 1, -1 }, { -1, -1 } }
local function FreePlace(mark, marks, index, taken, width, height, size)
    local function Free(x, y)
        if x < 8 * size or y < 8 * size or x > width - 8 * size or y > height - 8 * size then return false end
        for _, boss in ipairs(taken) do
            if math.abs(x - boss[1]) < boss[3] + 5 * size and math.abs(y - boss[2]) < boss[4] + 5 * size then return false end
        end
        for i = 1, index - 1 do
            if math.abs(x - marks[i].atX) < BESIDE * size and math.abs(y - marks[i].atY) < BESIDE * size then return false end
        end
        return true
    end
    if Free(mark.x, mark.y) then return mark.x, mark.y end
    for far = 4 * size, 48 * size, 4 * size do
        for _, side in ipairs(SIDES) do
            local x, y = mark.x + side[1] * far, mark.y + side[2] * far
            if Free(x, y) then return x, y end
        end
    end
    return mark.x, mark.y
end

-- A frame that lies over a picture and gets marks: its tooltip, its frame level, go(floor, x, y) shows another floor.
function DCJournal.TakeMarks(owner, tip, level, go)
    owner.marks, owner.markTip, owner.markLevel, owner.markGo = {}, tip, level, go
end

-- Draws the marks of a page on one floor of a picture of width x height and gives them back.
-- taken = places of the bosses { x, y, half width, half height }; a mark gives way to them.
-- outX, outY = the place where you come out, if a mark led here: it shines
function DCJournal.DrawMarks(owner, instanceID, floor, width, height, size, progress, taken, outX, outY)
    local way = DCJournal.PathShown() and DCJournal.mapWays[instanceID]
    local marks = way and Marks(way, floor, width, height, size, progress) or {}
    owner.markPage, owner.markFloor = instanceID, floor

    for index, mark in ipairs(marks) do
        local x, y = FreePlace(mark, marks, index, taken, width, height, size)
        mark.atX, mark.atY = x, y

        local pin = Pin(owner, index)
        local edge = (mark.leaves and LEAVE or ARRIVE) * size
        pin.mark = mark
        pin.found = outX ~= nil and math.abs(mark.x - outX * width) < 12 * size and math.abs(mark.y - outY * height) < 12 * size
        pin:SetFrameLevel(owner.markLevel)
        pin:SetSize(edge, edge)
        pin.glow:SetSize(edge * 2.4, edge * 2.4)
        pin.glow:SetShown(pin.found)
        SetIcon(pin, mark.jump[J_KIND], edge)
        pin:SetAlpha(mark.done and 0.4 or 1)
        pin:ClearAllPoints()
        pin:SetPoint("CENTER", owner, "TOPLEFT", x, -y)
        pin:Show()
    end
    for i = #marks + 1, #owner.marks do
        owner.marks[i].mark = nil
        owner.marks[i]:Hide()
    end
    return marks
end
