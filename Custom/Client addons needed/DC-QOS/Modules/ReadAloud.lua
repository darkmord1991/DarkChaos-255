-- ============================================================
-- DC-QoS: Read aloud (quests, books, conversations, chat)
-- ============================================================
-- The voice is the DarkChaos client's (DarkChaos_Speech.cpp): it hands a text to a voice of Windows, on this PC. This
-- file chooses the texts and has the controls on the Interface page. Another client lacks the functions: no controls.
-- ============================================================

local addon = DCQOS

if type(DCSpeak) ~= "function" or type(GetCVar) ~= "function" then return end

-- ============================================================
-- Texts of windows: read when the window shows them, silent when it closes
-- ============================================================
local function QuestOffer()
    return (GetTitleText() or "") .. "\n" .. (GetQuestText() or "") .. "\n" .. (GetObjectiveText() or "")
end

local WINDOW_TEXTS = {
    GOSSIP_SHOW = { window = "gossip", text = function() return GetGossipText() end },
    QUEST_GREETING = { window = "quest", text = function() return GetGreetingText() end },
    QUEST_DETAIL = { window = "quest", text = QuestOffer },
    QUEST_PROGRESS = { window = "quest", text = function() return GetProgressText() end },
    QUEST_COMPLETE = { window = "quest", text = function() return GetRewardText() end },
    ITEM_TEXT_READY = { window = "book", text = function() return ItemTextGetText() end },
}

-- A conversation's window closes after the quest's has opened, so each silences only its own text
local WINDOW_CLOSED = { GOSSIP_CLOSED = "gossip", QUEST_FINISHED = "quest", ITEM_TEXT_CLOSED = "book" }

local reading = {}      -- window, text and number of the last window's text
local conversation      -- the last one's text
local questClosed = 0   -- when

local function StopWindow()
    if reading.number then DCStopSpeaking(reading.number) end
    if reading.window == "quest" then questClosed = GetTime() end
    reading.window, reading.text, reading.number = nil, nil, nil
end

local function ReadWindow(window, text)
    if not text or text == "" then return end
    -- Some windows tell their text twice
    if reading.window == window and reading.text == text and reading.number and DCIsSpeaking(reading.number) then return end
    StopWindow()
    reading.window, reading.text = window, text
    if window == "gossip" then
        -- Back from a quest in the conversation it came from: that was read already
        if text == conversation and GetTime() - questClosed < 2 then return end
        conversation = text
    end
    reading.number = DCSpeak(text, 1)
end

-- ============================================================
-- Chat: after what is being read
-- ============================================================
local WHISPERS = { CHAT_MSG_WHISPER = true, CHAT_MSG_BN_WHISPER = true }
local GROUP = {
    CHAT_MSG_PARTY = true, CHAT_MSG_PARTY_LEADER = true, CHAT_MSG_RAID = true, CHAT_MSG_RAID_LEADER = true,
    CHAT_MSG_RAID_WARNING = true, CHAT_MSG_BATTLEGROUND = true, CHAT_MSG_BATTLEGROUND_LEADER = true,
}

-- What the chat window hides (an addon's own messages, a filter for spam) is not read either
local function IsHidden(event, ...)
    local filters = ChatFrame_GetMessageEventFilters and ChatFrame_GetMessageEventFilters(event)
    for _, filter in ipairs(filters or {}) do
        local ok, hidden = pcall(filter, DEFAULT_CHAT_FRAME, event, ...)
        if ok and hidden then return true end
    end
    return false
end

local function ReadChat(event, ...)
    local text, author = ...
    if not text or text == "" or author == UnitName("player") or IsHidden(event, ...) then return end
    DCSpeak((author or "") .. (WHISPERS[event] and " whispers: " or ": ") .. text, 1)
end

-- ============================================================
-- Only what is switched on is listened to
-- ============================================================
local listener = CreateFrame("Frame")

local function Listen(events, on)
    for event in pairs(events) do
        if on then listener:RegisterEvent(event) else listener:UnregisterEvent(event) end
    end
end

local function Update()
    local settings = addon.settings and addon.settings.interface or {}
    Listen(WINDOW_TEXTS, settings.readWindows)
    Listen(WINDOW_CLOSED, settings.readWindows)
    Listen(WHISPERS, settings.readWhispers)
    Listen(GROUP, settings.readGroup)
    if not settings.readWindows then StopWindow() end
end

listener:SetScript("OnEvent", function(_, event, ...)
    if WINDOW_TEXTS[event] then
        ReadWindow(WINDOW_TEXTS[event].window, WINDOW_TEXTS[event].text())
    elseif WINDOW_CLOSED[event] then
        if reading.window == WINDOW_CLOSED[event] then StopWindow() end
    else
        ReadChat(event, ...)
    end
end)

-- Its settings are the Interface page's, which are there once the modules are enabled
addon:RegisterModule("ReadAloud", { displayName = "Read aloud", settingKey = "interface", OnEnable = Update })

-- ============================================================
-- The controls on the Interface page (Interface.lua)
-- ============================================================
local BOXES = {
    { setting = "readWindows", text = "Read quests, books and conversations aloud",
      tip = "What a quest giver, a book or a letter on the ground says, as soon as its window opens. Closing the window stops the voice." },
    { setting = "readWhispers", text = "Read whispers aloud", tip = "Who whispers, and what." },
    { setting = "readGroup", text = "Read group chat aloud", tip = "Party, raid and battleground chat of the others, with their names." },
}

local SLIDERS = {
    { cvar = "dcSpeechRate", text = "Speed of the voice", min = -10, max = 10, step = 1, low = "slow", high = "fast" },
    { cvar = "dcSpeechVolume", text = "Volume of the voice (%)", min = 0, max = 100, step = 5, low = "0", high = "100" },
}

local OWN_LANGUAGE = "One of the game's language"

local function AddTooltip(control, title, text)
    control:SetScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
        GameTooltip:SetText(title)
        GameTooltip:AddLine(text, 1, 1, 1, true)
        GameTooltip:Show()
    end)
    control:SetScript("OnLeave", function() GameTooltip:Hide() end)
