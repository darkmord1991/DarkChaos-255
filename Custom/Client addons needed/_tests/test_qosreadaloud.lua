-- DC-QOS' ReadAloud.lua: which texts of the game go to the voice of the DarkChaos client, when it falls silent, and the
-- controls on the Interface page. A client without the functions gets nothing of it.
local pass, fail = 0, 0
local function check(cond, name)
  if cond then pass = pass + 1 else fail = fail + 1; print("FAIL: " .. name) end
end
local function noop() end
local file = (arg and arg[1] or "../DC-QOS/Modules/") .. "ReadAloud.lua"

local cvars, writes = {}, {}
function GetCVar(name) return cvars[name] end
function SetCVar(name, value)
  assert(cvars[name] ~= nil, "Couldn't find CVar named '" .. name .. "'")
  cvars[name] = value
  writes[#writes + 1] = name .. "=" .. value
end

local made = {}
local function object(kind)
  local o = { kind = kind, scripts = {}, events = {} }
  function o:SetText(text) self.text = text end
  function o:SetScript(script, handler) self.scripts[script] = handler end
  function o:SetValue(value) self.value = value end
  function o:SetChecked(on) self.checked = on and true or false end
  function o:GetChecked() return self.checked and 1 or nil end
  function o:SetPoint(_, a, b, c, d) self.x, self.y = c or a, d or b end
  function o:RegisterEvent(event) self.events[event] = true end
  function o:UnregisterEvent(event) self.events[event] = nil end
  function o:CreateFontString() return object("text") end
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
function UnitName() return "Gtmage" end
local now = 100
function GetTime() return now end

local module
DCQOS = {
  settings = { interface = { readWindows = false, readWhispers = false, readGroup = false } },
  CreateSlider = function() return widget("slider") end,
  CreateCheckbox = function() return widget("checkbox") end,
  SetSetting = function(self, path, value) self.settings.interface[path:match("^interface%.(%w+)$")] = value end,
  RegisterModule = function(_, _, config) module = config end,
}

dofile(file)
check(not module and not DCQOS.CreateReadAloudOptions and #made == 2, "a client without the functions gets nothing")

-- The client's voice: a queue of numbered texts, the first one being read
local queue, last, said = {}, 0, {}
function DCSpeak(text, after)
  if not after then queue = {} end
  last = last + 1
  queue[#queue + 1] = { number = last, text = text }
  said[#said + 1] = text
  return last
end
function DCStopSpeaking(number)
  for i = #queue, 1, -1 do if not number or queue[i].number == number then table.remove(queue, i) end end
end
function DCIsSpeaking(number)
  for _, text in ipairs(queue) do if not number or text.number == number then return 1 end end
end
local voices = {}
function DCGetSpeechVoices() return (table.unpack or unpack)(voices) end

cvars = { dcSpeechVoice = "", dcSpeechRate = "0", dcSpeechVolume = "100" }
dofile(file)
local listener
for _, o in ipairs(made) do if o.scripts.OnEvent then listener = o end end
check(module and module.settingKey == "interface" and listener and not next(listener.events), "nothing is listened to before the settings are there")
module.OnEnable()
check(not next(listener.events), "nor while all is off, as it is at first")

-- An event the frame is not registered for never arrives
local function fire(event, ...)
  if listener.events[event] then listener.scripts.OnEvent(listener, event, ...) end
end
local function set(name, on) DCQOS.settings.interface[name] = on; module.OnEnable() end

function GetGossipText() return "Hello there." end
function GetTitleText() return "The Call" end
function GetQuestText() return "Go north." end
function GetObjectiveText() return "Bring 3 things." end
function GetGreetingText() return "I have work." end
function GetProgressText() return "Have you got them?" end
function GetRewardText() return "Well done." end
local page = "Page one"
function ItemTextGetText() return page end

fire("GOSSIP_SHOW")
check(#said == 0, "off: silent")
set("readWindows", true)
fire("GOSSIP_SHOW")
check(#queue == 1 and queue[1].text == "Hello there.", "a conversation is read")
fire("GOSSIP_SHOW")
check(#said == 1, "told twice, read once")
-- A quest opens over the conversation, whose window closes after it
fire("QUEST_DETAIL")
fire("GOSSIP_CLOSED")
check(#queue == 1 and queue[1].text == "The Call\nGo north.\nBring 3 things.", "the quest takes its place, and the closing conversation leaves it alone")
fire("QUEST_FINISHED")
check(#queue == 0, "closed: silent")
fire("GOSSIP_SHOW")
check(#queue == 0, "back in the conversation it came from: not again")
-- The other order of both changes, as the game has it with some windows
fire("GOSSIP_CLOSED") fire("QUEST_DETAIL") fire("GOSSIP_SHOW") fire("QUEST_FINISHED")
check(#queue == 0, "nor when the quest's window closes after it")
fire("GOSSIP_CLOSED")
now = now + 5
fire("GOSSIP_SHOW")
check(#queue == 1 and queue[1].text == "Hello there.", "talked to again later, it is read again")
fire("GOSSIP_CLOSED")
fire("QUEST_DETAIL")
check(#queue == 1, "opened again, read again")
fire("QUEST_FINISHED") fire("QUEST_PROGRESS")
check(queue[1].text == "Have you got them?", "the question for the things")
fire("QUEST_COMPLETE")
check(#queue == 1 and queue[1].text == "Well done.", "the thanks, instead of what was read")
fire("QUEST_GREETING")
check(#queue == 1 and queue[1].text == "I have work.", "a list of quests")
fire("QUEST_FINISHED") fire("ITEM_TEXT_READY")
page = "Page two"
fire("ITEM_TEXT_READY")
check(#queue == 1 and queue[1].text == "Page two", "a book, page by page")
fire("ITEM_TEXT_CLOSED")
page = ""
fire("ITEM_TEXT_READY")
check(#queue == 0, "an empty page says nothing")

fire("CHAT_MSG_WHISPER", "Hi!", "Anna")
check(#queue == 0, "whispers are off")
set("readWhispers", true)
now = now + 5
fire("GOSSIP_SHOW")
fire("CHAT_MSG_WHISPER", "Hi!", "Anna")
check(#queue == 2 and queue[2].text == "Anna whispers: Hi!", "a whisper waits for the text being read")
fire("GOSSIP_CLOSED")
check(#queue == 1 and queue[1].text == "Anna whispers: Hi!", "and is read when that window closes")
queue = {}
fire("CHAT_MSG_PARTY", "Pull?", "Bert")
check(#queue == 0, "group chat has its own switch")
set("readGroup", true)
fire("CHAT_MSG_PARTY", "Pull?", "Bert")
fire("CHAT_MSG_RAID", "Yes", "Gtmage")
check(#queue == 1 and queue[1].text == "Bert: Pull?", "the others are read, not oneself")
function ChatFrame_GetMessageEventFilters()
  return { function(_, _, text) return text == "spam" end, function() error("broken") end }
end
fire("CHAT_MSG_PARTY", "spam", "Carl")
fire("CHAT_MSG_PARTY", "Go", "Carl")
check(#queue == 2 and queue[2].text == "Carl: Go", "what the chat hides is not read, and a broken filter does no harm")
queue = {}
fire("GOSSIP_SHOW")
set("readWindows", false)
check(#queue == 0 and not listener.events.GOSSIP_SHOW and listener.events.CHAT_MSG_WHISPER, "switched off, it stops at once")

DCQOS.settings.interface = { readWindows = true, readWhispers = false, readGroup = false }
made, said, writes = {}, {}, {}
local bottom = DCQOS:CreateReadAloudOptions(widget("frame"), -100)
local controls, buttons = {}, {}
for _, o in ipairs(made) do
  if o.kind == "slider" or o.kind == "checkbox" then controls[o.Text.text] = o end
  if o.kind == "Button" then buttons[#buttons + 1] = o end
end
local WINDOWS, WHISPER, GROUP = "Read quests, books and conversations aloud", "Read whispers aloud", "Read group chat aloud"
local SPEED, VOLUME = "Speed of the voice", "Volume of the voice (%)"
local voice, try = buttons[1], buttons[2]
check(controls[WINDOWS] and controls[WHISPER] and controls[GROUP] and controls[SPEED] and controls[VOLUME] and voice and try and bottom < -100, "seven controls, and the page grows")
check(controls[WINDOWS].checked and not controls[WHISPER].checked and controls[SPEED].value == 0 and controls[VOLUME].value == 100, "they show what is set")
check(#writes == 0 and #said == 0, "opening the page changes and says nothing")
controls[GROUP].checked = true
controls[GROUP].scripts.OnClick(controls[GROUP])
check(DCQOS.settings.interface.readGroup == true and listener.events.CHAT_MSG_RAID, "a box switches its texts on at once")
controls[SPEED].scripts.OnValueChanged(controls[SPEED], 2.8)
controls[SPEED].scripts.OnValueChanged(controls[SPEED], 3.1)
controls[VOLUME].scripts.OnValueChanged(controls[VOLUME], 42)
check(cvars.dcSpeechRate == "3" and cvars.dcSpeechVolume == "40" and #writes == 2, "the sliders write once per step")

check(voice.text == "One of the game's language", "no voice chosen")
voice.scripts.OnClick(voice)
voice.scripts.OnUpdate(voice)
check(cvars.dcSpeechVoice == "" and voice.scripts.OnUpdate, "the button waits for Windows")
voices = { "Zira", "Hedda" }
voice.scripts.OnUpdate(voice)
check(cvars.dcSpeechVoice == "Zira" and voice.text == "Zira" and not voice.scripts.OnUpdate and #said == 1, "the first voice, which speaks at once")
for _, name in ipairs({ "Hedda", "", "Zira" }) do
  voice.scripts.OnClick(voice) voice.scripts.OnUpdate(voice)
  check(cvars.dcSpeechVoice == name, "each click goes on: " .. name)
end
cvars.dcSpeechVoice = "A voice Windows no longer has"
voice.scripts.OnClick(voice) voice.scripts.OnUpdate(voice)
check(cvars.dcSpeechVoice == "Zira", "from an unknown voice to the first")
queue = {}
try.scripts.OnClick(try)
check(#queue == 1 and queue[1].text:find("Gtmage", 1, true), "the voice can be tried")

local seen, clash = {}, nil
for _, o in ipairs(made) do
  if (o.kind == "slider" or o.kind == "checkbox" or o.kind == "Button") and o.y then
    clash = clash or seen[o.y]
    seen[o.y] = true
  end
end
check(not clash, "no two controls at one height")

print(string.format("RESULT: %d passed, %d failed", pass, fail))
os.exit(fail == 0 and 0 or 1)
