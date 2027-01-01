-- =====================================================================
--  DarkChaos_MapPage.lua
--  The dungeon maps of the journal. DarkChaos_Maps.lua (generated) says which
--  map belongs to a page, which floors it has and where bosses and doors are;
--  this file gives that to the pages.
--
--  Two ways to count floors: DCJournal.mapPages counts like the pictures
--  (0 = the land, or the only picture of a map without floors). The client
--  counts from the land on maps that have one ("terrain"), so there its level
--  is one higher. DCJournal.LevelOfFloor / FloorOfLevel translate.
-- =====================================================================

DCJournal = DCJournal or {}
DCJournal.mapPages = DCJournal.mapPages or {}
DCJournal.bossPlaces = DCJournal.bossPlaces or {}

local F_WORLDMAPAREAID = 12                 -- JOURNALINSTANCE
local B_ID, B_X, B_Y, B_LEVEL, B_AREA = 1, 4, 5, 6, 7   -- JOURNALENCOUNTER

function DCJournal.LevelOfFloor(page, floor)
    return page.terrain and floor + 1 or floor
end

function DCJournal.FloorOfLevel(page, level)
    return page.terrain and level - 1 or level
end

-- The base data's own map ids belong to a neighbour in some forty pages, and our own pages had none.
local function Apply()
    local owners = {}
    for id, page in pairs(DCJournal.mapPages) do
        local instance = JOURNALINSTANCE[id]
        if instance then
            local area = page and page.area or 0
            instance[F_WORLDMAPAREAID] = page and not page.noWorldMap and area or 0
            for _, boss in ipairs(JOURNALENCOUNTER[id] or {}) do
                local place = page and DCJournal.bossPlaces[boss[B_ID]]
                boss[B_X], boss[B_Y] = place and place[2] or 0, place and place[3] or 0
                boss[B_LEVEL] = place and DCJournal.LevelOfFloor(page, place[1]) or 0
                boss[B_AREA] = place and area or 0
            end
            if page and page.map and area > 0 then
                owners[area] = owners[area] or {}
                table.insert(owners[area], id)
            end
        end
    end

    -- "Where am I": one page per map area; the wings of the Scarlet Monastery share one and differ by floor.
    DCJournal.wingsByUiMapArea = {}
    for area, ids in pairs(owners) do
        if #ids == 1 then
            DCJournal.RegisterInstanceWorldMapArea(area, ids[1])
        else
            table.sort(ids)
            DCJournal.wingsByUiMapArea[area + 1] = ids
        end
    end
end
Apply()

-- The wing whose floor the client's map shows, or nil if none or several fit.
function DCJournal.GetWing(uiMapArea, level)
    local found
    for _, id in ipairs(DCJournal.wingsByUiMapArea[uiMapArea] or {}) do
        local page = DCJournal.mapPages[id]
        if page.floors[DCJournal.FloorOfLevel(page, level)] ~= nil then
            if found then return nil end
            found = id
        end
    end
    return found
end

-- The floor a page opens on: that of the entrance, else that of the first boss, else the lowest.
function DCJournal.FirstFloor(instanceID)
    local page = DCJournal.mapPages[instanceID]
    if not page or not page.floors then return nil end
    if page.doors[1] then return page.doors[1][1] end
    for _, boss in ipairs(JOURNALENCOUNTER[instanceID] or {}) do
        local place = DCJournal.bossPlaces[boss[B_ID]]
        if place then return place[1] end
    end
    local lowest
    for floor in pairs(page.floors) do
        if not lowest or floor < lowest then lowest = floor end
    end
    return lowest
end

-- The client's own map (key M) with the map of a page, on the given floor or the first one.
function DCJournal.OpenWorldMap(instanceID, floor)
    local page = DCJournal.mapPages[instanceID]
    if not page or page.noWorldMap or not page.area then return false end

    WorldMapFrame.fromJournal = true
    ShowUIPanel(WorldMapFrame)
    SetMapByID(page.area)

    floor = floor or DCJournal.FirstFloor(instanceID)
    local level = floor and DCJournal.LevelOfFloor(page, floor) or 0
    if level > 0 then SetDungeonMapLevel(level) end
    return true
end

-- The client's own map of a zone, with a mark at a place of it for as long as that map is shown.
local worldMark

