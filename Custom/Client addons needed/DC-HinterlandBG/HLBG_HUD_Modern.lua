-- HLBG_HUD_Modern.lua - Modern HUD implementation with fixes and enhancements
local HLBG = _G.HLBG or {}; _G.HLBG = HLBG
local HUD_TIMER_REFRESH_INTERVAL = 0.20
local HUD_TIMER_EXTENSION_GRACE_SECONDS = 3
-- Initialize HUD settings with defaults (telemetry disabled by default to prevent blinking)
-- migrate to a DC-prefixed saved vars table so addon appears as "DC HLBG Addon"
DCHLBGDB = DCHLBGDB or {}
if DCHLBGDB.hudEnabled == nil then DCHLBGDB.hudEnabled = true end
if DCHLBGDB.hudScale == nil then DCHLBGDB.hudScale = 1.0 end
if DCHLBGDB.hudAlpha == nil then DCHLBGDB.hudAlpha = 0.9 end
if DCHLBGDB.showHudEverywhere == nil then DCHLBGDB.showHudEverywhere = false end
if DCHLBGDB.enableTelemetry == nil then DCHLBGDB.enableTelemetry = false end -- Disabled by default
HLBG.UI = HLBG.UI or {}
-- Use a single canonical frame name so reloads don't create multiple HUDs
if not HLBG.UI.ModernHUD or not _G['HLBG_ModernHUD'] then
    HLBG.UI.ModernHUD = CreateFrame("Frame", "HLBG_ModernHUD", UIParent)
end
local HUD = HLBG.UI.ModernHUD

-- Shared visibility predicate for the HLBG map.
-- Visibility is driven only by the recent server-reported HLBG map id so
-- the HUD follows map 1411 directly instead of client zone/subzone text.
local function IsInHLBGZone()
    if HLBG and type(HLBG.HasRecentMapPresence) == "function" then
        if HLBG.HasRecentMapPresence(60) then
            return true
        end
    end

    return false
end

-- Canonical visibility decision used by both UpdateHUDVisibility and UpdateHUD.
function HLBG.ShouldShowHUD()
    if not HUD or not DCHLBGDB or not DCHLBGDB.hudEnabled then
        return false
    end

    if DCHLBGDB.showHudEverywhere then
        return true
    end

    -- Never during a loading screen: the server adds us to the battleground on
    -- the worldport ack, so its first status lands before the map has loaded.
    if HLBG._inTransit then
        return false
    end

    -- A spectator never joins the battleground, so neither the map presence
    -- signal (until the first snapshot) nor GetBattlefieldStatus covers them.
    if HLBG._spectating then
        return true
    end

    local inZone = IsInHLBGZone()
    local inBattleground = false

    -- Only consider battlefield activity while we're already in-zone.
    if inZone and type(GetBattlefieldStatus) == "function" then
        for i = 1, 4 do
            local status = GetBattlefieldStatus(i)
            if status == "active" then
                inBattleground = true
                break
            end
        end
    end

    return inZone or inBattleground
end

-- Warmup payload handler (chat/addon messages). Accepts either a plain number of seconds
-- or a string containing a number; updates HUD state without printing to chat.
function HLBG.Warmup(payload)
    local s = tostring(payload or "")
    local n = tonumber(s:match("(%d+)") or s)
    if not n then return end

    HLBG.BattleState = "WARMUP"
    HLBG.SetStatusDuration(n)

    if type(HLBG.UpdateHUD) == 'function' then
        pcall(HLBG.UpdateHUD)
    end
end
-- Simple debug print helper (only prints when devMode is enabled in saved vars)
-- Forwards to the shared implementation in HLBG_Utils.lua. This file used to
-- carry its own copy with a narrower enable-check (devMode only, missing
-- debugLogging and _debugOverride).
local function DebugPrint(fmt, ...)
    if HLBG and type(HLBG.DebugF) == 'function' then
        HLBG.DebugF(fmt, ...)
    end
