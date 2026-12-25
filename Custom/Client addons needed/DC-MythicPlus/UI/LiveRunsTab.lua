-- DC-MythicPlus/UI/LiveRunsTab.lua
-- Live runs of the Group Finder (list data and entry texts) and the spectator bar of a watched run

local addonName = "DC-MythicPlus"
local namespace = _G.DCMythicPlusHUD or {}
_G.DCMythicPlusHUD = namespace

local GF = namespace.GroupFinder
if not GF then return end

-- =====================================================================
-- Spectator Data
-- =====================================================================

local NATIVE_SPECTATOR_LIVE_CAPABILITY = 0x00040000
local NATIVE_SPECTATOR_LIVE_POLL_INTERVAL = 0.10
local lastNativeSpectatorRevision = 0
local nativeSpectatorPollFrame

local function ResolveRunsPayload(runs)
    if type(runs) == "string" then
        local DC = rawget(_G, "DCAddonProtocol")
        if DC and type(DC.DecodeJSON) == "function" then
            runs = DC:DecodeJSON(runs)
        end
    end

    if type(runs) == "table" and type(runs.runs) == "table" then
        runs = runs.runs
    end

    if type(runs) ~= "table" then
        return {}
    end

    if runs[1] == nil then
        local normalized = {}
        for _, entry in pairs(runs) do
            if type(entry) == "table" then
                table.insert(normalized, entry)
            end
        end
        runs = normalized
    end

    return runs
end

-- =====================================================================
-- Unified live list (Mythic+ runs, Hinterland BG matches, phased duels)
-- =====================================================================

GF.LIVE_SYSTEM_LABELS = { mplus = "Mythic+", hlbg = "Hinterland BG", duel = "Duel" }

