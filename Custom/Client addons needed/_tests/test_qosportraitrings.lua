-- DC-QOS' PortraitRings.lua: the ring picked for the own frame, the rings by prestige on the target and focus frame,
-- and Interface.lua's places of the two unit frames with and without a ring.
local pass, fail = 0, 0
local function check(cond, name)
  if cond then pass = pass + 1 else fail = fail + 1; print("FAIL: " .. name) end
end
local function noop() end
local dir = arg and arg[1] or "../DC-QOS/Modules/"
local PLAIN = "Interface\\TargetingFrame\\UI-TargetingFrame"

-- Every object answers any method with nothing and keeps its texts, scripts, values, events and place.
local made, writes = {}, {}
local function object(kind)
  local o = { kind = kind, scripts = {}, events = {} }
  function o:SetText(text) self.text = text end
  function o:SetTexture(path) self.texture = path; self.sets = (self.sets or 0) + 1 end
  function o:SetTexCoord(...) self.coords = { ... } end
  function o:SetHeight(height) self.height = height end
  function o:SetScript(script, handler) self.scripts[script] = handler end
  function o:HookScript(script, hook)
    local original = self.scripts[script]
    self.scripts[script] = function(...) if original then original(...) end hook(...) end
  end
  function o:RegisterEvent(event) self.events[event] = true end
  function o:UnregisterEvent(event) self.events[event] = nil end
  function o:SetChecked(on) self.checked = on and true or false end
  function o:GetChecked() return self.checked and 1 or nil end
  function o:SetPoint(point, a, b, c, d) self.x, self.y = c or a, d or b; self.places = (self.places or 0) + 1 end
  function o:CreateFontString() return object("text") end
  function o:CreateTexture() return object("texture") end
  made[#made + 1] = o
  return setmetatable(o, { __index = function(_, key)
    if type(key) == "string" and key:match("^%u") and key ~= "Text" then return noop end
  end })
end
CreateFrame = function(kind) local o = object(kind); rawset(o, "Text", object("text")); return o end
UIParent, GameTooltip = object("frame"), object("tooltip")

-- A frame that reports what is written to it: the game's own code must never read a value an addon wrote.
local function unitframe(unit)
  local real = object("Button")
  rawset(real, "unit", unit); rawset(real, "showClassification", true); rawset(real, "auraRows", 0)
  rawset(real, "borderTexture", object("texture")); rawset(real, "threatIndicator", object("texture"))
  local bar = object("StatusBar")
  rawset(real, "spellbar", bar)
  local frame = setmetatable({}, { __index = real, __newindex = function(_, key, value)
    writes[#writes + 1] = tostring(key); real[key] = value
  end })
  -- The methods keep their values in the real table
  for _, method in ipairs({ "SetPoint" }) do
    local f = real[method]
    rawset(real, method, function(_, ...) return f(real, ...) end)
  end
  function bar:GetParent() return frame end
  return frame, real
end
local target, targetReal = unitframe("target")
local focus, focusReal = unitframe("focus")
TargetFrame, FocusFrame = target, focus
PlayerFrame, PlayerFrameTexture, PlayerFrameFlash = object("Button"), object("texture"), object("texture")

-- What stands at each unit: { player = , classification = , buffs = { spell ids } }
local units, combat = {}, false
function UnitExists(unit) return units[unit] and 1 or nil end
function UnitIsPlayer(unit) return units[unit] and units[unit].player and 1 or nil end
function UnitAura(unit, index, filter)
  assert(filter == "HELPFUL")
  local id = units[unit] and units[unit].buffs and units[unit].buffs[index]
  if id then return "Buff " .. id, "", "icon", 0, nil, 0, 0, "player", nil, nil, id end
end
function InCombatLockdown() return combat end
function hooksecurefunc(name, hook)
  local original = _G[name]
  _G[name] = function(...) original(...); hook(...) end
end

-- TargetFrame.lua of 3.3.5, in short
local stock = false
function TargetFrame_CheckClassification(self, forceNormalTexture)
  local kind = units[self.unit] and units[self.unit].classification
  local elite = (kind == "elite") and not forceNormalTexture
  self.borderTexture:SetTexture(elite and PLAIN .. "-Elite" or PLAIN)
  if self == target then targetReal.haveElite = elite or nil else focusReal.haveElite = elite or nil end
  self.threatIndicator:SetHeight(elite and 112 or 93)
  stock = true
end
function Target_Spellbar_AdjustPosition(self)
  local parent = self:GetParent()
  self:SetPoint("TOPLEFT", parent, "BOTTOMLEFT", 25, (parent.haveToT and -21) or (parent.haveElite and -5) or 7)
end

-- TargetFrame.xml gives this very function to the bars, so a cast does not go through the global name
for _, frame in ipairs({ target, focus }) do frame.spellbar:SetScript("OnShow", Target_Spellbar_AdjustPosition) end
local function cast(frame) frame.spellbar.scripts.OnShow(frame.spellbar) end

local modules, delayed = {}, {}
DCQOS = {
  settings = { interface = { enabled = true } }, defaults = {},
  CreateCheckbox = function() return CreateFrame("checkbox") end,
  CreateSlider = function() return CreateFrame("slider") end,
  RegisterModule = function(self, name, config)
    modules[name] = config
    for key, value in pairs(config.defaults and config.defaults.interface or {}) do self.settings.interface[key] = value end
  end,
  SetSetting = function(self, path, value) self.settings.interface[path:match("^interface%.(.+)$")] = value end,
  DelayedCall = function(_, _, f) delayed[#delayed + 1] = f end,
  Print = noop, Debug = noop,
}
local settings = DCQOS.settings.interface
SlashCmdList = {}
dofile(dir .. "Interface.lua")
dofile(dir .. "PortraitRings.lua")
local listener, afterCombat
for _, o in ipairs(made) do
  if o.scripts.OnEvent then listener, afterCombat = o, listener or o end
end

local DEFAULT = settings.portraitRing
check(DEFAULT == "silver" and settings.prestigeRings == true, "by default the silver dragon and the prestige rings")
settings.portraitRing = "none"
modules.PortraitRings.OnEnable()
modules.PortraitRings.OnEnable()
check(PlayerFrameTexture.texture == nil and PlayerFrameFlash.height == nil, "without a ring the own frame is left alone")
check(listener.events.UNIT_AURA, "it listens to buffs")

-- ------------------------------------------------------------
-- Places of the frames
-- ------------------------------------------------------------
DCInfoBarFrame = setmetatable({ IsShown = function() return true end, GetBottom = function() return 746 end }, {})
rawset(UIParent, "GetTop", function() return 768 end)
DCQOS.PlaceUnitFrames()
check(PlayerFrame.x == -19 and PlayerFrame.y == -20, "own frame: at the edge, 2 up from the info bar")
check(targetReal.x == 250 and targetReal.y == -20, "target frame level with it")

-- ------------------------------------------------------------
-- The own frame
-- ------------------------------------------------------------
made = {}
local bottom = DCQOS:CreatePortraitRingOptions(object("frame"), -100)
local boxes = {}
for _, o in ipairs(made) do if o.kind == "checkbox" then boxes[o.Text.text] = o end end
local NONE, SILVER, WING, GOLD = "No ring around my portrait", "Silver dragon", "Silver dragon with a wing", "Golden dragon with a wing"
local PRESTIGE = "Prestige rings on the target and focus frame"
check(boxes[NONE] and boxes[SILVER] and boxes[WING] and boxes[GOLD] and boxes[PRESTIGE], "five boxes")
check(boxes[NONE].checked and not boxes[GOLD].checked and boxes[PRESTIGE].checked, "they show what is set")
local seen, clash, lowest = {}, false, 0
for _, o in pairs(boxes) do clash = clash or seen[o.y]; seen[o.y] = true; lowest = math.min(lowest, o.y) end
check(not clash and bottom <= lowest - 25, "no two boxes at one height, and the page grows past them")
local function click(label, on)
  boxes[label].checked = on
  boxes[label].scripts.OnClick(boxes[label])
end

click(WING, true)
check(settings.portraitRing == "silverwing" and PlayerFrameTexture.texture == PLAIN .. "-Rare-Elite", "a ring is there at once")
check(boxes[WING].checked and not boxes[NONE].checked, "one box at a time")
check(PlayerFrame.x == -1 and PlayerFrame.y == -20 and targetReal.x == 250, "only the own frame goes to the right")
check(PlayerFrameFlash.height == 112 and PlayerFrameFlash.coords[1] == 0.9453125 and PlayerFrameFlash.coords[2] == 0, "the threat glow fits the ring, mirrored")
click(WING, false)
check(boxes[WING].checked and settings.portraitRing == "silverwing", "a second click does not leave all boxes empty")
click(SILVER, true)
check(PlayerFrameTexture.texture == PLAIN .. "-Rare", "silver")
combat = true
click(GOLD, true)
check(PlayerFrameTexture.texture == PLAIN .. "-Elite", "gold")
click(NONE, true)
check(PlayerFrameTexture.texture == PLAIN and PlayerFrameFlash.height == 93 and PlayerFrame.x == -1, "off in combat: the picture at once, the frame stays")
check(afterCombat.events.PLAYER_REGEN_ENABLED, "it waits for the end of the combat")
combat = false
afterCombat.scripts.OnEvent(afterCombat, "PLAYER_REGEN_ENABLED")
check(PlayerFrame.x == -19 and not afterCombat.events.PLAYER_REGEN_ENABLED, "and goes back then")
settings.portraitRing = "purple"
modules.PortraitRings.OnEnable()
check(PlayerFrameTexture.texture == PLAIN, "an unknown ring is none")
settings.portraitRing = DEFAULT
modules.PortraitRings.OnEnable()
DCQOS.PlaceUnitFrames()
check(PlayerFrameTexture.texture == PLAIN .. "-Rare" and PlayerFrame.x == -1, "with nothing picked: silver, and the frame has room for it")
settings.portraitRing = "none"

-- ------------------------------------------------------------
-- Target and focus
-- ------------------------------------------------------------
writes = {}
local function buffsFor(level) return { 48161, 25898, 800009 + level, 72586 } end
local function select(frame, unit)
  units[frame.unit] = unit
  TargetFrame_CheckClassification(frame)
  Target_Spellbar_AdjustPosition(frame.spellbar)
end
local WANTED = { "-Rare", "-Rare", "-Rare", "-Rare", "-Rare-Elite", "-Rare-Elite", "-Rare-Elite", "-Rare-Elite", "-Rare-Elite", "-Elite" }
for level, ring in ipairs(WANTED) do
  select(target, { player = true, buffs = buffsFor(level) })
  check(target.borderTexture.texture == PLAIN .. ring, "prestige " .. level)
end
check(target.threatIndicator.height == 112 and target.spellbar.y == -5, "threat glow and cast bar make room")
cast(target)
check(target.spellbar.y == -5, "the bar stays down when a cast shows it")
select(target, { player = true, buffs = { 48161, 800009, 800020, 800040 } })
check(target.borderTexture.texture == PLAIN and target.spellbar.y == 7, "the spells beside the ten are no prestige")
cast(target)
check(target.spellbar.y == 7, "without a ring a cast leaves the game's place")
select(target, { classification = "elite", buffs = buffsFor(3) })
check(target.borderTexture.texture == PLAIN .. "-Elite", "a creature keeps its own ring")
select(target, { player = true, buffs = buffsFor(10) })
select(target, { })
check(target.borderTexture.texture == PLAIN and target.spellbar.y == 7, "a plain creature after a player with a ring")
targetReal.haveToT = true
select(target, { player = true, buffs = buffsFor(10) })
check(target.spellbar.y == -21, "with a target of target the game's place stays")
cast(target)
check(target.spellbar.y == -21, "in a cast too")
targetReal.haveToT = nil

local function aura(unit) listener.scripts.OnEvent(listener, "UNIT_AURA", unit) end
select(focus, { player = true, buffs = {} })
check(focus.borderTexture.texture == PLAIN, "no prestige, no ring")
units.focus.buffs = buffsFor(6)
aura("party1")
check(focus.borderTexture.texture == PLAIN, "somebody else's buffs do nothing")
aura("focus")
check(focus.borderTexture.texture == PLAIN .. "-Rare-Elite" and focus.spellbar.y == -5, "the buff comes later")
local sets = focus.borderTexture.sets
aura("focus") aura("focus")
check(focus.borderTexture.sets == sets, "not painted again for each buff")
units.focus.buffs = {}
aura("focus")
check(focus.borderTexture.texture == PLAIN and focus.threatIndicator.height == 93 and focus.spellbar.y == 7, "and goes")

-- The small focus frame, the default of 3.3.5: painted plain once, then the game asks for no classification any more
focusReal.showClassification = nil
units.focus = nil
TargetFrame_CheckClassification(focus, true)
local function focusOn(unit)
  units.focus = unit
  listener.scripts.OnEvent(listener, "PLAYER_FOCUS_CHANGED")
end
check(listener.events.PLAYER_FOCUS_CHANGED, "it listens to a new focus")
focusOn({ player = true, buffs = buffsFor(6) })
check(focus.borderTexture.texture == PLAIN .. "-Rare-Elite", "small focus frame: the ring by prestige")
cast(focus)
check(focus.spellbar.y == -5, "and its bar stays down in a cast")
focusOn({ player = true, buffs = buffsFor(2) })
check(focus.borderTexture.texture == PLAIN .. "-Rare", "the next player's")
focusOn({ classification = "elite" })
check(focus.borderTexture.texture == PLAIN and focus.spellbar.y == 7, "and none for a creature, as the game has it")
focusOn({ player = true, buffs = buffsFor(10) })
focusOn(nil)
focusOn({ player = true, buffs = {} })
check(focus.borderTexture.texture == PLAIN, "nor for a player without prestige after one with it")
focusOn({ player = true, buffs = buffsFor(10) })
TargetFrame_CheckClassification(focus, true)
check(focus.borderTexture.texture == PLAIN .. "-Elite", "a change of the frame's size keeps the ring")
focusReal.showClassification = true

select(target, { player = true, buffs = buffsFor(10) })
click(PRESTIGE, false)
check(settings.prestigeRings == false and target.borderTexture.texture == PLAIN, "switched off, the ring goes at once")
select(target, { player = true, buffs = buffsFor(10) })
check(target.borderTexture.texture == PLAIN, "and stays away")
click(PRESTIGE, true)
check(target.borderTexture.texture == PLAIN .. "-Elite", "switched on again")
units.target = nil
aura("target")
check(#writes == 0, "nothing is written to the game's frames: " .. table.concat(writes, ", "))
check(stock, "the game's own function ran")

print(string.format("RESULT: %d passed, %d failed", pass, fail))
os.exit(fail == 0 and 0 or 1)