end
-- HUD Setup
HUD:SetSize(400, 136)
HUD:SetPoint("TOP", UIParent, "TOP", 0, -100)
HUD:SetMovable(true)
HUD:EnableMouse(true)
HUD:RegisterForDrag("LeftButton")
HUD:SetFrameStrata("MEDIUM")
HUD:SetFrameLevel(100)
-- Modern backdrop
HUD:SetBackdrop({
    bgFile = "Interface/Tooltips/UI-Tooltip-Background",
    edgeFile = "Interface/Tooltips/UI-Tooltip-Border",
    tile = true,
    tileSize = 16,
    edgeSize = 16,
    insets = { left = 4, right = 4, top = 4, bottom = 4 }
})
HUD:SetBackdropColor(0, 0, 0, 0.8)
HUD:SetBackdropBorderColor(0.5, 0.5, 0.5, 1)
-- Drag functionality
HUD:SetScript("OnDragStart", function(self)
    if not DCHLBGDB.hudLocked then
        self:StartMoving()
    end
end)
HUD:SetScript("OnDragStop", function(self)
    self:StopMovingOrSizing()
    -- Save position
    local point, _, relativePoint, x, y = self:GetPoint()
    DCHLBGDB.hudPosition = {
        point = point,
        relativePoint = relativePoint,
        x = x,
        y = y
    }
end)
-- Title Bar
HUD.titleBar = CreateFrame("Frame", nil, HUD)
HUD.titleBar:SetPoint("TOPLEFT", HUD, "TOPLEFT", 0, 0)
HUD.titleBar:SetPoint("TOPRIGHT", HUD, "TOPRIGHT", 0, 0)
HUD.titleBar:SetHeight(24)
HUD.titleBar:SetBackdrop({
    bgFile = "Interface/Tooltips/UI-Tooltip-Background",
    tile = true,
    tileSize = 16
})
HUD.titleBar:SetBackdropColor(0.1, 0.3, 0.5, 0.9)
-- Title text
HUD.title = HUD.titleBar:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
HUD.title:SetPoint("LEFT", HUD.titleBar, "LEFT", 8, 0)
HUD.title:SetText("DC HLBG Addon")
HUD.title:SetTextColor(1, 1, 1, 1)
-- Phase indicator (Warmup/Live/Ended)
HUD.phaseText = HUD.titleBar:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
HUD.phaseText:SetPoint("RIGHT", HUD.titleBar, "RIGHT", -8, 0)
HUD.phaseText:SetText("WARMUP")
HUD.phaseText:SetTextColor(1, 0.8, 0, 1)
-- Main content area
HUD.content = CreateFrame("Frame", nil, HUD)
HUD.content:SetPoint("TOPLEFT", HUD.titleBar, "BOTTOMLEFT", 8, -4)
HUD.content:SetPoint("BOTTOMRIGHT", HUD, "BOTTOMRIGHT", -8, 8)
-- Alliance section
HUD.allianceFrame = CreateFrame("Frame", nil, HUD.content)
HUD.allianceFrame:SetPoint("TOPLEFT", HUD.content, "TOPLEFT", 0, 0)
HUD.allianceFrame:SetSize(180, 50)
-- Alliance icon
HUD.allianceIcon = HUD.allianceFrame:CreateTexture(nil, "ARTWORK")
HUD.allianceIcon:SetSize(28, 28)
HUD.allianceIcon:SetPoint("LEFT", HUD.allianceFrame, "LEFT", 0, 0)
HUD.allianceIcon:SetTexture("Interface\\TargetingFrame\\UI-PVP-Alliance")
-- Alliance text
HUD.allianceText = HUD.allianceFrame:CreateFontString(nil, "OVERLAY", "GameFontHighlightLarge")
HUD.allianceText:SetPoint("LEFT", HUD.allianceIcon, "RIGHT", 4, 0)
HUD.allianceText:SetText("Alliance: 0")
HUD.allianceText:SetTextColor(0.12, 0.56, 1, 1) -- Alliance blue
-- Alliance player count
HUD.alliancePlayers = HUD.allianceFrame:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
HUD.alliancePlayers:SetPoint("TOPLEFT", HUD.allianceText, "BOTTOMLEFT", 0, -2)
HUD.alliancePlayers:SetText("Players: 0")
HUD.alliancePlayers:SetTextColor(0.8, 0.8, 0.8, 1)
HUD.allianceKills = HUD.allianceFrame:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
HUD.allianceKills:SetPoint("TOPLEFT", HUD.alliancePlayers, "BOTTOMLEFT", 0, -2)
HUD.allianceKills:SetText("Kills P/N: 0/0")
HUD.allianceKills:SetTextColor(0.8, 0.8, 0.8, 1)
-- Horde section
HUD.hordeFrame = CreateFrame("Frame", nil, HUD.content)
HUD.hordeFrame:SetPoint("TOPRIGHT", HUD.content, "TOPRIGHT", 0, 0)
HUD.hordeFrame:SetSize(180, 50)
-- Horde icon
HUD.hordeIcon = HUD.hordeFrame:CreateTexture(nil, "ARTWORK")
HUD.hordeIcon:SetSize(28, 28)
HUD.hordeIcon:SetPoint("RIGHT", HUD.hordeFrame, "RIGHT", 0, 0)
HUD.hordeIcon:SetTexture("Interface\\TargetingFrame\\UI-PVP-Horde")
-- Horde text
HUD.hordeText = HUD.hordeFrame:CreateFontString(nil, "OVERLAY", "GameFontHighlightLarge")
HUD.hordeText:SetPoint("RIGHT", HUD.hordeIcon, "LEFT", -4, 0)
HUD.hordeText:SetText("Horde: 0")
HUD.hordeText:SetTextColor(1, 0, 0, 1) -- Horde red
HUD.hordeText:SetJustifyH("RIGHT")
-- Horde player count
HUD.hordePlayers = HUD.hordeFrame:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
HUD.hordePlayers:SetPoint("TOPRIGHT", HUD.hordeText, "BOTTOMRIGHT", 0, -2)
HUD.hordePlayers:SetText("Players: 0")
HUD.hordePlayers:SetTextColor(0.8, 0.8, 0.8, 1)
HUD.hordePlayers:SetJustifyH("RIGHT")
HUD.hordeKills = HUD.hordeFrame:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
HUD.hordeKills:SetPoint("TOPRIGHT", HUD.hordePlayers, "BOTTOMRIGHT", 0, -2)
HUD.hordeKills:SetText("Kills P/N: 0/0")
HUD.hordeKills:SetTextColor(0.8, 0.8, 0.8, 1)
HUD.hordeKills:SetJustifyH("RIGHT")
-- Timer section (center bottom)
HUD.timerFrame = CreateFrame("Frame", nil, HUD.content)
HUD.timerFrame:SetPoint("BOTTOM", HUD.content, "BOTTOM", 0, 0)
HUD.timerFrame:SetSize(200, 40)
HUD.timerText = HUD.timerFrame:CreateFontString(nil, "OVERLAY", "GameFontNormalLarge")
HUD.timerText:SetPoint("TOP", HUD.timerFrame, "TOP", 0, -5)
HUD.timerText:SetText("Time: 0:00")
HUD.timerText:SetTextColor(1, 1, 1, 1)
HUD.timerText:SetJustifyH("CENTER")
-- Affix section
HUD.affixText = HUD.timerFrame:CreateFontString(nil, "OVERLAY", "GameFontHighlight")
HUD.affixText:SetPoint("TOP", HUD.timerText, "BOTTOM", 0, -2)
HUD.affixText:SetText("Affix: None")
HUD.affixText:SetTextColor(1, 0.82, 0, 1) -- Gold color
HUD.affixText:SetJustifyH("CENTER")
-- Telemetry section (bottom right corner when enabled)
HUD.telemetryFrame = CreateFrame("Frame", nil, HUD)
HUD.telemetryFrame:SetPoint("BOTTOMRIGHT", HUD, "BOTTOMRIGHT", -4, 4)
HUD.telemetryFrame:SetSize(80, 20)
HUD.pingText = HUD.telemetryFrame:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
HUD.pingText:SetPoint("TOPRIGHT", HUD.telemetryFrame, "TOPRIGHT", 0, 0)
HUD.pingText:SetText("Ping: 0ms")
HUD.pingText:SetTextColor(0.6, 0.8, 0.6, 1)
HUD.pingText:SetJustifyH("RIGHT")
HUD.fpsText = HUD.telemetryFrame:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
HUD.fpsText:SetPoint("BOTTOMRIGHT", HUD.telemetryFrame, "BOTTOMRIGHT", 0, 0)
HUD.fpsText:SetText("FPS: 0")
HUD.fpsText:SetTextColor(0.6, 0.8, 0.6, 1)
HUD.fpsText:SetJustifyH("RIGHT")
-- Format time function
local function formatTime(seconds)
    seconds = tonumber(seconds) or 0
    if seconds < 0 then seconds = 0 end
    if seconds >= 3600 then
        local h = math.floor(seconds / 3600)
        local m = math.floor((seconds % 3600) / 60)
        local s = seconds % 60
        return string.format("%d:%02d:%02d", h, m, s)
    else
        local m = math.floor(seconds / 60)
        local s = seconds % 60
        return string.format("%d:%02d", m, s)
    end
