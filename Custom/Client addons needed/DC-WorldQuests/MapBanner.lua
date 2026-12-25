--[[
    DC-WorldQuests MapBanner.lua
    ============================

    The zone under attack by the Legion at the top of the map (retail: BannerDataProvider on AreaLabelFrameTemplate):
    on the continent and on the zone's own map while the assault runs.

    The client writes the name of the zone or the place under the mouse on the same spot. As on retail that name goes
    first, and the banner comes back when the mouse leaves the map.
]]

local _, WQ = ...
local L = WQ.L

local SCALE = 0.695                     -- AreaLabelFrameTemplate
local NAME_COLOR = { 0.78, 1, 0 }       -- INVASION_FONT_COLOR
local TEXT_COLOR = { 1, 0.973, 0.035 }  -- INVASION_DESCRIPTION_FONT_COLOR
local TEXT_TOP, TEXT_BOTTOM = 40, 146   -- the three lines, from the banner's upper edge
local PIN_RADIUS = 14
-- Where the banner may stand, as parts of the map's width from the middle. Retail knows the middle only; there the names of
-- Highmountain and Azsuna's north lie under it, and with them our pins
local PLACES = { 0, 0.18, -0.18, 0.27, -0.27 }

local banner

local function NewText(size, y, color)
    local text = banner:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    text:SetFont("Fonts\\FRIZQT__.TTF", size, "OUTLINE, THICKOUTLINE")
    text:SetTextColor(color[1], color[2], color[3])
    text:SetPoint("CENTER", banner, "TOP", 0, y)
    return text
end

-- Something of the client's stands there.
local function IsPlaceTaken()
    local label = WorldMapFrameAreaLabel
    local text = label and label:IsVisible() and label:GetText()
    return text ~= nil and text ~= false and text ~= ""
end

-- The first place where no pin stands on the text, or the one with the fewest.
local function FindPlace(overlay, scale)
    local pins = WQ.GetPins()
    local width = overlay:GetWidth()
    local half = math.max(banner.name:GetStringWidth(), banner.text:GetStringWidth(), banner.time:GetStringWidth()) / 2 * scale
        + PIN_RADIUS
    local top, bottom = TEXT_TOP * scale - PIN_RADIUS, TEXT_BOTTOM * scale + PIN_RADIUS
    local best, fewest
    for _, place in ipairs(PLACES) do
        local middle, count = width * (0.5 + place), 0
        for _, pin in ipairs(pins) do
            if pin:IsShown() then
                local _, _, _, x, y = pin:GetPoint(1)
                x, y = (x or 0) * pin:GetScale(), -(y or 0) * pin:GetScale()
                if math.abs(x - middle) < half and y > top and y < bottom then
                    count = count + 1
                end
            end
        end
        if not fewest or count < fewest then
            best, fewest = place, count
        end
        if count == 0 then
            break
        end
    end
    return best * width
end

local function CreateBanner(overlay)
    banner = CreateFrame("Frame", "DCWorldQuestsMapBanner", overlay)
    banner:EnableMouse(false)
    banner:Hide()
    local art = WQ.NewTexture(banner, "BACKGROUND", "assault-title")
    art:SetPoint("TOP")
    banner:SetWidth(art:GetWidth())
    banner:SetHeight(art:GetHeight())
    banner.name = NewText(32, -61, NAME_COLOR)
    banner.text = NewText(22, -90, TEXT_COLOR)
    banner.time = NewText(18, -132, { 1, 1, 1 })
    banner.text:SetText(L.ASSAULT)
    banner:SetScript("OnUpdate", function(self)
        self:SetAlpha(IsPlaceTaken() and 0 or 1)
    end)
end

function WQ:RefreshMapBanner()
    local _, overlay = self.GetPins()
    if not overlay or not self.IsMapOpen() then
        return
    end

    local map, lowerFloor = self.GetMapToDraw()
    local assault = self.assault
    local shown = map and not lowerFloor and self.db.showPins and not self.disabled
        and self.GetAssaultPhase() == "running" and map.map == self.Continent.map
        and (map.continent or map.area == assault.zone)
    if not shown then
        if banner then
            banner:Hide()
        end
        return
    end
    if not banner then
        CreateBanner(overlay)
    end

    local scale = SCALE * self.PinScale()
    banner:SetFrameLevel(overlay:GetFrameLevel())       -- below the pins
    banner:SetScale(scale)
    banner:ClearAllPoints()
    banner.name:SetText(self.AreaName(assault.zone) or self.Continent.name)
    banner.time:SetText(L.TIME_LEFT:format(self.FormatTime(assault.ends - GetTime())))
    banner:SetPoint("TOP", overlay, "TOP", FindPlace(overlay, scale) / scale, 0)
    banner:SetAlpha(IsPlaceTaken() and 0 or 1)
    banner:Show()
end

-- Everything on the map that belongs to the assault, except its pins.
function WQ:RefreshAssault()
    self:RefreshMapBanner()
    self:RefreshAssaultBoard()
end

local function Refresh()
    WQ:RefreshAssault()
end
WQ:Listen("ASSAULT", Refresh)
WQ:Listen("OPTIONS", Refresh)
