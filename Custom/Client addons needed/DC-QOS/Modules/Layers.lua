-- ============================================================
-- DC-QoS: Layers (the notice before a player changes the layer)
-- ============================================================
-- A continent with many players exists several times. When the server moves the player to another copy, there is no
-- loading screen, so a small notice says it before: why, and how long it still takes. A click goes at once. Modelled
-- on the notice of WoW Forever: light blue text, no close button, a button beside it folds it away.
--
-- What is coming and the texts are from DC-AddonProtocol/DCLayers.lua, which DC-InfoBar uses as well. While this
-- module is on, the server writes no chat lines about it.
-- ============================================================

local addon = DCQOS
local Feed = DCAddonProtocol and DCAddonProtocol.Layers
if not Feed then return end

local COLOR = { 0.35, 0.72, 1.0 }
local WIDTH, HEIGHT, REMINDER_HEIGHT = 250, 50, 30
local FOLD_SIZE = 16
local REMINDER_AFTER = 15       -- seconds, then the shorter text
local RESULT_TIME = 3           -- seconds for "You are on layer 2 now"
local FADE_TIME = 0.5
local UPDATE_INTERVAL = 0.2

-- The changes that groupNotices is about. All others are always shown.
local GROUP_REASONS = { group = true, follow = true }

local Layers = {
    displayName = "Layers",
    settingKey = "layers",
    icon = "Interface\\Icons\\Spell_Arcane_PortalDalaran",
    defaults = {
        layers = {
            enabled = true,
            groupNotices = "notice",    -- "notice", "chat" or "off"
        },
    },
}

local toast             -- the place among the toasts: the notice itself and the button beside it
local result            -- text shown until resultEnd, after the change or when it is not needed any more
local resultEnd = 0
local foldedSince       -- of the change the player folded away
local announcedSince    -- of the change that is in the chat already

local function GetGroupMode()
    return addon:GetSetting("layers.groupNotices")
end

local function IsShown(reason)
    return not GROUP_REASONS[reason] or GetGroupMode() == "notice"
end

local function Say(text)
    DEFAULT_CHAT_FRAME:AddMessage(text, COLOR[1], COLOR[2], COLOR[3])
end

local function GetChange()
    return Feed.state and Feed.state.change
end

-- ============================================================
-- The notice
-- ============================================================

local function ShowTooltip(owner)
    local state = Feed.state
    if not state then return end

    GameTooltip:SetOwner(owner, "ANCHOR_BOTTOM")
    GameTooltip:SetText(string.format("Layer %d of %s", state.layer, state.mapName), 1, 1, 1)
    if state.change then
        GameTooltip:AddLine(Feed:GetChangeText() .. ".", COLOR[1], COLOR[2], COLOR[3], true)
        GameTooltip:AddLine(Feed:GetReasonText(), nil, nil, nil, true)
    end
    GameTooltip:AddLine(Feed.EXPLANATION, 0.7, 0.7, 0.7, true)

    if owner == toast.fold then
        GameTooltip:AddLine(toast.isFolded and "Click to show the notice." or "Click to fold the notice away.", 0, 1, 0)
    elseif state.change then
        local can, why = Feed:CanGoNow()
        if can then
            GameTooltip:AddLine("Click to go now.", 0, 1, 0)
        else
            GameTooltip:AddLine(why, 1, 0.1, 0.1, true)
        end
    end
    GameTooltip:Show()
end

local function GetText()
    if result then
        return result
    end

    local change = GetChange()
    if GetTime() - change.since >= REMINDER_AFTER then
        return Feed:GetShortChangeText()
    end

    local lines = Feed:GetChangeText() .. "\n" .. Feed:GetReasonText()
    return Feed:CanGoNow() and lines .. " Click to go now." or lines
end