end

local function NormalizeHUDPhaseToken(phase)
    local token = tostring(phase or ""):upper()

    if token == "WARMUP" then
        return "WARMUP"
    end

    if token == "BATTLE" or token == "LIVE" or token == "ACTIVE"
        or token == "IN_PROGRESS" then
        return "BATTLE"
    end

    if token == "ENDED" or token == "FINISHED" then
        return "ENDED"
    end

    return "IDLE"
end

-- Seconds left now, from the last status the server sent.
local function StatusTimeLeft(status)
    local seconds = tonumber(status.DURATION)
    if not seconds then
        return nil
    end

    local receivedAt = tonumber(status.durationAt)
    if receivedAt then
        seconds = seconds - (time() - receivedAt)
    end

    return seconds > 0 and seconds or 0
end

local function ComputeSyncedTimeLeft(currentTime)
    if not HLBG._timerSync then
        return 0
    end

    local endTime = tonumber(HLBG._timerSync.lastServerEnd) or 0
    if endTime <= 0 then
        return 0
    end

    local now = tonumber(currentTime) or time()
    local timeLeft = endTime - now + (tonumber(HLBG._timerSync.clientOffset) or 0)
    if timeLeft < 0 then
        return 0
    end

    local maxTime = 2 * 3600
    if timeLeft > maxTime then
        return maxTime
    end

    return timeLeft
