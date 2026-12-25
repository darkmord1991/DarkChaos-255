-- The sound controls on DC-QOS' Interface page (muffled behind walls, muffled from far away): there for a client that
-- has the console variables, left out for one that lacks them.
local pass, fail = 0, 0
local function check(cond, name)
  if cond then pass = pass + 1 else fail = fail + 1; print("FAIL: " .. name) end
end
local function noop() end

local cvars, writes
function GetCVar(name) return cvars[name] end
function SetCVar(name, value)
  assert(cvars[name] ~= nil, "Couldn't find CVar named '" .. name .. "'")
  cvars[name] = value
  writes[#writes + 1] = name .. "=" .. value
end
function GetCVarBool(name) return cvars[name] == "1" end

-- Every object answers any method with nothing and keeps its texts, scripts and values.
local made
local function object(kind)
  local o = { kind = kind, scripts = {} }
  function o:SetText(text) self.text = text end
  function o:SetScript(script, handler) self.scripts[script] = handler end
  function o:SetMinMaxValues(low, high) self.low, self.high = low, high end
  function o:SetValue(value) self.value = value end
  function o:SetChecked(on) self.checked = on and true or false end
  function o:GetChecked() return self.checked and 1 or nil end
  function o:SetPoint(point, a, b) self.x, self.y = a, b end
  function o:CreateFontString() return object("text") end
  function o:CreateTexture() return object("texture") end
  made[#made + 1] = o
  return setmetatable(o, { __index = function(_, key) if key:match("^%u") and key ~= "Text" then return noop end end })
end
local function widget(kind)
  local o = object(kind)
  rawset(o, "Text", object("text")); rawset(o, "Low", object("text")); rawset(o, "High", object("text"))
  return o
end

made, writes, cvars = {}, {}, {}
CreateFrame = function(kind) return widget(kind) end
hooksecurefunc, SlashCmdList = noop, {}
GameTooltip, UIParent, Minimap = object("tooltip"), object("frame"), object("frame")
local module
local settings = setmetatable({}, { __index = function() return nil end })
DCQOS = setmetatable({
  settings = { interface = settings }, defaults = {}, CreateTargetingOptions = false, CreateReadAloudOptions = false,
  CreatePortraitRingOptions = false,
  RegisterModule = function(_, _, m) module = m end,
  CreateSlider = function() return widget("slider") end,
  CreateCheckbox = function() return widget("checkbox") end,
}, { __index = function() return noop end })
dofile((arg and arg[1] or "../DC-QOS/Modules/") .. "Interface.lua")

local function page()
  made, writes = {}, {}
  local bottom = module.CreateSettings(widget("frame"))
  local controls = {}
  for _, o in ipairs(made) do
    local label = (o.kind == "slider" or o.kind == "checkbox") and o.Text.text
    if label then controls[label] = o end
  end
  return controls, bottom
end

local WALLS, FAR = "Muffled behind walls and doors (%)", "Muffled from far away (%)"

local old, oldBottom = page()
check(old["Allow further camera zoom out"], "the page itself is there")
check(not (old[WALLS] or old[FAR]), "a client without the variables gets no controls")

cvars = { dcSoundWalls = "1", dcSoundFar = "0.4" }
local new, newBottom = page()
check(new[WALLS] and new[FAR], "a client with them gets both")
check(newBottom < oldBottom, "and the page grows by them")
check(#writes == 0, "opening the page changes nothing")
check(new[WALLS].value == 100 and new[FAR].value == 40, "the sliders show what is set")
check(new[WALLS].scripts.OnEnter and new[FAR].scripts.OnEnter, "and say what they do")

local function drag(label, value) new[label].scripts.OnValueChanged(new[label], value) end
drag(WALLS, 48.9)
drag(WALLS, 51.2)
check(#writes == 1 and tonumber(cvars.dcSoundWalls) == 0.5, "a drag writes once per step, as a share")
drag(WALLS, 0)
check(tonumber(cvars.dcSoundWalls) == 0, "all the way down is the original")
drag(FAR, 100)
check(tonumber(cvars.dcSoundFar) == 1, "all the way up is one")

-- With the camera's controls above them
cvars = { dcCameraFov = "90", dcCameraShake = "1", dcCameraShoulder = "0", dcCameraLow = "0", dcCameraSteady = "0",
  dcSoundWalls = "1", dcSoundFar = "0" }
new = page()
local seen, clash = {}, nil
for label, o in pairs(new) do
  if o.y then
    if seen[o.y] then clash = label .. " and " .. seen[o.y] end
    seen[o.y] = label
  end
end
check(not clash, "no two controls at one height: " .. tostring(clash))

print(string.format("RESULT: %d passed, %d failed", pass, fail))
os.exit(fail == 0 and 0 or 1)