function DCJournal.ShowOnWorldMap(area, x, y, name, line)
    WorldMapFrame.fromJournal = true
    ShowUIPanel(WorldMapFrame)
    SetMapByID(area)

    local mark = worldMark
    if not mark then
        mark = CreateFrame("Frame", "EncounterJournalWorldMapMark", WorldMapButton)
        worldMark = mark
        mark:SetSize(28, 28)
        mark:SetFrameLevel(WorldMapButton:GetFrameLevel() + 20)
        mark.glow = mark:CreateTexture(nil, "ARTWORK")
        mark.glow:SetTexture("Interface\\WorldMap\\UI-QuestPOI-IconGlow")
        mark.glow:SetBlendMode("ADD")
        mark.glow:SetSize(60, 60)
        mark.glow:SetPoint("CENTER")
        mark.icon = mark:CreateTexture(nil, "OVERLAY")
        mark.icon:SetTexture("Interface\\GossipFrame\\AvailableQuestIcon")
        mark.icon:SetAllPoints()
        mark:EnableMouse(true)
        mark:SetScript("OnEnter", function(self)
            WorldMapTooltip:SetOwner(self, "ANCHOR_RIGHT")
            WorldMapTooltip:SetText(self.name, 1, 1, 1)
            if self.line then WorldMapTooltip:AddLine(self.line) end
            WorldMapTooltip:Show()
        end)
        mark:SetScript("OnLeave", function() WorldMapTooltip:Hide() end)
        mark:SetScript("OnHide", function(self) self:Hide() end)        -- closed with the map: gone for good
        mark:RegisterEvent("WORLD_MAP_UPDATE")
        mark:SetScript("OnEvent", function(self)
            if GetCurrentMapAreaID() - 1 ~= self.area then self:Hide() end
        end)
    end
    mark.area, mark.name, mark.line = area, name, line
    mark:ClearAllPoints()
    mark:SetPoint("CENTER", WorldMapDetailFrame, "TOPLEFT", x * WorldMapDetailFrame:GetWidth(), -y * WorldMapDetailFrame:GetHeight())
    mark:Show()
end

-- The map page and the quest page use both sides of the book.
function DCJournal.TakeWholeBook()
    local info = EncounterJournal.encounter.info
    EncounterJournal_HideCreatures()
    EncounterJournal.encounter.instance:Hide()
    info.bossesScroll:Hide()
    info.rightShadow:Show()
    info.TitleFrame.encounterTitle:Hide()
end

-- Every change of the tab ends here (EncounterJournal_SetTab).
function DCJournal.ShowBossList()
    local info = EncounterJournal.encounter.info
    info.bossesScroll:SetShown(info.tab ~= 5 and info.tab ~= 6)
end

-- --- the page (tab "Map") ----------------------------------------------
--
-- Left the floors with their bosses, right the picture of one floor. Inside of
-- the dungeon the page follows you from floor to floor until you pick one.

local VIEW_W, VIEW_H = 560, 373
local MAP_W, MAP_H = 1002, 668              -- what the twelve tiles of 256 show of a map
local PIN_W, PIN_H = 43, 26
local ROW_H = 17
local LIST_H, SWITCH_H = 370, 26            -- the list, and what it gives up on a page with a path
local ATLAS = "Interface\\Minimap\\ObjectIconsAtlas"
local NUMBERS = "Interface\\WorldMap\\UI-QuestPOI-NumberIcons"
local BANNER = "Interface\\EncounterJournal\\UI-EJ-BOSS-DC-"
local NO_PICTURE = "Interface\\EncounterJournal\\UI-EJ-BOSS-Default"
local INK, PALE = { 0.25, 0.148, 0.02 }, { 0.42, 0.34, 0.24 }

function DCJournal.HasMapPage(instanceID)
    local page = DCJournal.mapPages[instanceID]
    return page and page.floors ~= nil or false
end

function DCJournal.FloorName(page, floor)
    local name = _G["DUNGEON_FLOOR_" .. string.upper(page.art) .. floor]
    if name then return name end
    return floor == 0 and DCEJ_MAP_OUTSIDE or DCEJ_MAP_FLOOR:format(floor)
end

