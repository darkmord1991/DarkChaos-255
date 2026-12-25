--[[
    DC-WorldQuests Data.lua
    =======================

    The protocol (module WQST) and the quests of the day.

    The list comes in pages, one per request. Its version is compared by the server at the first page only; a later
    page with another version means that the list changed in between, so it is fetched from the start again.

    A quest's state is the server's (open, in the log, waiting for the choice, done today), corrected by the client's
    own quest log, which is always the newer one. The counts of a quest in the log are read there too: the server
    sends none.
]]

local _, WQ = ...

WQ.OPEN, WQ.IN_LOG, WQ.READY, WQ.DONE = 0, 1, 2, 3

local MODULE = "WQST"
local OPCODES = {                       -- DCOpcodes.lua has the same table; an older copy of it has not
    CMSG_REQUEST_LIST = 0x01,
    CMSG_COMPLETE = 0x02,
    SMSG_LIST = 0x10,
    SMSG_ENTER = 0x11,
    SMSG_LEAVE = 0x12,
    SMSG_DONE = 0x13,
    SMSG_CHOOSE = 0x14,
    SMSG_CHANGED = 0x15,
    SMSG_ERROR = 0x1F,
}
WQ.OPCODES = OPCODES
local MODULE_DISABLED = 2               -- DCAddon::ErrorCode::MODULE_DISABLED

local FIRST_REQUEST_DELAY = 3           -- the handshake of DC-AddonProtocol goes first
local PAGE_TIMEOUT = 8
local MAX_TRIES = 3
local REFRESH_SECONDS = 10              -- not more often when the map is opened again and again

WQ.quests = {}                          -- id -> quest
WQ.order = {}                           -- the quests as the server lists them
WQ.version = 0
WQ.weekly = nil
WQ.assault = nil                        -- the Legion Assault and the next one; nil on a server without them
WQ.minLevel = nil                       -- set while the player is below it

local protocol
local request                           -- the list being fetched: { version, quests, tries, at }
local lastRequest
local stale = true
local answered = false                  -- anything at all has come from the server's WQST
local silent = false                    -- the one question of this login got no answer: no more questions
local waitingEnters = {}                -- entered a field whose quest the list does not have yet

-- ----------------------------------------------------------------------------
-- The quest log
-- ----------------------------------------------------------------------------

local logIndex, logReady = {}, {}
local logHidden = false                 -- a closed heading hides quests from the client's own functions
local logSignature = ""

local function ScanLog()
    wipe(logIndex)
    wipe(logReady)
    logHidden = false
    for index = 1, GetNumQuestLogEntries() do
        local _, _, _, _, isHeader, isCollapsed, isComplete, _, questId = GetQuestLogTitle(index)
        if isHeader then
            logHidden = logHidden or (isCollapsed and true or false)
        elseif questId and WQ.quests[questId] then
            logIndex[questId] = index
            logReady[questId] = isComplete == 1 or nil
            WQ.quests[questId].seenInLog = true
        end
    end
end

-- A world quest is shown in our own block. Whatever put it into the quest list as well (DC-QOS watches every new
-- quest) is undone here.
local function TakeOutOfWatchFrame()
    local changed = false
    for _, index in pairs(logIndex) do
        if IsQuestWatched(index) then
            RemoveQuestWatch(index)
            changed = true
        end
    end
    if changed and WatchFrame_Update then
        WatchFrame_Update()
    end
end

function WQ.GetLogIndex(quest)
    return logIndex[quest.q]
end

function WQ.GetState(quest)
    if quest.st == WQ.DONE then
        return WQ.DONE
    elseif logIndex[quest.q] then
        return logReady[quest.q] and WQ.READY or WQ.IN_LOG
    elseif quest.st == WQ.OPEN or not quest.seenInLog then
        return quest.st                 -- the log can be a moment behind the server
    end
    return logHidden and quest.st or WQ.OPEN
end

local function ReadGoal(text)
    local goal, have, need = text:match("^(.*):%s*([%-%d]+)%s*/%s*([%-%d]+)%s*$")
    if goal then
        return goal, tonumber(have), tonumber(need)
    end
    return text
end

