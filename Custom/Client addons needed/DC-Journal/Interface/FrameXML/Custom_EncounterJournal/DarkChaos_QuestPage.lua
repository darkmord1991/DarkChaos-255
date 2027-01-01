-- =====================================================================
--  DarkChaos_QuestPage.lua
--  The quests of an instance (tab "Quests"). DarkChaos_Quests.lua (generated)
--  has the quests, this file sorts them by what you can do about them now:
--
--    Before you go in   the next step has to be taken outside, zone by zone
--    In your log        with what is done of it
--    Starts inside      a giver, an item or the quest master in the instance
--    Not yet            level, profession, event or an earlier quest of the page
--    Again and again    repeatable ones
--    Done
--
--  Left this list, right the chosen quest with its steps, needs and rewards.
-- =====================================================================

DCJournal = DCJournal or {}
DCJournal.pageQuests = DCJournal.pageQuests or {}
DCJournal.questText = DCJournal.questText or {}
DCJournal.questZones = DCJournal.questZones or {}

local CLASS_BIT = {
    WARRIOR = 1, PALADIN = 2, HUNTER = 4, ROGUE = 8, PRIEST = 16, DEATHKNIGHT = 32, SHAMAN = 64, MAGE = 128, WARLOCK = 256, DRUID = 1024,
}
local ALLIANCE, HORDE = 1, 2
local ASK_AGAIN = 10                        -- seconds between two questions for the finished quests

function DCJournal.HasQuestPage(instanceID)
    return DCJournal.pageQuests[instanceID] ~= nil
end

local quests = {}
function DCJournal.GetQuest(id)
    if quests[id] == nil then
        local text = DCJournal.questText[id]
        quests[id] = text and loadstring("return " .. text)() or false
    end
    return quests[id] or nil
end

-- --- what the client knows --------------------------------------------

local me = {}
local log, done = {}, {}
local askedAt, stale, asking = nil, true, false

local function ReadMe()
    me.level = UnitLevel("player") or 1
    me.side = UnitFactionGroup("player") == "Horde" and HORDE or ALLIANCE
    me.class = CLASS_BIT[select(2, UnitClass("player")) or ""] or 0
end

-- Quests under a closed heading of the log stand behind the lines that are counted as shown.
local function ReadLog()
    wipe(log)
    local shown, count = GetNumQuestLogEntries()
    for index = 1, (shown or 0) + (count or 0) do
        local title, _, _, _, isHeader, _, isComplete, _, id = GetQuestLogTitle(index)
        if title and not isHeader and id then log[id] = { index = index, complete = isComplete } end
    end
end

local function AskForDone()
    if not stale then return end
    local wait = askedAt and askedAt + ASK_AGAIN - GetTime() or 0
    if wait <= 0 then
        askedAt = GetTime()
        QueryQuestsCompleted()
    elseif not asking then
        asking = true
        C_Timer.After(wait + 0.1, function()
            asking = false
            DCJournal.RefreshQuests()
        end)
    end
end

local function HasSkill(name)
    if GetSpellInfo(name) then return true end
    for i = 1, GetNumSkillLines() do
        if GetSkillLineInfo(i) == name then return true end
    end
    return false
end

-- --- which quests, and how far you are --------------------------------

local MINE, ALL = "mine", "all"
DCJournal.questFilter = MINE                -- MINE, ALLIANCE, HORDE or ALL

local function Side(quest)
    local filter = DCJournal.questFilter
    return filter == MINE and me.side or filter == ALL and (quest.s or me.side) or filter
end

local function Fits(quest)
    local filter = DCJournal.questFilter
    if filter == ALL then return true end
    if quest.s and quest.s ~= Side(quest) then return false end
    if filter ~= MINE then return true end
    return not (quest.c and bit.band(quest.c, me.class) == 0) and not (quest.x and quest.x < me.level)
end

-- One quest of a group is enough: the finished one, the one in your log, the one for you, any.
local function Choose(group, side)
    local suits
    for _, id in ipairs(group) do
        if done[id] then return id end
    end
    for _, id in ipairs(group) do
        if log[id] then return id end
        local quest = DCJournal.GetQuest(id)
        if quest and not suits and (quest.s or side) == side and not (quest.c and bit.band(quest.c, me.class) == 0) then suits = id end
    end
    return suits or group[1]
end