-- The bosses, each with its number and its place, or without one.
local function Bosses(instanceID)
    local bosses = DCJournal.BossesByNumber(instanceID)
    for _, boss in ipairs(bosses) do
        local place = DCJournal.bossPlaces[boss.id]
        if place then boss.floor, boss.x, boss.y = place[1], place[2], place[3] end
    end
    return bosses
end

local function Number(parent, size)
    local disc = parent:CreateTexture(nil, "ARTWORK")
    disc:SetTexture(NUMBERS)
    disc:SetTexCoord(0.375, 0.5, 0.375, 0.5)
    disc:SetSize(size, size)
    local digits = parent:CreateTexture(nil, "OVERLAY")
    digits:SetTexture(NUMBERS)
    digits:SetSize(size, size)
    digits:SetPoint("CENTER", disc)
    return disc, digits
end

local function Tooltip(owner, title, line, first)
    GameTooltip:SetOwner(owner, "ANCHOR_RIGHT")
    GameTooltip:SetText(title, 1, 1, 1)
    if first then GameTooltip:AddLine(first, 0.35, 1, 0.35) end
    if line then GameTooltip:AddLine(line) end
    GameTooltip:Show()
end

local function Put(pin, view, x, y, dx)
    pin:ClearAllPoints()
    pin:SetPoint("CENTER", view, "TOPLEFT", x * VIEW_W + (dx or 0), -y * VIEW_H)
end

local DrawFloor

local function BuildView(page)
    local view = page.view
    view.tiles, view.pins, view.doors, view.quests, view.stairs = {}, {}, {}, {}, {}
    local back = view:CreateTexture(nil, "BACKGROUND")
    back:SetTexture(0, 0, 0, 0.6)
    back:SetPoint("TOPLEFT", -2, 2)
    back:SetPoint("BOTTOMRIGHT", 2, -2)
    -- The last column and the last row reach over the edge of the map: only their part inside is shown.
    local scale = VIEW_W / MAP_W
    for i = 1, 12 do
        local column, row = (i - 1) % 4, math.floor((i - 1) / 4)
        local w, h = math.min(256, MAP_W - column * 256), math.min(256, MAP_H - row * 256)
        local tile = view:CreateTexture(nil, "BORDER")
        tile:SetSize(w * scale, h * scale)
        tile:SetTexCoord(0, w / 256, 0, h / 256)
        tile:SetPoint("TOPLEFT", column * 256 * scale, -row * 256 * scale)
        view.tiles[i] = tile
    end

    local me = CreateFrame("Frame", nil, view)
    me:SetSize(36, 36)
    me:SetFrameLevel(view:GetFrameLevel() + 20)
    me.glow = me:CreateTexture(nil, "ARTWORK")
    me.glow:SetTexture("Interface\\WorldMap\\UI-QuestPOI-IconGlow")
    me.glow:SetBlendMode("ADD")
    me.glow:SetAllPoints()
    me.arrow = me:CreateTexture(nil, "OVERLAY")
    me.arrow:SetTexture("Interface\\Minimap\\MinimapArrow")
    me.arrow:SetAllPoints()
    me:EnableMouse(true)
    me:SetScript("OnEnter", function(self) Tooltip(self, DCEJ_MAP_YOU) end)
    me:SetScript("OnLeave", function() GameTooltip:Hide() end)
    me:Hide()
    view.me = me

    view.canvas = DCJournal.NewCanvas(view, view:GetFrameLevel() + 1)
    view.canvas:SetAllPoints()
    DCJournal.TakeMarks(view, GameTooltip, view:GetFrameLevel() + 8, function(floor, x, y)
        page.follow = false
        DrawFloor(page, floor, x, y)
    end)

    local switch = CreateFrame("CheckButton", "EncounterJournalMapPathSwitch", page, "UICheckButtonTemplate")
    switch:SetSize(24, 24)
    switch:SetPoint("BOTTOMLEFT", 12, 3)                -- under the list, which gives way (FillList)
    local label = _G[switch:GetName() .. "Text"]
    label:SetFontObject("GameFontBlack")
    label:SetTextColor(unpack(INK))
    label:SetShadowOffset(0, 0)
    label:SetText(DCEJ_MAP_PATH)
    switch:SetScript("OnClick", function(self)
        PlaySound("igMainMenuOptionCheckBoxOn")
        DCJournal.ShowPath(self:GetChecked() and true or false)
        DrawFloor(page, page.floor)
    end)
    switch:SetScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
        GameTooltip:SetText(DCEJ_MAP_PATH, 1, 1, 1)
        GameTooltip:AddLine(DCEJ_MAP_PATH_HINT, nil, nil, nil, 1)
        GameTooltip:Show()
    end)
    switch:SetScript("OnLeave", function() GameTooltip:Hide() end)
    page.switch = switch

    page.title = page:CreateFontString(nil, "OVERLAY", "GameFontNormalLarge")
    page.title:SetPoint("TOPLEFT", page, "TOPRIGHT", -350, -20)
    page.title:SetTextColor(0.902, 0.788, 0.671)
    page.rows = {}
    page.list.ScrollBar.scrollStep = 3 * ROW_H