-- The goals as { text, have, need, finished }, from the log or, for an open quest, from the list.
function WQ.GetGoals(quest)
    local goals = {}
    local index = logIndex[quest.q]
    local count = index and GetNumQuestLeaderBoards(index) or 0
    for goal = 1, count do
        local text, _, finished = GetQuestLogLeaderBoard(goal, index)
        if text and text ~= "" then
            local line, have, need = ReadGoal(text)
            goals[#goals + 1] = { text = line, have = have, need = need, finished = finished and true or false }
        end
    end
    if #goals > 0 then
        return goals
    end

    local state = WQ.GetState(quest)
    local all = state == WQ.READY or state == WQ.DONE
    for goal, text in ipairs(quest.o or {}) do
        local need = quest.n and quest.n[goal] or 1
        local have = all and need or quest.have and quest.have[goal] or 0
        goals[goal] = { text = text, have = have, need = need, finished = have >= need }
    end
    return goals
end

-- "3/8 Felblood raiders slain", as retail writes it
function WQ.GoalText(goal)
    if goal.have and goal.need then
        return ("%d/%d %s"):format(goal.have, goal.need, goal.text)
    end
    return goal.text
end

function WQ.SecondsLeft(quest)
    return quest.ends and math.max(quest.ends - GetTime(), 0) or nil
end

-- Quests worth a pin: an open one only as long as it can be taken.
function WQ.IsListed(quest)
    local state = WQ.GetState(quest)
    return state == WQ.IN_LOG or state == WQ.READY or not quest.ends or quest.ends > GetTime()
end

-- The level a quest still asks for, nil when the player has it.
function WQ.MissingLevel(quest)
    local level = quest.lv or WQ.minLevel
    return level and UnitLevel("player") < level and level or nil
end

-- A quest under a closed heading has no counts. The heading of its zone is opened, once a session: a player who closes
-- it again wants it so.
local openedZones = {}
local function OpenHeading(quest)
    local zone = WQ.ZoneName(quest)
    if openedZones[zone] then
        return
    end
    openedZones[zone] = true
    for index = 1, GetNumQuestLogEntries() do
        local title, _, _, _, isHeader, isCollapsed = GetQuestLogTitle(index)
        if isHeader and isCollapsed and title == zone then
            ExpandQuestHeader(index)
            ScanLog()
            return
        end
    end
end

-- What changed in the log since the last look: a count, or a quest that came or went.
local function CheckLog()
    if not next(WQ.quests) then
        return
    end
    ScanLog()

    if logHidden then
        for _, quest in ipairs(WQ.order) do
            if quest.st == WQ.IN_LOG and not logIndex[quest.q] then
                OpenHeading(quest)
            end
        end
    end
    TakeOutOfWatchFrame()

    local parts = {}
    for _, quest in ipairs(WQ.order) do
        if logIndex[quest.q] then
            parts[#parts + 1] = quest.q .. (logReady[quest.q] and "!" or "")
            for _, goal in ipairs(WQ.GetGoals(quest)) do
                parts[#parts + 1] = goal.have or goal.text
            end
        end
    end
    local signature = table.concat(parts, ",")
    if signature ~= logSignature then
        logSignature = signature
        WQ:Fire("PROGRESS")
    end
end
WQ.CheckLog = CheckLog

-- ----------------------------------------------------------------------------
-- Tracking: one quest, chosen by a click on its pin
-- ----------------------------------------------------------------------------

local function SetArrow(quest)
    local navigation = WQ.GetQosModule("Navigation")
    if not navigation then
        return
    end

    if quest then
        local map = WQ.GetZoneMap(quest)
        local x, y = WQ.ToMap(map, quest.x, quest.y)
        if x and navigation.SetManualWaypoint then
            pcall(navigation.SetManualWaypoint, navigation, x, y, map.row + 1, quest.t)
        end
    elseif WQ.character.arrow and navigation.ClearManualWaypoint then
        -- Only our own waypoint: the player may have set another one since.
        local settings = DCQOS.settings and DCQOS.settings.navigation
        local manual = settings and settings.manual
        if manual and manual.active and manual.label == WQ.character.arrow then
            pcall(navigation.ClearManualWaypoint, navigation)
        end
    end
    WQ.character.arrow = quest and quest.t or nil
end
WQ.SetArrow = SetArrow

function WQ.IsTracked(quest)
    return WQ.character ~= nil and WQ.character.tracked == quest.q
end

function WQ:SetTracked(quest)
    local questId = quest and quest.q or nil
    if self.character.tracked == questId then
        return
    end
    SetArrow(nil)
    self.character.tracked = questId
    if quest then
        self.character.hidden[questId] = nil
        SetArrow(quest)
    end
    self:Fire("TRACKED")
end

function WQ:ToggleTracked(quest)
    if self.IsTracked(quest) then
        PlaySound("igMainMenuOptionCheckBoxOff")
        self:SetTracked(nil)
    else
        PlaySound("igMainMenuOptionCheckBoxOn")
        self:SetTracked(quest)
    end
end

-- ----------------------------------------------------------------------------
-- The list
-- ----------------------------------------------------------------------------

local function Number(value, default)
    return tonumber(value) or default
end

-- Everything that later code reads without asking. A quest without number or title is left out.
local function CheckQuest(quest)
    if type(quest) ~= "table" or not tonumber(quest.q) or type(quest.t) ~= "string" then
        return nil
    end
    quest.q = Number(quest.q)
    quest.k = WQ.KINDS[Number(quest.k, 0)] and Number(quest.k, 0) or 0
    quest.m, quest.a = Number(quest.m, 0), Number(quest.a, 0)
    quest.x, quest.y, quest.z = Number(quest.x, 0), Number(quest.y, 0), Number(quest.z, 0)
    quest.st, quest.p, quest.g = Number(quest.st, 0), Number(quest.p, 1), Number(quest.g, 0)
    quest.sk, quest.lv = Number(quest.sk, 0), tonumber(quest.lv)
    for _, key in ipairs({ "o", "n", "rep", "it", "ch" }) do
        if type(quest[key]) ~= "table" then
            quest[key] = {}
        end
    end
    quest.ends = tonumber(quest.s) and GetTime() + quest.s or nil
    return quest
end

local function SetWeekly(weekly)
    if type(weekly) ~= "table" or not tonumber(weekly.q) then
        return
    end
    weekly.q, weekly.st = Number(weekly.q), Number(weekly.st, 0)
    weekly.have, weekly.need = Number(weekly.have, 0), math.max(Number(weekly.need, 1), 1)
    weekly.ch = type(weekly.ch) == "table" and weekly.ch or {}
    weekly.t = type(weekly.t) == "string" and weekly.t or WQ.L.BOARD_TITLE
    weekly.ends = tonumber(weekly.s) and GetTime() + weekly.s or nil
    WQ.weekly = weekly
    WQ:Fire("WEEKLY")
end

-- What the map says about it: "running", "next" (none now, the next one is known) or nil. It goes by the clock, so an
-- assault ends on an open map before the server has said so.
function WQ.GetAssaultPhase()
    local assault, now = WQ.assault, GetTime()
    if not assault then
        return nil
    elseif assault.zone > 0 and assault.ends > now then
        return "running"
    end
    return assault.nextZone > 0 and assault.nextStart > now and "next" or nil
end

local function SetAssault(data)
    local before = WQ.assault
    WQ.assault = nil
    if type(data) == "table" then
        local following = type(data.nx) == "table" and data.nx or {}
        local now = GetTime()
        WQ.assault = {
            zone = Number(data.a, 0), ends = now + Number(data.s, 0),
            nextZone = Number(following[1], 0), nextStart = now + Number(following[2], 0),
            q = Number(data.q, 0), t = type(data.t) == "string" and data.t or WQ.L.ASSAULT,
            have = Number(data.have, 0), need = math.max(Number(data.need, 1), 1), st = Number(data.st, 0),
            g = Number(data.g, 0), ch = type(data.ch) == "table" and data.ch or {},
        }
        WQ.assault.phase = WQ.GetAssaultPhase()
    end
    if before or WQ.assault then
        WQ:Fire("ASSAULT")
    end
end

-- Once a second while the map is open: has an assault ended or begun since?
function WQ:CheckAssault()
    local assault = self.assault
    if assault and assault.phase ~= self.GetAssaultPhase() then
        assault.phase = self.GetAssaultPhase()
        stale = true                    -- other quests, too
        self:Fire("ASSAULT")
        self:RequestList()
    end
end

-- "Next: Stormheim in 7 Hours", nil when nobody knows
function WQ.NextAssaultText()
    local assault = WQ.assault
    if not assault or assault.nextZone == 0 or assault.nextStart <= GetTime() then
        return nil
    end
    return WQ.L.ASSAULT_NEXT:format(WQ.AreaName(assault.nextZone) or WQ.Continent.name,
        WQ.FormatTime(assault.nextStart - GetTime()))
end

-- The quests of the two boards. They stand in the quest list like any other and never on the map.
function WQ.IsBoardQuest(questId)
    return WQ.weekly ~= nil and WQ.weekly.q == questId
        or WQ.assault ~= nil and WQ.assault.q == questId and questId ~= 0
end

-- The protocol's debug log keeps every request until its answer and tells the player of one without. It knows an
-- answer by its number only (request + 15), which fits the list and nothing else of ours.
local function ForgetPending()
    local pending = protocol and protocol._pendingRequests
    if type(pending) ~= "table" then
        return
    end
    for key, entry in pairs(pending) do
        if type(entry) == "table" and entry.module == MODULE then
            pending[key] = nil
        end
    end
end

local function SendRequest(version, offset)
    request.at = GetTime()
    lastRequest = request.at
    WQ:Send(OPCODES.CMSG_REQUEST_LIST, { v = version, off = offset })

    local mine = request
    if mine.timer then
        WQ.CancelTimer(mine.timer)
    end
    mine.timer = WQ.After(PAGE_TIMEOUT, function()
        if request ~= mine then
            return
        end
        request = nil
        ForgetPending()
        if not (answered or WQ.demo) then
            silent = true               -- a server without world quests
        elseif mine.tries < MAX_TRIES then
            -- A page got lost (a loading screen drops messages): once more from the start.
            WQ:RequestList(mine.fresh, mine.tries + 1)
        end
    end)
end

-- fresh: as if nothing was held. The server then also names the choices that wait.
function WQ:RequestList(fresh, tries)
    if self.disabled or request or not self.demo and (silent or not protocol) then
        return
    end
    request = { fresh = fresh, tries = tries or 1, quests = {} }
    SendRequest(fresh and 0 or self.version, 0)
end

local function FinishRequest()
    if request and request.timer then
        WQ.CancelTimer(request.timer)
    end
    request = nil
    stale = false
end

-- The demo begins or ends: an answer on its way belongs to the other side.
function WQ:DropRequest()
    FinishRequest()
    stale = true
    wipe(waitingEnters)
end

local function TellWaitingEnters()
    for questId, data in pairs(waitingEnters) do
        waitingEnters[questId] = nil
        if WQ.quests[questId] then
            WQ:Receive(OPCODES.SMSG_ENTER, data)
        end
    end
end

local function TakeList(quests, version)
    local before = WQ.quests
    WQ.quests, WQ.order, WQ.version = {}, {}, version
    for _, quest in ipairs(quests) do
        if not WQ.quests[quest.q] then
            local old = before[quest.q]
            quest.entered = old and old.entered
            WQ.quests[quest.q] = quest
            WQ.order[#WQ.order + 1] = quest
        end
    end

    local tracked = WQ.character.tracked
    if tracked and (not WQ.quests[tracked] or WQ.quests[tracked].st == WQ.DONE) then
        WQ:SetTracked(nil)
    end
    for questId in pairs(WQ.character.hidden) do
        if not WQ.quests[questId] then
            WQ.character.hidden[questId] = nil
        end
    end
end

local function OnList(data)
    if type(data) ~= "table" or not request then
        return
    end
    WQ.minLevel = tonumber(data.lvl)
    WQ.known = true

    if Number(data.up, 0) == 1 then
        for _, state in ipairs(type(data.st) == "table" and data.st or {}) do
            local quest = WQ.quests[Number(state[1], 0)]
            if quest then
                quest.st = Number(state[2], 0)
                quest.ends = tonumber(state[3]) and GetTime() + state[3] or quest.ends
            end
        end
        FinishRequest()
    else
        local offset, version = Number(data.off, 0), Number(data.v, 0)
        if offset ~= #request.quests + (request.dropped or 0) then
            return                      -- an answer to an earlier request
        end
        if offset == 0 then
            request.version = version
        elseif version ~= request.version then
            -- The list changed between two pages.
            local tries, fresh = request.tries, request.fresh
            WQ.CancelTimer(request.timer)
            request = nil
            if tries < MAX_TRIES then
                WQ:RequestList(fresh, tries + 1)
            end
            return
        end

        local page = type(data.q) == "table" and data.q or {}
        for _, quest in ipairs(page) do
            quest = CheckQuest(quest)
            if quest then
                table.insert(request.quests, quest)
            else
                request.dropped = (request.dropped or 0) + 1
            end
        end
        if Number(data.done, 0) ~= 1 and #page > 0 then
            SendRequest(version, offset + #page)
            return
        end
        TakeList(request.quests, version)
        FinishRequest()
    end

    if type(data.wk) == "table" then
        SetWeekly(data.wk)
    elseif WQ.weekly then
        WQ.weekly = nil                 -- there is none to show
        WQ:Fire("WEEKLY")
    end
    SetAssault(data.as)
    CheckLog()
    WQ:Fire("QUESTS")
    TellWaitingEnters()
end

-- ----------------------------------------------------------------------------
-- What happens to a quest
-- ----------------------------------------------------------------------------

local function OnEnter(data)
    local quest = WQ.quests[Number(data.q, 0)]
    if not quest then
        waitingEnters[Number(data.q, 0)] = data
        WQ:RequestList(true)
        return
    end

    if Number(data.full, 0) == 1 then
        WQ.ShowError(WQ.L.LOG_FULL)
        return
    end

    quest.st = WQ.IN_LOG
    quest.entered = GetTime()
    quest.seenInLog = nil
    quest.have = nil
    quest.ends = tonumber(data.s) and GetTime() + data.s or quest.ends
    WQ.character.hidden[quest.q] = nil
    CheckLog()
    WQ:Fire("QUESTS")
    WQ:Fire("ENTER", quest)
end

local function OnLeave(data)
    local quest = WQ.quests[Number(data.q, 0)]
    waitingEnters[Number(data.q, 0)] = nil
    if not quest then
        return
    end

    quest.st = WQ.OPEN
    quest.entered = nil
    quest.have = nil
    if data.why == "over" then
        -- It was of an earlier round: nobody can take it any more.
        WQ.quests[quest.q] = nil
        for index = #WQ.order, 1, -1 do
            if WQ.order[index] == quest then
                table.remove(WQ.order, index)
            end
        end
        if WQ.IsTracked(quest) then
            WQ:SetTracked(nil)
        end
        stale = true
    end
    CheckLog()
    WQ:Fire("QUESTS")
end

local function OnChanged()
    stale = true
    if WQ.IsMapOpen() then
        WQ:RequestList()
    end
end

local function OnDone(data)
    local questId = Number(data.q, 0)
    local quest = WQ.quests[questId]
    if quest then
        quest.st = WQ.DONE
        quest.entered = nil
        if WQ.IsTracked(quest) then
            WQ:SetTracked(nil)
        end
    end
    SetWeekly(data.wk)
    if type(data.as) == "table" then
        -- A quest of the assault. The closing battle may have come into the list with it.
        SetAssault(data.as)
        OnChanged()
    end
    CheckLog()
    WQ:Fire("QUESTS")
    WQ:Fire("DONE", {
        q = questId,
        t = type(data.t) == "string" and data.t or quest and quest.t or "",
        g = Number(data.g, 0),
        rep = type(data.rep) == "table" and data.rep or {},
        it = type(data.it) == "table" and data.it or {},
        weekly = not quest and WQ.IsBoardQuest(questId),
    })
end

local function OnChoose(data)
    if type(data.ch) == "table" and #data.ch > 0 then
        local quest = WQ.quests[Number(data.q, 0)]
        WQ:Fire("CHOOSE", {
            q = Number(data.q, 0),
            t = type(data.t) == "string" and data.t or quest and quest.t or "",
            ch = data.ch,
        })
    end
end

local function OnError(data)
    if type(data.e) == "string" and data.e ~= "" then
        WQ.ShowError(data.e)
    end
    WQ:Fire("ERROR", Number(data.q, 0), data.e)
end

local RECEIVERS = {
    [OPCODES.SMSG_LIST] = OnList,
    [OPCODES.SMSG_ENTER] = OnEnter,
    [OPCODES.SMSG_LEAVE] = OnLeave,
    [OPCODES.SMSG_DONE] = OnDone,
    [OPCODES.SMSG_CHOOSE] = OnChoose,
    [OPCODES.SMSG_CHANGED] = OnChanged,
    [OPCODES.SMSG_ERROR] = OnError,
}

function WQ:Receive(opcode, data)
    if self.character then
        RECEIVERS[opcode](type(data) == "table" and data or {})
    end
end

function WQ:Send(opcode, data)
    if self.demo then
        self:DemoServer(opcode, data)
    elseif protocol then
        protocol:Request(MODULE, opcode, data)
    end
end

-- Take the reward of a finished quest. choice: the item's place in the list, counted from 1.
function WQ:Complete(questId, choice)
    self:Send(OPCODES.CMSG_COMPLETE, { q = questId, c = choice - 1 })
end

-- ----------------------------------------------------------------------------
-- DC-AddonProtocol
-- ----------------------------------------------------------------------------

-- A text error of the protocol itself. SMSG_ERROR has the number of the protocol's own error message: by addon chat
-- its JSON text arrives here instead of in the handler.
local function OnProtocolError(code, message)
    if WQ.demo then
        return
    end
    if type(message) == "string" and message:sub(1, 1) == "{" and protocol.DecodeJSON then
        local ok, data = pcall(protocol.DecodeJSON, protocol, message)
        if ok and type(data) == "table" then
            answered, silent = true, false
            WQ:Receive(OPCODES.SMSG_ERROR, data)
        end
    elseif tonumber(code) == MODULE_DISABLED then
        WQ:SetDisabled()                -- also a server that does not know the module at all
    end
end

-- By the player's own hand (/dcwq): one more question to a server that did not answer.
function WQ:AskAgain()
    if silent then
        silent = false
        self:RequestList(true)
    end
end

-- DC.WorldQuests.Enable is 0: nothing of ours is shown until the next login.
function WQ:SetDisabled()
    self.disabled = true
    FinishRequest()
    ForgetPending()
    self.quests, self.order, self.version, self.weekly, self.assault, self.known = {}, {}, 0, nil, nil, nil
    self:Fire("QUESTS")
    self:Fire("WEEKLY")
    self:Fire("ASSAULT")
end

local function Connect()
    if protocol then
        return
    end
    local dc = rawget(_G, "DCAddonProtocol")
    if type(dc) ~= "table" or not dc.Request or not dc.RegisterHandler then
        return
    end
    protocol = dc
    for opcode in pairs(RECEIVERS) do
        dc:RegisterHandler(MODULE, opcode, function(data)
            answered, silent = true, false
            if opcode ~= OPCODES.SMSG_LIST then
                ForgetPending()
            end
            if not WQ.demo then
                WQ:Receive(opcode, data)
            end
        end)
    end
    if dc.RegisterErrorHandler then
        dc:RegisterErrorHandler(MODULE, OnProtocolError)
    end
end

function WQ.HasProtocol()
    return protocol ~= nil
end

function WQ.IsMapOpen()
    return WorldMapFrame ~= nil and WorldMapFrame:IsShown() and true or false
end

-- The map was opened, or turned to another zone, on a continent with world quests.
function WQ:OnMapShown()
    if stale or not lastRequest or GetTime() - lastRequest >= REFRESH_SECONDS then
        self:RequestList(not self.known)
    end
end

WQ:Listen("READY", Connect)

local loggedIn = false
WQ:OnEvent("PLAYER_ENTERING_WORLD", function()
    Connect()
    local first = not loggedIn
    loggedIn = true
    WQ.After(FIRST_REQUEST_DELAY, function()
        -- Later loading screens may have swallowed a message: ask for the states.
        WQ:RequestList(first or not WQ.known)
    end)
end)

WQ:OnEvent("QUEST_LOG_UPDATE", CheckLog)

-- The client and DC-QOS put a new or a moved quest into the quest list at these; they come first.
local checking = false
local function CheckSoon()
    if not checking and next(WQ.quests) then
        checking = true
        WQ.After(0, function()
            checking = false
            CheckLog()
        end)
    end
end
WQ:OnEvent("QUEST_ACCEPTED", CheckSoon)
WQ:OnEvent("QUEST_WATCH_UPDATE", CheckSoon)
WQ:OnEvent("UNIT_QUEST_LOG_CHANGED", function(unit)
    if unit == "player" then
        CheckLog()
    end
end)
WQ:OnEvent("PLAYER_LEVEL_UP", function()
    local locked = WQ.minLevel ~= nil
    for _, quest in pairs(WQ.quests) do
        locked = locked or quest.lv ~= nil
    end
    if locked then
        stale = true
        WQ:Fire("QUESTS")
    end
end)