-- All steps up to a quest in their order. What stands before a finished step counts as finished too.
function DCJournal.QuestSteps(id)
    local steps, seen = {}, {}
    local side = Side(DCJournal.GetQuest(id))
    local function Walk(step, finished)
        local quest = DCJournal.GetQuest(step)
        if seen[step] or not quest then return end
        seen[step] = true
        finished = finished or done[step] and not (quest.k and step == id)
        for _, group in ipairs(quest.p or {}) do Walk(Choose(group, side), finished) end
        steps[#steps + 1] = { id = step, done = finished and true or false }
    end
    Walk(id, false)
    return steps
end

-- Where a quest begins: "inside", "item", "outside" or "unknown", and who gives it. Inside comes first: no way back needed.
local function Start(quest, inInstance)
    local best, giver
    local rank = { inside = 4, item = 3, outside = 2, unknown = 1 }
    for _, who in ipairs(quest.g or {}) do
        local place = who[2]
        local kind
        if type(who[1]) == "number" then
            kind = "item"
        elseif type(place) == "string" or place and place > 0 then
            kind = "outside"
        elseif place or inInstance then
            kind = "inside"
        else
            kind = "unknown"
        end
        if not best or rank[kind] > rank[best] then best, giver = kind, who end
    end
    return best or "unknown", giver
end

local function ItemName(id)
    local name = GetItemInfo(id)
    if not name then DCJournal.AwaitItem(id) end
    return name or DCEJ_QUEST_ITEM
end

local function WhoName(who)
    return type(who[1]) == "number" and ItemName(who[1]) or who[1]
end

local function ZoneName(who)
    return type(who[2]) == "string" and who[2] or DCJournal.questZones[who[2]]
end

local function Progress(id)
    local entry = log[id]
    if entry.complete == 1 then
        local quest = DCJournal.GetQuest(id)
        local who = (quest.e or quest.g)[1]
        return who and DCEJ_QUEST_READY_AT:format(WhoName(who)) or DCEJ_QUEST_READY
    elseif entry.complete == -1 then
        return DCEJ_QUEST_FAILED
    end
    local count, finished = GetNumQuestLeaderBoards(entry.index) or 0, 0
    for i = 1, count do
        if select(3, GetQuestLogLeaderBoard(i, entry.index)) then finished = finished + 1 end
    end
    return count > 0 and DCEJ_QUEST_PROGRESS:format(finished, count) or DCEJ_QUEST_ACTIVE
end

-- One line of the list: { id, quest, section, zone, note, steps, step (the next one), number (which one that is) }
local function Judge(id, onPage)
    local quest = DCJournal.GetQuest(id)
    local entry = { id = id, quest = quest, steps = DCJournal.QuestSteps(id) }
    for i, step in ipairs(entry.steps) do
        if not step.done and (not entry.step or log[step.id]) then
            entry.step, entry.number = step.id, i
            if log[step.id] then break end
        end
    end

    if log[id] then
        entry.section, entry.note = "log", Progress(id)
        return entry
    elseif not entry.step then
        entry.section = "done"
        return entry
    end

    local step = DCJournal.GetQuest(entry.step)
    local level = math.max(step.m or 1, quest.m or 1)
    local kind, giver = Start(step, onPage[entry.step])
    local first = entry.step ~= id and DCEJ_QUEST_STEP:format(entry.number, #entry.steps, step.t)
    local skill = quest.sk or step.sk
    if quest.k == "r" then
        entry.section, entry.note = "again", giver and WhoName(giver)
    elseif quest.ev then
        entry.section, entry.note = "later", DCEJ_QUEST_EVENT:format(quest.ev)
    elseif level > me.level then
        entry.section, entry.note = "later", DCEJ_QUEST_FROM_LEVEL:format(level)
    elseif skill and not HasSkill(skill) then
        entry.section, entry.note = "later", DCEJ_QUEST_SKILL:format(skill)
    elseif first and onPage[entry.step] then
        entry.section, entry.note = "later", DCEJ_QUEST_AFTER:format(step.t)
    elseif first and log[entry.step] then
        entry.section, entry.zone, entry.note = "before", DCEJ_QUEST_IN_LOG, first .. ": " .. Progress(entry.step)
    elseif not first and quest.q and kind ~= "inside" and kind ~= "item" then
        entry.section, entry.note = "inside", giver and DCEJ_QUEST_MASTER_TOO:format(WhoName(giver)) or DCEJ_QUEST_MASTER
    elseif kind == "inside" or kind == "item" then
        entry.section, entry.note = "inside", kind == "item" and DCEJ_QUEST_ITEM_STARTS:format(WhoName(giver)) or WhoName(giver)
    else
        entry.section, entry.zone = "before", giver and ZoneName(giver) or DCEJ_QUEST_ELSEWHERE
        entry.note = giver and WhoName(giver) or nil
        if first then entry.note = first end            -- the zone stands above, the giver on the right
    end
    return entry
end

local SECTIONS = { "before", "log", "inside", "later", "again", "done" }
local CLOSED = { again = true, done = true }

-- section -> its lines, for the quests that the filter lets through
function DCJournal.SortQuests(instanceID)
    local onPage, sorted = {}, {}
    for _, section in ipairs(SECTIONS) do sorted[section] = {} end
    local ids = {}
    for id in (DCJournal.pageQuests[instanceID] or ""):gmatch("%d+") do
        ids[#ids + 1] = tonumber(id)
        onPage[tonumber(id)] = true
    end
    for order, id in ipairs(ids) do
        if DCJournal.GetQuest(id) and (Fits(DCJournal.GetQuest(id)) or log[id]) then
            local entry = Judge(id, onPage)
            entry.order = order
            table.insert(sorted[entry.section], entry)
        end
    end

    -- the zone with the most to do comes first, the zone you know nothing about last
    local size = {}
    for _, entry in ipairs(sorted.before) do size[entry.zone] = (size[entry.zone] or 0) + 1 end
    size[DCEJ_QUEST_ELSEWHERE] = size[DCEJ_QUEST_ELSEWHERE] and 0
    table.sort(sorted.before, function(a, b)
        if a.zone ~= b.zone then
            if size[a.zone] ~= size[b.zone] then return size[a.zone] > size[b.zone] end
            return a.zone < b.zone
        end
        return a.order < b.order
    end)
    return sorted
end

-- The places of a quest on the floors of a page: a wing has only some of them.
local function PlacesOn(quest, instanceID)
    local page, places = DCJournal.mapPages[instanceID], {}
    if quest.a and DCJournal.HasMapPage(instanceID) then
        for _, place in ipairs(quest.a) do
            if page.floors[place[1]] ~= nil then places[#places + 1] = place end
        end
    end
    return places
end

-- For the map page: the places of what you still have to do here.
function DCJournal.QuestPlaces(instanceID)
    local list = {}
    if not DCJournal.pageQuests[instanceID] then return list end
    ReadLog()
    for id in DCJournal.pageQuests[instanceID]:gmatch("%d+") do
        local entry = log[tonumber(id)]
        local quest = entry and not entry.complete and DCJournal.GetQuest(tonumber(id))
        if quest then list[#list + 1] = { title = quest.t, places = PlacesOn(quest, instanceID) } end
    end
    return list
end

-- --- the page ---------------------------------------------------------

local INK, PALE, HEAD = { 0.2, 0.11, 0.01 }, { 0.36, 0.235, 0.1 }, { 0.5, 0.13, 0.02 }
local LIST_X, LIST_W = 10, 325                -- the frame of the book covers what stands further left
local DETAIL_X, DETAIL_W = 12, 306            -- and the fold in the middle of it
local ICONS = "Interface\\GossipFrame\\"
local QUESTION, BANG, DAILY, DAILY_QUESTION = ICONS .. "ActiveQuestIcon", ICONS .. "AvailableQuestIcon", ICONS .. "DailyQuestIcon", ICONS .. "DailyActiveQuestIcon"
local OPEN_QUESTION, CHECK = ICONS .. "IncompleteQuestIcon", "Interface\\Buttons\\UI-CheckBox-Check"
local HIGHLIGHT = "Interface\\QuestFrame\\UI-QuestTitleHighlight"
local KINDS = { d = "DAILY", w = "WEEKLY", m = "MONTHLY", r = "REPEATABLE" }

local FEW = 3                               -- finished steps that are shown one by one

local ShowQuest, FillList

local function StateIcon(id, quest, isDone)
    if isDone then return CHECK end
    local again = quest.k
    if log[id] then
        return log[id].complete == 1 and (again and DAILY_QUESTION or QUESTION) or OPEN_QUESTION
    end
    return again and DAILY or BANG
end

local function Row(page, index)
    local row = page.rows[index]
    if not row then
        row = CreateFrame("Button", nil, page.list.child)
        row.bar = row:CreateTexture(nil, "BACKGROUND")
        row.bar:SetTexture(HIGHLIGHT)
        row.bar:SetBlendMode("ADD")
        row.bar:SetAllPoints()
        row:SetHighlightTexture(HIGHLIGHT, "ADD")
        row.icon = row:CreateTexture(nil, "ARTWORK")
        row.icon:SetSize(16, 16)
        row.icon:SetPoint("TOPLEFT", 6, -2)
        row.text = row:CreateFontString(nil, "ARTWORK", "GameFontBlack")
        row.text:SetJustifyH("LEFT")
        row.text:SetHeight(12)
        row.level = row:CreateFontString(nil, "ARTWORK", "GameFontBlack")
        row.level:SetPoint("TOPRIGHT", -4, -4)
        row.level:SetTextColor(unpack(PALE))
        row.note = row:CreateFontString(nil, "ARTWORK", "GameFontBlackSmall")
        row.note:SetJustifyH("LEFT")
        row.note:SetHeight(11)
        row.note:SetWidth(LIST_W - 34)
        row.note:SetPoint("TOPLEFT", 28, -17)
        row.note:SetTextColor(unpack(PALE))
        row:SetScript("OnClick", function(self)
            PlaySound("igMainMenuOptionCheckBoxOn")
            if self.entry then
                ShowQuest(page, self.entry.id)
            elseif self.section then
                page.closed[self.section] = not page.closed[self.section]
                FillList(page)
            end
        end)
        page.rows[index] = row
    end
    return row
end

FillList = function(page)
    local count, y = 0, 8
    page.shown = {}
    local function Add(height, text, color, entry, section)
        count = count + 1
        local row = Row(page, count)
        row.entry, row.section = entry, section
        row:SetSize(LIST_W, height)
        row:SetPoint("TOPLEFT", LIST_X, -y)
        row.text:SetText(text)
        row.text:SetTextColor(unpack(color))
        row.text:SetPoint("TOPLEFT", entry and 28 or section and 4 or 14, -4)
        row.text:SetWidth(entry and LIST_W - 70 or LIST_W - 20)
        row.icon:SetShown(entry ~= nil)
        row.note:SetText(entry and entry.note or "")
        row.level:SetText(entry and (entry.quest.l or entry.quest.m) or "")
        row.bar:SetShown(entry ~= nil and entry.id == page.chosen)
        if entry then
            row.icon:SetTexture(StateIcon(entry.id, entry.quest, entry.section == "done"))
            row.icon:SetDesaturated(entry.section == "later")
            page.shown[#page.shown + 1] = entry
        end
        row:EnableMouse(entry ~= nil or section ~= nil)
        row:Show()
        y = y + height
    end

    for _, section in ipairs(SECTIONS) do
        local lines = page.sorted[section]
        if #lines > 0 then
            local closed = page.closed[section]
            Add(20, ("%s %s (%d)"):format(closed and "+" or "-", _G["DCEJ_QUESTS_" .. section:upper()], #lines), HEAD, nil, section)
            local zone
            for _, entry in ipairs(closed and {} or lines) do
                if entry.zone and entry.zone ~= zone then
                    zone = entry.zone
                    Add(17, zone, INK)
                end
                Add(entry.note and 31 or 19, entry.quest.t, entry.section == "later" and PALE or INK, entry)
            end
            y = y + 6
        end
    end
    for i = count + 1, #page.rows do page.rows[i]:Hide() end
    page.empty:SetShown(count == 0)

    page.list.child:SetHeight(y + 4)
    page.list.ScrollBar:SetShown(y + 4 > page.list:GetHeight())
end

-- --- the right side: pieces are taken from three pools and set one below the other

local function Next(pool, create)
    pool.used = pool.used + 1
    if not pool[pool.used] then pool[pool.used] = create() end
    pool[pool.used]:Show()
    return pool[pool.used]
end

local function AddText(page, text, font, color, gap)
    local child = page.detail.child
    local line = Next(page.texts, function()
        local new = child:CreateFontString(nil, "ARTWORK", "GameFontBlack")
        new:SetJustifyH("LEFT")
        return new
    end)
    line:SetFontObject(_G[font or "GameFontBlack"])
    line:SetTextColor(unpack(color or INK))
    line:SetWidth(DETAIL_W - 4)
    line:SetHeight(0)
    line:SetText(text)
    line:SetPoint("TOPLEFT", DETAIL_X + 2, -page.y)
    page.y = page.y + line:GetHeight() + (gap or 4)
    return line
end

local function AddHead(page, text)
    page.y = page.y + 8
    AddText(page, text, "QuestFont", HEAD, 3)
end

-- A line with an icon that can be clicked.
local function AddLine(page, icon, text, color, onClick, hint)
    local line = Next(page.lines, function()
        local new = CreateFrame("Button", nil, page.detail.child)
        new:SetHighlightTexture(HIGHLIGHT, "ADD")
        new.icon = new:CreateTexture(nil, "ARTWORK")
        new.icon:SetSize(14, 14)
        new.icon:SetPoint("TOPLEFT", 2, -1)
        new.text = new:CreateFontString(nil, "ARTWORK", "GameFontBlack")
        new.text:SetJustifyH("LEFT")
        new.text:SetPoint("TOPLEFT", 20, -2)
        new:SetScript("OnClick", function(self) if self.onClick then self.onClick() end end)
        new:SetScript("OnEnter", function(self)
            if self.hint then
                GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
                GameTooltip:SetText(self.hint, 1, 1, 1, 1, true)
                GameTooltip:Show()
            end
        end)
        new:SetScript("OnLeave", function() GameTooltip:Hide() end)
        return new
    end)
    line.onClick, line.hint = onClick, hint
    line.icon:SetShown(icon ~= nil)
    if icon then line.icon:SetTexture(icon) end
    line.text:SetWidth(DETAIL_W - 24)
    line.text:SetHeight(0)
    line.text:SetText(text)
    line.text:SetTextColor(unpack(color or INK))
    local height = line.text:GetHeight() + 4
    line:SetSize(DETAIL_W, height)
    line:SetPoint("TOPLEFT", DETAIL_X, -page.y)
    line:EnableMouse(onClick ~= nil or hint ~= nil)
    page.y = page.y + height
end

local function AddItems(page, items)
    for i, pair in ipairs(items) do
        local id, count = pair[1], pair[2]
        local cell = Next(page.items, function()
            local new = CreateFrame("Button", nil, page.detail.child)
            new:SetSize(DETAIL_W / 2 - 4, 34)
            new.icon = new:CreateTexture(nil, "ARTWORK")
            new.icon:SetSize(32, 32)
            new.icon:SetPoint("LEFT", 2, 0)
            new.count = new:CreateFontString(nil, "OVERLAY", "NumberFontNormal")
            new.count:SetPoint("BOTTOMRIGHT", new.icon, -1, 1)
            new.name = new:CreateFontString(nil, "ARTWORK", "GameFontBlackSmall")
            new.name:SetJustifyH("LEFT")
            new.name:SetPoint("LEFT", new.icon, "RIGHT", 6, 0)
            new.name:SetSize(DETAIL_W / 2 - 46, 32)
            DCJournal.CreateItemMarks(new)
            new:SetScript("OnEnter", function(self)
                GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
                GameTooltip:SetHyperlink(self.link or "item:" .. self.itemID)
                if self.dcLookMissing then GameTooltip:AddLine(DCEJ_LOOK_MISSING, 0.78, 0.55, 1) end
                if type(self.dcUpgrade) == "number" then GameTooltip:AddLine(DCEJ_QUEST_UPGRADE:format(self.dcUpgrade), 0.1, 1, 0.1) end
                GameTooltip:Show()
            end)
            new:SetScript("OnLeave", function() GameTooltip:Hide() end)
            new:SetScript("OnClick", function(self) if self.link then HandleModifiedItemClick(self.link) end end)
            return new
        end)
        local name, link, quality = GetItemInfo(id)
        if not name then DCJournal.AwaitItem(id) end
        cell.itemID, cell.link = id, link
        cell.icon:SetTexture(GetItemIcon(id) or "Interface\\Icons\\INV_Misc_QuestionMark")
        cell.count:SetText(count > 1 and count or "")
        cell.name:SetText(name or DCEJ_QUEST_ITEM)
        -- the colours of the qualities are made for a dark ground
        local color = quality and quality > 1 and ITEM_QUALITY_COLORS[quality]
        cell.name:SetTextColor(color and color.r * 0.55 or INK[1], color and color.g * 0.55 or INK[2], color and color.b * 0.55 or INK[3])
        DCJournal.MarkItem(cell, id, link)
        cell:SetPoint("TOPLEFT", DETAIL_X + (i - 1) % 2 * DETAIL_W / 2, -page.y)
        if i % 2 == 0 or i == #items then page.y = page.y + 37 end
    end
end

-- What the server puts in for you: $N name, $R race, $C class, $G man:woman;
local function Say(text)
    local race, class = UnitRace("player") or "", UnitClass("player") or ""
    text = text:gsub("%$[gG]%s*([^:;]*):([^;]*);", UnitSex("player") == 3 and "%2" or "%1")
    text = text:gsub("%$[nN]", UnitName("player") or "")
    return (text:gsub("%$[rR]", race):gsub("%$[cC]", class))
end

local function PlaceText(who, instanceID)
    local place = who[2]
    if type(place) == "string" then
        return place
    elseif not place then
        return nil
    elseif place > 0 then
        return ("%s %d, %d"):format(ZoneName(who) or "", math.floor(who[3] * 100 + 0.5), math.floor(who[4] * 100 + 0.5))
    end
    local page = DCJournal.mapPages[instanceID]
    if place == 0 or not page or not page.floors then return DCEJ_QUEST_INSIDE end
    return DCEJ_QUEST_INSIDE_AT:format(DCJournal.FloorName(page, -place - 1))
end

local function AddPerson(page, who, title, inInstance)
    local instanceID = EncounterJournal.instanceID
    local name, place = WhoName(who), PlaceText(who, instanceID) or inInstance and DCEJ_QUEST_ON_THE_WAY
    if type(who[1]) == "number" then
        AddItems(page, { { who[1], 1 } })
        return
    end
    local onClick
    if type(who[2]) == "number" and who[2] > 0 then
        onClick = function() DCJournal.ShowOnWorldMap(who[2], who[3], who[4], name, title) end
    elseif type(who[2]) == "number" and who[2] < 0 and DCJournal.HasMapPage(instanceID) then
        onClick = function() DCJournal.ShowOnMapPage(name, { { -who[2] - 1, who[3], who[4] } }) end
    end
    AddLine(page, "Interface\\GossipFrame\\GossipGossipIcon", place and name .. " - " .. place or name, nil, onClick, onClick and DCEJ_QUEST_MAP_HINT)
end

local function AddButtons(page, id, quest)
    local entry = log[id]
    local first = DETAIL_X + 14                 -- the picture of the button is wider than the button
    local x = first
    local function Put(button, shown)
        button:SetShown(shown and true or false)
        if shown then
            button:SetPoint("TOPLEFT", x, -page.y - 4)
            x = x + 104
        end
    end
    Put(page.mapButton, #PlacesOn(quest, EncounterJournal.instanceID) > 0)
    Put(page.trackButton, entry)
    Put(page.shareButton, entry and GetNumPartyMembers() > 0)
    if entry then page.trackButton:SetText(IsQuestWatched(entry.index) and DCEJ_QUEST_UNTRACK or DCEJ_QUEST_TRACK) end
    if x > first then page.y = page.y + 34 end
end

local function Facts(quest)
    local facts = { quest.l and DCEJ_QUEST_LEVEL:format(quest.l) or DCEJ_QUEST_SCALES }
    if quest.m and quest.m > 1 then facts[#facts + 1] = quest.x and DCEJ_QUEST_LEVELS:format(quest.m, quest.x) or DCEJ_QUEST_FROM_LEVEL:format(quest.m) end
    if quest.s then facts[#facts + 1] = quest.s == ALLIANCE and FACTION_ALLIANCE or FACTION_HORDE end
    if quest.k then facts[#facts + 1] = _G["DCEJ_QUEST_" .. KINDS[quest.k]] end
    if quest.sk then facts[#facts + 1] = DCEJ_QUEST_SKILL:format(quest.sk) end
    if quest.ev then facts[#facts + 1] = DCEJ_QUEST_EVENT:format(quest.ev) end
    return table.concat(facts, ", ")
end

-- id: the quest or step that is shown; the steps on the right are always those that lead to it.
ShowQuest = function(page, id, keepPlace)
    if id ~= page.chosen then page.allSteps = false end
    page.chosen = id
    for _, row in ipairs(page.rows) do row.bar:SetShown(row.entry ~= nil and row.entry.id == id) end
    page.texts.used, page.lines.used, page.items.used, page.y = 0, 0, 0, 8

    local quest = id and DCJournal.GetQuest(id)
    page.mapButton:Hide()
    page.trackButton:Hide()
    page.shareButton:Hide()
    if quest then
        AddText(page, quest.t, "QuestTitleFont", INK, 3)
        AddText(page, Facts(quest), "GameFontBlackSmall", PALE, 8)
        if quest.o then AddText(page, Say(quest.o), "GameFontBlack") end

        local entry = log[id]
        if entry then
            for i = 1, GetNumQuestLeaderBoards(entry.index) or 0 do
                local text, _, finished = GetQuestLogLeaderBoard(i, entry.index)
                if text then AddLine(page, finished and CHECK or nil, text, finished and PALE or INK) end
            end
            if entry.complete then AddText(page, Progress(id), "GameFontBlack", HEAD) end
        elseif quest.n then
            for _, target in ipairs(quest.n) do
                AddLine(page, nil, target[2] > 1 and ("%s x %d"):format(target[1], target[2]) or target[1])
            end
        end
        AddButtons(page, id, quest)

        local steps = DCJournal.QuestSteps(id)
        if #steps > 1 then
            AddHead(page, DCEJ_QUEST_STEPS)
            local open, finished = false, 0
            while finished < #steps and steps[finished + 1].done do finished = finished + 1 end
            if finished > FEW and not page.allSteps then
                AddLine(page, CHECK, DCEJ_QUEST_STEPS_DONE:format(finished), PALE, function()
                    page.allSteps = true
                    ShowQuest(page, id, true)
                end)
            else
                finished = 0
            end
            for i = finished + 1, #steps do
                local step = steps[i]
                local other = DCJournal.GetQuest(step.id)
                local _, giver = Start(other, false)
                local text = ("%d. %s"):format(i, other.t)
                local zone = giver and not step.done and PlaceText(giver, EncounterJournal.instanceID)
                if giver and not step.done and step.id ~= id then
                    text = text .. "\n" .. (zone and WhoName(giver) .. " - " .. zone or WhoName(giver))
                end
                local usable = step.done or log[step.id] or not open
                AddLine(page, usable and StateIcon(step.id, other, step.done) or nil, text, (step.done or not usable) and PALE or INK,
                    step.id ~= id and function() ShowQuest(page, step.id) end or nil, step.id ~= id and other.o and Say(other.o) or nil)
                open = open or not step.done
            end
        end

        local inInstance = (" " .. DCJournal.pageQuests[EncounterJournal.instanceID] .. " "):find(" " .. id .. " ", 1, true)
        if quest.q or quest.g and #quest.g > 0 then AddHead(page, DCEJ_QUEST_START) end
        for _, who in ipairs(quest.g or {}) do AddPerson(page, who, quest.t, inInstance) end
        if quest.q then AddLine(page, "Interface\\GossipFrame\\GossipGossipIcon", DCEJ_QUEST_MASTER, nil, nil, DCEJ_QUEST_MASTER_HINT) end
        if quest.e then
            AddHead(page, DCEJ_QUEST_END)
            for _, who in ipairs(quest.e) do AddPerson(page, who, quest.t, inInstance) end
        end

        if quest.i then
            AddHead(page, DCEJ_QUEST_NEEDS)
            AddItems(page, quest.i)
        end
        if quest.pay then
            AddHead(page, DCEJ_QUEST_COSTS)
            AddText(page, GetCoinTextureString(quest.pay))
        end
        if quest.w then
            AddHead(page, DCEJ_QUEST_CHOICE)
            AddItems(page, quest.w)
        end
        if quest.r or quest.y then
            AddHead(page, DCEJ_QUEST_REWARDS)
            if quest.r then AddItems(page, quest.r) end
            if quest.y then AddText(page, GetCoinTextureString(quest.y)) end
        end
    end

    for _, pool in ipairs({ page.texts, page.lines, page.items }) do
        for i = pool.used + 1, #pool do pool[i]:Hide() end
    end
    page.detail.child:SetHeight(page.y + 10)
    page.detail.ScrollBar:SetShown(page.y + 10 > page.detail:GetHeight())
    if not keepPlace then page.detail.ScrollBar:SetValue(0) end
end

-- --- buttons, filter and events ---------------------------------------

local function Refresh(page)
    ReadMe()
    ReadLog()
    page.sorted = DCJournal.SortQuests(EncounterJournal.instanceID)
    FillList(page)
    page.filter:SetText(_G["DCEJ_QUEST_FILTER_" .. tostring(DCJournal.questFilter):upper()])
end

function DCJournal.RefreshQuests()
    local page = EncounterJournal and EncounterJournal.encounter and EncounterJournal.encounter.info.questPage
    if page and page.rows and page:IsVisible() then
        Refresh(page)
        ShowQuest(page, page.chosen, true)
        AskForDone()
    end
end

function DCJournal.SetQuestFilter(filter)
    DCJournal.questFilter = filter
    DCJournal.RefreshQuests()
end

local function FilterMenu()
    for _, filter in ipairs({ MINE, ALLIANCE, HORDE, ALL }) do
        local info = UIDropDownMenu_CreateInfo()
        info.text = _G["DCEJ_QUEST_FILTER_" .. tostring(filter):upper()]
        info.checked = DCJournal.questFilter == filter
        info.func = function() DCJournal.SetQuestFilter(filter) end
        UIDropDownMenu_AddButton(info)
    end
end

local function BuildPage(page)
    page.rows, page.texts, page.lines, page.items = {}, { used = 0 }, { used = 0 }, { used = 0 }
    page.closed = {}
    for section in pairs(CLOSED) do page.closed[section] = true end
    page.list.ScrollBar.scrollStep = 60
    page.detail.ScrollBar.scrollStep = 60
    page.empty = page:CreateFontString(nil, "ARTWORK", "GameFontBlack")
    page.empty:SetPoint("CENTER", page.list, "CENTER", -10, 40)
    page.empty:SetWidth(260)
    page.empty:SetText(DCEJ_QUEST_NONE)
    UIDropDownMenu_Initialize(page.filterMenu, FilterMenu, "MENU")

    local function Button(name, text, onClick)
        local button = CreateFrame("Button", "EncounterJournalQuest" .. name .. "Button", page.detail.child, "EJButtonTemplate")
        button:SetText(text)
        button:SetScript("OnClick", function()
            PlaySound("igMainMenuOption")
            onClick(page.chosen, DCJournal.GetQuest(page.chosen), log[page.chosen])
        end)
        return button
    end
    page.mapButton = Button("Map", DCEJ_QUEST_ON_MAP, function(_, quest)
        DCJournal.ShowOnMapPage(quest.t, PlacesOn(quest, EncounterJournal.instanceID))
    end)
    page.trackButton = Button("Track", DCEJ_QUEST_TRACK, function(id, _, entry)
        if not entry then return end
        if IsQuestWatched(entry.index) then RemoveQuestWatch(entry.index) else AddQuestWatch(entry.index) end
        if WatchFrame_Update then WatchFrame_Update() end
        ShowQuest(page, id, true)
    end)
    page.shareButton = Button("Share", DCEJ_QUEST_SHARE, function(_, _, entry)
        if not entry then return end
        local selected = GetQuestLogSelection()
        SelectQuestLogEntry(entry.index)
        if GetQuestLogPushable() then
            QuestLogPushQuest()
        else
            UIErrorsFrame:AddMessage(DCEJ_QUEST_NO_SHARE, 1, 0.1, 0.1)
        end
        SelectQuestLogEntry(selected)
    end)
end

function DCJournal.QuestPage_OnShow(page)
    if not page.rows then BuildPage(page) end
    DCJournal.TakeWholeBook()
    page.list.ScrollBar:SetValue(0)
    Refresh(page)
    ShowQuest(page, page.shown[1] and page.shown[1].id)
    AskForDone()
end

local waiting = false
local function RefreshSoon()
    if waiting then return end
    waiting = true
    C_Timer.After(0.3, function()
        waiting = false
        DCJournal.RefreshQuests()
    end)
end

local watcher = CreateFrame("Frame")
watcher:RegisterEvent("QUEST_QUERY_COMPLETE")
watcher:RegisterEvent("QUEST_LOG_UPDATE")
watcher:RegisterEvent("PLAYER_LEVEL_UP")
watcher:RegisterEvent("PARTY_MEMBERS_CHANGED")
watcher:SetScript("OnEvent", function(_, event)
    if event == "QUEST_QUERY_COMPLETE" then
        stale = false
        done = GetQuestsCompleted({}) or {}
    end
    RefreshSoon()
end)
hooksecurefunc("GetQuestReward", function() stale = true end)
DCJournal.OnItemsArrived(RefreshSoon)
