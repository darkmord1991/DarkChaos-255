-- DC-MythicPlus/HinterlandBG.lua
-- Hinterland battleground: match and queue state from the server, joining and leaving the queue.
--
-- UI/HinterlandHUD.lua draws the match, the Hinterland panel of the Group Finder
-- (UI/GroupFinderFrame.lua) draws the queue, DC-Welcome reads both.

local namespace = _G.DCMythicPlusHUD or {}
_G.DCMythicPlusHUD = namespace

namespace.Hinterland = namespace.Hinterland or {}
local HL = namespace.Hinterland

local MODULE = "HLBG"
local BATTLEGROUND_NAME = "Hinterland BG"   -- its name in BattlemasterList.dbc

-- The battleground also runs on the cloned map 1412.
local MAP_IDS = { [1411] = true, [1412] = true }

-- Opcodes and status codes mirror src/server/scripts/DC/AddonExtension/dc_addon_hlbg.cpp and .h.
local CMSG_REQUEST_STATUS = 0x01
local CMSG_REQUEST_RESOURCES = 0x02
local CMSG_QUICK_QUEUE = 0x04
local CMSG_LEAVE_QUEUE = 0x05
local SMSG_STATUS = 0x10
local SMSG_RESOURCES = 0x11
local SMSG_QUEUE_UPDATE = 0x13
local SMSG_AFFIX_INFO = 0x17
local SMSG_MATCH_END = 0x18

local STATUS_NONE = 0
local STATUS_QUEUED = 1
local STATUS_WARMUP = 2

local MATCH_PHASE = { [2] = "WARMUP", [3] = "BATTLE", [4] = "ENDED" }
local PHASE_TEXT = {
    WARMUP = "Warmup - the battle starts soon",
    BATTLE = "Battle in progress",
    ENDED = "Battle finished",
}

-- State codes of the queue message. It describes the player's own battle only:
-- everybody else reads "waiting", even while a battle is running.
local QUEUE_STATE_INVITED = 0
local QUEUE_STATE_WAITING = 4

-- The server repeats the match status at least every 30 seconds.
local PRESENCE_SECONDS = 60
-- Seconds after arrival during which a zone text change is adopted rather than
-- treated as a departure (see StillInPresenceZone).
local ARRIVAL_GRACE = 5
-- The server counts whole seconds, so two messages about the same end differ a little.
local TIMER_GRACE = 2

-- Affix codes, names and effects mirror src/server/scripts/DC/HinterlandBG/hlbg_constants.h
-- (GetAffixName, GetAffixDescription). Keep both in step.
HL.AFFIXES = {
    [1]  = { name = "Sunlight",      effect = "Healing done increased by 15%." },
    [2]  = { name = "Clear Skies",   effect = "Damage done increased by 5%." },
    [3]  = { name = "Gentle Breeze", effect = "Movement speed increased by 12%." },
    [4]  = { name = "Storm",         effect = "Damage taken increased by 12%." },
    [5]  = { name = "Heavy Rain",    effect = "Movement speed reduced by 12%." },
    [6]  = { name = "Fog",           effect = "Creatures notice you from 8 yards closer." },
    [7]  = { name = "Warlords",      effect = "Faction bosses are worth double resources." },
    [8]  = { name = "Skirmish",      effect = "Killing NPCs drains no resources - players only." },
    [9]  = { name = "Bloodlust",     effect = "Player kills drain double resources." },
    [10] = { name = "Nightfall",     effect = "Night falls. Creatures notice you from 8 yards closer." },
}

HL.RULES_TEXT = "Each side starts with a pool of resources. Killing enemy players, their guards and "
    .. "above all their boss drains it. The side that runs out loses; when the time is up, "
    .. "the side with more left wins. Most matches have an affix that changes the fight."

-- affixes: list of affix codes, nil until the server named them (it never repeats them after a /reload).
HL.match = { status = STATUS_NONE, alliance = 0, horde = 0 }
HL.queue = { known = false, inQueue = false, invited = false, total = 0, alliance = 0, horde = 0,
    minPlayers = 0, waitSeconds = 0 }
HL.spectating = false

local match, queue = HL.match, HL.queue

local function Print(msg)
    if DEFAULT_CHAT_FRAME then
        DEFAULT_CHAT_FRAME:AddMessage("|cff32c4ffHinterland BG:|r " .. msg)
    end
