-- =====================================================================
--  DarkChaos_Insides.lua
--  The insides of caves and barrows on the client's map of their zone
--  (key M): each lies at its real place, under all marks of the map. With
--  DC-QOS the mouse wheel zooms into these maps.
--
--  DarkChaos_InsideMaps.lua (generated) says which picture lies where. Every
--  picture exists in two sizes, because the client does not make interface
--  pictures smaller cleanly: "_s" has a quarter of the width and height.
-- =====================================================================

DCJournal = DCJournal or {}
DCJournal.insideMaps = DCJournal.insideMaps or {}

local I_NAME, I_LEFT, I_TOP, I_RIGHT, I_BOTTOM, I_WIDE = 1, 2, 3, 4, 5, 6
local PICTURES = "Interface\\AddOns\\DC-Journal\\Textures\\Insides\\"
local SMALL_PART, ENOUGH = 4, 1.25      -- the small picture does until it is stretched by more than this

local canvas, switch

function DCJournal.InsidesShown()
    return not (DCJournalDB and DCJournalDB.hideInsides)
end

function DCJournal.ShowInsides(shown)
    DCJournalDB = DCJournalDB or {}
    DCJournalDB.hideInsides = not shown or nil
end

-- Pixels of the screen for one unit of a frame.
local function PixelsPerUnit(frame)
    local high = tonumber((GetCVar("gxResolution") or ""):match("x(%d+)")) or 1080
    return frame:GetEffectiveScale() * high / 768
end

local function Draw(insides)
    local width, height = canvas:GetWidth(), canvas:GetHeight()
    local pixels = width * PixelsPerUnit(canvas)
    for index, inside in ipairs(insides) do
        local texture = canvas.pictures[index]
        if not texture then
            texture = canvas:CreateTexture(nil, "OVERLAY")          -- the explored parts of the map are ARTWORK
            canvas.pictures[index] = texture
        end
        local wide, high = inside[I_RIGHT] - inside[I_LEFT], inside[I_BOTTOM] - inside[I_TOP]
        local small = wide * pixels <= inside[I_WIDE] / SMALL_PART * ENOUGH
        -- an inside that leads to the next zone ends at the edge of the map
        local left, right = math.max(inside[I_LEFT], 0), math.min(inside[I_RIGHT], 1)
        local top, bottom = math.max(inside[I_TOP], 0), math.min(inside[I_BOTTOM], 1)
        texture:SetTexture(PICTURES .. inside[I_NAME] .. (small and "_s" or ""))
        texture:SetTexCoord((left - inside[I_LEFT]) / wide, (right - inside[I_LEFT]) / wide,
            (top - inside[I_TOP]) / high, (bottom - inside[I_TOP]) / high)
        texture:ClearAllPoints()
        texture:SetPoint("TOPLEFT", canvas, "TOPLEFT", left * width, -top * height)
        texture:SetWidth((right - left) * width)
        texture:SetHeight((bottom - top) * height)
        texture:Show()
    end
    for index = #insides + 1, #canvas.pictures do canvas.pictures[index]:Hide() end
end

local Refresh

local function Build()
    canvas = CreateFrame("Frame", "EncounterJournalWorldMapInsides", WorldMapDetailFrame)
    canvas:SetAllPoints(WorldMapDetailFrame)
    canvas.pictures = {}
    canvas:SetScript("OnSizeChanged", function() Refresh() end)

    -- not on the canvas: that one moves when the map is zoomed
    switch = CreateFrame("CheckButton", "EncounterJournalWorldMapInsidesSwitch", WorldMapFrame, "UICheckButtonTemplate")
    switch:SetWidth(26)
    switch:SetHeight(26)
    _G[switch:GetName() .. "Text"]:SetText(DCEJ_MAP_INSIDES)
    switch:SetScript("OnClick", function(self)
        DCJournal.ShowInsides(self:GetChecked() and true or false)
        Refresh()
    end)
    switch:SetScript("OnEnter", function(self)
        WorldMapTooltip:SetOwner(self, "ANCHOR_RIGHT")
        WorldMapTooltip:SetText(DCEJ_MAP_INSIDES, 1, 1, 1)
        WorldMapTooltip:AddLine(DCEJ_MAP_INSIDES_HINT, nil, nil, nil, 1)
        WorldMapTooltip:Show()
    end)
    switch:SetScript("OnLeave", function() WorldMapTooltip:Hide() end)
end

-- Draws again only when something has changed: the map, its size, the switch.
function Refresh()
    local area = GetCurrentMapAreaID()
    local insides = GetCurrentMapDungeonLevel() == 0 and DCJournal.insideMaps[area]
    if not insides then
        if canvas then
            canvas:Hide()
            switch:Hide()
            canvas.key = nil
        end
        return
    end
    if not canvas then Build() end

    local view = DCQOSWorldMapZoomFrame
    view = view and view:IsShown() and view or WorldMapDetailFrame
    if switch.view ~= view then
        switch.view = view
        switch:ClearAllPoints()
        switch:SetPoint("BOTTOMLEFT", view, "BOTTOMLEFT", 8, 6)
    end
    switch:SetFrameLevel(WorldMapButton:GetFrameLevel() + 4)
    switch:SetChecked(DCJournal.InsidesShown())
    switch:Show()

    if not DCJournal.InsidesShown() then
        canvas:Hide()
        canvas.key = nil
        return
    end
    canvas:Show()
    canvas:SetFrameLevel(WorldMapDetailFrame:GetFrameLevel())       -- under the quest areas and all marks
    local key = string.format("%d %.1f %.1f %.3f", area, canvas:GetWidth(), canvas:GetHeight(), PixelsPerUnit(canvas))
    if key ~= canvas.key then
        canvas.key = key
        Draw(insides)
    end
end

local watch = CreateFrame("Frame", nil, WorldMapFrame)
watch:RegisterEvent("WORLD_MAP_UPDATE")
watch:RegisterEvent("PLAYER_LOGIN")
watch:SetScript("OnEvent", function(_, event)
    if event == "PLAYER_LOGIN" then
        -- DC-QOS loads after this addon
        for area in pairs(DCJournal.insideMaps) do
            if DCQOS and DCQOS.AllowWorldMapZoom then DCQOS:AllowWorldMapZoom(area) end
        end
    elseif WorldMapFrame:IsShown() then
        Refresh()
    end
end)
watch:SetScript("OnShow", function() Refresh() end)
watch:SetScript("OnUpdate", function(self, elapsed)
    self.wait = (self.wait or 0) - elapsed
    if self.wait <= 0 then
        self.wait = 0.5
        Refresh()
    end
end)
