--[[
    The layer of a continent on the client: DC-AddonProtocol/DCLayers.lua, the notice of DC-QOS and the number in
    DC-InfoBar, on the strict 3.3.5a client. The server module (dc_addon_layers.cpp) is played by the test.

    Run from this directory:  lua test_layers.lua        (-v prints every check)
    ONLY_ADDON = "DC-QOS" or "DC-InfoBar" loads one of the two (test_layers_qos.lua, test_layers_infobar.lua).
]]

dofile("talents_sim.lua")
dofile("talents_client.lua")
local T = dofile("talents_testlib.lua")
local ok, section, noNewErrors = T.ok, T.section, T.noNewErrors

local hasQos = ONLY_ADDON ~= "DC-InfoBar"
local hasBar = ONLY_ADDON ~= "DC-QOS"
local ROOT = SIM.ADDONS_DIR

local loggedIn
function IsLoggedIn()
    return loggedIn
end

-- DC-InfoBar's keystone plugin looks through the bags.
GetContainerItemID = GetContainerItemID or function() end

local isConnected = true
local errorHandlers = {}
function DCAddonProtocol:IsConnected()
    return isConnected
end
function DCAddonProtocol:RegisterErrorHandler(module, handler)
    errorHandlers[module] = handler
end

for _, file in ipairs({ "DCCompat.lua", "DCOpcodes.lua", "DCLayers.lua" }) do
    SIM.LoadFile(ROOT .. "DC-AddonProtocol/" .. file, "DC-AddonProtocol", {})
end
if hasBar then
    SIM.LoadAddon("DC-InfoBar")
end
if hasQos then
    for _, file in ipairs({ "Core", "Protocol", "UI/SharedShell", "UI/SettingsPanel", "Modules/Layers" }) do
        SIM.LoadFile(ROOT .. "DC-QOS/" .. file .. ".lua", "DC-QOS", {})
    end
end
noNewErrors("the addons load")

local OP = DCAddonProtocol.Opcode.Layers
local Feed = DCAddonProtocol.Layers

