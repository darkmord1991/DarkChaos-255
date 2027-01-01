-- ============================================================
-- DC-QoS: Quality of Service Addon for DarkChaos-255
-- ============================================================
-- Comprehensive Quality of Life improvements adapted from
-- popular addons like Leatrix Plus, optimized for WoW 3.3.5a
-- ============================================================

-- Create the main addon namespace
DCQOS = DCQOS or {}
local addon = DCQOS

-- ============================================================
-- Addon Metadata
-- ============================================================
addon.name = "DC-QOS"
addon.version = "1.2.2-rankfix"
addon.version = "1.3.1-blizzardmounts"
addon.author = "DarkChaos Team"
addon.description = "Quality of Life improvements for DarkChaos-255"

-- Ping keybinding labels are declared in Core so they're available before Bindings.xml is loaded.
BINDING_HEADER_DCQOS_PING = "DC-QoS Ping"
BINDING_NAME_DCQOS_PING_TEST = "Ping: Test"
BINDING_NAME_DCQOS_PING_CLEAR = "Ping: Clear Active Pings"
BINDING_NAME_DCQOS_PING_WARNING = "Ping: Warning"
BINDING_NAME_DCQOS_PING_ATTACK = "Ping: Attack"
BINDING_NAME_DCQOS_PING_ASSIST = "Ping: Assist"
BINDING_NAME_DCQOS_PING_ONMYWAY = "Ping: On My Way"
BINDING_NAME_DCQOS_PING_DANGER = "Ping: Danger"
BINDING_NAME_DCQOS_PING_INFO = "Ping: Info"
BINDING_NAME_DCQOS_PING_MENU = "Ping: Radial Menu"

-- ============================================================
-- Shared Class Colors (3.3.5a)
-- ============================================================
addon.CLASS_COLORS = RAID_CLASS_COLORS or {
    ["WARRIOR"]     = { r = 0.78, g = 0.61, b = 0.43 },
    ["PALADIN"]     = { r = 0.96, g = 0.55, b = 0.73 },
    ["HUNTER"]      = { r = 0.67, g = 0.83, b = 0.45 },
    ["ROGUE"]       = { r = 1.00, g = 0.96, b = 0.41 },
    ["PRIEST"]      = { r = 1.00, g = 1.00, b = 1.00 },
    ["DEATHKNIGHT"] = { r = 0.77, g = 0.12, b = 0.23 },
    ["SHAMAN"]      = { r = 0.00, g = 0.44, b = 0.87 },
    ["MAGE"]        = { r = 0.41, g = 0.80, b = 0.94 },
    ["WARLOCK"]     = { r = 0.58, g = 0.51, b = 0.79 },
    ["DRUID"]       = { r = 1.00, g = 0.49, b = 0.04 },
}

-- ============================================================
-- Module System
-- ============================================================
addon.modules = {}          -- Registered modules
addon.moduleOrder = {}      -- Module registration order for tabs
addon.initialized = false   -- Initialization flag
addon.events = {}           -- Event callbacks

-- ============================================================
-- Reload UI Prompt
-- ============================================================

addon._reloadUIPending = false
addon._reloadUIPrefixes = addon._reloadUIPrefixes or {}

function addon:RegisterReloadUIPrefix(prefix)
    if not prefix or prefix == "" then return end
    table.insert(self._reloadUIPrefixes, prefix)
end

local function EnsureReloadPopup()
    if StaticPopupDialogs and not StaticPopupDialogs["DCQOS_RELOAD_UI"] then
        StaticPopupDialogs["DCQOS_RELOAD_UI"] = {
            text = "DC-QoS: Some changes require a UI reload to take effect.",
            button1 = RELOADUI or "Reload UI",
            button2 = LATER or "Later",
            OnAccept = function()
                ReloadUI()
            end,
            OnCancel = function()
                -- Allow future prompts in case the user keeps changing settings.
                if DCQOS then
                    DCQOS._reloadUIPending = false
                end
            end,
            timeout = 0,
            whileDead = 1,
            hideOnEscape = 1,
            preferredIndex = 3,
        }
    end
end

function addon:PromptReloadUI()
    if self._reloadUIPending then return end
    self._reloadUIPending = true
    EnsureReloadPopup()
    if StaticPopup_Show then
        local shown = StaticPopup_Show("DCQOS_RELOAD_UI")
        if not shown then
            self._reloadUIPending = false
        end
    else
        self._reloadUIPending = false
    end
end

-- ============================================================
-- Settings Framework
-- ============================================================
addon.defaults = {
    -- Global settings
    minimapButton = true,

    -- Profiles
    profiles = {
        enabled = true,
        defaultProfile = "Default",
    },
    
    -- Tooltip settings
    tooltips = {
        enabled = true,
        showItemId = true,
        showItemLevel = true,
        showUpgradeInfo = true,  -- Show upgrade tier/level on items
        showNpcId = true,
        showNpcKillCount = true,
        showNpcQuests = true,  -- Quests an NPC has or takes back, with level and name
        showSpellId = true,
        showMountInfo = true,
        showSpellFamilyMetadata = false,
        showGuildRank = true,
        showTarget = true,
        hideHealthBar = false,
        hideInCombat = false,
        showWithShift = true,
        scale = 1.0,
        anchor = 1,  -- 1=Default, 2=Overlay, 3=Cursor, 4=CursorRight
        cursorOffsetX = 0,
        cursorOffsetY = 0,
    },
    
    -- Automation settings
    automation = {
        enabled = true,
        autoRepair = true,
        autoRepairGuild = false,
        autoSellJunk = true,
        autoDismount = false,
        autoAcceptSummon = false,
        autoAcceptResurrect = false,
        autoDeclineDuels = false,
        autoDeclineGuildInvites = false,
        autoAcceptPartyInvites = false,
        autoAcceptQuests = false,
        autoTurnInQuests = false,
    },
    
    -- Cooldown settings
    cooldowns = {
        enabled = true,
        minDuration = 2, -- Minimum duration to show text
        fontSize = 18,
    },
    
    -- Chat settings
    chat = {
        enabled = true,
        hideChannelNames = false,
        hideTimestamps = false,
        hideSocialButtons = false,
        stickyChannels = true,
        shortenClassNames = false,
    },
    
    -- Interface settings
    interface = {
        enabled = true,
        combatPlates = false,
        autoQuestWatch = true,
        questLevelText = true,
        trackerFinishedObjectives = true,
        hideGryphons = false,
        extendedCameraZoom = true,
        maxZoomFactor = 4,
        buffFrameMove = true,
        buffFrameOffsetX = -210,
        buffFrameOffsetY = -6,
        -- NOTE: buffFrameAnchorVersion is intentionally NOT in the defaults:
        -- MergeDefaults would stamp it into existing SavedVariables before
        -- the one-time migration in Interface.lua ever saw the old value.
        playerFrameOffsetY = 0,
        -- Texts read aloud (ReadAloud.lua)
        readWindows = false,
        readWhispers = false,
        readGroup = false,
    },

    -- Action Bars
    actionBars = {
        enabled = true,
        mode = "blizzard", -- blizzard | custom
        scale = 1.0,
        buttonSize = 32,
        spacing = 4,
        showMainBar = true,
        showBottomLeft = true,
        showBottomRight = true,
        showRightBar1 = true,
        showRightBar2 = true,
        petBar = true,
        petBarSort = true,
        customAnchor = { point = "BOTTOM", relPoint = "BOTTOM", x = 0, y = 40 },
    },

    -- Minimap
    minimap = {
        enabled = true,
        style = "round", -- round | square
        size = 160,
        point = "TOPRIGHT",
        relPoint = "TOPRIGHT",
        x = -2,
        y = -17,
        useBlizzardPosition = true,
        useDcFrame = true,
        fillFrame = true,
        disableRotate = true,
        hideZoom = true,
        hideTracking = true,
        hideClock = false,
        hideCalendar = true,
        hideWorldMapButton = true,
        mouseWheelZoom = true,
        -- Pixels kept clear between buttons on the minimap button ring.
        buttonGap = 4,
    },

    -- Keybinds (hover-to-bind)
    keybinds = {
        enabled = true,
        hoverBind = true,
        onlyWhenBindingMode = true,
    },
    
    -- Communication settings (server sync)
    communication = {
        enabled = true,
        autoSync = true,
        debugMode = false,
        showProtocolMessages = false,

        -- Debug output routing
        routeDcDebugToTab = true,
        captureDcDebugFromOtherAddons = true,
        dcDebugTabName = "DCDebug",
    },
}

addon.settings = {}
addon.db = nil
addon.activeProfile = nil
addon.keybindMode = false
addon._editModePreviousKeybindState = false

local function GetCharacterKey()
    local name = UnitName("player") or "Unknown"
    local realm = GetRealmName() or "Unknown"
    return name .. "-" .. realm
end

function addon:GetCharacterKey()
    return GetCharacterKey()
end

function addon:SetKeybindMode(enabled, silent)
    local newState = enabled and true or false
    if self.keybindMode == newState then
        return newState
    end

    self.keybindMode = newState
    self:FireEvent("KEYBIND_MODE_CHANGED", newState)

    if not silent then
        if self.Notify then
            self:Notify("Keybind mode " .. (newState and "enabled" or "disabled") .. ".", "info", { chatFallback = true, title = "Keybinds" })
        else
            self:Print("Keybind mode: " .. (newState and "ENABLED" or "DISABLED"), true)
        end
    end

    return newState
end

function addon:ToggleKeybindMode(silent)
    return self:SetKeybindMode(not self.keybindMode, silent)
end

local function EnsureProfileTables(db, defaults)
    if type(db.profiles) ~= "table" then
        db.profiles = {}
    end
    if type(db.profileKeys) ~= "table" then
        db.profileKeys = {}
    end
    if not db.globalProfile or db.globalProfile == "" then
        db.globalProfile = (defaults.profiles and defaults.profiles.defaultProfile) or "Default"
    end
    if not db.profiles[db.globalProfile] then
        db.profiles[db.globalProfile] = addon:DeepCopy(defaults)
    end
end

function addon:GetActiveProfileName()
    if not self.db then return nil end
    local charKey = GetCharacterKey()
    return self.db.profileKeys[charKey] or self.db.globalProfile
end

-- One module's saved settings, readable from ADDON_LOADED on, before
-- LoadSettings has run. Nil when nothing is saved yet.
function addon:PeekSavedSettings(settingKey)
    if self.settings and self.initialized then return self.settings[settingKey] end

    local db = DCQoSDB
    local profiles = type(db) == "table" and db.profiles
    if type(profiles) ~= "table" then return nil end

    local profileKeys = type(db.profileKeys) == "table" and db.profileKeys
    local name = profileKeys and profileKeys[GetCharacterKey()] or db.globalProfile
    local profile = name and profiles[name]
    local settings = type(profile) == "table" and profile[settingKey]
    return type(settings) == "table" and settings or nil
end

function addon:SetActiveProfile(name, perCharacter)
    if not self.db or not name or name == "" then return end
    if not self.db.profiles[name] then
        self.db.profiles[name] = self:DeepCopy(self.defaults)
    end
    if perCharacter then
        self.db.profileKeys[GetCharacterKey()] = name
    else
        self.db.globalProfile = name
    end
    self.activeProfile = name
    self.settings = self.db.profiles[name]
    self:MergeDefaults(self.settings, self.defaults)
    self:SaveSettings()
    self:PromptReloadUI()
end

function addon:CreateProfile(name, copyFrom)
    if not self.db or not name or name == "" then return false end
    if self.db.profiles[name] then return false end
    if copyFrom and self.db.profiles[copyFrom] then
        self.db.profiles[name] = self:DeepCopy(self.db.profiles[copyFrom])
    else
        self.db.profiles[name] = self:DeepCopy(self.defaults)
    end
    self:SaveSettings()
    return true
end

function addon:DeleteProfile(name)
    if not self.db or not name or name == "" then return false end
    if name == (self.defaults.profiles and self.defaults.profiles.defaultProfile) then return false end
    if not self.db.profiles[name] then return false end
    self.db.profiles[name] = nil
    if self.db.globalProfile == name then
        self.db.globalProfile = self.defaults.profiles.defaultProfile
    end
    if self.activeProfile == name then
        self:SetActiveProfile(self.db.globalProfile or self.defaults.profiles.defaultProfile, true)
    end
    self:SaveSettings()
    return true
end

local function EscapeProfileValue(value)
    value = tostring(value)
    value = value:gsub("\\", "\\\\")
    value = value:gsub("\n", "\\n")
    value = value:gsub("=", "\\=")
    value = value:gsub(";", "\\;")
    return value
end

local function UnescapeProfileValue(value)
    return (value:gsub("\\(.)", function(char)
        return char == "n" and "\n" or char
    end))
end

