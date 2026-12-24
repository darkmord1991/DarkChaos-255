-- ============================================================
-- DC-QoS: Lights Module
-- ============================================================
-- A page of the game's Video window (UI/VideoOptions.lua) for the native client's local lights: the
-- light of lamps, torches, fires, lit windows and spells on what stands around them (DarkChaosLampLights,
-- DarkChaosLocalLights, DarkChaos_SurfaceLight, DarkChaos_LampGlow, DarkChaos_LampShadows,
-- DarkChaos_WmoLamps, DarkChaos_SpellLights, DarkChaos_PlacedLights, DarkChaos_ZoneLights) and for the
-- three tones of the daylight's shade (DarkChaos_AmbientTones). The lamp
-- controls that sat on the Post-Processing page moved here, and most of the others had no control at
-- all. As there, the values are the client's own CVars, saved in Config.wtf; the page applies as its
-- controls move, and Cancel puts back what it found. A client without these CVars (the old client, an
-- exe older than them) never gets the page, and a CVar an exe lacks gets no control.

local addon = DCQOS

local Lights = {
    displayName = "Lights",
}

local function WholeYards(value)
    return string.format("%d yards", value)
end

local function Yards(value)
    return string.format("%.1f yards", value)
end

local function Percent(value)
    return string.format("%d%%", value * 100 + 0.5)
end

local function OffOrPercent(value)
    if value <= 0 then
        return "Off"
    end
    return Percent(value)
end

local function Count(value)
    return string.format("%d", value)
end

-- dcLightViewYards: 0 lights units and props at any distance, as originally
local function AnyDistance(value)
    if value <= 0 then
        return "Any distance"
    end
    return WholeYards(value)
end

-- dcPixelLightsIndoor: 0 leaves indoor lamp light per vertex, as originally
local function Indoor(value)
    if value <= 0 then
        return "Per vertex"
    end
    return Percent(value)
end

