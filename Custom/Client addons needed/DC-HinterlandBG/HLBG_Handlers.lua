-- HLBG_Handlers.lua
local HLBG = _G.HLBG or {}; _G.HLBG = HLBG
-- Call an optional HLBG entry point.
--
-- The real hazard in a multi-file addon is load order: a function may not exist
-- yet, and that is worth guarding. A runtime error *inside* one is a bug and
-- must reach the error handler instead of being swallowed - blanket pcall here
-- is how several defects in this file survived unnoticed. pcall is kept only
-- where a failure is expected and handled (decoding untrusted payloads) or
-- where the callee is foreign code.
local function CallIfPresent(fn, ...)
    if type(fn) ~= 'function' then
        return false
    end

    fn(...)
    return true
end

-- Dev-mode test, previously spelled three different ways across this file.
local function IsDevMode()
    return ((HLBG and HLBG._devMode) or (DCHLBGDB and DCHLBGDB.devMode)) and true or false
end

-- Capture-gated debug log. Replaces the repeated
-- `pcall(function() if <capture or dev> then HLBG.DebugLog(k, v) end end)`.
local function CaptureLog(kind, data)
    if not (HLBG._captureIncoming or IsDevMode()) then
        return
    end

    CallIfPresent(HLBG.DebugLog, kind, data)
end
-- Shared live resources state. Initialize to avoid nil indexing when STATUS
-- messages arrive. Kept on HLBG rather than as a bare global - `RES = RES or {}`
-- published a three-letter name into _G for every addon in the session.
HLBG.RES = HLBG.RES or {}
local RES = HLBG.RES
local NATIVE_HLBG_LIVE_CAPABILITY = 0x00020000
local NATIVE_HLBG_LIVE_POLL_INTERVAL = 0.20
local NATIVE_HLBG_LIVE_REQUEST_INTERVAL = 3.00
local lastNativeHLBGLiveRevision = 0
local lastNativeHLBGLiveRequestAt = 0
local nativeHLBGLivePollFrame = nil
local nativeHLBGLiveWasViewActive = false

local function HasCapabilityBit(mask, capability)
    mask = tonumber(mask) or 0
    capability = tonumber(capability) or 0
    if capability <= 0 then return false end
    if bit and bit.band then
        return bit.band(mask, capability) ~= 0
    end
    return (mask % (capability * 2)) >= capability
end

local function GetHLBGProtocol()
    return rawget(_G, 'DCAddonProtocol')
end

local function GetHLBGProtocolCapabilitySnapshot()
    local protocol = GetHLBGProtocol()
    if not protocol or type(protocol.GetCapabilitySnapshot) ~= 'function' then
        return nil
    end

    local ok, snapshot = pcall(protocol.GetCapabilitySnapshot, protocol)
    if not ok or type(snapshot) ~= 'table' then
        return nil
    end

    return snapshot
end

local function HasNativeHLBGLiveBridge()
    if type(rawget(_G, 'RequestNativeHLBGLiveSnapshot')) ~= 'function'
        or type(rawget(_G, 'GetNativeHLBGLiveSnapshot')) ~= 'function' then
        return false
    end

    local protocol = GetHLBGProtocol()
    if protocol and type(protocol.GetClientCapabilities) == 'function' then
        local ok, capabilities = pcall(protocol.GetClientCapabilities, protocol)
        capabilities = ok and tonumber(capabilities) or 0
        if capabilities > 0 then
            return HasCapabilityBit(capabilities, NATIVE_HLBG_LIVE_CAPABILITY)
        end
    end

    return true
end

local function ShouldUseNativeHLBGLiveBridge()
    local snapshot = GetHLBGProtocolCapabilitySnapshot()
    if not snapshot or not snapshot.connected then
        return false
    end

    return HasNativeHLBGLiveBridge()
        and HasCapabilityBit(snapshot.negotiatedCaps,
            NATIVE_HLBG_LIVE_CAPABILITY)
end

local function TryDecodeHLBGJson(payload)
    if type(payload) == 'table' then
        return payload
    end

    if type(payload) ~= 'string' or payload == '' then
        return nil
    end

    local protocol = GetHLBGProtocol()
    if protocol and type(protocol.DecodeJSON) == 'function' then
        local ok, decoded = pcall(protocol.DecodeJSON, protocol, payload)
        if ok and type(decoded) == 'table' then
            return decoded
        end
    end

    if type(HLBG.tryDecodeJson) == 'function' then
        local ok, decoded = pcall(HLBG.tryDecodeJson, payload)
        if ok and type(decoded) == 'table' then
            return decoded
        end
    end

    if type(HLBG.json_decode) == 'function' then
        local ok, decoded = pcall(HLBG.json_decode, payload)
        if ok and type(decoded) == 'table' then
            return decoded
        end
    end

    if type(json_decode) == 'function' then
        local ok, decoded = pcall(json_decode, payload)
        if ok and type(decoded) == 'table' then
            return decoded
        end
    end

    return nil
end

local function NormalizeNativeHLBGLiveRows(rows)
    if type(rows) ~= 'table' then
        return {}
    end

    local normalized = {}
    for index, row in ipairs(rows) do
        if type(row) == 'table' then
            normalized[#normalized + 1] = {
                id = row.id or index,
                ts = row.ts or '',
                name = row.name or '',
                team = row.team or '',
                score = tonumber(row.score or 0) or 0,
                hk = tonumber(row.hk or 0) or 0,
                class = tonumber(row.class or row.classId or 0) or 0,
                sub = tonumber(row.sub or row.subgroup or 0) or 0,
            }
        end
    end

    return normalized
end

local function GetTypedNativeHLBGQueueSnapshot()
    local getter = rawget(_G, 'GetNativeHLBGQueueSnapshot')
    if type(getter) ~= 'function' then
        return nil
    end

    local ok, snapshot = pcall(getter)
    if not ok or type(snapshot) ~= 'table' then
        return nil
    end

    return snapshot
end

local function ApplyNativeHLBGQueueSnapshot(decoded)
    if type(HLBG.HandleQueueStatusRaw) ~= 'function' then
        return false
    end

    decoded = type(decoded) == 'table' and decoded or {}

    local typedSnapshot = GetTypedNativeHLBGQueueSnapshot()
    if type(typedSnapshot) ~= 'table' and next(decoded) == nil then
        return false
    end

    local queueSource = type(typedSnapshot) == 'table' and typedSnapshot
        or decoded
    local queueStatus = queueSource.queueStatus or decoded.queueStatus
    local position = queueSource.position or decoded.position
        or decoded.queuePosition or decoded.pos
    local estimatedTime = queueSource.estimatedTime or decoded.estimatedTime
        or decoded.waitTime or decoded.estWait
    local totalQueued = queueSource.totalQueued or decoded.totalQueued
        or decoded.total or decoded.queueTotal
    local allianceQueued = queueSource.allianceQueued
        or decoded.allianceQueued or decoded.alliance or decoded.aQueued
    local hordeQueued = queueSource.hordeQueued or decoded.hordeQueued
        or decoded.horde or decoded.hQueued
    local minPlayers = queueSource.minPlayers or decoded.minPlayers
        or decoded.minPlayersToStart
    local queueState = queueSource.queueState or decoded.queueState
        or decoded.battleState or decoded.bgState

    if queueStatus == nil and position == nil and estimatedTime == nil
        and totalQueued == nil and allianceQueued == nil
        and hordeQueued == nil and minPlayers == nil
        and queueState == nil then
        return false
    end

    if type(typedSnapshot) == 'table' then
        HLBG._lastNativeQueueSnapshot = typedSnapshot
        HLBG._lastNativeRequestReason = typedSnapshot.requestReason
        HLBG._lastNativeRequestToken = typedSnapshot.requestToken
    end

    CallIfPresent(HLBG.HandleQueueStatusRaw,
        queueStatus,
        position,
        estimatedTime,
        totalQueued,
        allianceQueued,
        hordeQueued,
        minPlayers,
        queueState)
    return true
end

