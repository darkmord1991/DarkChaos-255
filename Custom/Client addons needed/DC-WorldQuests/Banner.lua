--[[
    DC-WorldQuests Banner.lua
    =========================

    The banner on entering a field (retail: ObjectiveTrackerTopBannerFrame, BonusObjectiveTracker.lua).

    Retail moves it with animation groups that start at a given alpha or scale; the stock client's have no start
    value, so the same times are run by one OnUpdate. It runs only while the banner is up. A second banner waits
    (TopBannerManager).
]]

local _, WQ = ...
local L = WQ.L

local HOLD = 1.6                        -- how long it stands still between its two movements
local POP = 1.6                         -- the end of retail's PopAnim
local SLIDE = 0.35
local SLIDE_SCALE = 0.55
local TOP_OFFSET = -170

local banner
local queue = {}

-- 0 before start, 1 after start + duration
local function Part(now, start, duration)
    if now <= start then
        return 0
    elseif now >= start + duration then
        return 1
    end
    return (now - start) / duration
end

local function Smooth(value)
    return value * value * (3 - 2 * value)
end

local function SetStretch(texture, part, width)
    texture:SetWidth(math.max(width * part, 1))
end

local function Animate(self, now)
    -- The ornament flashes up and swells.
    self.filigreeGlow:SetAlpha(Part(now, 0, 0.1) * (1 - Part(now, 0.5, 0.2)))
    local swell = now < 0.2 and 0.9 + 0.3 * Part(now, 0, 0.2) or 1.2 - 0.3 * Part(now, 0.2, 0.2)
    self.filigreeGlow:SetWidth(49 * swell)
    self.filigreeGlow:SetHeight(19 * swell)
    self.filigree:SetAlpha(Part(now, 0, 0.2))

    -- The bar and its lines open from the middle.
    local open = Smooth(Part(now, 0.15, 0.35))
    self.bar:SetAlpha(Part(now, 0.15, 0.2))
    SetStretch(self.bar, open, 330)
    for _, glow in ipairs(self.glows) do
        glow:SetAlpha(Part(now, 0.15, 0.1) * (1 - Part(now, 0.65, 0.3)))
        SetStretch(glow, open, 350)
    end
    for _, line in ipairs(self.lines) do
        line:SetAlpha(Part(now, 0.5, 0.1))
    end

    -- A spark runs along the upper line.
    self.spark:SetAlpha(Part(now, 0.4, 0.2) * (1 - Part(now, 0.75, 0.35)))
    self.spark:SetPoint("CENTER", self.bar, "CENTER", -160 + 300 * Smooth(Part(now, 0.3, 0.8)), 37)

    local text = Part(now, 0.17, 0.33)
    self.title:SetAlpha(text)
    self.subtitle:SetAlpha(text)
end

local ShowNext

local function OnUpdate(self, elapsed)
    self.now = self.now + elapsed
    if self.now <= POP + HOLD then
        Animate(self, self.now)
        return
    end

    local part = Part(self.now, POP + HOLD, SLIDE)
    if part >= 1 then
        self:Hide()
        ShowNext()
        return
    end

    -- Small and pale towards the block in the tracker.
    local scale = 1 + (SLIDE_SCALE - 1) * part
    local x, y = self.fromX + (self.toX - self.fromX) * part, self.fromY + (self.toY - self.fromY) * part
    self:SetScale(scale)
    self:SetAlpha(1 - part)
    self:ClearAllPoints()
    self:SetPoint("CENTER", UIParent, "BOTTOMLEFT", x / scale, y / scale)
end

local function CreateBanner()
    banner = CreateFrame("Frame", "DCWorldQuestsBanner", UIParent)
    banner:SetFrameStrata("HIGH")
    banner:SetWidth(128)
    banner:SetHeight(128)
    banner:Hide()

    banner.bar = WQ.NewTexture(banner, "BACKGROUND", "banner-black", 330, 75)
    banner.bar:SetPoint("CENTER")
    banner.lines, banner.glows = {}, {}
    for index, y in ipairs({ 37, -37 }) do
        local line = WQ.NewTexture(banner, "BORDER", "banner-line")
        line:SetPoint("CENTER", banner.bar, "CENTER", 0, y)
        banner.lines[index] = line
        local glow = WQ.NewTexture(banner, "ARTWORK", "banner-line-glow")
        glow:SetPoint("CENTER", banner.bar, "CENTER", 0, y)
        glow:SetBlendMode("ADD")
        banner.glows[index] = glow
    end
    banner.filigree = WQ.NewTexture(banner, "ARTWORK", "banner-filigree")
    banner.filigree:SetPoint("CENTER", banner.bar, "CENTER", 0, -40)
    banner.filigreeGlow = WQ.NewTexture(banner, "OVERLAY", "banner-filigree-glow")
    banner.filigreeGlow:SetPoint("CENTER", banner.bar, "CENTER", 0, -40)
    banner.filigreeGlow:SetBlendMode("ADD")
    banner.spark = WQ.NewTexture(banner, "OVERLAY", "banner-spark")
    banner.spark:SetBlendMode("ADD")

    -- QuestFont_Super_Huge and GameFontHighlightLarge
    banner.title = banner:CreateFontString(nil, "OVERLAY", "GameFontNormalLarge")
    banner.title:SetFont("Fonts\\MORPHEUS.TTF", 24)
    banner.title:SetTextColor(1, 0.82, 0)
    banner.title:SetPoint("CENTER", banner.bar, "CENTER", 0, 13)
    banner.subtitle = banner:CreateFontString(nil, "OVERLAY", "GameFontHighlightLarge")
    banner.subtitle:SetPoint("TOP", banner.title, "BOTTOM", 0, -7)

    banner:SetScript("OnUpdate", OnUpdate)
end

function ShowNext()
    local quest = table.remove(queue, 1)
    if not quest then
        return
    end

    -- The zone's name stands in the same place.
    for _, name in ipairs({ "ZoneTextFrame", "SubZoneTextFrame" }) do
        if _G[name] and _G[name]:IsShown() then
            _G[name]:Hide()
        end
    end

    banner.title:SetText(quest.t)
    banner.subtitle:SetText(L.BANNER)
    -- A title wider than the bar gets smaller letters.
    banner.title:SetFont("Fonts\\MORPHEUS.TTF", 24)
    local width = banner.title:GetStringWidth()
    if width > 300 then
        banner.title:SetFont("Fonts\\MORPHEUS.TTF", math.max(math.floor(24 * 300 / width), 14))
    end

    banner:SetScale(1)
    banner:SetAlpha(1)
    banner:ClearAllPoints()
    banner:SetPoint("TOP", UIParent, "TOP", 0, TOP_OFFSET)
    banner.now = 0
    Animate(banner, 0)
    banner:Show()

    banner.fromX, banner.fromY = banner:GetCenter()
    local tracker = WQ.GetTracker()
    if tracker and tracker:IsVisible() and tracker:GetCenter() then
        banner.toX, banner.toY = tracker:GetCenter(), tracker:GetTop()
    else
        banner.toX, banner.toY = banner.fromX, banner.fromY + 60
    end
    WQ.PlayFile("Start")
end

function WQ:ShowBanner(quest)
    if not banner then
        CreateBanner()
    end
    for _, waiting in ipairs(queue) do
        if waiting == quest then
            return
        end
    end
    queue[#queue + 1] = quest
    if not banner:IsShown() then
        ShowNext()
    end
end

WQ:Listen("ENTER", function(quest)
    WQ:ShowBanner(quest)
end)