end

local function RefreshHUDTimerText(currentTime)
    if not HUD or not HUD.timerText then
        return
    end

    local displaySeconds = math.ceil(ComputeSyncedTimeLeft(currentTime))
    if displaySeconds < 0 then
        displaySeconds = 0
    end

    if HUD._lastDisplayedTimerSeconds == displaySeconds then
        return
    end

    HUD._lastDisplayedTimerSeconds = displaySeconds
    HUD.timerText:SetText("Time: " .. formatTime(displaySeconds))
end

local function StartHUDTimerTicker()
    if C_Timer and type(C_Timer.NewTicker) == 'function' then
        if HLBG._hudTimerTicker and HLBG._hudTimerTicker.Cancel then
            pcall(function() HLBG._hudTimerTicker:Cancel() end)
        end

        HLBG._hudTimerTicker = C_Timer.NewTicker(HUD_TIMER_REFRESH_INTERVAL, function()
            if HUD and HUD.IsVisible and HUD:IsVisible() then
                RefreshHUDTimerText()
            end
        end)
        return
    end

    if HLBG._hudTimerFrame then
        return
    end

    HLBG._hudTimerFrame = CreateFrame("Frame")
    HLBG._hudTimerFrame:SetScript("OnUpdate", function(self, elapsed)
        self.elapsed = (self.elapsed or 0) + (elapsed or 0)
        if self.elapsed < HUD_TIMER_REFRESH_INTERVAL then
            return
        end

        self.elapsed = 0
        if HUD and HUD.IsVisible and HUD:IsVisible() then
            RefreshHUDTimerText()
        end
    end)