local function ApplyNativeHLBGLiveSnapshot(payload)
    local decoded = TryDecodeHLBGJson(payload)
    if type(decoded) ~= 'table' then
        return false
    end

    RES = RES or {}
    HLBG._lastStatus = HLBG._lastStatus or {}

    RES.A = tonumber(decoded.A or decoded.alliance or RES.A or 0) or 0
    RES.H = tonumber(decoded.H or decoded.horde or RES.H or 0) or 0

    HLBG._lastStatus.A = RES.A
    HLBG._lastStatus.H = RES.H
    HLBG._lastStatus.allianceResources = RES.A
    HLBG._lastStatus.hordeResources = RES.H
    HLBG._lastStatus.matchStart = tonumber(decoded.matchStart or 0) or 0

    local statusValue = decoded.status or decoded.hlbgStatus or decoded.state
    local mapId = tonumber(decoded.mapId or decoded.map)
    local timeRemaining = tonumber(decoded.timeRemaining or decoded.duration
        or decoded.elapsed)

    if statusValue ~= nil then
        HLBG._lastStatus.status = tonumber(statusValue) or statusValue
    end
    if mapId ~= nil then
        HLBG._lastStatus.mapId = mapId
    end
    if timeRemaining ~= nil then
        RES.END = timeRemaining
        HLBG.SetStatusDuration(timeRemaining)
        HLBG._lastStatus.timeRemaining = timeRemaining
    end

    local alliancePlayers = tonumber(decoded.APC or decoded.alliancePlayers
        or decoded.APlayers or decoded.AllyCount)
    local hordePlayers = tonumber(decoded.HPC or decoded.hordePlayers
        or decoded.HPlayers or decoded.HordeCount)

    if alliancePlayers ~= nil then
        RES.APC = alliancePlayers
        HLBG._lastStatus.APC = alliancePlayers
        HLBG._lastStatus.APlayers = alliancePlayers
        HLBG._lastStatus.AllyCount = alliancePlayers
    end
    if hordePlayers ~= nil then
        RES.HPC = hordePlayers
        HLBG._lastStatus.HPC = hordePlayers
        HLBG._lastStatus.HPlayers = hordePlayers
        HLBG._lastStatus.HordeCount = hordePlayers
    end

    HLBG._lastStatus.allianceBases = tonumber(decoded.aBases
        or decoded.allianceBases or 0) or 0
    HLBG._lastStatus.hordeBases = tonumber(decoded.hBases
        or decoded.hordeBases or 0) or 0

    local alliancePlayerKills = tonumber(decoded.aPlayerKills
        or decoded.aKills or decoded.alliancePlayerKills or 0) or 0
    local hordePlayerKills = tonumber(decoded.hPlayerKills
        or decoded.hKills or decoded.hordePlayerKills or 0) or 0

    HLBG._lastStatus.allianceKills = alliancePlayerKills
    HLBG._lastStatus.hordeKills = hordePlayerKills
    HLBG._lastStatus.alliancePlayerKills = alliancePlayerKills
    HLBG._lastStatus.hordePlayerKills = hordePlayerKills
    HLBG._lastStatus.allianceNpcKills = tonumber(decoded.aNpcKills
        or decoded.allianceNpcKills or 0) or 0
    HLBG._lastStatus.hordeNpcKills = tonumber(decoded.hNpcKills
        or decoded.hordeNpcKills or 0) or 0

    local affixValue = tonumber(decoded.affix or decoded.affixId
        or decoded.affixCode)
    if affixValue and affixValue > 0 then
        HLBG._lastStatus.affix = affixValue
    end

    if type(decoded.affixText) == 'string' and decoded.affixText ~= '' then
        HLBG._affixText = decoded.affixText
    elseif affixValue and affixValue > 0 then
        if type(HLBG.GetAffixName) == 'function' then
            local ok, affixName = pcall(HLBG.GetAffixName, affixValue)
            if ok and type(affixName) == 'string' and affixName ~= '' then
                HLBG._affixText = affixName
            else
                HLBG._affixText = tostring(affixValue)
            end
        else
            HLBG._affixText = tostring(affixValue)
        end
    end

    if type(HLBG.TrackStatusSignal) == 'function' then
        CallIfPresent(HLBG.TrackStatusSignal, HLBG._lastStatus.status,
            HLBG._lastStatus.mapId)
    end

    HLBG._lastStatusTime = GetTime()
    ApplyNativeHLBGQueueSnapshot(decoded)

    local rows = NormalizeNativeHLBGLiveRows(decoded.players or decoded.rows
        or decoded.liveRows)
    if type(HLBG.Live) == 'function' then
        CallIfPresent(HLBG.Live, rows)
    end
    if type(HLBG.UpdateHUD) == 'function' then
        CallIfPresent(HLBG.UpdateHUD)
    end

    return true
end

local function ConsumeNativeHLBGLiveSnapshot()
    if not ShouldUseNativeHLBGLiveBridge() then
        return false
    end

    local getter = rawget(_G, 'GetNativeHLBGLiveSnapshot')
    if type(getter) ~= 'function' then
        return false
    end

    local ok, revision, payload = pcall(getter)
    if not ok or revision == nil then
        return false
    end

    revision = tonumber(revision) or 0
    if revision <= 0 or revision == lastNativeHLBGLiveRevision then
        return false
    end

    lastNativeHLBGLiveRevision = revision
    return ApplyNativeHLBGLiveSnapshot(payload)
end

local function IsNativeHLBGLiveViewActive()
    if not ShouldUseNativeHLBGLiveBridge() then
        return false
    end

    if not (HLBG.UI and HLBG.UI.Frame and HLBG.UI.Frame.IsShown
        and HLBG.UI.Frame:IsShown()) then
        return false
    end

    return tonumber(DCHLBGDB and DCHLBGDB.lastInnerTab or 0) == 2
end

local function SendNativeHLBGLiveSnapshotRequest(reason, bypassCooldown)
    local requestFn = rawget(_G, 'RequestNativeHLBGLiveSnapshot')
    if type(requestFn) ~= 'function' or not ShouldUseNativeHLBGLiveBridge() then
        return false
    end

    local now = (type(GetTime) == 'function' and GetTime()) or 0
    if not bypassCooldown and now > 0 and lastNativeHLBGLiveRequestAt > 0
        and (now - lastNativeHLBGLiveRequestAt) < 1.0 then
        return false
    end

    if now > 0 then
        lastNativeHLBGLiveRequestAt = now
    end

    local ok = pcall(requestFn, reason or 'client')
    return ok
end

function HLBG.RequestLiveSnapshot(reason, bypassCooldown)
    return SendNativeHLBGLiveSnapshotRequest(reason, bypassCooldown)
end

local function RequestNativeHLBGLiveSnapshotForUi(reason)
    if not IsNativeHLBGLiveViewActive() then
        return false
    end

    if SendNativeHLBGLiveSnapshotRequest(reason, false) then
        return true
    end

    local now = (type(GetTime) == 'function' and GetTime()) or 0
    return now > 0 and lastNativeHLBGLiveRequestAt > 0
        and (now - lastNativeHLBGLiveRequestAt) < 1.0
end

local function EnsureNativeHLBGLivePollFrame()
    if nativeHLBGLivePollFrame then
        return
    end

    nativeHLBGLivePollFrame = CreateFrame('Frame')
    nativeHLBGLivePollFrame.elapsed = 0
    nativeHLBGLivePollFrame.requestElapsed = 0
    -- Everything below runs on the poll tick, not per frame. This handler is
    -- installed at load and never stops, so the view check used to run ~60x a
    -- second for the whole session even for players who never open HLBG.
    nativeHLBGLivePollFrame:SetScript('OnUpdate', function(self, elapsed)
        self.elapsed = (self.elapsed or 0) + elapsed
        if self.elapsed < NATIVE_HLBG_LIVE_POLL_INTERVAL then
            return
        end

        self.requestElapsed = (self.requestElapsed or 0) + self.elapsed
        self.elapsed = 0

        local viewActive = IsNativeHLBGLiveViewActive()

        -- Revision poll, not a queue drain: the native side keeps only the
        -- latest snapshot, so skipping it while the view is closed cannot fall
        -- behind. Opening the view re-reads the newest revision on this tick.
        if viewActive then
            ConsumeNativeHLBGLiveSnapshot()
        end

        if viewActive and not nativeHLBGLiveWasViewActive then
            SendNativeHLBGLiveSnapshotRequest('view_active', true)
            self.requestElapsed = 0
        elseif viewActive and self.requestElapsed >= NATIVE_HLBG_LIVE_REQUEST_INTERVAL then
            self.requestElapsed = 0
            SendNativeHLBGLiveSnapshotRequest('ui_poll', true)
        elseif not viewActive then
            self.requestElapsed = 0
        end

        nativeHLBGLiveWasViewActive = viewActive
    end)
    -- Going idle is the view closing, as a tick would have recorded it: the
    -- next open re-requests at once.
    nativeHLBGLivePollFrame:SetScript('OnHide', function(self)
        self.requestElapsed = 0
        nativeHLBGLiveWasViewActive = false
    end)

    -- A DLL that pushes DC_NATIVE_DATA signals each new snapshot, so an open
    -- view takes it at once. The tick above keeps its cadence: it also notices
    -- the view opening and re-requests while it stays open.
    local protocol = rawget(_G, 'DCAddonProtocol')
    if protocol and type(protocol.OnNativeData) == 'function' then
        protocol:OnNativeData('HLBG', function()
            if IsNativeHLBGLiveViewActive() then
                ConsumeNativeHLBGLiveSnapshot()
            end
        end)
    end
end

-- The view can only be active while the HLBG window is visible, so the poll
-- driver above runs only then; it used to tick on every frame of the session,
-- for players who never open the window as well.
local function SyncNativeHLBGLivePollDriver()
    local driver = nativeHLBGLivePollFrame
    if not driver then
        return
    end

    local view = HLBG.UI and HLBG.UI.Frame
    if view and view.IsVisible and view:IsVisible() then
        driver:Show()
    else
        driver:Hide()
    end
end

local function WatchNativeHLBGLiveView(view)
    if not view or view._dcNativeLiveWatched or type(view.HookScript) ~= 'function' then
        return
    end

    view._dcNativeLiveWatched = true
    view:HookScript('OnShow', SyncNativeHLBGLivePollDriver)
    view:HookScript('OnHide', SyncNativeHLBGLivePollDriver)
end

EnsureNativeHLBGLivePollFrame()
WatchNativeHLBGLiveView(HLBG.UI and HLBG.UI.Frame)
SyncNativeHLBGLivePollDriver()

-- ---------------------------------------------------------------------------
-- Spectating a match (unified spectator core)
-- ---------------------------------------------------------------------------
-- Sessions run over the Group Finder opcodes shared by every spectatable
-- system: start/stop requests (GRPF 0x25/0x26), SMSG_SPECTATE_STARTED/ENDED
-- (0x48/0x49), and live data as the native spectator snapshot or GRPF 0x45.
-- An HLBG session's data is the same JSON the native HLBG live snapshot
-- carries, so it feeds ApplyNativeHLBGLiveSnapshot and the existing HUD.
-- DC-MythicPlus draws its own spectator bar from the same messages; the
-- protocol keeps every registered handler, so both addons see them.
local NATIVE_SPECTATOR_LIVE_CAPABILITY = 0x00040000
local SPECTATOR_POLL_INTERVAL = 0.25
local GRPF_CMSG_START_SPECTATE = 0x25
local GRPF_CMSG_STOP_SPECTATE = 0x26
local GRPF_SMSG_SPECTATE_DATA = 0x45
local GRPF_SMSG_SPECTATE_STARTED = 0x48
local GRPF_SMSG_SPECTATE_ENDED = 0x49
local lastNativeSpectatorRevision = 0
local spectatorPollFrame = nil

