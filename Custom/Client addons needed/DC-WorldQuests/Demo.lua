--[[
    DC-WorldQuests Demo.lua
    =======================

    /dcwq demo: every part of the window with made-up data and without the server. A small stand-in for the server
    answers the same messages the real one gets, so the demo takes the same way through the addon.
]]

local _, WQ = ...

local Op = WQ.OPCODES

local AZSUNA = { { 1900, 250 }, { 1090, 150 } }
local HIGHMOUNTAIN = { { 1828, 250 }, { 1090, 150 } }
-- Items of the stock client, which every server knows
local ITEMS = { { 50193, 1 }, { 50194, 1 }, { 50197, 1 }, { 50050, 1 }, { 50052, 1 }, { 50227, 1 } }
local HOUR = 3600

local FIRST, WANTED, WEEKLY = 42018, 43606, 44175
local FIELD, BATTLE, ASSAULT = 45134, 46199, 45838      -- of the Legion Assault on Azsuna
local AZSUNA_ZONE, STORMHEIM_ZONE = 7334, 7541

-- id, title, kind, zone, x, y, goals, counts, seconds left, state
local QUESTS = {
    { FIRST, "Those Beyond Redemption", 0, 7334, 1023, 6200, { "Withered and nightfallen slain", "Ley siphons broken" },
        { 10, 4 }, 9 * HOUR },
    { 43801, "Shell Out Some Pain", 0, 7334, -3176, 4509, { "Seaspray crabs slain", "Mak'rana siltwalkers slain" },
        { 12, 3 }, 9 * HOUR },
    { 42019, "Tip the Scales", 0, 7334, -24, 5891,
        { "Hatecoil naga slain", "Hatecoil skrog slain", "Coral tridents taken" }, { 10, 2, 4 }, 40 * 60 },
    { WANTED, "WANTED: Arcavellus", 1, 7334, 1232, 5936, { "Arcavellus slain" }, { 1 }, 9 * HOUR },
    { 43027, "DANGER: Mortiferous", 2, 7334, -157, 7163, { "Mortiferous slain" }, { 1 }, 9 * HOUR },
    { 39424, "Everything!", 0, 7503, 5570, 4507, { "Feltotem slain", "Felshards shattered" }, { 10, 4 }, 9 * HOUR, 3 },
    { 41095, "Critical Crops", 0, 7503, 4209, 4632, { "Diseased grubs crushed", "Overgrown larvae slain" }, { 10, 3 },
        9 * HOUR },
    { 41692, "Shipwreck Scavengers", 0, 7503, 6548, 4507,
        { "Swamprock murlocs slain", "Crates of supplies recovered" }, { 10, 5 }, 9 * HOUR },
    { 44294, "WANTED: Sekhan", 1, 7503, 4354, 4468, { "Sekhan slain" }, { 1 }, 9 * HOUR, 3 },
    { 41696, "DANGER: Mawat'aki", 2, 7503, 3614, 3581, { "Mawat'aki slain" }, { 1 }, 9 * HOUR },
    { FIELD, "The Soul Harvesters", 3, 7334, 337, 7424, { "Soul harvesters slain", "Hellwing doombringers slain" },
        { 12, 2 }, 3 * HOUR + 60 },
    { 46146, "The Burning Shores", 3, 7334, -364, 6890, { "Burning fiends slain", "Shorefall infernals slain" },
        { 9, 5 }, 3 * HOUR + 60, 3 },
    { 46161, "Felcaller Thalezra", 4, 7334, -127, 6601, { "Felcaller Thalezra slain" }, { 1 }, 3 * HOUR + 60 },
    { BATTLE, "Battle for Azsuna", 5, 7334, 1050, 5970, { "Fel Commander Xeritas slain" }, { 1 }, 3 * HOUR + 60 },
}
local MONEY = { [0] = 388000, [1] = 582000, [2] = 776000, [3] = 388000, [4] = 776000, [5] = 1940000 }
local PAGE = 4

local weekly, assault
local finished          -- the quests that were done in this demo
local run = 0           -- counts the demos: a timer of an earlier one does nothing

local function Copy(value)
    if type(value) ~= "table" then
        return value
    end
    local copy = {}
    for key, entry in pairs(value) do
        copy[key] = Copy(entry)
    end
    return copy
end

local function Later(delay, call)
    local mine = run
    WQ.After(delay, function()
        if WQ.demo and run == mine then
            call()
        end
    end)
end

