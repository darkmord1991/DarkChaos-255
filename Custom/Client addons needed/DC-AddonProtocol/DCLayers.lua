-- DCLayers.lua - the layer of the player, and a change that is coming.
--
-- A continent with many players exists several times (layers). The server says which one the player is on and tells a
-- change some time before (module LAYR, AddonExtension/dc_addon_layers.cpp). DC-QOS shows the notice, DC-InfoBar the
-- number; either works without the other, and what both need is here once: the message, the countdown, the texts and
-- "go now". Nothing is asked of the server before one of them registers.

local DC = DCAddonProtocol
if not DC then
    return
end

local MODULE = DC.Module.LAYERS
local OP = DC.Opcode.Layers

local MODULE_DISABLED = 2       -- ErrorCode::MODULE_DISABLED

local FIRST_ASK_DELAY = 2       -- after a loading screen, so that the handshake is through
local ASK_INTERVAL = 5
local MAX_ASKS = 10
local RENEW_INTERVAL = 120      -- the server forgets after five minutes who shows the notices
local GO_INTERVAL = 1

local Layers = { listeners = {} }
DC.Layers = Layers

local frame = CreateFrame("Frame")
frame:Hide()

-- After "You change to layer 2 ...", by what the change waits for. Everything else passes in a moment.
local WAIT_TEXTS = {
    dead = "once you are alive again",
    fight = "after the fight",
    afterfight = "shortly after the fight",
    duel = "after the duel",
    flight = "after the flight",
    ship = "once you have left the ship",
    vehicle = "once you have left the vehicle",
    control = "once you can move freely again",
    held = "once the event here is over",
    cast = "after your spell",
    window = "once the loot or trade window is closed",
    loot = "once you have taken your loot",
    portal = "once the portal has closed",
    scene = "once the creature you summoned is done",
}

local REASON_TEXTS = {
    group = "Your group is there.",
    follow = "The player you go to is there.",
    place = "The event here is on that layer only.",
    closing = "Your layer is closing.",
    order = "A game master moves you.",
}
local OTHER_REASON = "The server shares out its players again."

Layers.EXPLANATION = "Many players share this land, so it exists several times. Each copy is a layer. You meet the players of your own layer; your group is always brought together."

-- ============================================================
-- Texts
-- ============================================================

-- "45 sec", "12 min"
function Layers:FormatTime(seconds)
    if seconds > 90 then
        return string.format("%d min", math.ceil(seconds / 60))
    end
    return string.format("%d sec", math.max(1, math.ceil(seconds)))
end

-- Seconds left of the countdown, 0 without one
function Layers:GetTimeLeft()
    local change = self.state and self.state.change
    return change and change.endsAt and math.max(0, change.endsAt - GetTime()) or 0
end

-- "You change to layer 2 in 12 sec", or what it waits for once the time is up
function Layers:GetChangeText()
    local change = self.state and self.state.change
    if not change then
        return ""
    end

    local left = self:GetTimeLeft()
    local when = left > 0 and "in " .. self:FormatTime(left) or WAIT_TEXTS[change.blocker] or "in a moment"
    return string.format("You change to layer %d %s", change.to, when)
end

-- The same for a reminder: "Layer 2 in 25 min"
function Layers:GetShortChangeText()
    local change = self.state and self.state.change
    local left = self:GetTimeLeft()
    if not change or left <= 0 then
        return self:GetChangeText()
    end
    return string.format("Layer %d in %s", change.to, self:FormatTime(left))
end

function Layers:GetReasonText()
    local change = self.state and self.state.change
    return change and (REASON_TEXTS[change.reason] or OTHER_REASON) or ""
end

-- ============================================================
-- Go now
-- ============================================================

-- Whether a click may end the countdown, and if not, why
function Layers:CanGoNow()
    local change = self.state and self.state.change
    if not change then
        return false, "No change is coming."
    end
    if self:GetTimeLeft() <= 0 then
        return false, "This happens by itself."
    end
    if not change.mayGoNow then
        return false, "This change cannot come earlier."
    end
    if UnitAffectingCombat("player") then
        return false, "You cannot change the layer in combat."
    end
    return true
end