end
-- Update HUD data with throttling to prevent blinking
function HLBG.UpdateModernHUD(data)
    if not HUD then
        if DEFAULT_CHAT_FRAME and DEFAULT_CHAT_FRAME.AddMessage then
            DEFAULT_CHAT_FRAME:AddMessage("|cFFFF0000[UpdateModernHUD ERROR]|r HUD frame is nil!")
        end
        return
    end
    -- Emergency freeze check - can be enabled via /hlbgdebug freezehud
    if HLBG._freezeHUD then return end
    -- allow updates even when HUD hidden so telemetry and internal state stay consistent
    data = data or {}
    -- Update resources
    local allianceRes = tonumber(data.allianceResources or data.A or 0) or 0
    local hordeRes = tonumber(data.hordeResources or data.H or 0) or 0
    DebugPrint("|cFFFFAA00[UpdateModernHUD]|r Input: A=%s H=%s allianceRes=%d hordeRes=%d",
            tostring(data.A), tostring(data.allianceResources), allianceRes, hordeRes)
    -- Clamp resources to sane bounds to avoid occasional spikes from malformed input.
    -- The bound is only a garbage filter and must NOT encode a balance number:
    -- the starting pool is server config (HinterlandBG.Resources.*) and has
    -- already been raised past the old hard limit of 500, which pinned the HUD
    -- at "500" for the whole first half of every match.
    local RESOURCE_DISPLAY_CAP = 1000000
    local function clamp(v, lo, hi) if v < lo then return lo elseif v > hi then return hi else return v end end
    allianceRes = clamp(math.floor(allianceRes), 0, RESOURCE_DISPLAY_CAP)
    hordeRes = clamp(math.floor(hordeRes), 0, RESOURCE_DISPLAY_CAP)
    -- Check HUD text elements exist; report only if devMode enabled
    if not HUD.allianceText or not HUD.hordeText then
        DebugPrint("|cFFFF0000[UpdateModernHUD ERROR]|r HUD elements missing! allianceText=%s hordeText=%s",
            tostring(HUD.allianceText ~= nil), tostring(HUD.hordeText ~= nil))
        return
    end
    HUD.allianceText:SetText("Alliance: " .. allianceRes)
    HUD.hordeText:SetText("Horde: " .. hordeRes)
    DebugPrint("|cFF00FF00[UpdateModernHUD]|r Set text: Alliance=%s Horde=%s",
            HUD.allianceText:GetText(), HUD.hordeText:GetText())
        -- Update player counts (optional). If not provided, show '-' instead of 0.
        local alliancePlayers = tonumber(data.alliancePlayers or data.APC or "")
        local hordePlayers = tonumber(data.hordePlayers or data.HPC or "")
        local alliancePlayerKills = tonumber(data.alliancePlayerKills or data.allianceKills or data.aKills or "")
        local hordePlayerKills = tonumber(data.hordePlayerKills or data.hordeKills or data.hKills or "")
        local allianceNpcKills = tonumber(data.allianceNpcKills or data.aNpcKills or "")
        local hordeNpcKills = tonumber(data.hordeNpcKills or data.hNpcKills or "")
        HUD.alliancePlayers:SetText("Players: " .. (alliancePlayers ~= nil and tostring(alliancePlayers) or "-"))
        HUD.hordePlayers:SetText("Players: " .. (hordePlayers ~= nil and tostring(hordePlayers) or "-"))
        HUD.allianceKills:SetText(string.format("Kills P/N: %s/%s",
            alliancePlayerKills ~= nil and tostring(alliancePlayerKills) or "-",
            allianceNpcKills ~= nil and tostring(allianceNpcKills) or "-"))
        HUD.hordeKills:SetText(string.format("Kills P/N: %s/%s",
            hordePlayerKills ~= nil and tostring(hordePlayerKills) or "-",
            hordeNpcKills ~= nil and tostring(hordeNpcKills) or "-"))
        DebugPrint("|cFF00FF00[UpdateModernHUD]|r Players: Alliance=%s Horde=%s (APC=%s HPC=%s)",
            tostring(alliancePlayers), tostring(hordePlayers), tostring(data.APC), tostring(data.HPC))

        local totalPlayers = (alliancePlayers or 0) + (hordePlayers or 0)
    local phase = data.phase or "UNKNOWN"
        local hasPlayerCounts = (alliancePlayers ~= nil) or (hordePlayers ~= nil)
    local suppressActivePhase = hasPlayerCounts and (totalPlayers <= 0) and (phase == "WARMUP" or phase == "BATTLE" or phase == "LIVE")
    if suppressActivePhase then
        phase = "IDLE"
    end
    -- Update timer - CRITICAL FIX: END is epoch timestamp, convert to remaining seconds
    -- Timer sync: Store server END timestamp and sync every 30s to prevent client drift
    if not HLBG._timerSync then
        HLBG._timerSync = { lastServerEnd = 0, lastSyncTime = 0, clientOffset = 0 }
    end
    local currentTime = time()  -- Current epoch time
    local rawTime = tonumber((not suppressActivePhase and (data.END or data.timeLeft)) or 0) or 0

    -- Accept either:
    -- - END as an epoch timestamp (preferred)
    -- - timeLeft as remaining seconds (common from worldstate readers)
    local endTime = rawTime
    if rawTime > 0 and rawTime < 1000000000 then
        endTime = currentTime + rawTime

        local lastServerEnd = tonumber(HLBG._timerSync.lastServerEnd) or 0
        if lastServerEnd > 0 and endTime > lastServerEnd
            and (endTime - lastServerEnd) <= HUD_TIMER_EXTENSION_GRACE_SECONDS then
            -- Repeated relative countdown values can arrive without a fresh timer sync.
            -- Keep the older server end time so the local countdown does not jump backward.
            endTime = lastServerEnd
        end
    end
    -- If we have a new END timestamp from server, resync
    if endTime > 0 and endTime ~= HLBG._timerSync.lastServerEnd then
        HLBG._timerSync.lastServerEnd = endTime
        HLBG._timerSync.lastSyncTime = currentTime
        HLBG._timerSync.clientOffset = 0 -- Reset offset on fresh server data
    end
    -- Calculate remaining time with drift compensation
    local timeLeft = endTime - currentTime + HLBG._timerSync.clientOffset
    -- Periodic sync check (every 30 seconds) - auto-correct drift
    local timeSinceSync = currentTime - HLBG._timerSync.lastSyncTime
    if timeSinceSync >= 30 and endTime > 0 then
        -- Recompute expected vs actual
        local expected = HLBG._timerSync.lastServerEnd - currentTime
        local actual = timeLeft
        local drift = expected - actual
        if math.abs(drift) > 2 then -- More than 2 second drift
            HLBG._timerSync.clientOffset = drift
            timeLeft = expected
            DebugPrint("|cFFFFAA00[Timer Sync]|r Corrected %+.1fs drift", drift)
        end
        HLBG._timerSync.lastSyncTime = currentTime
    end
    -- Clamp to sane values
    if timeLeft < 0 then timeLeft = 0 end
    local MAX_TIME = 2 * 3600 -- 2 hours maximum
    if timeLeft > MAX_TIME then timeLeft = MAX_TIME end
    if (not HLBG._lastTimerDebug or (currentTime - HLBG._lastTimerDebug) >= 10) then
        DebugPrint("|cFF00FF00[UpdateModernHUD]|r Timer: END=%d current=%d remaining=%d offset=%+.1f",
            endTime, currentTime, timeLeft, HLBG._timerSync.clientOffset)
        HLBG._lastTimerDebug = currentTime
    end
    RefreshHUDTimerText(currentTime)
    -- Update phase
    if phase == "WARMUP" then
        HUD.phaseText:SetText("WARMUP")
        HUD.phaseText:SetTextColor(1, 0.8, 0, 1) -- Yellow
    elseif phase == "BATTLE" or phase == "LIVE" then
        HUD.phaseText:SetText("BATTLE")
        HUD.phaseText:SetTextColor(1, 0.2, 0.2, 1) -- Red
    elseif phase == "ENDED" then
        HUD.phaseText:SetText("ENDED")
        HUD.phaseText:SetTextColor(0.6, 0.6, 0.6, 1) -- Gray
    else
        HUD.phaseText:SetText("IDLE")
        HUD.phaseText:SetTextColor(0.8, 0.8, 0.8, 1) -- Light gray
    end
    -- Update affix (prefer explicit name, then authoritative affixName, then affixId -> name)
    local affixName = data.affixName or data.affix or nil
    if affixName ~= nil then
        local affixNum = tonumber(affixName)
        if affixNum and type(HLBG.GetAffixName) == "function" then
            local ok, res = pcall(function() return HLBG.GetAffixName(affixNum) end)
            if ok and res then affixName = res end
        end
    end
    if not affixName and data.affixId then
        if type(HLBG.GetAffixName) == "function" then
            local ok, res = pcall(function() return HLBG.GetAffixName(data.affixId) end)
            if ok and res then affixName = res end
        else
            affixName = tostring(data.affixId)
        end
    end
    if not affixName then affixName = "None" end
    HUD.affixText:SetText("Affix: " .. affixName)

    -- Affixes now carry real effects, so surface what the active one does.
    -- Resolve the description by name, since affixName may already have been
    -- turned into a string above.
    local affixDesc = ""
    if type(HLBG.GetAffixDescription) == "function" and type(HLBG.AFFIX_NAMES) == "table" then
        for id, name in pairs(HLBG.AFFIX_NAMES) do
            if name == affixName then
                local ok, res = pcall(function() return HLBG.GetAffixDescription(id) end)
                if ok and res then affixDesc = res end
                break
            end
        end
    end

    if HUD.affixText.SetScript then
        if affixDesc ~= "" then
            HUD.affixText:EnableMouse(true)
            HUD.affixText:SetScript("OnEnter", function(self)
                if not GameTooltip then return end
                GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
                GameTooltip:AddLine(affixName, 1, 0.82, 0)
                GameTooltip:AddLine(affixDesc, 1, 1, 1, true)
                GameTooltip:Show()
            end)
            HUD.affixText:SetScript("OnLeave", function()
                if GameTooltip then GameTooltip:Hide() end
            end)
        else
            HUD.affixText:EnableMouse(false)
            HUD.affixText:SetScript("OnEnter", nil)
            HUD.affixText:SetScript("OnLeave", nil)
        end
    end
    -- Update telemetry if enabled
    if DCHLBGDB.enableTelemetry then
        HUD.telemetryFrame:Show()
        -- Get ping
        local _, _, lagHome, lagWorld = GetNetStats()
        local ping = lagWorld or lagHome or 0
        HUD.pingText:SetText(string.format("Ping: %dms", ping))
        -- Color code ping
        if ping < 50 then
            HUD.pingText:SetTextColor(0.2, 1, 0.2, 1) -- Green
        elseif ping < 100 then
            HUD.pingText:SetTextColor(1, 1, 0.2, 1) -- Yellow
        else
            HUD.pingText:SetTextColor(1, 0.2, 0.2, 1) -- Red
        end
        -- Get FPS
        local fps = GetFramerate()
        HUD.fpsText:SetText(string.format("FPS: %d", fps))
        -- Color code FPS
        if fps >= 60 then
            HUD.fpsText:SetTextColor(0.2, 1, 0.2, 1) -- Green
        elseif fps >= 30 then
            HUD.fpsText:SetTextColor(1, 1, 0.2, 1) -- Yellow
        else
            HUD.fpsText:SetTextColor(1, 0.2, 0.2, 1) -- Red
        end
    else
        HUD.telemetryFrame:Hide()
    end
