--[[----------------------------------------------------------------------------------------------
DCGlueCamera.lua -- Ascension-style camera framing for the glue screens (create + select).

What it does:
  * CREATE: the whole character as large as the picture allows (t = 0); customizing face, hair or facial
    features eases in to the head (t = 1), touching the skin axis (or changing race/gender) eases back out.
  * Either screen: the scroll wheel is a free zoom across that range and on to a close-up (t = 2).
  * SELECT: the stock framing at t = 0.

How it works:
  * The background never moves. DCSetGlueCharOffset moves the character model in its scene and DCSetGlueZoom narrows
    the scene camera's field of view; both natives persist, so an applied framing needs no re-assert.
  * Where the camera, the character's place and each race's head are is measured in the running client and kept in
    DCGlueCameraData.lua (run_checks.py --create-measure in the client repository writes it). From that the framing is
    computed for the picture's width and height as they are: the head in the middle at the same size for every race,
    also while the character is turned; the body between Config.bodyTop and Config.bodyFeet, on the ground.
  * The head is brought to the camera only as near as a portrait is taken (Config.portrait); the rest is zoom. Closer,
    a wide-angle scene bends the face, and the scene's lights no longer reach it.
  * A race or scene the table does not know gets the constant framing at the end of FramingAt.

Load order: after DCCharCustomize.lua (its functions are wrapped at install time), before
DCCharCreateUI/Layout (the layout calls DCGlueCamera.OnStageChanged). Select-screen hooks are
installed on the driver's first tick, by which point every GlueXML file has loaded regardless of
GlueXML.toc order.

Degradation: without DCSetGlueZoom the head view is made by distance alone and t stops at 1. If the offset
apply errors 20 times running the module disables itself and the screens behave stock.
------------------------------------------------------------------------------------------------]]

DCGlueCamera = {}

DCGlueCamera.Config = {
	enabled = true,
	-- The in-screen tuning panel; off for play.
	tune = false,

	-- Framing progress `t` eases toward its goal with frame-rate-independent exponential
	-- smoothing (replaces the old fixed-duration tween: the mouse wheel needs to retarget
	-- mid-flight, which a from/to/start tween cannot do without restarting the ease).
	-- Higher = snappier; 9 lands a wheel notch as a ~0.2s glide.
	zoomSmooth = 9.0,
	wheelStep = 0.12,         -- t added per wheel notch
	wheelEnabled = true,      -- scroll-wheel free zoom on the glue screens
	wheelOnSelect = true,     -- ... including the character-select screen

	-- Framings, in shares of the picture's height. The body: no higher and no lower than these, and no taller than
	-- bodySize; a figure under bodyTall (model units) stays smaller by the square root of its height, so that a gnome
	-- does not stand as tall as a tauren.
	bodyTop = 0.06,
	bodyFeet = 0.93,          -- above the rotate buttons
	bodySize = 0.86,
	bodyTall = 1.9,
	-- The head: the bare head's height and its middle's place from the top at t = 1 and t = 2. A tall hair style or
	-- horns may make it smaller, down to headLeast.
	headSize = 0.42, headAt = 0.44,
	closeSize = 0.76, closeAt = 0.46,
	headRoom = 0.02, headLeast = 0.34,
	portrait = 6,             -- the camera's distance in heights of the head
	-- ... but no nearer than this in the scenes whose own lights shine on the character's place alone
	near = { nightelf = 3.7, lightforgeddraenei = 2.2, scourge = 2.7 },
	-- Without measures: offsets in model units, and the close-up's zoom
	bodyForward = 0.45, faceForward = 3.0, faceUp = -0.5,
	extraZoom = 2.0,
}

local AXIS_SKIN = 1

local cfg = DCGlueCamera.Config

-- ---------------------------------------------------------------------------------- screen state

-- name -> { frame, cur = {a1,a2,a3,zoom}, t, tGoal, settled }
--   t is the framing progress: 0 = body, 1 = face, 2 = close-up. Everything the player does moves
--   tGoal; the driver eases t toward it and derives the whole framing from t, so that the wheel can
--   retarget mid-flight.
local screens = {}

local function GetScreen(name)
	local state = screens[name]
	if state then
		return state
	end
	local frame = _G[name]
	if not (frame and frame.SetPosition) then
		return nil
	end
	state = { frame = frame, cur = { 0, 0, 0, 1 }, t = 0, tGoal = 0, settled = false }
	screens[name] = state
	return state