-- The LAYR messages the client sent since the last call
local function sent()
    local out = {}
    for _, message in ipairs(DCAddonProtocol.sent) do
        if message.module == "LAYR" then
            out[#out + 1] = message
        end
    end
    DCAddonProtocol.sent = {}
    return out
end

local function state(layer, open, more)
    local data = { m = 1, n = "Kalimdor", l = layer, o = open, x = 4 }
    for key, value in pairs(more or {}) do
        data[key] = value
    end
    SIM.Deliver("LAYR", OP.SMSG_STATE, data)
    SIM.Run(0.3)
end

local function change(to, reason, blocker, seconds, mayGoNow)
    return { to = to, r = reason, b = blocker, t = seconds * 1000, g = mayGoNow }
end

local function notice()
    local toast = DCQOSLayerNotice
    return toast and toast:IsVisible() and (toast.body:IsShown() and toast.body.label:GetText() or "folded") or nil
end

local function bar()
    local button = DCInfoBar.plugins["DCInfoBar_Layer"].button
    if not button:IsShown() then
        return nil
    end
    return (button.text:GetText():gsub("|c%x%x%x%x%x%x%x%x", ""):gsub("|r", ""))
end

local function chatHas(text)
    for _, line in ipairs(SIM.chat) do
        if tostring(type(line) == "table" and line.text or line):find(text, 1, true) then
            return true
        end
    end
    return false
end

-- ----------------------------------------------------------------------------
section("Log-in")
-- ----------------------------------------------------------------------------

isConnected = false
for _, name in ipairs({ "DC-InfoBar", "DC-QOS" }) do
    SIM.FireEvent("ADDON_LOADED", name)
end
SIM.FireEvent("VARIABLES_LOADED")
loggedIn = 1
SIM.FireEvent("PLAYER_LOGIN")
SIM.FireEvent("PLAYER_ENTERING_WORLD")
SIM.Run(4)
noNewErrors("the log-in events")
ok(#sent() == 0, "nothing is asked before the handshake")
isConnected = true
SIM.Run(6)
local messages = sent()
ok(#messages == 1 and messages[1].opcode == OP.CMSG_WATCH, "then the client asks for its layer")
ok(messages[1] and messages[1].data.n == (hasQos and true or nil), "and says whether it shows the notices")

state(1, 1, { x = 1 })
SIM.Run(20)
ok(#sent() == 0, "no more questions after the answer")
if hasQos then
    ok(notice() == nil, "no notice on a map without layers")
end
if hasBar then
    ok(bar() == nil, "no number on a map without layers")
    state(1, 1)
    SIM.Run(1)
    ok(bar() == nil, "no number while only one layer is open")
    DCInfoBar:SetPluginSetting("DCInfoBar_Layer", "alwaysShow", true)
    SIM.Run(1.5)
    ok(bar() == "Layer 1/1", "with the option it shows: " .. tostring(bar()))
    DCInfoBar:SetPluginSetting("DCInfoBar_Layer", "alwaysShow", false)
    state(2, 3)
    ok(bar() == "Layer 2/3", "layer 2 of 3: " .. tostring(bar()))
    DCInfoBar:ShowPluginTooltip(DCInfoBar.plugins["DCInfoBar_Layer"])
    local text = SIM.TooltipText(GameTooltip)
    text = type(text) == "table" and table.concat(text, "\n") or text
    ok(text:find("Kalimdor", 1, true) and text:find("your group is always brought together", 1, true),
        "the tooltip names the map and explains layers")
    GameTooltip:Hide()
end
noNewErrors("the first states")

-- ----------------------------------------------------------------------------
section("To the group, with a click")
-- ----------------------------------------------------------------------------

state(2, 3, change(1, "group", "notice", 3, true))
ok(math.abs(Feed:GetTimeLeft() - 2.7) < 0.1, "the countdown runs on the client")
if hasQos then
    ok(notice() == "You change to layer 1 in 3 sec\nYour group is there. Click to go now.", "the notice: "
        .. tostring(notice()))
end
if hasBar then
    ok(bar() == "Layer 2/3 > 1 in 3 sec", "the info bar: " .. tostring(bar()))
end

local function click()
    if hasQos then
        DCQOSLayerNotice.body:Click()
    else
        DCInfoBar.plugins["DCInfoBar_Layer"]:OnClick("LeftButton")
    end
end

SIM.client.player.inCombat = true
click()
ok(#sent() == 0, "a click in combat sends nothing")
if hasQos then
    local text = SIM.TooltipText(GameTooltip)
    text = type(text) == "table" and table.concat(text, "\n") or text
    ok(text:find("You cannot change the layer in combat.", 1, true), "and the tooltip says why")
else
    ok(chatHas("You cannot change the layer in combat."), "and the chat says why")
end
SIM.client.player.inCombat = nil
click()
click()
messages = sent()
ok(#messages == 1 and messages[1].opcode == OP.CMSG_GO_NOW, "a double click asks once")
GameTooltip:Hide()

state(2, 3, change(1, "group", "fight", 0, false))
if hasQos then
    ok(notice() == "You change to layer 1 after the fight\nYour group is there.", "it waits for a fight: "
        .. tostring(notice()))
end
if hasBar then
    ok(bar() == "Layer 2/3 > 1", "no time while it waits: " .. tostring(bar()))
end
click()
ok(#sent() == 0, "nothing to click then")
GameTooltip:Hide()

state(1, 3, { e = "done", why = "group" })
if hasQos then
    ok(notice() == "You are on layer 1 now", "the result: " .. tostring(notice()))
    SIM.Run(3)
    ok(notice() == nil, "gone after three seconds")
end
if hasBar then
    ok(bar() == "Layer 1/3", "the new layer: " .. tostring(bar()))
end

SIM.Deliver("LAYR", OP.SMSG_GO_RESULT, { ok = false, b = "fight" })
ok(#SIM.uiErrors > 0, "a refusal of the server is told")
noNewErrors("a change with a click")

-- ----------------------------------------------------------------------------
section("A layer that closes")
-- ----------------------------------------------------------------------------

local closing = change(1, "closing", "notice", 1800, true)
closing.c = true
state(3, 2, closing)
if hasBar then
    ok(bar() == "Layer 3 (closing) > 1 in 30 min", "the info bar: " .. tostring(bar()))
end
if hasQos then
    ok(notice() == "You change to layer 1 in 30 min\nYour layer is closing. Click to go now.", "half an hour before: "
        .. tostring(notice()))
    SIM.Run(16, 0.25)
    ok(notice() == "Layer 1 in 30 min", "the reminder is short: " .. tostring(notice()))
    DCQOSLayerNotice.fold:Click()
    ok(notice() == "folded" and DCQOSLayerNotice:GetHeight() == 16, "folded away")
    SIM.Run(60, 0.25)
    state(3, 2, change(1, "closing", "notice", 1723, true))
    ok(notice() == "folded", "a message about the same change does not unfold it")
    DCQOSLayerNotice.fold:Click()
    ok(notice() == "Layer 1 in 29 min", "and back: " .. tostring(notice()))
    GameTooltip:Hide()
end
state(3, 3, { e = "off", why = "closing" })
if hasQos then
    ok(notice() == "You stay on layer 3", "not needed any more: " .. tostring(notice()))
    SIM.Run(3.5)
    ok(notice() == nil, "gone")
end
noNewErrors("a layer that closes")

-- ----------------------------------------------------------------------------
section("Settings")
-- ----------------------------------------------------------------------------

sent()
if hasQos then
    DCQOS:SetSetting("layers.groupNotices", "chat")
    state(3, 3, change(2, "follow", "notice", 3, true))
    ok(notice() == nil and chatHas("You change to layer 2 in 3 sec. The player you go to is there."),
        "to a group or player: one line in the chat")
    state(2, 3, { e = "done", why = "follow" })
    ok(notice() == nil and chatHas("You are on layer 2 now."), "and one after it")

    DCQOS:SetSetting("layers.groupNotices", "off")
    SIM.chat = {}
    state(2, 3, change(1, "group", "notice", 3, true))
    state(1, 3, { e = "done", why = "group" })
    ok(notice() == nil and not chatHas("layer"), "or nothing at all")
    state(2, 3, change(1, "place", "notice", 5, false))
    ok(notice() == "You change to layer 1 in 5 sec\nThe event here is on that layer only.",
        "an event always has a notice: " .. tostring(notice()))
    state(2, 3)

    DCQOS:SetSetting("layers.enabled", false)
    messages = sent()
    ok(#messages == 1 and messages[1].data.n == false, "switched off: the server writes chat lines again")
    DCQOS:SetSetting("layers.enabled", true)
    ok(#sent() == 1, "and on again")
    SIM.Run(125, 0.25)
    messages = sent()
    ok(#messages == 1 and messages[1].data.n == true, "it is said again every two minutes")

    local parent = CreateFrame("Frame", nil, UIParent)
    parent:SetWidth(600)
    parent:SetHeight(400)
    ok(type(DCQOS:GetModule("Layers").CreateSettings(parent)) == "number", "the settings page is built")
else
    SIM.Run(125, 0.25)
    ok(#sent() == 0, "without notices nothing has to be renewed")
    local plugin = DCInfoBar.plugins["DCInfoBar_Layer"]
    ok(plugin:OnCreateOptions(CreateFrame("Frame", nil, UIParent), -10) == -40, "the option is built")
end
noNewErrors("settings")

-- ----------------------------------------------------------------------------
section("A server without layers")
-- ----------------------------------------------------------------------------

Feed.state = nil
SIM.FireEvent("PLAYER_ENTERING_WORLD")
SIM.Run(3)
ok(#sent() == 1, "asked again after a loading screen while the layer is unknown")
errorHandlers.LAYR(2, "Module is disabled on server", OP.CMSG_WATCH)
SIM.Run(30, 0.25)
SIM.FireEvent("PLAYER_ENTERING_WORLD")
SIM.Run(10, 0.25)
ok(#sent() == 0, "a server that does not know the module is left alone")
noNewErrors("a server without layers")

T.Finish()