local function Describe(row)
    return {
        q = row[1], t = row[2], k = row[3], m = 1220, a = row[4], x = row[5], y = row[6], z = 0, r = 80, s = row[9],
        p = (row[3] == 2 or row[3] >= 4) and 3 or 1, o = Copy(row[7]), n = Copy(row[8]), g = MONEY[row[3]],
        rep = Copy(row[4] == 7334 and AZSUNA or HIGHMOUNTAIN), it = {},
        ch = row[3] ~= 0 and row[3] ~= 3 and Copy(ITEMS) or {},
        st = finished[row[1]] and WQ.DONE or row[10] or 0,
    }
end

-- Without an assault its quests are not in the list.
local function Offered()
    local rows = {}
    for _, row in ipairs(QUESTS) do
        if row[3] < 3 or assault.a ~= 0 then
            rows[#rows + 1] = row
        end
    end
    return rows
end

local function Done(questId, items)
    local quest = WQ.quests[questId]
    finished[questId] = true
    local ofAssault = questId == ASSAULT or quest and quest.k >= 3
    WQ:Receive(Op.SMSG_DONE, {
        q = questId,
        t = quest and quest.t or questId == ASSAULT and assault.t or weekly.t,
        g = quest and quest.g or 1940000,
        rep = quest and Copy(quest.rep) or { { 1090, 500 } },
        it = items or {},
        wk = Copy(weekly),
        as = ofAssault and Copy(assault) or nil,
    })
end

-- What the server does with a request
function WQ:DemoServer(opcode, data)
    if opcode == Op.CMSG_REQUEST_LIST then
        Later(0.1, function()
            local page, rows = {}, Offered()
            for index = data.off + 1, math.min(data.off + PAGE, #rows) do
                page[#page + 1] = Describe(rows[index])
            end
            local last = data.off + PAGE >= #rows
            WQ:Receive(Op.SMSG_LIST, {
                v = 1, off = data.off, total = #rows, done = last and 1 or 0, next = 9 * HOUR, q = page,
                wk = last and Copy(weekly) or nil, as = last and Copy(assault) or nil,
            })
        end)
    elseif opcode == Op.CMSG_COMPLETE then
        Later(0.3, function()
            if data.q == WEEKLY then
                weekly.st = WQ.DONE
            elseif data.q == ASSAULT then
                assault.st = WQ.DONE
            else
                weekly.have = weekly.have + 1
            end
            Done(data.q, { Copy(ITEMS[data.c + 1]) })
        end)
    end
end

-- ----------------------------------------------------------------------------
-- The parts
-- ----------------------------------------------------------------------------

local function Enter(questId)
    WQ:Receive(Op.SMSG_ENTER, { q = questId, s = 26 * HOUR })
end

local function Progress(questId, ...)
    local quest = WQ.quests[questId]
    if quest then
        quest.have = { ... }
        WQ:Fire("PROGRESS")
    end
end

local function Choose()
    local quest = WQ.quests[WANTED]
    quest.st = WQ.READY
    WQ:Fire("QUESTS")
    WQ:Receive(Op.SMSG_CHOOSE, { q = WANTED, t = quest.t, ch = Copy(ITEMS) })
end

local PARTS = {
    banner = function()
        Enter(FIRST)
    end,
    block = function()
        Enter(FIRST)
        Progress(FIRST, 6, 4)
    end,
    toast = function()
        weekly.have = weekly.have + 1
        Done(FIRST)
    end,
    choice = Choose,
    weekly = function()
        weekly.have, weekly.st = weekly.need, WQ.READY
        WQ:Receive(Op.SMSG_CHOOSE, { q = WEEKLY, t = weekly.t, ch = Copy(ITEMS) })
    end,
    -- The last field that was missing, and the reward of the whole assault
    assault = function()
        Enter(FIELD)
        Progress(FIELD, 9, 2)
        Later(5, function()
            assault.have, assault.st = assault.need, WQ.READY
            weekly.have = weekly.have + 1
            Done(FIELD)
        end)
        Later(9, function()
            WQ:Receive(Op.SMSG_CHOOSE, { q = ASSAULT, t = assault.t, ch = Copy(ITEMS) })
        end)
    end,
    -- The assault is over; the map says where the next one starts.
    next = function()
        assault = { a = 0, s = 0, nx = { STORMHEIM_ZONE, 7 * HOUR + 60 } }
        WQ:Receive(Op.SMSG_CHANGED)
    end,
}

-- One field from the first step to the toast, then a WANTED with its choice
local function PlayAll()
    Later(1.5, function()
        Enter(FIRST)
    end)
    for step, counts in ipairs({ { 2, 0 }, { 5, 1 }, { 7, 3 }, { 10, 3 } }) do
        Later(4 + step * 1.5, function()
            Progress(FIRST, counts[1], counts[2])
        end)
    end
    Later(12, PARTS.toast)
    Later(16, function()
        Enter(WANTED)
    end)
    Later(21, Choose)
end

-- ----------------------------------------------------------------------------
-- On and off
-- ----------------------------------------------------------------------------

local real
local KEPT = { "quests", "order", "version", "weekly", "assault", "minLevel", "known", "disabled", "character" }

local function Start(part)
    if not real then
        real = {}
        for _, key in ipairs(KEPT) do
            real[key] = WQ[key]
        end
    end
    run = run + 1
    WQ:DropRequest()
    WQ:CloseChoice()
    WQ.demo = true
    WQ.quests, WQ.order, WQ.version, WQ.minLevel, WQ.disabled = {}, {}, 0, nil, nil
    WQ.character = { hidden = {} }
    weekly = { q = WEEKLY, t = "The World Awaits", have = 6, need = 15, s = 4 * 24 * HOUR + 7 * HOUR, ch = Copy(ITEMS),
        st = 1 }
    assault = { a = AZSUNA_ZONE, s = 3 * HOUR + 60, q = ASSAULT, t = "Assault on Azsuna", have = 3, need = 4, st = 1,
        g = 1940000, ch = Copy(ITEMS), nx = { STORMHEIM_ZONE, 15.5 * HOUR } }
    finished = {}

    WQ:RequestList(true)
    Later(1, function()
        if part then
            PARTS[part]()
        else
            PlayAll()
        end
    end)
end

local function Stop()
    if not real then
        return
    end
    WQ:DropRequest()
    WQ:SetTracked(nil)
    WQ.demo = nil
    for _, key in ipairs(KEPT) do
        WQ[key] = real[key]
    end
    real = nil
    WQ:CloseChoice()
    WQ.CheckLog()
    local tracked = WQ.quests[WQ.character.tracked or 0]
    if tracked then
        WQ.SetArrow(tracked)            -- the demo may have moved it
    end
    WQ:Fire("QUESTS")
    WQ:Fire("WEEKLY")
    WQ:Fire("ASSAULT")
    WQ:RequestList(true)
end

-- ----------------------------------------------------------------------------
-- /dcwq
-- ----------------------------------------------------------------------------

local function ShowState()
    local states = { [0] = 0, [1] = 0, [2] = 0, [3] = 0 }
    for _, quest in ipairs(WQ.order) do
        local state = WQ.GetState(quest)
        states[state] = states[state] + 1
    end
    WQ.Print(("%d quests: %d open, %d in the log, %d waiting for your choice, %d done today."):format(
        #WQ.order, states[0], states[1], states[2], states[3]))
    if WQ.disabled then
        WQ.Print("This server has no world quests, or they are switched off.")
    elseif not WQ.HasProtocol() then
        WQ.Print("DC-AddonProtocol is missing.")
    elseif not WQ.known then
        WQ.Print("The server has not sent a list yet.")
        WQ:AskAgain()
    end
end

local HELP = {
    "/dcwq - this list and what is known now",
    "/dcwq map - show or hide the pins on the map",
    "/dcwq board - show or hide the weekly quest and the Legion Assault in the corner of the map",
    "/dcwq sound - sounds on or off",
    "/dcwq demo - a show with made-up quests (open the map to see the pins); again to end it",
    "/dcwq demo banner, block, toast, choice, weekly, assault or next - one part of it",
}

SLASH_DCWQ1 = "/dcwq"
SLASH_DCWQ2 = "/worldquests"
SlashCmdList["DCWQ"] = function(text)
    local command, rest = (text or ""):lower():match("^%s*(%S*)%s*(.-)%s*$")
    if command == "demo" then
        if rest ~= "" and not PARTS[rest] then
            WQ.Print(HELP[6])
        elseif WQ.demo and rest == "" then
            Stop()
            WQ.Print("Demo ended.")
        else
            Start(rest ~= "" and rest or nil)
            WQ.Print("Demo with made-up quests. /dcwq demo ends it.")
        end
    elseif command == "map" then
        WQ:SetOption("showPins", not WQ.db.showPins)
        WQ.Print("Pins on the map: " .. (WQ.db.showPins and "on" or "off"))
    elseif command == "board" then
        WQ:SetOption("showBoard", not WQ.db.showBoard)
        WQ.Print("Boards on the map: " .. (WQ.db.showBoard and "on" or "off"))
    elseif command == "sound" then
        WQ:SetOption("sounds", not WQ.db.sounds)
        WQ.Print("Sounds: " .. (WQ.db.sounds and "on" or "off"))
    else
        for _, line in ipairs(HELP) do
            WQ.Print(line)
        end
        ShowState()
    end
end
