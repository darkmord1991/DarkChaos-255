-- Legion Assaults and the world quest window: Data.lua of the addon with the server's real messages. Started by a_window.py:
--   luajit a_window.lua <folder of DC-WorldQuests> <DCAddonProtocol.lua> <messages>
-- Loads Core.lua, MapData.lua and Data.lua as they are, and the JSON reader of the protocol addon. Prints what Data.lua made of `as`.
local folder, protocolFile, messages = arg[1], arg[2], arg[3]

local noop = setmetatable({}, { __index = function() return function() end end })
_G.CreateFrame = function() return setmetatable({}, { __index = function() return function() end end }) end
_G.wipe = function(t) for key in pairs(t) do t[key] = nil end return t end
local clock = 1000
_G.GetTime = function() return clock end
_G.GetNumQuestLogEntries = function() return 0 end
_G.UnitLevel = function() return 255 end
_G.UnitName = function() return "Tester" end
_G.GetRealmName = function() return "DC" end
_G.PlaySound, _G.PlaySoundFile = function() end, function() end
_G.UIErrorsFrame, _G.DEFAULT_CHAT_FRAME = noop, noop
_G.D_DAYS, _G.D_HOURS, _G.D_MINUTES = "%d Days", "%d Hours", "%d Minutes"

-- the reader, cut out of the protocol addon
local source = assert(io.open(protocolFile, "rb")):read("*a"):gsub("\r\n", "\n")
local from = assert(source:find("local _jstr, _jpos, _jlen", 1, true))
local to = assert(source:find("local function JsonDeepEqual", 1, true))
local DC = { LogNetEvent = function() end }
assert(loadstring("local DC = ...\n" .. source:sub(from, to - 1), "json"))(DC)

local WQ = {}
for _, file in ipairs({ "Core.lua", "MapData.lua", "Data.lua" }) do
    assert(loadfile(folder .. "/" .. file))("DC-WorldQuests", WQ)
end
WQ.db, WQ.character = {}, { hidden = {} }
local requests, handlers = {}, {}
_G.DCAddonProtocol = {
    RegisterHandler = function(_, _, opcode, call) handlers[opcode] = call end,
    Request = function(_, _, _, data) requests[#requests + 1] = data end,
}
WQ:Fire("READY")

-- which fields of `as` Data.lua asks for
local function Watched(value)
    local asked = {}
    return setmetatable({}, { __index = function(_, key) asked[key] = true return value[key] end }), asked
end

local function Keys(t)
    local list = {}
    for key in pairs(t or {}) do list[#list + 1] = tostring(key) end
    table.sort(list)
    return table.concat(list, ",")
end

local last
for line in io.lines(messages) do
    local scene, now, opcode, text = line:match("^([^\t]*)\t(%d+)\t(%d+)\t(.*)$")
    local data = assert(DC:_DecodeJSONLua(text), "not readable: " .. scene)
    opcode = tonumber(opcode)
    if opcode == WQ.OPCODES.SMSG_LIST and scene ~= last then
        WQ:DropRequest()
        WQ:RequestList(not scene:find("again"))
        last = scene
    end
    local sent, asked = data.as, nil
    if sent then data.as, asked = Watched(sent) end
    handlers[opcode](data)
    local kinds, titles, named = { 0, 0, 0 }, 0, 0
    for _, quest in ipairs(WQ.order) do
        if quest.k > 2 then
            kinds[quest.k - 2] = kinds[quest.k - 2] + 1
            titles = titles + (quest.t ~= "" and 1 or 0)
            named = named + (WQ.AreaName(quest.a) and 1 or 0)
        end
    end
    local out = { scene, now, opcode, Keys(sent), Keys(asked), table.concat(kinds, "/") .. " " .. titles .. " " .. named }
    local a = WQ.assault
    if a then
        local items = {}
        for _, item in ipairs(a.ch) do items[#items + 1] = item[1] .. "x" .. item[2] end
        for _, value in ipairs({ a.phase or "nil", a.zone, a.ends - 1000, a.nextZone, a.nextStart - 1000, a.q, a.t, a.have, a.need, a.st, a.g,
                                 table.concat(items, " "), WQ.AreaName(a.zone) or "-", WQ.NextAssaultText() or "-", tostring(WQ.IsBoardQuest(a.q)) }) do
            out[#out + 1] = tostring(value)
        end
    end
    print(table.concat(out, "\t"))
    if sent and scene:find("ending") then          -- the clock runs out on an open map before the server has said so
        clock = 1010
        local asks = #requests
        WQ:DropRequest()
        WQ:CheckAssault()
        assert(a.phase == "next" and WQ.NextAssaultText() and #requests == asks + 1, "the end by the clock: " .. scene)
        clock = 1000
        a.phase = WQ.GetAssaultPhase()
        last = nil
    end
end