end
-- Apply HUD settings
function HLBG.ApplyHUDSettings()
    if not HUD then return end
    -- Apply scale
    HUD:SetScale(DCHLBGDB.hudScale or 1.0)
    -- Apply alpha
    HUD:SetAlpha(DCHLBGDB.hudAlpha or 0.9)
    -- Apply position
    local pos = DCHLBGDB.hudPosition
    if type(pos) == "string" then
        -- One of the places of the options dropdown; dragging stores a table.
        HUD:ClearAllPoints()
        HUD:SetPoint(pos, UIParent, pos,
            (pos:find("LEFT") and 20) or (pos:find("RIGHT") and -20) or 0,
            pos:find("BOTTOM") and 100 or -100)
    elseif type(pos) == "table" then
        HUD:ClearAllPoints()
        HUD:SetPoint(pos.point or "TOP", UIParent, pos.relativePoint or "TOP", pos.x or 0, pos.y or -100)
    end
    -- Apply font size
    local fontSize = DCHLBGDB.fontSize or "Normal"
    local fontTemplate = "GameFontHighlight"
    if fontSize == "Small" then
        fontTemplate = "GameFontHighlightSmall"
    elseif fontSize == "Large" then
        fontTemplate = "GameFontHighlightLarge"
    end
    -- Update font templates (simplified approach)
    if HUD.allianceText then
        HUD.allianceText:SetFontObject(fontTemplate)
    end
    if HUD.hordeText then
        HUD.hordeText:SetFontObject(fontTemplate)
    end
