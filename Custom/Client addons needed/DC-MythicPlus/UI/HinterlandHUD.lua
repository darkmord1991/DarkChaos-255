-- DC-MythicPlus/UI/HinterlandHUD.lua
-- Match HUD of the Hinterland battleground (resources, players, kills, clock, affix) and its options page.
-- The numbers come from HinterlandBG.lua.

local namespace = _G.DCMythicPlusHUD or {}
_G.DCMythicPlusHUD = namespace

local HL = namespace.Hinterland
if not HL then return end

local TICK_SECONDS = 0.2

local PHASES = {
    WARMUP = { text = "WARMUP", r = 1, g = 0.8, b = 0 },
    BATTLE = { text = "BATTLE", r = 1, g = 0.2, b = 0.2 },
    ENDED = { text = "ENDED", r = 0.6, g = 0.6, b = 0.6 },
}

local POSITIONS = {
    { point = "TOP", label = "Top", x = 0, y = -100 },
    { point = "TOPLEFT", label = "Top Left", x = 20, y = -100 },
    { point = "TOPRIGHT", label = "Top Right", x = -20, y = -100 },
    { point = "BOTTOM", label = "Bottom", x = 0, y = 100 },
    { point = "BOTTOMLEFT", label = "Bottom Left", x = 20, y = 100 },
    { point = "BOTTOMRIGHT", label = "Bottom Right", x = -20, y = 100 },
}

-- =====================================================================
-- Settings
-- =====================================================================

-- position: the point of one of POSITIONS, or a table once the HUD was dragged.
-- Read through this on every use: the saved table replaces the global when the addon has loaded.
local function Settings()
    DCMythicPlusHUDDB = DCMythicPlusHUDDB or {}
    local db = DCMythicPlusHUDDB.hinterland
    if type(db) ~= "table" then
        db = {}
        DCMythicPlusHUDDB.hinterland = db
    end

    if db.enabled == nil then db.enabled = true end
    db.scale = tonumber(db.scale) or 1
    db.position = db.position or "TOP"
    return db
end

local hud, optionsPanel

local function ApplyLayout()
    if not hud then
        return
    end

    local db = Settings()
    hud:SetScale(db.scale)
    hud:ClearAllPoints()

    local position = db.position
    if type(position) == "table" then
        hud:SetPoint(position.point or "TOP", UIParent, position.relativePoint or "TOP",
            position.x or 0, position.y or -100)
        return
    end

    local preset = POSITIONS[1]
    for _, candidate in ipairs(POSITIONS) do
        if candidate.point == position then
            preset = candidate
        end
    end
    hud:SetPoint(preset.point, UIParent, preset.point, preset.x, preset.y)
end

-- Settings of the former DC-HinterlandBG addon, taken over once.
function HL:ImportSettings(old)
    local db = Settings()
    if db.imported then
        return
    end

    db.imported = true
    db.enabled = old.hudEnabled ~= false
    db.scale = tonumber(old.hudScale) or db.scale
    db.position = old.hudPosition or db.position
    ApplyLayout()
end

-- =====================================================================
-- Frame
-- =====================================================================

local function CreateText(parent, font, justify)
    local text = parent:CreateFontString(nil, "OVERLAY", font)
    text:SetJustifyH(justify)
    return text
end

-- Icon at the outer edge, the three lines towards the middle.
local function CreateSide(parent, team, r, g, b)
    local left = team == "Alliance"
    local edge, inner = left and "LEFT" or "RIGHT", left and "RIGHT" or "LEFT"
    local direction = left and 1 or -1

    local side = CreateFrame("Frame", nil, parent)
    side:SetSize(180, 56)
    side:SetPoint("TOP" .. edge, parent, "TOP" .. edge, 8 * direction, -28)

    local icon = side:CreateTexture(nil, "ARTWORK")
    icon:SetSize(28, 28)
    icon:SetPoint("TOP" .. edge, side, "TOP" .. edge, 0, -8)
    icon:SetTexture("Interface\\TargetingFrame\\UI-PVP-" .. team)

    side.resources = CreateText(side, "GameFontHighlightLarge", edge)
    side.resources:SetPoint("TOP" .. edge, icon, "TOP" .. inner, 4 * direction, 4)
    side.resources:SetTextColor(r, g, b)

    side.players = CreateText(side, "GameFontNormalSmall", edge)
    side.players:SetPoint("TOP" .. edge, side.resources, "BOTTOM" .. edge, 0, -2)
    side.players:SetTextColor(0.8, 0.8, 0.8)

    side.kills = CreateText(side, "GameFontNormalSmall", edge)
    side.kills:SetPoint("TOP" .. edge, side.players, "BOTTOM" .. edge, 0, -2)
    side.kills:SetTextColor(0.8, 0.8, 0.8)

    return side
end

local function FormatClock(seconds)
    seconds = math.ceil(seconds)
    if seconds >= 3600 then
        return string.format("%d:%02d:%02d", math.floor(seconds / 3600), math.floor(seconds / 60) % 60, seconds % 60)
    end
    return string.format("%d:%02d", math.floor(seconds / 60), seconds % 60)
end