local function Hide()
    result = nil
    if toast and toast.isPlaced then
        toast.isPlaced = nil
        if GameTooltip:IsOwned(toast.body) or GameTooltip:IsOwned(toast.fold) then
            GameTooltip:Hide()
        end
        addon:HideOwnToast(toast)
    end
end

local function SetFoldTexture(isFolded)
    local name = isFolded and "Interface\\Buttons\\UI-PlusButton-" or "Interface\\Buttons\\UI-MinusButton-"
    toast.fold:SetNormalTexture(name .. "Up")
    toast.fold:SetPushedTexture(name .. "Down")
end

-- Everything that follows from the time: the text, its size, the end of a result
local function Refresh()
    local change = GetChange()
    local now = GetTime()
    if result and now >= resultEnd then
        result = nil
    end
    if not result and not (change and IsShown(change.reason)) then
        Hide()
        return
    end

    local isFolded = not result and foldedSince == change.since
    local text = GetText()
    if toast.text ~= text then
        toast.text = text
        toast.body.label:SetText(text)
        if GameTooltip:IsOwned(toast.body) then
            ShowTooltip(toast.body)
        end
    end
    toast:SetAlpha(result and math.min(1, (resultEnd - now) / FADE_TIME) or 1)

    local height = isFolded and FOLD_SIZE or string.find(text, "\n", 1, true) and HEIGHT or REMINDER_HEIGHT
    if toast.isPlaced and toast.height == height and toast.isFolded == isFolded then
        return
    end

    toast.height, toast.isFolded, toast.isPlaced = height, isFolded, true
    toast:SetHeight(height)
    SetFoldTexture(isFolded)
    if isFolded then
        toast.body:Hide()
    else
        toast.body:Show()
    end
    if result then
        toast.fold:Hide()
    else
        toast.fold:Show()
    end
    addon:ShowOwnToast(toast)
end

local function CreateToast()
    toast = CreateFrame("Frame", "DCQOSLayerNotice", UIParent)
    toast:SetWidth(WIDTH)
    toast:SetHeight(HEIGHT)
    toast:Hide()

    local body = CreateFrame("Button", nil, toast)
    body:SetAllPoints(toast)
    body:SetBackdrop({
        bgFile = "Interface\\DialogFrame\\UI-DialogBox-Background",
        edgeFile = "Interface\\Tooltips\\UI-Tooltip-Border",
        tile = true,
        tileSize = 16,
        edgeSize = 12,
        insets = { left = 3, right = 3, top = 3, bottom = 3 },
    })
    body:SetBackdropColor(0.04, 0.08, 0.12, 0.92)
    body:SetBackdropBorderColor(COLOR[1], COLOR[2], COLOR[3], 1)
    body.label = body:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    body.label:SetPoint("CENTER")
    body.label:SetWidth(WIDTH - 16)
    body.label:SetTextColor(COLOR[1], COLOR[2], COLOR[3])
    body:SetScript("OnClick", function(self)
        Feed:GoNow()
        ShowTooltip(self)
    end)
    body:SetScript("OnEnter", ShowTooltip)
    body:SetScript("OnLeave", function() GameTooltip:Hide() end)
    toast.body = body

    local fold = CreateFrame("Button", nil, toast)
    fold:SetWidth(FOLD_SIZE)
    fold:SetHeight(FOLD_SIZE)
    fold:SetPoint("TOPLEFT", toast, "TOPRIGHT", 2, 0)
    fold:SetHighlightTexture("Interface\\Buttons\\UI-PlusButton-Hilight", "ADD")
    fold:SetScript("OnClick", function(self)
        local change = GetChange()
        if change then
            foldedSince = foldedSince ~= change.since and change.since or nil
            Refresh()
            ShowTooltip(self)
        end
    end)
    fold:SetScript("OnEnter", ShowTooltip)
    fold:SetScript("OnLeave", function() GameTooltip:Hide() end)
    toast.fold = fold

    local wait = 0
    toast:SetScript("OnUpdate", function(_, elapsed)
        wait = wait - elapsed
        if wait <= 0 then
            wait = UPDATE_INTERVAL
            Refresh()
        end
    end)
    addon:RegisterScalableFrame(toast)
