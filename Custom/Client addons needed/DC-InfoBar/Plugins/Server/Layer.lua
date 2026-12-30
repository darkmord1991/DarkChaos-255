--[[
    DC-InfoBar Layer Plugin
    Shows on which layer of the continent the player is, and a change that is coming.

    Data Source: DC-AddonProtocol/DCLayers.lua (server module LAYR), which DC-QOS uses for its notice as well.
    Hidden on maps without layers and, unless the player wants it, while only one layer is open.
]]

local addonName = "DC-InfoBar"
local DCInfoBar = DCInfoBar or {}

local LayerPlugin = {
    id = "DCInfoBar_Layer",
    name = "Layer",
    category = "server",
    type = "combo",
    side = "left",
    priority = 50,
    icon = "Interface\\Icons\\Spell_Arcane_PortalDalaran",
    updateInterval = 1.0,
}

local function GetFeed()
    local protocol = DCInfoBar:GetProtocol()
    return protocol and protocol.Layers
end

-- The state of the player's layer, or nil when there is nothing to show
local function GetShownState()
    local feed = GetFeed()
    local state = feed and feed.state
    if not state or state.max <= 1 then
        return nil
    end
    if state.open <= 1 and state.layer == 1 and not state.change
        and not DCInfoBar:GetPluginSetting(LayerPlugin.id, "alwaysShow") then
        return nil
    end
    return state
end

function LayerPlugin:OnActivate()
    local feed = GetFeed()
    if feed and not self._isListening then
        self._isListening = true
        feed:RegisterListener(function(state)
            DCInfoBar.serverData.layer = state
            LayerPlugin._elapsed = 999
        end)
    end
end

function LayerPlugin:OnUpdate(elapsed)
    local state = GetShownState()
    if not state then
        if self.button and self.button:IsShown() then
            self.button:Hide()
        end
        return "", ""
    end

    if self.button and not self.button:IsShown() then
        self.button:Show()
    end

    local text = state.isClosing and state.layer .. " (closing)" or state.layer .. "/" .. state.open
    local change = state.change
    if change then
        local left = GetFeed():GetTimeLeft()
        text = text .. " > " .. change.to .. (left > 0 and " in " .. GetFeed():FormatTime(left) or "")
    end
    return "Layer", text, change and "ffd100" or nil
end

function LayerPlugin:OnTooltip(tooltip)
    self.leftClickHint = nil
    local state = GetShownState()
    if not state then
        return
    end

    local feed = GetFeed()
    tooltip:AddDoubleLine("Map:", state.mapName, 0.7, 0.7, 0.7, 1, 1, 1)
    tooltip:AddDoubleLine("Your layer:", state.layer .. (state.isClosing and " (closing)" or ""), 0.7, 0.7, 0.7, 1, 1, 1)
    tooltip:AddDoubleLine("Open layers:", state.open, 0.7, 0.7, 0.7, 1, 1, 1)
    DCInfoBar:AddTooltipSeparator(tooltip)
    tooltip:AddLine(feed.EXPLANATION, 0.7, 0.7, 0.7, true)

    if state.change then
        tooltip:AddLine(" ")
        tooltip:AddLine(feed:GetChangeText() .. ".", 1, 0.82, 0, true)
        tooltip:AddLine(feed:GetReasonText(), 1, 1, 1, true)

        local can, why = feed:CanGoNow()
        if can then
            self.leftClickHint = "Go to layer " .. state.change.to .. " now"
        else
            tooltip:AddLine(why, 1, 0.1, 0.1, true)
        end
    end
end

function LayerPlugin:OnClick(button)
    local state = GetShownState()
    if button == "LeftButton" and state and state.change then
        local can, why = GetFeed():GoNow()
        if not can then
            DCInfoBar:Print(why)
        end
    end
end

function LayerPlugin:OnCreateOptions(parent, yOffset)
    DCInfoBar:CreateCheckbox(parent, "Show also while only one layer is open", 20, yOffset, function(checked)
        DCInfoBar:SetPluginSetting(self.id, "alwaysShow", checked)
        self._elapsed = 999
    end, DCInfoBar:GetPluginSetting(self.id, "alwaysShow"))

    return yOffset - 30
end

DCInfoBar:RegisterPlugin(LayerPlugin)