-- The page, top to bottom. A section is built when the client has at least one of its CVars, and a
-- row when it has its own. The ranges are the ones the client clamps to.
--   box:     an on/off CVar. `sliders` are its details, two to a row, usable while it is on.
--   sliders: sliders that stand alone, two to a row.
--   needs:   the CVars that must be on (not 0) for the control to take input.
--   depth:   the effect reads the world's depth, which the device may not hand a shader.
local SECTIONS = {
    {
        title = "Lamps and fires at night",
        note = "Adds the night light Blizzard left out of many lamps, lanterns, torches and braziers. Turning it on or off reaches lamps as they load, after a teleport or a reload; brightness and reach change at once.",
        noteHeight = 44,
        rows = {
            { box = "dcLampLights", label = "Night lights for lamps, torches and braziers that have none",
                sliders = {
                    { key = "dcLampLightsIntensity", label = "Brightness", min = 0, max = 4, step = 0.1, format = Percent },
                    { key = "dcLampLightsRange", label = "Reach", min = 2, max = 30, step = 1, format = WholeYards },
                } },
            { box = "dcLampLightsObjects", label = "Also on game objects and models that are not map decor" },
            { box = "dcWmoLamps", label = "Also the lanterns built into buildings (street lamps)" },
            { box = "dcLightReach", label = "Each kind has its own reach, a candle less than a bonfire" },
            { box = "dcLightSoft", label = "No burning white point where a lamp stands" },
        },
    },
    {
        title = "Light per pixel",
        note = "Lamps lit per pixel cast round pools of light on the ground and on walls, not the engine's light per triangle corner. Inside buildings and caves it can be dimmed or left as it was.",
        noteHeight = 44,
        rows = {
            { box = "dcPixelLights", label = "Lamps and fires light the ground and walls per pixel",
                sliders = {
                    { key = "dcPixelLightsIndoor", label = "Inside buildings", min = 0, max = 2, step = 0.05, format = Indoor },
                    { key = "dcPixelLightsMax", label = "Lamps on one surface", min = 1, max = 8, step = 1, format = Count },
                } },
            { box = "dcPixelLightsModels", label = "Also on units, trees and props" },
            { box = "dcLightPick", label = "Units take the lamps that light them most (no jumps)" },
        },
    },
    {
        title = "Glow and lamp shadows",
        note = "A soft glow around lamps and fires, with far lamps as points of light, and the shadows that what stands near a lamp throws away from it. Both read the world's depth.",
        noteHeight = 44,
        depthNote = true,
        rows = {
            { sliders = {
                { key = "dcLampGlow", label = "Glow", min = 0, max = 3, step = 0.05, format = OffOrPercent, depth = true },
                { key = "dcLampGlowSize", label = "Glow size", min = 0.5, max = 3, step = 0.05, format = Percent,
                    needs = { "dcLampGlow" }, depth = true },
            } },
            { box = "dcLampShadows", label = "Shadows thrown away from lamps, torches and fires", depth = true,
                sliders = {
                    { key = "dcLampShadowsLength", label = "Length", min = 1, max = 12, step = 0.5, format = Yards },
                    { key = "dcLampShadowsStrength", label = "Strength", min = 0, max = 1, step = 0.05, format = Percent },
                } },
        },
    },
    {
        title = "Flicker",
        note = "Fire light wavers on what it lights, and a flame's light wanders a little around its place, so that the shadows it casts move.",
        noteHeight = 34,
        rows = {
            { box = "dcLightFlicker", label = "Candles, torches, braziers, campfires and lanterns flicker",
                sliders = {
                    { key = "dcLightFlickerStrength", label = "Strength", min = 0, max = 3, step = 0.05, format = Percent },
                    { key = "dcLightSway", label = "Wandering", min = 0, max = 3, step = 0.05, format = OffOrPercent },
                    { key = "dcLightFlickerDungeons", label = "In dungeons and raids", min = 0, max = 1, step = 0.05, format = Percent },
                } },
            { box = "dcLightFlickerMagic", label = "Magic lamps flicker too (violet, blue, green, cold white)",
                needs = { "dcLightFlicker" } },
            { box = "dcWindowLightsFlicker", label = "Lit windows breathe slowly with the fire behind them",
                needs = { "dcLightFlicker", "dcWindowLights" } },
        },
    },
    {
        title = "Windows and spells",
        note = "Lit windows light the wall around them and the street below at night. Spells in flight light what they pass in their school's colour, with a flash where they land.",
        noteHeight = 44,
        rows = {
            { sliders = {
                { key = "dcWindowLights", label = "Lit windows", min = 0, max = 3, step = 0.05, format = OffOrPercent },
            } },
            { box = "dcSpellLights", label = "Spells in flight light what they pass",
                sliders = {
                    { key = "dcSpellLightsIntensity", label = "Brightness", min = 0, max = 4, step = 0.1, format = Percent },
                } },
        },
    },
    {
        title = "Lights placed on the map",
        note = "The lights a map's artists placed, and its zones' own light, on maps brought over from later clients. By day only a share of a placed light is left; at night and in dark places it counts in full.",
        noteHeight = 44,
        rows = {
            { box = "dcPlacedLights", label = "The map's placed lights",
                sliders = {
                    { key = "dcPlacedLightsIntensity", label = "Brightness", min = 0, max = 4, step = 0.1, format = Percent },
                    { key = "dcPlacedLightsDay", label = "Left in daylight", min = 0, max = 1, step = 0.05, format = Percent },
                    { key = "dcPlacedLightsFlicker", label = "Flicker", min = 0, max = 2, step = 0.05, format = OffOrPercent },
                } },
            { box = "dcPlacedLightsFlickerSteady", label = "Placed flames the map leaves steady flicker as well",
                needs = { "dcPlacedLights", "dcLightFlicker" } },
            { box = "dcZoneLights", label = "Zone lights by area" },
        },
    },
    {
        title = "Light from sky, horizon and ground",
        note = "Out of doors the shade takes three colours, as in newer clients: what faces up is lit by the sky, what faces sideways by the horizon and what faces down by the ground, so walls, trunks and undersides stand out from flat ground. Zones Blizzard has no colours for get a mild one.",
        noteHeight = 58,
        rows = {
            { sliders = {
                { key = "dcAmbientTones", label = "Strength", min = 0, max = 2, step = 0.05, format = OffOrPercent },
                { key = "dcAmbientTonesFill", label = "In zones without colours", min = 0, max = 2, step = 0.05, format = OffOrPercent,
                    needs = { "dcAmbientTones" } },
            } },
        },
    },
    {
        title = "How far lights count",
        note = "Past the first distance units, plants and props take no lamp light, which lets the client draw the copies of a prop together again; the ground and buildings are not changed. The second keeps a lamp just off screen lighting what is on screen.",
        noteHeight = 58,
        rows = {
            { sliders = {
                { key = "dcLightViewYards", label = "On units and props", min = 0, max = 800, step = 50, format = AnyDistance },
                { key = "dcLampKeepRange", label = "Past the screen's edge", min = 0, max = 60, step = 5, format = WholeYards },
            } },
        },
    },
}

local CVARS = {}
local function Collect(info)
    table.insert(CVARS, info.key or info.box)
end
for _, part in ipairs(SECTIONS) do
    for _, row in ipairs(part.rows) do
        if row.box then
            Collect(row)
        end
        for _, info in ipairs(row.sliders or {}) do
            Collect(info)
        end
    end
end

local sliders = {}          -- cvar -> slider
local boxes = {}            -- cvar -> check box
local rules = {}            -- control -> { needs = { cvar, ... }, depth = true or nil }
local depthNotes = {}       -- the notes of the sections that read the world's depth, and their own text
local saved = {}

local function ReadNumber(cvar)
    return tonumber(GetCVar(cvar)) or 0
end

-- GetCVar answers nil for a CVar the client does not know, and SetCVar throws on one, so a control
-- whose CVar is missing is left out and Cancel and Defaults pass it by.
local function Exists(cvar)
    return GetCVar(cvar) ~= nil
end

local function RememberValues()
    for _, cvar in ipairs(CVARS) do
        saved[cvar] = GetCVar(cvar)
    end
end

