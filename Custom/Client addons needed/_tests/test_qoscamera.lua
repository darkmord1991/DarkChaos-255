-- The camera controls on DC-QOS' Interface page: there for a client that has the console variables, left out for one
-- that lacks them, and each writes its own variable in the client's own unit.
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

local FOV, SHAKE = "Field of view (degrees)", "Camera shake (%)"
local SIDE, LOW = "Action camera: to the side (yards)", "Action camera: character lower (%)"
local STEADY = "Steady camera (against motion sickness)"

local old, oldBottom = page()
check(old["Allow further camera zoom out"], "the page itself is there")
check(not (old[FOV] or old[SHAKE] or old[SIDE] or old[LOW] or old[STEADY]), "a client without the variables gets no controls")

cvars = { dcCameraFov = "95", dcCameraShake = "0.25", dcCameraShoulder = "-1.5", dcCameraLow = "0", dcCameraSteady = "1" }
local new, newBottom = page()
check(new[FOV] and new[SHAKE] and new[SIDE] and new[LOW] and new[STEADY], "a client with them gets all five")
check(newBottom < oldBottom, "and the page grows by them")
check(#writes == 0, "opening the page changes nothing")
check(new[FOV].value == 95 and new[SHAKE].value == 25 and new[SIDE].value == -1.5 and new[LOW].value == 0,
  "the sliders show what is set")
check(new[STEADY].checked == true, "and the box as well")

local function drag(label, value) new[label].scripts.OnValueChanged(new[label], value) end
drag(FOV, 101.3)
drag(FOV, 99.2)
check(#writes == 1 and tonumber(cvars.dcCameraFov) == 100, "a drag writes once per step")
drag(SHAKE, 50)
check(tonumber(cvars.dcCameraShake) == 0.5, "the shake is written as a share")
drag(SIDE, -3.9)
check(tonumber(cvars.dcCameraShoulder) == -4, "to the left is negative")
drag(LOW, 100)
check(tonumber(cvars.dcCameraLow) == 1, "all the way down is one")
new[STEADY].checked = false
new[STEADY].scripts.OnClick(new[STEADY])
check(cvars.dcCameraSteady == "0", "the box switches off")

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
