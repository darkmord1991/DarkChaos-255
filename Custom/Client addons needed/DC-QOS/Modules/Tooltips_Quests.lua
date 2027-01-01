-- ============================================================
-- DC-QoS: Tooltips Module - the quests of an NPC, with level and name
-- ============================================================
-- Like Questie: the quests an NPC has for this character, and those it takes back. Which quests that are depends on
-- class, race, reputation, earlier quests and the day, so the server names them (feature "npc_quests" in
-- AddonExtension/dc_addon_qos.cpp). The first look asks, the lines follow a moment later.

local addon = DCQOS
local TT = addon.TooltipsNS

local FEATURE = "npc_quests"
local KEEP_SECONDS = 30             -- reputation and skills change without a quest event
local KEEP_NONE_SECONDS = 600       -- an NPC without any quest gets one only through a game event
local ANSWER_SECONDS = 5
local MAX_UNANSWERED = 3            -- then a pause, the server does not answer
local PAUSE_SECONDS = 60
local MAX_NPCS = 300

-- States of a quest, as the server numbers them
local STATE_TURN_IN, STATE_AVAILABLE = 1, 2

local ICON = "|TInterface\\AddOns\\DC-QOS\\Textures\\QuestFrame\\%s:14:14:0:0|t "
local INCOMPLETE_ICON = ICON:format("incompletequesticon")

-- QuestInfo.dbc id -> what follows the level, as in Questie: [80+] elite, [80D] dungeon
local TYPE_SUFFIX = {
    [1] = "+",
    [62] = "R",
    [81] = "D",
    [83] = "++",
    [85] = "H",
    [88] = "R",
    [89] = "R",
}

local lists = {}                    -- GUID -> { lines, text, at }
local count = 0
local noQuests = {}                 -- entry -> when the server said that this NPC has no quests at all
local staleAt = 0                   -- answers up to this moment are asked for again
local askedGuid, askedAt = nil, 0
local unanswered = 0
local unsupported = false           -- a server from before this feature
local registered = false

local function DescribeQuest(quest)
    local level = tonumber(quest.l) or 0
    local state = tonumber(quest.s)
    local recurring = tonumber(quest.r) == 1

    local icon = INCOMPLETE_ICON
    if state == STATE_TURN_IN then
        icon = ICON:format(recurring and "dailyactivequesticon" or "activequesticon")
    elseif state == STATE_AVAILABLE then
        icon = ICON:format(recurring and "dailyquesticon" or "availablequesticon")
    end

    local color = GetQuestDifficultyColor(level)
    return ("%s|cff%02x%02x%02x[%d%s] %s|r"):format(icon, math.floor(color.r * 255), math.floor(color.g * 255),
        math.floor(color.b * 255), level, TYPE_SUFFIX[tonumber(quest.y)] or "", tostring(quest.t or "Quest"))
end

-- { guid, none = 1 } or { guid, quests = { { l, t, s, y, r }, ... }, more = 1 }
local function OnQuests(data)
    if type(data) ~= "table" then
        return
    end
    unanswered = 0
    if data.error then
        unsupported = true
        return
    end

    local guid = data.guid
    if type(guid) ~= "string" then
        return
    end
    if data.none then
        local entry = TT.ParseNpcFromGuid(guid)
        if entry then
            noQuests[entry] = GetTime()
        end
    end

    local lines = {}
    if type(data.quests) == "table" then
        for _, quest in ipairs(data.quests) do
            lines[#lines + 1] = DescribeQuest(quest)
        end
        if data.more then
            lines[#lines + 1] = "|cff808080... and more|r"
        end
    end

    local old = lists[guid]
    if not old then
        count = count + 1
        if count > MAX_NPCS then
            wipe(lists)
            count = 1
        end
    end
    local text = table.concat(lines, "\n")
    lists[guid] = { lines = lines, text = text, at = GetTime() }

    -- The lines belong above the ones that are there already, so the tooltip is built again; only for news
    if text ~= (old and old.text or "") then
        local unit = GameTooltip:IsShown() and GameTooltip._dcqosRefreshUnit
        if unit and UnitGUID(unit) == guid then
            GameTooltip:SetUnit(unit)
        end
    end
end

local function Ask(guid)
    local protocol = addon.protocol
    if unsupported or not (protocol and protocol.connected) then
        return
    end

    local waited = GetTime() - askedAt
    if askedGuid == guid and unanswered > 0 and waited < ANSWER_SECONDS
        or unanswered >= MAX_UNANSWERED and waited < PAUSE_SECONDS then
        return
    end

    if not registered then
        registered = protocol:RegisterFeatureHandler(FEATURE, OnQuests)
    end
    askedGuid, askedAt = guid, GetTime()
    unanswered = unanswered + 1
    protocol:RequestFeature(FEATURE, { guid = guid })
end

function TT.AddNpcQuests(tooltip, unit)
    if addon.settings.tooltips.showNpcQuests == false or UnitIsPlayer(unit) or UnitPlayerControlled(unit)
        or UnitCanAttack("player", unit) then
        return
    end

    local guid = TT.NormalizeTooltipGuid(UnitGUID(unit))
    local entry = TT.ParseNpcFromGuid(guid)
    if not entry then
        return
    end
    local noneAt = noQuests[entry]
    if noneAt and GetTime() - noneAt < KEEP_NONE_SECONDS then
        return
    end

    -- An old answer stays in sight until the new one is there
    local known = lists[guid]
    if not known or known.at <= staleAt or GetTime() - known.at > KEEP_SECONDS then
        Ask(guid)
    end
    if known and tooltip._dcqosNpcQuestsGuid ~= guid then
        tooltip._dcqosNpcQuestsGuid = guid
        for _, line in ipairs(known.lines) do
            tooltip:AddLine(line)
        end
    end
end

local events = CreateFrame("Frame")
events:RegisterEvent("QUEST_LOG_UPDATE")
events:RegisterEvent("PLAYER_LEVEL_UP")
events:SetScript("OnEvent", function()
    staleAt = GetTime()
end)