end

-- Diagnostics, shown live by the tuning panel. A transient SetPosition failure must NOT kill the
-- module (an earlier build disabled itself on the first failure, which presents exactly like "the
-- zoom snaps back and never works again"); only a solid streak of failures disables it.
local stats = { applies = 0, failures = 0, modelFrames = 0, lastError = nil }
DCGlueCamera.Stats = stats

-- Moves the glue CHARACTER model, a separate object from the ModelFFX widget's scene model. A client without it falls
-- back to the frame's SetPosition, which moves the whole scene and has to be re-asserted every tick.
local nativeCharOffset = type(DCSetGlueCharOffset) == "function" and DCSetGlueCharOffset or nil
-- Narrows the scene camera's field of view
local nativeZoom = type(DCSetGlueZoom) == "function" and DCSetGlueZoom or nil
DCGlueCamera.HasOpticalZoom = nativeZoom ~= nil

-- Last zoom pushed to the native, so an unchanged frame costs no call. The zoom is global (only
-- one glue screen is ever up), unlike the per-screen offsets.
local appliedZoom = 1.0

local function ApplyZoom(zoom)
	if not nativeZoom then
		return true
	end
	if math.abs(zoom - appliedZoom) < 0.0005 then
		return true
	end
	local ok, ret = pcall(nativeZoom, zoom)
	if ok and ret == 1 then
		appliedZoom = zoom
		return true
	end
	stats.zoomFailures = (stats.zoomFailures or 0) + 1
	stats.lastError = ok and "zoom rejected" or tostring(ret)
	-- The hook did not take: without its zoom the head view needs the distance instead, which the next tick frames
	-- because FramingAt reads this same upvalue
	nativeZoom = nil
	DCGlueCamera.HasOpticalZoom = false
	appliedZoom = 1.0
	return false
end

local function ScreenArg(state)
	return (state.frame == _G["CharacterSelect"]) and "select" or "create"
end

-- Applies one framing: the character offset (whichever native path is live) plus the optical
-- zoom. Returns true only when BOTH landed, so the driver keeps retrying a framing that could not
-- bind yet -- the screen-entry apply fires before the character model exists.
local function Apply(state, a1, a2, a3, zoom)
	zoom = zoom or 1.0
	local zoomOk = ApplyZoom(zoom)

	local ok, ret
	if nativeCharOffset then
		ok, ret = pcall(nativeCharOffset, ScreenArg(state), a1, a2, a3)
		if ok and ret ~= 1 then
			ok, ret = false, "char model not resolvable"
		end
	else
		ok, ret = pcall(state.frame.SetPosition, state.frame, a1, a2, a3)
	end

	if not ok then
		stats.failures = stats.failures + 1
		stats.lastError = tostring(ret)
		-- Streaks are per screen: the other screen applying fine must not mask a broken one.
		state.failStreak = (state.failStreak or 0) + 1
		if state.failStreak >= 20 then
			cfg.enabled = false
		end
		return false
	end

	stats.applies = stats.applies + 1
	state.failStreak = 0
	stats.lastError = nil
	state.cur[1], state.cur[2], state.cur[3], state.cur[4] = a1, a2, a3, zoom
	return zoomOk
end

-- ---------------------------------------------------------------------------------- framings

-- Current background per screen name, recorded by the SetBackgroundModel wrapper: the race or class name it was called
-- with ("Human", "DEATHKNIGHT"), lower case, as DCGlueCameraData.scenes is keyed by.
local screenModel = {}

-- Race id and sex (0 male, 1 female) of the character on a screen, or nil
local function RaceSex(state)
	if ScreenArg(state) == "create" then
		-- The stock getters behind this crash while the create screen is down
		if state.frame:IsShown() and DCCharCustomize and DCCharCustomize.RaceSex then
			return DCCharCustomize.RaceSex()
		end
		return nil
	end
	if not CharacterSelect_GetCharacterInfoForIndex or (CharacterSelect.selectedIndex or 0) < 1 then
		return nil
	end
	local _, race, _, _, _, sex = CharacterSelect_GetCharacterInfoForIndex(CharacterSelect.selectedIndex)
	return race and DCGlueCameraData.raceIds[race], sex == 3 and 1 or 0
end

-- The scene's and the character's measures and the picture's width by its height, or nil
local function Measures(state)
	local data = DCGlueCameraData
	local scene = data and data.scenes[screenModel[state.frame:GetName()] or ""]
	if not scene then
		return nil
	end
	local race, sex = RaceSex(state)
	local figure = race and data.figures[race] and data.figures[race][sex]
	-- GlueParent's: the ModelFFX frames fill it, but their own GetWidth is not their size
	local width, height = GlueParent:GetWidth(), GlueParent:GetHeight()
	if not figure or width <= 0 or height <= 0 then
		return nil
	end
	return scene, figure, width / height
end

-- The tangent of half the picture's vertical field of view: a scene camera's is given across the diagonal
local function HalfTan(scene, aspect, zoom)
	return math.tan(scene.fov / (zoom or 1) / math.sqrt(1 + aspect * aspect) / 2)
end

-- How far toward the camera the whole figure still fits. A scene camera looks level, so the figure keeps standing on
-- the ground: head and feet move apart as it comes nearer. Found by halving, 0.4% of a unit fine.
local function BodyForward(scene, figure, aspect)
	local tan2 = 2 * HalfTan(scene, aspect)
	local size = cfg.bodySize * math.min(1, math.sqrt(figure.top / cfg.bodyTall))
	local function Share(x, z)
		local depth = scene.pz + x * scene.az + z * scene.cz
		return 0.5 - (scene.py + x * scene.ay + z * scene.cy) / (tan2 * depth), depth
	end
	local function Fits(x)
		local top, depth = Share(x, figure.top)
		local feet, toes = Share(x + 0.1, 0)
		return depth > 0.5 and toes > 0.5 and top >= cfg.bodyTop and feet <= cfg.bodyFeet and feet - top <= size
	end
	local near, far = -scene.pz / scene.az, scene.pz / scene.az
	for _ = 1, 12 do
		local middle = (near + far) / 2
		if Fits(middle) then
			far = middle
		else
			near = middle
		end
	end
	return far
end

-- The head view: offset and zoom at s = 0 (head and shoulders) to 1 (close-up)
local function HeadFraming(state, scene, figure, aspect, s)
	local scale = math.sqrt(scene.ax * scene.ax + scene.ay * scene.ay + scene.az * scene.az)
	local height = figure.height * scale
	local first = math.min(cfg.headSize, (cfg.headAt - cfg.headRoom) * figure.height / math.max(figure.top - figure.z, 0.01))
	first = math.max(first, cfg.headLeast)
	local size = first + (cfg.closeSize - first) * s
	local at = cfg.headAt + (cfg.closeAt - cfg.headAt) * s

	-- As far away as the unzoomed picture needs, or as a portrait is taken from
	local depth = height / (2 * first * HalfTan(scene, aspect))
	local zoom = 1
	if nativeZoom then
		depth = math.max(depth, cfg.portrait * height, cfg.near[screenModel[state.frame:GetName()]] or 0)
		zoom = scene.fov / math.sqrt(1 + aspect * aspect) / 2 / math.atan(height / (2 * size * depth))
	end

	-- The head's middle goes to (0, y, depth) before the camera: back into the character's space, less the head's own
	-- place there as the character is turned now
	local dx, dy, dz = -scene.px, (0.5 - at) * height / size - scene.py, depth - scene.pz
	local facing = math.rad(state.facing or 0)
	local cos, sin = math.cos(facing), math.sin(facing)
	local k = 1 / (scale * scale)
	return (dx * scene.ax + dy * scene.ay + dz * scene.az) * k - (figure.x * cos - figure.y * sin),
		(dx * scene.bx + dy * scene.by + dz * scene.bz) * k - (figure.x * sin + figure.y * cos),
		(dx * scene.cx + dy * scene.cy + dz * scene.cz) * k - figure.z, zoom
end

--- Without optical zoom the range stops at the head view.
local function TMax()
	return nativeZoom and 2.0 or 1.0
end

--- The complete framing at progress t: offset and optical zoom. t = 0 the body (stock on select), t = 1 the head,
--- t = 2 the close-up; between body and head both move in a straight line.
local function FramingAt(state, t)
	local scene, figure, aspect = Measures(state)
	local create = ScreenArg(state) == "create"
	local forward = 0
	if create then
		forward = scene and BodyForward(scene, figure, aspect) or cfg.bodyForward
	end
	if t <= 0 then
		return forward, 0, 0, 1
	end
	local x, y, z, zoom
	if scene then
		x, y, z, zoom = HeadFraming(state, scene, figure, aspect, math.max(t - 1, 0))
	else
		x, y, z, zoom = cfg.faceForward, 0, cfg.faceUp, 1 + (cfg.extraZoom - 1) * math.max(t - 1, 0)
	end
	if t >= 1 then
		return x, y, z, zoom
	end
	return forward + (x - forward) * t, y * t, z * t, 1 + (zoom - 1) * t
end

-- The character's facing on a screen, in degrees; it moves the head aside while the head view is up
local function Facing(state)
	local get = ScreenArg(state) == "create" and GetCharacterCreateFacing or GetCharacterSelectFacing
	return get and get() or 0
end

-- ---------------------------------------------------------------------------------- easing

--- Retargets the framing. Everything player-facing goes through here: it only moves the goal, so
--- a wheel notch arriving mid-glide redirects the same motion instead of restarting it.
local function SetFraming(state, goal, instant)
	local top = TMax()
	if goal < 0 then
		goal = 0
	elseif goal > top then
		goal = top
	end
	state.tGoal = goal
	if instant or cfg.zoomSmooth <= 0 then
		state.t = goal
	end
	state.settled = false
end

--- One driver tick. Frame-rate independent exponential smoothing, so the glide is the same on a
--- 30fps laptop and a 200fps desktop.
local function StepFraming(state, dt)
	if state.t > 0 or state.tGoal > 0 then
		local facing = Facing(state)
		if facing ~= state.facing then
			state.facing = facing
			state.settled = false
		end
	end
	if state.t ~= state.tGoal then
		local f = 1 - math.exp(-cfg.zoomSmooth * dt)
		state.t = state.t + (state.tGoal - state.t) * f
		if math.abs(state.tGoal - state.t) < 0.002 then
			state.t = state.tGoal
		end
		Apply(state, FramingAt(state, state.t))
		state.settled = false
	elseif not state.settled then
		-- Settled, or retrying: native offsets persist on their own, so once an apply has landed
		-- there is nothing to re-assert. An apply that FAILED (screen entry can fire before the
		-- character model exists) leaves settled false and is retried next tick.
		state.settled = Apply(state, FramingAt(state, state.t))
	elseif not nativeCharOffset then
		-- SetPosition fallback: the scene re-derivation stomps the position every frame, so it
		-- must be re-asserted every tick.
		Apply(state, state.cur[1], state.cur[2], state.cur[3], state.cur[4])
	end
end

-- Re-applies deferred one frame, so they land AFTER a SetBackgroundModel/scene rebuild in the same
-- call chain has finished with the frame.
local pending = {} -- screenName -> { t = number, instant = bool }

-- ---------------------------------------------------------------------------------- public API

function DCGlueCamera.OnAxisTouched(axis)
	if not cfg.enabled then
		return
	end
	local state = GetScreen("CharacterCreate")
	if not state then
		return
	end
	SetFraming(state, axis == AXIS_SKIN and 0 or 1)
end

--- Free zoom. `delta` is in wheel notches (+1 = toward the face). Nudges the goal rather than
--- setting it, so repeated notches accumulate and the ease keeps up with the wheel.
function DCGlueCamera.Nudge(screenName, delta)
	if not cfg.enabled then
		return
	end
	local state = GetScreen(screenName)
	if state and state.frame:IsShown() then
		SetFraming(state, state.tGoal + delta * cfg.wheelStep)
	end
end

--- Called by DCCharCreateLayout.ApplyStage. Both stages share the body baseline; what this really
--- does is ease back out of a face zoom when the player leaves customization.
function DCGlueCamera.OnStageChanged(customize)
	if not cfg.enabled then
		return
	end
	local state = GetScreen("CharacterCreate")
	if state then
		SetFraming(state, 0)
	end
end

-- ---------------------------------------------------------------------------------- hooks

local function WrapGlobal(name, wrapper)
	local stock = _G[name]
	if type(stock) ~= "function" then
		return
	end
	_G[name] = function(...)
		return wrapper(stock, ...)
	end
end

local function Install()
	-- Face/body zoom rides on the customization bridge; without it (older DLL, stock sliders)
	-- the constant framing below still applies.
	if DCCharCustomize then
		local stockCycle = DCCharCustomize.CycleAxis
		if stockCycle then
			DCCharCustomize.CycleAxis = function(axis, direction)
				DCGlueCamera.OnAxisTouched(axis)
				return stockCycle(axis, direction)
			end
		end
		local stockSetSlot = DCCharCustomize.SetSlot
		if stockSetSlot then
			DCCharCustomize.SetSlot = function(axis, slot)
				DCGlueCamera.OnAxisTouched(axis)
				return stockSetSlot(axis, slot)
			end
		end
	end

	-- Model rebuilds reset nothing we know of, but a rebuilt scene deserves a re-applied framing;
	-- race/gender changes also zoom back out (the whole body changed, show it).
	local function reframeCreate(stock, ...)
		local a, b, c, d = stock(...)
		if cfg.enabled and GetScreen("CharacterCreate") then
			pending["CharacterCreate"] = { t = 0, instant = true }
		end
		return a, b, c, d
	end
	WrapGlobal("SetCharacterRace", reframeCreate)
	WrapGlobal("SetCharacterGender", reframeCreate)
	WrapGlobal("CharacterCreate_Randomize", reframeCreate)

	WrapGlobal("CharacterCreate_OnShow", function(stock, ...)
		local a, b, c, d = stock(...)
		if cfg.enabled and GetScreen("CharacterCreate") then
			pending["CharacterCreate"] = { t = 0, instant = true }
		end
		return a, b, c, d
	end)

	local function reframeSelect(stock, ...)
		local a, b, c, d = stock(...)
		if cfg.enabled and GetScreen("CharacterSelect") then
			pending["CharacterSelect"] = { t = 0, instant = true }
		end
		return a, b, c, d
	end
	WrapGlobal("CharacterSelect_OnShow", reframeSelect)
	WrapGlobal("UpdateCharacterSelection", reframeSelect)

	-- Screen teardown destroys the glue character models; a surviving native offset binding is a
	-- stale pointer, and re-placing through it corrupted the heap (the ERROR #132 crash on Back).
	-- Clear on hide: zero the offset (the DLL erases the binding even when the model is already
	-- gone) and reset local state so re-entry starts from stock framing.
	local function clearOnHide(screenName)
		return function(stock, ...)
			local state = screens[screenName]
			if state then
				pending[screenName] = nil
				state.t, state.tGoal, state.settled = 0, 0, true
				-- Zoom 1.0 is not just "no magnification": it is what makes the native restore
				-- the camera's own FOV and drop its base cache, so a scene that comes back with
				-- a different camera is measured fresh.
				Apply(state, 0, 0, 0, 1.0)
				state.cur[1], state.cur[2], state.cur[3], state.cur[4] = 0, 0, 0, 1.0
			end
			return stock(...)
		end
	end
	WrapGlobal("CharacterCreate_OnHide", clearOnHide("CharacterCreate"))
	WrapGlobal("CharacterSelect_OnHide", clearOnHide("CharacterSelect"))

	-- Record which background each screen currently shows; DCGlueCameraData.scenes is keyed by it.
	WrapGlobal("SetBackgroundModel", function(stock, frame, path, ...)
		local name = frame and frame.GetName and frame:GetName()
		if name then
			screenModel[name] = type(path) == "string" and path:lower() or nil
		end
		return stock(frame, path, ...)
	end)

	-- Scroll-wheel free zoom. A full-screen catcher rather than EnableMouseWheel on the glue
	-- screens themselves: those are ModelFFX frames whose scripts the stock UI owns, and a
	-- separate frame keeps the whole feature removable by flipping cfg.wheelEnabled.
	-- BACKGROUND strata on purpose -- the wheel goes to the TOPMOST frame under the cursor that
	-- has it enabled, so the character-select scroll list still wins over its own area. Only the
	-- wheel is enabled, never mouse clicks, so nothing here can swallow a button press.
	if cfg.wheelEnabled and not DCGlueCamera._wheel then
		local wheel = CreateFrame("Frame", "DCGlueCameraWheel", GlueParent)
		wheel:SetAllPoints(GlueParent)
		wheel:SetFrameStrata("BACKGROUND")
		wheel:EnableMouseWheel(true)
		wheel:SetScript("OnMouseWheel", function(self, delta)
			-- 3.3.5 passes (self, delta); the arg1 fallback covers a glue state that still
			-- dispatches the pre-3.0 way.
			local d = delta or arg1
			if not d or d == 0 then
				return
			end
			local create = _G["CharacterCreate"]
			if create and create:IsShown() then
				DCGlueCamera.Nudge("CharacterCreate", d)
			elseif cfg.wheelOnSelect then
				local select = _G["CharacterSelect"]
				if select and select:IsShown() then
					DCGlueCamera.Nudge("CharacterSelect", d)
				end
			end
		end)
		DCGlueCamera._wheel = wheel
	end

end

-- ---------------------------------------------------------------------------------- driver

local driver = CreateFrame("Frame", nil, GlueParent)
local installed = false

driver:SetScript("OnUpdate", function()
	if not installed then
		-- First tick: all GlueXML files have loaded whatever the .toc order, so the select-screen
		-- globals exist and can be wrapped.
		installed = true
		Install()
	end
	local now = GetTime()
	-- Real elapsed time, clamped: the first tick has no previous stamp, and an alt-tab or a
	-- loading screen must not deliver one giant step that snaps the ease.
	local dt = DCGlueCamera._lastTick and (now - DCGlueCamera._lastTick) or 0.016
	DCGlueCamera._lastTick = now
	if dt < 0.001 then
		dt = 0.001
	elseif dt > 0.1 then
		dt = 0.1
	end
	if cfg.enabled then
		for name, entry in pairs(pending) do
			local state = GetScreen(name)
			if state then
				SetFraming(state, entry.t, entry.instant)
			end
			pending[name] = nil
		end
		for _, state in pairs(screens) do
			if state.frame:IsShown() then
				StepFraming(state, dt)
			end
		end
	end
	-- Stats keep refreshing even when disabled -- that is exactly when they must be readable.
	local statsText = DCGlueCamera._statsText
	if statsText and (not DCGlueCamera._statsNext or now >= DCGlueCamera._statsNext) then
		DCGlueCamera._statsNext = now + 0.25
		local create = screens["CharacterCreate"]
		local model = screenModel["CharacterCreate"]
		local hit = create and Measures(create) and "+" or "-"
		statsText:SetText(string.format(
			"%s %s  applies %d  fail %d/%d  cam %s%s\ncur %.2f / %.2f / %.2f  zoom %.2fx"
				.. "  t %.2f>%.2f  %s%s",
			nativeCharOffset and "|cff00ff00char|r" or "|cffff4040setpos|r",
			nativeZoom and "|cff00ff00fov|r" or "|cffff4040dolly|r",
			stats.applies, stats.failures, stats.zoomFailures or 0, model or "?", hit,
			create and create.cur[1] or 0, create and create.cur[2] or 0,
			create and create.cur[3] or 0, create and create.cur[4] or 1,
			create and create.t or 0, create and create.tGoal or 0,
			cfg.enabled and "|cff00ff00on|r" or "|cffff4040DISABLED|r",
			stats.lastError and ("\n|cffff4040" .. string.sub(stats.lastError, -60) .. "|r") or ""))
	end
end)

-- ---------------------------------------------------------------------------------- tuning panel

-- Opt-in (Config.tune). Nudges SetPosition arguments on whichever glue screen is visible and shows
-- the applied values, so the axis mapping and framing constants can be settled in one deploy.
-- Everything is player-triggered -- same safety stance as the retired spike.
if cfg.tune then
	-- 0.25 was calibrated for the (dead) SetPosition scale; the native offset units need several
	-- model units of travel, so nudge coarser.
	local STEP = 0.5

	local panel = CreateFrame("Frame", "DCGlueCameraTuner", GlueParent)
	panel:SetWidth(240)
	panel:SetHeight(190)
	panel:SetFrameStrata("DIALOG")
	panel:SetPoint("BOTTOMRIGHT", -20, 120)
	panel:SetBackdrop({
		bgFile = "Interface\\Tooltips\\UI-Tooltip-Background",
		edgeFile = "Interface\\Tooltips\\UI-Tooltip-Border",
		tile = true, tileSize = 16, edgeSize = 16,
		insets = { left = 4, right = 4, top = 4, bottom = 4 },
	})
	panel:SetBackdropColor(0, 0, 0, 0.85)

	local title = panel:CreateFontString(nil, "OVERLAY", "GlueFontHighlightSmall")
	title:SetPoint("TOPLEFT", 12, -10)
	-- The version tag is the "is the new deploy actually live?" check: glue Lua loads once per
	-- client start, so a stale tag means the client was not fully restarted.
	title:SetText("|cff00ff00DC glue camera tuner v20|r")

	-- Live diagnostics, refreshed by the driver: whether applies are flowing every frame, whether
	-- the OnUpdateModel handlers fire at all, and the last SetPosition error if any.
	local statsText = panel:CreateFontString(nil, "OVERLAY", "GlueFontHighlightSmall")
	statsText:SetPoint("BOTTOMLEFT", 12, 10)
	statsText:SetJustifyH("LEFT")
	statsText:SetWidth(216)
	DCGlueCamera._statsText = statsText
	panel:SetHeight(254)

	local readout = panel:CreateFontString(nil, "OVERLAY", "GlueFontHighlightSmall")
	readout:SetPoint("TOPLEFT", 12, -28)
	readout:SetJustifyH("LEFT")
	readout:SetText("arg1 0.00  arg2 0.00  arg3 0.00  zoom 1.00x")

	local function ActiveScreen()
		local create = _G["CharacterCreate"]
		if create and create:IsShown() then
			return GetScreen("CharacterCreate")
		end
		local select = _G["CharacterSelect"]
		if select and select:IsShown() then
			return GetScreen("CharacterSelect")
		end
		return nil
	end

	local function Refresh(state)
		readout:SetText(string.format("arg1 %.2f  arg2 %.2f  arg3 %.2f  zoom %.2fx",
			state.cur[1], state.cur[2], state.cur[3], state.cur[4]))
	end

	-- A manual nudge has to FREEZE the driver, or the next tick re-derives the framing from t and
	-- throws the measurement away. Parking tGoal on t and declaring the state settled is exactly
	-- what leaves StepFraming with nothing to do in native mode.
	local function Freeze(state)
		state.tGoal = state.t
		state.settled = true
	end

	local function MakeButton(label, x, y, width, onClick)
		local button = CreateFrame("Button", nil, panel)
		button:SetWidth(width or 30)
		button:SetHeight(20)
		button:SetPoint("TOPLEFT", x, y)
		button:SetBackdrop({
			bgFile = "Interface\\Tooltips\\UI-Tooltip-Background",
			edgeFile = "Interface\\Tooltips\\UI-Tooltip-Border",
			tile = true, tileSize = 16, edgeSize = 12,
			insets = { left = 3, right = 3, top = 3, bottom = 3 },
		})
		button:SetBackdropColor(0.15, 0.15, 0.15, 1)
		local text = button:CreateFontString(nil, "OVERLAY", "GlueFontHighlightSmall")
		text:SetPoint("CENTER")
		text:SetText(label)
		button:SetScript("OnClick", function()
			local state = ActiveScreen()
			if state then
				onClick(state)
				Refresh(state)
			end
		end)
		return button
	end

	-- Row 4 is the optical zoom, which needs a far finer step than the offsets: 0.5x per click
	-- would jump straight past every framing worth recording.
	for arg = 1, 4 do
		local y = -46 - (arg - 1) * 24
		local step = (arg == 4) and 0.1 or STEP
		local label = panel:CreateFontString(nil, "OVERLAY", "GlueFontHighlightSmall")
		label:SetPoint("TOPLEFT", 12, y - 4)
		label:SetText((arg == 4) and "zoom" or ("arg" .. arg))
		local function nudge(state, by)
			Freeze(state)
			state.cur[arg] = state.cur[arg] + by
			if arg == 4 and state.cur[4] < 1 then
				state.cur[4] = 1
			end
			Apply(state, state.cur[1], state.cur[2], state.cur[3], state.cur[4])
		end
		MakeButton("-", 60, y, 30, function(state) nudge(state, -step) end)
		MakeButton("+", 94, y, 30, function(state) nudge(state, step) end)
	end

	-- Instant on purpose: while MEASURING, a mid-flight tween is exactly what makes results
	-- unreadable (each step re-drives the scene). The production hooks keep the ease; the tuner
	-- shows steady states only.
	MakeButton("Body", 12, -148, 60, function(state)
		SetFraming(state, 0, true)
	end)
	-- Face is t = 1, Max the close-up
	MakeButton("Face", 76, -148, 60, function(state)
		SetFraming(state, 1, true)
	end)
	MakeButton("Max", 140, -148, 60, function(state)
		SetFraming(state, TMax(), true)
	end)

	local hint = panel:CreateFontString(nil, "OVERLAY", "GlueFontHighlightSmall")
	hint:SetPoint("TOPLEFT", 12, -176)
	hint:SetJustifyH("LEFT")
	hint:SetWidth(216)
	hint:SetText("|cffffcc00Body/Face/Max set t; args trim the offset, zoom the field of view.|r")
end