local function UpdateClock()
    local clock = "Time: " .. FormatClock(HL:GetTimeLeft())
    if clock ~= hud.lastClock then
        hud.lastClock = clock
        hud.clock:SetText(clock)
    end
end

local function ShowAffixTooltip(owner)
    local affixes = HL.match.affixes
    if not affixes or #affixes == 0 then
        return
    end

    GameTooltip:SetOwner(owner, "ANCHOR_RIGHT")
    for _, code in ipairs(affixes) do
        local affix = HL.AFFIXES[code]
        if affix then
            GameTooltip:AddLine(affix.name, 1, 0.82, 0)
            GameTooltip:AddLine(affix.effect, 1, 1, 1, true)
        end
    end
    GameTooltip:Show()
end

local function CreateHUD()
    hud = CreateFrame("Frame", "DCHinterlandHUD", UIParent)
    hud:Hide()
    hud:SetSize(400, 136)
    hud:SetFrameStrata("MEDIUM")
    hud:SetFrameLevel(100)
    hud:SetAlpha(0.9)
    hud:SetClampedToScreen(true)
    hud:SetBackdrop({
        bgFile = "Interface\\Tooltips\\UI-Tooltip-Background",
        edgeFile = "Interface\\Tooltips\\UI-Tooltip-Border",
        tile = true, tileSize = 16, edgeSize = 16,
        insets = { left = 4, right = 4, top = 4, bottom = 4 },
    })
    hud:SetBackdropColor(0, 0, 0, 0.8)
    hud:SetBackdropBorderColor(0.5, 0.5, 0.5, 1)

    hud:SetMovable(true)
    hud:EnableMouse(true)
    hud:RegisterForDrag("LeftButton")
    hud:SetScript("OnDragStart", hud.StartMoving)
    hud:SetScript("OnDragStop", function(self)
        self:StopMovingOrSizing()
        local point, _, relativePoint, x, y = self:GetPoint()
        Settings().position = { point = point, relativePoint = relativePoint, x = x, y = y }
    end)

    local titleBar = hud:CreateTexture(nil, "ARTWORK")
    titleBar:SetPoint("TOPLEFT", 4, -4)
    titleBar:SetPoint("TOPRIGHT", -4, -4)
    titleBar:SetHeight(20)
    titleBar:SetTexture(0.1, 0.3, 0.5, 0.9)

    local title = CreateText(hud, "GameFontNormalSmall", "LEFT")
    title:SetPoint("LEFT", titleBar, "LEFT", 6, 0)
    title:SetTextColor(1, 1, 1)
    title:SetText("Hinterland BG")

    hud.phase = CreateText(hud, "GameFontNormalSmall", "RIGHT")
    hud.phase:SetPoint("RIGHT", titleBar, "RIGHT", -6, 0)

    hud.alliance = CreateSide(hud, "Alliance", 0.12, 0.56, 1)
    hud.horde = CreateSide(hud, "Horde", 1, 0.1, 0.1)

    hud.clock = CreateText(hud, "GameFontNormalLarge", "CENTER")
    hud.clock:SetPoint("BOTTOM", hud, "BOTTOM", 0, 28)
    hud.clock:SetTextColor(1, 1, 1)

    hud.affix = CreateText(hud, "GameFontHighlight", "CENTER")
    hud.affix:SetPoint("BOTTOM", hud, "BOTTOM", 0, 10)
    hud.affix:SetTextColor(1, 0.82, 0)

    -- A font string takes no mouse events in 3.3.5, so the tooltip needs a frame over the line.
    hud.affixHover = CreateFrame("Frame", nil, hud)
    hud.affixHover:SetPoint("BOTTOM", hud, "BOTTOM", 0, 8)
    hud.affixHover:SetSize(240, 18)
    hud.affixHover:EnableMouse(true)
    hud.affixHover:SetScript("OnEnter", ShowAffixTooltip)
    hud.affixHover:SetScript("OnLeave", function() GameTooltip:Hide() end)

    hud.elapsed = 0
    hud:SetScript("OnUpdate", function(self, elapsed)
        self.elapsed = self.elapsed + elapsed
        if self.elapsed < TICK_SECONDS then
            return
        end

        self.elapsed = 0
        if HL:ShouldShowHUD() then
            UpdateClock()
        else
            self:Hide()
        end
    end)

    ApplyLayout()
end

local function Count(value)
    return value and tostring(value) or "-"
end

local function UpdateSide(side, team, resources, players, playerKills, npcKills)
    side.resources:SetText(team .. ": " .. resources)
    side.players:SetText("Players: " .. Count(players))
    side.kills:SetText(string.format("Kills P/N: %s/%s", Count(playerKills), Count(npcKills)))
end

function HL:ShouldShowHUD()
    if not Settings().enabled or self:IsInTransit() then
        return false
    end

    -- The first snapshot of a watched match brings its phase.
    return self:IsInMatch() or (self.spectating and self:GetPhase() ~= nil)
end