end
-- Show/Hide HUD based on settings and conditions
function HLBG.UpdateHUDVisibility()
    if not HUD then return end
    -- Check if HUD is enabled
    if not DCHLBGDB.hudEnabled then
        HUD:Hide()
        return
    end
    -- Check location restrictions
    local shouldShow = (type(HLBG.ShouldShowHUD) == 'function') and HLBG.ShouldShowHUD() or false

    -- DEBUG: Log visibility decision (dev only)
    if DCHLBGDB and DCHLBGDB.devMode and DEFAULT_CHAT_FRAME and DEFAULT_CHAT_FRAME.AddMessage then
        local zone = GetRealZoneText and GetRealZoneText() or "unknown"
        local sub = GetSubZoneText and GetSubZoneText() or ""
        DEFAULT_CHAT_FRAME:AddMessage(string.format("|cFFFFAA00[HUD Visibility]|r Zone=%s Sub=%s shouldShow=%s",
            tostring(zone), tostring(sub), tostring(shouldShow)))
    end
    if shouldShow then
        HUD:Show()
    else
        HUD:Hide()
    end
end
-- Initialize HUD
function HLBG.InitializeModernHUD()
    -- Apply saved settings
    HLBG.ApplyHUDSettings()
    StartHUDTimerTicker()
    -- Set up event handlers
    HUD:RegisterEvent("PLAYER_ENTERING_WORLD")
    HUD:RegisterEvent("ZONE_CHANGED_NEW_AREA")
    HUD:SetScript("OnEvent", function(self, event, ...)
        if event == "PLAYER_ENTERING_WORLD" or event == "ZONE_CHANGED_NEW_AREA" then
            HLBG.After(1, HLBG.UpdateHUDVisibility)
        end
    end)
    -- Telemetry refresh: prefer ticker over OnUpdate (avoid per-frame overhead)
    if DCHLBGDB.enableTelemetry then
        if C_Timer and type(C_Timer.NewTicker) == 'function' then
            -- Cancel any previous ticker (e.g., /reload)
            if HLBG._telemetryTicker and HLBG._telemetryTicker.Cancel then
                pcall(function() HLBG._telemetryTicker:Cancel() end)
            end
            HLBG._telemetryTicker = C_Timer.NewTicker(5, function()
                if HUD and HUD.IsVisible and HUD:IsVisible() then
                    HLBG.UpdateModernHUD() -- Update telemetry portion
                end
            end)
        else
            -- Fallback: older clients without ticker
            local telemetryFrame = CreateFrame("Frame")
            telemetryFrame:SetScript("OnUpdate", function(self, elapsed)
                self.elapsed = (self.elapsed or 0) + (elapsed or 0)
                if self.elapsed >= 5 then
                    self.elapsed = 0
                    if HUD and HUD.IsVisible and HUD:IsVisible() then
                        HLBG.UpdateModernHUD()
                    end
                end
            end)
        end
    end
    -- Initial visibility check
    HLBG.UpdateHUDVisibility()
    -- Show initial data
    HLBG.UpdateModernHUD()