local function UpdateAvailability()
    local depth = IsAmbientOcclusionAvailable()
    for control, rule in pairs(rules) do
        local usable = depth or not rule.depth
        for _, cvar in ipairs(rule.needs) do
            -- a switch this client lacks holds nothing back
            if Exists(cvar) and ReadNumber(cvar) == 0 then
                usable = false
            end
        end
        addon:SetVideoControlEnabled(control, usable)
    end
    for note, text in pairs(depthNotes) do
        if depth then
            note:SetText(text)
        else
            note:SetText("|cffff8080Unavailable on this device: the glow and the lamp shadows need the world's depth. If multisampling is on, turn it off on the Resolution page and reopen this window.|r")
        end
    end
end

local function WriteCVar(cvar, value)
    SetCVar(cvar, tostring(value))
    UpdateAvailability()
    VideoOptionsFrameApply:Enable()
end

local function AddRule(control, needs, depth)
    rules[control] = { needs = needs or {}, depth = depth }
end

local function CreateCVarSlider(parent, column, y, info, needs, depth)
    local slider = addon:CreateVideoSlider(parent, column, y, info, function(value)
        WriteCVar(info.key, value)
    end)
    sliders[info.key] = slider
    AddRule(slider, needs or info.needs, depth or info.depth)
    return slider
end

local function CreateCVarCheckbox(parent, y, row)
    local box = addon:CreateVideoCheckbox(parent, y, row.box, row.label, function(checked)
        WriteCVar(row.box, checked and 1 or 0)
    end)
    boxes[row.box] = box
    AddRule(box, row.needs, row.depth)
    return box
end

-- Sliders two to a row, leaving out the ones this client lacks; returns the y below the last row
local function CreateSliderRows(parent, y, list, needs, depth)
    local column = 1
    for _, info in ipairs(list) do
        if Exists(info.key) then
            CreateCVarSlider(parent, column, y, info, needs, depth)
            if column == 2 then
                y = y - 46
                column = 1
            else
                column = 2
            end
        end
    end
    if column == 2 then
        y = y - 46
    end
    return y
end

local function HasAny(part)
    for _, row in ipairs(part.rows) do
        if row.box and Exists(row.box) then
            return true
        end
        for _, info in ipairs(row.sliders or {}) do
            if Exists(info.key) then
                return true
            end
        end
    end
    return false
end

local function CreateSection(parent, y, part)
    addon:CreateVideoHeader(parent, y, part.title)
    y = y - 16
    local note = addon:CreateVideoNote(parent, y, part.note)
    if part.depthNote then
        depthNotes[note] = part.note
    end
    y = y - part.noteHeight

    -- A slider's label stands above it, so one right below a box needs more room than one below the note,
    -- and that one a little, to stand clear of the note's last line
    local belowBox = false
    for _, row in ipairs(part.rows) do
        if row.box then
            if Exists(row.box) then
                CreateCVarCheckbox(parent, y, row)
                y = y - 28
                belowBox = true
                if row.sliders then
                    -- its details wait on the box, and on what the box waits on
                    local needs = { row.box }
                    for _, cvar in ipairs(row.needs or {}) do
                        table.insert(needs, cvar)
                    end
                    local below = CreateSliderRows(parent, y - 12, row.sliders, needs, row.depth)
                    if below < y - 12 then
                        y = below + 6
                        belowBox = false
                    end
                end
            end
        else
            local below = CreateSliderRows(parent, y - (belowBox and 12 or 8), row.sliders)
            if below < y - (belowBox and 12 or 8) then
                y = below + 6
                belowBox = false
            end
        end
    end
    return y - 14
end

-- The native client: IsAmbientOcclusionAvailable, and the lamp lights or the per-pixel light
function Lights.IsAvailable()
    return type(IsAmbientOcclusionAvailable) == "function" and (Exists("dcLampLights") or Exists("dcPixelLights"))
end

function Lights.CreateSettings(parent)
    addon:CreateVideoPageTitle(parent, "Lights",
        "The light of lamps, fires, lit windows and spells on the world around them. They apply as you move the controls, and Cancel puts the old values back.")

    local y = -74
    for _, part in ipairs(SECTIONS) do
        if HasAny(part) then
            y = CreateSection(parent, y, part)
        end
    end

    Lights.VideoOptionsRefresh()
    return y
end

function Lights.VideoOptionsRefresh()
    RememberValues()

    for cvar, slider in pairs(sliders) do
        slider:ShowStored(ReadNumber(cvar))
    end
    for cvar, box in pairs(boxes) do
        box:SetChecked(ReadNumber(cvar) ~= 0)
    end
    UpdateAvailability()
end

function Lights.VideoOptionsOkay()
    RememberValues()
end

function Lights.VideoOptionsCancel()
    for _, cvar in ipairs(CVARS) do
        if saved[cvar] ~= nil then
            SetCVar(cvar, saved[cvar])
        end
    end
end

function Lights.VideoOptionsDefault()
    for _, cvar in ipairs(CVARS) do
        if Exists(cvar) then
            SetCVar(cvar, GetCVarDefault(cvar))
        end
    end
    RememberValues()
end

addon:RegisterModule("Lights", Lights)