end

local function Send(opcode)
    local DC = rawget(_G, "DCAddonProtocol")
    if not DC or type(DC.Send) ~= "function" then
        return false
    end

    DC:Send(MODULE, opcode)
    return true
end

local function RefreshHUD()
    if HL.RefreshHUD then
        HL:RefreshHUD()
    end
end

local function RefreshPanel()
    local finder = namespace.GroupFinder
    if finder and finder.UpdateHinterlandPanel then
        finder:UpdateHinterlandPanel()
    end
end

-- =====================================================================
-- Is the player on the battleground?
-- =====================================================================
-- The server adds a player to the battleground on the worldport ack, so the first
-- status arrives during the loading screen, while the zone text still names the zone
-- being left. The zone is therefore captured after the loading screen. Comparing the
-- client's zone text with itself works in every language and notices a departure
-- whose "status none" message got lost between two maps.

local inTransit = false
local presenceZone, presenceZonePending, arrivedAt

local function CurrentZone()
    return GetRealZoneText and GetRealZoneText() or ""
end

local function StillInPresenceZone()
    local current = CurrentZone()

    if presenceZonePending then
        if inTransit or current == "" then
            return true
        end

        presenceZone, presenceZonePending, arrivedAt = current, false, GetTime()
        return true
    end

    if not presenceZone or presenceZone == "" or current == "" or current == presenceZone then
        return true
    end

    -- The zone text can still name the previous zone at PLAYER_ENTERING_WORLD and
    -- switch on the ZONE_CHANGED_NEW_AREA that follows.
    if arrivedAt and GetTime() - arrivedAt < ARRIVAL_GRACE then
        presenceZone = current
        return true
    end

    return false
end

local function SetStatus(status, mapId)
    match.status = tonumber(status) or STATUS_NONE
    match.mapId = tonumber(mapId)
    match.statusAt = GetTime()

    if not MAP_IDS[match.mapId] then
        presenceZone, presenceZonePending, arrivedAt = nil, false, nil
    elseif inTransit then
        presenceZone, presenceZonePending = nil, true
    else
        presenceZone, presenceZonePending = CurrentZone(), false
    end
end

function HL:IsInTransit()
    return inTransit
end

-- True while the player fights in a match (warmup and the end screen included).
function HL:IsInMatch()
    return not self.spectating and match.statusAt ~= nil
        and GetTime() - match.statusAt < PRESENCE_SECONDS
        and match.status >= STATUS_WARMUP
        and MAP_IDS[match.mapId] == true
        and StillInPresenceZone()
end

-- =====================================================================
-- Reading the state
-- =====================================================================

function HL:IsInQueue()
    return queue.inQueue and not self:IsInMatch()
end

-- WARMUP, BATTLE or ENDED; nil outside a match.
function HL:GetPhase()
    return MATCH_PHASE[match.status]
end

function HL:GetStateText()
    if self:IsInMatch() then
        return PHASE_TEXT[self:GetPhase()]
    elseif not self:IsInQueue() then
        return "Not in the queue"
    end

    return queue.invited and "Your battle is ready to enter" or "Waiting for players"
end

function HL:GetTimeLeft()
    return match.endsAt and math.max(0, match.endsAt - GetTime()) or 0
end