-- A dungeon run without a keystone (the bots' Normal/Heroic runs) arrives in
-- the Mythic+ list with key level 0 and its instance difficulty; it is watched
-- through the same run-id start request.
GF.LIVE_DIFFICULTY_LABELS = { [0] = "Normal", [1] = "Heroic", [2] = "Mythic" }

function GF.IsKeylessLiveEntry(entry)
    if type(entry) ~= "table" or (entry.system or "mplus") ~= "mplus" or entry.difficulty == nil then
        return false
    end
    return math.floor(tonumber(entry.level or entry.keystoneLevel or entry.keyLevel) or 0) == 0
end

local function DifficultyLabel(difficulty)
    return GF.LIVE_DIFFICULTY_LABELS[math.floor(tonumber(difficulty) or 0)] or "Normal"
end

local function FormatClock(seconds)
    seconds = math.max(0, math.floor(tonumber(seconds) or 0))
    return string.format("%d:%02d", math.floor(seconds / 60), seconds % 60)
end

local function Percent(value, maximum)
    value, maximum = tonumber(value) or 0, tonumber(maximum) or 0
    if maximum <= 0 then
        return 0
    end
    return math.floor(value * 100 / maximum + 0.5)
end

-- One list from the server's Mythic+ "runs" and the other systems' "sessions".
-- Every entry carries `system` and `id`, the pair StartSpectateSession takes.
function GF:MergeLiveEntries(runs, sessions)
    local merged = {}

    for _, run in ipairs(ResolveRunsPayload(runs)) do
        if type(run) == "table" then
            run.system = run.system or "mplus"
            run.id = run.id or run.runId or run.instanceId
            table.insert(merged, run)
        end
    end

    for _, session in ipairs(ResolveRunsPayload(sessions)) do
        if type(session) == "table" and session.system then
            table.insert(merged, session)
        end
    end

    return merged
end

-- Entries of one system ("mplus", "hlbg", "duel"); "all" or nil keeps every entry.
function GF:FilterLiveEntries(entries, filter)
    if type(entries) ~= "table" then
        return {}
    end
    if not filter or filter == "all" then
        return entries
    end

    local filtered = {}
    for _, entry in ipairs(entries) do
        if (entry.system or "mplus") == filter then
            table.insert(filtered, entry)
        end
    end
    return filtered
end

-- Display text for a live-list entry: title, detail line, right-hand meta and
-- watcher count.
function GF.DescribeLiveEntry(entry)
    entry = type(entry) == "table" and entry or {}
    local watchers = math.floor(tonumber(entry.spectators) or 0)
    local watching = watchers > 0 and string.format("%d watching", watchers) or ""

    if entry.system == "hlbg" then
        local status = entry.status == "warmup" and "Warmup"
            or (FormatClock(entry.timeRemaining) .. " left")
        return entry.name or "Hinterland Battleground",
            string.format("|cff3fa9ffAlliance %d|r - |cffff4040Horde %d|r",
                math.floor(tonumber(entry.allianceResources) or 0),
                math.floor(tonumber(entry.hordeResources) or 0)),
            status, watching
    end

    if entry.system == "duel" then
        return "Duel",
            entry.name or string.format("%s vs %s", entry.player1Name or "?", entry.player2Name or "?"),
            FormatClock(entry.duration), watching
    end

    local level = math.floor(tonumber(entry.level or entry.keystoneLevel or entry.keyLevel) or 0)
    local timer = tostring(entry.timer or entry.elapsed or "")
    local meta
    if level > 0 then
        meta = string.format("+%d  %s", level, timer)
    elseif GF.IsKeylessLiveEntry(entry) then
        -- No countdown: the timer is the time since the run started.
        meta = string.format("%s  %s", DifficultyLabel(entry.difficulty), timer)
    else
        meta = timer ~= "" and timer or "Spectatable"
    end
    return entry.dungeon or entry.dungeonName or entry.name or "Live Run",
        entry.leader or entry.leaderName or "", meta, watching
end

-- What the spectator bar shows of a Mythic+ run.
local function NormalizeRunEntry(run)
    if type(run) ~= "table" then
        return nil
    end

    return {
        system = run.system or "mplus",
        dungeon = run.dungeon or run.dungeonName or (run.mapId and ("Map " .. tostring(run.mapId))) or "Unknown",
        level = tonumber(run.keyLevel or run.level) or 0,
        difficulty = run.difficulty ~= nil and tonumber(run.difficulty) or nil,
        timer = tostring(run.timer or run.elapsed or "--:--"),
        progress = tostring(run.progress or run.enemyProgress or "0%"),
        deaths = tonumber(run.deaths) or 0,
    }
end

local function HasCapabilityBit(mask, capability)
    mask = tonumber(mask) or 0
    capability = tonumber(capability) or 0

    if capability <= 0 then
        return false
    end

    if bit and bit.band then
        return bit.band(mask, capability) ~= 0
    end

    return (mask % (capability * 2)) >= capability
end

local function HasNativeSpectatorBridge()
    if type(RequestNativeSpectatorLiveSnapshot) ~= "function"
        or type(GetNativeSpectatorLiveSnapshot) ~= "function" then
        return false
    end

    local DC = rawget(_G, "DCAddonProtocol")
    if DC and type(DC.GetClientCapabilities) == "function" then
        local ok, capabilities = pcall(DC.GetClientCapabilities, DC)
        if ok then
            return HasCapabilityBit(capabilities,
                NATIVE_SPECTATOR_LIVE_CAPABILITY)
        end
    end

    return true
end

local function ShouldUseNativeSpectatorBridge()
    local DC = rawget(_G, "DCAddonProtocol")
    if not HasNativeSpectatorBridge() or not DC
        or type(DC.GetCapabilitySnapshot) ~= "function" then
        return false
    end

    local ok, snapshot = pcall(DC.GetCapabilitySnapshot, DC)
    if not ok or type(snapshot) ~= "table" or not snapshot.connected then
        return false
    end

    return HasCapabilityBit(snapshot.negotiatedCaps,
        NATIVE_SPECTATOR_LIVE_CAPABILITY)
end

local function DecodeNativeSpectatorPayload(payload)
    if type(payload) ~= "string" or payload == "" then
        return nil
    end

    local DC = rawget(_G, "DCAddonProtocol")
    if not DC or type(DC.DecodeJSON) ~= "function" then
        return nil
    end

    local ok, data = pcall(DC.DecodeJSON, DC, payload)
    if not ok or type(data) ~= "table" then
        return nil
    end

    return data
end

local function ConsumeNativeSpectatorSnapshot()
    if not GF._spectatorSessionActive or not ShouldUseNativeSpectatorBridge() then
        return false
    end

    local ok, revision, payload = pcall(GetNativeSpectatorLiveSnapshot)
    if not ok or revision == nil then
        return false
    end

    revision = tonumber(revision) or 0
    if revision <= 0 or revision == lastNativeSpectatorRevision then
        return false
    end

    lastNativeSpectatorRevision = revision

    local data = DecodeNativeSpectatorPayload(payload)
    if type(data) ~= "table" then
        return false
    end

    GF:UpdateSpectatorHUD(data)
    return true
end

local function EnsureNativeSpectatorPollFrame()
    if nativeSpectatorPollFrame then
        return
    end

    -- A DLL that pushes DC_NATIVE_DATA signals each new snapshot, so the poll
    -- below is then only a safety net (DCAddonProtocol:GetNativePollInterval).
    local protocol = rawget(_G, "DCAddonProtocol")
    local pushProtocol = protocol and type(protocol.OnNativeData) == "function"
        and type(protocol.GetNativePollInterval) == "function" and protocol or nil

    if pushProtocol then
        pushProtocol:OnNativeData("SPEC", ConsumeNativeSpectatorSnapshot)

        -- That once-a-second safety net rides DCAddonProtocol's own tick
        -- (ConsumeNativeSpectatorSnapshot returns at once outside a session).
        if type(pushProtocol.RegisterNativeSafetyPoll) == "function"
            and pushProtocol:RegisterNativeSafetyPoll(ConsumeNativeSpectatorSnapshot) then
            nativeSpectatorPollFrame = true
            return
        end
    end

    local interval = NATIVE_SPECTATOR_LIVE_POLL_INTERVAL
    if pushProtocol then
        interval = pushProtocol:GetNativePollInterval(interval)
    end

    -- Runs only during a session: WakeNativeSpectatorPoll shows it, and it
    -- hides itself once the session is over.
    nativeSpectatorPollFrame = CreateFrame("Frame")
    nativeSpectatorPollFrame.elapsed = 0
    nativeSpectatorPollFrame:SetScript("OnUpdate", function(self, elapsed)
        if not GF._spectatorSessionActive then
            self:Hide()
            return
        end

        self.elapsed = (self.elapsed or 0) + elapsed
        if self.elapsed < interval then
            return
        end

        self.elapsed = 0
        ConsumeNativeSpectatorSnapshot()
    end)
end

local function WakeNativeSpectatorPoll()
    if type(nativeSpectatorPollFrame) == "table" then
        nativeSpectatorPollFrame:Show()
    end
end

function GF:PopulateLiveRuns(runs, sessions)
    runs = self:MergeLiveEntries(runs, sessions)

    -- The Group Finder's Spectate tab renders from this cache.
    self.liveEntries = runs
    if self.RefreshSpectatePanel then
        self:RefreshSpectatePanel()
    end

    if self.compactMode and self.CompactPopulateLiveRuns then
        self:CompactPopulateLiveRuns(runs)
    end
end

function GF:RequestSpectate(runId, leader, system)
    runId = tonumber(runId) or 0
    system = system or "mplus"

    -- HLBG matches and duels go through the unified spectator start; an HLBG
    -- id of 0 lets the server pick the running match.
    if system ~= "mplus" then
        GF.Print(string.format("Requesting to watch: %s...", GF.LIVE_SYSTEM_LABELS[system] or system))
        local DC = rawget(_G, "DCAddonProtocol")
        if not DC then
            return
        end

        if DC.GroupFinder and type(DC.GroupFinder.StartSpectateSession) == "function" then
            DC.GroupFinder.StartSpectateSession(system, runId)
            return
        end

        local gfOps = DC.GroupFinderOpcodes or {}
        DC:Request("GRPF", gfOps.CMSG_START_SPECTATE or 0x25, { system = system, id = runId, runId = runId })
        return
    end

    if runId <= 0 then
        GF.Print("|cffff4444Error:|r Invalid run id for spectate request.")
        return
    end

    GF.Print(string.format("Requesting to spectate %s's run...", leader))
    local DC = rawget(_G, "DCAddonProtocol")
    if not DC then
        return
    end

    if DC.GroupFinder and type(DC.GroupFinder.StartSpectate) == "function" then
        DC.GroupFinder.StartSpectate(runId)
        return
    end

    local gfOps = DC.GroupFinderOpcodes or {}
    DC:Request("GRPF", gfOps.CMSG_START_SPECTATE or 0x25, { runId = runId })
end

-- =====================================================================
-- Spectator HUD (when watching a run)
-- =====================================================================

function GF:CreateSpectatorHUD()
    if self.spectatorHUD then return self.spectatorHUD end
    
    local hud = CreateFrame("Frame", "DCMythicPlusSpectatorHUD", UIParent)
    hud:SetSize(300, 120)
    hud:SetPoint("TOP", 0, -100)
    hud:SetMovable(true)
    hud:EnableMouse(true)
    hud:RegisterForDrag("LeftButton")
    hud:SetScript("OnDragStart", hud.StartMoving)
    hud:SetScript("OnDragStop", hud.StopMovingOrSizing)
    hud:Hide()
    
    hud.bg = hud:CreateTexture(nil, "BACKGROUND")
    hud.bg:SetAllPoints()
    hud.bg:SetColorTexture(0.05, 0.05, 0.1, 0.9)
    
    -- Spectator badge
    local badge = hud:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    badge:SetPoint("TOP", 0, -5)
    badge:SetText("|cffff9900[SPECTATING]|r")
    hud.badge = badge
    
    -- Run info
    hud.dungeonText = hud:CreateFontString(nil, "OVERLAY", "GameFontNormalLarge")
    hud.dungeonText:SetPoint("TOP", badge, "BOTTOM", 0, -5)
    hud.dungeonText:SetText("Dungeon +0")
    
    hud.timerText = hud:CreateFontString(nil, "OVERLAY", "GameFontHighlight")
    hud.timerText:SetPoint("TOP", hud.dungeonText, "BOTTOM", 0, -4)
    hud.timerText:SetText("Timer: 00:00")
    
    hud.progressText = hud:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    hud.progressText:SetPoint("TOP", hud.timerText, "BOTTOM", 0, -4)
    hud.progressText:SetText("Progress: 0%  |  Deaths: 0")
    
    -- Leave button
    local leaveBtn = CreateFrame("Button", nil, hud, "UIPanelButtonTemplate")
    leaveBtn:SetSize(80, 20)
    leaveBtn:SetPoint("BOTTOM", 0, 8)
    leaveBtn:SetText("Leave")
    leaveBtn:SetScript("OnClick", function()
        GF:LeaveSpectate()
    end)
    
    self.spectatorHUD = hud
    return hud
end

-- Fill the spectator bar from a live snapshot. The payload shape depends on the
-- system; a snapshot without "system" comes from a pre-unification server and
-- is a Mythic+ run.
function GF:ApplySpectatorHUDData(hud, data)
    local system = data.system or self._spectatorSystem or "mplus"
    hud.badge:SetText(string.format("|cffff9900[SPECTATING]|r %s", GF.LIVE_SYSTEM_LABELS[system] or ""))
    -- What the session strip calls the session when the system label is wrong
    -- for it (a run without a keystone is not "Mythic+").
    self._spectatorLabel = nil

    if system == "hlbg" then
        hud.dungeonText:SetText("Hinterland Battleground")
        -- Status 2 = warmup (see HinterlandBG.lua).
        if math.floor(tonumber(data.status) or 0) == 2 then
            hud.timerText:SetText("Warmup")
        else
            hud.timerText:SetText("Time left: " .. FormatClock(data.timeRemaining))
        end
        hud.progressText:SetText(string.format("|cff3fa9ffAlliance %d|r (%d)  -  |cffff4040Horde %d|r (%d)",
            math.floor(tonumber(data.A) or 0), math.floor(tonumber(data.APC) or 0),
            math.floor(tonumber(data.H) or 0), math.floor(tonumber(data.HPC) or 0)))
        return
    end

    if system == "duel" then
        hud.dungeonText:SetText(string.format("%s vs %s", data.player1Name or "?", data.player2Name or "?"))
        hud.timerText:SetText("Duration: " .. FormatClock(data.duration))
        hud.progressText:SetText(string.format("Health: %d%%  -  %d%%",
            Percent(data.player1Hp, data.player1MaxHp), Percent(data.player2Hp, data.player2MaxHp)))
        return
    end

    local normalized = NormalizeRunEntry(data) or {}
    if GF.IsKeylessLiveEntry(normalized) then
        self._spectatorLabel = "Dungeon"
        hud.badge:SetText("|cffff9900[SPECTATING]|r Dungeon")
        hud.dungeonText:SetText(string.format("%s |cff32c4ff%s|r", normalized.dungeon or "Unknown",
            DifficultyLabel(normalized.difficulty)))
        hud.timerText:SetText("Time: " .. (normalized.timer or "00:00"))
        hud.progressText:SetText("Progress: " .. (normalized.progress or "0%"))
        return
    end

    hud.dungeonText:SetText(string.format("%s |cff32c4ff+%d|r", normalized.dungeon or "Unknown", normalized.level or 0))
    hud.timerText:SetText("Timer: " .. (normalized.timer or "00:00"))
    hud.progressText:SetText(string.format("Progress: %s  |  Deaths: %d",
        normalized.progress or "0%", normalized.deaths or 0))
end

function GF:ShowSpectatorHUD(runData)
    self._spectatorSessionActive = true
    WakeNativeSpectatorPoll()

    local hud = self:CreateSpectatorHUD()
    if type(runData) == "table" then
        self:ApplySpectatorHUDData(hud, runData)
    end

    hud:Show()
end

function GF:UpdateSpectatorHUD(runData)
    if type(runData) ~= "table" then
        return
    end

    -- A payload names its system. Without a session here it comes from one that
    -- a /reload made this addon forget; the server went on sending it.
    if runData.system and not self._spectatorSessionActive then
        self:BeginSpectateSession(runData)
    end

    self:ShowSpectatorHUD(runData)
    if self._spectatorSystem == "hlbg" and namespace.Hinterland then
        namespace.Hinterland:ApplySpectatorSnapshot(runData)
    end
    if self.UpdateSpectateSession then
        self:UpdateSpectateSession()
    end
    -- Member positions (UI/SpectatorMap.lua, loaded after this file).
    if self.UpdateSpectatorMap then
        self:UpdateSpectatorMap(runData)
    end
end

function GF:BeginSpectateSession(data)
    data = type(data) == "table" and data or {}
    self._spectatorSessionActive = true
    self._spectatorSystem = data.system or "mplus"
    self._spectatorSessionId = tonumber(data.id or data.runId)
    if namespace.Hinterland then
        namespace.Hinterland:SetSpectating(self._spectatorSystem == "hlbg")
    end

    -- Show the bar straight away (with its Leave button); the first snapshot
    -- fills it in.
    local hud = self:CreateSpectatorHUD()
    hud.badge:SetText(string.format("|cffff9900[SPECTATING]|r %s",
        GF.LIVE_SYSTEM_LABELS[self._spectatorSystem] or ""))
    if data.dungeon or data.dungeonName then
        self:ApplySpectatorHUDData(hud, data)
    else
        hud.dungeonText:SetText(GF.LIVE_SYSTEM_LABELS[self._spectatorSystem] or "Spectating")
        hud.timerText:SetText("Joining...")
        hud.progressText:SetText("")
    end
    hud:Show()

    if ShouldUseNativeSpectatorBridge() then
        EnsureNativeSpectatorPollFrame()
        WakeNativeSpectatorPoll()
        lastNativeSpectatorRevision = 0
        pcall(RequestNativeSpectatorLiveSnapshot, "spectate-start")
    end

    if self.UpdateHinterlandPanel then
        self:UpdateHinterlandPanel()
    end
    if self.RefreshSpectatePanel then
        self:RefreshSpectatePanel()
    end
end

-- The native snapshot is read only during a session, so after a /reload ask for
-- one: the server answers only a player who is still spectating.
local function ResumeSpectateSession()
    if GF._spectatorSessionActive or not ShouldUseNativeSpectatorBridge() then
        return
    end

    local ok, before = pcall(GetNativeSpectatorLiveSnapshot)
    before = ok and tonumber(before) or 0
    pcall(RequestNativeSpectatorLiveSnapshot, "spectate-resume")
    C_Timer.After(2, function()
        local readOk, revision, payload = pcall(GetNativeSpectatorLiveSnapshot)
        if GF._spectatorSessionActive or not readOk or (tonumber(revision) or 0) <= 0 or tonumber(revision) == before then
            return
        end
        local data = DecodeNativeSpectatorPayload(payload)
        if data and data.system then
            GF:UpdateSpectatorHUD(data)
        end
    end)
end

do
    local resumeFrame = CreateFrame("Frame")
    resumeFrame:RegisterEvent("PLAYER_ENTERING_WORLD")
    resumeFrame:SetScript("OnEvent", function(self)
        self:UnregisterEvent("PLAYER_ENTERING_WORLD")
        C_Timer.After(5, ResumeSpectateSession)
    end)
end

function GF:EndSpectateSession()
    self._spectatorSessionActive = false
    self._spectatorSystem = nil
    self._spectatorSessionId = nil
    self._spectatorLabel = nil
    if namespace.Hinterland then
        namespace.Hinterland:SetSpectating(false)
    end

    if self.spectatorHUD then
        self.spectatorHUD:Hide()
    end
    if self.HideSpectatorMap then
        self:HideSpectatorMap()
    end

    if self.UpdateHinterlandPanel then
        self:UpdateHinterlandPanel()
    end
    if self.RefreshSpectatePanel then
        self:RefreshSpectatePanel()
    end
end

function GF:LeaveSpectate()
    GF.Print("Leaving spectator mode...")
    
    local DC = rawget(_G, "DCAddonProtocol")
    if DC then
        if DC.GroupFinder and type(DC.GroupFinder.StopSpectate) == "function" then
            DC.GroupFinder.StopSpectate()
        else
            local gfOps = DC.GroupFinderOpcodes or {}
            DC:Request("GRPF", gfOps.CMSG_STOP_SPECTATE or 0x26, {})
        end
    end
    
    self:EndSpectateSession()
end

GF.Print("Live runs and spectator module loaded")
