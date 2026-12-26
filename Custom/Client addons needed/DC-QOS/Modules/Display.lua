-- ============================================================
-- DC-QoS: Display Module
-- ============================================================
-- A page of the game's Video window (UI/VideoOptions.lua) with two things the window never offered:
--   The frame rate limits, one for the game and one for the time its window is in the background. Both
--   clients have had them all along as maxFPS and maxFPSBk, 0 for no limit.
--   Screens wider than 16:9, on the native client only: how much of the width the interface uses
--   (dcInterfaceWidth), and what is beside pictures made for narrower screens (dcWideFill). See
--   DarkChaos_WideScreen.cpp.
-- As on the other pages of client CVars, a control applies as it moves and Cancel puts back what the page
-- found. While a limit is off its CVar is 0, so the number it had is kept in the addon's settings.

local addon = DCQOS

local Display = {
    displayName = "Display",
    defaults = {
        display = {
            maxFPS = 120,
            maxFPSBk = 30,
        },
    },
}

local STANDARD_ASPECT = 16 / 9

local function Frames(value)
    return string.format("%d fps", value)
end

local function Percent(value)
    return string.format("%d%%", value)
end

local function InterfaceWidth(value)
    if value <= 0 then
        return "16:9"
    elseif value >= 100 then
        return "Whole screen"
    end
    return Percent(value)
end

local LIMITS = {
    { key = "maxFPS", label = "Limit the frame rate in the game",
        slider = { key = "maxFPS", label = "In the game", min = 20, max = 360, step = 5, format = Frames } },
    { key = "maxFPSBk", label = "Limit it while you are tabbed out",
        slider = { key = "maxFPSBk", label = "Tabbed out", min = 10, max = 120, step = 5, format = Frames } },
}
local WIDTH = { key = "dcInterfaceWidth", label = "Interface width", min = 0, max = 100, step = 5, format = InterfaceWidth }

local CVARS = { "maxFPS", "maxFPSBk", "dcInterfaceWidth", "dcWideFill" }

local boxes = {}
local sliders = {}
local widthNote
local saved = {}
local savedNumbers = {}     -- of the limits, on or off

-- GetCVar answers nil for a CVar the client does not know, and SetCVar throws on one
local function Exists(cvar)
    return GetCVar(cvar) ~= nil
end

local function ReadNumber(cvar)
    return tonumber(GetCVar(cvar)) or 0
end

local function RememberValues()
    for _, cvar in ipairs(CVARS) do
        saved[cvar] = GetCVar(cvar)
    end
    for _, limit in ipairs(LIMITS) do
        savedNumbers[limit.key] = addon.settings.display[limit.key]
    end
end

-- The world always fills the screen, so its frame tells the screen's shape whatever the interface uses of it
local function IsWideScreen()
    local width, height = WorldFrame:GetWidth(), WorldFrame:GetHeight()
    return width and height and height > 0 and width / height > STANDARD_ASPECT * 1.001
end

-- A limit as the page shows it: whether it is on, and its number, the remembered one while it is off
local function ReadLimit(cvar)
    local value = ReadNumber(cvar)
    if value > 0 then
        return true, value
    end
    return false, addon.settings.display[cvar]
end

local function ShowValues()
    for _, limit in ipairs(LIMITS) do
        local on, value = ReadLimit(limit.key)
        boxes[limit.key]:SetChecked(on)
        sliders[limit.key]:ShowStored(value)
        addon:SetVideoControlEnabled(sliders[limit.key], on)
    end
    if sliders.dcInterfaceWidth then
        local wide = IsWideScreen()
        sliders.dcInterfaceWidth:ShowStored(ReadNumber("dcInterfaceWidth"))
        addon:SetVideoControlEnabled(sliders.dcInterfaceWidth, wide)
        if wide then
            widthNote:SetText("The minimap, the unit frames, the chat and all windows move towards the middle of the screen. The world still fills all of it.")
        else
            widthNote:SetText("For 21:9 and wider. This screen is not wider than 16:9, so the interface already uses what it can.")
        end
    end
    if boxes.dcWideFill then
        boxes.dcWideFill:SetChecked(ReadNumber("dcWideFill") ~= 0)
    end
end

local function WriteCVar(cvar, value)
    SetCVar(cvar, tostring(value))
    VideoOptionsFrameApply:Enable()
end

local function CreateLimit(parent, y, limit)
    boxes[limit.key] = addon:CreateVideoCheckbox(parent, y, limit.key .. "Limit", limit.label, function(checked)
        WriteCVar(limit.key, checked and addon.settings.display[limit.key] or 0)
        addon:SetVideoControlEnabled(sliders[limit.key], checked)
    end)
    sliders[limit.key] = addon:CreateVideoSlider(parent, 1, y - 40, limit.slider, function(value)
        addon.settings.display[limit.key] = value
        WriteCVar(limit.key, value)
    end)
    return y - 74
end

function Display.IsAvailable()
    return Exists("maxFPS") and Exists("maxFPSBk")
end

function Display.CreateSettings(parent)
    addon:CreateVideoPageTitle(parent, "Display",
        "The controls apply as you move them, and Cancel puts the old values back.")

    local y = -62
    addon:CreateVideoHeader(parent, y, "Frame rate")
    addon:CreateVideoNote(parent, y - 16,
        "A limit keeps the graphics card cooler and quieter. The second one counts while another window is in front of the game. Loading screens run without a limit in the DarkChaos client.")
    y = y - 60
    for _, limit in ipairs(LIMITS) do
        y = CreateLimit(parent, y, limit)
    end
    y = y - 8

    if Exists("dcInterfaceWidth") or Exists("dcWideFill") then
        addon:CreateVideoHeader(parent, y, "Wide screens")
        y = y - 16
        if Exists("dcInterfaceWidth") then
            widthNote = addon:CreateVideoNote(parent, y, "")
            sliders.dcInterfaceWidth = addon:CreateVideoSlider(parent, 1, y - 42, WIDTH, function(value)
                WriteCVar("dcInterfaceWidth", value)
            end)
            y = y - 82
        end
        if Exists("dcWideFill") then
            boxes.dcWideFill = addon:CreateVideoCheckbox(parent, y, "dcWideFill",
                "No black bars beside loading screens and characters", function(checked)
                    WriteCVar("dcWideFill", checked and 1 or 0)
                end)
            y = y - 34
        end
    end

    Display.VideoOptionsRefresh()
    return y
end

function Display.VideoOptionsRefresh()
    -- A number set elsewhere is what switching the limit off and on again returns to
    for _, limit in ipairs(LIMITS) do
        local value = ReadNumber(limit.key)
        if value > 0 then
            addon.settings.display[limit.key] = value
        end
    end
    RememberValues()
    ShowValues()
end

function Display.VideoOptionsOkay()
    RememberValues()
end

function Display.VideoOptionsCancel()
    for _, cvar in ipairs(CVARS) do
        if saved[cvar] ~= nil then
            SetCVar(cvar, saved[cvar])
        end
    end
    for key, value in pairs(savedNumbers) do
        addon.settings.display[key] = value
    end
end

function Display.VideoOptionsDefault()
    for _, cvar in ipairs(CVARS) do
        if Exists(cvar) then
            SetCVar(cvar, GetCVarDefault(cvar))
        end
    end
    RememberValues()
end

addon:RegisterModule("Display", Display)
