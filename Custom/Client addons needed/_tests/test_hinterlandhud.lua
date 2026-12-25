-- Hinterland battleground: server messages -> state -> match HUD and options page
-- (DC-MythicPlus/HinterlandBG.lua, UI/HinterlandHUD.lua) and the spectator's
-- snapshots (UI/LiveRunsTab.lua).
--
-- The messages are the ones dc_addon_hlbg.cpp sends: every field arrives as text.
dofile("wowsim.lua")
local ROOT = os.getenv("DC_ADDON_ROOT") or [[K:\Dark-Chaos\DarkChaos-255-Master\Custom\Client addons needed\]]
local pass, fail = 0, 0
local function ok(c, m) if c then pass=pass+1; print("  PASS "..m) else fail=fail+1; print("  FAIL "..m) end end
local function has(text, needle) return type(text) == "string" and text:find(needle, 1, true) ~= nil end

-- ---------------------------------------------------------------------------
-- Simulator extensions
-- ---------------------------------------------------------------------------
_G.unpack = _G.unpack or table.unpack   -- 3.3.5 client global; Lua 5.4 moved it
local Methods = getmetatable(CreateFrame("Frame")).__index
local registered = {}
function Methods:RegisterEvent(event) registered[event] = true end
function Methods:SetScale(s) self._scale = s end
function Methods:SetPoint(...) self._point = { ... } end
function Methods:GetPoint() return unpack(self._point) end
function Methods:SetValue(v)
    self._value = v
    if self._scripts.OnValueChanged then self._scripts.OnValueChanged(self, v) end
end
function Methods:Show()
    local was = self._shown
    self._shown = true
    if not was and self._scripts.OnShow then self._scripts.OnShow(self) end
end

local NAMED_PARTS = {
    OptionsSliderTemplate = { "Text", "Low", "High" },
    InterfaceOptionsCheckButtonTemplate = { "Text" },
}
local simCreateFrame = CreateFrame
_G.CreateFrame = function(ftype, name, parent, tmpl)
    local f = simCreateFrame(ftype, name, parent, tmpl)
    if name then
        _G[name] = f
        for _, part in ipairs(NAMED_PARTS[tmpl] or {}) do
            _G[name .. part] = f:CreateFontString()
        end
    end
    return f
end

