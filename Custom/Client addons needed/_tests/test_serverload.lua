--[[
    The "Server load" window of DC-GM (Commands/ServerLoad.lua, Frames/Frames_ServerLoad.lua) and the layer in its GPS
    tool (Commands/DC.lua), on the strict 3.3.5a client. The server module (dc_addon_layers.cpp) is played by the test.
    The rest of DC-GM is a stand-in here; test_dcgm.lua loads the addon whole.

    Run from this directory:  lua test_serverload.lua        (-v prints every check)
]]

dofile("talents_sim.lua")
dofile("talents_client.lua")
local T = dofile("talents_testlib.lua")
local ok, section, noNewErrors = T.ok, T.section, T.noNewErrors

local ROOT = SIM.ADDONS_DIR .. "DC-GM/"

local errorHandlers = {}
function DCAddonProtocol:IsConnected()
    return true
end
function DCAddonProtocol:RegisterErrorHandler(module, handler)
    errorHandlers[module] = handler
end

-- UIPanelTemplates.lua, as far as the window needs it
function FauxScrollFrame_Update(frame, numItems, numToDisplay)
    frame.offset = math.min(frame.offset or 0, math.max(0, numItems - numToDisplay))
end
function FauxScrollFrame_GetOffset(frame)
    return frame.offset or 0
end
function FauxScrollFrame_OnVerticalScroll(frame, value, itemHeight, updateFunction)
    frame.offset = math.floor(value / itemHeight + 0.5)
    updateFunction(frame)
end