HLBG._spectating = HLBG._spectating or false

local function ShouldUseNativeSpectatorBridge()
    if type(rawget(_G, 'GetNativeSpectatorLiveSnapshot')) ~= 'function' then
        return false
    end

    local snapshot = GetHLBGProtocolCapabilitySnapshot()
    return snapshot ~= nil and snapshot.connected
        and HasCapabilityBit(snapshot.negotiatedCaps, NATIVE_SPECTATOR_LIVE_CAPABILITY)
end

local function ApplySpectatorPayload(payload)
    local decoded = TryDecodeHLBGJson(payload)
    if type(decoded) ~= 'table' or decoded.system ~= 'hlbg' then
        return false
    end

    return ApplyNativeHLBGLiveSnapshot(decoded)
end

local function ConsumeSpectatorSnapshot()
    if not HLBG._spectating or not ShouldUseNativeSpectatorBridge() then
        return
    end

    -- Revision poll: the native side keeps only the latest snapshot.
    local ok, revision, payload = pcall(rawget(_G, 'GetNativeSpectatorLiveSnapshot'))
    revision = ok and tonumber(revision) or 0
    if revision <= 0 or revision == lastNativeSpectatorRevision then
        return
    end

    lastNativeSpectatorRevision = revision
    ApplySpectatorPayload(payload)
end

local function EnsureSpectatorPollFrame()
    if spectatorPollFrame then
        return
    end

    -- A DLL that pushes DC_NATIVE_DATA signals each new snapshot, so the poll
    -- below is then only a safety net (DCAddonProtocol:GetNativePollInterval).
    local protocol = rawget(_G, 'DCAddonProtocol')
    local pushProtocol = protocol and type(protocol.OnNativeData) == 'function'
        and type(protocol.GetNativePollInterval) == 'function' and protocol or nil

    if pushProtocol then
        pushProtocol:OnNativeData('SPEC', ConsumeSpectatorSnapshot)

        -- That once-a-second safety net rides DCAddonProtocol's own tick
        -- (ConsumeSpectatorSnapshot returns at once outside a session).
        if type(pushProtocol.RegisterNativeSafetyPoll) == 'function'
            and pushProtocol:RegisterNativeSafetyPoll(ConsumeSpectatorSnapshot) then
            spectatorPollFrame = true
            return
        end
    end

    local interval = SPECTATOR_POLL_INTERVAL
    if pushProtocol then
        interval = pushProtocol:GetNativePollInterval(interval)
    end

    -- Runs only during a session: SetSpectating shows it, and it hides itself
    -- once the session is over.
    spectatorPollFrame = CreateFrame('Frame')
    spectatorPollFrame.elapsed = 0
    spectatorPollFrame:SetScript('OnUpdate', function(self, elapsed)
        if not HLBG._spectating then
            self:Hide()
            return
        end

        self.elapsed = (self.elapsed or 0) + elapsed
        if self.elapsed < interval then
            return
        end
        self.elapsed = 0

        ConsumeSpectatorSnapshot()
    end)
end

local function RequestSpectatorOpcode(opcode, payload)
    local protocol = GetHLBGProtocol()
    if not protocol or type(protocol.Request) ~= 'function' then
        return false
    end

    protocol:Request('GRPF', opcode, payload)
    return true
end

local function SetSpectating(active)
    HLBG._spectating = active and true or false
    lastNativeSpectatorRevision = 0
    if active and type(spectatorPollFrame) == 'table' then
        spectatorPollFrame:Show()
    end
    CallIfPresent(HLBG.UpdateHUDVisibility)
    CallIfPresent(HLBG.UpdateSpectateButton)
end

-- Watch a running match without joining it; instanceId 0 (or nil) lets the
-- server pick the match in progress.
function HLBG.StartSpectating(instanceId)
    local id = tonumber(instanceId) or 0
    return RequestSpectatorOpcode(GRPF_CMSG_START_SPECTATE, { system = 'hlbg', id = id, runId = id })
end

function HLBG.StopSpectating()
    return RequestSpectatorOpcode(GRPF_CMSG_STOP_SPECTATE, {})
end

function HLBG.ToggleSpectating()
    if HLBG._spectating then
        return HLBG.StopSpectating()
    end

    return HLBG.StartSpectating(0)
end

function HLBG.OnSpectateStarted(data)
    if type(data) ~= 'table' or data.system ~= 'hlbg' then
        return
    end

    SetSpectating(true)
    EnsureSpectatorPollFrame()

    local requestFn = rawget(_G, 'RequestNativeSpectatorLiveSnapshot')
    if ShouldUseNativeSpectatorBridge() and type(requestFn) == 'function' then
        pcall(requestFn, 'hlbg-spectate')
    end
end

function HLBG.OnSpectateEnded(data)
    if not HLBG._spectating then
        return
    end

    -- An end message for another system's session is not ours to act on.
    if type(data) == 'table' and data.system and data.system ~= 'hlbg' then
        return
    end

    SetSpectating(false)
end

function HLBG.OnSpectateData(data)
    local decoded = TryDecodeHLBGJson(data)
    if type(decoded) ~= 'table' or decoded.system ~= 'hlbg' then
        return
    end

    -- A /reload forgets the session here, but the server keeps sending it.
    if not HLBG._spectating then
        HLBG.OnSpectateStarted(decoded)
    end
    ApplySpectatorPayload(decoded)
end

-- The native snapshot is polled only during a session, so after a /reload ask
-- for one: the server answers only a player who is still spectating.
local function ResumeSpectating()
    local requestFn = rawget(_G, 'RequestNativeSpectatorLiveSnapshot')
    if HLBG._spectating or type(requestFn) ~= 'function' or not ShouldUseNativeSpectatorBridge() then
        return
    end

    local ok, before = pcall(rawget(_G, 'GetNativeSpectatorLiveSnapshot'))
    before = ok and tonumber(before) or 0
    pcall(requestFn, 'hlbg-resume')
    HLBG.After(2, function()
        local readOk, revision, payload = pcall(rawget(_G, 'GetNativeSpectatorLiveSnapshot'))
        if not HLBG._spectating and readOk and (tonumber(revision) or 0) > 0 and tonumber(revision) ~= before then
            HLBG.OnSpectateData(payload)
        end
    end)
end

do
    local resumeFrame = CreateFrame('Frame')
    resumeFrame:RegisterEvent('PLAYER_ENTERING_WORLD')
    resumeFrame:SetScript('OnEvent', function(self)
        self:UnregisterEvent('PLAYER_ENTERING_WORLD')
        HLBG.After(5, ResumeSpectating)
    end)

    local protocol = GetHLBGProtocol()
    if protocol and type(protocol.RegisterHandler) == 'function' then
        protocol:RegisterHandler('GRPF', GRPF_SMSG_SPECTATE_STARTED, function(data)
            HLBG.OnSpectateStarted(data)
        end)
        protocol:RegisterHandler('GRPF', GRPF_SMSG_SPECTATE_ENDED, function(data)
            HLBG.OnSpectateEnded(data)
        end)
        protocol:RegisterHandler('GRPF', GRPF_SMSG_SPECTATE_DATA, function(data)
            HLBG.OnSpectateData(data)
        end)
    end
end

