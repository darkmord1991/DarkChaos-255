-- DC-QOS while nothing happens: the action bar layout settles instead of queueing itself for ever (ActionBars.lua), and
-- the minimap pins ask the client only for what they need (MapPOIMinimap.lua).
local pass, fail = 0, 0
local function check(cond, name)
  if cond then pass = pass + 1 else fail = fail + 1; print("FAIL: " .. name) end
end
local function noop() end
local root = arg and arg[1] or "../DC-QOS/Modules/"

local now = 100
function GetTime() return now end
unpack = unpack or table.unpack

-- A frame with one anchor, a size, a scale and its scripts; anything else it is asked answers nothing.
local frames, places = {}, 0
local function newFrame(kind, name)
  local f = { scripts = {}, events = {}, shown = true, scale = 1 }
  function f:SetScript(script, handler) self.scripts[script] = handler end
  function f:HookScript(script, handler) self.scripts[script] = handler end
  function f:RegisterEvent(event) self.events[event] = true end
  function f:UnregisterAllEvents() self.events = {} end
  function f:Show() self.shown = true end
  function f:Hide() self.shown = false end
  function f:IsShown() return self.shown and 1 or nil end
  function f:IsVisible() return self.shown and 1 or nil end
  function f:GetAlpha() return 1 end
  function f:GetName() return name end
  function f:GetWidth() return 140 end
  function f:GetHeight() return 140 end
  function f:GetScale() return self.scale end
  function f:SetScale(scale) self.scale = scale end
  function f:GetNumPoints() return self.point and 1 or 0 end
  function f:GetPoint() if self.point then return unpack(self.point, 1, 5) end end
  function f:ClearAllPoints() self.point = nil end
  function f:SetPoint(...) places = places + 1; self.point = { ... } end
  function f:GetFrameStrata() return "MEDIUM" end
  function f:GetFrameLevel() return 1 end
  function f:CreateTexture() return newFrame("Texture") end
  for _, method in ipairs({ "SetSize", "SetAllPoints", "SetFrameStrata", "SetFrameLevel", "EnableMouse", "SetTexture",
    "SetTexCoord", "SetVertexColor" }) do
    f[method] = noop
  end
  frames[#frames + 1] = f
  if name then _G[name] = f end
  return f
end
CreateFrame = newFrame
function hooksecurefunc(object, name, after)
  if type(object) == "string" then object, name, after = _G, object, name end
  local before = object[name]
  object[name] = function(...) before(...); after(...) end
end
local function fire(event, ...)
  for i = 1, #frames do
    local f = frames[i]
    if f.events[event] and f.scripts.OnEvent then f.scripts.OnEvent(f, event, ...) end
  end
end

-- The addon's timers, as Core.lua runs them: what a callback queues waits for the next frame.
local timers = {}
local function advance(seconds)
  now = now + seconds
  local due, wait = {}, {}
  for _, timer in ipairs(timers) do
    timer.left = timer.left - seconds
    if timer.left <= 0 then due[#due + 1] = timer.call else wait[#wait + 1] = timer end
  end
  timers = wait
  for _, call in ipairs(due) do
    local ok, message = pcall(call)
    if not ok then DCQOS.lastError = message end
  end
  return #due
end

local modules = {}
DCQOS = {
  settings = { actionBars = { enabled = true, scale = 1 } }, defaults = {},
  PetBar = { SetEnabled = noop },
  RegisterModule = function(self, name, module)
    modules[name] = module
    for key, value in pairs(module.defaults or {}) do self.settings[key] = value end
  end,
  RegisterSettingsKeywords = noop, Debug = noop, Print = noop,
  DelayedCall = function(_, delay, call) timers[#timers + 1] = { left = delay, call = call } end,
}

-- ---------------------------------------------------------------- The action bar layout
local inCombat = false
function InCombatLockdown() return inCombat end
for _, name in ipairs({ "UIParent", "WorldMapFrame", "MainMenuBar", "MultiBarBottomLeft", "MultiBarBottomRight",
  "MultiBarRight", "MultiBarLeft", "ShapeshiftBarFrame", "PetActionBarFrame", "PossessBarFrame", "ActionButton1" }) do
  newFrame("Frame", name)
end
PossessBarFrame:Hide()
ShapeshiftBarFrame:SetPoint("BOTTOMLEFT", MainMenuBar, "TOPLEFT", 30, 0)
SHOW_MULTI_ACTIONBAR_1, SHOW_MULTI_ACTIONBAR_2 = 1, 1

-- As in the stock files: the stance bar's update places the managed frames, two of the bars among them.
local layouts = 0
function UIParent_ManageFramePositions()
  layouts = layouts + 1
  MultiBarBottomLeft:SetPoint("BOTTOMLEFT", ActionButton1, "TOPLEFT", 0, 17)
  ShapeshiftBarFrame:SetPoint("BOTTOMLEFT", MainMenuBar, "TOPLEFT", 30, 45)
end
function ShapeshiftBar_Update() UIParent_ManageFramePositions() end

dofile(root .. "ActionBars.lua")
modules.ActionBars.OnEnable()
for _ = 1, 60 do advance(0.05) end
check(layouts >= 2, "the bars are laid out at login and after the saved positions came, not " .. layouts .. " times")
check(ShapeshiftBarFrame.point[5] == 45, "the stance bar ends where the stock placement put it")

layouts = 0
for _ = 1, 200 do advance(0.05) end
check(layouts == 0 and #timers == 0, "ten quiet seconds lay out nothing, not " .. layouts .. " times")

MultiBarBottomLeft:SetPoint("BOTTOMLEFT", ActionButton1, "TOPLEFT", 0, 40)
for _ = 1, 40 do advance(0.05) end
check(layouts == 1, "a bar someone else moved is answered by one pass, not " .. layouts)

layouts = 0
fire("UPDATE_SHAPESHIFT_FORM")
for _ = 1, 40 do advance(0.05) end
check(layouts == 1, "a new form is one pass, not " .. layouts)

layouts = 0
inCombat = true
fire("UPDATE_SHAPESHIFT_FORM")
for _ = 1, 40 do advance(0.05) end
check(layouts == 0, "no pass in combat")
inCombat = false
fire("PLAYER_REGEN_ENABLED")
for _ = 1, 40 do advance(0.05) end
check(layouts == 1, "the pass combat held back comes once after it, not " .. layouts .. " times")

-- A pass that broke off must not leave the hook deaf.
local stock = ShapeshiftBar_Update
function ShapeshiftBar_Update() error("broken off") end
fire("UPDATE_SHAPESHIFT_FORM")
for _ = 1, 10 do advance(0.05) end
check(DCQOS.lastError and DCQOS.lastError:find("broken off"), "the pass broke off")
ShapeshiftBar_Update = stock
layouts = 0
MultiBarBottomLeft:SetPoint("BOTTOMLEFT", ActionButton1, "TOPLEFT", 0, 50)
for _ = 1, 40 do advance(0.05) end
check(layouts == 1, "the hook still answers after it, " .. layouts .. " pass")

-- ---------------------------------------------------------------- The minimap pins
newFrame("Frame", "Minimap")
local player = { x = 0, y = 0, map = nil }
local owner = 0            -- the map the zone pages give for a place the client names no map for
local worldReads, pageReads, projected = 0, 0, 0
local pois = { { map = 0, x = 0, y = 30, name = "Inn" } }
DCQOS.MapPOIData = {
  GetTypeKeys = function() return { "inn" } end,
  GetTypeInfo = function() return { label = "Inn", worldIcon = "icon" } end,
  GetPOIsByType = function() return pois end,
  IsTypeEnabled = function() return true end,
  EnsureRequested = noop,
}
local mapUtils = {
  GetPlayerWorldPosition = function() worldReads = worldReads + 1; return player.x, player.y, 0, player.map end,
  GetPlayerPosition = function() pageReads = pageReads + 1; return 0.5, 0.5, 5, player.x, player.y, player.map or owner end,
  ProjectWorldToMinimap = function(px, py, x, y)
    projected = projected + 1
    return x - px, y - py, math.sqrt((x - px) ^ 2 + (y - py) ^ 2)
  end,
  ProjectToMinimap = noop, WorldToMapPosition = noop,
  GetMinimapDiameterYards = function() return 100 end,
}
function DCQOS.GetMapUtils() return mapUtils end
local rotating, facing, zoom = false, 1, 1
mapUtils.IsMinimapRotating = function() return rotating end
function GetPlayerFacing() return facing end
function Minimap:GetZoom() return zoom end
dofile(root .. "MapPOIMinimap.lua")
local first = #frames
modules.MapPOIMinimap.OnEnable()
local driver, pins = nil, {}
for i = first + 1, #frames do if frames[i].scripts.OnUpdate then driver = frames[i] end end
local function step(times) for _ = 1, times or 1 do now = now + 0.01; driver.scripts.OnUpdate(driver, 0.01) end end
local function shownPin()
  for i = first + 1, #frames do
    local f = frames[i]
    if f.scripts.OnEnter and f.shown then return f end
  end
end

fire("PLAYER_ENTERING_WORLD")
step()
check(shownPin() and shownPin().point[5] == 30, "an inn 30 yards away has its pin there")
worldReads, pageReads, projected = 0, 0, 0
step(100)
check(worldReads == 100 and pageReads == 0, "on map 0 the zone page is not asked again: " .. pageReads .. " times")
check(projected == 0, "standing still places nothing")
player.y = 10
step()
check(shownPin().point[5] == 20, "a pin follows each step")

player.y = 400
step()
check(not shownPin(), "no pin for an inn out of reach")
projected = 0
for _ = 1, 50 do player.y = player.y + 0.5; step() end
check(projected == 0, "walking with nothing in reach projects nothing")
player.y = 10
step()
check(shownPin() and shownPin().point[5] == 20, "back in reach the pin is there again")

-- Another map after a loading screen, again one the client names no number for
owner = 530
fire("PLAYER_ENTERING_WORLD")
step()
check(not shownPin(), "after a loading screen the map is found anew")
player.map = 0
owner = nil
step(30)
check(shownPin(), "a map the client names goes before the one that was kept")

-- The settled driver: the position is all it reads, until something else can have changed
local sizes = 0
function Minimap:GetWidth() sizes = sizes + 1; return 140 end
step(20)
sizes, worldReads = 0, 0
step(100)
check(worldReads >= 100 and sizes >= 3 and sizes <= 5, "standing still a full pass comes four times a second, not " .. sizes)
step(30)
sizes, zoom = 0, 2
step()
check(sizes == 1, "another zoom step is a pass at once")
sizes = 0
fire("MINIMAP_UPDATE_ZOOM")
step()
check(sizes == 1, "going indoors is a pass at once")
step(30)
sizes, facing = 0, 1.5
step()
check(sizes == 0, "turning on the spot moves nothing on a fixed minimap")
rotating = true
step(30)
sizes, facing = 0, 2
step()
check(sizes == 1, "on a rotating one it does")
sizes = 0
modules.MapPOIMinimap:Refresh()
check(sizes == 1, "a new POI list is placed at once")

print(string.format("RESULT: %d passed, %d failed", pass, fail))
os.exit(fail == 0 and 0 or 1)