local grey = { r = 0.2, g = 0.2, b = 0.2 }
local commands, printed, dialog, events = {}, {}, nil, {}
AzerothAdmin = {
    db = { account = { style = {
        color = { backgrounds = grey, buttons = grey, frames = grey },
        transparency = { backgrounds = 0.8, buttons = 0.8, frames = 0.8 },
    } } },
    ChatMsg = function(_, text) commands[#commands + 1] = text end,
    Print = function(_, text) printed[#printed + 1] = text end,
    PrepareScript = function(_, object, _, script) object:SetScript("OnClick", script) end,
    ShowConfirmDialog = function(_, text, accept) dialog = { text = text, accept = accept } end,
    RegisterEvent = function(_, event, method) events[event] = method end,
    UnregisterEvent = function(_, event) events[event] = nil end,
}

SIM.LoadFile(SIM.ADDONS_DIR .. "DC-AddonProtocol/DCCompat.lua", "DC-AddonProtocol", {})
SIM.LoadFile(SIM.ADDONS_DIR .. "DC-AddonProtocol/DCOpcodes.lua", "DC-AddonProtocol", {})
SIM.LoadFile(ROOT .. "Libraries/LibStub/LibStub.lua", "DC-GM", {})
SIM.LoadFile(ROOT .. "Libraries/FrameLib-1.0/FrameLib-1.0.lua", "DC-GM", {})
SIM.LoadFile(ROOT .. "Libraries/Graph-1.0/Graph-1.0.lua", "DC-GM", {})
FrameLib = LibStub("FrameLib-1.0")
SIM.LoadFile(ROOT .. "Commands/DC.lua", "DC-GM", {})
SIM.LoadFile(ROOT .. "Commands/ServerLoad.lua", "DC-GM", {})
SIM.LoadFile(ROOT .. "Frames/Frames_Charts.lua", "DC-GM", {})
SIM.LoadFile(ROOT .. "Frames/Frames_ServerLoad.lua", "DC-GM", {})
noNewErrors("the files load")

local OP = DCAddonProtocol.Opcode.Layers
local ServerLoad = AzerothAdmin.ServerLoad

local function sent()
    local out = DCAddonProtocol.sent
    DCAddonProtocol.sent = {}
    return out
end

-- Kalimdor with layers 1 and 2 open and 3 closing, and a map without layers
local function record(more)
    local data = {
        m = 1, l = 2, i = 5, dt = 5000, w = 26, w95 = 61, p = 3, b = 2400, e = true, a = true, ct = 12.5,
        maps = {
            { m = 1, n = "Kalimdor", x = 4, o = 2, c = { group = 2, room = 10 },
                l = { { 2, 1200, 18.1, 38.2, 12.5, true }, { 1, 1100, 22.4, 38.2, 61, true }, { 0, 40, 1.2, 38.2, 3, false } } },
            { m = 571, n = "Northrend", x = 1, o = 1, c = {}, l = { { 0, 60, 4, 38.2, 5, true } } },
        },
    }
    for key, value in pairs(more or {}) do
        data[key] = value
    end
    return data
end

local function push(data)
    SIM.Deliver("LAYR", OP.SMSG_GM_LOAD, data or record())
    SIM.Run(0.3)
end

local function plain(text)
    return (text:gsub("|c%x%x%x%x%x%x%x%x", ""):gsub("|r", ""))
end

local function rowText(index)
    local button = _G["ma_serverload_row" .. index]
    if not button:IsShown() then
        return nil
    end
    local texts = {}
    for i, cell in ipairs(button.cells) do
        texts[i] = plain(cell:GetText() or "")
    end
    return table.concat(texts, " | ")
end

local function click(caption)
    for i = 1, 8 do
        local button = _G["ma_serverload_button" .. i]
        if button:GetText() == caption then
            commands, printed, dialog = {}, {}, nil
            button:Click()
            return
        end
    end
    error("no button " .. caption)
end

-- ----------------------------------------------------------------------------
section("Opening")
-- ----------------------------------------------------------------------------

sent()
AzerothAdmin:OpenServerLoad()
noNewErrors("the window opens")
local window = ma_serverload_window
local messages = sent()
ok(#messages == 1 and messages[1].opcode == OP.CMSG_GM_WATCH and messages[1].data.i == 5, "it subscribes")
ok(window.headLine:GetText() == "Waiting for the server...", "and waits: " .. tostring(window.headLine:GetText()))
SIM.Run(11, 0.1)
ok(window.headLine:GetText() == "The server does not answer.", "no answer: " .. tostring(window.headLine:GetText()))
ok(#sent() == 2, "asked again every five seconds")

push()
noNewErrors("the first record")
local head = plain(window.headLine:GetText())
ok(head == "World update 26 ms (95%: 61 ms)    Players 3    Bots 2400    Slowest: Kalimdor 2, 22.4 ms",
    "the head line: " .. head)
ok(window.headLine:GetText():find("|cffffd20061 ms", 1, true) and window.headLine:GetText():find("|cffffffff26 ms", 1, true),
    "yellow from the limit on")
ok(window.layerLine:GetText() == "Layers: open and close by themselves", window.layerLine:GetText())
ok(rowText(1) == "Kalimdor 1 | 2 | 1200 | 18.1 | 38.2 | 12.5 | open", "first layer: " .. tostring(rowText(1)))
ok(rowText(3) == "Kalimdor 3 | 0 | 40 | 1.2 | 38.2 | 3.0 | closing", "a closing layer: " .. tostring(rowText(3)))
ok(rowText(4) == "Northrend | 0 | 60 | 4.0 | 38.2 | 5.0 | ", "a map without layers: " .. tostring(rowText(4)))
ok(rowText(5) == nil, "nothing after it")
ok(ma_serverload_row2.cells[4]:GetText():find("^|cffffd200") and ma_serverload_row2.cells[6]:GetText():find("^|cffffd200"),
    "a slow layer and many used guids are yellow")

SIM.Run(125, 0.25)
ok(plain(window.layerLine:GetText()):find("^The last numbers are 12%d seconds old%.$"), "old numbers are named so: "
    .. window.layerLine:GetText())
local renewals = #sent()
ok(renewals == 2 or renewals == 3, "the subscription is renewed every minute: " .. renewals)

-- ----------------------------------------------------------------------------
section("Charts")
-- ----------------------------------------------------------------------------

for _ = 1, 130 do
    SIM.now = SIM.now + 4.7
    push()
end
noNewErrors("ten minutes of records")
ok(#ServerLoad.samples == 120, "120 samples are kept: " .. #ServerLoad.samples)

local series = ServerLoad:GetSeries("tick")
ok(#series == 2 and series[1].name == "Kalimdor" and series[2].name == "Northrend", "one line per map")
ok(#series[1].points <= 61 and math.abs(series[1].points[1][1] + 595) < 5, "60 points over ten minutes: "
    .. #series[1].points .. " from " .. series[1].points[1][1])
ok(series[1].points[5][2] == 22.4, "the slowest layer counts for the map")
ok(ServerLoad:GetSeries("players")[1].points[5][2] == 2343, "players and bots of all layers")
local changes = ServerLoad:GetSeries("changes")
ok(#changes == 2 and changes[1].name == "group" and changes[1].points[5][2] == 24 and changes[2].points[5][2] == 120,
    "changes per minute by reason")
ok(ServerLoad:GetSeries("cost")[1].points[5][2] == 2.5, "ms per second for changes")

local top, step = AzerothAdmin.Charts:GetAxis(22.4, 4)
ok(step == 10 and top > 22.4, "a readable axis: " .. top .. " in steps of " .. step)
local graph = ma_serverload_graph_tick
ok(#graph.Data == 3 and #graph.Data[1].Points == 2, "the limit and both maps are drawn")
ok(plain(window.rows[1].cells[1]:GetText()) == "Kalimdor 1", "the list stays")

-- Two lines for three maps: Hyjal gets slower than Kalimdor and takes its place, Northrend keeps its colour.
local function shownMaps(hyjalTick)
    local data = record()
    data.maps[2].l[1][3] = 30
    data.maps[3] = { m = 750, n = "Hyjal", x = 1, o = 1, c = {}, l = { { 0, 60, hyjalTick, 38, 5, true } } }
    for _ = 1, 13 do
        SIM.now = SIM.now + 4.7
        push(data)
    end
    local texts = {}
    for i, line in ipairs(ServerLoad:GetMapSeries("tick", 2)) do
        texts[i] = line.name .. " " .. line.slot
    end
    return table.concat(texts, ", ")
end
local before, after = shownMaps(3), shownMaps(50)
ok(before == "Kalimdor 1, Northrend 2" and after == "Northrend 2, Hyjal 1", "the slowest maps of the last minute, and a "
    .. "map keeps its colour: " .. before .. " / " .. after)
for _ = 1, 130 do
    SIM.now = SIM.now + 4.7
    push()
end

ma_serverload_row2:Click()
SIM.Run(0.3)
ok(ServerLoad.selected and ServerLoad.selected.map == 1 and ServerLoad.selected.layer == 2, "a click selects the layer")
ok(ma_serverload_row2.mark:IsShown() and not ma_serverload_row1.mark:IsShown(), "and marks it")
series = ServerLoad:GetSeries("tick")
ok(#series == 3 and series[3].name == "Layer 3" and series[2].points[5][2] == 22.4, "the charts show its layers")
ok(#graph.Data == 4, "drawn")
noNewErrors("the charts of one map")

-- ----------------------------------------------------------------------------
section("Buttons")
-- ----------------------------------------------------------------------------

click("Info")
ok(commands[1] == ".dca layer info 1", "info: " .. tostring(commands[1]))
click("Go to layer")
ok(commands[1] == ".dca layer go 2", "go: " .. tostring(commands[1]))
click("Open layer")
ok(#commands == 0 and dialog and dialog.text == "Open one more layer of Kalimdor?", "open asks first")
dialog.accept()
ok(commands[1] == ".dca layer open 1", "open: " .. tostring(commands[1]))
click("Close layer")
ok(#commands == 0 and dialog, "close asks first")
dialog.accept()
ok(commands[1] == ".dca layer close 1", "close: " .. tostring(commands[1]))

local target
UnitName = function(unit) return unit == "target" and target or nil end
UnitIsPlayer = function(unit) return unit == "target" and target and 1 or nil end
click("Move target")
ok(#commands == 0 and not dialog and printed[1] == "Target a player first.", "no target: " .. tostring(printed[1]))
target = "Thrall"
click("Move target")
ok(dialog and dialog.text == "Move Thrall to layer 2?", "move asks first")
dialog.accept()
ok(commands[1] == ".dca layer move Thrall 2", "move: " .. tostring(commands[1]))
click("Why")
ok(commands[1] == ".dca layer why", "why")
click("Automatic")
ok(commands[1] == ".dca layer auto", "automatic")

ma_serverload_row4:Click()
click("Go to layer")
ok(#commands == 0 and printed[1] == "Click a layer of the map you are on.", "not to another map: " .. tostring(printed[1]))
ma_serverload_row4:Click()
ok(ServerLoad.selected == nil, "a second click selects nothing")
click("Info")
ok(#commands == 0 and printed[1] == "Click a map in the list first.", "nothing selected: " .. tostring(printed[1]))

click("Check now")
ok(commands[1] == ".dca layer verify", "check")
SIM.FireEvent("CHAT_MSG_SYSTEM", "750#2: Thrall has a pet in another layer")
SIM.FireEvent("CHAT_MSG_SYSTEM", "verify: 1 faults")
SIM.Run(0.1)
ok(window.layerLine:GetText():find("Last check: |cffff50501 faults|r, 0 min ago", 1, true), "its result is in the head: "
    .. window.layerLine:GetText())
noNewErrors("the buttons")

-- ----------------------------------------------------------------------------
section("Warnings")
-- ----------------------------------------------------------------------------

SIM.Deliver("LAYR", OP.SMSG_GM_WARNINGS, { all = true, w = { { 600, "A" }, { 60, "B" } } })
SIM.Deliver("LAYR", OP.SMSG_GM_WARNINGS, { all = false, w = { { 0, "A" } } })
SIM.Run(0.1)
ok(#ServerLoad.warnings == 2 and ServerLoad.warnings[1].text == "B" and ServerLoad.warnings[2].text == "A",
    "a repeated warning moves to the end")
SIM.Deliver("LAYR", OP.SMSG_GM_WARNINGS, { all = true, w = { { 0, "C" } } })
ok(#ServerLoad.warnings == 1, "the whole list replaces the old one")
noNewErrors("the warnings")

-- ----------------------------------------------------------------------------
section("Refused, closed, opened again")
-- ----------------------------------------------------------------------------

sent()
window:Hide()
messages = sent()
ok(#messages == 1 and messages[1].opcode == OP.CMSG_GM_STOP, "closing ends the subscription")
SIM.Run(70, 0.25)
ok(#sent() == 0, "and nothing is asked any more")

AzerothAdmin:OpenServerLoad()
errorHandlers.LAYR(1, "Permission denied", OP.CMSG_GM_WATCH)
SIM.Run(20, 0.25)
ok(window.headLine:GetText() == "Only game masters may see the load of the server.", window.headLine:GetText())
ok(#sent() == 1, "a refusal is not asked again")
window:Hide()

AzerothAdmin:OpenServerLoad()
push(record({ e = false, a = false, maps = { { m = 0, n = "Eastern Kingdoms", x = 1, o = 1, c = {}, l = { { 1, 5, 3, 39, 1, true } } } } }))
ok(window.layerLine:GetText() == "Layers: off", "a server with layers off still shows its maps")
ok(#ServerLoad.samples == 1, "the charts start again after the pause")
noNewErrors("closed and opened")

-- The Server tab listens too: the subscription ends with the last one.
local heard = 0
local function listener() heard = heard + 1 end
sent()
ServerLoad:Start(listener)
ok(#sent() == 0, "a second listener does not subscribe again")
push()
ok(heard > 0, "and hears every record")
window:Hide()
ok(#sent() == 0, "the window closes, the subscription stays")
ServerLoad:Stop(listener)
messages = sent()
ok(#messages == 1 and messages[1].opcode == OP.CMSG_GM_STOP, "the last listener ends it")
noNewErrors("two listeners")

-- ----------------------------------------------------------------------------
section("GPS tool")
-- ----------------------------------------------------------------------------

AzerothAdmin:CreateGPSFrame()
noNewErrors("the tool opens")
local function line(text)
    if events.CHAT_MSG_SYSTEM then
        AzerothAdmin[events.CHAT_MSG_SYSTEM](AzerothAdmin, text)
    end
end
local function gps(map, x, layerLine)
    AzerothAdmin:GPS_OnClick()
    line("Map: " .. map .. " (Name) Zone: 1 (Name) Area: 1 (Name) Phase: 1")
    line("X: " .. x .. ".5 Y: 2.5 Z: 3.5 Orientation: 1.0")
    if layerLine then
        line(layerLine)
    end
end
gps(1, 10, "Layer 2 of 3")
ok(ma_gps_layer:GetText() == "Layer 2 of 3", "the tool shows the layer")
gps(571, 20)
ok((ma_gps_layer:GetText() or "") == "", "and none on a map without")
line("[World][Horde] Layer 9 of 9")
gps(1, 30, "Layer 1 of 3")
printed = {}
AzerothAdmin:GPS_OnFinish()
ok(#printed == 4 and printed[2]:find("X: 10.5", 1, true) and printed[2]:find(", Layer: 2", 1, true),
    "the first point with its layer: " .. tostring(printed[2]))
ok(printed[3] and printed[3]:find("X: 20.5", 1, true) and not printed[3]:find("Layer", 1, true), "the second without")
ok(printed[4] and printed[4]:find(", Layer: 1", 1, true), "every click saves a point, not only the first")
noNewErrors("the GPS tool")

T.Finish()