-- Debug buffer: SavedVariables-backed ring buffer for developer diagnostics
DCHLBG_DebugLog = DCHLBG_DebugLog or {}
HLBG.DebugBuffer = HLBG.DebugBuffer or DCHLBG_DebugLog
HLBG._debugMax = HLBG._debugMax or 500
-- Safe serializer (limited depth, detects cycles, truncates long strings)
local function _safeSerialize(val, depth, seen)
    depth = depth or 0
    seen = seen or {}
    if depth > 4 then return '...<depth>' end
    local t = type(val)
    if t == 'nil' then return 'nil' end
    if t == 'number' or t == 'boolean' then return tostring(val) end
    if t == 'string' then
        local s = val:gsub('\n','\\n'):gsub('\r','\\r')
        if #s > 500 then s = s:sub(1,500) .. '...[truncated]' end
        return string.format('%q', s)
    end
    if t == 'table' then
        if seen[val] then return '<cycle>' end
        seen[val] = true
        local parts = {}
        local n = 0
        for k, v in pairs(val) do
            n = n + 1
            if n > 50 then
                parts[#parts+1] = '...<more>'
                break
            end
            local ks = (type(k) == 'string' and k) or tostring(k)
            parts[#parts+1] = ks .. '=' .. _safeSerialize(v, depth + 1, seen)
        end
        return '{' .. table.concat(parts, ',') .. '}'
    end
    return '<' .. t .. '>'
end
-- Push an entry into the SavedVariables-backed debug log (newest first)
function HLBG.DebugLog(kind, payload)
    local ts = (type(time) == 'function' and time()) or 0
    local entry = { ts = ts, kind = tostring(kind or 'LOG'), data = nil }
    if type(payload) == 'table' then
        entry.data = _safeSerialize(payload)
    else
        local s = tostring(payload or '')
        if #s > 1000 then s = s:sub(1,1000) .. '...[truncated]' end
        entry.data = s
    end
    DCHLBG_DebugLog = DCHLBG_DebugLog or {}
    table.insert(DCHLBG_DebugLog, 1, entry)
    while #DCHLBG_DebugLog > (HLBG._debugMax or 500) do table.remove(DCHLBG_DebugLog) end
    HLBG.DebugBuffer = DCHLBG_DebugLog
    return entry
end
-- Runtime toggle for capture independent of devMode
HLBG._captureIncoming = HLBG._captureIncoming or false
-- Slash commands to inspect/clear the buffer
SLASH_HLBGDUMP1 = '/hlbgdumpbuf'
SLASH_HLBGDUMP2 = '.hlbgdumpbuf'
SlashCmdList['HLBGDUMP'] = function(msg)
    if DEFAULT_CHAT_FRAME and DEFAULT_CHAT_FRAME.AddMessage then
        DEFAULT_CHAT_FRAME:AddMessage('|cFF33FF99HLBG:|r Debug buffer size: ' .. tostring(#(DCHLBG_DebugLog or {})))
        for i = 1, math.min(20, #DCHLBG_DebugLog) do
            local e = DCHLBG_DebugLog[i]
            DEFAULT_CHAT_FRAME:AddMessage(string.format('|cFFFFCC66[%d]|r %s %s', i, tostring(e.ts or 0), tostring((e.kind or '')) ) )
            DEFAULT_CHAT_FRAME:AddMessage('  ' .. (tostring(e.data or ''):sub(1,400)))
        end
    end
end
SLASH_HLBGCLR1 = '/hlbgclearbuf'
SLASH_HLBGCLR2 = '.hlbgclearbuf'
SlashCmdList['HLBGCLR'] = function()
    DCHLBG_DebugLog = {}
    HLBG.DebugBuffer = DCHLBG_DebugLog
    if DEFAULT_CHAT_FRAME and DEFAULT_CHAT_FRAME.AddMessage then DEFAULT_CHAT_FRAME:AddMessage('|cFF33FF99HLBG:|r Debug buffer cleared') end
end
-- Small helper to show a debug UI window listing recent entries
function HLBG.ShowDebugWindow()
    pcall(function()
        if _G['HLBG_DebugWindow'] and _G['HLBG_DebugWindow'].Show then _G['HLBG_DebugWindow']:Show(); return end
        local frame = CreateFrame('Frame', 'HLBG_DebugWindow', UIParent)
        frame:SetSize(600, 360)
        frame:SetPoint('CENTER')
        frame:SetBackdrop({ bgFile = 'Interface/Tooltips/UI-Tooltip-Background', edgeFile = 'Interface/Tooltips/UI-Tooltip-Border', tile=true, tileSize=16, edgeSize=16 })
        frame:SetBackdropColor(0,0,0,0.92)
        frame:EnableMouse(true)
        frame:SetMovable(true)
        frame:RegisterForDrag('LeftButton')
        frame:SetScript('OnDragStart', function(s) s:StartMoving() end)
        frame:SetScript('OnDragStop', function(s) s:StopMovingOrSizing() end)
        local title = frame:CreateFontString(nil, 'OVERLAY', 'GameFontNormalLarge')
        title:SetPoint('TOP', frame, 'TOP', 0, -12)
        title:SetText('HLBG Debug Buffer')
        local close = CreateFrame('Button', nil, frame)
        close:SetSize(20,20)
        close:SetPoint('TOPRIGHT', frame, 'TOPRIGHT', -8, -8)
        close:SetNormalTexture('Interface/Buttons/UI-Panel-MinimizeButton-Up')
        close:SetScript('OnClick', function() frame:Hide() end)
        local dumpBtn = CreateFrame('Button', nil, frame, 'UIPanelButtonTemplate')
        dumpBtn:SetSize(120, 24)
        dumpBtn:SetPoint('TOPLEFT', frame, 'TOPLEFT', 12, -36)
        dumpBtn:SetText('Clear Buffer')
        dumpBtn:SetScript('OnClick', function()
            DCHLBG_DebugLog = {}
            HLBG.DebugBuffer = DCHLBG_DebugLog
        end)
        local scroll = CreateFrame('ScrollFrame', nil, frame)
        scroll:SetPoint('TOPLEFT', frame, 'TOPLEFT', 12, -68)
        scroll:SetPoint('BOTTOMRIGHT', frame, 'BOTTOMRIGHT', -12, 12)
        local content = CreateFrame('Frame', nil, scroll)
        content:SetSize(560, 1)
        scroll:SetScrollChild(content)
        local y = -6
        for i = 1, math.min(#(DCHLBG_DebugLog or {}), 200) do
            local e = DCHLBG_DebugLog[i]
            if not e then break end
            local line = content:CreateFontString(nil, 'OVERLAY', 'GameFontHighlightSmall')
            line:SetPoint('TOPLEFT', content, 'TOPLEFT', 4, y)
            line:SetJustifyH('LEFT')
            line:SetWidth(540)
            local ts = tostring(e.ts or 0)
            line:SetText(string.format('#%d [%s] %s', i, ts, tostring(e.kind or '') .. ' ' .. (tostring(e.data or ''):sub(1,300))))
            y = y - 18
        end
        frame:Show()
    end)
end
-- Zone watcher: show/hide HUD when the server reports the player on HLBG map 1411.
local function InHinterlands()
    if type(HLBG) == 'table' and type(HLBG.HasRecentMapPresence) == 'function' then
        if HLBG.HasRecentMapPresence(60) then
            return true
        end
    end

    return false
end
local zoneWatcher = CreateFrame("Frame")
zoneWatcher:RegisterEvent("PLAYER_ENTERING_WORLD")
zoneWatcher:RegisterEvent("ZONE_CHANGED_NEW_AREA")
zoneWatcher:RegisterEvent("ZONE_CHANGED")
zoneWatcher:RegisterEvent("ZONE_CHANGED_INDOORS")
zoneWatcher:SetScript("OnEvent", function()
    if InHinterlands() then
        CallIfPresent(HLBG.UpdateHUD)
    end
end)

-- =====================================================================
-- Unified request helpers (DCAddonProtocol)
-- =====================================================================

local function OpenHLBGFromPVP()
    if PVPFrameLeft then PVPFrameLeft:Hide() end
    if PVPFrameRight then PVPFrameRight:Hide() end

    local targetTab = DCHLBGDB and DCHLBGDB.lastInnerTab or 1
    if type(HLBG.OpenMainWindow) == 'function' then
        CallIfPresent(HLBG.OpenMainWindow, targetTab)
    else
        if HLBG.UI and HLBG.UI.Frame then
            HLBG.UI.Frame:Show()
        end
        local showFn = HLBG.ShowTab
        if type(showFn) == 'function' then
            pcall(showFn, targetTab)
        end
    end

    if type(HLBG.RequestLiveSnapshot) == 'function' then
        HLBG.RequestLiveSnapshot('pvp_open', true)
    end
end

local HLBG_PVP_DESCRIPTION =
    "Hinterland BG is a 25v25 battleground with rotating affixes that can alter damage, movement, and resource pressure each match. " ..
    "Teams compete for map control and resource advantage while adapting to the active affix."

local function GetHLBGBattlegroundIndex()
    if type(GetNumBattlegroundTypes) ~= "function" or type(GetBattlegroundInfo) ~= "function" then
        return nil
    end

    for i = 1, GetNumBattlegroundTypes() do
        local localizedName, canEnter = GetBattlegroundInfo(i)
        if localizedName and canEnter and localizedName == "Hinterland BG" then
            return i
        end
    end

    return nil
end

local function TryJoinHLBGViaBlizzardQueue(joinAsGroup)
    if type(JoinBattlefield) ~= "function" then
        return false
    end

    local bgIndex = GetHLBGBattlegroundIndex()
    if not bgIndex then
        return false
    end

    if PVPBattlegroundFrame then
        PVPBattlegroundFrame.selectedBG = bgIndex
    end

    if type(RequestBattlegroundInstanceInfo) == "function" then
        pcall(RequestBattlegroundInstanceInfo, bgIndex)
    end

    local ok = pcall(JoinBattlefield, 0, joinAsGroup and true or false)
    if ok and type(HLBG.RequestQueueStatus) == "function" then
        if type(HLBG.After) == 'function' then
            HLBG.After(0.25, function()
                CallIfPresent(HLBG.RequestQueueStatus)
            end)
        else
            CallIfPresent(HLBG.RequestQueueStatus)
        end
    end

    return ok
end

local function UpdateHLBGPvPDescription(BGindex)
    if type(GetBattlegroundInfo) ~= "function" then
        return
    end

    local selectedIndex = tonumber(BGindex) or (PVPBattlegroundFrame and PVPBattlegroundFrame.selectedBG) or nil
    if not selectedIndex then
        return
    end

    local localizedName = GetBattlegroundInfo(selectedIndex)
    if localizedName ~= "Hinterland BG" then
        return
    end

    local description = _G["PVPBattlegroundFrameInfoScrollFrameChildFrameDescription"]
    if not description or type(description.GetText) ~= "function" or type(description.SetText) ~= "function" then
        return
    end

    local currentText = description:GetText()
    if type(currentText) ~= "string" or currentText == "" then
        description:SetText(HLBG_PVP_DESCRIPTION)
        if PVPBattlegroundFrameInfoScrollFrame and type(PVPBattlegroundFrameInfoScrollFrame.SetVerticalScroll) == "function" then
            PVPBattlegroundFrameInfoScrollFrame:SetVerticalScroll(0)
        end
    end
end

local function EnsureHLBGPvPDescriptionHook()
    if HLBG._pvpDescriptionHooked then
        return
    end

    if type(PVPBattleground_UpdateInfo) ~= "function" then
        return
    end

    if type(hooksecurefunc) == "function" then
        hooksecurefunc("PVPBattleground_UpdateInfo", UpdateHLBGPvPDescription)
    else
        local originalUpdateInfo = PVPBattleground_UpdateInfo
        PVPBattleground_UpdateInfo = function(BGindex)
            originalUpdateInfo(BGindex)
            UpdateHLBGPvPDescription(BGindex)
        end
    end

    HLBG._pvpDescriptionHooked = true
    HLBG.GetHLBGBattlegroundIndex = GetHLBGBattlegroundIndex
    HLBG.TryJoinViaBlizzardQueue = TryJoinHLBGViaBlizzardQueue
end

-- Ensure PvP tab/button helpers (lazy creation)
local function EnsurePvPTab()
    local _pvp = _G["PVPParentFrame"] or _G["PVPFrame"]
    if not _pvp then return end
    if _G["PVPFrameTabHLBG"] then return end -- Already exists

    local baseName = _pvp:GetName() or "PVPFrame"
    local lastIdx = _pvp.numTabs or 2
    
    -- Try to find the real last tab if numTabs is unreliable
    local realLastTab = _G[baseName.."Tab"..lastIdx]
    if not realLastTab then
        -- Search backwards
        for i = lastIdx, 1, -1 do
            local t = _G[baseName.."Tab"..i]
            if t and t:IsShown() then
                realLastTab = t
                lastIdx = i
                break
            end
        end
    end

    local tab = CreateFrame("Button", "PVPFrameTabHLBG", _pvp, "CharacterFrameTabButtonTemplate")
    tab:SetText("HLBG")
    tab:SetID((lastIdx or 2) + 1)
    
    if realLastTab then 
        tab:SetPoint("LEFT", realLastTab, "RIGHT", -5, 0) 
    else 
        tab:SetPoint("TOPLEFT", _pvp, "BOTTOMLEFT", 10, 7) 
    end
    
    tab:SetScript("OnClick", function()
            OpenHLBGFromPVP()
    end)
end
local function EnsurePvPHeaderButton()
    -- No top-right button; only the bottom tab (PVPFrameTabHLBG) is shown.
    -- This function only wires the OnHide hook so HLBG closes with the PvP frame.
    local _pvp = _G["PVPParentFrame"] or _G["PVPFrame"]
    if not _pvp then return end
    if _pvp._hlbgHideHooked then return end
    _pvp._hlbgHideHooked = true
    _pvp:HookScript("OnHide", function()
        if HLBG.UI and HLBG.UI.Frame then
            HLBG.UI.Frame:Hide()
        end
    end)
end

local function FormatPvPQueueWait(seconds)
    seconds = tonumber(seconds) or 0
    if seconds <= 0 then
        return "starting soon"
    end

    if seconds >= 60 then
        return string.format("%d:%02d", math.floor(seconds / 60), seconds % 60)
    end

    return string.format("%ds", seconds)
end

local function RefreshPvPBattlegroundEntry()
    local entry = _G["PVPFrameHLBGEntry"]
    if not entry then
        return
    end

    local totalQueued = tonumber(HLBG.QueueTotal) or 0
    local minPlayers = tonumber(HLBG.MinPlayersToStart) or 10
    local playersNeeded = math.max(0, minPlayers - totalQueued)
    local inQueue = HLBG.IsInQueue and true or false
    local state = tostring(HLBG.BattleState or "WAITING")

    if entry.StatusText then
        local summary
        if inQueue then
            summary = string.format(
                "|cFF00FF00Queued|r: %d/%d players. Est. wait %s.",
                totalQueued,
                minPlayers,
                FormatPvPQueueWait(HLBG.EstimatedWaitSeconds))
        elseif state == "IN_PROGRESS" then
            summary = string.format(
                "|cFFFF5555Battle in progress|r. %d player(s) are already waiting for the next match.",
                totalQueued)
        elseif totalQueued > 0 then
            summary = string.format(
                "%d/%d queued. Need %d more to start.",
                totalQueued,
                minPlayers,
                playersNeeded)
        else
            summary = "Custom battleground queue. Open HLBG or join directly from here."
        end

        entry.StatusText:SetText(summary)
    end

    if entry.QueueButton then
        entry.QueueButton:SetText(inQueue and "Leave Queue" or "Join Queue")
    end
end

local function EnsurePvPBattlegroundEntry()
    local parent = _G["PVPFrameRight"] or _G["PVPBattlegroundFrame"]
    if not parent then
        return
    end

    EnsureHLBGPvPDescriptionHook()

    local entry = _G["PVPFrameHLBGEntry"]
    if not entry then
        entry = CreateFrame("Frame", "PVPFrameHLBGEntry", parent)
        entry:SetSize(260, 72)
        entry:SetPoint("TOPLEFT", parent, "TOPLEFT", 18, -18)
        entry:SetBackdrop({
            bgFile = "Interface/Tooltips/UI-Tooltip-Background",
            edgeFile = "Interface/Tooltips/UI-Tooltip-Border",
            tile = true,
            tileSize = 16,
            edgeSize = 12,
            insets = { left = 3, right = 3, top = 3, bottom = 3 },
        })
        entry:SetBackdropColor(0.03, 0.03, 0.03, 0.9)
        entry:SetBackdropBorderColor(0.72, 0.58, 0.12, 0.9)

        local title = entry:CreateFontString(nil, "OVERLAY", "GameFontHighlight")
        title:SetPoint("TOPLEFT", 12, -10)
        title:SetJustifyH("LEFT")
        title:SetText("Hinterland BG")
        entry.TitleText = title

        local status = entry:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
        status:SetPoint("TOPLEFT", title, "BOTTOMLEFT", 0, -6)
        status:SetPoint("RIGHT", entry, "RIGHT", -88, 0)
        status:SetJustifyH("LEFT")
        status:SetJustifyV("TOP")
        status:SetText("Custom battleground queue. Open HLBG or join directly from here.")
        entry.StatusText = status

        local openButton = CreateFrame("Button", nil, entry, "UIPanelButtonTemplate")
        openButton:SetSize(68, 22)
        openButton:SetPoint("TOPRIGHT", entry, "TOPRIGHT", -12, -10)
        openButton:SetText("Open")
        openButton:SetScript("OnClick", function()
            OpenHLBGFromPVP()
        end)
        entry.OpenButton = openButton

        local queueButton = CreateFrame("Button", nil, entry, "UIPanelButtonTemplate")
        queueButton:SetSize(68, 22)
        queueButton:SetPoint("TOPRIGHT", openButton, "BOTTOMRIGHT", 0, -6)
        queueButton:SetText("Join Queue")
        queueButton:SetScript("OnClick", function()
            if HLBG.IsInQueue then
                if type(HLBG.LeaveQueue) == "function" then
                    CallIfPresent(HLBG.LeaveQueue)
                end
            elseif type(HLBG.JoinQueue) == "function" then
                CallIfPresent(HLBG.JoinQueue)
            else
                OpenHLBGFromPVP()
            end

            if type(HLBG.RequestQueueStatus) == "function" then
                if type(HLBG.After) == 'function' then
                    HLBG.After(0.2, function()
                        CallIfPresent(HLBG.RequestQueueStatus)
                    end)
                else
                    CallIfPresent(HLBG.RequestQueueStatus)
                end
            end

            RefreshPvPBattlegroundEntry()
        end)
        entry.QueueButton = queueButton
    end

    if not parent._hlbgEntryRefreshHooked then
        parent._hlbgEntryRefreshHooked = true
        parent:HookScript("OnShow", function()
            RefreshPvPBattlegroundEntry()

            if type(HLBG.RequestQueueStatus) == "function" then
                local now = GetTime and GetTime() or 0
                local lastRequest = tonumber(HLBG._lastPvPEntryStatusRequestAt) or 0
                if (now - lastRequest) >= 5 then
                    HLBG._lastPvPEntryStatusRequestAt = now
                    if type(HLBG.After) == 'function' then
                        HLBG.After(0.2, function()
                            CallIfPresent(HLBG.RequestQueueStatus)
                        end)
                    else
                        CallIfPresent(HLBG.RequestQueueStatus)
                    end
                end
            end
        end)
    end

    HLBG.RefreshPvPEntry = RefreshPvPBattlegroundEntry
    RefreshPvPBattlegroundEntry()
end
-- pvp watcher: create PvP tab/header when frames are ready
local pvpWatcher = CreateFrame("Frame")
pvpWatcher:RegisterEvent("PLAYER_LOGIN")
pvpWatcher:RegisterEvent("ADDON_LOADED")
pvpWatcher:RegisterEvent("PLAYER_ENTERING_WORLD")
pvpWatcher:SetScript("OnEvent", function(_, ev, name)
    EnsurePvPTab(); EnsurePvPHeaderButton(); EnsurePvPBattlegroundEntry()
end)
-- Also retry a few times after login in case of delayed creation
do
    local tries, t = 0, 0
    local fr = CreateFrame("Frame")
    fr:SetScript("OnUpdate", function(self, elapsed)
        t = t + (elapsed or 0)
        if t > 1.0 then
            t = 0; tries = tries + 1; EnsurePvPTab(); EnsurePvPHeaderButton(); EnsurePvPBattlegroundEntry()
            if (_G["PVPFrameTabHLBG"] and _G["PVPFrameHLBGEntry"]) or tries > 5 then self:SetScript("OnUpdate", nil) end
        end
    end)
end
-- Filter raw HLBG payload spam from chat (system/say/etc). Parsing is handled separately.
local function _ShouldFilterHLBGChatMessage(msg)
    if type(msg) ~= 'string' then return false end

    -- World chat relays player text as SYSTEM lines; those stay visible and are never protocol
    if msg:find('[World][', 1, true) then return false end

    -- Tagged payloads: the server always puts the tag at the start of the line
    if msg:find('^%[HLBG_') then
        return true
    end

    -- Known malformed warmup string (server-side formatting mistake)
    local ml = msg:lower()
    if ml:find('warmup:', 1, true) and ml:find('seconds remaining', 1, true) and ml:find('{}', 1, true) then
        return true
    end

    return false
end

pcall(function()
    if type(ChatFrame_AddMessageEventFilter) ~= 'function' then return end
    local function _hlbgFilter(_, _, msg)
        if _ShouldFilterHLBGChatMessage(msg) then
            return true
        end
        return false
    end

    -- SYSTEM only: say/yell/whisper/party/raid/guild carry other players' text, and hiding
    -- a line that merely contains "[HLBG_" would let any player send invisible spoofed payloads.
    ChatFrame_AddMessageEventFilter('CHAT_MSG_SYSTEM', _hlbgFilter)
end)

-- Chat fallback for the server's tagged payloads. The server sends them only as SYSTEM
-- messages (ChatHandler::SendSysMessage); every other chat type is player speech and must
-- never be parsed as protocol (security audit 2026-11-10). Everything else uses the DC protocol.
local chatFrame = CreateFrame('Frame')
chatFrame:RegisterEvent('CHAT_MSG_SYSTEM')
chatFrame:SetScript('OnEvent', function(_, ev, msg)
    if ev ~= 'CHAT_MSG_SYSTEM' or type(msg) ~= 'string' then return end
    CaptureLog('CHAT_IN', { event = ev, msg = msg })
    -- STATUS (chat fallback)
    local b = msg:match('^%[HLBG_STATUS%]%s*(.*)')
    if b then
    CaptureLog('CHAT_STATUS', b)
        RES = RES or {}
        local A = tonumber(b:match('%f[%w]A=(%d+)') or 0) or 0
        local H = tonumber(b:match('%f[%w]H=(%d+)') or 0) or 0
        local ENDTS = tonumber(b:match('%f[%w]END=(%d+)') or 0) or 0
        local LOCK = tonumber(b:match('%f[%w]LOCK=(%d+)') or 0) or 0
        local AFF = b:match('%f[%w]AFF=([^|]+)') or b:match('%f[%w]AFFIX=([^|]+)')
        RES.A = A; RES.H = H; RES.END = ENDTS; RES.LOCK = LOCK
        if AFF then HLBG._affixText = AFF end
        CallIfPresent(HLBG.UpdateHUD)
        -- Also mirror to Live tab as two rows if available
        pcall(function()
            if type(HLBG.UpdateLiveFromStatus) == 'function' then HLBG.UpdateLiveFromStatus() else
                if type(HLBG.Live) == 'function' then
                    local nowts = (type(date)=="function" and date("%Y-%m-%d %H:%M:%S")) or ""
                    HLBG.Live({ { id = 'A', ts = nowts, name = 'Alliance', team = 'Alliance', score = A }, { id = 'H', ts = nowts, name = 'Horde', team = 'Horde', score = H } })
                end
            end
        end)
        return
    end
    -- Warmup
    local warm = msg:match('^%[HLBG_WARMUP%]%s*(.*)')
    if warm then
        CaptureLog('CHAT_WARMUP', warm)
        CallIfPresent(HLBG.Warmup, warm)
        return
    end
    -- Results JSON
    local rj = msg:match('^%[HLBG_RESULTS_JSON%]%s*(.*)')
    if rj then
        local ok, decoded = pcall(function()
            return (HLBG.json_decode and HLBG.json_decode(rj)) or (type(json_decode) == 'function' and json_decode(rj)) or nil
        end)
        if ok and type(decoded) == 'table' and type(HLBG.Results) == 'function' then CallIfPresent(HLBG.Results, decoded) end
        return
    end
end)
-- Request full history data from server
SLASH_HLBGREFRESH1 = '/hlbgrefresh'
SlashCmdList['HLBGREFRESH'] = function()
    DEFAULT_CHAT_FRAME:AddMessage('|cFF33FF99HLBG:|r Requesting fresh data from server...')
    local adapter = rawget(_G, "HLBG_LeaderboardAdapter")
    if adapter and adapter.RequestPlayerStats then
        pcall(function()
            adapter:ClearCache()
            adapter:RequestPlayerStats(0)
            adapter:RequestLeaderboard(adapter.LeaderboardType.WINS, 0, 100)
        end)
        DEFAULT_CHAT_FRAME:AddMessage('|cFF33FF99HLBG:|r Requested leaderboard refresh via DCAddonProtocol')
        return
    end

    DEFAULT_CHAT_FRAME:AddMessage('|cFFFF0000HLBG:|r DCAddonProtocol not available; refresh requires unified protocol.')
end

-- Protocol settings and control commands
SLASH_HLBGPROTO1 = '/hlbgproto'
SLASH_HLBGPROTO2 = '/hlbgprotocol'
SlashCmdList['HLBGPROTO'] = function(msg)
    msg = (msg or ""):lower():match("^%s*(.-)%s*$")  -- trim
    DCHLBGDB = DCHLBGDB or {}
    
    if msg == "status" then
        -- Request status via DC protocol
        if HLBG.RequestStatus then
            HLBG.RequestStatus()
            DEFAULT_CHAT_FRAME:AddMessage('|cFF33FF99HLBG:|r Requesting BG status...')
        else
            DEFAULT_CHAT_FRAME:AddMessage('|cFFFF5555HLBG:|r DC protocol not available')
        end
    elseif msg == "queue" then
        -- Quick queue via DC protocol
        if HLBG.QuickQueue then
            HLBG.QuickQueue()
            HLBG.QueueMessage('proto_joining')
        else
            DEFAULT_CHAT_FRAME:AddMessage('|cFFFF5555HLBG:|r DC protocol not available')
        end
    elseif msg == "leave" then
        -- Leave queue via DC protocol
        if HLBG.LeaveQueue then
            HLBG.LeaveQueue()
            HLBG.QueueMessage('proto_leaving')
        else
            DEFAULT_CHAT_FRAME:AddMessage('|cFFFF5555HLBG:|r DC protocol not available')
        end
    elseif msg == "stats" then
        -- Request stats via DC protocol
        if HLBG.RequestStats then
            HLBG.RequestStats()
            DEFAULT_CHAT_FRAME:AddMessage('|cFF33FF99HLBG:|r Requesting stats...')
        else
            DEFAULT_CHAT_FRAME:AddMessage('|cFFFF5555HLBG:|r DC protocol not available')
        end
    elseif msg == "help" then
        DEFAULT_CHAT_FRAME:AddMessage('|cFF33FF99HLBG Protocol Commands:|r')
        DEFAULT_CHAT_FRAME:AddMessage('  /hlbgproto status - Request BG status')
        HLBG.QueueMessage('proto_help_queue')
        HLBG.QueueMessage('proto_help_leave')
        DEFAULT_CHAT_FRAME:AddMessage('  /hlbgproto stats - Request your stats')
    else
        -- Show protocol status
        local dcAvail = rawget(_G, "DCAddonProtocol") and "|cFF00FF00YES|r" or "|cFFFF0000NO|r"
        DEFAULT_CHAT_FRAME:AddMessage('|cFF33FF99HLBG Protocol Status:|r')
        DEFAULT_CHAT_FRAME:AddMessage('  DCAddonProtocol: ' .. dcAvail)
        DEFAULT_CHAT_FRAME:AddMessage('  Type /hlbgproto help for commands')
    end
end

HLBG.EnsurePvPTab = EnsurePvPTab
HLBG.EnsurePvPHeaderButton = EnsurePvPHeaderButton

-- =====================================================================
-- DC ADDON PROTOCOL HANDLERS
-- =====================================================================

-- DCAddonProtocol reference
local DC = rawget(_G, "DCAddonProtocol")

if DC then
    local function SyncQueueFromHLBGStatus(statusValue)
        local statusNum = tonumber(statusValue)
        if statusNum == nil then
            return
        end

        if statusNum == 1 or statusNum == 2 then
            HLBG.IsInQueue = true
            HLBG._lastQueueSyncAt = GetTime()
        elseif statusNum == 3 or statusNum == 4 then
            HLBG.IsInQueue = false
        end

        if statusNum == 2 then
            HLBG.BattleState = "WARMUP"
        elseif statusNum == 3 then
            HLBG.BattleState = "IN_PROGRESS"
        elseif statusNum == 4 then
            HLBG.BattleState = "FINISHED"
        elseif statusNum == 1 then
            HLBG.BattleState = "WAITING"
        elseif statusNum == 0 and (HLBG.BattleState == nil or HLBG.BattleState == "UNKNOWN") then
            HLBG.BattleState = "WAITING"
        end

        if type(HLBG.UpdateQueueUI) == "function" then
            CallIfPresent(HLBG.UpdateQueueUI)
        end
    end

    -- Helper to decode JSON from DC protocol
    local function DecodeJSON(jsonStr)
        if type(DC.DecodeJSON) == 'function' then
            local ok, decoded = pcall(function()
                return DC:DecodeJSON(jsonStr)
            end)
            if ok and decoded ~= nil then
                return decoded
            end
        end

        return nil
    end

    -- Check if message is JSON format (starts with "J" marker)
    local function IsJSONMessage(...)
        local args = {...}
        return args[1] == "J"
    end
    
    local function HLBGPrint(msg)
        if DEFAULT_CHAT_FRAME and DEFAULT_CHAT_FRAME.AddMessage then
            DEFAULT_CHAT_FRAME:AddMessage("|cFF33FF99HLBG:|r " .. (msg or ""))
        end
    end

    -- SMSG_STATUS (0x10) - BG status update
    DC:RegisterHandler("HLBG", 0x10, function(...)
        local args = {...}

        if type(args[1]) == "table" then
            local payload = args[1]
            local statusValue = payload.status or payload.hlbgStatus or payload.state or payload[1]
            local mapId = payload.mapId or payload.map or payload[2]

            RES = RES or {}
            RES.A = tonumber(payload.alliance or payload.A or RES.A or 0) or 0
            RES.H = tonumber(payload.horde or payload.H or RES.H or 0) or 0
            RES.END = tonumber(payload.timeRemaining or payload.duration or payload.elapsed or payload.END or 0) or 0
            RES.LOCK = tonumber(payload.lock or payload.LOCK or 0) or 0

            HLBG._lastStatus = HLBG._lastStatus or {}
            HLBG._lastStatus.A = RES.A
            HLBG._lastStatus.H = RES.H
            HLBG._lastStatus.allianceResources = RES.A
            HLBG._lastStatus.hordeResources = RES.H
            HLBG.SetStatusDuration(RES.END)
            HLBG._lastStatus.status = tonumber(statusValue) or statusValue
            HLBG._lastStatus.mapId = tonumber(mapId) or mapId
            if type(HLBG.TrackStatusSignal) == 'function' then
                HLBG.TrackStatusSignal(statusValue, mapId)
            end
            HLBG._lastStatusTime = GetTime()

            SyncQueueFromHLBGStatus(statusValue)

            if type(HLBG.UpdateHUDVisibility) == 'function' then
                CallIfPresent(HLBG.UpdateHUDVisibility)
            end
            if type(HLBG.UpdateHUD) == 'function' then
                CallIfPresent(HLBG.UpdateHUD)
            end

            pcall(function()
                if HLBG._devMode or (DCHLBGDB and DCHLBGDB.devMode) then
                    HLBG.DebugLog('DC_STATUS_TABLE', payload)
                end
            end)

            return
        end
        
        if IsJSONMessage(...) then
            local json = DecodeJSON(args[2])
            if json then
                local statusValue = json.status or json.hlbgStatus or json.state
                local mapId = json.mapId or json.map
                RES = RES or {}
                RES.A = json.alliance or json.A or 0
                RES.H = json.horde or json.H or 0
                RES.END = json.duration or json.elapsed or 0
                RES.LOCK = 0
                
                HLBG._lastStatus = HLBG._lastStatus or {}
                HLBG._lastStatus.A = RES.A
                HLBG._lastStatus.H = RES.H
                HLBG._lastStatus.allianceResources = RES.A
                HLBG._lastStatus.hordeResources = RES.H
                HLBG.SetStatusDuration(RES.END)
                HLBG._lastStatus.allianceBases = json.allianceBases or 0
                HLBG._lastStatus.hordeBases = json.hordeBases or 0
                HLBG._lastStatus.affix = json.affix
                HLBG._lastStatus.season = json.season
                HLBG._lastStatus.status = tonumber(statusValue) or statusValue
                HLBG._lastStatus.mapId = tonumber(mapId) or mapId
                if type(HLBG.TrackStatusSignal) == 'function' then
                    HLBG.TrackStatusSignal(statusValue, mapId)
                end
                HLBG._lastStatusTime = GetTime()

                SyncQueueFromHLBGStatus(statusValue)
                
                if json.affix then
                    HLBG._affixText = json.affix
                end
                
                if type(HLBG.UpdateHUDVisibility) == 'function' then
                    CallIfPresent(HLBG.UpdateHUDVisibility)
                end
                if type(HLBG.UpdateHUD) == 'function' then
                    CallIfPresent(HLBG.UpdateHUD)
                end
                
                pcall(function()
                    if HLBG._devMode or (DCHLBGDB and DCHLBGDB.devMode) then
                        HLBG.DebugLog('DC_STATUS_JSON', json)
                    end
                end)
            end
        else
            -- Pipe-delimited format
            local status, mapId, timeRemaining = args[1], args[2], args[3]
            RES = RES or {}
            RES.END = tonumber(timeRemaining) or 0
            HLBG._lastStatus = HLBG._lastStatus or {}
            HLBG.SetStatusDuration(RES.END)
            HLBG._lastStatus.status = tonumber(status) or status
            HLBG._lastStatus.mapId = tonumber(mapId) or mapId
            if type(HLBG.TrackStatusSignal) == 'function' then
                HLBG.TrackStatusSignal(status, mapId)
            end
            HLBG._lastStatusTime = GetTime()
            SyncQueueFromHLBGStatus(status)
            if type(HLBG.UpdateHUDVisibility) == 'function' then
                CallIfPresent(HLBG.UpdateHUDVisibility)
            end
            if type(HLBG.UpdateHUD) == 'function' then
                CallIfPresent(HLBG.UpdateHUD)
            end
        end
    end)
    
    -- SMSG_RESOURCES (0x11) - Resource update
    DC:RegisterHandler("HLBG", 0x11, function(...)
        local args = {...}
        
        if IsJSONMessage(...) then
            local json = DecodeJSON(args[2])
            if json then
                RES = RES or {}
                RES.A = json.A or json.alliance or RES.A or 0
                RES.H = json.H or json.horde or RES.H or 0
                
                HLBG._lastStatus = HLBG._lastStatus or {}
                HLBG._lastStatus.A = RES.A
                HLBG._lastStatus.H = RES.H
                HLBG._lastStatus.allianceBases = json.aBases or 0
                HLBG._lastStatus.hordeBases = json.hBases or 0
                HLBG._lastStatus.allianceKills = json.aPlayerKills or json.aKills or 0
                HLBG._lastStatus.hordeKills = json.hPlayerKills or json.hKills or 0
                HLBG._lastStatus.alliancePlayerKills = HLBG._lastStatus.allianceKills
                HLBG._lastStatus.hordePlayerKills = HLBG._lastStatus.hordeKills
                HLBG._lastStatus.allianceNpcKills = json.aNpcKills or 0
                HLBG._lastStatus.hordeNpcKills = json.hNpcKills or 0

                local alliancePlayers = tonumber(json.APC or json.alliancePlayers or json.APlayers)
                local hordePlayers = tonumber(json.HPC or json.hordePlayers or json.HPlayers)
                if alliancePlayers ~= nil then
                    RES.APC = alliancePlayers
                    HLBG._lastStatus.APC = alliancePlayers
                    HLBG._lastStatus.APlayers = alliancePlayers
                end
                if hordePlayers ~= nil then
                    RES.HPC = hordePlayers
                    HLBG._lastStatus.HPC = hordePlayers
                    HLBG._lastStatus.HPlayers = hordePlayers
                end
                HLBG._lastStatusTime = GetTime()
                
                if type(HLBG.UpdateHUD) == 'function' then
                    CallIfPresent(HLBG.UpdateHUD)
                end
            end
        else
            -- Pipe-delimited format
            local allianceRes, hordeRes, aBases, hBases = args[1], args[2], args[3], args[4]
            local alliancePlayers, hordePlayers = args[5], args[6]
            local alliancePlayerKills, hordePlayerKills = args[7], args[8]
            local allianceNpcKills, hordeNpcKills = args[9], args[10]
            RES = RES or {}
            RES.A = tonumber(allianceRes) or RES.A or 0
            RES.H = tonumber(hordeRes) or RES.H or 0

            HLBG._lastStatus = HLBG._lastStatus or {}
            HLBG._lastStatus.A = RES.A
            HLBG._lastStatus.H = RES.H
            HLBG._lastStatus.allianceBases = tonumber(aBases) or HLBG._lastStatus.allianceBases or 0
            HLBG._lastStatus.hordeBases = tonumber(hBases) or HLBG._lastStatus.hordeBases or 0

            if alliancePlayers ~= nil then
                RES.APC = tonumber(alliancePlayers) or RES.APC or 0
                HLBG._lastStatus.APC = RES.APC
                HLBG._lastStatus.APlayers = RES.APC
            end
            if hordePlayers ~= nil then
                RES.HPC = tonumber(hordePlayers) or RES.HPC or 0
                HLBG._lastStatus.HPC = RES.HPC
                HLBG._lastStatus.HPlayers = RES.HPC
            end

            if alliancePlayerKills ~= nil then
                HLBG._lastStatus.allianceKills = tonumber(alliancePlayerKills) or 0
                HLBG._lastStatus.alliancePlayerKills = HLBG._lastStatus.allianceKills
            end
            if hordePlayerKills ~= nil then
                HLBG._lastStatus.hordeKills = tonumber(hordePlayerKills) or 0
                HLBG._lastStatus.hordePlayerKills = HLBG._lastStatus.hordeKills
            end
            if allianceNpcKills ~= nil then
                HLBG._lastStatus.allianceNpcKills = tonumber(allianceNpcKills) or 0
            end
            if hordeNpcKills ~= nil then
                HLBG._lastStatus.hordeNpcKills = tonumber(hordeNpcKills) or 0
            end

            HLBG._lastStatusTime = GetTime()
            if type(HLBG.UpdateHUD) == 'function' then
                CallIfPresent(HLBG.UpdateHUD)
            end
        end
    end)
    
    local function ExtractQueuePayload(payload)
        if type(payload) ~= "table" then
            return nil
        end

        return payload.queueStatus or payload.inQueue or payload.isQueued or payload[1],
               payload.position or payload.queuePosition or payload.pos or payload[2],
               payload.estimatedTime or payload.waitTime or payload.estWait or payload[3],
               payload.totalQueued or payload.total or payload.queueTotal or payload[4],
               payload.allianceQueued or payload.alliance or payload.aQueued or payload[5],
               payload.hordeQueued or payload.horde or payload.hQueued or payload[6],
               payload.minPlayers or payload.minPlayersToStart or payload[7],
               payload.state or payload.bgState or payload.battleState or payload[8]
    end

    local function ForwardQueueStatus(queueStatus, position, estimatedTime, totalQueued, allianceQueued, hordeQueued, minPlayers, state)
        if type(HLBG.HandleQueueStatusRaw) ~= "function" then
            return
        end

        HLBG.HandleQueueStatusRaw(
            queueStatus,
            position,
            estimatedTime,
            totalQueued,
            allianceQueued,
            hordeQueued,
            minPlayers,
            state
        )
    end

    -- SMSG_QUEUE_UPDATE (0x13) - Queue updates
    DC:RegisterHandler("HLBG", 0x13, function(...)
        local args = {...}

        -- Newer DCAddonProtocol builds deliver a single decoded table argument.
        if type(args[1]) == "table" then
            local queueStatus, position, estimatedTime, totalQueued, allianceQueued, hordeQueued, minPlayers, state = ExtractQueuePayload(args[1])
            ForwardQueueStatus(queueStatus, position, estimatedTime, totalQueued, allianceQueued, hordeQueued, minPlayers, state)
            return
        end

        -- Legacy JSON marker payload: "J", "{...}"
        if IsJSONMessage(...) then
            local json = DecodeJSON(args[2])
            if json then
                local queueStatus, position, estimatedTime, totalQueued, allianceQueued, hordeQueued, minPlayers, state = ExtractQueuePayload(json)
                ForwardQueueStatus(queueStatus, position, estimatedTime, totalQueued, allianceQueued, hordeQueued, minPlayers, state)
                return
            end
        end

        -- Positional payload fallback.
        ForwardQueueStatus(args[1], args[2], args[3], args[4], args[5], args[6], args[7], args[8])
    end)
    
    -- SMSG_TIMER_SYNC (0x14) - Timer synchronization
    DC:RegisterHandler("HLBG", 0x14, function(...)
        local args = {...}
        
        if IsJSONMessage(...) then
            local json = DecodeJSON(args[2])
            if json then
                RES = RES or {}
                RES.END = json.max or 0
                HLBG._lastStatus = HLBG._lastStatus or {}
                HLBG._lastStatus.elapsed = json.elapsed or 0
                HLBG.SetStatusDuration(json.max or 0)
                HLBG._lastStatus.isWarmup = json.warmup or false
                HLBG._lastStatusTime = GetTime()
                
                if type(HLBG.UpdateHUD) == 'function' then
                    CallIfPresent(HLBG.UpdateHUD)
                end
            end
        else
            local elapsedMs, maxMs = args[1], args[2]
            RES = RES or {}
            RES.END = tonumber(maxMs) or 0
            if type(HLBG.UpdateHUD) == 'function' then
                CallIfPresent(HLBG.UpdateHUD)
            end
        end
    end)
    
    -- SMSG_TEAM_SCORE (0x15) - Team scores
    DC:RegisterHandler("HLBG", 0x15, function(...)
        local args = {...}
        
        if IsJSONMessage(...) then
            local json = DecodeJSON(args[2])
            if json then
                RES = RES or {}
                RES.A = json.aScore or RES.A or 0
                RES.H = json.hScore or RES.H or 0
                
                HLBG._lastStatus = HLBG._lastStatus or {}
                HLBG._lastStatus.A = RES.A
                HLBG._lastStatus.H = RES.H
                HLBG._lastStatus.allianceKills = json.aKills or 0
                HLBG._lastStatus.hordeKills = json.hKills or 0
                HLBG._lastStatus.allianceDeaths = json.aDeaths or 0
                HLBG._lastStatus.hordeDeaths = json.hDeaths or 0
                
                if type(HLBG.UpdateHUD) == 'function' then
                    CallIfPresent(HLBG.UpdateHUD)
                end
            end
        else
            local aScore, hScore, aKills, hKills = args[1], args[2], args[3], args[4]
            RES = RES or {}
            RES.A = tonumber(aScore) or RES.A or 0
            RES.H = tonumber(hScore) or RES.H or 0
            if type(HLBG.UpdateHUD) == 'function' then
                CallIfPresent(HLBG.UpdateHUD)
            end
        end
    end)
    
    -- SMSG_STATS (0x16) - Player stats
    DC:RegisterHandler("HLBG", 0x16, function(...)
        local args = {...}
        
        if IsJSONMessage(...) then
            local json = DecodeJSON(args[2])
            if json then
                local stats = {
                    season = json.season or 1,
                    totalBattles = json.matches or 0,
                    counts = { Alliance = json.wins or 0, Horde = json.losses or 0 },
                    draws = json.draws or 0,
                    kills = json.kills or 0,
                    deaths = json.deaths or 0,
                    objectives = json.objectives or 0,
                    avgDuration = json.avgDuration or 0
                }
                
                HLBGPrint(string.format("Season %d: %d matches, %d wins, %d losses, %d draws",
                    stats.season, stats.totalBattles, stats.counts.Alliance, stats.counts.Horde, stats.draws))
            end
        else
            local total, wins, losses, kills, deaths, obj, season = args[1], args[2], args[3], args[4], args[5], args[6], args[7]
            HLBGPrint(string.format("Stats: %d matches, %d wins, %d losses",
                tonumber(total) or 0, tonumber(wins) or 0, tonumber(losses) or 0))
        end
    end)

    -- SMSG_AFFIX_INFO (0x17) - Affix information
    DC:RegisterHandler("HLBG", 0x17, function(...)
        local args = {...}
        
        if IsJSONMessage(...) then
            local json = DecodeJSON(args[2])
            if json then
                HLBG._affixText = json.affixName or ""
                HLBG._affixDesc = json.affixDesc or ""
                HLBG._currentSeason = json.season
                HLBG._currentSeasonName = json.seasonName
                
                if type(HLBG.UpdateHUD) == 'function' then
                    CallIfPresent(HLBG.UpdateHUD)
                end
                
                if json.affixName then
                    HLBGPrint("Current affix: " .. json.affixName)
                end
            end
        else
            local affixId1, affixId2, affixId3, seasonId = args[1], args[2], args[3], args[4]
            local affixNames = {}
            local affixIds = { tonumber(affixId1), tonumber(affixId2), tonumber(affixId3) }

            HLBG._lastStatus = HLBG._lastStatus or {}
            HLBG._lastStatus.affix = affixIds[1] or 0

            for _, affixId in ipairs(affixIds) do
                if affixId and affixId > 0 then
                    local affixName = nil
                    if type(HLBG.GetAffixName) == 'function' then
                        local ok, value = pcall(HLBG.GetAffixName, affixId)
                        if ok and type(value) == 'string' and value ~= '' then
                            affixName = value
                        end
                    end

                    table.insert(affixNames, affixName or tostring(affixId))
                end
            end

            HLBG._affixText = #affixNames > 0 and table.concat(affixNames, ', ') or ''
            HLBG._currentSeason = tonumber(seasonId) or seasonId

            if type(HLBG.UpdateHUD) == 'function' then
                CallIfPresent(HLBG.UpdateHUD)
            end

            if HLBG._affixText ~= '' then
                HLBGPrint('Current affixes: ' .. HLBG._affixText)
            end
        end
    end)
    
    -- SMSG_MATCH_END (0x18) - Match end notification
    DC:RegisterHandler("HLBG", 0x18, function(...)
        local args = {...}
        
        if IsJSONMessage(...) then
            local json = DecodeJSON(args[2])
            if json then
                local winner = json.winner or (json.victory and "Your team" or "Enemy team")
                local aScore = json.aScore or 0
                local hScore = json.hScore or 0
                local reason = json.reason or "resources"
                
                HLBGPrint(string.format("Match ended! Winner: %s (A: %d, H: %d) - %s",
                    winner, aScore, hScore, reason))
                
                if json.honor and json.honor > 0 then
                    HLBGPrint(string.format("Rewards: %d honor, %d rep, %d tokens",
                        json.honor or 0, json.rep or 0, json.tokens or 0))
                end
                
                -- Trigger results display if available
                if type(HLBG.Results) == 'function' then
                    CallIfPresent(HLBG.Results, json)
                end
            end
        else
            local victory, personalScore, honor, rep, tokens = args[1], args[2], args[3], args[4], args[5]
            honor, tokens = tonumber(honor) or 0, tonumber(tokens) or 0
            local winText = "Defeat"
            if victory == "1" or victory == 1 then
                winText = "Victory!"
            elseif honor == 0 and RES.A and RES.A == RES.H then
                -- The message knows only victory or not; equal resources end in a draw.
                winText = "Draw"
            end
            HLBGPrint(string.format("%s Score: %d, Honor: %d%s", winText, tonumber(personalScore) or 0, honor,
                tokens > 0 and (", Tokens: " .. tokens) or ""))
        end
    end)
    
    -- Helper functions to send requests via DC protocol
    HLBG.RequestStatus = function()
        if RequestNativeHLBGLiveSnapshotForUi('status_request') then
            return true
        end

        if DC then
            DC:Send("HLBG", 0x01)  -- CMSG_REQUEST_STATUS
            return true
        end

        return false
    end
    
    HLBG.RequestResources = function()
        if RequestNativeHLBGLiveSnapshotForUi('resources_request') then
            return true
        end

        if DC then
            DC:Send("HLBG", 0x02)  -- CMSG_REQUEST_RESOURCES
            return true
        end

        return false
    end
    
    HLBG.QuickQueue = function()
        if type(HLBG.TryJoinViaBlizzardQueue) == 'function' and HLBG.TryJoinViaBlizzardQueue(false) then
            return true
        end

        if DC then
            DC:Send("HLBG", 0x04)  -- CMSG_QUICK_QUEUE
            return true
        end

        return false
    end
    
    HLBG.LeaveQueue = function()
        if DC then
            DC:Send("HLBG", 0x05)  -- CMSG_LEAVE_QUEUE
        end
    end
    
    HLBG.RequestStats = function(seasonId)
        -- seasonId retained for compatibility; stats UI moved to DC-Leaderboards
        if type(HLBG.OpenLeaderboards) == 'function' then
            return HLBG.OpenLeaderboards()
        end
        if DEFAULT_CHAT_FRAME then
            DEFAULT_CHAT_FRAME:AddMessage("|cFFFFAA00HLBG:|r Stats view moved to DC-Leaderboards. Use /leaderboard.")
        end
        return false
    end
    
    -- Log that DC protocol handlers are registered
    pcall(function()
        if DEFAULT_CHAT_FRAME and (HLBG._devMode or (DCHLBGDB and DCHLBGDB.devMode)) then
            DEFAULT_CHAT_FRAME:AddMessage("|cFF33FF99HLBG:|r DCAddonProtocol handlers registered")
        end
    end)
end

_G.HLBG = HLBG