-- "Storm, Fog", "None", or nil while the server has not named the affixes yet.
function HL:GetAffixText()
    if not match.affixes then
        return nil
    end

    local names = {}
    for _, code in ipairs(match.affixes) do
        local affix = self.AFFIXES[code]
        names[#names + 1] = affix and affix.name or ("Affix " .. code)
    end

    return #names > 0 and table.concat(names, ", ") or "None"
end

-- =====================================================================
-- Taking over what the server sends
-- =====================================================================

local function SetTimeLeft(seconds)
    seconds = tonumber(seconds) or 0
    local endsAt = seconds > 0 and GetTime() + seconds or nil

    -- Keep the countdown from jumping back a second with every message.
    if endsAt and match.endsAt and endsAt > match.endsAt and endsAt - match.endsAt < TIMER_GRACE then
        return
    end

    match.endsAt = endsAt
end

local function SetResources(alliance, horde, alliancePlayers, hordePlayers,
    alliancePlayerKills, hordePlayerKills, allianceNpcKills, hordeNpcKills)
    match.alliance = tonumber(alliance) or 0
    match.horde = tonumber(horde) or 0
    match.alliancePlayers = tonumber(alliancePlayers)
    match.hordePlayers = tonumber(hordePlayers)
    match.alliancePlayerKills = tonumber(alliancePlayerKills)
    match.hordePlayerKills = tonumber(hordePlayerKills)
    match.allianceNpcKills = tonumber(allianceNpcKills)
    match.hordeNpcKills = tonumber(hordeNpcKills)
end

-- Returns whether the set of affixes changed.
local function SetAffixes(...)
    local codes = {}
    for i = 1, select("#", ...) do
        local code = tonumber((select(i, ...))) or 0
        if code > 0 then
            codes[#codes + 1] = code
        end
    end

    local changed = table.concat(codes, ",") ~= table.concat(match.affixes or {}, ",")
    match.affixes = codes
    return changed
end

-- While the player watches a match its snapshots own HL.match: the server answers a
-- status request of a spectator with "not in a match".
local function OnStatus(status, mapId, timeLeft)
    status = tonumber(status) or STATUS_NONE
    if not HL.spectating then
        SetStatus(status, mapId)
        SetTimeLeft(timeLeft)
    end
    if status == STATUS_NONE or status == STATUS_QUEUED then
        queue.known = true
        queue.inQueue = status == STATUS_QUEUED
    end

    RefreshHUD()
    RefreshPanel()
end

local function OnResources(alliance, horde, _, _, ...)
    if not HL.spectating then
        SetResources(alliance, horde, ...)
        RefreshHUD()
    end
end

-- The second field, a place in the queue, is always 0: the server does not work one out.
local function OnQueueUpdate(queued, _, waitSeconds, total, alliance, horde, minPlayers, state)
    state = tonumber(state)
    queue.known = true
    -- The server keeps the slot of a player who is already in the battle.
    queue.inQueue = tonumber(queued) == 1 and (state == QUEUE_STATE_INVITED or state == QUEUE_STATE_WAITING)
    queue.invited = state == QUEUE_STATE_INVITED
    queue.waitSeconds = tonumber(waitSeconds) or 0
    queue.total = tonumber(total) or 0
    queue.alliance = tonumber(alliance) or 0
    queue.horde = tonumber(horde) or 0
    queue.minPlayers = tonumber(minPlayers) or 0
    RefreshPanel()
end

local function OnAffixes(first, second, third)
    if HL.spectating then
        return
    end

    if SetAffixes(first, second, third) and #match.affixes > 0 then
        Print((#match.affixes > 1 and "Affixes: " or "Affix: ") .. HL:GetAffixText())
    end

    RefreshHUD()
end

local function OnMatchEnd(victory, score, honor, _, tokens)
    honor, tokens = tonumber(honor) or 0, tonumber(tokens) or 0

    local result = "Defeat"
    if tonumber(victory) == 1 then
        result = "Victory!"
    elseif honor == 0 and match.alliance == match.horde then
        -- The message knows only victory or not; equal resources end in a draw.
        result = "Draw"
    end

    Print(string.format("%s Score: %d, Honor: %d%s", result, tonumber(score) or 0, honor,
        tokens > 0 and (", Tokens: " .. tokens) or ""))
end

-- A snapshot of a match the player only watches (UI/LiveRunsTab.lua receives it).
function HL:ApplySpectatorSnapshot(data)
    SetStatus(data.status, data.mapId)
    SetTimeLeft(data.timeRemaining)
    SetResources(data.A, data.H, data.APC, data.HPC, data.aPlayerKills, data.hPlayerKills,
        data.aNpcKills, data.hNpcKills)
    SetAffixes(data.affix, data.affix2, data.affix3)
    RefreshHUD()
end

function HL:SetSpectating(active)
    active = active and true or false
    if active == self.spectating then
        return
    end

    -- Neither the match before nor the one just watched may show through.
    self.spectating = active
    SetStatus(STATUS_NONE)
    match.affixes, match.endsAt = nil, nil
    RefreshHUD()
end

do
    local DC = rawget(_G, "DCAddonProtocol")
    if DC and type(DC.RegisterHandler) == "function" then
        DC:RegisterHandler(MODULE, SMSG_STATUS, OnStatus)
        DC:RegisterHandler(MODULE, SMSG_RESOURCES, OnResources)
        DC:RegisterHandler(MODULE, SMSG_QUEUE_UPDATE, OnQueueUpdate)
        DC:RegisterHandler(MODULE, SMSG_AFFIX_INFO, OnAffixes)
        DC:RegisterHandler(MODULE, SMSG_MATCH_END, OnMatchEnd)
    end
end

-- =====================================================================
-- Queue
-- =====================================================================

-- The server answers with the status and the queue message.
function HL:RequestStatus()
    return Send(CMSG_REQUEST_STATUS)
end

-- Join through the client's own battleground list; false when it does not offer the battleground.
local function JoinThroughBattlegroundList(asGroup)
    if not (JoinBattlefield and GetNumBattlegroundTypes and GetBattlegroundInfo and RequestBattlegroundInstanceInfo) then
        return false
    end

    for index = 1, GetNumBattlegroundTypes() do
        local name, canEnter = GetBattlegroundInfo(index)
        if name == BATTLEGROUND_NAME and canEnter then
            -- The request sets the battleground JoinBattlefield joins, so the
            -- PvP window's selection has to follow it.
            if PVPBattlegroundFrame then
                PVPBattlegroundFrame.selectedBG = index
            end
            RequestBattlegroundInstanceInfo(index)
            JoinBattlefield(0, asGroup and true or false)
            return true
        end
    end

    return false
end

function HL:JoinQueue(asGroup)
    return JoinThroughBattlegroundList(asGroup) or Send(CMSG_QUICK_QUEUE)
end

function HL:LeaveQueue()
    return Send(CMSG_LEAVE_QUEUE)
end

-- The client has no description for a custom battleground in its PvP window.
if type(PVPBattleground_UpdateInfo) == "function" then
    hooksecurefunc("PVPBattleground_UpdateInfo", function(index)
        index = tonumber(index) or (PVPBattlegroundFrame and PVPBattlegroundFrame.selectedBG)
        local description = _G.PVPBattlegroundFrameInfoScrollFrameChildFrameDescription
        if not index or not description or GetBattlegroundInfo(index) ~= BATTLEGROUND_NAME then
            return
        end

        if (description:GetText() or "") == "" then
            description:SetText(HL.RULES_TEXT)
        end
    end)
end

-- =====================================================================
-- World events
-- =====================================================================

-- The HUD used to be an addon of its own. An old copy left in the AddOns folder would draw a
-- second one: silence it for this session, take over its settings and switch it off.
local function RetireOldAddon()
    if not (IsAddOnLoaded and IsAddOnLoaded("DC-HinterlandBG")) then
        return
    end

    local old, oldSettings = rawget(_G, "HLBG"), rawget(_G, "DCHLBGDB")
    if type(old) == "table" then
        old.ShouldShowHUD = function() return false end
    end
    if _G.HLBG_ModernHUD then
        _G.HLBG_ModernHUD:Hide()
    end
    if type(oldSettings) == "table" and HL.ImportSettings then
        HL:ImportSettings(oldSettings)
    end

    DisableAddOn("DC-HinterlandBG")
    Print("The DC-HinterlandBG addon is part of DC-MythicPlus now and was switched off. "
        .. "You can delete its folder.")
end

local events = CreateFrame("Frame")
events:RegisterEvent("PLAYER_LOGIN")
events:RegisterEvent("PLAYER_LEAVING_WORLD")
events:RegisterEvent("PLAYER_ENTERING_WORLD")
events:RegisterEvent("ZONE_CHANGED_NEW_AREA")
events:SetScript("OnEvent", function(_, event)
    if event == "PLAYER_LOGIN" then
        RetireOldAddon()
        return
    end

    if event == "PLAYER_LEAVING_WORLD" then
        inTransit = true
    elseif event == "PLAYER_ENTERING_WORLD" then
        inTransit = false

        -- After a /reload in a match the next message can be half a minute away.
        local _, instanceType = IsInInstance()
        if instanceType == "pvp" and not HL:IsInMatch() then
            Send(CMSG_REQUEST_STATUS)
            Send(CMSG_REQUEST_RESOURCES)
        end
    end

    RefreshHUD()
end)