end

local function BossPin(page, index)
    local view = page.view
    local pin = view.pins[index]
    if not pin then
        pin = CreateFrame("Button", nil, view)
        pin:SetSize(PIN_W, PIN_H)
        pin:SetFrameLevel(view:GetFrameLevel() + 7)
        pin.glow = pin:CreateTexture(nil, "BACKGROUND")
        pin.glow:SetTexture("Interface\\WorldMap\\UI-QuestPOI-IconGlow")
        pin.glow:SetBlendMode("ADD")
        pin.glow:SetSize(62, 62)
        pin.glow:SetPoint("CENTER")
        pin.picture = pin:CreateTexture(nil, "BORDER")
        pin.picture:SetAllPoints()
        pin.disc, pin.digits = Number(pin, 18)
        pin.disc:SetPoint("CENTER", pin, "TOPLEFT", 4, -4)
        pin:SetScript("OnEnter", function(self)
            self.glow:Show()
            local progress = page.progress
            Tooltip(self, self.boss.name, DCEJ_MAP_PIN_HINT,
                progress.coming[self.boss.id] and DCEJ_MAP_NEXT or progress.killed[self.boss.id] and DCEJ_MAP_KILLED)
        end)
        pin:SetScript("OnLeave", function(self)
            self.glow:SetShown(self.boss.id == EncounterJournal.encounterID)
            GameTooltip:Hide()
        end)
        pin:SetScript("OnClick", function(self) EncounterJournal_DisplayEncounter(self.boss.id) end)
        view.pins[index] = pin
    end
    return pin
end

-- The banners carry the creature in their left two thirds.
local function SetPicture(texture, bossID)
    local _, _, _, display, picture = EJ_GetCreatureInfo(1, bossID)
    if not picture or picture == NO_PICTURE then
        picture = (display or 0) > 0 and BANNER .. display or NO_PICTURE
    end
    if not DCJournal.PictureLoaded(texture, picture) then texture:SetTexture(NO_PICTURE) end
    texture:SetTexCoord(2 / 128, 88 / 128, 6 / 64, 58 / 64)
end

local function QuestPin(view, index)
    local pin = view.quests[index]
    if not pin then
        pin = CreateFrame("Frame", nil, view)
        pin:SetSize(20, 20)
        pin:SetFrameLevel(view:GetFrameLevel() + 10)
        pin.glow = pin:CreateTexture(nil, "ARTWORK")
        pin.glow:SetTexture("Interface\\WorldMap\\UI-QuestPOI-IconGlow")
        pin.glow:SetBlendMode("ADD")
        pin.glow:SetSize(44, 44)
        pin.glow:SetPoint("CENTER")
        pin.icon = pin:CreateTexture(nil, "OVERLAY")
        pin.icon:SetTexture("Interface\\GossipFrame\\AvailableQuestIcon")
        pin.icon:SetAllPoints()
        pin:EnableMouse(true)
        pin:SetScript("OnEnter", function(self) Tooltip(self, self.title) end)
        pin:SetScript("OnLeave", function() GameTooltip:Hide() end)
        view.quests[index] = pin
    end
    return pin
end

-- Doors on the icon sheet: arrow up, down, to the side.
local ARROWS = { [1] = { 26, 54, 992, 1018 }, [-1] = { 750, 776, 98, 124 }, [0] = { 0, 27, 992, 1018 } }

