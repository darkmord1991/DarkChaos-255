--[[
    DC-WorldQuests MapPins.lua
    ==========================

    Pins of today's world quests on the world map and the button that switches them (retail: WorldQuestDataProvider,
    POIButton, WorldMapTrackingOptionsButton).

    The pins are children of WorldMapButton, the map picture's own frame, so every view of the map (full screen, quest
    list, small window, DC-QOS's window and zoom) moves them along. The views scale that frame; the pins undo the
    scale and keep one size on the screen, as on retail. Their layer lies above DC-QOS's quest pins. The filter button
    stays on WorldMapFrame, or zooming would carry it off.
]]

local _, WQ = ...
local L = WQ.L

local PIN_SIZE = 20
local LEVEL_ABOVE_MAP = 40              -- DC-QOS QuestMapPins starts at 8 and counts up
local MAX_LEVEL = 120                   -- the client's frame levels end below 128
local REFRESH_SECONDS = 1               -- the clock and the times, while the map is open
local PIN_GAP = 2                       -- two pins closer than this are pushed apart
local PORTAL_WIDTH, PORTAL_HEIGHT = 32, 33

local overlay, filter
local pins = {}

-- ----------------------------------------------------------------------------
-- One pin
-- ----------------------------------------------------------------------------

local function DrawPin(pin)
    local quest = pin.quest
    local kind = WQ.KINDS[quest.k]
    local state = WQ.GetState(quest)
    local tracked = WQ.IsTracked(quest)
    local dim = state == WQ.DONE or WQ.MissingLevel(quest) ~= nil

    WQ.SetAtlas(pin.disc, (tracked and "poi-tracked" or "poi") .. (pin.pressed and "-pressed" or ""))
    local portal = kind.portal and state ~= WQ.READY
    WQ.SetShown(pin.disc, not portal)
    if portal then
        WQ.SetAtlas(pin.icon, "portal", PORTAL_WIDTH, PORTAL_HEIGHT)
    else
        WQ.SetKindIcon(pin.icon, quest)
    end
    local edge = portal and -(PORTAL_WIDTH - PIN_SIZE) / 2 or -3
    pin:SetHitRectInsets(edge, edge, edge, edge)
    pin.icon:ClearAllPoints()
    pin.icon:SetPoint("CENTER", pin, "CENTER", pin.pressed and 1 or 0, pin.pressed and -1 or 0)

    WQ.SetShown(pin.dragon, kind.elite)
    WQ.SetShown(pin.glow, tracked)
    if tracked then
        if kind.elite then
            WQ.SetAtlas(pin.glow, "dragon-glow")
        else
            WQ.SetAtlas(pin.glow, "poi-outerglow")
        end
    end

    for _, texture in ipairs({ pin.disc, pin.icon, pin.dragon }) do
        texture:SetDesaturated(dim and 1 or nil)
        texture:SetVertexColor(dim and 0.75 or 1, dim and 0.75 or 1, dim and 0.75 or 1)
    end
    WQ.SetShown(pin.check, state == WQ.DONE)
    local left = WQ.SecondsLeft(quest)
    WQ.SetShown(pin.clock, state ~= WQ.DONE and left ~= nil and left <= WQ.TIME_LOW)
end

local function PinOnClick(self, button)
    local quest = self.quest
    if button == "RightButton" then
        -- As a click on the map beside it: out to the next larger map.
        if WorldMapZoomOutButton_OnClick then
            WorldMapZoomOutButton_OnClick()
        end
        return
    end

    local state = WQ.GetState(quest)
    if state == WQ.READY and #quest.ch > 0 then
        WQ:OpenChoice(quest.q, quest.t, quest.ch)
    elseif state ~= WQ.DONE then
        WQ:ToggleTracked(quest)
    end
end

local function CreatePin(index)
    local pin = CreateFrame("Button", "DCWorldQuestsPin" .. index, overlay)
    pin:SetWidth(PIN_SIZE)
    pin:SetHeight(PIN_SIZE)
    pin:RegisterForClicks("LeftButtonUp", "RightButtonUp")

    pin.glow = WQ.NewTexture(pin, "BACKGROUND", "poi-outerglow")
    pin.glow:SetPoint("CENTER")
    pin.dragon = WQ.NewTexture(pin, "BORDER", "dragon")
    pin.dragon:SetPoint("CENTER")
    pin.disc = WQ.NewTexture(pin, "ARTWORK", "poi")
    pin.disc:SetPoint("CENTER")
    pin.icon = WQ.NewTexture(pin, "OVERLAY", "icon")
    pin.icon:SetPoint("CENTER")

    local shine = WQ.NewTexture(pin, "HIGHLIGHT", "poi-innerglow")
    shine:SetPoint("CENTER")
    shine:SetBlendMode("ADD")

    -- Above the icon: the stock client draws one layer in no fixed order.
    local top = CreateFrame("Frame", nil, pin)
    top:SetAllPoints(pin)
    pin.top = top
    pin.clock = WQ.NewTexture(top, "ARTWORK", "clock")
    pin.clock:SetPoint("CENTER", pin, "CENTER", 9, -9)
    pin.check = WQ.NewTexture(top, "ARTWORK", "check-big", 24, 21)
    pin.check:SetPoint("CENTER", pin, "CENTER", 3, 1)

    pin:SetScript("OnMouseDown", function(self)
        self.pressed = true
        DrawPin(self)
    end)
    pin:SetScript("OnMouseUp", function(self)
        self.pressed = nil
        DrawPin(self)
    end)
    pin:SetScript("OnHide", function(self)
        self.pressed = nil
    end)
    pin:SetScript("OnEnter", function(self)
        WQ.ShowTooltip(self, "quest", self.quest)
    end)
    pin:SetScript("OnLeave", WQ.HideTooltip)
    pin:SetScript("OnClick", PinOnClick)
    return pin
