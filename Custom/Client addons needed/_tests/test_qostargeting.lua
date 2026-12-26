-- DC-QOS' Targeting.lua: the picture over what the interact key would use, and the controls on the Interface page
-- (automatic target, its reach, the key, the picture). A client without the functions gets nothing of it.
local pass, fail = 0, 0
local function check(cond, name)
  if cond then pass = pass + 1 else fail = fail + 1; print("FAIL: " .. name) end
end
local function noop() end
local file = (arg and arg[1] or "../DC-QOS/Modules/") .. "Targeting.lua"

local cvars, writes = {}, {}
function GetCVar(name) return cvars[name] end
function SetCVar(name, value)
  assert(cvars[name] ~= nil, "Couldn't find CVar named '" .. name .. "'")
  cvars[name] = value
  writes[#writes + 1] = name .. "=" .. value
end

-- Every object answers any method with nothing and keeps its texts, scripts, values and place.
local made = {}
local function object(kind)
  local o = { kind = kind, scripts = {}, shown = true }
  function o:SetText(text) self.text = text end
  function o:SetTexture(path) self.texture = path; self.sets = (self.sets or 0) + 1 end
  function o:SetAlpha(alpha) self.alpha = alpha end
  function o:Show() self.shown = true end
  function o:Hide() self.shown = false end
  function o:SetScript(script, handler) self.scripts[script] = handler end
  function o:SetMinMaxValues(low, high) self.low, self.high = low, high end
  function o:SetValue(value) self.value = value end
  function o:SetChecked(on) self.checked = on and true or false end
  function o:GetChecked() return self.checked and 1 or nil end
  function o:SetPoint(point, a, b, c, d) self.x, self.y = c or a, d or b end
  function o:EnableKeyboard(on) self.keyboard = on end
  function o:GetEffectiveScale() return 0.5 end
  function o:CreateFontString() return object("text") end
  function o:CreateTexture() return object("texture") end
  made[#made + 1] = o
  return setmetatable(o, { __index = function(_, key)
    if type(key) == "string" and key:match("^%u") and key ~= "Text" then return noop end
  end })
end
local function widget(kind)
  local o = object(kind)
  rawset(o, "Text", object("text")); rawset(o, "Low", object("text")); rawset(o, "High", object("text"))
  return o
end
CreateFrame = function(kind) return widget(kind) end
GameTooltip, UIParent = object("tooltip"), object("frame")

local bindings, saved, combat, mods, said = { F = "TOGGLEBAG" }, 0, false, {}, {}
function GetBindingKey(command)
  local keys = {}
  for key, bound in pairs(bindings) do if bound == command then keys[#keys + 1] = key end end
  table.sort(keys)
  return keys[1], keys[2]
end
function GetBindingAction(key) return bindings[key] or "" end
function SetBinding(key, command) bindings[key] = command end
function SaveBindings() saved = saved + 1 end
function GetCurrentBindingSet() return 1 end
function GetBindingText(key) return key end
function InCombatLockdown() return combat end
function IsAltKeyDown() return mods.alt end
function IsControlKeyDown() return mods.ctrl end
function IsShiftKeyDown() return mods.shift end
BINDING_NAME_TOGGLEBAG = "Open the bag"

DCQOS = {
  CreateSlider = function() return widget("slider") end,
  CreateCheckbox = function() return widget("checkbox") end,
  Print = function(_, text) said[#said + 1] = text end,
}

dofile(file)
check(DCQOS.CreateTargetingOptions == nil and #made == 2, "a client without the functions gets no frames and no controls")

local thing
function DCGetInteractInfo() if thing then return (table.unpack or unpack)(thing, 1, 6) end end
cvars = { dcAutoTarget = "0", dcAutoTargetRange = "30", dcInteractIcon = "1" }
dofile(file)
check(type(DCQOS.CreateTargetingOptions) == "function", "the DarkChaos client gets the controls")

local icon, watcher
for _, o in ipairs(made) do
  if rawget(o, "picture") then icon = o end
  if o.scripts.OnEvent then watcher = o end
end
check(icon and watcher and icon.shown == false, "the picture starts hidden")
local function rebind(key, command)
  bindings[key] = command
  watcher.scripts.OnEvent(watcher, "UPDATE_BINDINGS")
end
watcher.scripts.OnEvent(watcher, "PLAYER_ENTERING_WORLD")
check(not watcher.scripts.OnUpdate, "without a key nothing is watched")
rebind("G", "DCINTERACT")
check(watcher.scripts.OnUpdate, "with a key it is")
local function frame() watcher.scripts.OnUpdate(watcher, 0.01) end
frame()
check(icon.shown == false, "nothing to use, no picture")
thing = { "Mailbox", "Interface\\Cursor\\Mail.blp", 1, 400, 300, "F" }
frame() frame()
check(icon.shown and icon.picture.texture == "Interface\\Cursor\\Mail.blp" and icon.key.text == "F", "the picture and the key")
check(icon.picture.sets == 1, "the texture is set once, not each frame")
check(icon.x == 800 and icon.y == 600, "the place is in the units of the interface's scale")
check(icon.alpha == 1, "in reach: full")
thing = { "Mailbox", "Interface\\Cursor\\UnableMail.blp", nil, 410, 300, "F" }
frame()
check(icon.alpha < 1 and icon.picture.texture:find("Unable") and icon.x == 820, "out of reach: grey, and it moves along")
thing = nil
frame()
check(icon.shown == false, "gone with the thing")
thing = { "Mailbox", "Interface\\Cursor\\UnableMail.blp", nil, 410, 300, "F" }
frame()
check(icon.shown, "and back")
thing = nil
rebind("G", nil)
check(icon.shown == false and not watcher.scripts.OnUpdate, "the key taken away: no picture, no watching")

made = {}
local bottom = DCQOS:CreateTargetingOptions(widget("frame"), -100)
local controls, key = {}, nil
for _, o in ipairs(made) do
  if o.kind == "slider" or o.kind == "checkbox" then controls[o.Text.text] = o end
  if o.kind == "Button" then key = o end
end
local AUTO, RANGE = "Target the enemy in front of you by itself", "Automatic target: how far (yards)"
local ICON = "Show what the interact key would use"
check(controls[AUTO] and controls[RANGE] and controls[ICON] and key and bottom < -100, "four controls, and the page grows")
check(controls[AUTO].checked == false and controls[RANGE].value == 30 and controls[ICON].checked, "they show what is set")
check(key.text == "Not set" and #writes == 0 and saved == 0, "opening the page changes nothing")

controls[AUTO].checked = true
controls[AUTO].scripts.OnClick(controls[AUTO])
check(cvars.dcAutoTarget == "1", "the box switches it on")
controls[RANGE].scripts.OnValueChanged(controls[RANGE], 19.8)
controls[RANGE].scripts.OnValueChanged(controls[RANGE], 20.2)
check(cvars.dcAutoTargetRange == "20" and #writes == 2, "a drag writes once per yard")
controls[ICON].checked = false
controls[ICON].scripts.OnClick(controls[ICON])
check(cvars.dcInteractIcon == "0", "the picture can be switched off")

local function click(mouse) key.scripts.OnClick(key, mouse) end
local function press(k) key.scripts.OnKeyDown(key, k) end
press("F")
check(bindings.F == "TOGGLEBAG", "a key does nothing before the button is asked")
click("LeftButton")
check(key.keyboard and key.text == "Press a key...", "asked, it listens")
press("LSHIFT")
check(key.keyboard, "a modifier alone is no key")
press("ESCAPE")
check(not key.keyboard and key.text == "Not set" and saved == 0, "Escape cancels")
click("LeftButton") press("F")
check(bindings.F == "DCINTERACT" and saved == 1 and key.text == "F" and not key.keyboard, "the key is set and saved")
check(#said == 1 and said[1]:find("Open the bag", 1, true), "and the player is told what it did before")
mods = { alt = true, shift = true }
click("LeftButton") press("E")
check(bindings["ALT-SHIFT-E"] == "DCINTERACT" and bindings.F == nil, "another key takes its place")
mods = {}
click("LeftButton") click("Button4")
check(bindings.BUTTON4 == "DCINTERACT" and not key.keyboard, "a mouse button works too")
combat = true
click("RightButton")
check(bindings.BUTTON4 == "DCINTERACT", "not in combat")
combat = false
click("RightButton")
check(bindings.BUTTON4 == nil and key.text == "Not set", "a right click takes the key away")

local seen, clash = {}, nil
for label, o in pairs(controls) do
  if seen[o.y] then clash = label .. " and " .. seen[o.y] end
  seen[o.y] = label
end
check(not clash and key.y ~= controls[ICON].y, "no two controls at one height: " .. tostring(clash))

print(string.format("RESULT: %d passed, %d failed", pass, fail))
os.exit(fail == 0 and 0 or 1)