-- A stair leads to the other floor with a click; there it shines at the place where you come out.
local function StairPin(page, index)
    local view = page.view
    local pin = view.stairs[index]
    if not pin then
        pin = CreateFrame("Button", nil, view)
        pin:SetSize(22, 21)
        pin:SetFrameLevel(view:GetFrameLevel() + 5)
        pin.glow = pin:CreateTexture(nil, "BACKGROUND")
        pin.glow:SetTexture("Interface\\WorldMap\\UI-QuestPOI-IconGlow")
        pin.glow:SetBlendMode("ADD")
        pin.glow:SetSize(52, 52)
        pin.glow:SetPoint("CENTER")
        pin.icon = pin:CreateTexture(nil, "ARTWORK")
        pin.icon:SetTexture(ATLAS)
        pin.icon:SetAllPoints()
        pin:SetHighlightTexture("Interface\\Buttons\\ButtonHilight-Square", "ADD")
        pin:SetScript("OnEnter", function(self)
            Tooltip(self, DCEJ_MAP_STAIR:format(DCJournal.FloorName(page.data, self.stair[4])), DCEJ_MAP_STAIR_HINT)
        end)
        pin:SetScript("OnLeave", function() GameTooltip:Hide() end)
        pin:SetScript("OnClick", function(self)
            local stair = self.stair
            GameTooltip:Hide()
            page.follow = false
            DrawFloor(page, stair[4], stair[6], stair[7])
        end)
        view.stairs[index] = pin
    end
    return pin
end

-- outX, outY: the place where you come out of a stair or a lift, if one led here
DrawFloor = function(page, floor, outX, outY)
    local data, view = page.data, page.view
    page.floor = floor
    local folder = ("Interface\\WorldMap\\%s\\%s%s"):format(data.art, data.art, floor > 0 and floor .. "_" or "")
    for i, tile in ipairs(view.tiles) do tile:SetTexture(folder .. i) end
    page.title:SetText(DCJournal.FloorName(data, floor))
    page.switch:SetShown(DCJournal.mapWays[page.instanceID] ~= nil)
    page.switch:SetChecked(DCJournal.PathShown())
    page.progress = DCJournal.Progress(page.instanceID)
    DCJournal.DrawWay(view.canvas, page.instanceID, floor, VIEW_W, VIEW_H, page.progress)

    local used, shown = 0, {}
    for _, boss in ipairs(page.bosses) do
        if boss.floor == floor then
            used = used + 1
            local pin = BossPin(page, used)
            pin.boss = boss
            -- Some fights share their place: side by side instead of one over the other.
            local dx = 0
            for _, other in ipairs(shown) do
                if math.abs(boss.x * VIEW_W + dx - other.x) < 20 and math.abs(boss.y * VIEW_H - other.y) < 14 then dx = dx + 32 end
            end
            shown[used] = { x = boss.x * VIEW_W + dx, y = boss.y * VIEW_H }
            shown[used][1], shown[used][2], shown[used][3], shown[used][4] = shown[used].x, shown[used].y, PIN_W / 2, PIN_H / 2
            Put(pin, view, boss.x, boss.y, dx)
            SetPicture(pin.picture, boss.id)
            pin.picture:SetDesaturated(page.progress.killed[boss.id] and 1 or nil)
            DCJournal.MarkBoss(pin, boss.id, boss.number, page.progress)
            pin.glow:SetShown(boss.id == EncounterJournal.encounterID)
            pin:Show()
        end
    end
    for i = used + 1, #view.pins do view.pins[i]:Hide() end
    local marks = DCJournal.DrawMarks(view, page.instanceID, floor, VIEW_W, VIEW_H, 1, page.progress, shown, outX, outY)

    used = 0
    for _, door in ipairs(data.doors) do
        if door[1] == floor then
            used = used + 1
            local pin = view.doors[used]
            if not pin then
                pin = CreateFrame("Frame", nil, view)
                pin:SetSize(24, 28)
                pin:SetFrameLevel(view:GetFrameLevel() + 4)
                local arch = pin:CreateTexture(nil, "ARTWORK")
                arch:SetTexture(ATLAS)
                arch:SetTexCoord(9 / 1024, 60 / 1024, 335 / 1024, 396 / 1024)
                arch:SetAllPoints()
                pin:EnableMouse(true)
                pin:SetScript("OnEnter", function(self) Tooltip(self, DCEJ_MAP_ENTRANCE) end)
                pin:SetScript("OnLeave", function() GameTooltip:Hide() end)
                view.doors[used] = pin
            end
            Put(pin, view, door[2], door[3])
            pin:Show()
        end
    end
    for i = used + 1, #view.doors do view.doors[i]:Hide() end

    used = 0
    for _, stair in ipairs(data.stairs or {}) do
        local marked = false                    -- a mark of the running path says it already
        for _, mark in ipairs(marks) do
            marked = marked or mark.to == stair[4] and math.abs(mark.x - stair[2] * VIEW_W) < 12 and math.abs(mark.y - stair[3] * VIEW_H) < 12
        end
        if stair[1] == floor and not marked then
            used = used + 1
            local pin = StairPin(page, used)
            local cell = ARROWS[stair[5]]
            pin.stair = stair
            pin.icon:SetTexCoord(cell[1] / 1024, cell[2] / 1024, cell[3] / 1024, cell[4] / 1024)
            pin.glow:SetShown(outX == stair[2] and outY == stair[3])
            Put(pin, view, stair[2], stair[3])
            pin:Show()
        end
    end
    for i = used + 1, #view.stairs do view.stairs[i]:Hide() end

    used = 0
    for _, quest in ipairs(page.quests) do
        for _, place in ipairs(quest.places) do
            if place[1] == floor then
                used = used + 1
                local pin = QuestPin(view, used)
                pin.title = quest.title
                pin.glow:SetShown(quest.chosen)
                Put(pin, view, place[2], place[3])
                pin:Show()
            end
        end
    end
    for i = used + 1, #view.quests do view.quests[i]:Hide() end

    for _, row in ipairs(page.rows) do
        row.bar:SetShown(row.floor == floor and not row.boss)
    end
    view.me:Hide()