end

-- ----------------------------------------------------------------------------
-- All pins
-- ----------------------------------------------------------------------------

-- Undoes the scale of the map view.
local function PinScale()
    local map, frame = WorldMapButton:GetEffectiveScale(), WorldMapFrame:GetEffectiveScale()
    return map > 0 and frame > 0 and frame / map or 1
end
WQ.PinScale = PinScale

-- Neighbours closer than their width move apart along the line between them, a few times over.
local function Spread(spots)
    for _ = 1, 8 do
        local moved = false
        for i = 1, #spots - 1 do
            for j = i + 1, #spots do
                local a, b = spots[i], spots[j]
                local dx, dy = b.px - a.px, b.py - a.py
                local distance = math.sqrt(dx * dx + dy * dy)
                local wanted = (a.size + b.size) / 2 + PIN_GAP
                if distance < wanted - 0.5 then
                    if distance < 0.1 then
                        dx, dy, distance = 1, 0, 1
                    end
                    local push = (wanted - math.min(distance, wanted)) / 2
                    dx, dy = dx / distance * push, dy / distance * push
                    a.px, a.py, b.px, b.py = a.px - dx, a.py - dy, b.px + dx, b.py + dy
                    moved = true
                end
            end
        end
        if not moved then
            break
        end
    end
end

local function HidePins(from)
    for index = from, #pins do
        pins[index]:Hide()
    end
end