-- Splits at ";", except where it is escaped as part of a value.
local function SplitProfileEntries(data)
    local entries, start, index = {}, 1, 1
    while index <= #data do
        local char = data:sub(index, index)
        if char == "\\" then
            index = index + 1
        elseif char == ";" then
            entries[#entries + 1] = data:sub(start, index - 1)
            start = index + 1
        end
        index = index + 1
    end
    entries[#entries + 1] = data:sub(start)
    return entries
end

local function SerializeTable(tbl, prefix, out)
    for k, v in pairs(tbl) do
        local key = prefix ~= "" and (prefix .. "." .. k) or k
        if type(v) == "table" then
            SerializeTable(v, key, out)
        elseif type(v) ~= "function" then
            table.insert(out, key .. "=" .. EscapeProfileValue(v))
        end
    end
end

function addon:ExportProfile(name)
    if not self.db or not self.db.profiles[name] then return nil end
    local out = {}
    SerializeTable(self.db.profiles[name], "", out)
    return table.concat(out, ";")
end

local function ApplyFlatKey(dest, path, value)
    local cur = dest
    local parts = {}
    for part in string.gmatch(path, "[^%.]+") do
        -- List entries were exported by their index
        table.insert(parts, tonumber(part) or part)
    end
    for i = 1, #parts - 1 do
        local p = parts[i]
        cur[p] = cur[p] or {}
        cur = cur[p]
    end
    local last = parts[#parts]
    local num = tonumber(value)
    if value == "true" then
        cur[last] = true
    elseif value == "false" then
        cur[last] = false
    elseif num ~= nil then
        cur[last] = num
    else
        cur[last] = value
    end
end

function addon:ImportProfile(name, data)
    if not name or name == "" or not data or data == "" then return false end
    local profile = self:DeepCopy(self.defaults)
    for _, entry in ipairs(SplitProfileEntries(data)) do
        local key, val = entry:match("^(.-)=(.*)$")
        if key and val then
            ApplyFlatKey(profile, key, UnescapeProfileValue(val))
        end
    end
    self.db.profiles[name] = profile
    self:SaveSettings()
    return true
end

-- ============================================================
-- Utility Functions
-- ============================================================

local function FindChatWindowIndexByName(windowName)
    if not windowName or windowName == "" then return nil end
    if not GetChatWindowInfo then return nil end
    for i = 1, NUM_CHAT_WINDOWS do
        local name = GetChatWindowInfo(i)
        if name == windowName then
            return i
        end
    end
    return nil
end

function addon:GetChatFrameByWindowName(windowName)
    local index = FindChatWindowIndexByName(windowName)
    if not index then return nil end
    return _G["ChatFrame" .. index]
end

-- FCF_OpenNewWindow subscribes every new tab to stock's default chat set. DC tabs
-- (DCDebug, Loot) are single-purpose, and keeping that set duplicated guild, party
-- and whisper chat into each of them.
local STOCK_NEW_WINDOW_GROUPS = { "SAY", "YELL", "GUILD", "WHISPER", "BN_WHISPER", "PARTY", "PARTY_LEADER", "CHANNEL" }
local STOCK_NEW_WINDOW_SIGNATURE = { "SAY", "YELL", "GUILD", "WHISPER", "PARTY" }
local chatWindowDefaultsChecked = {}

local function ClearChatWindowSubscriptions(frame)
    if type(ChatFrame_RemoveAllMessageGroups) == "function" then
        pcall(ChatFrame_RemoveAllMessageGroups, frame)
    end
    if type(ChatFrame_RemoveAllChannels) == "function" then
        pcall(ChatFrame_RemoveAllChannels, frame)
    end
end

-- Tabs created before the fix above still carry the default set. Strip it only
-- while all of it is present, so groups a player added by hand are left alone.
local function ReleaseStockNewWindowGroups(frame)
    if chatWindowDefaultsChecked[frame] then return end
    chatWindowDefaultsChecked[frame] = true
    if type(GetChatWindowMessages) ~= "function" or type(ChatFrame_RemoveMessageGroup) ~= "function" then return end

    local present = {}
    for _, group in ipairs({ GetChatWindowMessages(frame:GetID()) }) do
        present[strupper(group)] = true
    end
    for _, group in ipairs(STOCK_NEW_WINDOW_SIGNATURE) do
        if not present[group] then return end
    end
    for _, group in ipairs(STOCK_NEW_WINDOW_GROUPS) do
        if present[group] then
            pcall(ChatFrame_RemoveMessageGroup, frame, group)
        end
    end
end

function addon:EnsureChatWindow(windowName)
    if not windowName or windowName == "" then return nil end

    local frame = self:GetChatFrameByWindowName(windowName)
    if frame then
        ReleaseStockNewWindowGroups(frame)
        return frame
    end

    if FCF_OpenNewWindow then
        -- Protect against FrameXML errors inside FCF_OpenNewWindow/FCF_FadeInChatFrame.
        pcall(FCF_OpenNewWindow, windowName)
    end

    frame = self:GetChatFrameByWindowName(windowName)
    if frame then
        ClearChatWindowSubscriptions(frame)
        chatWindowDefaultsChecked[frame] = true
    end
    return frame
end

function addon:RenameChatWindow(oldName, newName)
    if not oldName or oldName == "" or not newName or newName == "" then return false end
    if oldName == newName then return true end

    -- If the destination exists, don't rename into it.
    if self:GetChatFrameByWindowName(newName) then
        return true
    end

    local oldFrame = self:GetChatFrameByWindowName(oldName)
    if not oldFrame then return false end

    if FCF_SetWindowName then
        FCF_SetWindowName(oldFrame, newName)
        return self:GetChatFrameByWindowName(newName) ~= nil
    end

    return false
end

function addon:GetDcDebugChatFrame()
    local comm = self.settings and self.settings.communication
    local name = comm and comm.dcDebugTabName or "DCDebug"
    return self:GetChatFrameByWindowName(name)
end

-- Safe print with addon prefix
function addon:Print(msg, forceShow)
    if forceShow or (self.settings.communication and self.settings.communication.debugMode) then
        print("|cff00ff00[DC-QoS]|r " .. tostring(msg))
    end
end

-- Debug print (only when debug mode enabled)
function addon:Debug(msg)
    if self.settings.communication and self.settings.communication.debugMode then
        local line = "|cff888888[DC-QoS Debug]|r " .. tostring(msg)
        local comm = self.settings.communication

        if comm and comm.routeDcDebugToTab then
            local target = self:EnsureChatWindow(comm.dcDebugTabName or "DCDebug")
            if target and target.AddMessage then
                target:AddMessage(line)
                return
            end
        end

        print(line)
    end
end

-- 3.3.5a id-space note: GetCurrentMapAreaID(), GetPlayerMapPosition(), QuestPOI*,
-- and our native exports all use a "UI map id" that equals WorldMapArea.ID + 1.
-- QuestMapData and the WorldMapArea DBC itself use the raw WorldMapArea.ID.
-- These helpers convert between the two spaces so the
-- minimap/HUD/world-map all line up.
function addon:UiMapIdFromWorldMapAreaId(worldMapAreaId)
    worldMapAreaId = tonumber(worldMapAreaId)
    if not worldMapAreaId or worldMapAreaId <= 0 then
        return nil
    end
    return worldMapAreaId + 1
end

function addon:WorldMapAreaIdFromUiMapId(uiMapId)
    uiMapId = tonumber(uiMapId)
    if not uiMapId or uiMapId <= 0 then
        return nil
    end
    return uiMapId - 1
end

function addon:GetMapUtils()
    if self._mapUtils then
        return self._mapUtils
    end

    local mapDataLib
    local mapUtils = {}

    function mapUtils.NormalizeCoord(value)
        if value == nil then
            return nil
        end

        local n = tonumber(value)
        if not n then
            return nil
        end

        if n > 1 then
            n = n / 100
        end

        if n < 0 or n > 1 then
            return nil
        end

        return n
    end

    function mapUtils.GetMapDataLib()
        if mapDataLib ~= nil then
            return mapDataLib or nil
        end

        if type(LibStub) == "function" then
            mapDataLib = LibStub("LibMapData-1.0", true)
        else
            mapDataLib = false
        end

        return mapDataLib or nil
    end

    function mapUtils.SafeSetMapToCurrentZone()
        if type(SetMapToCurrentZone) ~= "function" then
            return
        end

        local worldMapShown =
            WorldMapFrame and WorldMapFrame.IsShown and WorldMapFrame:IsShown()
        if not worldMapShown then
            pcall(SetMapToCurrentZone)
        end
    end

    -- Inside instances GetPlayerMapPosition("player") legitimately returns 0,0
    -- and SetMapToCurrentZone cannot fix it, so without a throttle the retry
    -- below reset the client's map state every frame in every dungeon.
    local mapRetryLastTime = 0
    local mapRetryFailedZone = nil

    function mapUtils.GetPlayerMapPositionSafe()
        local mapId

        if C_Map and C_Map.GetBestMapForUnit and C_Map.GetPlayerMapPosition then
            mapId = C_Map.GetBestMapForUnit("player")
            if mapId then
                local pos = C_Map.GetPlayerMapPosition(mapId, "player")
                if pos and pos.x and pos.y and pos.x > 0 and pos.y > 0 then
                    return pos.x, pos.y, mapId
                end
            end
        end

        if type(GetPlayerMapPosition) == "function" then
            local x, y = GetPlayerMapPosition("player")
            if (not x or not y or x <= 0 or y <= 0) then
                local now = (type(GetTime) == "function" and GetTime()) or 0
                local zone =
                    (type(GetRealZoneText) == "function" and GetRealZoneText()) or ""
                if mapRetryFailedZone and zone ~= mapRetryFailedZone then
                    mapRetryFailedZone = nil
                end
                local inInstance =
                    (type(IsInInstance) == "function" and IsInInstance()) or false

                -- Outdoors this retry is a SELF-HEAL, not waste: GetPlayerMapPosition returns 0,0
                -- whenever the world map view is not on the player's zone (opening the map, another
                -- addon calling SetMapByID, ...), and SetMapToCurrentZone is what fixes it. Throttling
                -- it made this function return nil for up to a second at a time, and every consumer
                -- hides its pins while the position is nil -- which showed up as minimap/quest icons
                -- blinking roughly once a second. So outdoors: always retry immediately.
                --
                -- Inside an instance the read can never succeed (3.3.5 has no instance map position),
                -- so the retry there IS pure waste -- that is the per-frame pcall the throttle was
                -- added for. Latch the first failure per zone and skip every subsequent attempt.
                local skipRetry = inInstance and mapRetryFailedZone ~= nil
                if not skipRetry and (not inInstance or (now - mapRetryLastTime) >= 1.0) then
                    mapRetryLastTime = now
                    mapUtils.SafeSetMapToCurrentZone()
                    x, y = GetPlayerMapPosition("player")
                    if inInstance and (not x or not y or x <= 0 or y <= 0) then
                        mapRetryFailedZone = zone
                    end
                end
            end

            if x and y and x > 0 and y > 0 then
                mapId =
                    (type(GetCurrentMapAreaID) == "function")
                    and GetCurrentMapAreaID()
                    or nil
                return x, y, mapId
            end
        end

        return nil, nil, nil
    end

    local mapAreaYardsCache = {}

    -- Returns the world-space size (in yards) of a WorldMapArea so that
    -- normalized map deltas can be converted into yards. Without this the
    -- navigation/minimap code falls back to a 10000x10000 guess, which makes
    -- every quest read as "hundreds of yards away" and clamps every minimap pin
    -- to the edge ring around the player.
    --
    -- Resolution order (best first), memoized per mapId:
    --   1. Native GetWorldMapAreaYards export (live WorldMapArea.dbc; covers
    --      custom zones such as Hyjal and the Giant Isles exactly).
    --   2. LibMapData-1.0, if another addon happens to provide it.
    --   3. The live Loc rectangle via GetMapAreaBounds (same DBC, spans derived).
    --   4. 10000x10000 fallback (directions stay usable; distance is approximate).
    function mapUtils.GetMapAreaYards(mapId)
        mapId = tonumber(mapId)

        if mapId and mapAreaYardsCache[mapId] then
            local cached = mapAreaYardsCache[mapId]
            return cached[1], cached[2]
        end

        local width, height

        if mapId and mapId > 0 then
            local nativeFn = rawget(_G, "GetWorldMapAreaYards")
                or rawget(_G, "C_Map_GetWorldMapAreaYards")
            if type(nativeFn) == "function" then
                local ok, nativeWidth, nativeHeight = pcall(nativeFn, mapId)
                if ok and tonumber(nativeWidth) and tonumber(nativeHeight)
                    and nativeWidth > 0 and nativeHeight > 0 then
                    width, height = nativeWidth, nativeHeight
                end
            end
        end

        if not width then
            local mapLib = mapUtils.GetMapDataLib()
            if mapLib and mapId and mapLib.MapArea then
                local floor =
                    (type(GetCurrentMapDungeonLevel) == "function")
                    and GetCurrentMapDungeonLevel()
                    or 0
                local ok, libWidth, libHeight = pcall(mapLib.MapArea, mapLib, mapId, floor)
                if ok and libWidth and libHeight and libWidth > 0 and libHeight > 0 then
                    width, height = libWidth, libHeight
                end
            end
        end

        if not width and mapId then
            -- Derive the spans from the live Loc rectangle. Replaces the old
            -- embedded MapAreaSizes table, which was the same data one
            -- regeneration out of date.
            local _, left, right, top, bottom = mapUtils.GetMapAreaBounds(mapId)
            if left then
                width, height = math.abs(left - right), math.abs(top - bottom)
            end
        end

        if not width then
            return 10000, 10000
        end

        if mapId then
            mapAreaYardsCache[mapId] = { width, height }
        end

        return width, height
    end

    function mapUtils.ComputeDistanceYards(mapId, x1, y1, x2, y2)
        local width, height = mapUtils.GetMapAreaYards(mapId)
        local dx = (x2 - x1) * width
        local dy = (y2 - y1) * height
        return math.sqrt((dx * dx) + (dy * dy)), dx, dy
    end

    -- Convert a world position into a normalized (0..1) position on the world-map
    -- view identified by uiMapId (the UI map id used by the world map, which is
    -- WorldMapArea.ID + 1). Needed to place world-space points such as game_tele
    -- teleports (which are stored as raw world x/y on a game map) onto the map.
    --
    -- WorldMapArea loc bounds are world coordinates: LocLeft/LocRight bound world
    -- Y (west..east), LocTop/LocBottom bound world X (north..south). The canonical
    -- WotLK conversion is:
    --   normX = (LocLeft - worldY) / (LocLeft - LocRight)
    --   normY = (LocTop  - worldX) / (LocTop  - LocBottom)
    -- gameMapId (optional) rejects points that only coincidentally share these
    -- coordinates on a different continent. Returns normX, normY, or nil when the
    -- area has no bounds data / the point falls outside it.
    --
    -- WorldMapArea rectangles are loose bounding boxes, so several zones on the
    -- same map routinely overlap a point (on map 750 a single spot can sit
    -- inside Hyjal, Winterspring, Felwood, Darkshore and Ashenvale at once).
    -- A point is assigned to the SMALLEST zone rectangle that contains it, which
    -- is the one whose zone it really is: a zone's own box hugs it, while the
    -- boxes it bleeds into are the larger neighbours. Rows with areaId 0 are
    -- continent-wide and keep every point on the map.
    -- WorldMapArea, read LIVE from the client's own DBC through the
    -- WotLKExtensions exports (GetWorldMapAreaBounds / GetWorldMapAreaIDsForMap).
    --
    -- This used to be a Lua table generated from WorldMapArea.csv. That table was
    -- a snapshot, and re-authoring the DBC invalidated it silently -- no error,
    -- the pins just quietly landed in the wrong place. It drifted three times in
    -- one week; the last one re-bounded map 750's zones to their Cataclysm
    -- rectangles and put every Azshara marker ~77 px out. Reading the client's
    -- own data removes the failure mode rather than managing it, so the generated
    -- table (Modules/MapAreaSizes.lua) and its generator are gone.
    --
    -- Both are memoized: the bounds never change while the client is running.
    local boundsCache = {}
    local mapIdsCache = {}
    local warnedMissingExport = false

    local function WarnMissingExport()
        if warnedMissingExport then
            return
        end
        warnedMissingExport = true
        -- Loud on purpose. Without the export every world-map and minimap pin is
        -- mispositioned, and the whole point of this rewrite was that the old
        -- failure was SILENT. A visible message beats pins that are subtly wrong.
        local msg = "|cffff4444DC-QoS:|r this client build is missing "
            .. "GetWorldMapAreaBounds -- map pins are disabled. Update WotLKExtensions.dll."
        if DEFAULT_CHAT_FRAME then
            DEFAULT_CHAT_FRAME:AddMessage(msg)
        end
    end

    -- Returns gameMapId, left, right, top, bottom, areaId (nil when unknown).
    local function GetMapAreaBounds(uiMapId)
        uiMapId = tonumber(uiMapId)
        if not uiMapId then
            return nil
        end

        local hit = boundsCache[uiMapId]
        if hit ~= nil then
            if hit == false then
                return nil
            end
            return hit[1], hit[2], hit[3], hit[4], hit[5], hit[6]
        end

        local nativeFn = rawget(_G, "GetWorldMapAreaBounds")
            or rawget(_G, "C_Map_GetWorldMapAreaBounds")
        if type(nativeFn) ~= "function" then
            WarnMissingExport()
            boundsCache[uiMapId] = false
            return nil
        end

        local ok, gameMapId, left, right, top, bottom, areaId = pcall(nativeFn, uiMapId)
        if not ok or not tonumber(left) or not tonumber(right)
            or not tonumber(top) or not tonumber(bottom)
            or left == right or top == bottom then
            boundsCache[uiMapId] = false
            return nil
        end

        local entry = { tonumber(gameMapId) or -1, left, right, top, bottom, tonumber(areaId) or 0 }
        boundsCache[uiMapId] = entry
        return entry[1], entry[2], entry[3], entry[4], entry[5], entry[6]
    end

    -- Every UI map id belonging to a game map, so a point can be tested against
    -- all of that map's zone rectangles.
    local function GetMapAreaIDsForMap(gameMapId)
        gameMapId = tonumber(gameMapId)
        if not gameMapId then
            return nil
        end

        local hit = mapIdsCache[gameMapId]
        if hit ~= nil then
            return (hit ~= false) and hit or nil
        end

        local nativeFn = rawget(_G, "GetWorldMapAreaIDsForMap")
            or rawget(_G, "C_Map_GetWorldMapAreaIDsForMap")
        if type(nativeFn) ~= "function" then
            WarnMissingExport()
            mapIdsCache[gameMapId] = false
            return nil
        end

        local ok, ids = pcall(nativeFn, gameMapId)
        if not ok or type(ids) ~= "table" then
            mapIdsCache[gameMapId] = false
            return nil
        end

        mapIdsCache[gameMapId] = ids
        return ids
    end

    mapUtils.GetMapAreaBounds = GetMapAreaBounds
    mapUtils.GetMapAreaIDsForMap = GetMapAreaIDsForMap

    local exclusiveOwnerCache = {}

    -- Is this world point inside one WorldMapArea rectangle? Returns
    -- true, normX, normY, areaId -- so a caller that already knows which area it
    -- wants gets the normalized position out of the same test.
    local function AreaContainsWorldPoint(uiMapId, gameMapId, worldX, worldY)
        local areaMapId, left, right, top, bottom, areaId = GetMapAreaBounds(uiMapId)
        if not areaMapId or areaMapId ~= gameMapId then
            return false
        end

        local normX = (left - worldY) / (left - right)
        local normY = (top - worldX) / (top - bottom)
        if normX < 0 or normX > 1 or normY < 0 or normY > 1 then
            return false
        end

        return true, normX, normY, areaId
    end

    -- Which zone rectangle on `gameMapId` owns this world point (raw
    -- WorldMapArea.ID, i.e. uiMapId - 1), or nil when no zone row contains it.
    --
    -- Uncached on purpose. The memoized wrapper below is for FIXED points --
    -- POIs, teleport destinations -- whose owner never changes. The PLAYER must
    -- not go through it: the cache key is quantized to a yard, so a moving
    -- player would mint a fresh entry (and a string.format) every yard walked.
    --
    -- zoneId (optional): AreaTable id of the zone the point lies in. Its own page
    -- wins over a smaller one that overlaps it.
    local function ResolveOwningAreaUncached(gameMapId, worldX, worldY, zoneId)
        gameMapId = tonumber(gameMapId)
        if not gameMapId then
            return nil
        end

        local candidates = GetMapAreaIDsForMap(gameMapId)
        if not candidates then
            return nil
        end

        local bestId, bestArea
        for i = 1, #candidates do
            local uiMapId = candidates[i]
            local areaMapId, left, right, top, bottom, areaId = GetMapAreaBounds(uiMapId)
            local id = uiMapId - 1
            if areaMapId == gameMapId and areaId and areaId ~= 0 then
                local normX = (left - worldY) / (left - right)
                local normY = (top - worldX) / (top - bottom)
                if normX >= 0 and normX <= 1 and normY >= 0 and normY <= 1 then
                    if areaId == zoneId then
                        return id
                    end
                    local rectArea = math.abs(left - right) * math.abs(top - bottom)
                    if not bestArea or rectArea < bestArea then
                        bestId, bestArea = id, rectArea
                    end
                end
            end
        end

        return bestId
    end

    local function ResolveOwningArea(gameMapId, worldX, worldY, zoneId)
        gameMapId = tonumber(gameMapId)
        if not gameMapId then
            return nil
        end

        -- POI/teleport positions are fixed world data, so a resolved owner
        -- stays valid for the session; memoize per point to keep map redraws
        -- off the full bounds scan.
        local key = gameMapId .. ":" .. string.format("%.0f:%.0f:%d", worldX, worldY, zoneId or 0)
        local cached = exclusiveOwnerCache[key]
        if cached ~= nil then
            return (cached ~= false) and cached or nil
        end

        local bestId = ResolveOwningAreaUncached(gameMapId, worldX, worldY, zoneId)

        exclusiveOwnerCache[key] = bestId or false
        return bestId
    end

    mapUtils.ResolveOwningArea = ResolveOwningArea
    mapUtils.AreaContainsWorldPoint = AreaContainsWorldPoint

    -- Place a world position on the map area the world map is CURRENTLY showing,
    -- using the client's own world->map translation rather than the rectangle
    -- arithmetic above.
    --
    -- Needed because not every map area HAS a rectangle. Dalaran's WorldMapArea
    -- row (504) is 0/0/0/0, as is Deeprun Tram's: the client places its own
    -- markers there through this translation, so nothing in the DBC has to say
    -- where Dalaran is. The rectangle path cannot serve those maps at all -- it
    -- reads no bounds, so it rejects every point -- and worse, the smallest-rect
    -- owner test hands Dalaran's POIs to Crystalsong Forest, which is the zone
    -- the city floats over. That is why the map POI layer went blank in Dalaran.
    --
    -- The translation is relative to the client's current map state, so it is
    -- only valid for the displayed area and for a point on the map the player is
    -- actually on. Returns nil when the export is missing (older
    -- WotLKExtensions) or the point is not on the displayed area.
    function mapUtils.WorldToDisplayedMapPosition(gameMapId, worldX, worldY, worldZ)
        gameMapId = tonumber(gameMapId)
        worldX, worldY = tonumber(worldX), tonumber(worldY)
        if not gameMapId or not worldX or not worldY then
            return nil
        end

        -- TranslateWorldPositionToCurrentMap CLAMPS its result into 0..1, which
        -- would pin every off-map point onto an edge; TranslateToMapCoords is the
        -- same translation without the clamp, so out-of-range means off-map.
        local nativeFn = rawget(_G, "TranslateToMapCoords")
            or rawget(_G, "C_Map_TranslateToMapCoords")
        if type(nativeFn) ~= "function" then
            return nil
        end

        local ok, normX, normY = pcall(nativeFn, gameMapId, worldX, worldY, tonumber(worldZ) or 0)
        -- 0, 0 is the client's "no answer": another map or floor is on display, or
        -- the point lies off it. Taken for a position it piled every pin of the
        -- player's map into the corner of the page.
        if not ok or (normX == 0 and normY == 0) then
            return nil
        end

        normX, normY = mapUtils.NormalizeCoord(normX), mapUtils.NormalizeCoord(normY)
        if not normX or not normY then
            return nil
        end

        return normX, normY
    end

    -- Whether a UI map area has a usable WorldMapArea rectangle. False for the
    -- 0/0/0/0 rows described above, which is the signal to use the client
    -- translation instead.
    function mapUtils.HasMapAreaBounds(uiMapId)
        return GetMapAreaBounds(uiMapId) and true or false
    end

    -- ========================================================================
    -- Player position, taken from the world instead of the world map
    -- ========================================================================
    -- GetPlayerMapPosition("player") answers in the coordinate space of whatever
    -- the WORLD MAP is currently showing, and returns 0,0 whenever that is not
    -- the player's own zone. SetMapToCurrentZone heals it -- but deliberately
    -- not while the world map is open, so running around with the map up on
    -- another zone makes the read fail on every frame.
    --
    -- That is the bug this replaces. A minimap pin is drawn at
    -- (target - player) from the minimap centre, and the centre IS the player,
    -- so a frozen player half leaves the pin at a fixed screen offset while the
    -- map art scrolls underneath: the POI appears to travel with the player.
    -- Both pin layers used to fall back to the last good read (DC-QoS for a
    -- second, DC-Mapupgrades indefinitely), which is exactly that failure.
    --
    -- WotLKExtensions reports the player's raw world position out of the
    -- client's own movement info, which has no opinion about the world map at
    -- all. World coordinates are already in yards, so a minimap consumer needs
    -- no map rectangle, no normalization and no zone-ownership test -- see
    -- ProjectWorldToMinimap.
    local playerGuidString = nil

    -- The GUID is stable for the session, but not readable before the player
    -- object exists, so it is fetched lazily rather than at load.
    local function GetPlayerGuidString()
        if playerGuidString then
            return playerGuidString
        end
        if type(UnitGUID) ~= "function" then
            return nil
        end
        local guid = UnitGUID("player")
        if type(guid) == "string" and guid ~= "" and guid ~= "0x0000000000000000" then
            playerGuidString = guid
        end
        return playerGuidString
    end

    -- Returns worldX, worldY, worldZ, gameMapId. gameMapId is nil when the
    -- client did not report one -- notably map 0 (Eastern Kingdoms), which the
    -- export suppresses along with every other non-positive id.
    function mapUtils.GetPlayerWorldPosition()
        local nativeFn = rawget(_G, "ResolveEntityPositionByGUID")
            or rawget(_G, "C_Ping_ResolveEntityPositionByGUID")
        if type(nativeFn) ~= "function" then
            return nil
        end

        local guid = GetPlayerGuidString()
        if not guid then
            return nil
        end

        -- guid, kind, gameMapId, mapX, mapY, worldX, worldY, worldZ
        local ok, _, _, gameMapId, _, _, worldX, worldY, worldZ = pcall(nativeFn, guid)
        worldX, worldY = tonumber(worldX), tonumber(worldY)
        if not ok or not worldX or not worldY then
            return nil
        end

        return worldX, worldY, tonumber(worldZ), tonumber(gameMapId)
    end

    -- Map 0 is reported as "no map id", and a failed translation looks the same,
    -- so work it out from the rectangles: take the map the world map view names
    -- and then map 0, and keep the first that actually has a zone box around the
    -- player.
    local playerAreaUiMapId = nil
    local playerAreaGameMapId = nil

    local function ResolvePlayerGameMapId(worldX, worldY)
        local viewMapId = (type(GetCurrentMapAreaID) == "function") and GetCurrentMapAreaID() or nil
        local viewGameMapId = viewMapId and GetMapAreaBounds(viewMapId) or nil

        -- Still inside the last Eastern Kingdoms area: no scan of all rectangles
        if (viewGameMapId or 0) == 0 and playerAreaGameMapId == 0
            and AreaContainsWorldPoint(playerAreaUiMapId, 0, worldX, worldY) then
            return 0
        end

        if viewGameMapId and ResolveOwningAreaUncached(viewGameMapId, worldX, worldY) then
            return viewGameMapId
        end
        if ResolveOwningAreaUncached(0, worldX, worldY) then
            return 0
        end

        return viewGameMapId
    end

    -- The zone boxes of a map overlap. On the Broken Isles the box of Suramar covers
    -- half of Azsuna and is the smaller one, so the smallest-box rule put a player in
    -- Azsuna on the Suramar map: no rare marker on the minimap, because every marker
    -- there belonged to "another zone". For the player nobody has to guess: the client
    -- knows the zone, and SetMapToCurrentZone opens its map.
    --
    -- Asked once per zone; the answer is kept by zone name. Without an answer (a
    -- dungeon, a city without a map of its own) it is asked again after five seconds,
    -- and never while the world map is open, because that would turn the page.
    local ZONE_AREA_RETRY = 5
    local zoneAreaCache = {}
    local zoneAreaRetryAt = {}
    local playerAreaZone = nil
    local playerAreaGuessed = false

    local function GetPlayerZoneName()
        return (type(GetRealZoneText) == "function") and GetRealZoneText() or ""
    end

    local function IsWorldMapOpen()
        return (WorldMapFrame and WorldMapFrame.IsShown and WorldMapFrame:IsShown()) and true or false
    end

    local function CanAskPlayerZone(zone, gameMapId)
        if zone == "" or type(GetCurrentMapAreaID) ~= "function" or IsWorldMapOpen() then
            return false
        end
        return GetTime() >= (zoneAreaRetryAt[gameMapId .. ":" .. zone] or 0)
    end

    local function ResolvePlayerAreaByZone(zone, gameMapId, worldX, worldY)
        local key = gameMapId .. ":" .. zone
        local uiMapId = zoneAreaCache[key]
        if uiMapId then
            return AreaContainsWorldPoint(uiMapId, gameMapId, worldX, worldY) and uiMapId or nil
        end

        if not CanAskPlayerZone(zone, gameMapId) then
            return nil
        end
        zoneAreaRetryAt[key] = GetTime() + ZONE_AREA_RETRY

        mapUtils.SafeSetMapToCurrentZone()
        uiMapId = tonumber(GetCurrentMapAreaID())
        if not uiMapId then
            return nil
        end

        local inside, _, _, areaId = AreaContainsWorldPoint(uiMapId, gameMapId, worldX, worldY)
        if not inside or not areaId or areaId == 0 then
            return nil
        end

        zoneAreaCache[key] = uiMapId
        return uiMapId
    end

    local playerPositionFrame = nil
    local playerPositionCache = {}

    local function ComputePlayerPosition()
        local worldX, worldY, worldZ, gameMapId = mapUtils.GetPlayerWorldPosition()

        if worldX and worldY then
            if not gameMapId then
                gameMapId = ResolvePlayerGameMapId(worldX, worldY)
            end

            if gameMapId then
                -- Re-use the area the player was last in for as long as it still
                -- contains them, so the full rectangle scan runs on a zone
                -- change rather than on every frame. An area that was only guessed
                -- (the world map was open) is asked again once the map is closed.
                local zone = GetPlayerZoneName()
                if playerAreaUiMapId and playerAreaGameMapId == gameMapId and playerAreaZone == zone
                    and not (playerAreaGuessed and CanAskPlayerZone(zone, gameMapId)) then
                    local inside, normX, normY =
                        AreaContainsWorldPoint(playerAreaUiMapId, gameMapId, worldX, worldY)
                    if inside then
                        return normX, normY, playerAreaUiMapId, worldX, worldY, gameMapId, worldZ
                    end
                end

                local uiMapId = ResolvePlayerAreaByZone(zone, gameMapId, worldX, worldY)
                local guessed = not uiMapId
                if guessed and playerAreaGameMapId == gameMapId
                    and AreaContainsWorldPoint(playerAreaUiMapId, gameMapId, worldX, worldY) then
                    -- A spot without a zone map (the rim of a zone): stay on the last one.
                    uiMapId = playerAreaUiMapId
                elseif guessed then
                    local owner = ResolveOwningAreaUncached(gameMapId, worldX, worldY)
                    uiMapId = owner and (owner + 1) or nil
                end

                if uiMapId then
                    local inside, normX, normY =
                        AreaContainsWorldPoint(uiMapId, gameMapId, worldX, worldY)
                    if inside then
                        playerAreaUiMapId, playerAreaGameMapId = uiMapId, gameMapId
                        playerAreaZone, playerAreaGuessed = zone, guessed
                        return normX, normY, uiMapId, worldX, worldY, gameMapId, worldZ
                    end
                end

                -- No zone rectangle owns the point: a map that carries only a
                -- continent row, or a spot outside every zone box. The world
                -- position is still exact, and that is all the minimap needs.
                playerAreaUiMapId, playerAreaGameMapId = nil, nil
                return nil, nil, nil, worldX, worldY, gameMapId, worldZ
            end
        end

        -- Older WotLKExtensions build without the export: the legacy world-map
        -- read, which is what this exists to replace. No world position.
        local x, y, uiMapId = mapUtils.GetPlayerMapPositionSafe()
        if x and y then
            return x, y, uiMapId, nil, nil, nil, nil
        end

        return nil
    end

    -- normX, normY, uiMapId, worldX, worldY, gameMapId, worldZ
    --
    -- normX/normY/uiMapId are nil when no zone rectangle owns the player;
    -- worldX/worldY/gameMapId are nil only on a client without the native
    -- export. A consumer that can work in world space should prefer it: it is
    -- exact, it never fails, and it does not care what the world map is showing.
    --
    -- Memoized per frame. GetTime() holds the frame's start time and does not
    -- change within a frame, so every consumer in one frame shares a single
    -- native read with no staleness at all.
    function mapUtils.GetPlayerPosition()
        local now = (type(GetTime) == "function" and GetTime()) or nil
        if now and playerPositionFrame == now then
            local c = playerPositionCache
            return c[1], c[2], c[3], c[4], c[5], c[6], c[7]
        end

        local normX, normY, uiMapId, worldX, worldY, gameMapId, worldZ = ComputePlayerPosition()

        if now then
            playerPositionFrame = now
            local c = playerPositionCache
            c[1], c[2], c[3], c[4], c[5], c[6], c[7] =
                normX, normY, uiMapId, worldX, worldY, gameMapId, worldZ
        end

        return normX, normY, uiMapId, worldX, worldY, gameMapId, worldZ
    end

    -- exclusive (optional): when true, a point that lies inside several zone
    -- rectangles is drawn only on the one it belongs to.
    -- zoneId (optional): the zone the point lies in, when the server said so.
    function mapUtils.WorldToMapPosition(uiMapId, gameMapId, worldX, worldY, exclusive, zoneId)
        uiMapId = tonumber(uiMapId)
        worldX = tonumber(worldX)
        worldY = tonumber(worldY)
        if not uiMapId or not worldX or not worldY then
            return nil
        end

        local areaMapId, left, right, top, bottom, areaId = GetMapAreaBounds(uiMapId)
        if not areaMapId then
            return nil
        end

        -- ResolveOwningArea keys on raw WorldMapArea.ID, which is uiMapId - 1.
        local entryId = uiMapId - 1

        if gameMapId ~= nil and areaMapId >= 0
            and tonumber(gameMapId) ~= tonumber(areaMapId) then
            return nil
        end

        local normX = (left - worldY) / (left - right)
        local normY = (top - worldX) / (top - bottom)
        if normX < 0 or normX > 1 or normY < 0 or normY > 1 then
            return nil
        end

        -- Zone rows only: a continent row (areaId 0) shows the whole map.
        if exclusive and areaId and areaId ~= 0 then
            local owner = ResolveOwningArea(areaMapId, worldX, worldY, zoneId)
            if owner and owner ~= entryId then
                return nil
            end
        end

        return normX, normY
    end

    -- ========================================================================
    -- Minimap projection
    -- ========================================================================
    -- Places a normalized map position onto the minimap as a pixel offset from
    -- its center, honouring minimap rotation and the current zoom level. The
    -- math mirrors the live-group pins in Navigation.lua (which keeps its own
    -- file-local copy); this shared version lets any module draw minimap pins
    -- without duplicating it again.

    -- Visible minimap diameter in yards per zoom step (0-5).
    local MINIMAP_DIAMETER_YARDS = {
        indoor = {
            [0] = 300,
            [1] = 240,
            [2] = 180,
            [3] = 120,
            [4] = 80,
            [5] = 50,
        },
        outdoor = {
            [0] = 466 + (2 / 3),
            [1] = 400,
            [2] = 333 + (1 / 3),
            [3] = 266 + (2 / 3),
            [4] = 200,
            [5] = 133 + (1 / 3),
        },
    }

    local function Atan2(y, x)
        if math.atan2 then
            return math.atan2(y, x)
        end

        if x > 0 then
            return math.atan(y / x)
        end
        if x < 0 and y >= 0 then
            return math.atan(y / x) + math.pi
        end
        if x < 0 and y < 0 then
            return math.atan(y / x) - math.pi
        end
        if x == 0 and y > 0 then
            return math.pi / 2
        end
        if x == 0 and y < 0 then
            return -math.pi / 2
        end
        return 0
    end

    local function NormalizeRadians(angle)
        while angle > math.pi do
            angle = angle - (2 * math.pi)
        end
        while angle < -math.pi do
            angle = angle + (2 * math.pi)
        end
        return angle
    end

    function mapUtils.IsMinimapRotating()
        return type(GetCVar) == "function" and GetCVar("rotateMinimap") == "1"
    end

    -- Which zoom table applies -- i.e. whether the minimap is drawing at its
    -- OUTDOOR scale. 3.3.5 exposes no API for this, and neither obvious proxy
    -- works:
    --
    --   * `IsIndoors()` is the WORLD's indoor flag, not the minimap's. In a city
    --     the minimap switches to its inside scale across the whole zone while
    --     IsIndoors() still reports outdoors on any open-air part of it. Measured
    --     in Dalaran: the minimap was showing 120y (indoor, zoom 3) while this
    --     read said outdoors, so the pins were placed against 266.67y. Every pin
    --     then sat at 45% of its true distance -- and a pin at 45% of its
    --     distance travels along with the player instead of staying on its
    --     landmark, which is what "the POIs follow me" was.
    --   * Comparing minimapZoom to minimapInsideZoom is ambiguous exactly when
    --     the two CVars hold the same value, which is the DEFAULT: neither is
    --     written until the player zooms that minimap.
    --
    -- Astrolabe's probe settles it. Minimap:SetZoom writes back to whichever of
    -- the two CVars is currently in effect, so nudging the zoom one step and
    -- seeing which CVar followed identifies the state exactly. The nudge is
    -- reverted in the same call and is invisible. It runs when the minimap's zoom
    -- actually changes and on a zone/world change -- never per frame.
    local minimapOutside = true
    local minimapOutsideProbed = false
    local minimapProbeRunning = false

    local function ProbeMinimapOutside()
        if minimapProbeRunning then
            return
        end
        if not Minimap or type(Minimap.GetZoom) ~= "function"
            or type(Minimap.SetZoom) ~= "function" or type(GetCVar) ~= "function" then
            return
        end

        -- SetZoom fires MINIMAP_UPDATE_ZOOM, which is what calls this.
        minimapProbeRunning = true

        local restore = Minimap:GetZoom()
        if GetCVar("minimapZoom") == GetCVar("minimapInsideZoom") then
            Minimap:SetZoom(restore < 2 and (restore + 1) or (restore - 1))
        end

        minimapOutside = (tonumber(GetCVar("minimapZoom")) == Minimap:GetZoom())
        minimapOutsideProbed = true

        Minimap:SetZoom(restore)
        minimapProbeRunning = false
    end

    mapUtils.ProbeMinimapOutside = ProbeMinimapOutside

    do
        local watcher = CreateFrame("Frame")
        watcher:SetScript("OnEvent", function()
            ProbeMinimapOutside()
        end)
        watcher:RegisterEvent("MINIMAP_UPDATE_ZOOM")
        watcher:RegisterEvent("PLAYER_ENTERING_WORLD")
        watcher:RegisterEvent("ZONE_CHANGED")
        watcher:RegisterEvent("ZONE_CHANGED_INDOORS")
        watcher:RegisterEvent("ZONE_CHANGED_NEW_AREA")
    end

    function mapUtils.IsMinimapIndoors()
        if not minimapOutsideProbed then
            ProbeMinimapOutside()
        end
        return not minimapOutside
    end

    function mapUtils.GetMinimapDiameterYards()
        if not Minimap or type(Minimap.GetZoom) ~= "function" then
            return MINIMAP_DIAMETER_YARDS.outdoor[1]
        end

        local zoom = tonumber(Minimap:GetZoom()) or 1
        local zoomTable = mapUtils.IsMinimapIndoors()
            and MINIMAP_DIAMETER_YARDS.indoor
            or MINIMAP_DIAMETER_YARDS.outdoor

        return zoomTable[zoom] or zoomTable[1] or MINIMAP_DIAMETER_YARDS.outdoor[1]
    end

    -- Returns pixelX, pixelY (offsets from the minimap center), the distance in
    -- yards, and whether the point sits outside the visible ring (in which case
    -- the returned offset is clamped onto that ring -- callers decide whether to
    -- draw an edge marker or hide the pin). Returns nil when the position cannot
    -- be projected.
    function mapUtils.ProjectToMinimap(mapId, playerX, playerY, targetX, targetY, radiusPx)
        radiusPx = tonumber(radiusPx)
        if not radiusPx or radiusPx <= 0 then
            return nil
        end

        if not playerX or not playerY or not targetX or not targetY then
            return nil
        end

        local distanceYards, dxYards, dyYards =
            mapUtils.ComputeDistanceYards(mapId, playerX, playerY, targetX, targetY)
        if not distanceYards then
            return nil
        end

        local diameterYards = mapUtils.GetMinimapDiameterYards()
        if not diameterYards or diameterYards <= 0 then
            return nil
        end

        -- Map Y grows toward the south, so invert both deltas to line the angle
        -- up with the on-screen direction.
        local direction = Atan2(-dxYards, -dyYards)
        if direction > 0 then
            direction = (2 * math.pi) - direction
        else
            direction = -direction
        end

        local heading = direction
        if mapUtils.IsMinimapRotating() then
            -- `direction` is measured CLOCKWISE from north (east = +pi/2, to match
            -- the sin/cos use below), while GetPlayerFacing grows COUNTER-clockwise
            -- (north = 0, west = +pi/2). Rotating into the facing-up frame is
            -- therefore an addition -- subtracting mirrors every pin across the
            -- player's facing axis.
            local facing = (type(GetPlayerFacing) == "function") and (GetPlayerFacing() or 0) or 0
            heading = NormalizeRadians(direction + facing)
        end

        local projected = (distanceYards / (diameterYards * 0.5)) * radiusPx
        local isClamped = projected > radiusPx
        if isClamped then
            projected = radiusPx
        end

        return math.sin(heading) * projected, math.cos(heading) * projected, distanceYards, isClamped
    end

    -- Minimap projection straight from WORLD coordinates.
    --
    -- Prefer this over ProjectToMinimap wherever both ends are known in world
    -- space. World coordinates are already yards, so there is no WorldMapArea
    -- rectangle in the path at all: nothing to normalize, no zone-ownership test
    -- to get wrong, no dependence on which map the world map happens to be
    -- showing, and no baked map size to go stale.
    --
    -- Axes: +X is north and +Y is WEST, so screen right (east) is -deltaY and
    -- screen up (north) is +deltaX.
    --
    -- Returns pixelX, pixelY (offsets from the minimap centre), the distance in
    -- yards, and whether the point sits outside the visible ring (the offset is
    -- then clamped onto that ring; callers decide whether to draw an edge marker
    -- or hide the pin).
    function mapUtils.ProjectWorldToMinimap(playerX, playerY, targetX, targetY, radiusPx)
        radiusPx = tonumber(radiusPx)
        if not radiusPx or radiusPx <= 0 then
            return nil
        end

        if not playerX or not playerY or not targetX or not targetY then
            return nil
        end

        local north = targetX - playerX
        local east = -(targetY - playerY)
        local distanceYards = math.sqrt((north * north) + (east * east))

        local diameterYards = mapUtils.GetMinimapDiameterYards()
        if not diameterYards or diameterYards <= 0 then
            return nil
        end

        local pixelX, pixelY = east, north
        if mapUtils.IsMinimapRotating() then
            -- Turn the world vector into the frame where the player's facing
            -- points up. GetPlayerFacing grows COUNTER-clockwise from north, so
            -- the screen frame is the world frame rotated by -facing.
            local facing = (type(GetPlayerFacing) == "function") and (GetPlayerFacing() or 0) or 0
            local cosF, sinF = math.cos(facing), math.sin(facing)
            pixelX, pixelY = (east * cosF) + (north * sinF), (north * cosF) - (east * sinF)
        end

        local scale = radiusPx / (diameterYards * 0.5)
        pixelX, pixelY = pixelX * scale, pixelY * scale

        local projected = distanceYards * scale
        local isClamped = projected > radiusPx
        if isClamped and projected > 0 then
            local shrink = radiusPx / projected
            pixelX, pixelY = pixelX * shrink, pixelY * shrink
        end

        return pixelX, pixelY, distanceYards, isClamped
    end

    self._mapUtils = mapUtils
    return mapUtils
end

function addon:GetQuestTrackingUtils()
    if self._questTrackingUtils then
        return self._questTrackingUtils
    end

    local mapUtils = type(self.GetMapUtils) == "function" and self:GetMapUtils() or nil
    local GetPlayerMapPositionSafe = mapUtils and mapUtils.GetPlayerMapPositionSafe or nil
    local SafeSetMapToCurrentZone = mapUtils and mapUtils.SafeSetMapToCurrentZone or nil
    local questTrackingUtils = {}

    local function NormalizePositiveNumber(value)
        value = tonumber(value)
        if value and value > 0 then
            return value
        end

        return nil
    end

    local function GetQuestIdFromQuestLogTitle(questLogIndex)
        if type(GetQuestLogTitle) ~= "function" then
            return nil
        end

        local _, _, _, _, _, _, _, result8, result9, result10 = GetQuestLogTitle(questLogIndex)

        if type(result10) == "number" and result10 > 0 then
            return result10
        end
        if type(result9) == "number" and result9 > 0 then
            return result9
        end
        if type(result8) == "number" and result8 > 1000 then
            return result8
        end

        return nil
    end

    function questTrackingUtils.ParseQuestIdFromLink(link)
        if type(link) ~= "string" then
            return nil
        end

        local questId = tonumber(link:match("|Hquest:(%d+):"))
        if questId and questId > 0 then
            return questId
        end

        return nil
    end

    function questTrackingUtils.GetQuestIdFromLogIndex(questLogIndex, options)
        questLogIndex = NormalizePositiveNumber(questLogIndex)
        if not questLogIndex then
            return nil
        end

        options = type(options) == "table" and options or nil

        local questApi = rawget(_G, "C_QuestLog")
        if type(questApi) == "table" and type(questApi.GetQuestIDForQuestLogIndex) == "function" then
            local ok, questId = pcall(questApi.GetQuestIDForQuestLogIndex, questLogIndex)
            questId = NormalizePositiveNumber(questId)
            if ok and questId then
                return questId
            end
        end

        local getter = rawget(_G, "C_QuestLog_GetQuestIDForQuestLogIndex") or rawget(_G, "GetQuestIDForQuestLogIndex")
        if type(getter) == "function" then
            local ok, questId = pcall(getter, questLogIndex)
            questId = NormalizePositiveNumber(questId)
            if ok and questId then
                return questId
            end
        end

        if type(GetQuestLink) == "function" then
            local questId = questTrackingUtils.ParseQuestIdFromLink(GetQuestLink(questLogIndex))
            if questId then
                return questId
            end
        end

        local questId = GetQuestIdFromQuestLogTitle(questLogIndex)
        if questId then
            return questId
        end

        if options and options.allowQuestLogIndexFallback then
            return questLogIndex
        end

        return nil
    end

    function questTrackingUtils.GetSuperTrackedQuestId()
        local nav = addon and addon.Navigation or nil
        if nav and type(nav.GetSuperTrackedQuestID) == "function" then
            local ok, questId = pcall(nav.GetSuperTrackedQuestID, nav)
            questId = NormalizePositiveNumber(questId)
            if ok and questId then
                return questId
            end
        end

        local api = rawget(_G, "C_SuperTrack")
        if type(api) == "table" and type(api.GetSuperTrackedQuestID) == "function" then
            local ok, questId = pcall(api.GetSuperTrackedQuestID)
            questId = NormalizePositiveNumber(questId)
            if ok and questId then
                return questId
            end
        end

        local getter = rawget(_G, "GetSuperTrackedQuestID") or rawget(_G, "C_SuperTrack_GetSuperTrackedQuestID")
        if type(getter) ~= "function" then
            return nil
        end

        local ok, questId = pcall(getter)
        questId = NormalizePositiveNumber(questId)
        if ok and questId then
            return questId
        end

        return nil
    end

    -- True when questId (or, with nil, the current followed quest) was picked
    -- by Navigation's idle auto-supertrack instead of an explicit player
    -- action. Lets styling keep the gold "followed" accents for real choices.
    function questTrackingUtils.IsIdleAutoFollowedQuest(questId)
        local nav = addon and addon.Navigation or nil
        if nav and type(nav.IsIdleAutoFollow) == "function" then
            local ok, result = pcall(nav.IsIdleAutoFollow, nav, questId)
            return ok and result == true
        end

        return false
    end

    function questTrackingUtils.GetCurrentMapId()
        if type(GetPlayerMapPositionSafe) == "function" then
            local _, _, mapId = GetPlayerMapPositionSafe()
            mapId = NormalizePositiveNumber(mapId)
            if mapId then
                return mapId
            end
        end

        if type(SafeSetMapToCurrentZone) == "function" then
            SafeSetMapToCurrentZone()
        end

        local mapId = type(GetCurrentMapAreaID) == "function" and NormalizePositiveNumber(GetCurrentMapAreaID()) or nil
        if mapId then
            return mapId
        end

        return nil
    end

    function questTrackingUtils.GetNextWaypointForMap(mapId)
        mapId = NormalizePositiveNumber(mapId) or questTrackingUtils.GetCurrentMapId()
        if not mapId then
            return nil
        end

        local superTrackApi = rawget(_G, "C_SuperTrack")
        local getter = type(superTrackApi) == "table" and superTrackApi.GetNextWaypointForMap or nil

        if type(getter) ~= "function" then
            getter = rawget(_G, "GetNextWaypointForMap") or rawget(_G, "C_SuperTrack_GetNextWaypointForMap")
        end

        if type(getter) ~= "function" then
            return nil
        end

        local ok, x, y, waypointText = pcall(getter, mapId)
        if not ok then
            return nil
        end

        return x, y, waypointText, mapId
    end

    self._questTrackingUtils = questTrackingUtils
    return questTrackingUtils
end

-- 3.3.5a compatible delayed call. Single shared frame + timer queue: the old
-- implementation allocated a brand-new (never-reclaimed) frame per call, and
-- hot callers like the aura-tooltip hook leaked one frame per buff hover.
do
    local timerFrame
    local timers = {}

    local function EnsureTimerFrame()
        if timerFrame then
            return
        end

        timerFrame = CreateFrame("Frame")
        timerFrame:Hide()
        timerFrame:SetScript("OnUpdate", function(self, delta)
            -- Collect first, then run, and walk FORWARDS: callbacks must fire in the order they
            -- were queued. The old loop ran `for i = #timers, 1, -1`, which only matched queue
            -- order while at most one timer came due per frame. The first frame after a loading
            -- screen carries a delta big enough to mature several at once, and then the reverse
            -- walk ran the newest first -- that is how the settings panel (queued at
            -- PLAYER_LOGIN + 1 s) came to be built before addon:Initialize() (queued at
            -- ADDON_LOADED + 0.5 s) had loaded the saved variables, leaving every module's
            -- CreateSettings to read the empty placeholder table from `addon.settings = {}`.
            -- Running them from a separate list also keeps a callback that queues new work from
            -- having its own timer decremented in the same frame.
            local due
            local i = 1
            while i <= #timers do
                local t = timers[i]
                t.remaining = t.remaining - delta
                if t.remaining <= 0 then
                    table.remove(timers, i)
                    due = due or {}
                    table.insert(due, t.callback)
                else
                    i = i + 1
                end
            end

            if due then
                for index = 1, #due do
                    local ok, err = pcall(due[index])
                    if not ok then
                        -- forceShow: this pcall used to report only through addon:Debug, which is
                        -- off by default, so anything that threw in here failed completely
                        -- silently -- no chat line, nothing for BugGrabber to catch.
                        addon:Print("DelayedCall error: " .. tostring(err), true)
                    end
                end
            end

            if #timers == 0 then
                self:Hide()
            end
        end)
    end

    function addon:DelayedCall(delay, func)
        if type(func) ~= "function" then
            self:Debug("DelayedCall ignored: callback is not a function")
            return
        end

        delay = tonumber(delay) or 0
        if delay < 0 then
            delay = 0
        end

        EnsureTimerFrame()
        table.insert(timers, { remaining = delay, callback = func })
        timerFrame:Show()
    end
end

-- Helper to create a checkbox with 3.3.5a compatibility
function addon:CreateCheckbox(parent, name)
    local cb = CreateFrame("CheckButton", name, parent, "InterfaceOptionsCheckButtonTemplate")
    
    -- Fix for 3.3.5a: find the text fontstring and assign it to .Text
    local cbName = cb:GetName()
    if cbName then
        cb.Text = _G[cbName .. "Text"]
    else
        -- For anonymous frames, find the fontstring region
        for _, region in ipairs({cb:GetRegions()}) do
            if region:GetObjectType() == "FontString" then
                cb.Text = region
                break
            end
        end
    end
    
    return cb
end

-- Helper to create a slider with 3.3.5a compatibility
function addon:CreateSlider(parent, name)
    local slider = CreateFrame("Slider", name, parent, "OptionsSliderTemplate")
    
    -- Fix for 3.3.5a: find the fontstring regions and assign them
    local sliderName = slider:GetName()
    if sliderName then
        slider.Text = _G[sliderName .. "Text"]
        slider.Low = _G[sliderName .. "Low"]
        slider.High = _G[sliderName .. "High"]
    else
        -- For anonymous frames, find the fontstring regions
        for _, region in ipairs({slider:GetRegions()}) do
            if region:GetObjectType() == "FontString" then
                local rName = region:GetName()
                if rName then
                    if rName:find("Text$") then slider.Text = region
                    elseif rName:find("Low$") then slider.Low = region
                    elseif rName:find("High$") then slider.High = region
                    end
                end
            end
        end
    end
    
    -- Create value display fontstring
    local valueText = slider:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    valueText:SetPoint("TOP", slider, "BOTTOM", 0, 0)
    slider.Value = valueText
    
    -- The settings pages install their own OnValueChanged with SetScript, which
    -- would drop a hook, so the number is updated around their handler.
    local function ShowValue(self, value)
        self.Value:SetText(string.format(value == math.floor(value) and "%d" or "%.2f", value))
    end
    local setScript = slider.SetScript
    slider.SetScript = function(self, script, handler)
        if script == "OnValueChanged" and handler then
            local pageHandler = handler
            handler = function(widget, value, ...)
                ShowValue(widget, value)
                return pageHandler(widget, value, ...)
            end
        end
        return setScript(self, script, handler)
    end
    setScript(slider, "OnValueChanged", ShowValue)
    
    return slider
end

-- Deep copy table
function addon:DeepCopy(orig)
    local copy
    if type(orig) == 'table' then
        copy = {}
        for k, v in pairs(orig) do
            copy[self:DeepCopy(k)] = self:DeepCopy(v)
        end
    else
        copy = orig
    end
    return copy
end

-- Merge tables (shallow)
function addon:MergeDefaults(target, defaults)
    for k, v in pairs(defaults) do
        if target[k] == nil then
            if type(v) == "table" then
                target[k] = self:DeepCopy(v)
            else
                target[k] = v
            end
        elseif type(v) == "table" and type(target[k]) == "table" then
            self:MergeDefaults(target[k], v)
        elseif type(v) == "boolean" and target[k] == 1 then
            -- Stored by a checkbox before SetSetting made these real booleans
            target[k] = true
        end
    end
end

local WORLD_MAP_SHARED_REFRESH_FUNCTIONS = {
    "WorldMapFrame_DisplayQuests",
    "WorldMapFrame_DisplayQuestPOI",
    "WorldMapFrame_UpdateQuests",
    "WorldMapFrame_SelectQuestFrame",
}

function addon:QueueWorldMapRefreshCycle(callback)
    local bucket = self.__dcqosWorldMapRefreshCycle
    if type(bucket) ~= "table" then
        bucket = {
            pending = false,
            callbacks = {},
        }
        self.__dcqosWorldMapRefreshCycle = bucket
    end

    if type(callback) == "function" then
        table.insert(bucket.callbacks, callback)
    end

    if bucket.pending then
        return
    end

    bucket.pending = true

    local function Flush()
        bucket.pending = false

        local callbacks = bucket.callbacks
        bucket.callbacks = {}

        for index = 1, #callbacks do
            pcall(callbacks[index])
        end
    end

    if type(self.DelayedCall) == "function" then
        self:DelayedCall(0, Flush)
    else
        Flush()
    end
end

function addon:DispatchWorldMapRefreshListeners()
    -- The stock map calls the hooked functions once per quest on the map, so
    -- one refresh is queued and the rest of the burst joins it.
    if self.__dcqosWorldMapRefreshQueued then
        return
    end

    local registry = self.__dcqosWorldMapRefreshListeners
    if type(registry) ~= "table" or next(registry) == nil then
        return
    end

    self.__dcqosWorldMapRefreshQueued = true
    self:QueueWorldMapRefreshCycle(function()
        self.__dcqosWorldMapRefreshQueued = nil

        local callbacks = {}
        for _, callback in pairs(registry) do
            if type(callback) == "function" then
                table.insert(callbacks, callback)
            end
        end
        for index = 1, #callbacks do
            pcall(callbacks[index])
        end
    end)
end

function addon:EnsureWorldMapRefreshHookBridge()
    if self.__dcqosWorldMapRefreshHookBridgeInstalled then
        return true
    end
    if type(hooksecurefunc) ~= "function" then
        return false
    end

    local function RequestSharedRefresh()
        addon:DispatchWorldMapRefreshListeners()
    end

    for index = 1, #WORLD_MAP_SHARED_REFRESH_FUNCTIONS do
        local name = WORLD_MAP_SHARED_REFRESH_FUNCTIONS[index]
        if type(_G[name]) == "function" then
            hooksecurefunc(name, RequestSharedRefresh)
        end
    end

    local function TryHookScript(frame, scriptName)
        if not frame or type(frame.HookScript) ~= "function" then
            return
        end

        pcall(frame.HookScript, frame, scriptName, RequestSharedRefresh)
    end

    TryHookScript(WorldMapFrame, "OnShow")
    TryHookScript(WorldMapButton, "OnShow")
    TryHookScript(WorldMapButton, "OnSizeChanged")
    TryHookScript(WorldMapFrameSizeUpButton, "OnClick")
    TryHookScript(WorldMapFrameSizeDownButton, "OnClick")
    TryHookScript(WorldMapQuestShowObjectives, "OnClick")

    self.__dcqosWorldMapRefreshHookBridgeInstalled = true
    return true
end

function addon:RegisterWorldMapRefreshListener(listenerKey, callback)
    if type(listenerKey) ~= "string" or listenerKey == "" or type(callback) ~= "function" then
        return false
    end

    local registry = self.__dcqosWorldMapRefreshListeners
    if type(registry) ~= "table" then
        registry = {}
        self.__dcqosWorldMapRefreshListeners = registry
    end

    registry[listenerKey] = callback
    return self:EnsureWorldMapRefreshHookBridge() ~= false
end

function addon:UnregisterWorldMapRefreshListener(listenerKey)
    local registry = self.__dcqosWorldMapRefreshListeners
    if type(registry) ~= "table" or type(listenerKey) ~= "string" then
        return false
    end

    if registry[listenerKey] == nil then
        return false
    end

    registry[listenerKey] = nil
    return true
end

-- Super-tracking (followed quest) change broadcast. 3.3.5a has no native
-- SUPER_TRACKING_CHANGED event, so when the addon changes the tracked quest we
-- must explicitly tell every surface (quest log, objective tracker, world map
-- quest list, world-map pins) to re-render its "this is the tracked quest"
-- highlight -- otherwise the selection silently fails to update.
function addon:RegisterQuestTrackingListener(listenerKey, callback)
    if type(listenerKey) ~= "string" or listenerKey == "" or type(callback) ~= "function" then
        return false
    end

    local registry = self.__dcqosQuestTrackingListeners
    if type(registry) ~= "table" then
        registry = {}
        self.__dcqosQuestTrackingListeners = registry
    end

    registry[listenerKey] = callback
    return true
end

function addon:UnregisterQuestTrackingListener(listenerKey)
    local registry = self.__dcqosQuestTrackingListeners
    if type(registry) == "table" and type(listenerKey) == "string" then
        registry[listenerKey] = nil
    end
end

function addon:NotifyQuestTrackingChanged()
    -- World-map surfaces (pins + quest list) reuse the world-map refresh path.
    if type(self.DispatchWorldMapRefreshListeners) == "function" then
        self:DispatchWorldMapRefreshListeners()
    end

    local registry = self.__dcqosQuestTrackingListeners
    if type(registry) ~= "table" then
        return
    end

    for _, callback in pairs(registry) do
        if type(callback) == "function" then
            pcall(callback)
        end
    end
end

-- ============================================================
-- Module Registration
-- ============================================================

-- Register a new module
-- @param name: string - Module identifier
-- @param config: table - Module configuration
--   .displayName: string - Display name for UI
--   .icon: string - Icon texture path (optional)
--   .defaults: table - Default settings for this module
--   .OnInitialize: function - Called when addon initializes
--   .OnEnable: function - Called when module is enabled
--   .OnDisable: function - Called when module is disabled
--   .CreateSettings: function(panel) - Called to create settings UI
function addon:RegisterModule(name, config)
    if self.modules[name] then
        self:Debug("Module already registered: " .. name)
        return
    end
    
    self.modules[name] = config
    table.insert(self.moduleOrder, name)
    
    -- Merge module defaults into main defaults
    if config.defaults then
        self:MergeModuleDefaults(config.defaults)
    end
    
    self:Debug("Registered module: " .. name)
end

-- Utility: Merge module defaults into addon.defaults (deep merge)
-- This is the shared utility to avoid code duplication in each module
function addon:MergeModuleDefaults(moduleDefaults)
    if not moduleDefaults then return end
    for k, v in pairs(moduleDefaults) do
        if self.defaults[k] == nil then
            if type(v) == "table" then
                self.defaults[k] = self:DeepCopy(v)
            else
                self.defaults[k] = v
            end
        elseif type(v) == "table" and type(self.defaults[k]) == "table" then
            for k2, v2 in pairs(v) do
                if self.defaults[k][k2] == nil then
                    if type(v2) == "table" then
                        self.defaults[k][k2] = self:DeepCopy(v2)
                    else
                        self.defaults[k][k2] = v2
                    end
                end
            end
        end
    end
end

-- Utility: Get class color code string for a class token
function addon:GetClassColorCode(classToken)
    local color = self.CLASS_COLORS[classToken]
    if color then
        return string.format("|cff%02x%02x%02x", color.r * 255, color.g * 255, color.b * 255)
    end
    return "|cffffffff"
end

-- Ensure quest objectives remain active even when minimap tracking UI is hidden.
-- This never calls SetTracking: 3.3.5 has one active tracking type, and the only
-- one with "quest" in its name is "Low Level Quests", so switching it on here
-- cancelled the player's Find Herbs, Find Minerals or Track Beasts.
function addon:EnsureQuestMinimapTrackingEnabled(reason)
    local ensured = false
    local reasonText = reason and tostring(reason) or "unspecified"
    local refreshActive = self.__dcqosQuestPoiRefreshActive == true

    local function RefreshQuestPoiDisplays()
        if refreshActive or self.__dcqosQuestPoiRefreshActive == true then
            return
        end

        self.__dcqosQuestPoiRefreshActive = true
        if type(SetMapToCurrentZone) == "function" then
            local worldMapShown = WorldMapFrame
                and type(WorldMapFrame.IsShown) == "function"
                and WorldMapFrame:IsShown()
            if not worldMapShown then
                pcall(SetMapToCurrentZone)
            end
        end

        if type(QuestWatch_Update) == "function" then
            pcall(QuestWatch_Update)
        end
        if type(WatchFrame_Update) == "function" then
            pcall(WatchFrame_Update)
        end
        if type(QuestPOIUpdateIcons) == "function" then
            pcall(QuestPOIUpdateIcons)
        end
        if type(MiniMapTracking_Update) == "function" then
            pcall(MiniMapTracking_Update)
        end
        if type(MiniMapTrackingButton_Update) == "function" then
            pcall(MiniMapTrackingButton_Update)
        end
        if type(MiniMapWorldMapButton_Update) == "function" then
            pcall(MiniMapWorldMapButton_Update)
        end

        self.__dcqosQuestPoiRefreshActive = false
    end

    -- Keep quest objective systems enabled globally so both world map and
    -- minimap POI layers can render. The CVar is set once per session, so the
    -- player can still switch it off.
    if type(SetCVar) == "function" and not self.__dcqosQuestPoiCVarSet then
        self.__dcqosQuestPoiCVarSet = true
        pcall(SetCVar, "questPOI", "1")
        ensured = true
    end
    if _G and _G.SHOW_QUEST_OBJECTIVES_ON_MAP ~= "1" then
        _G.SHOW_QUEST_OBJECTIVES_ON_MAP = "1"
        ensured = true
    end
    if WatchFrame then
        WatchFrame.showObjectives = true
        ensured = true
    end

    -- Retail-style clients can gate minimap POIs behind C_Minimap tracking
    -- filters. Enable them when available.
    if type(C_Minimap) == "table"
        and type(Enum) == "table"
        and type(Enum.MinimapTrackingFilter) == "table"
        and type(C_Minimap.SetTrackingFilter) == "function" then
        local filters = {
            Enum.MinimapTrackingFilter.QuestPOIs,
            Enum.MinimapTrackingFilter.POI,
        }

        for i = 1, #filters do
            local filter = filters[i]
            if filter ~= nil then
                if type(C_Minimap.GetTrackingFilter) == "function" then
                    local ok, active = pcall(C_Minimap.GetTrackingFilter, filter)
                    if ok and active ~= true then
                        pcall(C_Minimap.SetTrackingFilter, filter, true)
                        ensured = true
                    elseif ok and active == true then
                        ensured = true
                    end
                else
                    pcall(C_Minimap.SetTrackingFilter, filter, true)
                    ensured = true
                end
            end
        end
    end

    RefreshQuestPoiDisplays()

    local queue = self.__dcqosQuestMinimapEnsureQueue
    if type(queue) ~= "table" then
        queue = { pending = false }
        self.__dcqosQuestMinimapEnsureQueue = queue
    end

    queue.lastReason = reasonText
    if type(self.DelayedCall) == "function" and not queue.pending then
        queue.pending = true
        self:DelayedCall(0.15, function()
            queue.pending = false
            RefreshQuestPoiDisplays()

            if self.settings.communication and self.settings.communication.debugMode then
                self:Debug(string.format(
                    "Quest minimap ensure[%s]: delayed refresh map=%s questPOI=%s",
                    tostring(queue.lastReason or "delayed"),
                    tostring(type(GetCurrentMapAreaID) == "function" and GetCurrentMapAreaID() or "n/a"),
                    tostring(type(GetCVar) == "function" and GetCVar("questPOI") or "n/a")
                ))
            end
        end)
    end

    if self.settings.communication and self.settings.communication.debugMode then
        self:Debug(string.format(
            "Quest minimap ensure[%s]: map=%s ensured=%s questPOI=%s trackingShown=%s worldMapButtonShown=%s",
            reasonText,
            tostring(type(GetCurrentMapAreaID) == "function" and GetCurrentMapAreaID() or "n/a"),
            tostring(ensured),
            tostring(type(GetCVar) == "function" and GetCVar("questPOI") or "n/a"),
            tostring(MiniMapTracking and MiniMapTracking.IsShown and MiniMapTracking:IsShown() or "n/a"),
            tostring(MiniMapWorldMapButton and MiniMapWorldMapButton.IsShown and MiniMapWorldMapButton:IsShown() or "n/a")
        ))
    end

    return ensured
end

-- Get a registered module
function addon:GetModule(name)
    return self.modules[name]
end

-- Enable a module
function addon:EnableModule(name)
    local module = self.modules[name]
    if module and module.OnEnable then
        module.OnEnable()
    end
end

-- Disable a module
function addon:DisableModule(name)
    local module = self.modules[name]
    if module and module.OnDisable then
        module.OnDisable()
    end
end

-- ============================================================
-- Event System
-- ============================================================

-- Register event callback
function addon:RegisterEvent(event, callback)
    if not self.events[event] then
        self.events[event] = {}
    end
    table.insert(self.events[event], callback)
end

-- Fire event to all registered callbacks
function addon:FireEvent(event, ...)
    if self.events[event] then
        for _, callback in ipairs(self.events[event]) do
            callback(...)
        end
    end
end

-- ============================================================
-- Settings Management
-- ============================================================

function addon:LoadSettings()
    -- Load from SavedVariables
    if DCQoSDB then
        -- Legacy migration: convert flat settings into profile storage
        if DCQoSDB.profiles == nil and DCQoSDB.profileKeys == nil then
            local legacy = DCQoSDB
            DCQoSDB = {
                profiles = {},
                profileKeys = {},
                globalProfile = (self.defaults.profiles and self.defaults.profiles.defaultProfile) or "Default",
            }
            DCQoSDB.profiles[DCQoSDB.globalProfile] = legacy
        end
        self.db = DCQoSDB
        EnsureProfileTables(self.db, self.defaults)

        local activeProfile = self:GetActiveProfileName() or (self.defaults.profiles and self.defaults.profiles.defaultProfile) or "Default"
        if not self.db.profiles[activeProfile] then
            self.db.profiles[activeProfile] = self:DeepCopy(self.defaults)
        end
        self.activeProfile = activeProfile
        self.settings = self.db.profiles[activeProfile]

        -- Merge any new defaults into active profile
        self:MergeDefaults(self.settings, self.defaults)

        -- One-time migration: enable DC debug routing for existing users
        if self.settings.communication then
            if self.settings.communication._dcDebugRouteMigrated ~= true then
                self.settings.communication.routeDcDebugToTab = true
                self.settings.communication._dcDebugRouteMigrated = true
            end

            -- One-time migration: rename default chat tab "DC" -> "DCDebug" (don't clobber custom names)
            if self.settings.communication._dcDebugTabMigrated ~= true then
                local oldName = "DC"
                local newName = "DCDebug"
                local currentName = self.settings.communication.dcDebugTabName

                if not currentName or currentName == "" or currentName == oldName then
                    self:RenameChatWindow(oldName, newName)
                    self.settings.communication.dcDebugTabName = newName
                end

                self.settings.communication._dcDebugTabMigrated = true
            end
        end
    else
        self.db = { profiles = {}, profileKeys = {}, globalProfile = (self.defaults.profiles and self.defaults.profiles.defaultProfile) or "Default" }
        EnsureProfileTables(self.db, self.defaults)
        self.activeProfile = self.db.globalProfile
        self.settings = self.db.profiles[self.activeProfile]
    end

    -- Persistent NPC kill counters, by creature entry. Earlier versions also kept
    -- them by name, and each name by entry, which nothing read.
    local stats = type(self.db.npcKillStats) == "table" and self.db.npcKillStats or {}
    self.db.npcKillStats = stats
    stats.account = type(stats.account) == "table" and stats.account or {}
    stats.characters = type(stats.characters) == "table" and stats.characters or {}
    local charKey = GetCharacterKey()
    stats.characters[charKey] = stats.characters[charKey] or {}

    local function CleanStore(store)
        store.byEntry = store.byEntry or {}
        store.byName, store.nameByEntry = nil, nil
    end
    CleanStore(stats.account)
    for _, store in pairs(stats.characters) do
        CleanStore(store)
    end
end

function addon:SaveSettings()
    -- Nothing loaded yet (logout during the first moments after login): saving
    -- now would replace the stored profiles with an empty table.
    if not self.db then
        return
    end
    if self.activeProfile and self.settings then
        self.db.profiles[self.activeProfile] = self.settings
    end
    DCQoSDB = self.db
end

function addon:GetSetting(path)
    -- path can be "tooltips.showItemId" or just "minimapButton"
    local parts = {strsplit(".", path)}
    local current = self.settings
    
    for _, part in ipairs(parts) do
        if type(current) ~= "table" then
            return nil
        end
        current = current[part]
    end
    
    return current
end

-- The default behind a dotted path; nil for a table or an unknown path.
function addon:GetDefaultSetting(path)
    local current = self.defaults
    for part in string.gmatch(path, "[^%.]+") do
        if type(current) ~= "table" then
            return nil
        end
        current = current[part]
    end
    if type(current) == "table" then
        return nil
    end
    return current
end

function addon:SetSetting(path, value)
    -- GetChecked() returns 1/nil on 3.3.5. A stored nil is a missing key, which
    -- MergeDefaults fills with the default again at the next load, so an option
    -- that is on by default could never be switched off.
    if (value == nil or value == 1) and type(self:GetDefaultSetting(path)) == "boolean" then
        value = value == 1
    end

    local parts = {strsplit(".", path)}
    local current = self.settings
    
    for i = 1, #parts - 1 do
        if type(current[parts[i]]) ~= "table" then
            current[parts[i]] = {}
        end
        current = current[parts[i]]
    end
    
    current[parts[#parts]] = value
    self:SaveSettings()
    
    -- Fire setting changed event
    self:FireEvent("SETTING_CHANGED", path, value)

    -- If the setting commonly needs a reload, prompt once.
    -- 1) Module enable toggles (e.g. "bags.enabled")
    if type(path) == "string" and string.match(path, "^%w+%.enabled$") then
        self:PromptReloadUI()
        return
    end

    -- 2) Any registered prefixes (modules can opt-in)
    if type(path) == "string" and self._reloadUIPrefixes then
        for _, prefix in ipairs(self._reloadUIPrefixes) do
            if prefix and prefix ~= "" and string.sub(path, 1, string.len(prefix)) == prefix then
                self:PromptReloadUI()
                return
            end
        end
    end
end

-- ============================================================
-- Initialization
-- ============================================================

function addon:Initialize()
    if self.initialized then return end
    
    self:Print("Initializing DC-QoS v" .. self.version, true)
    
    -- Load settings from SavedVariables
    self:LoadSettings()

    -- If enabled, ensure the DC debug chat tab exists early
    if self.settings and self.settings.communication and self.settings.communication.routeDcDebugToTab then
        self:EnsureChatWindow(self.settings.communication.dcDebugTabName or "DCDebug")
    end
    
    -- Initialize all registered modules
    for _, name in ipairs(self.moduleOrder) do
        local module = self.modules[name]
        if module.OnInitialize then
            local success, err = pcall(module.OnInitialize)
            if not success then
                self:Print("Error initializing module " .. name .. ": " .. tostring(err), true)
            else
                self:Debug("Initialized module: " .. name)
            end
        end
    end
    
    -- Enable modules based on settings
    for _, name in ipairs(self.moduleOrder) do
        local module = self.modules[name]
        local settingKey = module.settingKey or name:lower()
        local moduleSettings = self.settings[settingKey]
        
        if not moduleSettings or moduleSettings.enabled ~= false then
            self:EnableModule(name)
        end
    end
    
    self.initialized = true
    self:Print("Loaded successfully! Type |cffffd700/dcqos|r or find in Interface → AddOns.", true)
end

-- ============================================================
-- Main Event Frame
-- ============================================================

local eventFrame = CreateFrame("Frame", "DCQoSEventFrame", UIParent)
eventFrame:RegisterEvent("ADDON_LOADED")
eventFrame:RegisterEvent("PLAYER_LOGIN")
eventFrame:RegisterEvent("PLAYER_LOGOUT")
eventFrame:RegisterEvent("PLAYER_ENTERING_WORLD")

eventFrame:SetScript("OnEvent", function(self, event, arg1, ...)
    if event == "ADDON_LOADED" then
        if arg1 == "DC-QOS" then
            -- Wait for other DC addons to load
            addon:DelayedCall(0.5, function()
                addon:Initialize()
            end)
        end
    elseif event == "PLAYER_LOGIN" then
        -- Re-sync with server after login
        addon:FireEvent("PLAYER_LOGIN")
    elseif event == "PLAYER_LOGOUT" then
        addon:SaveSettings()
        addon:FireEvent("PLAYER_LOGOUT")
    elseif event == "PLAYER_ENTERING_WORLD" then
        addon:FireEvent("PLAYER_ENTERING_WORLD")
    end
end)

-- ============================================================
-- Slash Commands
-- ============================================================

SLASH_DCQOS1 = "/dcqos"
SLASH_DCQOS2 = "/qos"

local function PrintTooltipTransportStatus(tooltipsModule)
    local snapshot = tooltipsModule
        and tooltipsModule.GetNativeBridgeSnapshot
        and tooltipsModule.GetNativeBridgeSnapshot()

    if not snapshot then
        addon:Print("Tooltip transport diagnostics are not available.", true)
        return false
    end

    local state = "inactive"
    if not snapshot.exportsPresent then
        state = "missing-native-exports"
    elseif not snapshot.clientCapability and snapshot.clientMask > 0 then
        state = "client-capability-missing"
    elseif snapshot.connected and not snapshot.negotiatedCapability then
        state = "not-negotiated"
    elseif snapshot.stats and snapshot.stats.sessionDisabled then
        state = "session-disabled"
    elseif snapshot.stats and snapshot.stats.enabled then
        state = "enabled"
    elseif snapshot.bridgeAvailable then
        state = "available-disabled"
    end

    addon:Print(
        "Tooltip transport: state=" .. state
        .. " exports=" .. (snapshot.exportsPresent and "yes" or "no")
        .. " rawExport=" .. (snapshot.rawExportPresent and "yes" or "no")
        .. " rawDebug=" .. (snapshot.rawDebugStringPresent and "yes" or "no")
        .. " clientCap=" .. (snapshot.clientCapability and "yes" or "no")
        .. " negotiated=" .. (snapshot.negotiatedCapability and "yes" or "no")
        .. " bridge=" .. (snapshot.bridgeAvailable and "yes" or "no"),
        true)
    addon:Print(string.format(
        "Tooltip transport masks: client=0x%X negotiated=0x%X connected=%s server=%s",
        tonumber(snapshot.clientMask) or 0,
        tonumber(snapshot.negotiatedMask) or 0,
        snapshot.connected and "yes" or "no",
        tostring(snapshot.serverVersion or "nil")),
        true)
    if snapshot.nativeBuildFingerprint then
        addon:Print(
            "Tooltip native build: "
            .. tostring(snapshot.nativeBuildFingerprint),
            true)
    end
    if snapshot.nativeTooltipRuntimeSignature then
        addon:Print(
            "Tooltip native runtime: "
            .. tostring(snapshot.nativeTooltipRuntimeSignature),
            true)
    end
    if snapshot.rawState then
        addon:Print(
            "Tooltip raw runtime: enabled="
            .. (snapshot.rawState.enabled and "yes" or "no")
            .. " sessionDisabled="
            .. (snapshot.rawState.sessionDisabled and "yes" or "no")
            .. " pendingTimedOut="
            .. (snapshot.rawState.pendingTimedOut and "yes" or "no")
            .. " hasResult="
            .. (snapshot.rawState.hasResult and "yes" or "no")
            .. " cached="
            .. tostring(snapshot.rawState.cachedResultCount)
            .. " pendingRequestId="
            .. tostring(snapshot.rawState.pendingRequestId)
            .. " pendingSpellId="
            .. tostring(snapshot.rawState.pendingSpellId)
            .. " pendingContextHash="
            .. tostring(snapshot.rawState.pendingContextHash),
            true)
        addon:Print(
            "Tooltip raw counters: consecutiveTimeouts="
            .. tostring(snapshot.rawState.consecutiveTimeouts)
            .. " totalTimeouts="
            .. tostring(snapshot.rawState.totalTimeouts)
            .. " stale="
            .. tostring(snapshot.rawState.staleResponses)
            .. " accepted="
            .. tostring(snapshot.rawState.acceptedResponses)
            .. " rejected="
            .. tostring(snapshot.rawState.rejectedResponses),
            true)
    elseif snapshot.rawStateError then
        addon:Print(
            "Tooltip raw runtime unavailable: "
            .. tostring(snapshot.rawStateError),
            true)
    end
    if snapshot.rawDebugString then
        addon:Print(
            "Tooltip raw debug string: " .. tostring(snapshot.rawDebugString),
            true)
    elseif snapshot.rawDebugStringError then
        addon:Print(
            "Tooltip raw debug string unavailable: "
            .. tostring(snapshot.rawDebugStringError),
            true)
    end
    if snapshot.handshakeParserMode then
        addon:Print(
            "Tooltip handshake: parser=" .. tostring(snapshot.handshakeParserMode)
            .. " raw2=" .. tostring(snapshot.handshakeRawArg2 or "<nil>")
            .. " raw3=" .. tostring(snapshot.handshakeRawArg3 or "<nil>")
            .. " raw4=" .. tostring(snapshot.handshakeRawArg4 or "<nil>"),
            true)
    end
    if snapshot.lastBridgeSync then
        addon:Print(
            "Tooltip bridge sync: reason="
            .. tostring(snapshot.lastBridgeSync.reason or "unknown")
            .. " desired="
            .. (snapshot.lastBridgeSync.desiredEnabled and "yes" or "no")
            .. " negotiated="
            .. (snapshot.lastBridgeSync.negotiated and "yes" or "no")
            .. " tooltips="
            .. (snapshot.lastBridgeSync.tooltipsEnabled and "yes" or "no")
            .. " comm="
            .. (snapshot.lastBridgeSync.communicationEnabled and "yes" or "no")
            .. " configure="
            .. (snapshot.lastBridgeSync.configureOk and "ok" or "fail")
            .. " toggle="
            .. (snapshot.lastBridgeSync.toggleOk and "ok" or "fail")
            .. " readbackEnabled="
            .. tostring(snapshot.lastBridgeSync.readbackEnabled)
            .. " readbackSessionDisabled="
            .. tostring(snapshot.lastBridgeSync.readbackSessionDisabled),
            true)
        if snapshot.lastBridgeSync.configureError then
            addon:Print(
                "Tooltip bridge configure error: "
                .. tostring(snapshot.lastBridgeSync.configureError),
                true)
        end
        if snapshot.lastBridgeSync.resetError then
            addon:Print(
                "Tooltip bridge reset error: "
                .. tostring(snapshot.lastBridgeSync.resetError),
                true)
        end
        if snapshot.lastBridgeSync.toggleError then
            addon:Print(
                "Tooltip bridge toggle error: "
                .. tostring(snapshot.lastBridgeSync.toggleError),
                true)
        end
        if snapshot.lastBridgeSync.readbackError then
            addon:Print(
                "Tooltip bridge readback error: "
                .. tostring(snapshot.lastBridgeSync.readbackError),
                true)
        end
    end

    if snapshot.stats then
        addon:Print(string.format(
            "Tooltip native stats: enabled=%s sessionDisabled=%s accepted=%d rejected=%d stale=%d totalTimeouts=%d consecutiveTimeouts=%d timeoutMs=%d intervalMs=%d maxTimeouts=%d",
            snapshot.stats.enabled and "yes" or "no",
            snapshot.stats.sessionDisabled and "yes" or "no",
            tonumber(snapshot.stats.acceptedResponses) or 0,
            tonumber(snapshot.stats.rejectedResponses) or 0,
            tonumber(snapshot.stats.staleResponses) or 0,
            tonumber(snapshot.stats.totalTimeouts) or 0,
            tonumber(snapshot.stats.consecutiveTimeouts) or 0,
            tonumber(snapshot.stats.timeoutMs) or 0,
            tonumber(snapshot.stats.minRequestIntervalMs) or 0,
            tonumber(snapshot.stats.maxConsecutiveTimeouts) or 0),
            true)

        if snapshot.stats.enabled
            and (tonumber(snapshot.stats.acceptedResponses) or 0) == 0
            and (tonumber(snapshot.stats.rejectedResponses) or 0) == 0
            and (tonumber(snapshot.stats.totalTimeouts) or 0) == 0 then
            addon:Print(
                "Tooltip native bridge is armed but not exercised yet. Hover a spell, then rerun /dcqos transport.",
                true)
        end
    elseif snapshot.statsError then
        addon:Print("Tooltip native stats error: " .. tostring(snapshot.statsError), true)
    end

    return true
end

local function PrintShapeshiftTooltipDebug(tooltipsModule)
    local snapshot = tooltipsModule
        and tooltipsModule.GetLastShapeshiftTooltipDebug
        and tooltipsModule.GetLastShapeshiftTooltipDebug()
    if not snapshot then
        addon:Print(
            "Shapeshift tooltip: no stance/presence/stealth hover captured yet.",
            true)
        return false
    end

    addon:Print(
        "Shapeshift tooltip: path=" .. tostring(snapshot.path or "<nil>")
        .. " button=" .. tostring(snapshot.buttonName or "<nil>")
        .. " formIndex=" .. tostring(snapshot.formIndex or "<nil>")
        .. " formName=" .. tostring(snapshot.formName or "<nil>")
        .. " spellId=" .. tostring(snapshot.resolvedSpellId or "<nil>")
        .. " lines=" .. tostring(snapshot.tooltipLines or "<nil>"),
        true)
    addon:Print(
        "Shapeshift sources: buttonSpellId="
        .. tostring(snapshot.buttonSpellId or "<nil>")
        .. " action=" .. tostring(snapshot.actionSlot or "<nil>")
        .. " actionType=" .. tostring(snapshot.actionType or "<nil>")
        .. " actionValue=" .. tostring(snapshot.actionValue or "<nil>")
        .. " actionSpellId=" .. tostring(snapshot.actionSpellId or "<nil>")
        .. " directSpellId=" .. tostring(snapshot.directSpellId or "<nil>"),
        true)
    addon:Print(
        "Shapeshift render: nativeShape="
        .. tostring(snapshot.nativeSetShapeshift)
        .. " nativeSpellByID=" .. tostring(snapshot.nativeSetSpellByID)
        .. " clientDesc=" .. tostring(snapshot.clientDescriptionShown)
        .. " clientDescLen=" .. tostring(snapshot.clientDescriptionLength or 0),
        true)
    return true
end

SlashCmdList["DCQOS"] = function(msg)
    local original = strtrim(msg or "")
    msg = strlower(original)
    
    if msg == "" or msg == "options" or msg == "settings" then
        -- Open settings panel
        if addon.ToggleSettings then
            addon:ToggleSettings()
        else
            InterfaceOptionsFrame_OpenToCategory("DC-QoS")
            InterfaceOptionsFrame_OpenToCategory("DC-QoS")
        end
    elseif msg == "debug" then
        addon.settings.communication.debugMode = not addon.settings.communication.debugMode
        addon:SaveSettings()
        addon:Print("Debug mode: " .. (addon.settings.communication.debugMode and "ENABLED" or "DISABLED"), true)
    elseif msg == "reset" then
        addon.settings = addon:DeepCopy(addon.defaults)
        if addon.db and addon.activeProfile then
            addon.db.profiles[addon.activeProfile] = addon.settings
        end
        addon:SaveSettings()
        addon:Print("Current profile reset to defaults.", true)
        ReloadUI()
    elseif msg == "reload" then
        ReloadUI()
    elseif msg == "edit" or msg == "editor" then
        if addon.ToggleEditMode then
            addon:ToggleEditMode()
        else
            addon:Print("Edit mode is not available yet.", true)
        end
    elseif msg:find("^bind") then
        addon:ToggleKeybindMode(false)
    elseif msg:find("^profile") then
        -- Profile names and exported data are case-sensitive
        local args = {}
        for token in original:gmatch("[^%s]+") do
            table.insert(args, token)
        end
        local sub = args[2] and strlower(args[2])
        if sub == "list" then
            if addon.db and addon.db.profiles then
                addon:Print("Profiles: " .. table.concat((function()
                    local names = {}
                    for name in pairs(addon.db.profiles) do
                        table.insert(names, name)
                    end
                    table.sort(names)
                    return names
                end)(), ", "), true)
            end
        elseif sub == "set" and args[3] then
            addon:SetActiveProfile(args[3], true)
        elseif sub == "setglobal" and args[3] then
            addon:SetActiveProfile(args[3], false)
        elseif sub == "new" and args[3] then
            local copyFrom = args[4]
            if addon:CreateProfile(args[3], copyFrom) then
                addon:Print("Profile created: " .. args[3], true)
            else
                addon:Print("Profile already exists: " .. args[3], true)
            end
        elseif sub == "delete" and args[3] then
            if addon:DeleteProfile(args[3]) then
                addon:Print("Profile deleted: " .. args[3], true)
            else
                addon:Print("Unable to delete profile: " .. args[3], true)
            end
        elseif sub == "export" and args[3] then
            local data = addon:ExportProfile(args[3])
            if data then
                addon:Print("Profile export (" .. args[3] .. "):", true)
                print(data)
            end
        elseif sub == "import" and args[3] and args[4] then
            local name = args[3]
            local data = original:match("^%S+%s+%S+%s+%S+%s+(.+)$")
            if addon:ImportProfile(name, data) then
                addon:Print("Profile imported: " .. name, true)
            else
                addon:Print("Profile import failed.", true)
            end
        else
            addon:Print("Profile commands:", true)
            print("  /dcqos profile list")
            print("  /dcqos profile set <name>")
            print("  /dcqos profile setglobal <name>")
            print("  /dcqos profile new <name> [copyFrom]")
            print("  /dcqos profile delete <name>")
            print("  /dcqos profile export <name>")
            print("  /dcqos profile import <name> <data>")
        end
    elseif msg:find("^nav") then
        local navMsg = strtrim(msg:gsub("^nav", "", 1))
        if SlashCmdList["DCQOSNAV"] then
            SlashCmdList["DCQOSNAV"](navMsg)
        else
            addon:Print("Navigation module is not loaded.", true)
        end
    elseif msg:find("^ping") then
        local pingMsg = strtrim(msg:gsub("^ping", "", 1))
        if SlashCmdList["DCQOSPING"] then
            SlashCmdList["DCQOSPING"](pingMsg)
        else
            addon:Print("Ping System module is not loaded.", true)
        end
    elseif msg == "auras" or msg == "auradebug" then
        -- Dump the aura anchor geometry. Every right edge printed should match;
        -- a TempEnchant1 that disagrees with BuffFrame means the buff rows are
        -- being laid out against the temporary-enchant frame again.
        local interfaceModule = addon.modules and addon.modules["Interface"]
        if interfaceModule and interfaceModule.DumpAuraAnchors then
            interfaceModule.DumpAuraAnchors()
        else
            addon:Print("Interface module is not loaded.", true)
        end
    elseif msg == "transport" or msg == "tooltiptransport" or msg == "tooltip" then
        local tooltipsModule = addon.modules and addon.modules["Tooltips"]
        PrintTooltipTransportStatus(tooltipsModule)
    elseif msg == "shapetooltip" or msg == "shapetooltipdebug" then
        local tooltipsModule = addon.modules and addon.modules["Tooltips"]
        PrintShapeshiftTooltipDebug(tooltipsModule)
    elseif msg == "cmpdiag" or msg == "comparediag" then
        -- Diagnose equipped-item comparison: for each equipment slot report the
        -- equipped item and whether its data is available client-side. Slots
        -- where GetItemInfo() returns nil cannot be rendered by the native
        -- SetCompareItem path, which is the suspected cause of missing compares.
        addon:Print("Equipped-item compare diagnostic:", true)
        print(string.format("  native client (GetDCClientCapabilities): %s",
            (type(GetDCClientCapabilities) == "function") and "yes" or "no"))
        print(string.format("  shoppingTooltips on GameTooltip: %s",
            (GameTooltip and GameTooltip.shoppingTooltips) and "yes" or "no"))
        print(string.format("  GameTooltip_ShowCompareItem: %s",
            (type(GameTooltip_ShowCompareItem) == "function") and "yes" or "no"))
        print(string.format("  COMPAREITEMS modifier held now: %s",
            IsModifiedClick("COMPAREITEMS") and "yes" or "no"))
        local slotNames = {
            [1] = "Head", [3] = "Shoulder", [5] = "Chest", [6] = "Waist",
            [7] = "Legs", [8] = "Feet", [9] = "Wrist", [10] = "Hands",
            [11] = "Finger1", [12] = "Finger2", [13] = "Trinket1", [14] = "Trinket2",
            [15] = "Back", [16] = "MainHand", [17] = "OffHand", [18] = "Ranged",
        }
        for slot = 1, 19 do
            local id = GetInventoryItemID and GetInventoryItemID("player", slot) or nil
            local tex = GetInventoryItemTexture("player", slot)
            local link = GetInventoryItemLink("player", slot)
            if id or tex or link then
                local name, _, _, ilvl, _, _, _, _, equipLoc = link and GetItemInfo(link)
                print(string.format("  slot %d (%s): id=%s tex=%s link=%s name=%s loc=%s",
                    slot, slotNames[slot] or "?", tostring(id),
                    tex and "yes" or "no",
                    link and "yes" or "|cffff0000NIL|r",
                    name and tostring(name) or "|cffff0000nil|r",
                    tostring(equipLoc or "?")))
            end
        end

        -- Decisive test: can a shopping tooltip render an equipped "phantom"
        -- item (no client id/link) purely from its slot via SetInventoryItem?
        -- The native item bridge renders asynchronously, so re-check after a
        -- short delay. If NumLines > 0 the slot-based compare fix is viable.
        if ShoppingTooltip1 and ShoppingTooltip1.SetInventoryItem then
            ShoppingTooltip1:SetOwner(UIParent, "ANCHOR_NONE")
            ShoppingTooltip1:SetInventoryItem("player", 16)  -- MainHand
            ShoppingTooltip1:Show()
            addon:DelayedCall(0.5, function()
                local n = ShoppingTooltip1.NumLines and ShoppingTooltip1:NumLines() or 0
                local ft = _G["ShoppingTooltip1TextLeft1"]
                local first = ft and ft.GetText and ft:GetText()
                addon:Print(string.format(
                    "SetInventoryItem(player,16 MainHand) via slot -> NumLines=%d first=%s",
                    n, tostring(first)), true)
                ShoppingTooltip1:Hide()
            end)
        end
    elseif msg == "telemetry" or msg == "diag" or msg == "diagnostics" then
        local tooltipsModule = addon.modules and addon.modules["Tooltips"]
        local snapshot = tooltipsModule and tooltipsModule.GetTelemetrySnapshot and tooltipsModule.GetTelemetrySnapshot()
        if not snapshot then
            addon:Print("Tooltip telemetry is not available.", true)
            return
        end

        addon:Print(string.format("Tooltip telemetry (uptime %.0fs)", snapshot.uptime or 0), true)
        local spell = snapshot.spell or {}
        local upgrade = snapshot.upgrade or {}
        local npc = snapshot.npc or {}

        local spellLine =
            "Spell: sent=" .. tostring(tonumber(spell.requestsSent) or 0)
            .. " fail=" .. tostring(tonumber(spell.requestSendFailures) or 0)
            .. " recv=" .. tostring(tonumber(spell.responsesReceived) or 0)
            .. " ok=" .. tostring(tonumber(spell.responsesSuccess) or 0)
            .. " err=" .. tostring(tonumber(spell.responsesError) or 0)
            .. " noPending=" .. tostring(tonumber(spell.responsesWithoutPending) or 0)
            .. " remapByReq=" .. tostring(tonumber(spell.responsesRemappedByRequestId) or 0)
            .. " ridMismatch=" .. tostring(tonumber(spell.responseRequestIdMismatch) or 0)
            .. " pendingRecoveries=" .. tostring(tonumber(spell.pendingTimeoutRecoveries) or 0)
            .. " renderDisabled=" .. tostring(tonumber(spell.skippedRenderModeDisabled) or 0)
            .. " prefetchRuns=" .. tostring(tonumber(spell.prefetchRuns) or 0)
            .. " prefetchSent=" .. tostring(tonumber(spell.prefetchRequestsSent) or 0)
        addon:Print(spellLine, true)

        local spellClientDescriptionLine =
            "Spell clientDesc: missingExport=" .. tostring(tonumber(spell.clientDescriptionMissingExport) or 0)
            .. " callError=" .. tostring(tonumber(spell.clientDescriptionCallError) or 0)
            .. " nil=" .. tostring(tonumber(spell.clientDescriptionNilReturn) or 0)
            .. " empty=" .. tostring(tonumber(spell.clientDescriptionEmptyBody) or 0)
            .. " placeholderReject=" .. tostring(tonumber(spell.clientDescriptionPlaceholderRejected) or 0)
        addon:Print(spellClientDescriptionLine, true)

        local upgradeLine =
            "Upgrade: sent=" .. tostring(tonumber(upgrade.requestsSent) or 0)
            .. " recv=" .. tostring(tonumber(upgrade.responsesReceived) or 0)
            .. " pendingRecoveries=" .. tostring(tonumber(upgrade.pendingTimeoutRecoveries) or 0)
        addon:Print(upgradeLine, true)

        local npcLine =
            "NPC: sent=" .. tostring(tonumber(npc.requestsSent) or 0)
            .. " recv=" .. tostring(tonumber(npc.responsesReceived) or 0)
            .. " pendingRecoveries=" .. tostring(tonumber(npc.pendingTimeoutRecoveries) or 0)
        addon:Print(npcLine, true)
        PrintShapeshiftTooltipDebug(tooltipsModule)
        PrintTooltipTransportStatus(tooltipsModule)
    elseif msg == "help" then
        addon:Print("Commands:", true)
        print("  |cffffd700/dcqos|r - Open settings panel")
        print("  |cffffd700/dcqos debug|r - Toggle debug mode")
        print("  |cffffd700/dcqos reset|r - Reset all settings to defaults")
        print("  |cffffd700/dcqos edit|r - Toggle unified edit mode")
        print("  |cffffd700/dcqos bind|r - Toggle keybind mode")
        print("  |cffffd700/dcqos nav <x> <y>|r - Set manual navigation waypoint")
        print("  |cffffd700/dcqos nav follow [questLogIndex]|r - Follow selected/indexed quest")
        print("  |cffffd700/dcqos nav clear|r - Clear manual waypoint and followed quest")
        print("  |cffffd700/dcqos ping ...|r - Forward to Ping System (/dcping)")
        print("  |cffffd700/dcping test|r - Show a local on-screen test ping")
        print("  |cffffd700/dcping menu|r - Open ping radial menu (release key/click to confirm)")
        print("  |cffffd700/dcqos telemetry|r - Print tooltip protocol diagnostics")
        print("  |cffffd700/dcqos transport|r - Print native spell-tooltip bridge status")
        print("  |cffffd700/dcqos shapetooltip|r - Print last stance/presence hover")
        print("  |cffffd700/dcqos profile ...|r - Manage profiles")
        print("  |cffffd700/dcqos reload|r - Reload UI")
        print("  |cffffd700/dcqos help|r - Show this help message")
    else
        addon:Print("Unknown command. Type |cffffd700/dcqos help|r for help.", true)
    end
end
