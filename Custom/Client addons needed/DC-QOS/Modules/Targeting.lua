-- ============================================================
-- DC-QoS: Targeting (automatic target and interact key)
-- ============================================================
-- Both are the DarkChaos client's own (DarkChaos_Targeting.cpp): it chooses the target and uses the thing ahead, and
-- the key binding DCINTERACT is one of its own, so nothing here acts for the player. This file draws the picture of
-- what the key would use and has the controls on the Interface page. Another client lacks the functions: no controls.
-- ============================================================

local addon = DCQOS

if type(DCGetInteractInfo) ~= "function" or type(GetCVar) ~= "function" then return end

local COMMAND = "DCINTERACT"
local MODIFIERS = {
    LSHIFT = true, RSHIFT = true, LCTRL = true, RCTRL = true, LALT = true, RALT = true,
}
local MOUSE_KEYS = { MiddleButton = "BUTTON3", Button4 = "BUTTON4", Button5 = "BUTTON5" }

-- ============================================================
-- The picture over what the interact key would use
-- ============================================================
local icon = CreateFrame("Frame", "DCQOSInteractIcon", UIParent)
icon:SetFrameStrata("LOW")
icon:SetWidth(30)
icon:SetHeight(30)
icon:Hide()
icon.picture = icon:CreateTexture(nil, "ARTWORK")
icon.picture:SetAllPoints(icon)
icon.key = icon:CreateFontString(nil, "OVERLAY", "NumberFontNormal")
icon.key:SetPoint("TOP", icon, "BOTTOM", 0, 2)

-- Each frame, as the thing moves in the picture with every step. The client answers with nothing at once while no key
-- is set, dcInteractIcon is 0 or there is nothing to use
local watcher = CreateFrame("Frame", nil, UIParent)
local function Watch()
    local name, picture, inReach, x, y, key = DCGetInteractInfo()
    if not name then
        if icon.shownKey then
            icon.shownKey = nil
            icon:Hide()
        end
        return
    end

    if icon.shownPicture ~= picture then
        icon.shownPicture = picture
        icon.picture:SetTexture(picture)
    end
    if icon.shownKey ~= key or icon.shownReach ~= inReach then
        if not icon.shownKey then icon:Show() end
        icon.shownKey, icon.shownReach = key, inReach
        icon.key:SetText(GetBindingText(key, "KEY_", 1))
        icon:SetAlpha(inReach and 1 or 0.6)
    end

    local scale = UIParent:GetEffectiveScale()
    icon:SetPoint("CENTER", UIParent, "BOTTOMLEFT", x / scale, y / scale)
end

-- Without a key there is nothing to show: no watching until one is set
local function WatchWithKey()
    watcher:SetScript("OnUpdate", GetBindingKey(COMMAND) and Watch or nil)
    Watch()
end
watcher:RegisterEvent("PLAYER_ENTERING_WORLD")
watcher:RegisterEvent("UPDATE_BINDINGS")
watcher:SetScript("OnEvent", WatchWithKey)

-- ============================================================
-- The controls on the Interface page (Interface.lua)
-- ============================================================
local function SetClientVariable(name, value)
    pcall(SetCVar, name, value)
end

local function AddTooltip(control, title, text)
    control:SetScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
        GameTooltip:SetText(title)
        GameTooltip:AddLine(text, 1, 1, 1, true)
        GameTooltip:Show()
    end)
    control:SetScript("OnLeave", function() GameTooltip:Hide() end)
end

local function ClearKeys()
    local first, second = GetBindingKey(COMMAND)
    if first then SetBinding(first) end
    if second then SetBinding(second) end
end

-- key: nil takes the key away
local function SetInteractKey(key)
    if InCombatLockdown() then
        addon:Print("Key bindings cannot be changed in combat.", true)
        return
    end

    local before = key and GetBindingAction(key) or ""
    ClearKeys()
    if key then
        SetBinding(key, COMMAND)
        if before ~= "" and before ~= COMMAND then
            addon:Print(GetBindingText(key, "KEY_") .. " no longer does: " .. (_G["BINDING_NAME_" .. before] or before), true)
        end
    end
    SaveBindings(GetCurrentBindingSet())
end

local function WithModifiers(key)
    -- The client knows a combination only in this order: ALT-CTRL-SHIFT-key
    return (IsAltKeyDown() and "ALT-" or "") .. (IsControlKeyDown() and "CTRL-" or "")
        .. (IsShiftKeyDown() and "SHIFT-" or "") .. key