function WQ:RefreshPins()
    if not overlay or not self.IsMapOpen() then
        return
    end

    local map, lowerFloor = WQ.GetMapToDraw()
    local ours = WQ.HasQuests(map) and self.known and not self.disabled
    WQ.SetShown(filter, ours)
    if not map or lowerFloor or not self.db.showPins or self.disabled then
        HidePins(1)
        return
    end

    local scale = PinScale()
    local width, height = overlay:GetWidth() / scale, overlay:GetHeight() / scale
    local spots = {}
    for _, quest in ipairs(self.order) do
        if WQ.IsListed(quest) then
            local x, y = WQ.GetPinPosition(map, quest)
            if x then
                spots[#spots + 1] = {
                    quest = quest, px = x * width, py = y * height,
                    size = WQ.KINDS[quest.k].portal and PORTAL_WIDTH or PIN_SIZE,
                }
            end
        end
    end
    Spread(spots)

    local level = math.min(overlay:GetFrameLevel() + 1, MAX_LEVEL)
    for index, spot in ipairs(spots) do
        local pin = pins[index]
        if not pin then
            pin = CreatePin(index)
            pins[index] = pin
        end
        pin.quest = spot.quest
        pin:SetScale(scale)
        pin:SetFrameLevel(level)
        pin.top:SetFrameLevel(level + 1)
        pin:ClearAllPoints()
        pin:SetPoint("CENTER", overlay, "TOPLEFT", spot.px, -spot.py)
        DrawPin(pin)
        pin:Show()
    end
    HidePins(#spots + 1)
    overlay.scale, overlay.count = scale, #spots
end

function WQ.GetPins()
    return pins, overlay
end

-- ----------------------------------------------------------------------------
-- The filter button
-- ----------------------------------------------------------------------------

local menu

local function FillMenu()
    local info = UIDropDownMenu_CreateInfo()
    info.text = L.FILTER_TITLE
    info.isTitle = 1
    info.notCheckable = 1
    UIDropDownMenu_AddButton(info)

    for _, entry in ipairs({ { "showPins", L.HEADER }, { "showBoard", L.FILTER_BOARDS } }) do
        info = UIDropDownMenu_CreateInfo()
        info.text = entry[2]
        info.checked = WQ.db[entry[1]] and 1 or nil
        info.keepShownOnClick = 1
        info.func = function()
            WQ:SetOption(entry[1], not WQ.db[entry[1]])
        end
        UIDropDownMenu_AddButton(info)
    end
end

local function CreateFilter()
    filter = CreateFrame("Button", "DCWorldQuestsFilterButton", WorldMapFrame)
    filter:SetWidth(32)
    filter:SetHeight(32)
    filter:SetPoint("TOPRIGHT", WorldMapDetailFrame, "TOPRIGHT", -4, -4)
    filter.face = WQ.NewTexture(filter, "ARTWORK", "filter", 32, 32)
    filter.face:SetPoint("CENTER")
    local shine = WQ.NewTexture(filter, "HIGHLIGHT", "filter", 32, 32)
    shine:SetPoint("CENTER")
    shine:SetBlendMode("ADD")
    shine:SetAlpha(0.4)

    filter:SetScript("OnMouseDown", function()
        WQ.SetAtlas(filter.face, "filter-down", 32, 32)
    end)
    filter:SetScript("OnMouseUp", function()
        WQ.SetAtlas(filter.face, "filter", 32, 32)
    end)
    filter:SetScript("OnEnter", function(self)
        local tooltip = UIParent:IsVisible() and GameTooltip or WorldMapTooltip or GameTooltip
        tooltip:SetOwner(self, "ANCHOR_LEFT")
        tooltip:AddLine(L.HEADER, 1, 1, 1)
        tooltip:AddLine(L.FILTER_DESCRIPTION, 1, 0.82, 0, 1)
        tooltip:Show()
        self.tooltip = tooltip
    end)
    filter:SetScript("OnLeave", function(self)
        self.tooltip:Hide()
    end)
    filter:SetScript("OnClick", function(self)
        self.tooltip:Hide()
        PlaySound("igMainMenuOptionCheckBoxOn")
        if not menu then
            menu = CreateFrame("Frame", "DCWorldQuestsFilterMenu", WorldMapFrame, "UIDropDownMenuTemplate")
            UIDropDownMenu_Initialize(menu, FillMenu, "MENU")
        end
        ToggleDropDownMenu(1, nil, menu, self, -100, 0)
    end)
    filter:Hide()
end

-- What lies on the map's edge has to lie above everything that stands on the map.
function WQ.RaiseAboveMap(frame)
    frame:SetFrameStrata(WorldMapFrame:GetFrameStrata())
    frame:SetFrameLevel(math.min(WorldMapButton:GetFrameLevel() + LEVEL_ABOVE_MAP + 4, MAX_LEVEL + 2))
end

-- ----------------------------------------------------------------------------
-- The map itself
-- ----------------------------------------------------------------------------

local function OnMapChanged()
    if not WQ.IsMapOpen() then
        return
    end
    overlay:SetFrameStrata(WorldMapButton:GetFrameStrata())
    overlay:SetFrameLevel(math.min(WorldMapButton:GetFrameLevel() + LEVEL_ABOVE_MAP, MAX_LEVEL - 1))
    WQ.RaiseAboveMap(filter)

    local map = WQ.GetShownMap()
    if WQ.HasQuests(map) then
        WQ:OnMapShown()
    end
    WQ:CheckAssault()
    WQ:RefreshPins()
    WQ:RefreshBoard()
    WQ:RefreshAssault()
end
WQ.OnMapChanged = OnMapChanged

local function CreateOverlay()
    if overlay or not WorldMapButton then
        return
    end
    overlay = CreateFrame("Frame", "DCWorldQuestsMapOverlay", WorldMapButton)
    overlay:SetAllPoints(WorldMapButton)
    overlay:EnableMouse(false)
    CreateFilter()

    -- Both run only while the map is open: the frame is a child of the map.
    overlay:SetScript("OnShow", OnMapChanged)
    overlay:SetScript("OnSizeChanged", function()
        WQ:RefreshPins()
    end)
    local elapsedTotal = 0
    overlay:SetScript("OnUpdate", function(self, elapsed)
        elapsedTotal = elapsedTotal + elapsed
        if elapsedTotal >= REFRESH_SECONDS or self.scale and math.abs(self.scale - PinScale()) > 0.001 then
            elapsedTotal = 0
            WQ:CheckAssault()
            WQ:RefreshPins()
            WQ:RefreshAssault()
        end
    end)
    if WQ.IsMapOpen() then
        OnMapChanged()
    end
end

WQ:Listen("READY", CreateOverlay)
WQ:OnEvent("WORLD_MAP_UPDATE", OnMapChanged)

local function Refresh()
    WQ:RefreshPins()
    for _, pin in ipairs(pins) do
        WQ.RefreshTooltip(pin)
    end
end
WQ:Listen("QUESTS", Refresh)
WQ:Listen("PROGRESS", Refresh)
WQ:Listen("TRACKED", Refresh)
WQ:Listen("OPTIONS", Refresh)
