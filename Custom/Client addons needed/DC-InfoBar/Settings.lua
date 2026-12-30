--[[
    DC-InfoBar Settings
    Saved variables and default configuration
]]

local addonName = "DC-InfoBar"
local DCInfoBar = DCInfoBar or {}
_G.DCInfoBar = DCInfoBar

-- Default saved variables
local DEFAULTS = {
    -- Bar settings
    bar = {
        position = "top",           -- top, bottom
        height = 22,
        backgroundColor = { 0.05, 0.05, 0.05, 0.9 },
        borderColor = { 0.1, 0.8, 0.2, 0.8 },  -- Fel Green
        showBackground = true,
        strata = "HIGH",
    },
    
    -- Global settings
    global = {
        enabled = true,
        hideInCombat = false,
        hideInInstance = false,
        showLabels = true,          -- master switch over per-plugin showLabel
        showIcons = true,           -- master switch over per-plugin showIcon
    },
    
    -- Plugin enable/disable and per-plugin settings
    plugins = {
        -- Server plugins
        ["DCInfoBar_Season"] = {
            enabled = true,
            side = "left",
            priority = 10,
            showLabel = true,
            showIcon = true,
            showTokens = true,
        },
        ["DCInfoBar_Prestige"] = {
            enabled = true,
            side = "left",
            priority = 15,
            showLabel = false,
            showIcon = true,
            blinkWhenReady = true,
        },
        ["DCInfoBar_Keystone"] = {
            enabled = true,
            side = "left",
            priority = 20,
            showLabel = false,
            showIcon = true,
            showDepleted = true,
        },
        ["DCInfoBar_Affixes"] = {
            enabled = true,
            side = "left",
            priority = 30,
            showLabel = false,
            showIcon = true,
            textMode = false,    -- Show as "Fort/Burst/Storm"
        },
        ["DCInfoBar_WorldBoss"] = {
            enabled = true,
            side = "left",
            priority = 40,
            showLabel = false,
            showIcon = true,
            showOnlyActive = false,
        },
        ["DCInfoBar_Events"] = {
            enabled = true,
            side = "right",
            priority = 890,
            showLabel = false,
            hideWhenNone = true,
            showZone = true,
            showTimer = true,
            flashCritical = true,
            maxTooltipEntries = 4,
        },
        ["DCInfoBar_Layer"] = {
            enabled = true,
            side = "left",
            priority = 50,
            showLabel = true,
            showIcon = true,
            alwaysShow = false,  -- also while only one layer is open
        },
        ["DCInfoBar_Location"] = {
            enabled = true,
            side = "left",
            priority = 60,
            showLabel = false,
            showIcon = true,
            showCoordinates = false,
            showSubzone = true,
        },
        ["DCInfoBar_XPRep"] = {
            enabled = true,
            side = "left",
            priority = 320,
            showLabel = true,
            showIcon = true,
            hideAtMaxLevel = true,
        },
        
        -- Character plugins (right side)
        ["DCInfoBar_Gold"] = {
            enabled = true,
            side = "right",
            priority = 900,
            showLabel = false,
            showIcon = true,
            showSilverCopper = false,
            showSessionChange = true,
        },
        ["DCInfoBar_Durability"] = {
            enabled = true,
            side = "right",
            priority = 910,
            showLabel = false,
            showIcon = true,
            showRepairCost = false,
            flashOnLow = true,
            lowThreshold = 25,
        },
        ["DCInfoBar_Bags"] = {
            enabled = true,
            side = "right",
            priority = 920,
            showLabel = false,
            showIcon = true,
            showAsPercent = false,
            warnWhenFull = true,
        },
        ["DCInfoBar_Performance"] = {
            enabled = true,
            side = "right",
            priority = 930,
            showLabel = false,
            showFPS = true,
            showLatency = true,
            showMemory = false,
            showServerInfo = true,
        },
        ["DCInfoBar_Launchers"] = {
            enabled = true,
            side = "right",
            priority = 940,
            showLabel = false,
            showIcon = true,
            iconSize = 16,
            iconPadding = 2,
        },
        ["DCInfoBar_Clock"] = {
            enabled = true,
            side = "right",
            priority = 999,
            showLabel = false,
            use24Hour = true,
            showSeconds = false,
            showDate = false,
            useServerTime = false,
        },
    },
    
    -- Communication / Debug settings
    communication = {
        showDebugMessages = false,
        testMode = false,
    },

    -- Debug
    debug = false,
}

-- Initialize saved variables
function DCInfoBar:InitializeDB()
    if not DCInfoBarDB then
        DCInfoBarDB = {}
    end
    
    -- Deep copy defaults for missing values
    self.db = self:MergeDefaults(DCInfoBarDB, DEFAULTS)
    
    -- Store reference back
    DCInfoBarDB = self.db
end

-- Deep merge defaults into saved vars
function DCInfoBar:MergeDefaults(saved, defaults)
    if type(defaults) ~= "table" then
        return saved ~= nil and saved or defaults
    end
    
    if type(saved) ~= "table" then
        saved = {}
    end
    
    for k, v in pairs(defaults) do
        if saved[k] == nil then
            if type(v) == "table" then
                saved[k] = self:DeepCopy(v)
            else
                saved[k] = v
            end
        elseif type(v) == "table" and type(saved[k]) == "table" then
            saved[k] = self:MergeDefaults(saved[k], v)
        end
    end
    
    return saved
end

-- Deep copy table
function DCInfoBar:DeepCopy(orig)
    local copy
    if type(orig) == "table" then
        copy = {}
        for k, v in pairs(orig) do
            copy[self:DeepCopy(k)] = self:DeepCopy(v)
        end
    else
        copy = orig
    end
    return copy
end

-- Get plugin setting
function DCInfoBar:GetPluginSetting(pluginId, key)
    if not self.db or not self.db.plugins then return nil end
    
    local pluginSettings = self.db.plugins[pluginId]
    if not pluginSettings then return nil end
    
    return pluginSettings[key]
end

-- Set plugin setting
function DCInfoBar:SetPluginSetting(pluginId, key, value)
    if not self.db or not self.db.plugins then return end
    
    if not self.db.plugins[pluginId] then
        self.db.plugins[pluginId] = {}
    end
    
    self.db.plugins[pluginId][key] = value
    
    -- Notify plugin of setting change
    if self.plugins and self.plugins[pluginId] and self.plugins[pluginId].OnSettingChanged then
        self.plugins[pluginId]:OnSettingChanged(key, value)
    end
end

-- Is plugin enabled?
function DCInfoBar:IsPluginEnabled(pluginId)
    return self:GetPluginSetting(pluginId, "enabled") ~= false
end

-- Get bar setting
function DCInfoBar:GetBarSetting(key)
    if not self.db or not self.db.bar then return nil end
    return self.db.bar[key]
end

-- Set bar setting
function DCInfoBar:SetBarSetting(key, value)
    if not self.db or not self.db.bar then return end
    self.db.bar[key] = value
    
    -- Refresh bar if needed
    if self.bar and self.bar.RefreshSettings then
        self.bar:RefreshSettings()
    end
end

-- Reset to defaults
function DCInfoBar:ResetToDefaults()
    DCInfoBarDB = self:DeepCopy(DEFAULTS)
    self.db = DCInfoBarDB

    -- Refresh everything
    self:RefreshAllPlugins()
    if self.bar then
        self.bar:RefreshSettings()
    end
    
    self:Print("Settings reset to defaults.")
end

-- Get defaults (for options panel)
function DCInfoBar:GetDefaults()
    return DEFAULTS
end