end

-- ============================================================
-- What the server says
-- ============================================================

local function ShowResult(text)
    result, resultEnd = text, GetTime() + RESULT_TIME
end

local function OnState(state, event, reason)
    local change = state.change
    -- A change without a notice before it, such as a summon, is about somebody the player goes to.
    reason = reason or "follow"

    if event == "done" then
        local text = string.format("You are on layer %d now", state.layer)
        if IsShown(reason) then
            ShowResult(text)
        elseif GetGroupMode() == "chat" then
            Say(text .. ".")
        end
    elseif event == "off" and toast.isPlaced then
        ShowResult(string.format("You stay on layer %d", state.layer))
    elseif change then
        result = nil
    end

    if change and not IsShown(change.reason) and GetGroupMode() == "chat" and announcedSince ~= change.since then
        announcedSince = change.since
        Say(Feed:GetChangeText() .. ". " .. Feed:GetReasonText())
    end
    Refresh()
end

function Layers.OnEnable()
    CreateToast()
    Feed:SetShowsNotices(true)
    Feed:RegisterListener(OnState)

    addon:RegisterEvent("SETTING_CHANGED", function(path)
        if path == "layers.enabled" then
            Feed:SetShowsNotices(addon:GetSetting(path) ~= false)
        elseif path == "layers.groupNotices" then
            Refresh()
        end
    end)
end

-- ============================================================
-- Settings
-- ============================================================

local GROUP_MODES = {
    { mode = "notice", text = "Show a notice with a countdown" },
    { mode = "chat", text = "Write a line in the chat" },
    { mode = "off", text = "Say nothing" },
}

function Layers.CreateSettings(parent)
    local title = parent:CreateFontString(nil, "ARTWORK", "GameFontNormalLarge")
    title:SetPoint("TOPLEFT", 16, -16)
    title:SetText("Layers")

    local description = parent:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    description:SetPoint("TOPLEFT", 16, -40)
    description:SetWidth(560)
    description:SetJustifyH("LEFT")
    description:SetText(Feed.EXPLANATION .. " There is no loading screen when you change the layer, so a small notice tells you beforehand. Click it to go at once.")

    local enabled = addon:CreateCheckbox(parent)
    enabled:SetPoint("TOPLEFT", 16, -86)
    enabled.Text:SetText("Show notices (otherwise the server writes them in the chat)")
    enabled:SetChecked(addon:GetSetting("layers.enabled") ~= false)
    enabled:SetScript("OnClick", function(self)
        addon:SetSetting("layers.enabled", self:GetChecked())
    end)

    local header = addon:CreateSectionHeader(parent, "When you go to your group or to a player")
    header:SetPoint("TOPLEFT", 16, -124)

    local boxes = {}
    local function ShowMode()
        for mode, box in pairs(boxes) do
            box:SetChecked(GetGroupMode() == mode)
        end
    end
    for index, info in ipairs(GROUP_MODES) do
        local box = addon:CreateCheckbox(parent)
        box:SetPoint("TOPLEFT", 16, -118 - index * 26)
        box.Text:SetText(info.text)
        box:SetScript("OnClick", function()
            addon:SetSetting("layers.groupNotices", info.mode)
            ShowMode()
        end)
        boxes[info.mode] = box
    end
    ShowMode()

    local note = parent:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    note:SetPoint("TOPLEFT", 16, -232)
    note:SetWidth(560)
    note:SetJustifyH("LEFT")
    note:SetText("A notice always comes when your layer closes, or when an event such as Wintergrasp is on another one.")

    return -260
end

addon:RegisterSettingsKeywords("Layers", { "layer", "layers", "shard", "notice", "countdown", "group", "wintergrasp" })
addon:RegisterModule("Layers", Layers)
