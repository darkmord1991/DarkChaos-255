-- The color filters for color-blind players on DC-QOS' Interface page: one of the two at a time, there for a client that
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

local RED, BLUE = "Red-green color filter (red- and green-blind)", "Blue-yellow color filter (blue-blind)"
local STRENGTH = "Strength of the color filter (%)"

local old, oldBottom = page()
check(old["Allow further camera zoom out"], "the page itself is there")
check(not (old[RED] or old[BLUE] or old[STRENGTH]), "a client without the variables gets no controls")

cvars = { dcColorBlind = "0", dcColorBlindStrength = "1" }
local new, newBottom = page()
check(new[RED] and new[BLUE] and new[STRENGTH], "a client with them gets all three")
check(newBottom < oldBottom, "and the page grows by them")
check(#writes == 0, "opening the page changes nothing")
check(not new[RED].checked and not new[BLUE].checked and new[STRENGTH].value == 100, "off, at full strength")
check(new[RED].scripts.OnEnter and new[BLUE].scripts.OnEnter and new[STRENGTH].scripts.OnEnter, "and all say what they do")

-- The game turns the box over before it calls OnClick
local function click(label) local box = new[label]; box.checked = not box.checked; box.scripts.OnClick(box) end
click(RED)
check(cvars.dcColorBlind == "1" and new[RED].checked and not new[BLUE].checked, "red-green on")
click(BLUE)
check(cvars.dcColorBlind == "2" and new[BLUE].checked and not new[RED].checked, "blue-yellow takes its place")
click(BLUE)
check(cvars.dcColorBlind == "0" and not new[RED].checked and not new[BLUE].checked, "a second click switches it off")
new[STRENGTH].scripts.OnValueChanged(new[STRENGTH], 49.2)
check(tonumber(cvars.dcColorBlindStrength) == 0.5, "the strength as a share, by steps")

cvars.dcColorBlind = "2"
new = page()
check(new[BLUE].checked and not new[RED].checked, "opened again, the page shows what is set")

-- With the camera's and the sound's controls above them
cvars = { dcCameraFov = "90", dcCameraShake = "1", dcCameraShoulder = "0", dcCameraLow = "0", dcCameraSteady = "0",
  dcSoundWalls = "1", dcSoundFar = "0", dcColorBlind = "0", dcColorBlindStrength = "1" }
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