-- Called by HinterlandBG.lua whenever something the HUD shows has changed.
function HL:RefreshHUD()
    if not self:ShouldShowHUD() then
        if hud then
            hud:Hide()
        end
        return
    end

    if not hud then
        CreateHUD()
    end

    local match = self.match
    UpdateSide(hud.alliance, "Alliance", match.alliance, match.alliancePlayers,
        match.alliancePlayerKills, match.allianceNpcKills)
    UpdateSide(hud.horde, "Horde", match.horde, match.hordePlayers,
        match.hordePlayerKills, match.hordeNpcKills)

    local phase = PHASES[self:GetPhase()]
    hud.phase:SetText(phase and phase.text or "")
    if phase then
        hud.phase:SetTextColor(phase.r, phase.g, phase.b)
    end

    local affix = self:GetAffixText()
    hud.affix:SetText(affix and ("Affix: " .. affix) or "")
    UpdateClock()
    hud:Show()
end

-- =====================================================================
-- Options page (below "DC Mythic+")
-- =====================================================================

local function PositionLabel()
    local position = Settings().position
    for _, preset in ipairs(POSITIONS) do
        if preset.point == position then
            return preset.label
        end
    end
    return "Custom"
end

-- Builds the page and returns the function that fills in the stored settings.
local function CreateOptions(panel)
    local title = panel:CreateFontString(nil, "OVERLAY", "GameFontNormalLarge")
    title:SetPoint("TOPLEFT", 16, -16)
    title:SetText("Hinterland BG")

    local subtitle = panel:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    subtitle:SetPoint("TOPLEFT", title, "BOTTOMLEFT", 0, -8)
    subtitle:SetText("The HUD shows up in a match and while you watch one. Drag it to move it.")

    local enabled = CreateFrame("CheckButton", "DCHinterlandOptionEnabled", panel, "InterfaceOptionsCheckButtonTemplate")
    enabled:SetPoint("TOPLEFT", 16, -64)
    _G.DCHinterlandOptionEnabledText:SetText("Show the match HUD")
    enabled:SetScript("OnClick", function(self)
        Settings().enabled = self:GetChecked() and true or false
        HL:RefreshHUD()
    end)

    local scale = CreateFrame("Slider", "DCHinterlandOptionScale", panel, "OptionsSliderTemplate")
    scale:SetPoint("TOPLEFT", 24, -116)
    scale:SetWidth(220)
    scale:SetMinMaxValues(0.5, 2)
    scale:SetValueStep(0.1)
    _G.DCHinterlandOptionScaleLow:SetText("0.5")
    _G.DCHinterlandOptionScaleHigh:SetText("2.0")
    local function ShowScale(value)
        _G.DCHinterlandOptionScaleText:SetText(string.format("HUD scale: %.1f", value))
    end
    scale:SetScript("OnValueChanged", function(_, value)
        value = math.floor(value * 10 + 0.5) / 10
        Settings().scale = value
        ShowScale(value)
        ApplyLayout()
    end)

    local positionLabel = panel:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    positionLabel:SetPoint("TOPLEFT", 24, -160)
    positionLabel:SetText("HUD position")

    local dropdown = CreateFrame("Frame", "DCHinterlandOptionPosition", panel, "UIDropDownMenuTemplate")
    dropdown:SetPoint("TOPLEFT", 4, -174)
    UIDropDownMenu_SetWidth(dropdown, 180)
    UIDropDownMenu_Initialize(dropdown, function()
        for _, preset in ipairs(POSITIONS) do
            local info = UIDropDownMenu_CreateInfo()
            info.text = preset.label
            info.checked = Settings().position == preset.point
            info.func = function()
                Settings().position = preset.point
                UIDropDownMenu_SetText(dropdown, preset.label)
                ApplyLayout()
            end
            UIDropDownMenu_AddButton(info)
        end
    end)

    return function()
        local db = Settings()
        enabled:SetChecked(db.enabled)
        scale:SetValue(db.scale)
        ShowScale(db.scale)
        UIDropDownMenu_SetText(dropdown, PositionLabel())
    end
end

if type(InterfaceOptions_AddCategory) == "function" then
    optionsPanel = CreateFrame("Frame", "DCHinterlandOptions", UIParent)
    optionsPanel.name = "Hinterland BG"
    optionsPanel.parent = "DC Mythic+"
    optionsPanel:Hide()
    local showSettings
    optionsPanel:SetScript("OnShow", function(self)
        showSettings = showSettings or CreateOptions(self)
        showSettings()
    end)
    InterfaceOptions_AddCategory(optionsPanel)
end

function HL:OpenOptions()
    if optionsPanel and InterfaceOptionsFrame_OpenToCategory then
        -- The first call only opens the parent's list.
        InterfaceOptionsFrame_OpenToCategory(optionsPanel)
        InterfaceOptionsFrame_OpenToCategory(optionsPanel)
    end
end

SLASH_DCHINTERLAND1 = "/hlbg"
SlashCmdList["DCHINTERLAND"] = function(msg)
    msg = (msg or ""):lower()
    if msg:find("^%s*settings") or msg:find("^%s*config") then
        HL:OpenOptions()
    elseif namespace.GroupFinder and namespace.GroupFinder.ToggleHinterland then
        namespace.GroupFinder:ToggleHinterland()
    end
end
