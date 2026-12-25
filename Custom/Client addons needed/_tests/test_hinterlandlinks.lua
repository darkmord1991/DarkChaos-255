-- The doors to the Hinterland panel of DC-MythicPlus in the other addons: the DC-Welcome
-- dashboard card (EndgameDirector.lua), its Addons tab entry (AddonsPanel.lua) and the
-- DC-InfoBar launcher (Plugins/Misc/Launchers.lua) - with DC-MythicPlus and without it.
dofile("wowsim.lua")
local ROOT = os.getenv("DC_ADDON_ROOT") or [[K:\Dark-Chaos\DarkChaos-255-Master\Custom\Client addons needed\]]
local pass, fail = 0, 0
local function ok(c, m) if c then pass=pass+1; print("  PASS "..m) else fail=fail+1; print("  FAIL "..m) end end
local function has(text, needle) return type(text) == "string" and text:find(needle, 1, true) ~= nil end

_G.UIParent = CreateFrame("Frame")
_G.DEFAULT_CHAT_FRAME = { AddMessage = function() end }
_G.GetRealZoneText = function() return "Hinterland Battleground" end
_G.IsInInstance = function() return false, "none" end
_G.time = _G.time or os.time
_G.SlashCmdList = {}
local later = {}
_G.C_Timer = { After = function(_, fn) later[#later + 1] = fn end }
local loaded = {}
_G.IsAddOnLoaded = function(name) return loaded[name] end

-- ---------------------------------------------------------------------------
-- DC-Welcome
-- ---------------------------------------------------------------------------
local printed, boards = {}, nil
_G.DCWelcome = {
    ADDON_PATH = "", L = {},
    Print = function(msg) printed[#printed + 1] = msg end,
    HideWelcome = function() end,
    OpenLeaderboards = function(_, category) boards = category; return true end,
}
dofile(ROOT .. [[DC-Welcome\EndgameDirector.lua]])
dofile(ROOT .. [[DC-Welcome\AddonsPanel.lua]])

local scroll = CreateFrame("Frame")
DCWelcome:PopulateEndgameDirectorPanel(scroll)
local card = DCWelcome.EndgameDirector.cards.hlbg
local function body() return card.body:GetText() end

local entry
for _, addon in ipairs(DCWelcome.RegisteredAddons) do
    if addon.id == "dc-hinterlandbg" then entry = addon end
end

print("== without DC-MythicPlus ==")
ok(has(body(), "DC-MythicPlus is not loaded"), "the card says what is missing")
ok(entry and not entry.isLoaded(), "the Addons tab shows the entry as not loaded")
entry.openFunc()
ok(has(printed[#printed], "DC-MythicPlus"), "its button says so too")

print("== with DC-MythicPlus ==")
local handlers, sent = {}, 0
_G.DCAddonProtocol = {
    RegisterHandler = function(_, module, opcode, fn) if module == "HLBG" then handlers[opcode] = fn end end,
    Send = function(_, module) if module == "HLBG" then sent = sent + 1 end end,
}
dofile(ROOT .. [[DC-MythicPlus\HinterlandBG.lua]])
local slash = {}
SlashCmdList.DCHINTERLAND = function(msg) slash[#slash + 1] = msg end
_G.SLASH_DCHINTERLAND1 = "/hlbg"

DCWelcome:RefreshEndgameDirector(true)
ok(sent == 1 and has(body(), "Press Refresh"), "a refresh asks the server for the queue")
handlers[0x10]("0", "571", "0")
handlers[0x13]("0", "0", "0", "5", "2", "3", "2", "4")
for _, fn in ipairs(later) do fn() end
ok(has(body(), "Not in the queue") and has(body(), "|cff00ff005|r (Alliance 2, Horde 3)"), "and draws the answer")
ok(not has(body(), "0/5"), "no made-up queue position")

handlers[0x13]("1", "0", "0", "5", "2", "3", "2", "4")
DCWelcome:RefreshEndgameDirector(false)
ok(has(body(), "Waiting for players") and has(body(), "Wait: Not known yet"),
    "an unknown wait is called unknown  <-- used to read Instant")
handlers[0x13]("1", "0", "120", "5", "2", "3", "2", "4")
DCWelcome:RefreshEndgameDirector(false)
ok(has(body(), "Wait: 2m"), "a known wait is shown")

handlers[0x10]("3", "1411", "600")
handlers[0x11]("450", "380", "0", "0", "12", "11", "7", "5", "30", "28")
handlers[0x17]("4", "0", "0", "1")
DCWelcome:RefreshEndgameDirector(false)
ok(has(body(), "Battle in progress") and has(body(), "Alliance 450 | Horde 380"), "the running match")
ok(has(body(), "Time left: 10m"), "with its time left  <-- was always 0")
ok(has(body(), "Affix: Storm"), "and its affix")

card.primaryButton._scripts.OnClick(card.primaryButton)
ok(#slash == 1 and slash[1] == "", "the card's button opens the panel")
card.secondaryButton._scripts.OnClick(card.secondaryButton)
ok(boards == "hlbg", "Boards opens the Hinterland leaderboards")
ok(entry.isLoaded(), "the Addons tab shows the entry as loaded")
entry.openFunc()
entry.settingsFunc()
ok(slash[2] == "" and slash[3] == "settings", "its two buttons open the panel and the settings")

-- ---------------------------------------------------------------------------
-- DC-InfoBar
-- ---------------------------------------------------------------------------
print("== info bar launcher ==")
local plugin
_G.DCInfoBar = { RegisterPlugin = function(_, p) plugin = p end, plugins = {}, L = {} }
dofile(ROOT .. [[DC-InfoBar\Plugins\Misc\Launchers.lua]])
-- The list builders are local to the file: reach them through the functions that use them.
local function upvalue(fn, name, seen)
    seen = seen or {}
    if seen[fn] then return nil end
    seen[fn] = true
    for i = 1, 60 do
        local key, value = debug.getupvalue(fn, i)
        if not key then return nil end
        if key == name then return value end
        if type(value) == "function" then
            local found = upvalue(value, name, seen)
            if found then return found end
        end
    end
end
local function find(builder)
    local list
    for _, fn in pairs(plugin) do
        if type(fn) == "function" then list = list or upvalue(fn, builder) end
    end
    for _, item in ipairs(list and list() or {}) do
        if item.key == "hinterlandbg" then return item end
    end
end
ok(find("BuildLauncherList") == nil, "no launcher without DC-MythicPlus")
loaded["DC-MythicPlus"] = true
local open, settings = find("BuildLauncherList"), find("BuildSettingsList")
ok(open and settings, "a launcher and a settings entry with it")
open.onClick()
settings.onClick()
ok(slash[4] == "" and slash[5] == "settings", "they open the panel and the settings")

print(string.format("RESULT: %d passed, %d failed", pass, fail))
os.exit(fail == 0 and 0 or 1)
