-- ============================================================
-- DC-QoS: Portrait rings
-- ============================================================
-- The dragon rings of rare and elite creatures around the portraits of players. On the player's own frame it is one of
-- free choice, which nobody else sees. On the target and focus frame it shows the prestige, which the server puts on
-- the player as a buff that everybody's client gets. The pictures are the game's own. Interface.lua places the frames
-- so that a ring has room.
-- ============================================================

local addon = DCQOS

local PLAIN = "Interface\\TargetingFrame\\UI-TargetingFrame"
local RINGS = {
    silver = PLAIN .. "-Rare",
    silverwing = PLAIN .. "-Rare-Elite",
    gold = PLAIN .. "-Elite",
}

-- The buffs of prestige 1 to 10 are 800010 to 800019 (dc_prestige_system.cpp)
local BUFF_BEFORE_FIRST = 800009
local MAX_PRESTIGE = 10

local function RingForPrestige(level)
    return level >= MAX_PRESTIGE and "gold" or level >= 5 and "silverwing" or "silver"
end

-- The part of the picture, the height and the place of the red glow for threat, with and without a ring. The numbers
-- are TargetFrame_CheckClassification's; the player's frame is its mirror picture.
local function PlaceGlow(glow, frame, ring, mirrored)
    if not glow then return end

    local top, bottom = 0, 0.181640625
    if ring then top, bottom = 0.181640625, 0.400390625 end
    if mirrored then
        glow:SetTexCoord(0.9453125, 0, top, bottom)
    else
        glow:SetTexCoord(0, 0.9453125, top, bottom)
    end
    glow:SetWidth(242)
    glow:SetHeight(ring and 112 or 93)
    if mirrored then
        glow:SetPoint("TOPLEFT", frame, "TOPLEFT", ring and 11 or 13, ring and 9 or 0)
    else
        glow:SetPoint("TOPLEFT", frame, "TOPLEFT", ring and -22 or -24, ring and 9 or 0)
    end
end

-- ============================================================
-- Target and focus frame: the prestige of the player there
-- ============================================================
-- Which ring a frame has from here. Not kept on the frame itself (its haveElite): the game's code would read what an
-- addon wrote and be blocked from protected things after that.
local shown = {}

local function RingOfUnit(unit)
    if not addon.settings.interface.prestigeRings or not UnitIsPlayer(unit) then return nil end

    for index = 1, 255 do
        local name, _, _, _, _, _, _, _, _, _, spellId = UnitAura(unit, index, "HELPFUL")
        if not name then return nil end

        local level = (spellId or 0) - BUFF_BEFORE_FIRST
        if level >= 1 and level <= MAX_PRESTIGE then return RingForPrestige(level) end
    end
end

local function PaintFrame(frame, ring)
    shown[frame] = ring
    frame.borderTexture:SetTexture(RINGS[ring] or PLAIN)
    PlaceGlow(frame.threatIndicator, frame, ring, false)
end

-- The buff can come, go or change while the player is the target. And the game does not look at the classification at
-- all for the small focus frame, which is the usual one: there it is this alone that paints a ring and takes it away.
local function UpdateFrame(frame)
    if not frame or not UnitExists(frame.unit) then return end

    local ring = RingOfUnit(frame.unit)
    if ring == shown[frame] then return end
    PaintFrame(frame, ring)
    if frame.spellbar then Target_Spellbar_AdjustPosition(frame.spellbar) end
end

-- The cast bar stands lower under a dragon's tail, as it does for elite creatures
local function LowerBar(bar)
    local frame = bar:GetParent()
    if shown[frame] and not frame.haveToT and (frame.auraRows or 0) <= 1 then
        bar:SetPoint("TOPLEFT", frame, "BOTTOMLEFT", 25, -5)
    end
end

local function HookFrames()
    hooksecurefunc("TargetFrame_CheckClassification", function(frame)
        if frame ~= TargetFrame and frame ~= FocusFrame then return end

        -- The game has just painted the frame for what is there now
        shown[frame] = nil
        local ring = RingOfUnit(frame.unit)
        if ring then PaintFrame(frame, ring) end
    end)

    -- A cast places the bar as it appears. TargetFrame.xml calls the game's function for that directly, not by its
    -- name, so the hook of the name does not see it.
    hooksecurefunc("Target_Spellbar_AdjustPosition", LowerBar)
    TargetFrame.spellbar:HookScript("OnShow", LowerBar)
    FocusFrame.spellbar:HookScript("OnShow", LowerBar)