local chat = {}
_G.DEFAULT_CHAT_FRAME = { AddMessage = function(_, m) chat[#chat + 1] = m end }
_G.UIParent = CreateFrame("Frame")
_G.C_Timer = { After = function() end }
_G.SlashCmdList = {}
local tooltip = {}
_G.GameTooltip = CreateFrame("GameTooltip")
_G.GameTooltip.SetOwner = function() tooltip = {} end
_G.GameTooltip.AddLine = function(_, text) tooltip[#tooltip + 1] = text end
local zone, instanceType = "Hinterland Battleground", "none"
_G.GetRealZoneText = function() return zone end
_G.IsInInstance = function() return instanceType ~= "none", instanceType end

local menu, choices = nil, {}
_G.UIDropDownMenu_SetWidth = function() end
_G.UIDropDownMenu_Initialize = function(_, fn) menu = fn end
_G.UIDropDownMenu_CreateInfo = function() return {} end
_G.UIDropDownMenu_AddButton = function(info) choices[#choices + 1] = info end
_G.UIDropDownMenu_SetText = function(frame, text) frame._ddtext = text end
local categories, openedCategory = {}, nil
_G.InterfaceOptions_AddCategory = function(panel) categories[#categories + 1] = panel end
_G.InterfaceOptionsFrame_OpenToCategory = function(panel) openedCategory = panel end

-- The old addon is still in the AddOns folder and draws its own HUD.
local disabled
_G.IsAddOnLoaded = function(name) return name == "DC-HinterlandBG" end
_G.DisableAddOn = function(name) disabled = name end
_G.HLBG = { ShouldShowHUD = function() return true end }
_G.HLBG_ModernHUD = CreateFrame("Frame")
_G.HLBG_ModernHUD:Show()
_G.DCHLBGDB = { hudEnabled = true, hudScale = 1.3, hudPosition = "BOTTOM" }

-- The stock PvP window and its battleground list.
local bgs = { { "Random Battleground", true }, { "Hinterland BG", true } }
_G.GetNumBattlegroundTypes = function() return #bgs end
_G.GetBattlegroundInfo = function(i) if bgs[i] then return bgs[i][1], bgs[i][2] end end
_G.PVPBattlegroundFrame = { selectedBG = 1 }
local requestedBG, joined
_G.RequestBattlegroundInstanceInfo = function(i) requestedBG = i end
_G.JoinBattlefield = function(instance, group) joined = { instance = instance, group = group } end
_G.PVPBattlegroundFrameInfoScrollFrameChildFrameDescription = CreateFrame("Frame"):CreateFontString()
_G.PVPBattleground_UpdateInfo = function() end
_G.hooksecurefunc = function(name, fn)
    local original = _G[name]
    _G[name] = function(...) original(...); fn(...) end
end

local handlers, sent = {}, {}
_G.DCAddonProtocol = {
    RegisterHandler = function(_, module, opcode, fn) if module == "HLBG" then handlers[opcode] = fn end end,
    Send = function(_, module, opcode) sent[#sent + 1] = module .. string.format("%02X", opcode) end,
}
local panelUpdates, toggled = 0, 0
_G.DCMythicPlusHUD = { GroupFinder = {
    Print = function() end,
    UpdateHinterlandPanel = function() panelUpdates = panelUpdates + 1 end,
    ToggleHinterland = function() toggled = toggled + 1 end,
} }

local eventFrame
do
    local create = CreateFrame
    _G.CreateFrame = function(...) eventFrame = create(...); return eventFrame end
    dofile(ROOT .. [[DC-MythicPlus\HinterlandBG.lua]])
    _G.CreateFrame = create
end
dofile(ROOT .. [[DC-MythicPlus\UI\LiveRunsTab.lua]])
dofile(ROOT .. [[DC-MythicPlus\UI\HinterlandHUD.lua]])
local GF, HL = _G.DCMythicPlusHUD.GroupFinder, _G.DCMythicPlusHUD.Hinterland

local function fire(event) eventFrame._scripts.OnEvent(eventFrame, event) end
local function status(code, map, left) handlers[0x10](tostring(code), tostring(map), tostring(left or 0)) end
local function hudShown() return _G.DCHinterlandHUD ~= nil and _G.DCHinterlandHUD:IsShown() end

print("== the old addon is retired ==")
-- Saved variables replace the global after the files have run.
_G.DCMythicPlusHUDDB = {}
chat = {}
fire("PLAYER_LOGIN")
ok(disabled == "DC-HinterlandBG", "a leftover DC-HinterlandBG is switched off")
ok(_G.HLBG.ShouldShowHUD() == false and not _G.HLBG_ModernHUD:IsShown(), "its HUD stays hidden for this session")
local db = _G.DCMythicPlusHUDDB.hinterland
ok(db and db.scale == 1.3 and db.position == "BOTTOM" and db.enabled == true, "its HUD settings are taken over")
ok(#chat == 1 and has(chat[1], "delete its folder"), "one line of chat explains it")
_G.DCHLBGDB.hudScale = 2
fire("PLAYER_LOGIN")
ok(db.scale == 1.3, "the takeover happens once")

print("== match messages ==")
chat = {}
ok(not hudShown(), "no HUD outside a match")
fire("PLAYER_LEAVING_WORLD")
status(2, 1411, 120)
ok(not hudShown(), "no HUD behind the loading screen")
fire("PLAYER_ENTERING_WORLD")
ok(hudShown(), "the HUD appears on arrival")
local hud = _G.DCHinterlandHUD
ok(hud._scale == 1.3 and hud._point[1] == "BOTTOM", "scale and position come from the settings")
ok(hud.phase:GetText() == "WARMUP" and hud.clock:GetText() == "Time: 2:00", "warmup with its countdown")
ok(hud.affix:GetText() == "", "the affix line stays empty until the server named the affixes")
handlers[0x17]("4", "6", "0", "1")
ok(hud.affix:GetText() == "Affix: Storm, Fog", "both affixes are named")
handlers[0x17]("4", "6", "0", "1")
ok(#chat == 1 and has(chat[1], "Storm, Fog"), "affixes sent again are announced once")
hud.affixHover._scripts.OnEnter(hud.affixHover)
ok(#tooltip == 4 and has(tooltip[2], "Damage taken") and has(tooltip[4], "8 yards"),
    "the tooltip explains every active affix")

status(3, 1411, 900)
handlers[0x11]("450", "380", "0", "0", "12", "11", "7", "5", "30", "28")
ok(hud.phase:GetText() == "BATTLE", "phase follows the status")
ok(hud.alliance.resources:GetText() == "Alliance: 450" and hud.horde.resources:GetText() == "Horde: 380", "resources")
ok(hud.alliance.players:GetText() == "Players: 12" and hud.alliance.kills:GetText() == "Kills P/N: 7/30"
    and hud.horde.players:GetText() == "Players: 11" and hud.horde.kills:GetText() == "Kills P/N: 5/28",
    "players and kills are on the right side each")
advance(10)
ok(hud.clock:GetText() == "Time: 14:50", "the clock runs between messages")
status(3, 1411, 891)
ok(math.abs(HL:GetTimeLeft() - 890) < 0.01, "a message a second behind does not turn the clock back")
status(3, 1411, 700)
ok(math.abs(HL:GetTimeLeft() - 700) < 0.01, "a real change of the end time is taken over")

print("== queue while in the match ==")
handlers[0x13]("1", "0", "0", "0", "0", "0", "2", "1")
ok(not HL:IsInQueue(), "the slot the server keeps during a match is no queue")
ok(HL:GetStateText() == "Battle in progress", "state text names the battle")

print("== end and departure ==")
chat = {}
status(4, 1411, 0)
handlers[0x18]("0", "120", "0", "0", "3")
ok(has(chat[1], "Defeat") and has(chat[1], "Tokens: 3"), "a lost match reads Defeat")
handlers[0x11]("400", "400", "0", "0", "12", "11", "7", "5", "30", "28")
handlers[0x18]("0", "120", "0", "0", "0")
ok(has(chat[2], "Draw") and not has(chat[2], "Tokens"), "equal resources without honor read Draw")
handlers[0x18]("1", "300", "50", "0", "5")
ok(has(chat[3], "Victory") and has(chat[3], "Honor: 50"), "a won match reads Victory")
status(0, 0, 0)
ok(not hudShown(), "STATUS_NONE takes the HUD away")

chat = {}
handlers[0x17]("0", "0", "0", "1")
ok(#chat == 0, "clearing the affixes on departure prints nothing")
status(3, 1411, 600)
ok(hudShown(), "HUD is up again")
advance(10)
zone = "Stormwind City"
advance(1)
ok(not hudShown(), "the HUD goes by itself when the zone was left without a message")
zone = "Hinterland Battleground"

print("== queue ==")
status(0, 571, 0)
handlers[0x13]("1", "0", "95", "7", "3", "4", "2", "4")
ok(HL:IsInQueue() and HL:GetStateText() == "Waiting for players", "queued and waiting")
ok(HL.queue.total == 7 and HL.queue.alliance == 3 and HL.queue.horde == 4 and HL.queue.waitSeconds == 95,
    "queue numbers")
handlers[0x13]("1", "0", "95", "7", "3", "4", "2", "0")
ok(HL:GetStateText() == "Your battle is ready to enter", "an invitation is named")
handlers[0x13]("0", "0", "0", "6", "3", "3", "2", "4")
ok(not HL:IsInQueue() and HL:GetStateText() == "Not in the queue", "left the queue")
ok(panelUpdates > 0, "the Group Finder panel is told about changes")

ok(HL:JoinQueue(false) and requestedBG == 2 and joined and joined.instance == 0 and joined.group == false
    and _G.PVPBattlegroundFrame.selectedBG == 2, "joining goes through the client's battleground list")
bgs[2][2] = false
sent = {}
ok(HL:JoinQueue(false) and sent[1] == "HLBG04", "the server's quick queue is the fallback")
HL:LeaveQueue()
ok(sent[2] == "HLBG05", "leaving asks the server")

print("== PvP window ==")
local description = _G.PVPBattlegroundFrameInfoScrollFrameChildFrameDescription
description:SetText("")
PVPBattleground_UpdateInfo(1)
ok(description:GetText() == "", "another battleground keeps its text")
PVPBattleground_UpdateInfo(2)
ok(description:GetText() == HL.RULES_TEXT, "the Hinterland entry gets a description")

print("== after /reload in a match ==")
status(0, 0, 0)
sent, instanceType = {}, "pvp"
fire("PLAYER_ENTERING_WORLD")
ok(sent[1] == "HLBG01" and sent[2] == "HLBG02", "status and resources are requested at once")
sent, instanceType = {}, "party"
fire("PLAYER_ENTERING_WORLD")
ok(#sent == 0, "a dungeon asks for nothing")
instanceType = "none"

print("== watching a match ==")
zone = "Dalaran"
GF:BeginSpectateSession({ system = "hlbg", id = 18 })
ok(not hudShown(), "nothing to show before the first snapshot")
GF:UpdateSpectatorHUD({ system = "hlbg", status = 3, mapId = 1411, timeRemaining = 600, A = 300, H = 200,
    APC = 10, HPC = 9, aPlayerKills = 1, hPlayerKills = 2, aNpcKills = 3, hNpcKills = 4, affix = 8, affix2 = 0 })
ok(hudShown() and hud.phase:GetText() == "BATTLE", "the snapshot brings the HUD and its phase  <-- used to read IDLE")
ok(hud.alliance.resources:GetText() == "Alliance: 300" and hud.affix:GetText() == "Affix: Skirmish",
    "resources and affix of the watched match")
ok(not HL:IsInMatch(), "a spectator is not in the match")
status(0, 571, 0)
handlers[0x11]("0", "0", "0", "0", "0", "0", "0", "0", "0", "0")
ok(hudShown() and hud.alliance.resources:GetText() == "Alliance: 300",
    "the server's 'not in a match' answer does not blank the watched match")
GF:EndSpectateSession({ system = "hlbg" })
ok(not hudShown() and not HL:IsInMatch(), "the HUD goes with the session")
GF:BeginSpectateSession({ system = "duel", id = 4 })
GF:UpdateSpectatorHUD({ system = "duel", player1Name = "Alice", player2Name = "Bob" })
ok(not hudShown(), "a watched duel leaves the HUD alone")
GF:EndSpectateSession()

print("== settings ==")
zone = "Hinterland Battleground"
status(3, 1411, 600)
ok(hudShown(), "back in a match")
ok(#categories == 1 and categories[1].parent == "DC Mythic+", "the options page sits below DC Mythic+")
categories[1]:Show()
ok(_G.DCHinterlandOptionEnabled:GetChecked() == true and _G.DCHinterlandOptionScale:GetValue() == 1.3
    and _G.DCHinterlandOptionPosition._ddtext == "Bottom", "the page shows the stored settings")
_G.DCHinterlandOptionScale:SetValue(0.75)
ok(db.scale == 0.8 and hud._scale == 0.8 and has(_G.DCHinterlandOptionScaleText:GetText(), "0.8"),
    "scale moves in steps")
menu()
ok(#choices == 6 and choices[1].text == "Top" and choices[6].text == "Bottom Right", "six positions in a fixed order")
choices[2].func()
ok(db.position == "TOPLEFT" and hud._point[1] == "TOPLEFT", "a position applies at once")
hud:SetPoint("CENTER", _G.UIParent, "CENTER", 40, 50)
hud._scripts.OnDragStop(hud)
ok(db.position.x == 40 and db.position.point == "CENTER", "dragging stores the place")
categories[1]._scripts.OnShow(categories[1])
ok(_G.DCHinterlandOptionPosition._ddtext == "Custom", "a dragged HUD reads Custom")
_G.DCHinterlandOptionEnabled:SetChecked(false)
_G.DCHinterlandOptionEnabled._scripts.OnClick(_G.DCHinterlandOptionEnabled)
ok(db.enabled == false and not hudShown(), "switching the HUD off hides it")
status(3, 1411, 590)
ok(not hudShown(), "and it stays off")

print("== commands and events ==")
SlashCmdList.DCHINTERLAND("")
ok(_G.SLASH_DCHINTERLAND1 == "/hlbg" and toggled == 1, "/hlbg opens the Group Finder panel")
SlashCmdList.DCHINTERLAND("settings")
ok(openedCategory == categories[1] and toggled == 1, "/hlbg settings opens the options page")
-- Security audit 2026-11-10: chat lines used to be parsed as server messages.
local chatEvent = false
for event in pairs(registered) do chatEvent = chatEvent or has(event, "CHAT_MSG") end
ok(registered.PLAYER_LOGIN and not chatEvent, "no chat line is read, so none can pose as a server message")

print(string.format("RESULT: %d passed, %d failed", pass, fail))
os.exit(fail == 0 and 0 or 1)