end

local function Row(page, index)
    local row = page.rows[index]
    if not row then
        row = CreateFrame("Button", nil, page.list.child)
        row:SetSize(165, ROW_H)
        row:SetPoint("TOPLEFT", 0, -(index - 1) * ROW_H - 4)
        row.bar = row:CreateTexture(nil, "BACKGROUND")
        row.bar:SetTexture("Interface\\QuestFrame\\UI-QuestTitleHighlight")
        row.bar:SetBlendMode("ADD")
        row.bar:SetAllPoints()
        row:SetHighlightTexture("Interface\\QuestFrame\\UI-QuestTitleHighlight", "ADD")
        row.disc, row.digits = Number(row, 16)
        row.disc:SetPoint("LEFT", 8, 0)
        row.text = row:CreateFontString(nil, "ARTWORK", "GameFontBlack")
        row.text:SetJustifyH("LEFT")
        row.text:SetHeight(12)
        row:SetScript("OnClick", function(self)
            if self.floor then
                page.follow = false
                DrawFloor(page, self.floor)
            end
        end)
        row:SetScript("OnDoubleClick", function(self) if self.boss then EncounterJournal_DisplayEncounter(self.boss.id) end end)
        row:SetScript("OnEnter", function(self)
            for _, pin in ipairs(page.view.pins) do
                if self.boss and pin:IsShown() and pin.boss == self.boss then pin.glow:Show() end
            end
        end)
        row:SetScript("OnLeave", function()
            for _, pin in ipairs(page.view.pins) do
                pin.glow:SetShown(pin.boss ~= nil and pin.boss.id == EncounterJournal.encounterID)
            end
        end)
        page.rows[index] = row
    end
    return row
end