end

local function SetClientVariable(name, value)
    pcall(SetCVar, name, value)
end

local function TryVoice()
    DCSpeak("Greetings, " .. (UnitName("player") or "") .. ". This is the voice that reads to you.")
end

-- Each click goes on to the next voice Windows has, and lets it speak
local function CreateVoiceButton(parent)
    local button = CreateFrame("Button", nil, parent, "UIPanelButtonTemplate")
    button:SetWidth(330)
    button:SetHeight(22)

    local function Show()
        local voice = GetCVar("dcSpeechVoice")
        button:SetText(voice and voice ~= "" and voice or OWN_LANGUAGE)
    end
    local function Next(voices)
        local now, place = GetCVar("dcSpeechVoice") or "", 0
        for index, voice in ipairs(voices) do
            if voice == now then place = index end
        end
        SetClientVariable("dcSpeechVoice", voices[place + 1] or "")
        Show()
        TryVoice()
    end

    button:SetScript("OnClick", function(self)
        -- The first question wakes the voices, which takes Windows a moment
        self:SetScript("OnUpdate", function()
            local voices = { DCGetSpeechVoices() }
            if #voices == 0 then return end
            self:SetScript("OnUpdate", nil)
            Next(voices)
        end)
    end)
    button:SetScript("OnHide", function(self) self:SetScript("OnUpdate", nil) end)
    button:SetScript("OnShow", Show)
    Show()
    return button
end

function addon:CreateReadAloudOptions(parent, yOffset)
    local header = parent:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    header:SetPoint("TOPLEFT", 16, yOffset)
    header:SetText("Read aloud")
    yOffset = yOffset - 25

    for _, info in ipairs(BOXES) do
        local box = self:CreateCheckbox(parent)
        box:SetPoint("TOPLEFT", 16, yOffset)
        box.Text:SetText(info.text)
        box:SetChecked(self.settings.interface[info.setting])
        box:SetScript("OnClick", function(control)
            addon:SetSetting("interface." .. info.setting, control:GetChecked() and true or false)
            Update()
        end)
        AddTooltip(box, info.text, info.tip)
        yOffset = yOffset - 25
    end
    yOffset = yOffset - 5

    local label = parent:CreateFontString(nil, "ARTWORK", "GameFontHighlight")
    label:SetPoint("TOPLEFT", 20, yOffset - 5)
    label:SetText("Voice")
    local voice = CreateVoiceButton(parent)
    voice:SetPoint("TOPLEFT", 70, yOffset)
    AddTooltip(voice, "Voice", "A click goes on to the next voice Windows has on this PC. More voices, also for other languages, come with Windows' own settings: Time and language, Speech.")
    yOffset = yOffset - 45

    for _, info in ipairs(SLIDERS) do
        local slider = self:CreateSlider(parent)
        slider:SetPoint("TOPLEFT", 16, yOffset)
        slider:SetWidth(220)
        slider:SetMinMaxValues(info.min, info.max)
        slider:SetValueStep(info.step)
        slider.Text:SetText(info.text)
        slider.Low:SetText(info.low)
        slider.High:SetText(info.high)
        slider:SetValue(tonumber(GetCVar(info.cvar)) or 0)
        slider:SetScript("OnValueChanged", function(control, value)
            -- The slider reports values between its steps while it is dragged
            local rounded = math.floor(value / info.step + 0.5) * info.step
            if control._dcqosLastValue == rounded then return end
            control._dcqosLastValue = rounded
            SetClientVariable(info.cvar, tostring(rounded))
        end)
        yOffset = yOffset - 50
    end

    local try = CreateFrame("Button", nil, parent, "UIPanelButtonTemplate")
    try:SetWidth(150)
    try:SetHeight(22)
    try:SetPoint("TOPLEFT", 16, yOffset + 10)
    try:SetText("Try the voice")
    try:SetScript("OnClick", TryVoice)

    return yOffset - 25
end