end
HLBG.UpdateHUD = function()
    local dev = (HLBG and HLBG._devMode) or (DCHLBGDB and DCHLBGDB.devMode)
    if dev then DebugPrint("|cFFAA00FF[UpdateHUD]|r Called") end
    -- Throttle updates to prevent blinking (max once per 1 second - reduced from 3s)
    local now = GetTime()
    HLBG._lastHUDUpdate = HLBG._lastHUDUpdate or 0
    local timeSinceLastUpdate = now - HLBG._lastHUDUpdate
    if timeSinceLastUpdate < 1.0 then
        if dev then
            DebugPrint("|cFFFFAA00[UpdateHUD THROTTLED]|r Deferred (%.1fs since last update, need 1.0s)", timeSinceLastUpdate)
        end

        -- Trailing edge, not a plain drop. The server can push two status
        -- packets in a single world tick, and the SECOND one carries the newer
        -- state - at the warmup/battle transition it is the one holding the
        -- real match timer. Dropping it outright froze the countdown until the
        -- next server heartbeat 30 seconds later. Re-running once the window
        -- closes keeps the anti-blink throttle and still lands the last value.
        if not HLBG._hudUpdatePending then
            local delay = 1.0 - timeSinceLastUpdate
            if delay < 0.05 then
                delay = 0.05
            end

            HLBG._hudUpdatePending = true
            HLBG.After(delay, function()
                HLBG._hudUpdatePending = false
                if type(HLBG.UpdateHUD) == 'function' then
                    HLBG.UpdateHUD()
                end
            end)
        end

        return -- Skip this pass to prevent blinking; the deferred run covers it
    end
    HLBG._lastHUDUpdate = now
    if dev then DebugPrint("|cFF00FFAA[UpdateHUD]|r Proceeding (throttle passed)") end
    -- The shared resource table (HLBG_Handlers) and the last status message.
    local status = HLBG._lastStatus or {}
    local res = HLBG.RES or {}
    local finalData = {
        allianceResources = tonumber(res.A) or tonumber(status.A) or 0,
        hordeResources = tonumber(res.H) or tonumber(status.H) or 0,
        timeLeft = StatusTimeLeft(status) or tonumber(res.END) or 1800,
        -- Player counts are optional; do not default to 0.
        alliancePlayers = status.APC or status.APlayers,
        hordePlayers = status.HPC or status.HPlayers,
        alliancePlayerKills = status.alliancePlayerKills or status.allianceKills,
        hordePlayerKills = status.hordePlayerKills or status.hordeKills,
        allianceNpcKills = status.allianceNpcKills,
        hordeNpcKills = status.hordeNpcKills,
        affixName = status.AFF or status.affixName or HLBG._affixText or "None",
        phase = NormalizeHUDPhaseToken(HLBG.BattleState)
    }
    -- EXTENSIVE DEBUG: Log final combined data
    if dev then
        DebugPrint("|cFF00FFAA[UpdateHUD FINAL]|r A=%d H=%d Time=%d",
            finalData.allianceResources, finalData.hordeResources, finalData.timeLeft)
    end
    -- Update the HUD with stable, non-blinking data
    if type(HLBG.UpdateModernHUD) == 'function' then
        if dev then DebugPrint("|cFF00FFAA[UpdateHUD]|r Calling UpdateModernHUD with finalData") end
        
        -- ONLY show HUD if we should show it (zone check)
        if HUD then
            local shouldShowHUD = (type(HLBG.ShouldShowHUD) == 'function') and HLBG.ShouldShowHUD() or false
            if shouldShowHUD then
                HUD:Show()
                HUD:SetAlpha(DCHLBGDB.hudAlpha or 0.9)
                if dev then
                    DebugPrint("|cFFFFAA00[UpdateHUD]|r HUD shown (in Hinterlands) alpha=%.2f", HUD:GetAlpha())
                end
            else
                HUD:Hide()
                if dev then DebugPrint("|cFFFFAA00[UpdateHUD]|r HUD hidden (not in Hinterlands)") end
                return -- Don't update HUD content if it's hidden
            end
        end
        
        -- Call UpdateModernHUD
        local success, err = pcall(function()
            HLBG.UpdateModernHUD(finalData)
        end)
        if not success then
            if DEFAULT_CHAT_FRAME and DEFAULT_CHAT_FRAME.AddMessage then
                DEFAULT_CHAT_FRAME:AddMessage(string.format("|cFFFF0000[UpdateHUD ERROR]|r UpdateModernHUD failed: %s", tostring(err)))
            end
        end
    else
        if DEFAULT_CHAT_FRAME and DEFAULT_CHAT_FRAME.AddMessage then
            DEFAULT_CHAT_FRAME:AddMessage(string.format("|cFFFF0000[UpdateHUD ERROR]|r UpdateModernHUD not found! Type: %s", type(HLBG.UpdateModernHUD)))
        end
    end
end
-- Event handler for worldstate updates (throttled to prevent blinking)
local wsFrame = CreateFrame("Frame")
wsFrame:RegisterEvent("UPDATE_WORLD_STATES")
wsFrame:RegisterEvent("WORLD_STATE_UI_TIMER_UPDATE")
wsFrame:SetScript("OnEvent", function(self, event)
    if event == "UPDATE_WORLD_STATES" or event == "WORLD_STATE_UI_TIMER_UPDATE" then
        -- Don't override test data - check if we're in test mode
        if HLBG._testDataActive then
            return -- Skip worldstate updates when test data is active
        end
        -- Coalesce bursts of worldstate events into one scheduled update.
        if HLBG.UpdateHUD then
            if HLBG._wsHudUpdatePending then return end
            HLBG._wsHudUpdatePending = true
            HLBG.After(0.15, function()
                HLBG._wsHudUpdatePending = false
                if HLBG and HLBG.UpdateHUD then
                    HLBG.UpdateHUD()
                end
            end)
        end
    end
end)
-- The saved settings exist only once the addon has loaded: start at login.
do
    local initFrame = CreateFrame("Frame")
    initFrame:RegisterEvent("PLAYER_LOGIN")
    initFrame:SetScript("OnEvent", function(self)
        self:UnregisterEvent("PLAYER_LOGIN")
        if type(HLBG.LoadSettings) == "function" then
            HLBG.LoadSettings()
        end
        HLBG.InitializeModernHUD()
    end)
end
_G.HLBG = HLBG