local function FillList(page)
    local count = 0
    local function Add(text, floor, boss)
        count = count + 1
        local row = Row(page, count)
        row.floor, row.boss = floor, boss
        row.text:SetText(text)
        row.text:SetPoint("LEFT", boss and 28 or 4, 0)
        row.text:SetWidth(boss and 135 or 158)
        row.text:SetTextColor(unpack(floor and INK or PALE))
        row.disc:SetShown(boss ~= nil)
        row.digits:SetShown(boss ~= nil)
        if boss then DCJournal.MarkBoss(row, boss.id, boss.number, page.progress) end
        row.bar:Hide()
        row:Show()
    end

    local floors = {}
    for floor in pairs(page.data.floors) do floors[#floors + 1] = floor end
    table.sort(floors)
    for _, floor in ipairs(floors) do
        Add(DCJournal.FloorName(page.data, floor), floor)
        for _, boss in ipairs(page.bosses) do
            if boss.floor == floor then Add(boss.name, floor, boss) end
        end
    end
    local headed = false
    for _, boss in ipairs(page.bosses) do
        if not boss.floor then
            if not headed then Add(DCEJ_MAP_UNPLACED) headed = true end
            Add(boss.name, nil, boss)
        end
    end
    for i = count + 1, #page.rows do page.rows[i]:Hide() end

    local under = DCJournal.mapWays[page.instanceID] and SWITCH_H or 0
    page.list:SetHeight(LIST_H - under)
    page.list:ClearAllPoints()
    page.list:SetPoint("BOTTOMLEFT", 12, 3 + under)

    local height = count * ROW_H + 8
    page.list.child:SetHeight(height)
    page.list.ScrollBar:SetShown(height > page.list:GetHeight())
end

-- The client knows its own floor only while its map shows the place where you stand. While that map is closed the page
-- turns it there itself, at most once a second, because every map addon works at such a turn.
local function ReadPlayer(page)
    local data = page.data
    if not page.inside then return nil end
    local x, y = GetPlayerMapPosition("player")
    local here = GetCurrentMapAreaID() - 1 == data.area
    if (not here or data.terrain or x == 0 and y == 0) and not WorldMapFrame:IsShown() and GetTime() >= (page.nextTurn or 0) then
        page.nextTurn = GetTime() + 1
        SetMapToCurrentZone()
        x, y = GetPlayerMapPosition("player")
        here = GetCurrentMapAreaID() - 1 == data.area
    end
    if not here or x == 0 and y == 0 then return nil end
    return DCJournal.FloorOfLevel(data, GetCurrentMapDungeonLevel()), x, y
end

local function UpdatePlayer(page)
    local floor, x, y = ReadPlayer(page)
    if floor and page.data.floors[floor] == nil then floor = nil end
    if floor and page.follow and floor ~= page.floor then DrawFloor(page, floor) end
    page.followMe:SetShown(floor ~= nil and floor ~= page.floor)

    local me = page.view.me
    if floor and floor == page.floor then
        Put(me, page.view, x, y)
        DCJournal.TurnTexture(me.arrow, GetPlayerFacing() or 0)
        me:Show()
    else
        me:Hide()
    end
end

function DCJournal.FollowPlayer(page)
    page.follow = true
    UpdatePlayer(page)
end

-- Opens the map page on the places of a quest: { { floor, x, y }, ... }
function DCJournal.ShowOnMapPage(title, places)
    local info = EncounterJournal.encounter.info
    info.mapPage.chosen = { title = title, places = places, chosen = true }
    info.mapTab:Click()
end

function DCJournal.MapPage_OnShow(page)
    local instanceID = EncounterJournal.instanceID
    if not page.rows then BuildView(page) end
    DCJournal.TakeWholeBook()

    page.data = DCJournal.mapPages[instanceID]
    if not DCJournal.HasMapPage(instanceID) then return end
    page.instanceID = instanceID
    page.bosses = Bosses(instanceID)
    page.progress = DCJournal.Progress(instanceID)
    page.worldMap:SetShown(not page.data.noWorldMap)
    page.list.ScrollBar:SetValue(0)
    FillList(page)

    if not WorldMapFrame:IsShown() then SetMapToCurrentZone() end
    page.inside = IsInInstance() and DCJournal.GetCurrentInstanceID() == instanceID and true or false

    local floor = DCJournal.FirstFloor(instanceID)
    page.follow = true
    for _, boss in ipairs(page.bosses) do
        if boss.id == EncounterJournal.encounterID and boss.floor then
            floor = boss.floor
            page.follow = false
        end
    end
    page.quests = DCJournal.QuestPlaces(instanceID)
    if page.chosen then
        table.insert(page.quests, page.chosen)
        if page.data.floors[page.chosen.places[1][1]] ~= nil then
            floor = page.chosen.places[1][1]
            page.follow = false
        end
        page.chosen = nil
    end
    DrawFloor(page, floor)
    UpdatePlayer(page)
end

function DCJournal.MapPage_OnUpdate(page, elapsed)
    page.wait = (page.wait or 0) - elapsed
    if page.wait <= 0 and page.data then
        page.wait = 0.1
        UpdatePlayer(page)
    end
end