end

local function CreateKeyButton(parent)
    local button = CreateFrame("Button", nil, parent, "UIPanelButtonTemplate")
    button:SetWidth(150)
    button:SetHeight(22)
    button:RegisterForClicks("AnyUp")

    local function Show()
        local key = GetBindingKey(COMMAND)
        button:SetText(button.asking and "Press a key..." or key and GetBindingText(key, "KEY_") or "Not set")
    end
    local function Ask(asking)
        button.asking = asking
        button:EnableKeyboard(asking)
        Show()
    end

    button:SetScript("OnClick", function(self, mouse)
        if self.asking and MOUSE_KEYS[mouse] then
            SetInteractKey(WithModifiers(MOUSE_KEYS[mouse]))
            Ask(false)
        elseif mouse == "RightButton" then
            SetInteractKey(nil)
            Ask(false)
        elseif mouse == "LeftButton" then
            Ask(not self.asking)
        end
    end)
    button:SetScript("OnKeyDown", function(self, key)
        if not self.asking or MODIFIERS[key] or key == "UNKNOWN" then return end
        if key ~= "ESCAPE" then SetInteractKey(WithModifiers(key)) end
        Ask(false)
    end)
    button:SetScript("OnHide", function() Ask(false) end)
    button:SetScript("OnShow", Show)
    Ask(false)
    return button
end

function addon:CreateTargetingOptions(parent, yOffset)
    local header = parent:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    header:SetPoint("TOPLEFT", 16, yOffset)
    header:SetText("Targets and interaction")
    yOffset = yOffset - 25

    local autoCb = self:CreateCheckbox(parent)
    autoCb:SetPoint("TOPLEFT", 16, yOffset)
    autoCb.Text:SetText("Target the enemy in front of you by itself")
    autoCb:SetChecked(tonumber(GetCVar("dcAutoTarget")) == 1)
    autoCb:SetScript("OnClick", function(box)
        SetClientVariable("dcAutoTarget", box:GetChecked() and "1" or "0")
    end)
    AddTooltip(autoCb, "Automatic target", "The enemy your character faces becomes your target. Who fights you or your group comes first. A target you choose yourself stays, and peaceful creatures and other players are left alone. Tab goes on to the next enemy, Escape clears the target until you move or turn.")
    yOffset = yOffset - 45

    local rangeSlider = self:CreateSlider(parent)
    rangeSlider:SetPoint("TOPLEFT", 16, yOffset)
    rangeSlider:SetWidth(220)
    rangeSlider:SetMinMaxValues(10, 41)
    rangeSlider:SetValueStep(1)
    rangeSlider.Text:SetText("Automatic target: how far (yards)")
    rangeSlider.Low:SetText("10")
    rangeSlider.High:SetText("41")
    rangeSlider:SetValue(tonumber(GetCVar("dcAutoTargetRange")) or 30)
    rangeSlider:SetScript("OnValueChanged", function(slider, value)
        -- The slider reports values between its steps while it is dragged
        local rounded = math.floor(value + 0.5)
        if slider._dcqosLastValue == rounded then return end
        slider._dcqosLastValue = rounded
        SetClientVariable("dcAutoTargetRange", tostring(rounded))
    end)
    yOffset = yOffset - 45

    local keyLabel = parent:CreateFontString(nil, "ARTWORK", "GameFontHighlight")
    keyLabel:SetPoint("TOPLEFT", 20, yOffset - 5)
    keyLabel:SetText("Interact key")
    local keyButton = CreateKeyButton(parent)
    keyButton:SetPoint("TOPLEFT", 120, yOffset)
    AddTooltip(keyButton, "Interact key", "One key for what a right click does with the nearest thing in front of you: talk, loot, skin, open, gather, use. Click here and press the key; Escape cancels, a right click takes the key away.")
    yOffset = yOffset - 30

    local iconCb = self:CreateCheckbox(parent)
    iconCb:SetPoint("TOPLEFT", 16, yOffset)
    iconCb.Text:SetText("Show what the interact key would use")
    iconCb:SetChecked(tonumber(GetCVar("dcInteractIcon")) == 1)
    iconCb:SetScript("OnClick", function(box)
        SetClientVariable("dcInteractIcon", box:GetChecked() and "1" or "0")
    end)
    AddTooltip(iconCb, "Picture of the interact key", "A small picture and the key over what it would use, grey while that is out of reach. Shows only once a key is set.")

    return yOffset - 35
end