function Layers:GoNow()
    local can, why = self:CanGoNow()
    local now = GetTime()
    if can and now - (self.wentAt or -GO_INTERVAL) >= GO_INTERVAL then
        self.wentAt = now
        DC:Request(MODULE, OP.CMSG_GO_NOW, {})
    end
    return can, why
end

local function OnGoResult(data)
    if type(data) == "table" and data.ok ~= true and UIErrorsFrame then
        UIErrorsFrame:AddMessage("You cannot change the layer now.", 1, 0.1, 0.1, 1)
    end
end

-- ============================================================
-- The state
-- ============================================================

-- { map, mapName, layer, open, max, isClosing, change = { to, reason, blocker, mayGoNow, endsAt, since } }
-- max 1: a map without layers. change: only while one is coming, endsAt only with a countdown.
local function ReadState(data, before)
    local state = {
        map = tonumber(data.m) or 0,
        mapName = tostring(data.n or ""),
        layer = tonumber(data.l) or 1,
        open = tonumber(data.o) or 1,
        max = tonumber(data.x) or 1,
        isClosing = data.c == true,
    }

    local to = tonumber(data.to)
    if to then
        local now = GetTime()
        local left = (tonumber(data.t) or 0) / 1000
        local old = before and before.map == state.map and before.change
        local isSame = old and old.to == to and old.reason == data.r
        state.change = {
            to = to,
            reason = data.r,
            blocker = data.b,
            mayGoNow = data.g == true,
            endsAt = left > 0 and now + left or nil,
            since = isSame and old.since or now,
        }
    end
    return state
end

-- event: "done" when the player came to another layer, "off" when a change is not needed any more
local function OnState(data)
    if type(data) ~= "table" or not data.m then
        return
    end

    if not Layers.state then
        frame.wait = RENEW_INTERVAL
    end
    Layers.state = ReadState(data, Layers.state)
    for _, listener in ipairs(Layers.listeners) do
        local ok, err = pcall(listener, Layers.state, data.e, data.why)
        if not ok then
            geterrorhandler()(err)
        end
    end
end

-- ============================================================
-- Asking the server
-- ============================================================

local function Ask()
    DC:Request(MODULE, OP.CMSG_WATCH, { n = Layers.showsNotices })
end

-- Until the first answer, then only to say again that this client shows the notices
frame:SetScript("OnUpdate", function(self, elapsed)
    self.wait = self.wait - elapsed
    if self.wait > 0 then
        return
    end

    if Layers.state then
        self.wait = RENEW_INTERVAL
        if Layers.showsNotices then
            Ask()
        end
    elseif self.asks < MAX_ASKS then
        self.asks = self.asks + 1
        self.wait = ASK_INTERVAL
        if DC:IsConnected() then
            Ask()
        end
    else
        self:Hide()
    end
end)

frame:SetScript("OnEvent", function(self)
    if not Layers.state and not Layers.isRefused and #Layers.listeners > 0 then
        self.asks, self.wait = 0, FIRST_ASK_DELAY
        self:Show()
    end
end)

local function Start()
    DC:RegisterHandler(MODULE, OP.SMSG_STATE, OnState)
    DC:RegisterHandler(MODULE, OP.SMSG_GO_RESULT, OnGoResult)

    -- A server that does not know layers says so once, and nobody has to read it.
    DC:RegisterErrorHandler(MODULE, function(code)
        if code == MODULE_DISABLED then
            Layers.isRefused = true
            frame:Hide()
        end
    end)

    frame:RegisterEvent("PLAYER_ENTERING_WORLD")
    if IsLoggedIn() then
        frame:GetScript("OnEvent")(frame)
    end
end

-- listener(state, event, reason): with every message, see OnState. Called at once when the state is known.
function Layers:RegisterListener(listener)
    table.insert(self.listeners, listener)
    if #self.listeners == 1 then
        Start()
    elseif self.state then
        listener(self.state)
    end
end

-- The server writes chat lines for a player whose client shows no notices.
function Layers:SetShowsNotices(shows)
    if self.showsNotices ~= shows then
        self.showsNotices = shows
        if self.state then
            Ask()
        end
    end
end