end

local listener = CreateFrame("Frame")
listener:SetScript("OnEvent", function(_, event, unit)
    if unit == "target" then
        UpdateFrame(TargetFrame)
    elseif unit == "focus" or event == "PLAYER_FOCUS_CHANGED" then
        UpdateFrame(FocusFrame)
    end
end)

-- ============================================================
-- The player's own frame
-- ============================================================
local ownRing

local function UpdateOwnFrame()
    local ring = addon.settings.interface.portraitRing
    if not RINGS[ring] then ring = nil end
    if ring == ownRing then return end

    ownRing = ring
    PlayerFrameTexture:SetTexture(RINGS[ring] or PLAIN)
    PlaceGlow(PlayerFrameFlash, PlayerFrame, ring, true)
end

-- ============================================================
-- Module
-- ============================================================
local hooked

local function OnEnable()
    if not hooked then
        hooked = true
        HookFrames()
    end
    listener:RegisterEvent("UNIT_AURA")
    listener:RegisterEvent("PLAYER_FOCUS_CHANGED")
    UpdateOwnFrame()
    UpdateFrame(TargetFrame)
    UpdateFrame(FocusFrame)
end

addon:RegisterModule("PortraitRings", {
    displayName = "Portrait rings",
    settingKey = "interface",
    defaults = { interface = { portraitRing = "silver", prestigeRings = true } },
    OnEnable = OnEnable,
})

-- ============================================================
-- The controls on the Interface page (Interface.lua)
-- ============================================================
local CHOICES = {
    { ring = "none", text = "No ring around my portrait" },
    { ring = "silver", text = "Silver dragon" },
    { ring = "silverwing", text = "Silver dragon with a wing" },
    { ring = "gold", text = "Golden dragon with a wing" },
}

local function AddTooltip(control, title, text)
    control:SetScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
        GameTooltip:SetText(title)
        GameTooltip:AddLine(text, 1, 1, 1, true)
        GameTooltip:Show()
    end)
    control:SetScript("OnLeave", function() GameTooltip:Hide() end)
end

function addon:CreatePortraitRingOptions(parent, yOffset)
    local header = parent:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    header:SetPoint("TOPLEFT", 16, yOffset)
    header:SetText("Portrait rings")
    yOffset = yOffset - 25

    local boxes = {}
    local function ShowChoice()
        local ring = addon.settings.interface.portraitRing
        for choice, box in pairs(boxes) do
            box:SetChecked(choice == (RINGS[ring] and ring or "none"))
        end
    end

    for _, info in ipairs(CHOICES) do
        local box = self:CreateCheckbox(parent)
        boxes[info.ring] = box
        box:SetPoint("TOPLEFT", 16, yOffset)
        box.Text:SetText(info.text)
        box:SetScript("OnClick", function()
            addon:SetSetting("interface.portraitRing", info.ring)
            ShowChoice()
            UpdateOwnFrame()
            addon.PlaceUnitFrames()
        end)
        AddTooltip(box, info.text, "For your own frame. Only you see it. With a dragon the frame stands a little further to the right, so that it is not cut off at the edge of the screen.")
        yOffset = yOffset - 25
    end
    ShowChoice()
    yOffset = yOffset - 5

    local prestigeBox = self:CreateCheckbox(parent)
    prestigeBox:SetPoint("TOPLEFT", 16, yOffset)
    prestigeBox.Text:SetText("Prestige rings on the target and focus frame")
    prestigeBox:SetChecked(self.settings.interface.prestigeRings)
    prestigeBox:SetScript("OnClick", function(box)
        addon:SetSetting("interface.prestigeRings", box:GetChecked() and true or false)
        UpdateFrame(TargetFrame)
        UpdateFrame(FocusFrame)
    end)
    AddTooltip(prestigeBox, "Prestige rings", "Players with prestige have a dragon around their portrait: silver from prestige 1, silver with a wing from 5, gold at 10.")

    return yOffset - 35
end
