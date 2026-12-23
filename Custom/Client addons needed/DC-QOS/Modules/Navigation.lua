-- ============================================================
-- DC-QoS: Navigation Module
-- ============================================================
-- 3.3.5a-friendly quest navigation marker using QuestPOI data.
-- This emulates retail super-tracked behavior as closely as possible
-- without C_Navigation/C_SuperTrack client APIs.
-- ============================================================

local addon = DCQOS

local Navigation = {
    displayName = "Navigation",
    settingKey = "navigation",
    icon = "Interface\\Icons\\INV_Misc_Map_01",
    defaults = {
        navigation = {
            enabled = true,
            useQuestWatch = true,
            useQuestLogFallback = true,
            followQuestFromTracker = true,
            enableReloadMapRefresh = false,
            reloadMapRefreshMinInterval = 2.0,
            autoSuperTrackWhenIdle = true,
            preferNearestQuest = true,
            showDistance = true,
            distanceUnits = "yards", -- "yards" | "meters" | "auto" (km/mi style scaling)
            showEta = true,
            showWaypointText = true,
            corpseMarker = true,        -- navigate to the corpse while a ghost (GRVY push)
            questHighlightRings = true, -- native selection circles on quest kill targets (WotLKExtensions)
            colorizeArrow = true,
            pulseOnArrival = true,
            playArrivalSound = false,
            markerScale = 1.0,
            showLiveGroupHud = true,
            showLiveGroupMinimap = true,
            liveGroupHudMaxMarkers = 5,
            liveGroupMinimapMaxPins = 8,
            ringRadius = 240,
            distanceScreenScale = 0.45,
            frontArcDegrees = 40,
            inFrontYOffset = 0,
            arrivalDistanceYards = 8,
            autoClearManualOnReach = true,
            clearManualOnQuestSelect = true,
            updateInterval = 0.15,
            manual = {
                active = false,
                mapId = 0,
                x = 0,
                y = 0,
                label = "Waypoint",
            },
        },
    },
}

local state = {
    frame = nil,
    ticker = nil,
    eventFrame = nil,
    elapsed = 0,
    dirty = true,
    target = nil,
    lastDistance = nil,
    questContextMenuFrame = nil,
    reachedMessageAt = 0,
    lastMapSyncAt = 0,
    lastReloadMapAt = 0,
    lastQuestVisualRefreshAt = 0,
    questVisualRefreshScheduled = false,
    lastContextMenuQuestLogIndex = nil,
    lastContextMenuAt = 0,
    lastFollowClickQuestLogIndex = nil,
    lastFollowClickAt = 0,
    lastAutoSuperTrackQuestId = nil,
    lastAutoSuperTrackAt = 0,
    followedQuestLogIndex = nil,
    followedQuestId = nil,
    followedQuestTitle = nil,
    selectionSyncInProgress = false,
    selectionHooksInstalled = false,
    watchFrameHooksInstalled = false,
    poiDisplayHookInstalled = false,
    lastPoiButtonGlobalScanAt = 0,
    questPoiButtons = {},
    questPoiCache = {},
    questPoiLocks = {},
    lastFacing = nil,
    lastDirection = nil,
    lastRelative = nil,
    lastPoiSource = nil,
    lastProjectedRadius = nil,
    lastClamped = nil,
    lastTargetKey = nil,
    lastVisualTargetKey = nil,
    transparentUntil = nil,
    lastNavState = nil,
    lastAlpha = nil,
    lastSampleAt = nil,
    lastSampleDistance = nil,
    speedYardsPerSec = nil,
    etaSeconds = nil,
    arrivalAlertedAt = nil,
    lastProjectionDebugAt = 0,
    lastProjectionDebugKey = nil,
    lastNativeProjectionStatsAt = 0,
    lastNativeProjectionStatsSig = nil,
    retailApiShimInstalled = false,
    retailSuperTrackedContentType = nil,
    retailSuperTrackedContentID = nil,
    retailSuperTrackedTrackableType = nil,
    retailSuperTrackedMapPin = nil,
    retailSuperTrackedMapPinType = nil,
    retailSuperTrackedMapPinTypeID = nil,
    retailSuperTrackedMapPinPoint = nil,
    retailSuperTrackedVignette = nil,
    retailSuperTrackedQuestName = nil,
    lastNavigationPlayerStateMapId = nil,
    lastNavigationPlayerStateX = nil,
    lastNavigationPlayerStateY = nil,
    lastNavigationPlayerStateFacing = nil,
    groupMarkerContainer = nil,
    groupFrames = {},
    minimapPinContainer = nil,
    groupMinimapPins = {},
    liveGroupConfig = {
        hudDefaultCount = 5,
        hudSettingMaxCount = 12,
        minimapDefaultCount = 8,
        minimapSettingMaxCount = 16,
        hudScale = 0.72,
        minimapScale = 0.34,
        minimapPinStackSpacing = 12,
        labelMaxChars = 14,
        labelEdgeMargin = 72,
        labelHorizontalSpacing = 84,
        labelVerticalSpacing = 18,
    },
}

local NAVIGATION_TRACKED_ICON_ATLAS = "Navigation-Tracked-Icon"
local NAVIGATION_TRACKED_ARROW_ATLAS = "Navigation-Tracked-Arrow"
local TEXTURE_ATLAS = "Interface\\AddOns\\DC-QOS\\Textures\\Navigation\\ingamenavigationui"
local ICON_TEXCOORD = { 0.453125, 0.8125, 0.015625, 0.5625 }
local ARROW_TEXCOORD = { 0.015625, 0.359375, 0.5625, 0.84375 }
local ICON_WIDTH = 23
local ICON_HEIGHT = 35
local ARROW_WIDTH = 22
local ARROW_HEIGHT = 18
local ARROW_ANCHOR_Y = 60
local RUN_TRAVEL_SPEED_YARDS_PER_SEC = 7.0
-- Last-resort fallback only: GetMinimapDiameterYards below defers to the shared
-- mapUtils implementation, which is the one that decides indoor vs outdoor.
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
local MINIMAP_PIN_BUCKET_SIZE = 18
local MINIMAP_PIN_EDGE_PADDING = 10
local QUEST_POI_LOCK_MAX_AGE_SEC = 1.25
local QUEST_POI_LOCK_MAX_DRIFT_YARDS = 120

local NAV_STATE_INVALID = 0
local NAV_STATE_OCCLUDED = 1
local NAV_STATE_IN_RANGE = 2
local NAV_STATE_DISABLED = 3
-- Arrival state (retail Enum.NavigationState.InRadius): within the objective
-- radius the marker dims (the tracker line's in-range pulse joins as the
-- arrival cue) but stays clearly visible -- it IS our in-world marker here.
local NAV_STATE_IN_RADIUS = 4

-- Alpha model. NOTE: Ascension fades InRadius to 0.1 and hides beyond 1500yd
-- because their native client draws a separate in-world 3D pin. We have no such
-- pin -- this HUD diamond IS the supertracker -- so those rules made it
-- invisible almost everywhere ("the arrow/diamond is missing"). Retail
-- SuperTrackedFrame semantics instead: visible at any distance, dimmed when
-- occluded/arrived, edge-clamped (never hidden) when off-screen.
local NAV_TARGET_ALPHA_BY_STATE = {
    [NAV_STATE_INVALID] = 0.0,
    [NAV_STATE_OCCLUDED] = 0.6,
    [NAV_STATE_IN_RANGE] = 1.0,
    [NAV_STATE_DISABLED] = 0.0,
    [NAV_STATE_IN_RADIUS] = 0.75,
}

local math_abs = math.abs
local math_atan2 = math.atan2
local math_cos = math.cos
local math_deg = math.deg
local math_floor = math.floor
local math_max = math.max
local math_min = math.min
local math_pi = math.pi
local math_rad = math.rad
local math_sin = math.sin
local math_sqrt = math.sqrt

local function Atan2(y, x)
    if math_atan2 then
        return math_atan2(y, x)
    end

    if x > 0 then
        return math.atan(y / x)
    end
    if x < 0 and y >= 0 then
        return math.atan(y / x) + math_pi
    end
    if x < 0 and y < 0 then
        return math.atan(y / x) - math_pi
    end
    if x == 0 and y > 0 then
        return math_pi * 0.5
    end
    if x == 0 and y < 0 then
        return -math_pi * 0.5
    end

    return 0
end

local mapUtils = addon:GetMapUtils()
local questTrackingUtils = type(addon.GetQuestTrackingUtils) == "function" and addon:GetQuestTrackingUtils() or nil
local NormalizeCoord = mapUtils.NormalizeCoord
local SafeSetMapToCurrentZone = mapUtils.SafeSetMapToCurrentZone
local GetPlayerMapPositionSafe = mapUtils.GetPlayerMapPositionSafe
local ComputeDistanceYards = mapUtils.ComputeDistanceYards
local GetQuestIdFromLogIndex = questTrackingUtils and function(questLogIndex)
    return questTrackingUtils.GetQuestIdFromLogIndex(questLogIndex, { allowQuestLogIndexFallback = true })
end or function(questLogIndex)
    questLogIndex = tonumber(questLogIndex)
    if not questLogIndex or questLogIndex <= 0 then
        return nil
    end

    local questLogApi = rawget(_G, "C_QuestLog")
    if type(questLogApi) == "table" and type(questLogApi.GetQuestIDForQuestLogIndex) == "function" then
        local ok, questId = pcall(questLogApi.GetQuestIDForQuestLogIndex, questLogIndex)
        questId = tonumber(questId)
        if ok and questId and questId > 0 then
            return questId
        end
    end

    if type(C_QuestLog_GetQuestIDForQuestLogIndex) == "function" then
        local questId = tonumber(C_QuestLog_GetQuestIDForQuestLogIndex(questLogIndex))
        if questId and questId > 0 then
            return questId
        end
    end

    if type(GetQuestLink) == "function" then
        local questLink = GetQuestLink(questLogIndex)
        if type(questLink) == "string" then
            local linkQuestId = tonumber(questLink:match("|Hquest:(%d+):"))
            if linkQuestId and linkQuestId > 0 then
                return linkQuestId
            end
        end
    end

    if type(GetQuestLogTitle) ~= "function" then
        return questLogIndex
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

    return questLogIndex
end

local function ResolveNamespacedFn(aliasName)
    if type(aliasName) ~= "string" then
        return nil
    end

    local namespaceName, functionName = aliasName:match("^(C_[%w]+)_(.+)$")
    if not namespaceName or not functionName then
        return nil
    end

    local namespaceTable = rawget(_G, namespaceName)
    if type(namespaceTable) ~= "table" then
        return nil
    end

    local fn = namespaceTable[functionName]
    if type(fn) == "function" then
        return fn
    end

    return nil
end

local function ResolveSuperTrackFn(primaryName, aliasName)
    local fn = primaryName and _G[primaryName] or nil
    if type(fn) == "function" then
        return fn
    end

    fn = aliasName and _G[aliasName] or nil
    if type(fn) == "function" then
        return fn
    end

    fn = ResolveNamespacedFn(aliasName)
    if type(fn) == "function" then
        return fn
    end

    return nil
end

local function ResolveNavigationNativeFn(primaryName, aliasName)
    local fn = primaryName and _G[primaryName] or nil
    if type(fn) == "function" then
        return fn
    end

    fn = aliasName and _G[aliasName] or nil
    if type(fn) == "function" then
        return fn
    end

    return nil
end

local superTrackShim = {
    setQuestId = nil,
    getQuestId = nil,
    setWaypoint = nil,
    getWaypoint = nil,
    getNextWaypoint = nil,
    clearWaypoint = nil,
    clearAll = nil,
    isTrackingAnything = nil,
    setUserWaypointTracked = nil,
    isUserWaypointTracked = nil,
    getItemName = nil,
    setQuestName = nil,
}

local mapWaypointShim = {
    canSetWaypointOnMap = nil,
    setUserWaypoint = nil,
    getUserWaypoint = nil,
    getUserWaypointForMap = nil,
    hasUserWaypoint = nil,
    clearUserWaypoint = nil,
}

local function ResolveSuperTrackShim()
    superTrackShim.setQuestId = ResolveSuperTrackFn("SetSuperTrackedQuestID", "C_SuperTrack_SetSuperTrackedQuestID")
    superTrackShim.getQuestId = ResolveSuperTrackFn("GetSuperTrackedQuestID", "C_SuperTrack_GetSuperTrackedQuestID")
    superTrackShim.setWaypoint = ResolveSuperTrackFn("SetSuperTrackedQuestWaypointForMap", "C_SuperTrack_SetSuperTrackedQuestWaypointForMap")
    superTrackShim.getWaypoint = ResolveSuperTrackFn("GetSuperTrackedQuestWaypointForMap", "C_SuperTrack_GetSuperTrackedQuestWaypointForMap")
    superTrackShim.getNextWaypoint = ResolveSuperTrackFn("GetNextWaypointForMap", "C_SuperTrack_GetNextWaypointForMap")
    superTrackShim.clearWaypoint = ResolveSuperTrackFn("ClearSuperTrackedQuestWaypoint", "C_SuperTrack_ClearSuperTrackedQuestWaypoint")
    superTrackShim.clearAll = ResolveSuperTrackFn("ClearAllSuperTracked", "C_SuperTrack_ClearAllSuperTracked")
    superTrackShim.isTrackingAnything = ResolveSuperTrackFn("IsSuperTrackingAnything", "C_SuperTrack_IsSuperTrackingAnything")
    superTrackShim.setUserWaypointTracked = ResolveSuperTrackFn("SetSuperTrackedUserWaypoint", "C_SuperTrack_SetSuperTrackedUserWaypoint")
    superTrackShim.isUserWaypointTracked = ResolveSuperTrackFn("IsSuperTrackingUserWaypoint", "C_SuperTrack_IsSuperTrackingUserWaypoint")
    superTrackShim.getItemName = ResolveSuperTrackFn("GetSuperTrackedItemName", "C_SuperTrack_GetSuperTrackedItemName")
    superTrackShim.setQuestName = ResolveSuperTrackFn("SetSuperTrackedQuestName", "C_SuperTrack_SetSuperTrackedQuestName")
end

local function ResolveMapWaypointShim()
    mapWaypointShim.canSetWaypointOnMap = ResolveSuperTrackFn("CanSetUserWaypointOnMap", "C_Map_CanSetUserWaypointOnMap")
    mapWaypointShim.setUserWaypoint = ResolveSuperTrackFn("SetUserWaypoint", "C_Map_SetUserWaypoint")
    mapWaypointShim.getUserWaypoint = ResolveSuperTrackFn("GetUserWaypoint", "C_Map_GetUserWaypoint")
    mapWaypointShim.getUserWaypointForMap = ResolveSuperTrackFn("GetUserWaypointPositionForMap", "C_Map_GetUserWaypointPositionForMap")
    mapWaypointShim.hasUserWaypoint = ResolveSuperTrackFn("HasUserWaypoint", "C_Map_HasUserWaypoint")
    mapWaypointShim.clearUserWaypoint = ResolveSuperTrackFn("ClearUserWaypoint", "C_Map_ClearUserWaypoint")
end

local function ShimCanSetUserWaypointOnMap(mapId)
    ResolveMapWaypointShim()

    mapId = tonumber(mapId)
    if not mapId or mapId <= 0 then
        return false
    end

    if mapWaypointShim.canSetWaypointOnMap then
        local ok, canSet = pcall(mapWaypointShim.canSetWaypointOnMap, mapId)
        if ok then
            return canSet == true
        end
    end

    return true
end

local function ShimSetUserWaypoint(mapId, x, y)
    ResolveMapWaypointShim()

    if not mapWaypointShim.setUserWaypoint then
        return false
    end

    mapId = tonumber(mapId)
    x = NormalizeCoord(x)
    y = NormalizeCoord(y)
    if not mapId or mapId <= 0 or not x or not y then
        return false
    end

    if not ShimCanSetUserWaypointOnMap(mapId) then
        return false
    end

    local ok = pcall(mapWaypointShim.setUserWaypoint, mapId, x, y)
    return ok == true
end

local function ShimGetUserWaypoint()
    ResolveMapWaypointShim()

    if not mapWaypointShim.getUserWaypoint then
        return nil, nil, nil
    end

    local ok, mapId, x, y = pcall(mapWaypointShim.getUserWaypoint)
    if not ok then
        return nil, nil, nil
    end

    mapId = tonumber(mapId)
    x = NormalizeCoord(x)
    y = NormalizeCoord(y)
    if not mapId or mapId <= 0 or not x or not y then
        return nil, nil, nil
    end

    return mapId, x, y
end

local function ShimGetUserWaypointPositionForMap(mapId)
    ResolveMapWaypointShim()

    mapId = tonumber(mapId)
    if not mapId or mapId <= 0 then
        return nil, nil
    end

    if mapWaypointShim.getUserWaypointForMap then
        local ok, x, y = pcall(mapWaypointShim.getUserWaypointForMap, mapId)
        if ok then
            x = NormalizeCoord(x)
            y = NormalizeCoord(y)
            if x and y then
                return x, y
            end
        end
    end

    local storedMapId, storedX, storedY = ShimGetUserWaypoint()
    if storedMapId and storedMapId == mapId then
        return storedX, storedY
    end

    return nil, nil
end

local function ShimHasUserWaypoint()
    ResolveMapWaypointShim()

    if mapWaypointShim.hasUserWaypoint then
        local ok, hasWaypoint = pcall(mapWaypointShim.hasUserWaypoint)
        if ok then
            return hasWaypoint == true
        end
    end

    local mapId, x, y = ShimGetUserWaypoint()
    return mapId ~= nil and x ~= nil and y ~= nil
end

local function ShimClearUserWaypoint()
    ResolveMapWaypointShim()

    if not mapWaypointShim.clearUserWaypoint then
        return false
    end

    local ok = pcall(mapWaypointShim.clearUserWaypoint)
    return ok == true
end

local function ShimGetSuperTrackedQuestID()
    ResolveSuperTrackShim()

    if not superTrackShim.getQuestId then
        return nil
    end

    local ok, questId = pcall(superTrackShim.getQuestId)
    if not ok then
        return nil
    end

    questId = tonumber(questId)
    if questId and questId > 0 then
        return questId
    end

    return nil
end

local function ShimSetSuperTrackedQuestID(questId)
    ResolveSuperTrackShim()

    if not superTrackShim.setQuestId then
        return false
    end

    questId = tonumber(questId) or 0
    local ok = pcall(superTrackShim.setQuestId, questId)
    if not ok then
        return false
    end

    if questId <= 0 and superTrackShim.clearWaypoint then
        pcall(superTrackShim.clearWaypoint)
    end

    -- 3.3.5a fires no SUPER_TRACKING_CHANGED event, so broadcast the change so the
    -- quest log / objective tracker / world map re-highlight the tracked quest.
    if questId ~= state.lastBroadcastSuperTrackId then
        state.lastBroadcastSuperTrackId = questId
        if type(addon.NotifyQuestTrackingChanged) == "function" then
            addon:NotifyQuestTrackingChanged()
        end
    end

    return true
end

local function ShimSetSuperTrackedQuestName(name)
    ResolveSuperTrackShim()

    if not superTrackShim.setQuestName then
        return false
    end

    local ok = pcall(superTrackShim.setQuestName, name)
    return ok == true
end

local function ShimClearAllSuperTracked()
    ResolveSuperTrackShim()

    if superTrackShim.clearAll then
        local ok = pcall(superTrackShim.clearAll)
        if ok then
            return true
        end
    end

    local anyCleared = false
    if superTrackShim.setQuestId then
        pcall(superTrackShim.setQuestId, 0)
        anyCleared = true
    end
    if superTrackShim.clearWaypoint then
        pcall(superTrackShim.clearWaypoint)
        anyCleared = true
    end

    local userWaypointToggle = ResolveSuperTrackFn("SetSuperTrackedUserWaypoint", "C_SuperTrack_SetSuperTrackedUserWaypoint")
    if userWaypointToggle then
        pcall(userWaypointToggle, false)
        anyCleared = true
    end

    return anyCleared
end

local function ShimSetSuperTrackedUserWaypoint(enabled)
    ResolveSuperTrackShim()

    if not superTrackShim.setUserWaypointTracked then
        return false
    end

    local ok = pcall(superTrackShim.setUserWaypointTracked, enabled == true)
    return ok == true
end

local function ShimIsSuperTrackingUserWaypoint()
    ResolveSuperTrackShim()

    if not superTrackShim.isUserWaypointTracked then
        return false
    end

    local ok, tracked = pcall(superTrackShim.isUserWaypointTracked)
    if not ok then
        return false
    end

    return tracked == true
end

local function ShimIsSuperTrackingAnything()
    ResolveSuperTrackShim()

    if superTrackShim.isTrackingAnything then
        local ok, tracked = pcall(superTrackShim.isTrackingAnything)
        if ok then
            return tracked == true
        end
    end

    if ShimGetSuperTrackedQuestID() then
        return true
    end

    if ShimIsSuperTrackingUserWaypoint() then
        return true
    end

    return false
end

local function ShimGetSuperTrackedItemName()
    ResolveSuperTrackShim()

    if not superTrackShim.getItemName then
        return nil, nil
    end

    local ok, name, description = pcall(superTrackShim.getItemName)
    if not ok or type(name) ~= "string" or name == "" then
        return nil, nil
    end

    if type(description) ~= "string" or description == "" then
        description = nil
    end

    return name, description
end

-- Waypoint coordinates may legitimately fall outside [0,1] when navigating to an
-- objective on another map (cross-zone): the value is the target expressed in the
-- player's current-map space. NormalizeCoord would corrupt those (it treats >1 as
-- a 0-100 percentage), so waypoint plumbing uses this raw finite validator instead.
local function SanitizeWaypointCoord(value)
    value = tonumber(value)
    if not value or value ~= value or value == math.huge or value == -math.huge then
        return nil
    end
    return value
end

local function ShimSetSuperTrackedQuestWaypointForMap(mapId, x, y)
    ResolveSuperTrackShim()

    if not superTrackShim.setWaypoint then
        return false
    end

    mapId = tonumber(mapId)
    x = SanitizeWaypointCoord(x)
    y = SanitizeWaypointCoord(y)
    if not mapId or mapId <= 0 or not x or not y then
        return false
    end

    local ok = pcall(superTrackShim.setWaypoint, mapId, x, y)
    return ok == true
end

local function ShimGetSuperTrackedQuestWaypointForMap(mapId)
    ResolveSuperTrackShim()

    if not superTrackShim.getWaypoint then
        return nil, nil
    end

    mapId = tonumber(mapId)
    if not mapId or mapId <= 0 then
        return nil, nil
    end

    local ok, x, y = pcall(superTrackShim.getWaypoint, mapId)
    if not ok then
        return nil, nil
    end

    x = SanitizeWaypointCoord(x)
    y = SanitizeWaypointCoord(y)
    if not x or not y then
        return nil, nil
    end

    return x, y
end

local function ShimGetNextWaypointForMap(mapId)
    ResolveSuperTrackShim()

    if not superTrackShim.getNextWaypoint then
        return nil, nil, nil
    end

    mapId = tonumber(mapId)
    if not mapId or mapId <= 0 then
        return nil, nil, nil
    end

    local ok, x, y, text = pcall(superTrackShim.getNextWaypoint, mapId)
    if not ok then
        return nil, nil, nil
    end

    x = NormalizeCoord(x)
    y = NormalizeCoord(y)
    if not x or not y then
        return nil, nil, nil
    end

    if type(text) ~= "string" or text == "" then
        text = nil
    end

    return x, y, text
end

local function ShimGetQuestUiMapID(questId)
    if type(GetQuestUiMapID) ~= "function" then
        return nil
    end

    questId = tonumber(questId)
    if not questId or questId <= 0 then
        return nil
    end

    local ok, mapId = pcall(GetQuestUiMapID, questId)
    mapId = tonumber(mapId)
    if ok and mapId and mapId > 0 then
        return mapId
    end

    return nil
end

local function ShimGetQuestsOnMap(mapId)
    mapId = tonumber(mapId)
    if not mapId or mapId <= 0 then
        return nil
    end

    if C_QuestLog and type(C_QuestLog.GetQuestsOnMap) == "function" then
        local ok, quests = pcall(C_QuestLog.GetQuestsOnMap, mapId)
        if ok and type(quests) == "table" then
            return quests
        end
    end

    if type(GetQuestsOnMap) == "function" then
        local ok, questId, x, y = pcall(GetQuestsOnMap, mapId)
        questId = tonumber(questId)
        x = NormalizeCoord(x)
        y = NormalizeCoord(y)
        if ok and questId and questId > 0 and x and y then
            return {
                {
                    questID = questId,
                    x = x,
                    y = y,
                }
            }
        end
    end

    return nil
end

local function NormalizeRadians(a)
    while a > math_pi do
        a = a - (2 * math_pi)
    end
    while a < -math_pi do
        a = a + (2 * math_pi)
    end
    return a
end

local function ColorGradient(perc, ...)
    if perc <= 0 then
        return select(1, ...), select(2, ...), select(3, ...)
    end

    local num = select("#", ...)
    if perc >= 1 then
        return select(num - 2, ...), select(num - 1, ...), select(num, ...)
    end

    num = num / 3

    local segment, relperc = math.modf(perc * (num - 1))
    local r1, g1, b1 = select((segment * 3) + 1, ...), select((segment * 3) + 2, ...), select((segment * 3) + 3, ...)
    local r2, g2, b2 = select((segment * 3) + 4, ...), select((segment * 3) + 5, ...), select((segment * 3) + 6, ...)

    if not r2 or not g2 or not b2 then
        return r1, g1, b1
    end

    return r1 + (r2 - r1) * relperc,
        g1 + (g2 - g1) * relperc,
        b1 + (b2 - b1) * relperc
end

local function GetHeadingColor(relative)
    local perc = math_abs((math_pi - math_abs(relative or 0)) / math_pi)
    if perc > 1 then
        perc = 2 - perc
    end
    return ColorGradient(perc, 1, 0, 0, 1, 1, 0, 0, 1, 0)
end

local function LerpNumber(current, target, t)
    if current == nil then
        return target
    end
    return current + (target - current) * t
end

local function GetBlizzlikeEllipseRadii(settings)
    -- SCREEN-EDGE clamp ellipse (retail SuperTrackedFrame semantics). The old
    -- 500x200 base was a small ring around screen CENTER -- i.e. around the
    -- player -- so even correctly projected on-screen targets got dragged onto
    -- it and slid around as the camera turned (the "diamond rotating around the
    -- player" bug). The clamp boundary must hug the actual screen edges: real
    -- projections inside it pass through UNCLAMPED and pin to the objective;
    -- only genuinely off-screen targets ride the edge.
    local majorAxis, minorAxis = 500, 200
    if UIParent and type(UIParent.GetWidth) == "function" and type(UIParent.GetHeight) == "function" then
        local uiWidth = UIParent:GetWidth() or 0
        local uiHeight = UIParent:GetHeight() or 0
        if uiWidth > 0 and uiHeight > 0 then
            majorAxis = math_max(200, (uiWidth * 0.5) - 64)
            minorAxis = math_max(140, (uiHeight * 0.5) - 96)
        end
    end
    return majorAxis, minorAxis
end

local function ClampPointToEllipse(x, y, majorAxis, minorAxis)
    if not x or not y or not majorAxis or not minorAxis or majorAxis <= 0 or minorAxis <= 0 then
        return x, y, false
    end

    local majorSquared = majorAxis * majorAxis
    local minorSquared = minorAxis * minorAxis
    local outside = ((x * x) / majorSquared) + ((y * y) / minorSquared) > 1

    if not outside then
        return x, y, false
    end

    local denominator = math_sqrt((majorSquared * y * y) + (minorSquared * x * x))
    if denominator == 0 then
        return x, y, false
    end

    local ratio = (majorAxis * minorAxis) / denominator
    return x * ratio, y * ratio, true
end

local function GetEmulatedNavigationAlpha(frame, navState, isClamped, now)
    local targetAlpha = NAV_TARGET_ALPHA_BY_STATE[navState] or 0
    -- The clamped (edge-indicator) boost applies only to steerable states; it must
    -- never resurrect a hidden marker (Invalid / too far) or an arrival-faded one.
    if isClamped and (navState == NAV_STATE_OCCLUDED or navState == NAV_STATE_IN_RANGE) then
        targetAlpha = 1
    end

    -- Retail/Ascension SuperTracker: fade to half when the mouse is over the
    -- marker so it never obscures what the player is pointing at.
    if targetAlpha > 0 and frame and type(frame.IsMouseOver) == "function" then
        local overOk, isOver = pcall(frame.IsMouseOver, frame)
        if overOk and isOver then
            targetAlpha = targetAlpha * 0.5
        end
    end

    if state.transparentUntil and state.transparentUntil > now then
        targetAlpha = 0
    else
        state.transparentUntil = nil
    end

    local currentAlpha = (frame and type(frame.GetAlpha) == "function") and (frame:GetAlpha() or 0) or 0
    -- 0.4 per ~0.15s tick reaches the target alpha in a few ticks. The old 0.1
    -- factor took ~4 seconds -- combined with the transparency reset on every
    -- target switch, the marker spent most of its life mid-fade (invisible).
    return LerpNumber(currentAlpha, targetAlpha, 0.4)
end

local function GetNavStateName(navState)
    if navState == NAV_STATE_INVALID then
        return "invalid"
    elseif navState == NAV_STATE_OCCLUDED then
        return "occluded"
    elseif navState == NAV_STATE_IN_RANGE then
        return "in-range"
    elseif navState == NAV_STATE_DISABLED then
        return "disabled"
    elseif navState == NAV_STATE_IN_RADIUS then
        return "in-radius"
    end

    return tostring(navState or "n/a")
end

local function IsNavigationDebugOn()
    local comm = addon.settings and addon.settings.communication
    return comm ~= nil and comm.debugMode and true or false
end

local function DebugNavigationProjection(message, force, dedupeKey)
    if not IsNavigationDebugOn() then
        return
    end

    local now = GetTime() or 0
    if not force and dedupeKey and dedupeKey == state.lastProjectionDebugKey and (now - (state.lastProjectionDebugAt or 0)) < 1.0 then
        return
    end

    if not force and (now - (state.lastProjectionDebugAt or 0)) < 0.35 then
        return
    end

    state.lastProjectionDebugAt = now
    state.lastProjectionDebugKey = dedupeKey

    addon:Debug("Navigation projection: " .. tostring(message))
end

local function DebugNativeProjectionStats()
    if type(state.nativeNavigationGetProjectionDebugStats) ~= "function" then
        return
    end

    if not IsNavigationDebugOn() then
        return
    end

    local now = GetTime() or 0
    if (now - (state.lastNativeProjectionStatsAt or 0)) < 2.0 then
        return
    end

    local ok,
        callCount,
        attempts,
        success,
        fallback,
        failNoEffectiveMap,
        failNoTarget,
        failNoPlayerMovement,
        failPlayerMapTranslate,
        failMapToWorld,
        failWorldToScreen = pcall(state.nativeNavigationGetProjectionDebugStats)

    if not ok then
        return
    end

    callCount = tonumber(callCount) or 0
    attempts = tonumber(attempts) or 0
    success = tonumber(success) or 0
    fallback = tonumber(fallback) or 0
    failNoEffectiveMap = tonumber(failNoEffectiveMap) or 0
    failNoTarget = tonumber(failNoTarget) or 0
    failNoPlayerMovement = tonumber(failNoPlayerMovement) or 0
    failPlayerMapTranslate = tonumber(failPlayerMapTranslate) or 0
    failMapToWorld = tonumber(failMapToWorld) or 0
    failWorldToScreen = tonumber(failWorldToScreen) or 0

    local sig = table.concat({
        callCount,
        attempts,
        success,
        fallback,
        failNoEffectiveMap,
        failNoTarget,
        failNoPlayerMovement,
        failPlayerMapTranslate,
        failMapToWorld,
        failWorldToScreen,
    }, ":")

    if sig == state.lastNativeProjectionStatsSig then
        return
    end

    state.lastNativeProjectionStatsSig = sig
    state.lastNativeProjectionStatsAt = now

    DebugNavigationProjection(
        string.format(
            "native-stats calls=%d attempts=%d success=%d fallback=%d fail={noMap:%d noTarget:%d noPlayer:%d playerMap:%d mapToWorld:%d worldToScreen:%d}",
            callCount,
            attempts,
            success,
            fallback,
            failNoEffectiveMap,
            failNoTarget,
            failNoPlayerMovement,
            failPlayerMapTranslate,
            failMapToWorld,
            failWorldToScreen
        ),
        true,
        "native-stats"
    )
end

local IsGroupNavigationTrackableType

local function BuildTargetKey(target)
    if not target then
        return nil
    end

    return string.format(
        "%s:%s:%.4f:%.4f",
        tostring(target.source or "unknown"),
        tostring(target.questId or target.title or "none"),
        tonumber(target.x) or 0,
        tonumber(target.y) or 0
    )
end

local function GetTrackedLiveGroupContentId()
    if not IsGroupNavigationTrackableType(state.retailSuperTrackedTrackableType) then
        return nil
    end

    local contentId = state.retailSuperTrackedContentID
    if type(contentId) ~= "string" or contentId == "" then
        return nil
    end

    return string.lower(contentId)
end

local function IsTrackedLiveGroupTarget(target)
    if type(target) ~= "table" then
        return false
    end

    local trackedContentId = GetTrackedLiveGroupContentId()
    if not trackedContentId then
        return false
    end

    local guid = type(target.guid) == "string" and string.lower(target.guid) or nil
    local unitToken = type(target.unitToken) == "string" and string.lower(target.unitToken) or nil
    return trackedContentId == guid or trackedContentId == unitToken
end

local function IsLiveGroupMarkerLayerActive()
    return GetTrackedLiveGroupContentId() ~= nil
end

function Navigation._ShouldShowLiveGroupHudMarkers(settings)
    return type(settings) ~= "table" or settings.showLiveGroupHud ~= false
end

function Navigation._ShouldShowLiveGroupMinimapPins(settings)
    return type(settings) ~= "table" or settings.showLiveGroupMinimap ~= false
end

function Navigation._GetLiveGroupHudMarkerLimit(settings)
    local value = tonumber(settings and settings.liveGroupHudMaxMarkers)
    value = value and math_floor(value + 0.5) or state.liveGroupConfig.hudDefaultCount
    if value < 1 then
        return 1
    end
    if value > state.liveGroupConfig.hudSettingMaxCount then
        return state.liveGroupConfig.hudSettingMaxCount
    end
    return value
end

function Navigation._GetLiveGroupMinimapPinLimit(settings)
    local value = tonumber(settings and settings.liveGroupMinimapMaxPins)
    value = value and math_floor(value + 0.5) or state.liveGroupConfig.minimapDefaultCount
    if value < 1 then
        return 1
    end
    if value > state.liveGroupConfig.minimapSettingMaxCount then
        return state.liveGroupConfig.minimapSettingMaxCount
    end
    return value
end

function Navigation._TrimLiveGroupTargets(targets, maxCount)
    local trimmed = {}
    if type(targets) ~= "table" then
        return trimmed
    end

    maxCount = tonumber(maxCount)
    if not maxCount or maxCount <= 0 then
        for index = 1, #targets do
            trimmed[index] = targets[index]
        end
        return trimmed
    end

    local limit = math_min(#targets, maxCount)
    for index = 1, limit do
        trimmed[index] = targets[index]
    end

    return trimmed
end

function Navigation._TruncateGroupMarkerLabel(text)
    if type(text) ~= "string" or text == "" then
        return nil
    end

    text = string.gsub(text, "^%s+", "")
    text = string.gsub(text, "%s+$", "")
    text = string.gsub(text, "%s+", " ")
    if text == "" then
        return nil
    end

    if string.len(text) <= state.liveGroupConfig.labelMaxChars then
        return text
    end

    return string.sub(text, 1, state.liveGroupConfig.labelMaxChars - 3) .. "..."
end

function Navigation._DistributeLiveGroupMinimapPins(pins, radiusPx)
    if type(pins) ~= "table" or #pins <= 1 then
        return
    end

    local buckets = {}
    for index = 1, #pins do
        local pin = pins[index]
        local pixelX = tonumber(pin and pin.pixelX) or 0
        local pixelY = tonumber(pin and pin.pixelY) or 0
        local bucketX = math_floor((pixelX + radiusPx) / MINIMAP_PIN_BUCKET_SIZE)
        local bucketY = math_floor((pixelY + radiusPx) / MINIMAP_PIN_BUCKET_SIZE)
        local bucketKey = tostring(bucketX) .. ":" .. tostring(bucketY)
        local bucket = buckets[bucketKey]
        if not bucket then
            bucket = {}
            buckets[bucketKey] = bucket
        end

        table.insert(bucket, pin)
    end

    local maxRadius = math_max(0, radiusPx - 3)
    for _, bucket in pairs(buckets) do
        if #bucket > 1 then
            table.sort(bucket, function(left, right)
                local leftDistance = tonumber(left and left.distanceYards) or math.huge
                local rightDistance = tonumber(right and right.distanceYards) or math.huge
                if leftDistance ~= rightDistance then
                    return leftDistance < rightDistance
                end

                return tostring(left and left.unitToken or "") < tostring(right and right.unitToken or "")
            end)

            local baseX = 0
            local baseY = 0
            for index = 1, #bucket do
                baseX = baseX + (tonumber(bucket[index].pixelX) or 0)
                baseY = baseY + (tonumber(bucket[index].pixelY) or 0)
            end

            baseX = baseX / #bucket
            baseY = baseY / #bucket

            local tangentAngle = Atan2(baseX, baseY) + (math_pi * 0.5)
            local centerIndex = (#bucket + 1) * 0.5
            for index = 1, #bucket do
                local pin = bucket[index]
                local tangentOffset = (index - centerIndex) * state.liveGroupConfig.minimapPinStackSpacing
                local spreadX = baseX + (math_sin(tangentAngle) * tangentOffset)
                local spreadY = baseY + (math_cos(tangentAngle) * tangentOffset)
                local spreadLength = math_sqrt((spreadX * spreadX) + (spreadY * spreadY))
                if spreadLength > 0 and spreadLength > maxRadius then
                    local scale = maxRadius / spreadLength
                    spreadX = spreadX * scale
                    spreadY = spreadY * scale
                end

                pin.pixelX = spreadX
                pin.pixelY = spreadY
            end
        end
    end
end

function Navigation._ShouldShowLiveGroupHudLabel(screenX, screenY, labelAnchors)
    local rootFrame = rawget(_G, "UIParent")
    local halfWidth = rootFrame and rootFrame.GetWidth and ((rootFrame:GetWidth() or 0) * 0.5) or 0
    local halfHeight = rootFrame and rootFrame.GetHeight and ((rootFrame:GetHeight() or 0) * 0.5) or 0

    if halfWidth > 0 and math_abs(screenX or 0) > (halfWidth - state.liveGroupConfig.labelEdgeMargin) then
        return false
    end

    if halfHeight > 0 and math_abs(screenY or 0) > (halfHeight - state.liveGroupConfig.labelEdgeMargin) then
        return false
    end

    for index = 1, #labelAnchors do
        local anchor = labelAnchors[index]
        if math_abs((anchor.x or 0) - (screenX or 0)) < state.liveGroupConfig.labelHorizontalSpacing
            and math_abs((anchor.y or 0) - (screenY or 0)) < state.liveGroupConfig.labelVerticalSpacing then
            return false
        end
    end

    table.insert(labelAnchors, {
        x = screenX or 0,
        y = screenY or 0,
    })

    return true
end

local function ResetTravelMetrics()
    state.lastSampleAt = nil
    state.lastSampleDistance = nil
    state.speedYardsPerSec = nil
    state.etaSeconds = nil
end

local function UpdateTravelMetrics(distanceYards, targetKey)
    if state.lastTargetKey ~= targetKey then
        state.lastTargetKey = targetKey
        ResetTravelMetrics()
    end

    if not distanceYards then
        state.speedYardsPerSec = nil
        state.etaSeconds = nil
        return nil, nil
    end

    -- Use a fixed running-speed estimate so ETA remains stable even while idle.
    state.speedYardsPerSec = RUN_TRAVEL_SPEED_YARDS_PER_SEC
    if state.speedYardsPerSec and state.speedYardsPerSec > 0 then
        state.etaSeconds = distanceYards / state.speedYardsPerSec
    else
        state.etaSeconds = nil
    end

    if state.etaSeconds and (state.etaSeconds ~= state.etaSeconds or state.etaSeconds == math.huge or state.etaSeconds < 0) then
        state.etaSeconds = nil
    end

    state.lastSampleAt = nil
    state.lastSampleDistance = nil

    return state.speedYardsPerSec, state.etaSeconds
end

-- Distance readout honoring settings.navigation.distanceUnits:
--   "yards"  -> "128 yd"
--   "meters" -> "117 m" / "1.2 km"   (1 yd = 0.9144 m)
--   "auto"   -> yards under 1000, "1.2k yd" above
local function FormatDistance(distanceYards)
    local units = addon.settings.navigation.distanceUnits or "yards"

    if units == "meters" then
        local meters = distanceYards * 0.9144
        if meters >= 1000 then
            return string.format("%.1f km", meters / 1000)
        end
        return string.format("%d m", math_floor(meters + 0.5))
    end

    if units == "auto" and distanceYards >= 1000 then
        return string.format("%.1fk yd", distanceYards / 1000)
    end

    return string.format("%d yd", math_floor(distanceYards + 0.5))
end

local function FormatEta(seconds)
    if not seconds or seconds ~= seconds or seconds == math.huge or seconds < 1 then
        return nil
    end

    local total = math_floor(seconds + 0.5)
    local mins = math_floor(total / 60)
    local secs = total % 60

    if mins >= 60 then
        local hours = math_floor(mins / 60)
        mins = mins % 60
        return string.format("%dh %02dm ETA", hours, mins)
    end

    return string.format("%d:%02d ETA", mins, secs)
end

local function TrySetTrackedIconAtlas(texture)
    if not texture or type(texture.SetAtlas) ~= "function" then
        return false
    end

    local ok = pcall(texture.SetAtlas, texture, NAVIGATION_TRACKED_ICON_ATLAS, true)
    return ok == true
end

local function TrySetTrackedArrowAtlas(texture)
    if not texture or type(texture.SetAtlas) ~= "function" then
        return false
    end

    local ok = pcall(texture.SetAtlas, texture, NAVIGATION_TRACKED_ARROW_ATLAS, true)
    return ok == true
end

local function ComputeRelativeHeading(facing, playerX, playerY, targetX, targetY, dxYards, dyYards)
    local dx = dxYards
    local dy = dyYards

    -- Fallback to normalized map deltas when yard deltas are unavailable.
    if type(dx) ~= "number" or type(dy) ~= "number" then
        dx = (targetX or 0) - (playerX or 0)
        dy = (targetY or 0) - (playerY or 0)
    end

    -- Map Y increases toward south in WoW map-space, so invert dy to keep
    -- heading aligned with on-screen POI direction.
    local direction = Atan2(-dx, -dy)
    if direction > 0 then
        direction = (2 * math_pi) - direction
    else
        direction = -direction
    end

    -- `direction` is CLOCKWISE from north (callers feed it to sin/cos as
    -- x = sin, y = cos), while GetPlayerFacing grows COUNTER-clockwise
    -- (north = 0, west = +pi/2). Rotating into the facing-up frame is therefore
    -- an addition -- subtracting mirrors the bearing across the facing axis.
    local relative = NormalizeRadians(direction + (facing or 0))
    return direction, relative
end

local function MaybeReloadMapForNavigation(force)
    local settings = addon.settings and addon.settings.navigation
    if not settings or not settings.enableReloadMapRefresh then
        return false
    end
    if type(ReloadMap) ~= "function" then
        return false
    end
    if type(InCombatLockdown) == "function" and InCombatLockdown() then
        return false
    end

    local minInterval = tonumber(settings.reloadMapRefreshMinInterval) or 2.0
    if minInterval < 0.25 then
        minInterval = 0.25
    end

    local requiredInterval = minInterval
    if force then
        requiredInterval = math_min(minInterval, 0.5)
    end

    local now = GetTime() or 0
    if (now - (state.lastReloadMapAt or 0)) < requiredInterval then
        return false
    end

    local ok = pcall(ReloadMap)
    if not ok then
        return false
    end

    state.lastReloadMapAt = now
    return true
end

local function MaybeSyncCurrentZoneMap(force)
    local now = GetTime() or 0
    if not force and (now - (state.lastMapSyncAt or 0)) < 0.75 then
        return
    end

    SafeSetMapToCurrentZone()
    if force then
        MaybeReloadMapForNavigation(true)
    end
    state.lastMapSyncAt = now
end

local function GetRecurringQuestType(questId, title)
    local lookup = addon and addon.QuestRecurringLookup or nil
    if not lookup or type(lookup.Resolve) ~= "function" then
        return nil
    end

    local recurrenceType = lookup.Resolve(questId, title)
    if recurrenceType == "daily" or recurrenceType == "weekly" then
        return recurrenceType
    end

    return nil
end

local function ParseQuestPoiCoords(...)
    local function ReadPair(xRaw, yRaw, allowSmallIntegerX)
        local x = NormalizeCoord(xRaw)
        local y = NormalizeCoord(yRaw)
        if not x or not y then
            return nil, nil
        end

        if not allowSmallIntegerX
            and type(xRaw) == "number"
            and xRaw >= 1
            and xRaw <= 12
            and xRaw == math_floor(xRaw) then
            return nil, nil
        end

        return x, y
    end

    local x, y = ReadPair(select(2, ...), select(3, ...), true)
    if x and y then
        return x, y
    end

    x, y = ReadPair(select(3, ...), select(4, ...), true)
    if x and y then
        return x, y
    end

    x, y = ReadPair(select(4, ...), select(5, ...), true)
    if x and y then
        return x, y
    end

    x, y = ReadPair(select(1, ...), select(2, ...), false)
    if x and y then
        return x, y
    end

    return nil, nil
end

local QUEST_POI_BOUNDARY_CONTAINER_KEYS = {
    "points",
    "boundary",
    "boundaryPoints",
    "polygon",
    "polygonPoints",
    "vertices",
    "vertexes",
    "areaPoints",
    "questPoiPoints",
    "poiPoints",
}

local function IsQuestPoiBoundaryPointTable(value)
    return type(value) == "table"
        and ((type(value.x) == "number" and type(value.y) == "number")
            or (type(value[1]) == "number" and type(value[2]) == "number"))
end

local function ParseQuestPoiBoundaryPoints(...)
    local collected = {}
    local keys = {}

    local function AddPoint(xRaw, yRaw, mapIdRaw, source, groupKey)
        local x = NormalizeCoord(xRaw)
        local y = NormalizeCoord(yRaw)
        if not x or not y then
            return
        end

        local mapId = tonumber(mapIdRaw)
        if mapId and mapId <= 0 then
            mapId = nil
        end

        groupKey = tostring(groupKey or source or "root")

        local key = string.format("%s:%s:%.4f:%.4f", tostring(mapId or "n/a"), groupKey, x, y)
        if keys[key] then
            return
        end

        keys[key] = true
        table.insert(collected, {
            x = x,
            y = y,
            mapId = mapId,
            source = source,
            groupKey = groupKey,
        })
    end

    local function ParseValue(value, depth, inheritedMapId, source, groupKey)
        if depth > 4 or type(value) ~= "table" then
            return
        end

        local mapId = tonumber(value.mapId or value.mapID or value.uiMapID or inheritedMapId)
        if mapId and mapId <= 0 then
            mapId = nil
        end

        local currentGroupKey = tostring(groupKey or source or "root")

        if type(value.x) == "number" and type(value.y) == "number" then
            AddPoint(value.x, value.y, mapId, source, currentGroupKey)
        elseif type(value[1]) == "number" and type(value[2]) == "number" then
            AddPoint(value[1], value[2], mapId, source, currentGroupKey)
        end

        for i = 1, #QUEST_POI_BOUNDARY_CONTAINER_KEYS do
            local key = QUEST_POI_BOUNDARY_CONTAINER_KEYS[i]
            local nested = value[key]
            if type(nested) == "table" then
                ParseValue(nested, depth + 1, mapId, key, currentGroupKey .. "." .. key)
            end
        end

        for index = 1, #value do
            local nested = value[index]
            if type(nested) == "table" then
                local nestedGroupKey = currentGroupKey
                if not IsQuestPoiBoundaryPointTable(nested) then
                    nestedGroupKey = string.format("%s[%d]", currentGroupKey, index)
                end
                ParseValue(nested, depth + 1, mapId, source, nestedGroupKey)
            end
        end
    end

    local argc = select("#", ...)
    for i = 1, argc do
        local value = select(i, ...)
        if type(value) == "table" then
            local rootKey = "arg" .. tostring(i)
            ParseValue(value, 1, nil, rootKey, rootKey)
        end
    end

    if #collected >= 3 then
        return collected
    end

    return nil
end

local function EnsureQuestPoiCompatibilityShim()
    if type(QuestPOIGetIconInfo) == "function" then
        return
    end

    _G.QuestPOIGetIconInfo = function(questValue)
        local questId = tonumber(questValue)
        if not questId or questId <= 0 then
            return nil, nil, nil
        end

        if type(GetQuestLogTitle) == "function" and type(GetNumQuestLogEntries) == "function" then
            local numEntries = GetNumQuestLogEntries() or 0
            if questId >= 1 and questId <= numEntries then
                local title, _, _, _, isHeader = GetQuestLogTitle(questId)
                if title and not isHeader then
                    questId = GetQuestIdFromLogIndex(questId) or questId
                end
            end
        end

        local trackedQuestId = ShimGetSuperTrackedQuestID()
        if trackedQuestId and trackedQuestId == questId then
            local currentMapId = (type(GetCurrentMapAreaID) == "function") and tonumber(GetCurrentMapAreaID()) or nil
            if currentMapId and currentMapId > 0 then
                local wx, wy = ShimGetNextWaypointForMap(currentMapId)
                if wx and wy then
                    return nil, wx, wy
                end
            end
        end

        local cached = state.questPoiCache and state.questPoiCache[questId]
        if cached and cached.points and #cached.points > 0 then
            local point = cached.points[1]
            if point and point.x and point.y then
                return nil, point.x, point.y
            end
        end

        local completed = nil
        if C_QuestLog and type(C_QuestLog.IsComplete) == "function" then
            completed = C_QuestLog.IsComplete(questId)
        end

        local mapId = ShimGetQuestUiMapID(questId)
        if mapId and mapId > 0 then
            local quests = ShimGetQuestsOnMap(mapId)
            if quests then
                for _, info in pairs(quests) do
                    if info and tonumber(info.questID) == questId then
                        return completed, info.x, info.y
                    end
                end
            end
        end

        return completed, nil, nil
    end
end

local function EnsureQuestWatchCompatibilityShim()
    if type(GetQuestWatchInfo) == "function" then
        return
    end

    _G.GetQuestWatchInfo = function(watchIndex)
        watchIndex = tonumber(watchIndex)
        if not watchIndex or watchIndex <= 0 then
            return nil
        end

        local questLogIndex = nil
        if type(GetQuestIndexForWatch) == "function" then
            questLogIndex = tonumber(GetQuestIndexForWatch(watchIndex))
            if questLogIndex and questLogIndex <= 0 then
                questLogIndex = nil
            end
        end

        local questId = nil
        if C_QuestLog and type(C_QuestLog.GetQuestIDForQuestWatchIndex) == "function" then
            questId = tonumber(C_QuestLog.GetQuestIDForQuestWatchIndex(watchIndex))
            if questId and questId <= 0 then
                questId = nil
            end
        end

        if (not questLogIndex or questLogIndex <= 0)
            and questId
            and type(GetNumQuestLogEntries) == "function"
            and type(GetQuestLogTitle) == "function" then
            local numEntries = GetNumQuestLogEntries() or 0
            for i = 1, numEntries do
                local _, _, _, _, isHeader = GetQuestLogTitle(i)
                if not isHeader and GetQuestIdFromLogIndex(i) == questId then
                    questLogIndex = i
                    break
                end
            end
        end

        if not questLogIndex or questLogIndex <= 0 then
            return nil
        end

        return questLogIndex, nil, nil, nil, nil, nil, nil, questId
    end
end

local function BuildUiMapPoint(mapId, x, y)
    mapId = tonumber(mapId)
    x = NormalizeCoord(x)
    y = NormalizeCoord(y)
    if not mapId or mapId <= 0 or not x or not y then
        return nil
    end

    return {
        uiMapID = mapId,
        mapID = mapId,
        mapId = mapId,
        x = x,
        y = y,
    }
end

local function NormalizeUiMapPointArgs(mapIdOrPoint, x, y)
    local mapId = mapIdOrPoint
    if type(mapIdOrPoint) == "table" then
        mapId = mapIdOrPoint.uiMapID or mapIdOrPoint.mapID or mapIdOrPoint.mapId
        x = x or mapIdOrPoint.x or mapIdOrPoint.normalizedX
        y = y or mapIdOrPoint.y or mapIdOrPoint.normalizedY

        if (x == nil or y == nil) and type(mapIdOrPoint.GetPosition) == "function" then
            local ok, posX, posY = pcall(mapIdOrPoint.GetPosition, mapIdOrPoint)
            if ok then
                x = x or posX
                y = y or posY
            end
        end

        if (not mapId or tonumber(mapId) == 0) and type(mapIdOrPoint.GetMapID) == "function" then
            local ok, resolvedMapId = pcall(mapIdOrPoint.GetMapID, mapIdOrPoint)
            if ok then
                mapId = resolvedMapId
            end
        end
    end

    return BuildUiMapPoint(mapId, x, y)
end

local function BuildUserWaypointHyperlink(point)
    point = type(point) == "table" and point or nil
    if not point then
        return nil
    end

    local mapId = tonumber(point.uiMapID or point.mapID or point.mapId)
    local x = NormalizeCoord(point.x or point.normalizedX)
    local y = NormalizeCoord(point.y or point.normalizedY)
    if not mapId or mapId <= 0 or not x or not y then
        return nil
    end

    local label = (type(_G.WORLD_MAP) == "string" and _G.WORLD_MAP ~= "") and _G.WORLD_MAP or "Waypoint"
    return string.format("|Hworldmap:%d:%.6f:%.6f|h[%s]|h", mapId, x, y, label)
end

local function ParseUserWaypointHyperlink(hyperlink)
    if type(hyperlink) ~= "string" or hyperlink == "" then
        return nil
    end

    local mapId, x, y = hyperlink:match("worldmap:(%-?%d+):([%-%d%.]+):([%-%d%.]+)")
    if not mapId then
        return nil
    end

    return BuildUiMapPoint(tonumber(mapId), tonumber(x), tonumber(y))
end

local function NormalizeSuperTrackedContentType(contentType)
    local normalized = tostring(contentType or "")
    normalized = normalized:gsub("[%s_%-]", "")
    normalized = normalized:lower()

    if normalized == "" then
        return nil
    end
    if normalized == "quest" then
        return "quest"
    end
    if normalized == "userwaypoint" or normalized == "waypoint" then
        return "userWaypoint"
    end
    if normalized == "mappin" or normalized == "pin" then
        return "mapPin"
    end
    if normalized == "vignette" then
        return "vignette"
    end
    if normalized == "content" then
        return "content"
    end

    return normalized
end

local function SuperTrackingTypeToEnum(typeToken)
    typeToken = NormalizeSuperTrackedContentType(typeToken)
    if not typeToken then
        return nil
    end

    local enumTable = _G.Enum and _G.Enum.SuperTrackingType
    if type(enumTable) ~= "table" then
        return typeToken
    end

    if typeToken == "quest" and enumTable.Quest ~= nil then
        return enumTable.Quest
    end
    if typeToken == "userWaypoint" and enumTable.UserWaypoint ~= nil then
        return enumTable.UserWaypoint
    end
    if typeToken == "mapPin" and enumTable.MapPin ~= nil then
        return enumTable.MapPin
    end
    if typeToken == "vignette" and enumTable.Vignette ~= nil then
        return enumTable.Vignette
    end
    if typeToken == "content" and enumTable.Content ~= nil then
        return enumTable.Content
    end

    return typeToken
end

local function SuperTrackingMapPinTypeToEnum(pinType)
    if pinType == nil then
        return nil
    end

    local enumTable = _G.Enum and _G.Enum.SuperTrackingMapPinType
    if type(pinType) == "number" then
        return pinType
    end

    local normalized = tostring(pinType):gsub("[%s_%-]", ""):lower()
    if normalized == "" then
        return nil
    end

    if type(enumTable) == "table" then
        if normalized == "areapoi" and enumTable.AreaPOI ~= nil then
            return enumTable.AreaPOI
        end
        if normalized == "questoffer" and enumTable.QuestOffer ~= nil then
            return enumTable.QuestOffer
        end
        if normalized == "taxinode" and enumTable.TaxiNode ~= nil then
            return enumTable.TaxiNode
        end
        if normalized == "digsite" and enumTable.DigSite ~= nil then
            return enumTable.DigSite
        end
    end

    if normalized == "areapoi" then
        return 0
    end
    if normalized == "questoffer" then
        return 1
    end
    if normalized == "taxinode" then
        return 2
    end
    if normalized == "digsite" then
        return 3
    end

    return nil
end

local function ResolveHighestPrioritySuperTrackingTypeToken()
    local contentType = NormalizeSuperTrackedContentType(state.retailSuperTrackedContentType)
    if contentType then
        return contentType
    end

    if state.retailSuperTrackedMapPin then
        return "mapPin"
    end

    if state.retailSuperTrackedVignette then
        return "vignette"
    end

    if ShimGetSuperTrackedQuestID() then
        return "quest"
    end

    if ShimIsSuperTrackingUserWaypoint() then
        return "userWaypoint"
    end

    return nil
end

local function EnsureRetailNavigationApiShims()
    if not state.retailApiShimInstalled then
        state.retailApiShimInstalled = true
    end

    local superTrackApi = rawget(_G, "C_SuperTrack")
    if type(superTrackApi) ~= "table" then
        superTrackApi = {}
        _G.C_SuperTrack = superTrackApi
    end

    local mapApi = rawget(_G, "C_Map")
    if type(mapApi) ~= "table" then
        mapApi = {}
        _G.C_Map = mapApi
    end

    local navigationApi = rawget(_G, "C_Navigation")
    if type(navigationApi) ~= "table" then
        navigationApi = {}
        _G.C_Navigation = navigationApi
    end

    local questLogApi = rawget(_G, "C_QuestLog")
    if type(questLogApi) ~= "table" then
        questLogApi = {}
        _G.C_QuestLog = questLogApi
    end

    local setSuperTrackedQuestId = type(_G.SetSuperTrackedQuestID) == "function" and _G.SetSuperTrackedQuestID or nil
    local getSuperTrackedQuestId = type(_G.GetSuperTrackedQuestID) == "function" and _G.GetSuperTrackedQuestID or nil
    local setSuperTrackedWaypoint = type(_G.SetSuperTrackedQuestWaypointForMap) == "function" and _G.SetSuperTrackedQuestWaypointForMap or nil
    local getSuperTrackedWaypoint = type(_G.GetSuperTrackedQuestWaypointForMap) == "function" and _G.GetSuperTrackedQuestWaypointForMap or nil
    local getNextWaypoint = type(_G.GetNextWaypointForMap) == "function" and _G.GetNextWaypointForMap or nil
    local clearSuperTrackedWaypoint = type(_G.ClearSuperTrackedQuestWaypoint) == "function" and _G.ClearSuperTrackedQuestWaypoint or nil
    local clearAllSuperTracked = type(_G.ClearAllSuperTracked) == "function" and _G.ClearAllSuperTracked or nil
    local isSuperTrackingAnything = type(_G.IsSuperTrackingAnything) == "function" and _G.IsSuperTrackingAnything or nil
    local setSuperTrackedUserWaypoint = type(_G.SetSuperTrackedUserWaypoint) == "function" and _G.SetSuperTrackedUserWaypoint or nil
    local isSuperTrackingUserWaypoint = type(_G.IsSuperTrackingUserWaypoint) == "function" and _G.IsSuperTrackingUserWaypoint or nil
    local getSuperTrackedItemName = type(_G.GetSuperTrackedItemName) == "function" and _G.GetSuperTrackedItemName or nil
    local setSuperTrackedQuestName = type(_G.SetSuperTrackedQuestName) == "function" and _G.SetSuperTrackedQuestName or nil
    local getSuperTrackedQuestName = type(_G.GetSuperTrackedQuestName) == "function" and _G.GetSuperTrackedQuestName or nil
    local getNavigationFrame = ResolveNavigationNativeFn("GetNavigationFrame", "C_Navigation_GetFrame")
    local getNavigationFrameState = ResolveNavigationNativeFn("GetNavigationFrameState", "C_Navigation_GetFrameState")
    local getNavigationProjectionForMapPoint = ResolveNavigationNativeFn("GetNavigationProjectionForMapPoint", "C_Navigation_GetProjectionForMapPoint")
    local setNavigationPlayerState = ResolveNavigationNativeFn("SetNavigationPlayerState", "C_Navigation_SetPlayerState")
    local getNavigationTargetState = ResolveNavigationNativeFn("GetNavigationTargetState", "C_Navigation_GetTargetState")
    local getNavigationDistance = ResolveNavigationNativeFn("GetNavigationDistance", "C_Navigation_GetDistance")
    local getNavigationDistanceSquared = ResolveNavigationNativeFn("GetNavigationDistanceSquared", "C_Navigation_GetDistanceSquared")
    local hasNavigationValidScreenPosition = ResolveNavigationNativeFn("HasNavigationValidScreenPosition", "C_Navigation_HasValidScreenPosition")
    local wasNavigationFrameClampedToScreen = ResolveNavigationNativeFn("WasNavigationFrameClampedToScreen", "C_Navigation_WasClampedToScreen")
    local getNavigationProjectionDebugStats = ResolveNavigationNativeFn("GetNavigationProjectionDebugStats", "C_Navigation_GetProjectionDebugStats")
    local resolveEntityPositionByGUID = type(_G.ResolveEntityPositionByGUID) == "function" and _G.ResolveEntityPositionByGUID or type(_G.C_Ping_ResolveEntityPositionByGUID) == "function" and _G.C_Ping_ResolveEntityPositionByGUID or ResolveNamespacedFn("C_Ping_ResolveEntityPositionByGUID")

    -- Cache resolved native function handles so projection updates can call the
    -- exact export even when only shimmed namespaces are present globally.
    state.nativeNavigationGetFrameState = getNavigationFrameState
    state.nativeNavigationGetProjectionForMapPoint = getNavigationProjectionForMapPoint
    state.nativeNavigationSetPlayerState = setNavigationPlayerState
    state.nativeNavigationHasValidScreenPosition = hasNavigationValidScreenPosition
    state.nativeNavigationWasClampedToScreen = wasNavigationFrameClampedToScreen
    state.nativeNavigationGetProjectionDebugStats = getNavigationProjectionDebugStats
    state.nativeResolveEntityPositionByGUID = resolveEntityPositionByGUID
    state.nativeSetSuperTrackedQuestID = setSuperTrackedQuestId
    state.nativeSetSuperTrackedQuestName = setSuperTrackedQuestName
    state.nativeSetSuperTrackedQuestWaypointForMap = setSuperTrackedWaypoint

    local function CallNativeNavigationFrameState()
        if not getNavigationFrameState then
            return nil, nil, nil, nil
        end

        local ok, screenX, screenY, navState, clamped = pcall(getNavigationFrameState)
        if not ok then
            return nil, nil, nil, nil
        end

        screenX = tonumber(screenX)
        screenY = tonumber(screenY)
        navState = tonumber(navState)
        if type(clamped) ~= "boolean" then
            clamped = nil
        end

        return screenX, screenY, navState, clamped
    end

    local function CallNativeNavigationProjectionForMapPoint(mapIdOrPoint, x, y)
        if not getNavigationProjectionForMapPoint then
            return nil, nil, nil, nil, nil, nil
        end

        local point = NormalizeUiMapPointArgs(mapIdOrPoint, x, y)
        if not point then
            return nil, nil, nil, nil, nil, nil
        end

        local ok,
            screenX,
            screenY,
            navState,
            clamped,
            usedWorldProjection,
            distanceYards = pcall(
                getNavigationProjectionForMapPoint,
                point.uiMapID,
                point.x,
                point.y
            )
        if not ok then
            return nil, nil, nil, nil, nil, nil
        end

        screenX = tonumber(screenX)
        screenY = tonumber(screenY)
        navState = tonumber(navState)
        distanceYards = tonumber(distanceYards)
        if type(clamped) ~= "boolean" then
            clamped = nil
        end
        if type(usedWorldProjection) ~= "boolean" then
            usedWorldProjection = nil
        end

        return screenX, screenY, navState, clamped, usedWorldProjection, distanceYards
    end

    if type(superTrackApi.SetSuperTrackedQuestID) ~= "function" then
        superTrackApi.SetSuperTrackedQuestID = function(questId)
            if not setSuperTrackedQuestId then
                return false
            end
            local ok, result = pcall(setSuperTrackedQuestId, questId)
            if not ok then
                return false
            end

            if tonumber(questId) and tonumber(questId) > 0 then
                state.retailSuperTrackedContentType = "quest"
                state.retailSuperTrackedContentID = tonumber(questId)
                state.retailSuperTrackedTrackableType = nil
                state.retailSuperTrackedMapPin = nil
                state.retailSuperTrackedMapPinType = nil
                state.retailSuperTrackedMapPinTypeID = nil
                state.retailSuperTrackedMapPinPoint = nil
                state.retailSuperTrackedVignette = nil
                state.retailSuperTrackedQuestName = nil
            elseif state.retailSuperTrackedContentType == "quest" then
                state.retailSuperTrackedContentType = nil
                state.retailSuperTrackedContentID = nil
                state.retailSuperTrackedTrackableType = nil
                state.retailSuperTrackedQuestName = nil
            end

            return result ~= false
        end
    end

    if type(superTrackApi.GetSuperTrackedQuestID) ~= "function" then
        superTrackApi.GetSuperTrackedQuestID = function()
            if not getSuperTrackedQuestId then
                return nil
            end
            local ok, questId = pcall(getSuperTrackedQuestId)
            if not ok then
                return nil
            end
            return questId
        end
    end

    if type(superTrackApi.SetSuperTrackedQuestWaypointForMap) ~= "function" then
        superTrackApi.SetSuperTrackedQuestWaypointForMap = function(mapId, x, y)
            if not setSuperTrackedWaypoint then
                return false
            end
            local ok, result = pcall(setSuperTrackedWaypoint, mapId, x, y)
            if not ok then
                return false
            end
            return result ~= false
        end
    end

    if type(superTrackApi.GetSuperTrackedQuestWaypointForMap) ~= "function" then
        superTrackApi.GetSuperTrackedQuestWaypointForMap = function(mapId)
            if not getSuperTrackedWaypoint then
                return nil, nil
            end
            local ok, x, y = pcall(getSuperTrackedWaypoint, mapId)
            if not ok then
                return nil, nil
            end
            return x, y
        end
    end

    if type(superTrackApi.GetNextWaypointForMap) ~= "function" then
        superTrackApi.GetNextWaypointForMap = function(mapId)
            if not getNextWaypoint then
                return nil, nil, nil
            end
            local ok, x, y, text = pcall(getNextWaypoint, mapId)
            if not ok then
                return nil, nil, nil
            end
            return x, y, text
        end
    end

    if type(superTrackApi.ClearSuperTrackedQuestWaypoint) ~= "function" then
        superTrackApi.ClearSuperTrackedQuestWaypoint = function()
            if not clearSuperTrackedWaypoint then
                return false
            end
            local ok, result = pcall(clearSuperTrackedWaypoint)
            if not ok then
                return false
            end
            return result ~= false
        end
    end

    if type(superTrackApi.ClearAllSuperTracked) ~= "function" then
        superTrackApi.ClearAllSuperTracked = function()
            state.retailSuperTrackedContentType = nil
            state.retailSuperTrackedContentID = nil
            state.retailSuperTrackedTrackableType = nil
            state.retailSuperTrackedMapPin = nil
            state.retailSuperTrackedMapPinType = nil
            state.retailSuperTrackedMapPinTypeID = nil
            state.retailSuperTrackedMapPinPoint = nil
            state.retailSuperTrackedVignette = nil
            state.retailSuperTrackedQuestName = nil

            if not clearAllSuperTracked then
                return true
            end

            local ok, result = pcall(clearAllSuperTracked)
            if not ok then
                return false
            end

            return result ~= false
        end
    end

    if type(superTrackApi.IsSuperTrackingAnything) ~= "function" then
        superTrackApi.IsSuperTrackingAnything = function()
            if not isSuperTrackingAnything then
                return false
            end
            local ok, tracked = pcall(isSuperTrackingAnything)
            if not ok then
                return false
            end
            return tracked == true
        end
    end

    if type(superTrackApi.SetSuperTrackedUserWaypoint) ~= "function" then
        superTrackApi.SetSuperTrackedUserWaypoint = function(enabled)
            if not setSuperTrackedUserWaypoint then
                return false
            end
            local ok, result = pcall(setSuperTrackedUserWaypoint, enabled)
            if not ok then
                return false
            end

            if enabled == true then
                state.retailSuperTrackedContentType = "userWaypoint"
                state.retailSuperTrackedContentID = nil
                state.retailSuperTrackedTrackableType = nil
                state.retailSuperTrackedMapPin = nil
                state.retailSuperTrackedMapPinType = nil
                state.retailSuperTrackedMapPinTypeID = nil
                state.retailSuperTrackedMapPinPoint = nil
                state.retailSuperTrackedVignette = nil
            elseif state.retailSuperTrackedContentType == "userWaypoint" then
                state.retailSuperTrackedContentType = nil
                state.retailSuperTrackedContentID = nil
                state.retailSuperTrackedTrackableType = nil
            end

            return result ~= false
        end
    end

    if type(superTrackApi.IsSuperTrackingUserWaypoint) ~= "function" then
        superTrackApi.IsSuperTrackingUserWaypoint = function()
            if not isSuperTrackingUserWaypoint then
                return false
            end
            local ok, tracked = pcall(isSuperTrackingUserWaypoint)
            if not ok then
                return false
            end
            return tracked == true
        end
    end

    if type(superTrackApi.GetSuperTrackedItemName) ~= "function" then
        superTrackApi.GetSuperTrackedItemName = function()
            if not getSuperTrackedItemName then
                return nil, nil
            end
            local ok, name, description = pcall(getSuperTrackedItemName)
            if not ok then
                return nil, nil
            end
            return name, description
        end
    end

    if type(superTrackApi.SetSuperTrackedQuestName) ~= "function" then
        superTrackApi.SetSuperTrackedQuestName = function(name)
            if not setSuperTrackedQuestName then
                return false
            end
            local ok, result = pcall(setSuperTrackedQuestName, name)
            if not ok then
                return false
            end

            if type(name) == "string" and name ~= "" then
                state.retailSuperTrackedContentType = "quest"
                state.retailSuperTrackedContentID = name
                state.retailSuperTrackedTrackableType = nil
                state.retailSuperTrackedMapPin = nil
                state.retailSuperTrackedMapPinType = nil
                state.retailSuperTrackedMapPinTypeID = nil
                state.retailSuperTrackedMapPinPoint = nil
                state.retailSuperTrackedVignette = nil
                state.retailSuperTrackedQuestName = name
            end

            return result ~= false
        end
    end

    if type(superTrackApi.GetSuperTrackedQuestName) ~= "function" then
        superTrackApi.GetSuperTrackedQuestName = function()
            if getSuperTrackedQuestName then
                local ok, name = pcall(getSuperTrackedQuestName)
                if ok and type(name) == "string" and name ~= "" then
                    return name
                end
            end

            if type(state.retailSuperTrackedQuestName) == "string" and state.retailSuperTrackedQuestName ~= "" then
                return state.retailSuperTrackedQuestName
            end

            if type(state.followedQuestTitle) == "string" and state.followedQuestTitle ~= "" then
                return state.followedQuestTitle
            end

            return nil
        end
    end

    if type(superTrackApi.GetHighestPrioritySuperTrackingType) ~= "function" then
        superTrackApi.GetHighestPrioritySuperTrackingType = function()
            local typeToken = ResolveHighestPrioritySuperTrackingTypeToken()
            return SuperTrackingTypeToEnum(typeToken)
        end
    end

    if type(superTrackApi.GetSuperTrackedContent) ~= "function" then
        superTrackApi.GetSuperTrackedContent = function()
            local contentType = NormalizeSuperTrackedContentType(state.retailSuperTrackedContentType)
            if contentType == "content" then
                return state.retailSuperTrackedTrackableType, state.retailSuperTrackedContentID
            end
            return nil, nil
        end
    end

    if type(superTrackApi.SetSuperTrackedContent) ~= "function" then
        superTrackApi.SetSuperTrackedContent = function(contentType, contentID)
            local normalizedType = NormalizeSuperTrackedContentType(contentType)
            if not normalizedType then
                state.retailSuperTrackedContentType = nil
                state.retailSuperTrackedContentID = nil
                state.retailSuperTrackedTrackableType = nil
                state.retailSuperTrackedMapPin = nil
                state.retailSuperTrackedMapPinType = nil
                state.retailSuperTrackedMapPinTypeID = nil
                state.retailSuperTrackedMapPinPoint = nil
                state.retailSuperTrackedVignette = nil
                if superTrackApi.ClearAllSuperTracked then
                    return superTrackApi.ClearAllSuperTracked()
                end
                return true
            end

            if normalizedType == "quest" then
                local questId = tonumber(contentID) or 0
                if superTrackApi.SetSuperTrackedQuestID then
                    return superTrackApi.SetSuperTrackedQuestID(questId)
                end
                return false
            end

            if normalizedType == "userWaypoint" then
                if superTrackApi.SetSuperTrackedUserWaypoint then
                    return superTrackApi.SetSuperTrackedUserWaypoint(contentID ~= false)
                end
                return false
            end

            if normalizedType == "mapPin" then
                if superTrackApi.SetSuperTrackedMapPin then
                    if type(contentID) == "table" then
                        return superTrackApi.SetSuperTrackedMapPin(contentID.type, contentID.typeID)
                    end
                    return superTrackApi.SetSuperTrackedMapPin(contentID, 0)
                end
                return false
            end

            if normalizedType == "vignette" then
                if superTrackApi.SetSuperTrackedVignette then
                    return superTrackApi.SetSuperTrackedVignette(contentID)
                end
                return false
            end

            state.retailSuperTrackedContentType = "content"
            state.retailSuperTrackedContentID = contentID
            state.retailSuperTrackedTrackableType = contentType
            state.retailSuperTrackedMapPin = nil
            state.retailSuperTrackedMapPinType = nil
            state.retailSuperTrackedMapPinTypeID = nil
            state.retailSuperTrackedMapPinPoint = nil
            state.retailSuperTrackedVignette = nil
            return true
        end
    end

    if type(superTrackApi.SetSuperTrackedMapPin) ~= "function" then
        superTrackApi.SetSuperTrackedMapPin = function(mapPinType, typeID)
            if mapPinType == nil then
                state.retailSuperTrackedMapPin = nil
                state.retailSuperTrackedMapPinType = nil
                state.retailSuperTrackedMapPinTypeID = nil
                state.retailSuperTrackedMapPinPoint = nil
                if state.retailSuperTrackedContentType == "mapPin" then
                    state.retailSuperTrackedContentType = nil
                    state.retailSuperTrackedContentID = nil
                end
                return true
            end

            local point = NormalizeUiMapPointArgs(mapPinType, typeID, nil)
            if point then
                state.retailSuperTrackedMapPinPoint = point
                state.retailSuperTrackedMapPinType = SuperTrackingMapPinTypeToEnum("AreaPOI")
                state.retailSuperTrackedMapPinTypeID = tonumber(typeID) or 0
            else
                local normalizedPinType = SuperTrackingMapPinTypeToEnum(mapPinType)
                local normalizedTypeID = tonumber(typeID)
                if normalizedPinType == nil or normalizedTypeID == nil then
                    return false
                end

                state.retailSuperTrackedMapPinType = normalizedPinType
                state.retailSuperTrackedMapPinTypeID = normalizedTypeID
                state.retailSuperTrackedMapPinPoint = nil
            end

            state.retailSuperTrackedMapPin = {
                type = state.retailSuperTrackedMapPinType,
                typeID = state.retailSuperTrackedMapPinTypeID,
                point = state.retailSuperTrackedMapPinPoint,
            }
            state.retailSuperTrackedContentType = "mapPin"
            state.retailSuperTrackedContentID = state.retailSuperTrackedMapPinTypeID
            state.retailSuperTrackedTrackableType = nil
            state.retailSuperTrackedVignette = nil

            if state.retailSuperTrackedMapPinPoint and superTrackApi.SetSuperTrackedQuestWaypointForMap then
                local point = state.retailSuperTrackedMapPinPoint
                pcall(superTrackApi.SetSuperTrackedQuestWaypointForMap, point.uiMapID, point.x, point.y)
            end

            return true
        end
    end

    if type(superTrackApi.GetSuperTrackedMapPin) ~= "function" then
        superTrackApi.GetSuperTrackedMapPin = function()
            if state.retailSuperTrackedMapPinType == nil then
                return nil, nil
            end
            return state.retailSuperTrackedMapPinType, state.retailSuperTrackedMapPinTypeID
        end
    end

    if type(superTrackApi.ClearSuperTrackedMapPin) ~= "function" then
        superTrackApi.ClearSuperTrackedMapPin = function()
            state.retailSuperTrackedMapPin = nil
            state.retailSuperTrackedMapPinType = nil
            state.retailSuperTrackedMapPinTypeID = nil
            state.retailSuperTrackedMapPinPoint = nil
            if state.retailSuperTrackedContentType == "mapPin" then
                state.retailSuperTrackedContentType = nil
                state.retailSuperTrackedContentID = nil
            end
            return true
        end
    end

    if type(superTrackApi.ClearSuperTrackedContent) ~= "function" then
        superTrackApi.ClearSuperTrackedContent = function()
            if state.retailSuperTrackedContentType == "content" then
                state.retailSuperTrackedContentType = nil
                state.retailSuperTrackedContentID = nil
                state.retailSuperTrackedTrackableType = nil
            end
            return true
        end
    end

    if type(superTrackApi.IsSuperTrackingContent) ~= "function" then
        superTrackApi.IsSuperTrackingContent = function()
            return NormalizeSuperTrackedContentType(state.retailSuperTrackedContentType) == "content"
        end
    end

    if type(superTrackApi.IsSuperTrackingMapPin) ~= "function" then
        superTrackApi.IsSuperTrackingMapPin = function()
            return NormalizeSuperTrackedContentType(state.retailSuperTrackedContentType) == "mapPin"
        end
    end

    if type(superTrackApi.IsSuperTrackingQuest) ~= "function" then
        superTrackApi.IsSuperTrackingQuest = function()
            return (superTrackApi.GetSuperTrackedQuestID and superTrackApi.GetSuperTrackedQuestID() ~= nil) or false
        end
    end

    if type(superTrackApi.IsSuperTrackingCorpse) ~= "function" then
        superTrackApi.IsSuperTrackingCorpse = function()
            return false
        end
    end

    if type(superTrackApi.SetSuperTrackedVignette) ~= "function" then
        superTrackApi.SetSuperTrackedVignette = function(vignetteGUID)
            if vignetteGUID == nil or vignetteGUID == "" then
                state.retailSuperTrackedVignette = nil
                if state.retailSuperTrackedContentType == "vignette" then
                    state.retailSuperTrackedContentType = nil
                    state.retailSuperTrackedContentID = nil
                end
                return true
            end

            state.retailSuperTrackedVignette = vignetteGUID
            state.retailSuperTrackedContentType = "vignette"
            state.retailSuperTrackedContentID = vignetteGUID
            state.retailSuperTrackedTrackableType = nil
            state.retailSuperTrackedMapPin = nil
            state.retailSuperTrackedMapPinType = nil
            state.retailSuperTrackedMapPinTypeID = nil
            state.retailSuperTrackedMapPinPoint = nil
            return true
        end
    end

    if type(superTrackApi.GetSuperTrackedVignette) ~= "function" then
        superTrackApi.GetSuperTrackedVignette = function()
            return state.retailSuperTrackedVignette
        end
    end

    if type(_G.QuestSuperTracking_GetSuperTrackedQuestID) ~= "function" then
        _G.QuestSuperTracking_GetSuperTrackedQuestID = function()
            return superTrackApi.GetSuperTrackedQuestID and superTrackApi.GetSuperTrackedQuestID() or nil
        end
    end

    if type(_G.QuestSuperTracking_GetSuperTrackedQuestName) ~= "function" then
        _G.QuestSuperTracking_GetSuperTrackedQuestName = function()
            return superTrackApi.GetSuperTrackedQuestName and superTrackApi.GetSuperTrackedQuestName() or nil
        end
    end

    if type(_G.QuestSuperTracking_GetSuperTrackedContent) ~= "function" then
        _G.QuestSuperTracking_GetSuperTrackedContent = function()
            return superTrackApi.GetSuperTrackedContent and superTrackApi.GetSuperTrackedContent() or nil, nil
        end
    end

    if type(_G.QuestSuperTracking_GetSuperTrackedMapPin) ~= "function" then
        _G.QuestSuperTracking_GetSuperTrackedMapPin = function()
            return superTrackApi.GetSuperTrackedMapPin and superTrackApi.GetSuperTrackedMapPin() or nil, nil
        end
    end

    if type(_G.QuestSuperTracking_GetSuperTrackedVignette) ~= "function" then
        _G.QuestSuperTracking_GetSuperTrackedVignette = function()
            return superTrackApi.GetSuperTrackedVignette and superTrackApi.GetSuperTrackedVignette() or nil
        end
    end

    local canSetUserWaypointOnMap = type(_G.CanSetUserWaypointOnMap) == "function" and _G.CanSetUserWaypointOnMap or nil
    local setUserWaypoint = type(_G.SetUserWaypoint) == "function" and _G.SetUserWaypoint or nil
    local getUserWaypoint = type(_G.GetUserWaypoint) == "function" and _G.GetUserWaypoint or nil
    local getUserWaypointForMap = type(_G.GetUserWaypointPositionForMap) == "function" and _G.GetUserWaypointPositionForMap or nil
    local hasUserWaypoint = type(_G.HasUserWaypoint) == "function" and _G.HasUserWaypoint or nil
    local clearUserWaypoint = type(_G.ClearUserWaypoint) == "function" and _G.ClearUserWaypoint or nil

    if type(mapApi.CanSetUserWaypointOnMap) ~= "function" then
        mapApi.CanSetUserWaypointOnMap = function(mapId)
            if canSetUserWaypointOnMap then
                local ok, canSet = pcall(canSetUserWaypointOnMap, mapId)
                if ok then
                    return canSet == true
                end
            end

            return true
        end
    end

    if type(mapApi.SetUserWaypoint) ~= "function" then
        mapApi.SetUserWaypoint = function(mapIdOrPoint, x, y)
            if not setUserWaypoint then
                return false
            end

            local point = NormalizeUiMapPointArgs(mapIdOrPoint, x, y)
            if not point then
                return false
            end

            local ok, result = pcall(setUserWaypoint, point.uiMapID, point.x, point.y)
            if not ok then
                return false
            end
            return result ~= false
        end
    end

    if type(mapApi.GetUserWaypoint) ~= "function" then
        mapApi.GetUserWaypoint = function()
            if not getUserWaypoint then
                return nil
            end

            local ok, mapId, x, y = pcall(getUserWaypoint)
            if not ok then
                return nil
            end

            if type(mapId) == "table" then
                x = mapId.x or mapId.normalizedX
                y = mapId.y or mapId.normalizedY
                mapId = mapId.uiMapID or mapId.mapID or mapId.mapId
            end

            return BuildUiMapPoint(mapId, x, y)
        end
    end

    if type(mapApi.GetUserWaypointHyperlink) ~= "function" then
        mapApi.GetUserWaypointHyperlink = function()
            local point = mapApi.GetUserWaypoint and mapApi.GetUserWaypoint() or nil
            return BuildUserWaypointHyperlink(point)
        end
    end

    if type(mapApi.GetUserWaypointFromHyperlink) ~= "function" then
        mapApi.GetUserWaypointFromHyperlink = function(hyperlink)
            return ParseUserWaypointHyperlink(hyperlink)
        end
    end

    if type(mapApi.GetUserWaypointPositionForMap) ~= "function" then
        mapApi.GetUserWaypointPositionForMap = function(mapId)
            mapId = tonumber(mapId)
            if not mapId or mapId <= 0 then
                return nil, nil
            end

            if getUserWaypointForMap then
                local ok, x, y = pcall(getUserWaypointForMap, mapId)
                if ok then
                    if type(x) == "table" then
                        y = x.y or x.normalizedY
                        x = x.x or x.normalizedX
                    end

                    x = NormalizeCoord(x)
                    y = NormalizeCoord(y)
                    if x and y then
                        return x, y
                    end
                end
            end

            local point = mapApi.GetUserWaypoint and mapApi.GetUserWaypoint() or nil
            if type(point) == "table" and tonumber(point.uiMapID) == mapId then
                local x = NormalizeCoord(point.x)
                local y = NormalizeCoord(point.y)
                if x and y then
                    return x, y
                end
            end

            return nil, nil
        end
    end

    if type(mapApi.HasUserWaypoint) ~= "function" then
        mapApi.HasUserWaypoint = function()
            if hasUserWaypoint then
                local ok, hasWaypoint = pcall(hasUserWaypoint)
                if ok then
                    return hasWaypoint == true
                end
            end

            local point = mapApi.GetUserWaypoint and mapApi.GetUserWaypoint() or nil
            return type(point) == "table" and point.x ~= nil and point.y ~= nil
        end
    end

    if type(mapApi.ClearUserWaypoint) ~= "function" then
        mapApi.ClearUserWaypoint = function()
            if not clearUserWaypoint then
                return false
            end
            local ok, result = pcall(clearUserWaypoint)
            if not ok then
                return false
            end

            if state.retailSuperTrackedContentType == "userWaypoint" then
                state.retailSuperTrackedContentType = nil
                state.retailSuperTrackedContentID = nil
            end

            return result ~= false
        end
    end

    if type(navigationApi.GetDistance) ~= "function" then
        navigationApi.GetDistance = function(mapIdOrPoint, x, y)
            if getNavigationDistance then
                local ok, nativeDistance = pcall(getNavigationDistance, mapIdOrPoint, x, y)
                nativeDistance = tonumber(nativeDistance)
                if ok and nativeDistance and nativeDistance >= 0 then
                    return nativeDistance
                end
            end

            local point = NormalizeUiMapPointArgs(mapIdOrPoint, x, y)
            if not point then
                return nil
            end

            local playerX, playerY, playerMapId = GetPlayerMapPositionSafe()
            if not playerX or not playerY or playerMapId ~= point.uiMapID then
                return nil
            end

            local distance = ComputeDistanceYards(point.uiMapID, playerX, playerY, point.x, point.y)
            return distance
        end
    end

    if type(navigationApi.SetPlayerState) ~= "function" then
        navigationApi.SetPlayerState = function(mapId, x, y, facing)
            mapId = tonumber(mapId)
            x = NormalizeCoord(x)
            y = NormalizeCoord(y)
            facing = tonumber(facing) or 0

            if not mapId or mapId <= 0 or not x or not y then
                return false
            end

            state.lastNavigationPlayerStateMapId = mapId
            state.lastNavigationPlayerStateX = x
            state.lastNavigationPlayerStateY = y
            state.lastNavigationPlayerStateFacing = facing

            if setNavigationPlayerState then
                local ok, result = pcall(setNavigationPlayerState, mapId, x, y, facing)
                if not ok then
                    return false
                end
                if result ~= nil then
                    return result ~= false
                end
            end

            return true
        end
    end

    if type(navigationApi.GetPlayerState) ~= "function" then
        navigationApi.GetPlayerState = function()
            return state.lastNavigationPlayerStateMapId,
                state.lastNavigationPlayerStateX,
                state.lastNavigationPlayerStateY,
                state.lastNavigationPlayerStateFacing
        end
    end

    if type(navigationApi.GetDistanceSquared) ~= "function" then
        navigationApi.GetDistanceSquared = function(mapIdOrPoint, x, y)
            if getNavigationDistanceSquared then
                local ok, nativeDistanceSquared = pcall(getNavigationDistanceSquared, mapIdOrPoint, x, y)
                nativeDistanceSquared = tonumber(nativeDistanceSquared)
                if ok and nativeDistanceSquared and nativeDistanceSquared >= 0 then
                    return nativeDistanceSquared
                end
            end

            local distance = navigationApi.GetDistance(mapIdOrPoint, x, y)
            if not distance then
                return nil
            end
            return distance * distance
        end
    end

    if type(navigationApi.GetProjectionForMapPoint) ~= "function" then
        navigationApi.GetProjectionForMapPoint = function(mapIdOrPoint, x, y)
            local point = NormalizeUiMapPointArgs(mapIdOrPoint, x, y)
            if not point then
                return nil, nil, NAV_STATE_INVALID, false, false, nil
            end

            local screenX,
                screenY,
                navState,
                clamped,
                usedWorldProjection,
                distanceYards = CallNativeNavigationProjectionForMapPoint(point.uiMapID, point.x, point.y)

            if screenX ~= nil and screenY ~= nil and tonumber(navState) ~= NAV_STATE_INVALID then
                -- PING-MIRROR conversion: the native returns ABSOLUTE
                -- PercToScreenPos coordinates; this API's contract is a
                -- UIParent-CENTER offset (what the group markers anchor with),
                -- so convert exactly like PingSystem.lua and edge-clamp here.
                local uiScale = (UIParent and type(UIParent.GetEffectiveScale) == "function" and UIParent:GetEffectiveScale()) or 1
                if uiScale > 0 then
                    screenX = screenX / uiScale
                    screenY = screenY / uiScale
                end
                local uiCenterX, uiCenterY
                if UIParent and type(UIParent.GetCenter) == "function" then
                    uiCenterX, uiCenterY = UIParent:GetCenter()
                end
                uiCenterX = uiCenterX or (((UIParent and UIParent:GetWidth()) or 0) * 0.5)
                uiCenterY = uiCenterY or (((UIParent and UIParent:GetHeight()) or 0) * 0.5)
                screenX = screenX - uiCenterX
                screenY = screenY - uiCenterY

                local settings = addon.settings and addon.settings.navigation or {}
                local ellipseMajorAxis, ellipseMinorAxis = GetBlizzlikeEllipseRadii(settings)
                local projectedX, projectedY, wasClamped = ClampPointToEllipse(screenX, screenY, ellipseMajorAxis, ellipseMinorAxis)
                local resolvedState = tonumber(navState) or NAV_STATE_IN_RANGE
                if wasClamped and resolvedState == NAV_STATE_IN_RANGE then
                    resolvedState = NAV_STATE_OCCLUDED
                end

                return projectedX,
                    projectedY,
                    resolvedState,
                    (clamped == true) or (wasClamped == true),
                    usedWorldProjection == true,
                    distanceYards
            end
            -- Native unavailable or target behind the camera (INVALID): fall
            -- through to the bearing-based edge estimate below.

            local playerX, playerY, playerMapId = GetPlayerMapPositionSafe()
            if not playerX or not playerY or playerMapId ~= point.uiMapID then
                return nil, nil, NAV_STATE_INVALID, false, false, nil
            end

            local distanceYardsFallback, dxYards, dyYards = ComputeDistanceYards(point.uiMapID, playerX, playerY, point.x, point.y)
            if not distanceYardsFallback then
                return nil, nil, NAV_STATE_INVALID, false, false, nil
            end

            local facing = (type(GetPlayerFacing) == "function") and (GetPlayerFacing() or 0) or 0
            local _, relative = ComputeRelativeHeading(
                facing,
                playerX,
                playerY,
                point.x,
                point.y,
                dxYards,
                dyYards
            )

            local settings = addon.settings and addon.settings.navigation or {}
            local projectionScale = settings.distanceScreenScale or 0.45
            if projectionScale < 0.05 then
                projectionScale = 0.05
            end

            local rawRadius = distanceYardsFallback * projectionScale
            if rawRadius < 12 then
                rawRadius = 12
            end

            local rawX = math_sin(relative) * rawRadius
            local rawY = math_cos(relative) * rawRadius
            local ellipseMajorAxis, ellipseMinorAxis = GetBlizzlikeEllipseRadii(settings)
            local projectedX, projectedY, clampedToEllipse = ClampPointToEllipse(rawX, rawY, ellipseMajorAxis, ellipseMinorAxis)

            return projectedX,
                projectedY,
                clampedToEllipse and NAV_STATE_OCCLUDED or NAV_STATE_IN_RANGE,
                clampedToEllipse,
                false,
                distanceYardsFallback
        end
    end

    if type(navigationApi.GetFrame) ~= "function" then
        navigationApi.GetFrame = function()
            if getNavigationFrame then
                local ok, frame = pcall(getNavigationFrame)
                if ok and frame then
                    return frame
                end
            end

            return Navigation._EnsureFrame()
        end
    end

    if type(navigationApi.GetFrameState) ~= "function" then
        navigationApi.GetFrameState = function()
            local screenX, screenY, navState, clamped = CallNativeNavigationFrameState()
            if screenX and screenY then
                return screenX, screenY, navState or NAV_STATE_DISABLED, clamped == true
            end

            local frame = Navigation._EnsureFrame()
            local frameX, frameY = frame:GetCenter()
            if type(frameX) ~= "number" or type(frameY) ~= "number" then
                return nil, nil, state.lastNavState or NAV_STATE_DISABLED, state.lastClamped == true
            end

            return frameX, frameY, state.lastNavState or NAV_STATE_DISABLED, state.lastClamped == true
        end
    end

    if type(navigationApi.GetTargetState) ~= "function" then
        navigationApi.GetTargetState = function()
            if getNavigationTargetState then
                local ok, navState = pcall(getNavigationTargetState)
                navState = tonumber(navState)
                if ok and navState ~= nil then
                    return navState
                end
            end

            if not state.target then
                return NAV_STATE_DISABLED
            end
            return state.lastNavState or NAV_STATE_DISABLED
        end
    end

    if type(navigationApi.HasValidScreenPosition) ~= "function" then
        navigationApi.HasValidScreenPosition = function()
            if hasNavigationValidScreenPosition then
                local ok, hasValid = pcall(hasNavigationValidScreenPosition)
                if ok and hasValid ~= nil then
                    return hasValid == true
                end
            end

            local _, _, nativeState = CallNativeNavigationFrameState()
            if nativeState ~= nil then
                return nativeState ~= NAV_STATE_INVALID and nativeState ~= NAV_STATE_DISABLED
            end

            if not state.target then
                return false
            end
            local navState = state.lastNavState or NAV_STATE_DISABLED
            return navState ~= NAV_STATE_INVALID and navState ~= NAV_STATE_DISABLED
        end
    end

    if type(navigationApi.WasClampedToScreen) ~= "function" then
        navigationApi.WasClampedToScreen = function()
            if wasNavigationFrameClampedToScreen then
                local ok, clamped = pcall(wasNavigationFrameClampedToScreen)
                if ok and clamped ~= nil then
                    return clamped == true
                end
            end

            local _, _, _, nativeClamped = CallNativeNavigationFrameState()
            if nativeClamped ~= nil then
                return nativeClamped == true
            end

            return state.lastClamped == true
        end
    end

    if type(navigationApi.GetProjectionDebugStats) ~= "function" then
        navigationApi.GetProjectionDebugStats = function()
            if not getNavigationProjectionDebugStats then
                return nil
            end

            local ok,
                callCount,
                attempts,
                success,
                fallback,
                failNoEffectiveMap,
                failNoTarget,
                failNoPlayerMovement,
                failPlayerMapTranslate,
                failMapToWorld,
                failWorldToScreen = pcall(getNavigationProjectionDebugStats)

            if not ok then
                return nil
            end

            return {
                callCount = tonumber(callCount) or 0,
                worldProjectionAttempts = tonumber(attempts) or 0,
                worldProjectionSuccess = tonumber(success) or 0,
                fallbackCount = tonumber(fallback) or 0,
                failNoEffectiveMap = tonumber(failNoEffectiveMap) or 0,
                failNoTarget = tonumber(failNoTarget) or 0,
                failNoPlayerMovement = tonumber(failNoPlayerMovement) or 0,
                failPlayerMapTranslate = tonumber(failPlayerMapTranslate) or 0,
                failMapToWorld = tonumber(failMapToWorld) or 0,
                failWorldToScreen = tonumber(failWorldToScreen) or 0,
            }
        end
    end

    if type(navigationApi.GetNearestPartyMemberToken) ~= "function" then
        navigationApi.GetNearestPartyMemberToken = function()
            local target = state.target
            if type(target) ~= "table" then
                return nil
            end

            local point = NormalizeUiMapPointArgs(target.mapId, target.x, target.y)
            if not point then
                return nil
            end

            if type(GetPlayerMapPosition) ~= "function" or type(UnitExists) ~= "function" then
                return nil
            end

            local function SampleUnitPosition(unitToken)
                if not UnitExists(unitToken) then
                    return nil, nil
                end

                local ok, unitX, unitY = pcall(GetPlayerMapPosition, unitToken)
                if not ok then
                    return nil, nil
                end

                unitX = NormalizeCoord(unitX)
                unitY = NormalizeCoord(unitY)
                if not unitX or not unitY then
                    return nil, nil
                end

                if unitToken ~= "player" and unitX == 0 and unitY == 0 then
                    return nil, nil
                end

                return unitX, unitY
            end

            local bestToken = nil
            local bestDistanceSq = nil

            local function EvaluateToken(unitToken)
                if type(UnitIsUnit) == "function" and UnitIsUnit(unitToken, "player") then
                    return
                end

                if type(UnitIsDeadOrGhost) == "function" and UnitIsDeadOrGhost(unitToken) then
                    return
                end

                local unitX, unitY = SampleUnitPosition(unitToken)
                if not unitX or not unitY then
                    return
                end

                local dx = point.x - unitX
                local dy = point.y - unitY
                local distanceSq = (dx * dx) + (dy * dy)

                if not bestDistanceSq or distanceSq < bestDistanceSq then
                    bestDistanceSq = distanceSq
                    bestToken = unitToken
                end
            end

            local raidCount = (type(GetNumRaidMembers) == "function") and tonumber(GetNumRaidMembers()) or 0
            if raidCount and raidCount > 0 then
                for index = 1, raidCount do
                    EvaluateToken("raid" .. tostring(index))
                end
                return bestToken
            end

            local partyCount = (type(GetNumPartyMembers) == "function") and tonumber(GetNumPartyMembers()) or 0
            if not partyCount or partyCount <= 0 then
                return nil
            end

            for index = 1, partyCount do
                EvaluateToken("party" .. tostring(index))
            end

            return bestToken
        end
    end

    local function EnsureFlatNamespaceAliases(namespaceTable, aliasPairs)
        if type(namespaceTable) ~= "table" or type(aliasPairs) ~= "table" then
            return
        end

        for i = 1, #aliasPairs do
            local pair = aliasPairs[i]
            local globalName = pair and pair[1]
            local methodName = pair and pair[2]
            if type(globalName) == "string"
                and type(methodName) == "string"
                and type(_G[globalName]) ~= "function"
                and type(namespaceTable[methodName]) == "function" then
                _G[globalName] = function(...)
                    return namespaceTable[methodName](...)
                end
            end
        end
    end

    EnsureFlatNamespaceAliases(superTrackApi, {
        { "C_SuperTrack_SetSuperTrackedQuestID", "SetSuperTrackedQuestID" },
        { "C_SuperTrack_GetSuperTrackedQuestID", "GetSuperTrackedQuestID" },
        { "C_SuperTrack_SetSuperTrackedQuestWaypointForMap", "SetSuperTrackedQuestWaypointForMap" },
        { "C_SuperTrack_GetSuperTrackedQuestWaypointForMap", "GetSuperTrackedQuestWaypointForMap" },
        { "C_SuperTrack_GetNextWaypointForMap", "GetNextWaypointForMap" },
        { "C_SuperTrack_ClearSuperTrackedQuestWaypoint", "ClearSuperTrackedQuestWaypoint" },
        { "C_SuperTrack_ClearAllSuperTracked", "ClearAllSuperTracked" },
        { "C_SuperTrack_IsSuperTrackingAnything", "IsSuperTrackingAnything" },
        { "C_SuperTrack_SetSuperTrackedUserWaypoint", "SetSuperTrackedUserWaypoint" },
        { "C_SuperTrack_IsSuperTrackingUserWaypoint", "IsSuperTrackingUserWaypoint" },
        { "C_SuperTrack_GetSuperTrackedItemName", "GetSuperTrackedItemName" },
        { "C_SuperTrack_SetSuperTrackedQuestName", "SetSuperTrackedQuestName" },
        { "C_SuperTrack_GetSuperTrackedQuestName", "GetSuperTrackedQuestName" },
        { "C_SuperTrack_GetHighestPrioritySuperTrackingType", "GetHighestPrioritySuperTrackingType" },
        { "C_SuperTrack_GetSuperTrackedContent", "GetSuperTrackedContent" },
        { "C_SuperTrack_SetSuperTrackedContent", "SetSuperTrackedContent" },
        { "C_SuperTrack_SetSuperTrackedMapPin", "SetSuperTrackedMapPin" },
        { "C_SuperTrack_GetSuperTrackedMapPin", "GetSuperTrackedMapPin" },
        { "C_SuperTrack_ClearSuperTrackedMapPin", "ClearSuperTrackedMapPin" },
        { "C_SuperTrack_ClearSuperTrackedContent", "ClearSuperTrackedContent" },
        { "C_SuperTrack_IsSuperTrackingContent", "IsSuperTrackingContent" },
        { "C_SuperTrack_IsSuperTrackingMapPin", "IsSuperTrackingMapPin" },
        { "C_SuperTrack_IsSuperTrackingQuest", "IsSuperTrackingQuest" },
        { "C_SuperTrack_IsSuperTrackingCorpse", "IsSuperTrackingCorpse" },
        { "C_SuperTrack_SetSuperTrackedVignette", "SetSuperTrackedVignette" },
        { "C_SuperTrack_GetSuperTrackedVignette", "GetSuperTrackedVignette" },
    })

    EnsureFlatNamespaceAliases(mapApi, {
        { "C_Map_CanSetUserWaypointOnMap", "CanSetUserWaypointOnMap" },
        { "C_Map_SetUserWaypoint", "SetUserWaypoint" },
        { "C_Map_GetUserWaypoint", "GetUserWaypoint" },
        { "C_Map_GetUserWaypointHyperlink", "GetUserWaypointHyperlink" },
        { "C_Map_GetUserWaypointFromHyperlink", "GetUserWaypointFromHyperlink" },
        { "C_Map_GetUserWaypointPositionForMap", "GetUserWaypointPositionForMap" },
        { "C_Map_HasUserWaypoint", "HasUserWaypoint" },
        { "C_Map_ClearUserWaypoint", "ClearUserWaypoint" },
    })

    EnsureFlatNamespaceAliases(navigationApi, {
        { "C_Navigation_GetDistance", "GetDistance" },
        { "C_Navigation_GetDistanceSquared", "GetDistanceSquared" },
        { "C_Navigation_GetFrame", "GetFrame" },
        { "C_Navigation_GetFrameState", "GetFrameState" },
        { "C_Navigation_GetProjectionForMapPoint", "GetProjectionForMapPoint" },
        { "C_Navigation_GetTargetState", "GetTargetState" },
        { "C_Navigation_HasValidScreenPosition", "HasValidScreenPosition" },
        { "C_Navigation_WasClampedToScreen", "WasClampedToScreen" },
        { "C_Navigation_GetProjectionDebugStats", "GetProjectionDebugStats" },
        { "C_Navigation_SetPlayerState", "SetPlayerState" },
        { "C_Navigation_GetPlayerState", "GetPlayerState" },
        { "C_Navigation_GetNearestPartyMemberToken", "GetNearestPartyMemberToken" },
    })

    -- C_QuestLog namespace: wire native flat-global exports into the table so that
    -- code using dot-notation (C_QuestLog.IsComplete etc.) works on WotLK.
    local nativeQuestLogIsComplete = type(_G.C_QuestLog_IsComplete) == "function" and _G.C_QuestLog_IsComplete or nil
    local nativeQuestLogGetQuestsOnMap = type(_G.C_QuestLog_GetQuestsOnMap) == "function" and _G.C_QuestLog_GetQuestsOnMap or nil
    local nativeQuestLogGetQuestIDForLogIndex = type(_G.C_QuestLog_GetQuestIDForQuestLogIndex) == "function" and _G.C_QuestLog_GetQuestIDForQuestLogIndex or nil
    local nativeQuestLogGetQuestIDForWatchIndex = type(_G.C_QuestLog_GetQuestIDForQuestWatchIndex) == "function" and _G.C_QuestLog_GetQuestIDForQuestWatchIndex or nil
    local nativeQuestLogReadyForTurnIn = type(_G.C_QuestLog_ReadyForTurnIn) == "function" and _G.C_QuestLog_ReadyForTurnIn or nil
    local nativeQuestLogGetQuestAdditionalHighlights = type(_G.C_QuestLog_GetQuestAdditionalHighlights) == "function" and _G.C_QuestLog_GetQuestAdditionalHighlights or nil

    if type(questLogApi.IsComplete) ~= "function" then
        questLogApi.IsComplete = function(questId)
            if not nativeQuestLogIsComplete then
                return nil
            end
            local ok, result = pcall(nativeQuestLogIsComplete, questId)
            if not ok then
                return nil
            end
            return result
        end
    end

    if type(questLogApi.GetQuestsOnMap) ~= "function" then
        questLogApi.GetQuestsOnMap = function(mapId)
            if not nativeQuestLogGetQuestsOnMap then
                return nil
            end
            local ok, result = pcall(nativeQuestLogGetQuestsOnMap, mapId)
            if not ok then
                return nil
            end
            return result
        end
    end

    if type(questLogApi.GetQuestIDForQuestLogIndex) ~= "function" then
        questLogApi.GetQuestIDForQuestLogIndex = function(questLogIndex)
            if not nativeQuestLogGetQuestIDForLogIndex then
                return nil
            end
            local ok, result = pcall(nativeQuestLogGetQuestIDForLogIndex, questLogIndex)
            if not ok then
                return nil
            end
            return result
        end
    end

    if type(questLogApi.GetQuestIDForQuestWatchIndex) ~= "function" then
        questLogApi.GetQuestIDForQuestWatchIndex = function(watchIndex)
            if not nativeQuestLogGetQuestIDForWatchIndex then
                return nil
            end
            local ok, result = pcall(nativeQuestLogGetQuestIDForWatchIndex, watchIndex)
            if not ok then
                return nil
            end
            return result
        end
    end

    if type(questLogApi.ReadyForTurnIn) ~= "function" then
        questLogApi.ReadyForTurnIn = function(questId)
            if nativeQuestLogReadyForTurnIn then
                local ok, result = pcall(nativeQuestLogReadyForTurnIn, questId)
                if ok then
                    return result == true
                end
            end

            if questLogApi.IsComplete then
                local complete = questLogApi.IsComplete(questId)
                return complete == 1 or complete == true
            end

            return false
        end
    end

    if type(questLogApi.GetQuestAdditionalHighlights) ~= "function" then
        questLogApi.GetQuestAdditionalHighlights = function(questId)
            if nativeQuestLogGetQuestAdditionalHighlights then
                local ok, uiMapID, worldQuests, worldQuestsElite, dungeons, treasures = pcall(nativeQuestLogGetQuestAdditionalHighlights, questId)
                if ok then
                    return uiMapID, worldQuests, worldQuestsElite, dungeons, treasures
                end
            end

            return nil, false, false, false, false
        end
    end

    EnsureFlatNamespaceAliases(questLogApi, {
        { "C_QuestLog_IsComplete", "IsComplete" },
        { "C_QuestLog_GetQuestsOnMap", "GetQuestsOnMap" },
        { "C_QuestLog_GetQuestIDForQuestLogIndex", "GetQuestIDForQuestLogIndex" },
        { "C_QuestLog_GetQuestIDForQuestWatchIndex", "GetQuestIDForQuestWatchIndex" },
        { "C_QuestLog_ReadyForTurnIn", "ReadyForTurnIn" },
        { "C_QuestLog_GetQuestAdditionalHighlights", "GetQuestAdditionalHighlights" },
    })
end

local function ClearQuestPoiCache()
    state.questPoiCache = {}
    state.questPoiLocks = {}
end

local function ClearQuestPoiCacheKeepLocks()
    state.questPoiCache = {}
end

local function ClearQuestPoiCacheForQuest(questId)
    questId = tonumber(questId)
    if not questId or questId <= 0 then
        return
    end

    if state.questPoiCache then
        state.questPoiCache[questId] = nil
    end

    if state.questPoiLocks then
        state.questPoiLocks[questId] = nil
    end
end

local function ClearQuestPoiCacheForQuestKeepLock(questId)
    questId = tonumber(questId)
    if not questId or questId <= 0 then
        return
    end

    if state.questPoiCache then
        state.questPoiCache[questId] = nil
    end
end

local function SetQuestPoiLock(questId, x, y, mapId, source, playerX, playerY)
    questId = tonumber(questId)
    if not questId or questId <= 0 then
        return
    end

    x = NormalizeCoord(x)
    y = NormalizeCoord(y)
    if not x or not y then
        return
    end

    if not state.questPoiLocks then
        state.questPoiLocks = {}
    end

    state.questPoiLocks[questId] = {
        x = x,
        y = y,
        mapId = mapId,
        source = source,
        updatedAt = GetTime() or 0,
        playerX = NormalizeCoord(playerX),
        playerY = NormalizeCoord(playerY),
    }
end

local function GetQuestPoiLock(questId, mapId, playerX, playerY)
    questId = tonumber(questId)
    if not questId or questId <= 0 then
        return nil, nil, nil
    end

    local lock = state.questPoiLocks and state.questPoiLocks[questId]
    if not lock then
        return nil, nil, nil
    end

    if mapId and lock.mapId and lock.mapId ~= mapId then
        return nil, nil, nil
    end

    local now = GetTime() or 0
    if (now - (lock.updatedAt or 0)) > QUEST_POI_LOCK_MAX_AGE_SEC then
        -- Age expiry: force a re-pick (return nil) but KEEP the record as a stale
        -- reference. The re-pick uses it as the held point for switch hysteresis,
        -- so two near-equidistant objective areas don't flip the marker every
        -- lock cycle as the player walks along their midline.
        lock.stale = true
        return nil, nil, nil
    end

    if mapId
        and lock.mapId == mapId
        and type(lock.playerX) == "number"
        and type(lock.playerY) == "number"
        and type(playerX) == "number"
        and type(playerY) == "number" then
        local movedYards = ComputeDistanceYards(mapId, lock.playerX, lock.playerY, playerX, playerY)
        if movedYards and movedYards > QUEST_POI_LOCK_MAX_DRIFT_YARDS then
            state.questPoiLocks[questId] = nil
            return nil, nil, nil
        end
    end

    return lock.x, lock.y, lock.source
end

local function AddQuestPoiCachePoint(questId, x, y, mapId, source, worldZ)
    questId = tonumber(questId)
    if not questId or questId <= 0 then
        return
    end

    x = NormalizeCoord(x)
    y = NormalizeCoord(y)
    if not x or not y then
        return
    end

    if not state.questPoiCache then
        state.questPoiCache = {}
    end

    local bucket = state.questPoiCache[questId]
    if not bucket then
        bucket = {
            points = {},
            keys = {},
            boundaryPoints = {},
            boundaryKeys = {},
            updatedAt = 0,
        }
        state.questPoiCache[questId] = bucket
    end

    local key = string.format("%s:%.4f:%.4f", tostring(mapId or "n/a"), x, y)
    if bucket.keys[key] then
        return
    end

    bucket.keys[key] = true
    table.insert(bucket.points, {
        x = x,
        y = y,
        mapId = mapId,
        source = source,
        -- True world height (from QuestMapData spawn data) so the native
        -- supertracker projection can pin the marker on the real ground.
        worldZ = tonumber(worldZ),
    })
    bucket.updatedAt = GetTime() or 0
end

-- The nearest world-Z the quest's cached POIs know for a picked map point. The
-- cluster/lock machinery between the cache and the final target does not carry
-- Z, so resolve it by proximity to the final visual coordinates instead.
local function FindCachedWorldZ(questId, mapId, x, y)
    questId = tonumber(questId)
    if not questId or questId <= 0 or not x or not y then
        return nil
    end
    local bucket = state.questPoiCache and state.questPoiCache[questId]
    if not bucket or type(bucket.points) ~= "table" then
        return nil
    end
    local bestZ, bestDistSq
    for i = 1, #bucket.points do
        local point = bucket.points[i]
        if point and point.worldZ and (not mapId or point.mapId == mapId) then
            local dx = (point.x or 0) - x
            local dy = (point.y or 0) - y
            local distSq = (dx * dx) + (dy * dy)
            if not bestDistSq or distSq < bestDistSq then
                bestDistSq = distSq
                bestZ = point.worldZ
            end
        end
    end
    -- Only trust a height sampled reasonably close to the picked point.
    if bestDistSq and bestDistSq <= (0.08 * 0.08) then
        return bestZ
    end
    return nil
end

local function AddQuestPoiBoundaryPoints(questId, points, mapId, source)
    questId = tonumber(questId)
    if not questId or questId <= 0 or type(points) ~= "table" then
        return
    end

    if not state.questPoiCache then
        state.questPoiCache = {}
    end

    local bucket = state.questPoiCache[questId]
    if not bucket then
        bucket = {
            points = {},
            keys = {},
            boundaryPoints = {},
            boundaryKeys = {},
            updatedAt = 0,
        }
        state.questPoiCache[questId] = bucket
    end

    bucket.boundaryPoints = bucket.boundaryPoints or {}
    bucket.boundaryKeys = bucket.boundaryKeys or {}

    local inserted = 0
    for i = 1, #points do
        local point = points[i]
        local x = point and NormalizeCoord(point.x)
        local y = point and NormalizeCoord(point.y)
        if x and y then
            local pointMapId = tonumber((point and point.mapId) or mapId)
            if pointMapId and pointMapId <= 0 then
                pointMapId = nil
            end
            local groupKey = tostring((point and point.groupKey) or source or point.source or "default")
            local key = string.format("%s:%s:%.4f:%.4f", tostring(pointMapId or "n/a"), groupKey, x, y)
            if not bucket.boundaryKeys[key] then
                bucket.boundaryKeys[key] = true
                table.insert(bucket.boundaryPoints, {
                    x = x,
                    y = y,
                    mapId = pointMapId,
                    source = source or point.source,
                    groupKey = groupKey,
                })
                inserted = inserted + 1
            end
        end
    end

    if inserted > 0 then
        bucket.updatedAt = GetTime() or 0
    end
end

local function GetCachedQuestPoiBoundaryPoints(questId, mapId, anchorX, anchorY)
    questId = tonumber(questId)
    if not questId or questId <= 0 then
        return nil
    end

    local bucket = state.questPoiCache and state.questPoiCache[questId]
    if not bucket or not bucket.boundaryPoints or #bucket.boundaryPoints < 3 then
        return nil
    end

    local currentMapId = mapId
    if not currentMapId and type(GetCurrentMapAreaID) == "function" then
        currentMapId = GetCurrentMapAreaID()
    end

    local selected = {}
    local grouped = {}
    local groupOrder = {}
    local hasGroups = false

    for i = 1, #bucket.boundaryPoints do
        local point = bucket.boundaryPoints[i]
        if not currentMapId or not point.mapId or point.mapId == currentMapId then
            local selectedPoint = {
                x = point.x,
                y = point.y,
            }
            table.insert(selected, selectedPoint)

            local groupKey = point.groupKey
            if groupKey and groupKey ~= "" then
                hasGroups = true
            else
                groupKey = "__default"
            end

            local group = grouped[groupKey]
            if not group then
                group = {
                    points = {},
                    sumX = 0,
                    sumY = 0,
                }
                grouped[groupKey] = group
                table.insert(groupOrder, group)
            end

            table.insert(group.points, selectedPoint)
            group.sumX = group.sumX + point.x
            group.sumY = group.sumY + point.y
        end
    end

    if #selected < 3 then
        return nil
    end

    if hasGroups then
        local bestGroup
        local bestMetric

        for i = 1, #groupOrder do
            local group = groupOrder[i]
            local pointCount = #group.points
            if pointCount >= 3 then
                local centerX = group.sumX / pointCount
                local centerY = group.sumY / pointCount
                local metric

                if anchorX and anchorY then
                    local dx = centerX - anchorX
                    local dy = centerY - anchorY
                    metric = (dx * dx) + (dy * dy)
                else
                    metric = -pointCount
                end

                if not bestGroup
                    or metric < bestMetric
                    or (metric == bestMetric and pointCount > #bestGroup.points) then
                    bestGroup = group
                    bestMetric = metric
                end
            end
        end

        if bestGroup and #bestGroup.points >= 3 then
            local centerX = 0
            local centerY = 0

            for i = 1, #bestGroup.points do
                centerX = centerX + bestGroup.points[i].x
                centerY = centerY + bestGroup.points[i].y
            end

            centerX = centerX / #bestGroup.points
            centerY = centerY / #bestGroup.points

            table.sort(bestGroup.points, function(a, b)
                return Atan2(a.y - centerY, a.x - centerX) < Atan2(b.y - centerY, b.x - centerX)
            end)

            return bestGroup.points
        end
    end

    local cx, cy = 0, 0
    for i = 1, #selected do
        cx = cx + selected[i].x
        cy = cy + selected[i].y
    end
    cx = cx / #selected
    cy = cy / #selected

    table.sort(selected, function(a, b)
        return Atan2(a.y - cy, a.x - cx) < Atan2(b.y - cy, b.x - cx)
    end)

    return selected
end

local function GetPoiCoordsFromButtonAnchor(button)
    if not button
        or type(button.GetPoint) ~= "function"
        or not WorldMapDetailFrame
        or type(WorldMapDetailFrame.GetWidth) ~= "function"
        or type(WorldMapDetailFrame.GetHeight) ~= "function" then
        return nil, nil
    end

    local width = WorldMapDetailFrame:GetWidth()
    local height = WorldMapDetailFrame:GetHeight()
    if not width or width <= 0 or not height or height <= 0 then
        return nil, nil
    end

    local _, _, _, x, y = button:GetPoint()
    if type(x) ~= "number" or type(y) ~= "number" then
        return nil, nil
    end

    local detailScale = (type(WorldMapDetailFrame.GetScale) == "function") and WorldMapDetailFrame:GetScale() or 1
    local buttonScale = (type(button.GetScale) == "function") and button:GetScale() or 1
    if not buttonScale or buttonScale == 0 then
        buttonScale = 1
    end

    local scale = detailScale / buttonScale
    local cx = (x / scale) / width
    local cy = (-y / scale) / height
    return NormalizeCoord(cx), NormalizeCoord(cy)
end

local FindQuestLogIndexByQuestId
local IsQuestLogIndexCompleted

-- Points closer than this are treated as belonging to the same objective area.
local QUEST_POI_CLUSTER_THRESHOLD_YARDS = 160

local function GetCachedQuestPoiClusterAnchor(questId, mapId, fallbackX, fallbackY)
    questId = tonumber(questId)
    if not questId or questId <= 0 then
        return fallbackX, fallbackY, nil, 0
    end

    local bucket = state.questPoiCache and state.questPoiCache[questId]
    if not bucket or not bucket.points or #bucket.points == 0 then
        return fallbackX, fallbackY, nil, 0
    end

    local currentMapId = mapId
    if not currentMapId and type(GetCurrentMapAreaID) == "function" then
        currentMapId = GetCurrentMapAreaID()
    end

    local selected = {}
    for i = 1, #bucket.points do
        local point = bucket.points[i]
        if point and point.x and point.y and (not currentMapId or not point.mapId or point.mapId == currentMapId) then
            table.insert(selected, point)
        end
    end

    local pointCount = #selected
    if pointCount == 0 then
        return fallbackX, fallbackY, nil, 0
    end

    if pointCount == 1 then
        return selected[1].x, selected[1].y, nil, 1
    end

    -- Blizzlike multi-area handling: a quest's objective points are often spread
    -- across several distinct areas. Averaging them all into one center lands the
    -- marker "between" the areas with a huge radius, so instead greedily cluster
    -- nearby points and anchor to the cluster nearest the active target point (which
    -- is the area closest to the player). This mirrors how the live QuestPOI system
    -- shows one blob per objective area and super-tracks the nearest.
    local clusters = {}
    for i = 1, pointCount do
        local point = selected[i]
        local assigned = nil
        for c = 1, #clusters do
            local cluster = clusters[c]
            local distanceYards = ComputeDistanceYards(currentMapId, cluster.cx, cluster.cy, point.x, point.y)
            if distanceYards and distanceYards <= QUEST_POI_CLUSTER_THRESHOLD_YARDS then
                assigned = cluster
                break
            end
        end
        if not assigned then
            assigned = { points = {}, sumX = 0, sumY = 0, cx = point.x, cy = point.y }
            table.insert(clusters, assigned)
        end
        table.insert(assigned.points, point)
        assigned.sumX = assigned.sumX + point.x
        assigned.sumY = assigned.sumY + point.y
        assigned.cx = assigned.sumX / #assigned.points
        assigned.cy = assigned.sumY / #assigned.points
    end

    -- Pick the cluster nearest the reference point (the nearest individual POI to the
    -- player, as already chosen by GetCachedQuestPoiCoords).
    local refX = fallbackX or selected[1].x
    local refY = fallbackY or selected[1].y
    local best, bestMetric
    for c = 1, #clusters do
        local cluster = clusters[c]
        local distanceYards = ComputeDistanceYards(currentMapId, refX, refY, cluster.cx, cluster.cy) or 0
        if not bestMetric or distanceYards < bestMetric then
            bestMetric = distanceYards
            best = cluster
        end
    end

    if not best then
        return fallbackX, fallbackY, nil, 0
    end

    local count = #best.points
    if count == 1 then
        return best.cx, best.cy, nil, 1
    end

    local maxRadius = 0
    for i = 1, count do
        local point = best.points[i]
        local distanceYards = ComputeDistanceYards(currentMapId, best.cx, best.cy, point.x, point.y)
        if distanceYards and distanceYards > maxRadius then
            maxRadius = distanceYards
        end
    end

    if maxRadius > 0 then
        maxRadius = math_max(maxRadius + 25, 45)
    else
        maxRadius = nil
    end

    return best.cx, best.cy, maxRadius, count
end

local function CacheQuestPoiDisplayEntry(parentName, buttonType, buttonIndex, questId)
    local qid = tonumber(questId)
    if not qid or qid <= 0 then
        return
    end

    local mapId = (type(GetCurrentMapAreaID) == "function") and GetCurrentMapAreaID() or nil

    if type(QuestPOIGetIconInfo) == "function" then
        local iconInfo = { QuestPOIGetIconInfo(buttonIndex) }
        local x, y = ParseQuestPoiCoords(unpack(iconInfo))
        if x and y then
            AddQuestPoiCachePoint(qid, x, y, mapId, "display-index")
        end
        local boundaryPoints = ParseQuestPoiBoundaryPoints(unpack(iconInfo))
        if boundaryPoints then
            AddQuestPoiBoundaryPoints(qid, boundaryPoints, mapId, "display-index")
        end
    end

    local buttonName = "poi" .. tostring(parentName or "") .. tostring(buttonType or "") .. "_" .. tostring(buttonIndex or "")
    local poiButton = _G and _G[buttonName] or nil
    if not state.questPoiButtons then
        state.questPoiButtons = {}
    end
    state.questPoiButtons[buttonName] = { questId = qid }
    if poiButton then
        local questLogIndex = FindQuestLogIndexByQuestId(qid)
        state.questPoiButtons[buttonName].questLogIndex = questLogIndex
        if poiButton.GetName then
            local actualName = poiButton:GetName()
            if actualName and actualName ~= "" then
                state.questPoiButtons[actualName] = {
                    questId = qid,
                    questLogIndex = questLogIndex,
                }
            end
        end
        poiButton.questId = qid
        poiButton.questID = qid
        poiButton.questLogIndex = questLogIndex
        poiButton.questIndex = questLogIndex
        if poiButton.GetChildren then
            local children = { poiButton:GetChildren() }
            for i = 1, #children do
                local child = children[i]
                child.questId = qid
                child.questID = qid
                child.questLogIndex = questLogIndex
                child.questIndex = questLogIndex
            end
        end
    end
    local ax, ay = GetPoiCoordsFromButtonAnchor(poiButton)
    if ax and ay then
        AddQuestPoiCachePoint(qid, ax, ay, mapId, "display-anchor")
    end
end

local function GetCachedQuestPoiCoords(questId, playerX, playerY, mapId)
    questId = tonumber(questId)
    if not questId or questId <= 0 then
        return nil, nil, nil
    end

    local bucket = state.questPoiCache and state.questPoiCache[questId]
    if not bucket or not bucket.points or #bucket.points == 0 then
        return nil, nil, nil
    end

    local currentMapId = mapId
    if not currentMapId and type(GetCurrentMapAreaID) == "function" then
        currentMapId = GetCurrentMapAreaID()
    end

    local bestX, bestY, bestMetric
    local pointsOnMap = 0

    local function ConsiderPoint(point, fallbackMetric)
        local metric
        if playerX and playerY then
            local dx = point.x - playerX
            local dy = point.y - playerY
            metric = (dx * dx) + (dy * dy)
        else
            metric = fallbackMetric
        end

        if not bestMetric or metric < bestMetric then
            bestMetric = metric
            bestX = point.x
            bestY = point.y
        end
    end

    for i = 1, #bucket.points do
        local point = bucket.points[i]
        if not currentMapId or not point.mapId or point.mapId == currentMapId then
            pointsOnMap = pointsOnMap + 1
            ConsiderPoint(point, i)
        end
    end

    if pointsOnMap > 0 then
        return bestX, bestY, pointsOnMap
    end

    -- Do not reuse POIs from different maps; normalized coords are map-local.
    return nil, nil, 0
end

-- Seed the live POI cache from the static QuestMapData DB (the same source the
-- world-map pins use). On realms that do not stream live QuestPOI blobs the
-- native QuestPOIGetIconInfo path returns nothing, which previously left the
-- minimap/HUD with no coordinates while the world map drew correct pins from
-- QuestMapData -- hence the two being out of sync. Seeding the cache from the
-- same source keeps every surface aligned and lets the existing
-- cluster/boundary/nearest machinery work unchanged.
-- Returns true when at least one usable point was added to the cache.
local function SeedQuestPoiCacheFromMapData(questId, mapId, preferTurnIn)
    questId = tonumber(questId)
    if not questId or questId <= 0 then
        return false
    end

    local mapData = addon.QuestMapData and addon.QuestMapData.quests
    local quest = mapData and mapData[questId]
    if type(quest) ~= "table" then
        -- Not in the generated table (content added after the last generator
        -- run): ask the server to resolve it live (QNAV, deduped per session).
        -- The reply injects a QuestMapData-shaped entry, so the next update
        -- tick seeds normally.
        if type(Navigation.RequestQnavQuestResolve) == "function" then
            Navigation.RequestQnavQuestResolve(questId)
        end
        return false
    end

    local seededAny = false
    local seededOnMap = false

    local function SeedMarkerList(list, source)
        if type(list) ~= "table" then
            return
        end
        for i = 1, #list do
            local marker = list[i]
            -- QuestMapData stores raw WorldMapArea ids; the cache/player map use UI
            -- map ids (WorldMapArea.ID + 1), so convert before storing/comparing.
            local markerMapId = addon:UiMapIdFromWorldMapAreaId(marker and marker.m)
            local x = marker and tonumber(marker.x)
            local y = marker and tonumber(marker.y)
            if markerMapId and markerMapId > 0 and x and y then
                AddQuestPoiCachePoint(questId, x, y, markerMapId, source, marker and marker.z)
                seededAny = true
                if not mapId or markerMapId == mapId then
                    seededOnMap = true
                end
            end
        end
    end

    -- Active quests navigate to their objectives; completed quests navigate to
    -- the turn-in NPC. Fall back to the other list (and finally the quest start)
    -- when nothing on the current map is available.
    if preferTurnIn then
        SeedMarkerList(quest.r, "mapdata-turnin")
        if not seededOnMap then
            SeedMarkerList(quest.o, "mapdata-objective")
        end
    else
        SeedMarkerList(quest.o, "mapdata-objective")
        if not seededOnMap then
            SeedMarkerList(quest.r, "mapdata-turnin")
        end
    end

    if not seededOnMap then
        SeedMarkerList(quest.s, "mapdata-start")
    end

    return seededAny
end

-- Resolve the native cross-map translator (added by WotLK-Extensions). Returns a
-- function(srcMapID, srcX, srcY, dstMapID) -> dstX, dstY in the destination map's
-- space (unclamped, same-continent only) or nil when the export is unavailable.
local function ResolveMapPointTranslator()
    return rawget(_G, "TranslateMapPointToMap")
        or rawget(_G, "C_Map_TranslateMapPointToMap")
end

-- Cross-zone fallback: when a quest's objective/turn-in lives on a different map
-- than the player, project the nearest such marker into the player's current map
-- space (unclamped) so the HUD arrow and minimap edge pin point across the zone
-- boundary. Same-continent only; returns nil otherwise (no usable direction).
local function GetCrossMapQuestPoiCoords(questId, mapId, playerX, playerY, preferTurnIn)
    questId = tonumber(questId)
    mapId = tonumber(mapId)
    if not questId or questId <= 0 or not mapId or mapId <= 0 then
        return nil, nil
    end

    local translate = ResolveMapPointTranslator()
    if type(translate) ~= "function" then
        return nil, nil
    end

    local mapData = addon.QuestMapData and addon.QuestMapData.quests
    local quest = mapData and mapData[questId]
    if type(quest) ~= "table" then
        return nil, nil
    end

    local bestX, bestY, bestMetric

    local function Consider(list)
        if type(list) ~= "table" then
            return
        end
        for i = 1, #list do
            local marker = list[i]
            -- Convert QuestMapData's raw WorldMapArea id to a UI map id so it lines
            -- up with the current map id and the native translator's expectations.
            local markerMapId = addon:UiMapIdFromWorldMapAreaId(marker and marker.m)
            local x = marker and tonumber(marker.x)
            local y = marker and tonumber(marker.y)
            if markerMapId and markerMapId > 0 and markerMapId ~= mapId and x and y then
                local ok, tx, ty = pcall(translate, markerMapId, x, y, mapId)
                if ok and tonumber(tx) and tonumber(ty) then
                    local metric
                    if playerX and playerY then
                        local dx = tx - playerX
                        local dy = ty - playerY
                        metric = (dx * dx) + (dy * dy)
                    else
                        metric = i
                    end
                    if not bestMetric or metric < bestMetric then
                        bestMetric = metric
                        bestX = tx
                        bestY = ty
                    end
                end
            end
        end
    end

    if preferTurnIn then
        Consider(quest.r)
        if not bestX then
            Consider(quest.o)
        end
    else
        Consider(quest.o)
        if not bestX then
            Consider(quest.r)
        end
    end

    if not bestX then
        Consider(quest.s)
    end

    return bestX, bestY
end

local function GetQuestPoiCoordsFromLogIndex(questLogIndex, playerX, playerY, mapId, options)
    options = options or {}
    local bypassCache = options.bypassCache == true
    local bypassLock = options.bypassLock == true or bypassCache

    local questId = GetQuestIdFromLogIndex(questLogIndex)
    local activeMapId = mapId or ((type(GetCurrentMapAreaID) == "function") and GetCurrentMapAreaID() or nil)

    if options.clearQuestCache == true then
        ClearQuestPoiCacheForQuest(questId)
    end

    if not bypassLock then
        local lockX, lockY = GetQuestPoiLock(questId, activeMapId, playerX, playerY)
        if lockX and lockY then
            return lockX, lockY, questId, "poi-lock"
        end
    end

    if not bypassCache then
        local cachedX, cachedY, cachedCount = GetCachedQuestPoiCoords(questId, playerX, playerY, mapId)
        if cachedX and cachedY then
            -- Cluster-switch hysteresis (Ascension does this natively; we do it here):
            -- when a stale lock still points at a different objective area, only jump
            -- to the fresh nearest pick if it is MEANINGFULLY closer (>=15% or >=40yd),
            -- otherwise keep tracking the held area. Prevents the marker ping-ponging
            -- between two near-equidistant quest areas while the player walks between.
            local prev = state.questPoiLocks and state.questPoiLocks[questId]
            if prev and prev.stale and prev.mapId == activeMapId
                and type(playerX) == "number" and type(playerY) == "number"
                and (math_abs(prev.x - cachedX) > 0.0005 or math_abs(prev.y - cachedY) > 0.0005) then
                local prevDist = ComputeDistanceYards(activeMapId, playerX, playerY, prev.x, prev.y)
                local newDist = ComputeDistanceYards(activeMapId, playerX, playerY, cachedX, cachedY)
                if prevDist and newDist
                    and not (newDist < prevDist * 0.85 or newDist <= prevDist - 40) then
                    cachedX, cachedY = prev.x, prev.y
                end
            end

            SetQuestPoiLock(questId, cachedX, cachedY, activeMapId, "cache", playerX, playerY)
            if cachedCount and cachedCount > 1 then
                return cachedX, cachedY, questId, "poi-cache-multi"
            end
            return cachedX, cachedY, questId, "poi-cache"
        end
    end

    if activeMapId then
        local mapQuests = ShimGetQuestsOnMap(activeMapId)
        if type(mapQuests) == "table" then
            for _, info in pairs(mapQuests) do
                if info and tonumber(info.questID) == questId then
                    local mapBoundary = ParseQuestPoiBoundaryPoints(info)
                    if mapBoundary then
                        AddQuestPoiBoundaryPoints(questId, mapBoundary, activeMapId, "quests-on-map")
                    end

                    local mapX = NormalizeCoord(info.x)
                    local mapY = NormalizeCoord(info.y)
                    if mapX and mapY then
                        AddQuestPoiCachePoint(questId, mapX, mapY, activeMapId, "quests-on-map")
                    end
                    break
                end
            end
        end
    end

    if type(QuestPOIGetIconInfo) == "function" then
        -- Prefer quest-log-index lookup first for 3.3.5 tracker-selected quests.
        local logIndexInfo = { QuestPOIGetIconInfo(questLogIndex) }
        local qx, qy = ParseQuestPoiCoords(unpack(logIndexInfo))
        local logIndexBoundary = ParseQuestPoiBoundaryPoints(unpack(logIndexInfo))
        if logIndexBoundary then
            AddQuestPoiBoundaryPoints(questId, logIndexBoundary, activeMapId, "log-index")
        end
        if qx and qy then
            AddQuestPoiCachePoint(questId, qx, qy, activeMapId, "log-index")
            SetQuestPoiLock(questId, qx, qy, activeMapId, "log-index", playerX, playerY)
            return qx, qy, questId, "log-index"
        end

        if questId ~= questLogIndex then
            local questIdInfo = { QuestPOIGetIconInfo(questId) }
            qx, qy = ParseQuestPoiCoords(unpack(questIdInfo))
            local questIdBoundary = ParseQuestPoiBoundaryPoints(unpack(questIdInfo))
            if questIdBoundary then
                AddQuestPoiBoundaryPoints(questId, questIdBoundary, activeMapId, "quest-id")
            end
            if qx and qy then
                AddQuestPoiCachePoint(questId, qx, qy, activeMapId, "quest-id")
                SetQuestPoiLock(questId, qx, qy, activeMapId, "quest-id", playerX, playerY)
                return qx, qy, questId, "quest-id"
            end
        end
    end

    -- Final fallback: derive coordinates from the static QuestMapData DB so the
    -- minimap and HUD stay in sync with the world-map pins when no live POI data
    -- is available. This is the dominant path on realms without QuestPOI blobs.
    if questId and questId > 0 then
        local preferTurnIn = IsQuestLogIndexCompleted and IsQuestLogIndexCompleted(questLogIndex) or false
        if SeedQuestPoiCacheFromMapData(questId, activeMapId, preferTurnIn) then
            local seededX, seededY, seededCount = GetCachedQuestPoiCoords(questId, playerX, playerY, mapId)
            if seededX and seededY then
                if not bypassLock then
                    SetQuestPoiLock(questId, seededX, seededY, activeMapId, "mapdata", playerX, playerY)
                end
                if seededCount and seededCount > 1 then
                    return seededX, seededY, questId, "mapdata-multi"
                end
                return seededX, seededY, questId, "mapdata"
            end
        end

        -- Cross-zone: the objective is on another map. Project it into the current
        -- map (unclamped) so the arrow/edge pin point across the zone boundary.
        -- Returned directly without caching/locking: the value is player-relative
        -- and extrapolated, so it must be recomputed as the player moves.
        local xmapX, xmapY = GetCrossMapQuestPoiCoords(questId, activeMapId, playerX, playerY, preferTurnIn)
        if xmapX and xmapY then
            return xmapX, xmapY, questId, "mapdata-xmap"
        end
    end

    return nil, nil, questId, nil
end

local function IsQuestLogIndexCandidate(value)
    if type(value) ~= "number" then
        return false, nil
    end
    if value <= 0 or value ~= math_floor(value) then
        return false, nil
    end

    local questLogIndex = value

    if type(GetQuestLogTitle) ~= "function" then
        return true, questLogIndex
    end

    local title, _, _, _, isHeader = GetQuestLogTitle(questLogIndex)
    if title and not isHeader then
        return true, questLogIndex
    end

    return false, nil
end

local function ResolveQuestLogIndexFromWatchInfo(watchIndex)
    if type(GetQuestWatchInfo) ~= "function" then
        return nil
    end

    local a, b, c, d, e, f, g, h = GetQuestWatchInfo(watchIndex)
    local candidates = { a, b, c, d, e, f, g, h }

    for i = 1, 8 do
        local ok, questLogIndex = IsQuestLogIndexCandidate(candidates[i])
        if ok then
            return questLogIndex
        end
    end

    return nil
end

local function ResolveQuestLogIndexFromWatchIndex(watchIndex)
    if type(GetQuestIndexForWatch) == "function" then
        local watchQuestLogIndex = GetQuestIndexForWatch(watchIndex)
        local ok, questLogIndex = IsQuestLogIndexCandidate(watchQuestLogIndex)
        if ok then
            return questLogIndex
        end
    end

    return ResolveQuestLogIndexFromWatchInfo(watchIndex)
end

local function ScoreQuestTarget(playerX, playerY, qx, qy, fallback)
    if playerX and playerY then
        local dx = qx - playerX
        local dy = qy - playerY
        return (dx * dx) + (dy * dy)
    end

    return fallback or 0
end

local function GetQuestTitleFromLogIndex(questLogIndex)
    if type(GetQuestLogTitle) ~= "function" then
        return "Quest " .. tostring(questLogIndex), false
    end

    local title, _, _, _, isHeader = GetQuestLogTitle(questLogIndex)
    return title, isHeader
end

IsQuestLogIndexCompleted = function(questLogIndex)
    if type(GetQuestLogTitle) ~= "function" then
        return false
    end

    local _, _, _, _, isHeader, isCollapsed, isComplete = GetQuestLogTitle(questLogIndex)
    if isHeader then
        return false
    end

    local completion = isComplete
    if completion == nil and type(isCollapsed) == "number" then
        completion = isCollapsed
    end

    if type(completion) == "number" then
        return completion > 0
    end

    if type(completion) == "boolean" then
        return completion
    end

    if type(completion) == "string" then
        local lower = string.lower(completion)
        return lower == "1" or lower == "true" or lower:find("complete", 1, true) ~= nil
    end

    return false
end

FindQuestLogIndexByQuestId = function(questId)
    if not questId or questId <= 0 then
        return nil
    end
    if type(GetNumQuestLogEntries) ~= "function" or type(GetQuestLogTitle) ~= "function" then
        return nil
    end

    -- GetNumQuestLogEntries counts the shown lines only. Quests under a
    -- collapsed header are sorted behind them and still have a title.
    local numEntries = GetNumQuestLogEntries() or 0
    local i = 1
    while true do
        local title, _, _, _, isHeader = GetQuestLogTitle(i)
        if i > numEntries and (not title or title == "" or i > 200) then
            return nil
        end
        if title and not isHeader and GetQuestIdFromLogIndex(i) == questId then
            return i
        end
        i = i + 1
    end
end

local function GetQuestLogInfo(questLogIndex)
    questLogIndex = tonumber(questLogIndex)
    if not questLogIndex or questLogIndex <= 0
        or type(GetQuestLogTitle) ~= "function" then
        return nil
    end

    local title, level, tag, suggestedGroup, isHeader, _, isComplete, frequency, questIdFromApi = GetQuestLogTitle(questLogIndex)
    if not title or isHeader then
        return nil
    end

    local questId = tonumber(questIdFromApi)
    if not questId or questId <= 0 then
        questId = GetQuestIdFromLogIndex(questLogIndex)
    end

    local stockIsDaily = (frequency == true or frequency == 1)
    local recurrenceType = GetRecurringQuestType(questId, title)
    if not recurrenceType and stockIsDaily then
        recurrenceType = "daily"
    end

    local isWeekly = recurrenceType == "weekly"
    local isRecurring = recurrenceType == "daily" or isWeekly

    return {
        questLogIndex = questLogIndex,
        questId = questId,
        title = title,
        level = tonumber(level),
        tag = tag,
        suggestedGroup = tonumber(suggestedGroup),
        isComplete = (isComplete == true or isComplete == 1),
        isDaily = stockIsDaily or isRecurring,
        isWeekly = isWeekly,
        isRecurring = isRecurring,
        recurrenceType = recurrenceType,
    }
end

local function EstimateQuestPoiBoundaryRadius(questLogIndex, centerX, centerY)
    if not questLogIndex or questLogIndex <= 0 then
        return 50
    end

    local info = GetQuestLogInfo(questLogIndex)
    if not info then
        return 50
    end

    local baseRadius = 50
    if info.level then
        baseRadius = 30 + math_min(info.level * 2, 80)
    end

    local frequency = (info.isDaily and 1.2) or 1.0
    local completeness = (info.isComplete and 0.8) or 1.0

    return math_max(baseRadius * frequency * completeness, 20)
end

local function EstimateQuestPoiBoundaryRadiusFromPolygon(mapId, centerX, centerY, boundaryPoints)
    if not centerX or not centerY or type(boundaryPoints) ~= "table" or #boundaryPoints < 3 then
        return nil
    end

    local maxRadius = 0
    for i = 1, #boundaryPoints do
        local point = boundaryPoints[i]
        local distanceYards = ComputeDistanceYards(mapId, centerX, centerY, point.x, point.y)
        if distanceYards and distanceYards > maxRadius then
            maxRadius = distanceYards
        end
    end

    if maxRadius > 0 then
        return maxRadius
    end

    return nil
end

local function IsPointInsidePolygon(px, py, polygon)
    if not px or not py or type(polygon) ~= "table" or #polygon < 3 then
        return false
    end

    local inside = false
    local j = #polygon
    for i = 1, #polygon do
        local xi = polygon[i].x
        local yi = polygon[i].y
        local xj = polygon[j].x
        local yj = polygon[j].y

        local intersects = ((yi > py) ~= (yj > py))
            and (px < ((xj - xi) * (py - yi) / ((yj - yi) + 1e-9)) + xi)
        if intersects then
            inside = not inside
        end
        j = i
    end

    return inside
end

-- Hard cap: never treat the player as "inside the objective area" when they are
-- clearly far from its center, even if a stale/oversized cached boundary polygon
-- or radius would otherwise say so. This is what caused the minimap pin to snap
-- onto the player (and the HUD to read "in the area") hundreds of yards away.
local QUEST_POI_INSIDE_AREA_MAX_YARDS = 250

local function IsPlayerInsideQuestPoiArea(playerX, playerY, centerX, centerY, radiusYards, boundaryPoints, mapId)
    if not playerX or not playerY or not centerX or not centerY then
        return false
    end

    if mapId then
        local centerDistance = ComputeDistanceYards(mapId, playerX, playerY, centerX, centerY)
        if centerDistance and centerDistance > QUEST_POI_INSIDE_AREA_MAX_YARDS then
            return false
        end
    end

    if boundaryPoints and #boundaryPoints >= 3 then
        return IsPointInsidePolygon(playerX, playerY, boundaryPoints)
    end

    if not radiusYards or radiusYards <= 0 or not mapId then
        return false
    end

    local distanceYards = ComputeDistanceYards(mapId, playerX, playerY, centerX, centerY)
    return distanceYards and distanceYards <= radiusYards or false
end

local function GetContainingQuestPoiBoundaryPoints(questId, mapId, playerX, playerY)
    questId = tonumber(questId)
    if not questId or questId <= 0 or not playerX or not playerY then
        return nil
    end

    local bucket = state.questPoiCache and state.questPoiCache[questId]
    if not bucket or not bucket.boundaryPoints or #bucket.boundaryPoints < 3 then
        return nil
    end

    local currentMapId = mapId
    if not currentMapId and type(GetCurrentMapAreaID) == "function" then
        currentMapId = GetCurrentMapAreaID()
    end

    local grouped = {}
    for i = 1, #bucket.boundaryPoints do
        local point = bucket.boundaryPoints[i]
        if point and point.x and point.y and (not currentMapId or not point.mapId or point.mapId == currentMapId) then
            local groupKey = point.groupKey or "__default"
            local group = grouped[groupKey]
            if not group then
                group = {}
                grouped[groupKey] = group
            end

            table.insert(group, {
                x = point.x,
                y = point.y,
            })
        end
    end

    for _, group in pairs(grouped) do
        if #group >= 3 then
            local centerX = 0
            local centerY = 0

            for i = 1, #group do
                centerX = centerX + group[i].x
                centerY = centerY + group[i].y
            end

            centerX = centerX / #group
            centerY = centerY / #group

            table.sort(group, function(a, b)
                return Atan2(a.y - centerY, a.x - centerX) < Atan2(b.y - centerY, b.x - centerX)
            end)

            if IsPointInsidePolygon(playerX, playerY, group) then
                return group
            end
        end
    end

    return nil
end

local function ResolveQuestPoiAreaData(questLogIndex, questId, mapId, fallbackX, fallbackY, playerX, playerY)
    local boundaryPoints = GetContainingQuestPoiBoundaryPoints(questId, mapId, playerX, playerY)
    if not boundaryPoints then
        boundaryPoints = GetCachedQuestPoiBoundaryPoints(questId, mapId, fallbackX, fallbackY)
    end

    if boundaryPoints and #boundaryPoints >= 3 then
        local areaCenterX = fallbackX
        local areaCenterY = fallbackY
        local pointCount = 0
        local sumX = 0
        local sumY = 0

        for i = 1, #boundaryPoints do
            local point = boundaryPoints[i]
            if point and point.x and point.y then
                sumX = sumX + point.x
                sumY = sumY + point.y
                pointCount = pointCount + 1
            end
        end

        if pointCount >= 3 then
            areaCenterX = sumX / pointCount
            areaCenterY = sumY / pointCount
        end

        local radiusFromPolygon = EstimateQuestPoiBoundaryRadiusFromPolygon(mapId, areaCenterX, areaCenterY, boundaryPoints)
        if radiusFromPolygon and radiusFromPolygon > 0 then
            return areaCenterX, areaCenterY, radiusFromPolygon, boundaryPoints
        end
    end

    local clusterCenterX, clusterCenterY, clusterRadius, clusterCount = GetCachedQuestPoiClusterAnchor(questId, mapId, fallbackX, fallbackY)
    if clusterCount and clusterCount > 1 and clusterCenterX and clusterCenterY and clusterRadius and clusterRadius > 0 then
        return clusterCenterX, clusterCenterY, clusterRadius, nil
    end

    return fallbackX, fallbackY, EstimateQuestPoiBoundaryRadius(questLogIndex, fallbackX, fallbackY), nil
end

local function ResolveQuestTargetNavigationPoint(playerX, playerY, mapId, target)
    if not target or not target.x or not target.y then
        return nil, nil, nil, nil, false, nil, nil
    end

    if not target.questId or target.questId <= 0 then
        return target.x, target.y, nil, nil, false, target.x, target.y
    end

    local questLogIndex = target.questLogIndex
    if not questLogIndex or questLogIndex <= 0 then
        questLogIndex = FindQuestLogIndexByQuestId(target.questId)
    end
    if not questLogIndex or questLogIndex <= 0 then
        return target.x, target.y, nil, nil, false, target.x, target.y
    end

    local areaCenterX, areaCenterY, radiusYards, boundaryPoints = ResolveQuestPoiAreaData(
        questLogIndex,
        target.questId,
        mapId,
        target.x,
        target.y,
        playerX,
        playerY
    )
    if not radiusYards or radiusYards <= 0 then
        return target.x, target.y, nil, boundaryPoints, false, areaCenterX or target.x, areaCenterY or target.y
    end

    -- Blizzlike: for an area objective the super-tracked diamond stays on the POI
    -- center and reports the real distance to it. We no longer snap the nav point
    -- onto the player when "inside the area", nor onto the nearest area boundary --
    -- both were non-retail behaviors that pulled the marker off the objective.
    local insideArea = IsPlayerInsideQuestPoiArea(playerX, playerY, areaCenterX, areaCenterY, radiusYards, boundaryPoints, mapId)

    return areaCenterX or target.x, areaCenterY or target.y, radiusYards, boundaryPoints, insideArea, areaCenterX or target.x, areaCenterY or target.y
end

local function IsMinimapRotating()
    return mapUtils.IsMinimapRotating()
end

-- Both of these now defer to the shared implementations in Core.lua. The local
-- copies decided "indoors" by comparing minimapZoom against minimapInsideZoom --
-- two INDEPENDENT user settings that read the same whenever the player picks the
-- same step in both, and identical by default because neither CVar is written
-- until the zoom is changed. Every group pin was then placed off the indoor yard
-- table outdoors, which is 1.5-2.2x too small a diameter, so each one sat that
-- much too far from the player. Core.lua uses IsIndoors(), the engine's own
-- answer and the one the minimap itself follows.
local function GetMinimapDiameterYards()
    return mapUtils.GetMinimapDiameterYards() or MINIMAP_DIAMETER_YARDS.outdoor[1]
end

local function EnsureMinimapPinContainer()
    if state.minimapPinContainer then
        return state.minimapPinContainer
    end
    if not Minimap then
        return nil
    end

    local container = CreateFrame("Frame", nil, Minimap)
    container:SetAllPoints(Minimap)
    container:SetFrameStrata(Minimap:GetFrameStrata() or "MEDIUM")
    container:SetFrameLevel((Minimap:GetFrameLevel() or 1) + 12)
    container:EnableMouse(false)
    state.minimapPinContainer = container
    return container
end

local function AcquireGroupMinimapPin(index)
    local existing = state.groupMinimapPins[index]
    if existing then
        return existing
    end

    local container = EnsureMinimapPinContainer()
    if not container then
        return nil
    end

    local frame = CreateFrame("Frame", nil, container)
    frame:SetSize(16, 16)
    frame:EnableMouse(false)
    frame:SetFrameLevel(container:GetFrameLevel() + 8)

    frame.Glow = frame:CreateTexture(nil, "BACKGROUND")
    frame.Glow:SetTexture("Interface\\Minimap\\UI-Minimap-Ping-Center")
    frame.Glow:SetBlendMode("ADD")
    frame.Glow:SetPoint("CENTER", frame, "CENTER", 0, 0)
    frame.Glow:SetSize(20, 20)

    frame.Icon = frame:CreateTexture(nil, "ARTWORK")
    frame.Icon:SetPoint("CENTER", frame, "CENTER", 0, 0)
    if not TrySetTrackedIconAtlas(frame.Icon) then
        frame.Icon:SetTexture(TEXTURE_ATLAS)
        frame.Icon:SetTexCoord(unpack(ICON_TEXCOORD))
    end

    frame.Highlight = frame:CreateTexture(nil, "OVERLAY")
    frame.Highlight:SetTexture("Interface\\Minimap\\UI-Minimap-Ping-Expand")
    frame.Highlight:SetBlendMode("ADD")
    frame.Highlight:SetPoint("CENTER", frame, "CENTER", 0, 0)
    frame.Highlight:SetSize(22, 22)

    frame.Arrow = frame:CreateTexture(nil, "OVERLAY")
    if not TrySetTrackedArrowAtlas(frame.Arrow) then
        frame.Arrow:SetTexture(TEXTURE_ATLAS)
        frame.Arrow:SetTexCoord(unpack(ARROW_TEXCOORD))
    end
    frame.minimapArrowBaseWidth = ARROW_WIDTH * 0.62
    frame.minimapArrowBaseHeight = ARROW_HEIGHT * 0.62
    frame.Arrow:SetSize(frame.minimapArrowBaseWidth, frame.minimapArrowBaseHeight)
    frame.Arrow:SetPoint("CENTER", frame, "CENTER", 0, 0)
    frame.Arrow:Hide()

    state.groupMinimapPins[index] = frame
    return frame
end

local function ClearLiveGroupMinimapPins()
    for index = 1, #state.groupMinimapPins do
        state.groupMinimapPins[index]:Hide()
    end
end

local function ApplyLiveGroupMinimapPinStyle(pinFrame, pin, now, settings)
    if not pinFrame or not pin then
        return
    end

    local arrivalDistance = settings.arrivalDistanceYards or 8
    local arrived = pin.distanceYards and pin.distanceYards <= arrivalDistance
    local colorR, colorG, colorB = 0.36, 0.90, 1.0
    local glowAlpha = pin.isClamped and 0.14 or 0.20
    if pin.isTracked then
        colorR, colorG, colorB = 1.0, 0.82, 0.24
        glowAlpha = glowAlpha + 0.06
    end
    if arrived then
        colorR, colorG, colorB = 0.22, 1.0, 0.40
        glowAlpha = glowAlpha + (0.05 * math_abs(math_sin((now or 0) * 7.0)))
    end

    local iconScale = state.liveGroupConfig.minimapScale * (pin.isTracked and 1.08 or 1.0)
    local iconWidth = ICON_WIDTH * iconScale
    local iconHeight = ICON_HEIGHT * iconScale

    pinFrame.Icon:SetSize(iconWidth, iconHeight)
    pinFrame.Icon:SetVertexColor(colorR, colorG, colorB)
    pinFrame.Icon:Show()

    if pinFrame.Glow then
        pinFrame.Glow:SetSize(iconWidth * 1.6, iconHeight * 1.35)
        pinFrame.Glow:SetVertexColor(colorR, colorG, colorB, glowAlpha)
        pinFrame.Glow:Show()
    end

    if pinFrame.Highlight then
        pinFrame.Highlight:SetSize(iconWidth * 1.85, iconHeight * 1.55)
        pinFrame.Highlight:SetVertexColor(colorR, colorG, colorB, pin.isTracked and 0.22 or 0.12)
        pinFrame.Highlight:Show()
    end

    if pinFrame.Arrow then
        if pin.isClamped then
            local arrowWidth = pinFrame.minimapArrowBaseWidth or (ARROW_WIDTH * 0.62)
            local arrowHeight = pinFrame.minimapArrowBaseHeight or (ARROW_HEIGHT * 0.62)
            local length = math_sqrt(((pin.pixelX or 0) * (pin.pixelX or 0)) + ((pin.pixelY or 0) * (pin.pixelY or 0)))

            pinFrame.Arrow:SetSize(arrowWidth, arrowHeight)
            pinFrame.Arrow:SetVertexColor(colorR, colorG, colorB, 0.95)

            if length > 0 then
                local toArrowX = (pin.pixelX or 0) / length
                local toArrowY = (pin.pixelY or 0) / length
                local angle = Atan2(toArrowX, toArrowY)

                if pinFrame.Arrow.SetRotation then
                    pinFrame.Arrow:SetRotation(-angle)
                end

                local arrowOffset = math_max(iconWidth, iconHeight) * 0.42
                pinFrame.Arrow:ClearAllPoints()
                pinFrame.Arrow:SetPoint("CENTER", pinFrame, "CENTER", toArrowX * arrowOffset, toArrowY * arrowOffset)
            else
                pinFrame.Arrow:ClearAllPoints()
                pinFrame.Arrow:SetPoint("CENTER", pinFrame, "CENTER", 0, 0)
            end

            pinFrame.Arrow:Show()
        else
            pinFrame.Arrow:Hide()
        end
    end
end

Navigation._UpdateLiveGroupMinimapPins = function(playerX, playerY, mapId, settings, groupTargets, now)
    local container = EnsureMinimapPinContainer()
    if not Navigation._ShouldShowLiveGroupMinimapPins(settings)
        or not container
        or not Minimap
        or type(groupTargets) ~= "table"
        or #groupTargets == 0 then
        ClearLiveGroupMinimapPins()
        return
    end

    local radiusPx = (math_min(Minimap:GetWidth() or 0, Minimap:GetHeight() or 0) * 0.5) - MINIMAP_PIN_EDGE_PADDING
    if radiusPx <= 0 then
        ClearLiveGroupMinimapPins()
        return
    end

    local diameterYards = GetMinimapDiameterYards()
    local rotateMinimap = IsMinimapRotating()
    local facing = (type(GetPlayerFacing) == "function") and (GetPlayerFacing() or 0) or 0
    local visiblePins = {}

    for index = 1, #groupTargets do
        local target = groupTargets[index]
        if target and target.mapId == mapId and target.x and target.y then
            local distanceYards, dxYards, dyYards = ComputeDistanceYards(mapId, playerX, playerY, target.x, target.y)
            if distanceYards then
                local direction, relative = ComputeRelativeHeading(
                    facing,
                    playerX,
                    playerY,
                    target.x,
                    target.y,
                    dxYards,
                    dyYards
                )
                local heading = rotateMinimap and relative or direction
                local projectedRadius = 0
                local unclampedProjectedRadius = 0

                if diameterYards and diameterYards > 0 then
                    unclampedProjectedRadius = (distanceYards / (diameterYards * 0.5)) * radiusPx
                    projectedRadius = unclampedProjectedRadius
                end

                local isClamped = projectedRadius > radiusPx
                if projectedRadius > radiusPx then
                    projectedRadius = radiusPx
                end

                table.insert(visiblePins, {
                    unitToken = target.unitToken,
                    guid = target.guid,
                    title = target.title,
                    distanceYards = distanceYards,
                    isTracked = target.isTracked == true,
                    isClamped = isClamped,
                    pixelX = math_sin(heading or 0) * projectedRadius,
                    pixelY = math_cos(heading or 0) * projectedRadius,
                })
            end
        end
    end

    if #visiblePins == 0 then
        ClearLiveGroupMinimapPins()
        return
    end

    Navigation._DistributeLiveGroupMinimapPins(visiblePins, radiusPx)

    local renderCount = math_min(#visiblePins, Navigation._GetLiveGroupMinimapPinLimit(settings))
    for index = 1, renderCount do
        local pin = visiblePins[index]
        local pinFrame = AcquireGroupMinimapPin(index)
        if pinFrame then
            pinFrame:ClearAllPoints()
            pinFrame:SetPoint("CENTER", container, "CENTER", pin.pixelX or 0, pin.pixelY or 0)
            ApplyLiveGroupMinimapPinStyle(pinFrame, pin, now, settings)
            pinFrame:Show()
        end
    end

    for index = renderCount + 1, #state.groupMinimapPins do
        state.groupMinimapPins[index]:Hide()
    end
end

Navigation._UpdateLiveGroupHudMarkers = function(settings, groupTargets, now)
    if not Navigation._ShouldShowLiveGroupHudMarkers(settings) or type(groupTargets) ~= "table" or #groupTargets == 0 then
        state.ClearLiveGroupHudMarkers()
        return
    end

    local labelAnchors = {}
    local renderCount = math_min(#groupTargets, Navigation._GetLiveGroupHudMarkerLimit(settings))
    for index = 1, renderCount do
        local target = groupTargets[index]
        local frame = state.AcquireLiveGroupMarker(index)
        local navState = tonumber(target and target.navState) or NAV_STATE_INVALID
        local screenX = tonumber(target and target.screenX)
        local screenY = tonumber(target and target.screenY)

        if not frame or screenX == nil or screenY == nil or navState == NAV_STATE_INVALID or navState == NAV_STATE_DISABLED then
            if frame then
                frame:Hide()
            end
        else
            local arrived = target.distanceYards and target.distanceYards <= (settings.arrivalDistanceYards or 8)
            local clamped = target.clamped == true or navState == NAV_STATE_OCCLUDED
            local colorR, colorG, colorB = 0.36, 0.90, 1.0
            if target.isTracked then
                colorR, colorG, colorB = 1.0, 0.82, 0.24
            end
            if arrived then
                colorR, colorG, colorB = 0.22, 1.0, 0.40
            end

            local alpha = clamped and 0.92 or 0.76
            if target.isTracked then
                alpha = alpha + 0.12
            end
            if arrived then
                alpha = 0.90
            end

            frame:SetScale((settings.markerScale or 1.0) * state.liveGroupConfig.hudScale)
            frame:SetAlpha(alpha)
            frame:ClearAllPoints()
            frame:SetPoint("CENTER", UIParent, "CENTER", screenX, screenY)

            frame.Icon:SetSize(frame.iconBaseWidth or (ICON_WIDTH * state.liveGroupConfig.hudScale), frame.iconBaseHeight or (ICON_HEIGHT * state.liveGroupConfig.hudScale))
            frame.Icon:SetVertexColor(colorR, colorG, colorB)
            frame.Glow:SetSize((frame.iconBaseWidth or ICON_WIDTH) * 1.8, (frame.iconBaseHeight or ICON_HEIGHT) * 1.55)
            frame.Glow:SetVertexColor(colorR, colorG, colorB, clamped and 0.10 or 0.18)

            if clamped then
                local length = math_sqrt((screenX * screenX) + (screenY * screenY))
                frame.Arrow:SetSize(frame.arrowBaseWidth or (ARROW_WIDTH * state.liveGroupConfig.hudScale), frame.arrowBaseHeight or (ARROW_HEIGHT * state.liveGroupConfig.hudScale))
                frame.Arrow:SetVertexColor(colorR, colorG, colorB, 0.95)

                if length > 0 then
                    local toArrowX = screenX / length
                    local toArrowY = screenY / length
                    local angle = Atan2(toArrowX, toArrowY)

                    if frame.Arrow.SetRotation then
                        frame.Arrow:SetRotation(-angle)
                    end

                    local arrowOffset = math_max(frame.Icon:GetWidth() or 0, frame.Icon:GetHeight() or 0) * 0.45
                    frame.Arrow:ClearAllPoints()
                    frame.Arrow:SetPoint("CENTER", frame, "CENTER", toArrowX * arrowOffset, toArrowY * arrowOffset)
                else
                    frame.Arrow:ClearAllPoints()
                    frame.Arrow:SetPoint("CENTER", frame, "CENTER", 0, frame.arrowAnchorY or (ARROW_ANCHOR_Y * 0.65))
                end

                frame.Arrow:Show()
                frame.Label:SetText("")
                frame.Label:Hide()
            else
                frame.Arrow:ClearAllPoints()
                frame.Arrow:SetPoint("CENTER", frame, "CENTER", 0, frame.arrowAnchorY or (ARROW_ANCHOR_Y * 0.65))
                frame.Arrow:Hide()

                local label = Navigation._TruncateGroupMarkerLabel(target.title or target.unitToken or "Group")
                local labelY = screenY - ((frame.Icon:GetHeight() or 0) * 0.5) - 10
                if settings.showWaypointText ~= false and label and Navigation._ShouldShowLiveGroupHudLabel(screenX, labelY, labelAnchors) then
                    frame.Label:SetText(label)
                    frame.Label:SetTextColor(colorR, colorG, colorB)
                    frame.Label:Show()
                else
                    frame.Label:SetText("")
                    frame.Label:Hide()
                end
            end

            frame:Show()
        end
    end

    for index = renderCount + 1, #state.groupFrames do
        state.groupFrames[index]:Hide()
    end
end

Navigation._ClearLiveGroupMarkers = function()
    state.ClearLiveGroupHudMarkers()
    ClearLiveGroupMinimapPins()
end

Navigation._UpdateLiveGroupMarkers = function(playerX, playerY, mapId, settings)
    if not settings.enabled or not IsLiveGroupMarkerLayerActive() then
        Navigation._ClearLiveGroupMarkers()
        return nil
    end

    local showHud = Navigation._ShouldShowLiveGroupHudMarkers(settings)
    local showMinimap = Navigation._ShouldShowLiveGroupMinimapPins(settings)
    if not showHud and not showMinimap then
        Navigation._ClearLiveGroupMarkers()
        return nil
    end

    local allTargets = Navigation:GetLiveGroupTargets()
    if type(allTargets) ~= "table" or #allTargets == 0 then
        Navigation._ClearLiveGroupMarkers()
        return nil
    end

    local trackedTarget = nil
    local secondaryTargets = {}
    for index = 1, #allTargets do
        local target = allTargets[index]
        target.isTracked = IsTrackedLiveGroupTarget(target)
        if target.isTracked then
            trackedTarget = target
        else
            table.insert(secondaryTargets, target)
        end
    end

    if #secondaryTargets == 0 then
        Navigation._ClearLiveGroupMarkers()
        return trackedTarget
    end

    local now = GetTime() or 0
    if showHud then
        Navigation._UpdateLiveGroupHudMarkers(settings, Navigation._TrimLiveGroupTargets(secondaryTargets, Navigation._GetLiveGroupHudMarkerLimit(settings)), now)
    else
        state.ClearLiveGroupHudMarkers()
    end

    if showMinimap then
        Navigation._UpdateLiveGroupMinimapPins(playerX, playerY, mapId, settings, Navigation._TrimLiveGroupTargets(secondaryTargets, Navigation._GetLiveGroupMinimapPinLimit(settings)), now)
    else
        ClearLiveGroupMinimapPins()
    end

    return trackedTarget
end

local function SyncFollowStateFromShim()
    ResolveSuperTrackShim()

    local shimQuestId = ShimGetSuperTrackedQuestID()
    if not shimQuestId or shimQuestId <= 0 then
        return
    end

    if state.followedQuestId == shimQuestId then
        return
    end

    state.followedQuestId = shimQuestId
    state.followedQuestLogIndex = FindQuestLogIndexByQuestId(shimQuestId)
    -- Supertrack changed outside our own auto path: treat as an explicit choice.
    state.followSource = "user"

    if state.followedQuestLogIndex then
        local title, isHeader = GetQuestTitleFromLogIndex(state.followedQuestLogIndex)
        if title and not isHeader then
            state.followedQuestTitle = title
            return
        end
    end

    local itemName = select(1, ShimGetSuperTrackedItemName())
    if itemName then
        state.followedQuestTitle = itemName
        return
    end

    state.followedQuestTitle = "Quest " .. tostring(shimQuestId)
end

local function IsLikelyUserWaypointText(text)
    if type(text) ~= "string" then
        return false
    end

    local normalized = text:lower():gsub("^%s+", ""):gsub("%s+$", "")
    return normalized == "user waypoint" or normalized == "waypoint"
end

local function IsLikelyUserWaypoint(mapId, x, y, waypointText)
    if IsLikelyUserWaypointText(waypointText) then
        return true
    end

    if not mapId or not x or not y then
        return false
    end

    if not ShimHasUserWaypoint() then
        return false
    end

    local userX, userY = ShimGetUserWaypointPositionForMap(mapId)
    if not userX or not userY then
        return false
    end

    local dx = math_abs(x - userX)
    local dy = math_abs(y - userY)
    return dx <= 0.0015 and dy <= 0.0015
end

local function EnsureFollowedQuestPriorityOverUserWaypoint()
    if not state.followedQuestId or state.followedQuestId <= 0 then
        return false
    end

    if not ShimIsSuperTrackingUserWaypoint() then
        return false
    end

    return ShimSetSuperTrackedUserWaypoint(false)
end

local function GetFollowedQuestTarget(playerX, playerY, mapId)
    if not addon.settings.navigation.followQuestFromTracker then
        return nil
    end

    ResolveSuperTrackShim()

    local shimQuestId = ShimGetSuperTrackedQuestID()
    if shimQuestId and shimQuestId > 0 and shimQuestId ~= state.followedQuestId then
        state.followedQuestId = shimQuestId
        state.followedQuestLogIndex = FindQuestLogIndexByQuestId(shimQuestId)
        state.followedQuestTitle = nil
    end

    -- The index of a quest moves whenever the log changes above it.
    local questLogIndex = state.followedQuestLogIndex
    if state.followedQuestId and (not questLogIndex or questLogIndex <= 0
        or GetQuestIdFromLogIndex(questLogIndex) ~= state.followedQuestId) then
        questLogIndex = FindQuestLogIndexByQuestId(state.followedQuestId)
        state.followedQuestLogIndex = questLogIndex
    end

    if not questLogIndex or questLogIndex <= 0 then
        return nil
    end

    local title, isHeader = GetQuestTitleFromLogIndex(questLogIndex)
    if isHeader then
        state.followedQuestLogIndex = nil
        return nil
    end

    local isCompleted = IsQuestLogIndexCompleted(questLogIndex)
    local poiOptions = isCompleted and { bypassCache = true, clearQuestCache = true } or nil

    local livePoiOptions = {
        bypassLock = true,
        bypassCache = true,
        clearQuestCache = isCompleted == true,
    }

    local qx, qy, questId, poiSource = GetQuestPoiCoordsFromLogIndex(questLogIndex, playerX, playerY, mapId, livePoiOptions)
    if not qx or not qy then
        qx, qy, questId, poiSource = GetQuestPoiCoordsFromLogIndex(questLogIndex, playerX, playerY, mapId, poiOptions)
    end

    if (not qx or not qy) and state.followedQuestId then
        local byIdIndex = FindQuestLogIndexByQuestId(state.followedQuestId)
        if byIdIndex and byIdIndex ~= questLogIndex then
            questLogIndex = byIdIndex
            title, isHeader = GetQuestTitleFromLogIndex(questLogIndex)
            if not isHeader then
                isCompleted = IsQuestLogIndexCompleted(questLogIndex)
                poiOptions = isCompleted and { bypassCache = true, clearQuestCache = true } or nil
                livePoiOptions = {
                    bypassLock = true,
                    bypassCache = true,
                    clearQuestCache = isCompleted == true,
                }

                qx, qy, questId, poiSource = GetQuestPoiCoordsFromLogIndex(questLogIndex, playerX, playerY, mapId, livePoiOptions)
                if not qx or not qy then
                    qx, qy, questId, poiSource = GetQuestPoiCoordsFromLogIndex(questLogIndex, playerX, playerY, mapId, poiOptions)
                end
            end
        end
    end

    if (not qx or not qy) and mapId and state.followedQuestId then
        local shimX, shimY = ShimGetSuperTrackedQuestWaypointForMap(mapId)
        if shimX and shimY then
            qx = shimX
            qy = shimY
            questId = state.followedQuestId
            poiSource = "shim-waypoint"
        end
    end

    if (not qx or not qy) and mapId and state.followedQuestId and state.followedQuestId > 0 then
        local nextX, nextY, nextText = ShimGetNextWaypointForMap(mapId)
        if nextX and nextY and not IsLikelyUserWaypoint(mapId, nextX, nextY, nextText) then
            qx = nextX
            qy = nextY
            questId = state.followedQuestId
            poiSource = "shim-next-waypoint"
            if (not title or title == "") and nextText then
                title = nextText
            end
        end
    end

    if not qx or not qy then
        return nil
    end

    state.followedQuestLogIndex = questLogIndex
    state.followedQuestId = questId
    state.followedQuestTitle = title or state.followedQuestTitle

    if qx and qy and mapId then
        ShimSetSuperTrackedQuestWaypointForMap(mapId, qx, qy)
    end

    return {
        source = "quest-selected",
        questId = questId,
        poiSource = poiSource,
        title = title or ("Quest " .. tostring(questId)),
        x = qx,
        y = qy,
        metric = ScoreQuestTarget(playerX, playerY, qx, qy, questLogIndex),
    }
end

local function GetFocusedQuestTarget(playerX, playerY, mapId)
    if type(GetQuestLogSelection) ~= "function" then
        return nil
    end

    local questLogIndex = GetQuestLogSelection()
    if not questLogIndex or questLogIndex <= 0 then
        return nil
    end

    local title, isHeader = GetQuestTitleFromLogIndex(questLogIndex)
    if isHeader then
        return nil
    end

    -- Focused quest should track the current UI POI immediately. Query live data
    -- first, then fall back to cached/locked coordinates when API data is absent.
    local qx, qy, questId, poiSource = GetQuestPoiCoordsFromLogIndex(
        questLogIndex,
        playerX,
        playerY,
        mapId,
        {
            bypassLock = true,
            bypassCache = true,
        }
    )
    if not qx or not qy then
        qx, qy, questId, poiSource = GetQuestPoiCoordsFromLogIndex(questLogIndex, playerX, playerY, mapId)
    end
    if not qx or not qy then
        return nil
    end

    return {
        source = "quest-focused",
        questId = questId,
        poiSource = poiSource,
        title = title or ("Quest " .. tostring(questId)),
        x = qx,
        y = qy,
        metric = ScoreQuestTarget(playerX, playerY, qx, qy, questLogIndex),
    }
end

local function GetWatchedQuestTarget(playerX, playerY, mapId)
    if not addon.settings.navigation.useQuestWatch then
        return nil
    end

    if type(GetNumQuestWatches) ~= "function"
        or type(GetQuestWatchInfo) ~= "function"
        or type(QuestPOIGetIconInfo) ~= "function" then
        return nil
    end

    local best
    local bestMetric
    local numWatches = GetNumQuestWatches() or 0

    MaybeSyncCurrentZoneMap(false)

    for i = 1, numWatches do
        local questLogIndex = ResolveQuestLogIndexFromWatchIndex(i)

        if questLogIndex and questLogIndex > 0 then
            local qx, qy, questId, poiSource = GetQuestPoiCoordsFromLogIndex(questLogIndex, playerX, playerY, mapId)
            local title = (type(GetQuestLogTitle) == "function") and GetQuestLogTitle(questLogIndex) or ("Quest " .. tostring(questId))
            if qx and qy then
                local metric = ScoreQuestTarget(playerX, playerY, qx, qy, i)

                if not best or addon.settings.navigation.preferNearestQuest and metric < bestMetric then
                    best = {
                        source = "quest",
                        questId = questId,
                        poiSource = poiSource,
                        title = title or ("Quest " .. tostring(questId)),
                        x = qx,
                        y = qy,
                    }
                    bestMetric = metric
                end

                if best and not addon.settings.navigation.preferNearestQuest then
                    break
                end
            end
        end
    end

    return best
end

local function GetQuestLogTarget(playerX, playerY, mapId)
    if not addon.settings.navigation.useQuestLogFallback then
        return nil
    end

    if type(GetNumQuestLogEntries) ~= "function"
        or type(GetQuestLogTitle) ~= "function"
        or type(QuestPOIGetIconInfo) ~= "function" then
        return nil
    end

    local best
    local bestMetric
    local numEntries = GetNumQuestLogEntries() or 0

    MaybeSyncCurrentZoneMap(false)

    for questLogIndex = 1, numEntries do
        local title, _, _, _, isHeader = GetQuestLogTitle(questLogIndex)
        if not isHeader then
            local qx, qy, questId, poiSource = GetQuestPoiCoordsFromLogIndex(questLogIndex, playerX, playerY, mapId)
            if qx and qy then
                local metric = ScoreQuestTarget(playerX, playerY, qx, qy, questLogIndex)

                if not best or addon.settings.navigation.preferNearestQuest and metric < bestMetric then
                    best = {
                        source = "quest",
                        questId = questId,
                        poiSource = poiSource,
                        title = title or ("Quest " .. tostring(questId)),
                        x = qx,
                        y = qy,
                    }
                    bestMetric = metric
                end

                if best and not addon.settings.navigation.preferNearestQuest then
                    break
                end
            end
        end
    end

    return best
end

local function GetManualTarget(mapId)
    local manual = addon.settings.navigation.manual
    if not manual or not manual.active then
        return nil
    end

    if not mapId or manual.mapId ~= mapId then
        return nil
    end

    local x = NormalizeCoord(manual.x)
    local y = NormalizeCoord(manual.y)
    if not x or not y then
        return nil
    end

    return {
        source = "manual",
        title = manual.label or "Waypoint",
        x = x,
        y = y,
    }
end

local function IterateLiveGroupUnitTokens(callback)
    if type(callback) ~= "function" then
        return nil
    end

    local raidCount = (type(GetNumRaidMembers) == "function") and tonumber(GetNumRaidMembers()) or 0
    if raidCount and raidCount > 0 then
        for index = 1, raidCount do
            local result = callback("raid" .. tostring(index))
            if result ~= nil and result ~= false then
                return result
            end
        end
        return nil
    end

    local partyCount = (type(GetNumPartyMembers) == "function") and tonumber(GetNumPartyMembers()) or 0
    if not partyCount or partyCount <= 0 then
        return nil
    end

    for index = 1, partyCount do
        local result = callback("party" .. tostring(index))
        if result ~= nil and result ~= false then
            return result
        end
    end

    return nil
end

IsGroupNavigationTrackableType = function(trackableType)
    local normalized = NormalizeSuperTrackedContentType(trackableType)
    return normalized == "groupmember"
        or normalized == "partymember"
        or normalized == "raidmember"
        or normalized == "unit"
end

local function GetGroupUnitDisplayName(unitToken)
    if type(UnitName) == "function" then
        local name = UnitName(unitToken)
        if type(name) == "string" and name ~= "" then
            return name
        end
    end

    return unitToken
end

local function ResolveLiveGroupUnitTarget(unitToken, preferredMapId)
    if type(unitToken) ~= "string" or unitToken == "" then
        return nil
    end

    if type(UnitExists) == "function" and not UnitExists(unitToken) then
        return nil
    end

    if type(UnitIsUnit) == "function" and UnitIsUnit(unitToken, "player") then
        return nil
    end

    if type(UnitIsDeadOrGhost) == "function" and UnitIsDeadOrGhost(unitToken) then
        return nil
    end

    local activeMapId = tonumber(preferredMapId)
    if not activeMapId then
        local _, _, playerMapId = GetPlayerMapPositionSafe()
        activeMapId = tonumber(playerMapId)
    end

    local guid = type(UnitGUID) == "function" and UnitGUID(unitToken) or nil
    local title = GetGroupUnitDisplayName(unitToken)

    if type(GetPlayerMapPosition) == "function" and activeMapId then
        local ok, unitX, unitY = pcall(GetPlayerMapPosition, unitToken)
        if ok then
            unitX = NormalizeCoord(unitX)
            unitY = NormalizeCoord(unitY)
            if unitX and unitY and not (unitX == 0 and unitY == 0) then
                return {
                    unitToken = unitToken,
                    guid = guid,
                    title = title,
                    mapId = activeMapId,
                    x = unitX,
                    y = unitY,
                }
            end
        end
    end

    local resolveEntityPositionByGUID = state.nativeResolveEntityPositionByGUID
    if type(resolveEntityPositionByGUID) == "function"
        and type(guid) == "string"
        and guid ~= "" then
        local ok, _, targetType, mapId, mapX, mapY = pcall(resolveEntityPositionByGUID, guid)
        mapId = tonumber(mapId)
        mapX = NormalizeCoord(mapX)
        mapY = NormalizeCoord(mapY)
        if ok
            and targetType == "unit"
            and mapId
            and mapX
            and mapY
            and (not activeMapId or activeMapId == mapId) then
            return {
                unitToken = unitToken,
                guid = guid,
                title = title,
                mapId = mapId,
                x = mapX,
                y = mapY,
            }
        end
    end

    return nil
end

local function FindLiveGroupUnitTokenByContentId(contentId)
    if type(contentId) ~= "string" or contentId == "" then
        return nil
    end

    if type(UnitExists) == "function" and UnitExists(contentId) then
        if type(UnitIsUnit) == "function" and UnitIsUnit(contentId, "player") then
            return nil
        end
        return contentId
    end

    local normalizedContentId = string.lower(contentId)
    return IterateLiveGroupUnitTokens(function(unitToken)
        if type(UnitExists) == "function" and not UnitExists(unitToken) then
            return nil
        end

        local unitGuid = type(UnitGUID) == "function" and UnitGUID(unitToken) or nil
        if type(unitGuid) == "string" and unitGuid ~= "" and string.lower(unitGuid) == normalizedContentId then
            return unitToken
        end

        return nil
    end)
end

local function ResolveSuperTrackedGroupMemberTarget(mapId)
    if not IsGroupNavigationTrackableType(state.retailSuperTrackedTrackableType) then
        return nil
    end

    local contentId = state.retailSuperTrackedContentID
    local unitToken = FindLiveGroupUnitTokenByContentId(contentId)
    if not unitToken then
        return nil
    end

    local unitTarget = ResolveLiveGroupUnitTarget(unitToken, mapId)
    if not unitTarget then
        return nil
    end

    return {
        source = "supertracked-group-member",
        title = unitTarget.title or "Group Member",
        mapId = unitTarget.mapId,
        x = unitTarget.x,
        y = unitTarget.y,
        unitToken = unitTarget.unitToken,
        guid = unitTarget.guid,
        contentType = state.retailSuperTrackedTrackableType,
        contentId = contentId,
    }
end

local function BuildSuperTrackedWaypointTarget(mapId, source, title)
    if not mapId then
        return nil
    end

    local x, y, waypointText = ShimGetNextWaypointForMap(mapId)
    if not x or not y then
        return nil
    end

    local targetTitle = title
    if not targetTitle or targetTitle == "" then
        targetTitle = waypointText
    end
    if not targetTitle or targetTitle == "" then
        targetTitle = "Waypoint"
    end

    return {
        source = source or "supertracked-waypoint",
        title = targetTitle,
        x = x,
        y = y,
    }
end

local function GetSuperTrackedNonQuestTarget(mapId)
    local superTrackApi = _G.C_SuperTrack
    if type(superTrackApi) ~= "table" then
        return nil
    end

    local highType = type(superTrackApi.GetHighestPrioritySuperTrackingType) == "function" and superTrackApi.GetHighestPrioritySuperTrackingType() or nil
    local enumTable = _G.Enum and _G.Enum.SuperTrackingType
    local enumUserWaypoint = type(enumTable) == "table" and enumTable.UserWaypoint or nil
    local enumMapPin = type(enumTable) == "table" and enumTable.MapPin or nil
    local enumVignette = type(enumTable) == "table" and enumTable.Vignette or nil
    local enumContent = type(enumTable) == "table" and enumTable.Content or nil

    if highType == enumUserWaypoint or (enumUserWaypoint == nil and ShimIsSuperTrackingUserWaypoint()) then
        local x, y = ShimGetUserWaypointPositionForMap(mapId)
        if x and y then
            return {
                source = "supertracked-user-waypoint",
                title = "Waypoint",
                x = x,
                y = y,
            }
        end
    end

    if highType == enumMapPin or (enumMapPin == nil and NormalizeSuperTrackedContentType(state.retailSuperTrackedContentType) == "mapPin") then
        local point = state.retailSuperTrackedMapPinPoint
        if point and point.uiMapID == mapId and point.x and point.y then
            return {
                source = "supertracked-map-pin",
                title = "Map Pin",
                x = point.x,
                y = point.y,
            }
        end
        return BuildSuperTrackedWaypointTarget(mapId, "supertracked-map-pin", "Map Pin")
    end

    if highType == enumVignette or (enumVignette == nil and NormalizeSuperTrackedContentType(state.retailSuperTrackedContentType) == "vignette") then
        return BuildSuperTrackedWaypointTarget(mapId, "supertracked-vignette", "Vignette")
    end

    if highType == enumContent or (enumContent == nil and NormalizeSuperTrackedContentType(state.retailSuperTrackedContentType) == "content") then
        local groupTarget = ResolveSuperTrackedGroupMemberTarget(mapId)
        if groupTarget then
            return groupTarget
        end

        return BuildSuperTrackedWaypointTarget(mapId, "supertracked-content", "Content")
    end

    return nil
end

local function TryAutoSuperTrackQuestTarget(target, mapId)
    if not target or not target.questId or target.questId <= 0 then
        return false
    end
    if not addon.settings.navigation.autoSuperTrackWhenIdle then
        return false
    end
    if state.followedQuestId and state.followedQuestId > 0 then
        return false
    end

    local manual = addon.settings.navigation.manual
    if manual and manual.active then
        return false
    end

    if ShimIsSuperTrackingAnything() then
        return false
    end

    local now = GetTime() or 0
    if state.lastAutoSuperTrackQuestId == target.questId and (now - (state.lastAutoSuperTrackAt or 0)) < 1.0 then
        return false
    end

    local questLogIndex = FindQuestLogIndexByQuestId(target.questId)
    if questLogIndex and questLogIndex > 0 then
        local ok = Navigation:SetFollowQuestByLogIndex(questLogIndex, true)
        if ok then
            state.followSource = "auto"
            state.lastAutoSuperTrackQuestId = target.questId
            state.lastAutoSuperTrackAt = now
            return true
        end
    end

    if not ShimSetSuperTrackedQuestID(target.questId) then
        return false
    end

    ShimSetSuperTrackedUserWaypoint(false)

    if target.title then
        ShimSetSuperTrackedQuestName(target.title)
    end

    if mapId and target.x and target.y then
        ShimSetSuperTrackedQuestWaypointForMap(mapId, target.x, target.y)
    end

    state.followedQuestId = target.questId
    state.followedQuestTitle = target.title
    state.followSource = "auto"
    state.lastAutoSuperTrackQuestId = target.questId
    state.lastAutoSuperTrackAt = now

    return true
end

-- ============================================================
-- QNAV / GRVY integration (WotLKExtensions-backed)
-- ============================================================
-- Three server-fed features share this block:
--   * Corpse navigation: GRVY SMSG_CORPSE (world coords, pushed on spirit
--     release) becomes the highest-priority nav target while a ghost. The
--     coords also feed the DLL's corpse supertrack state so
--     C_SuperTrack.IsSuperTrackingCorpse reports truthfully.
--   * Quest highlight rings: the supertracked quest's kill/loot-source
--     creature entries (QNAV SMSG_KILL_ENTRIES) drive the DLL's native
--     selection circles via SetQuestHighlightEntries. Once the quest is
--     complete the set is its creature quest ender instead (reply field
--     c=1); the cache is keyed by quest AND status and the server pushes
--     the turn-in set on completion, plus {x=1} when the quest leaves the
--     log.
--   * Live QuestMapData fallback: quests missing from the generated
--     QuestMapData.lua are resolved on demand (QNAV SMSG_QUEST_COORDS) and
--     injected into addon.QuestMapData.quests in the same shape, so every
--     existing consumer (seeding, cross-map, world-map pins) just works.
--
-- Everything lives on one local table: this file is already close to Lua
-- 5.1's 200-locals-per-chunk limit, so a flat set of file-level locals would
-- break the whole module ("too many local variables in main function").

local qnav = {
    -- Module/opcodes must match dc_addon_namespace.h Module::QUEST_NAV.
    MODULE = "QNAV",
    CMSG_KILL_ENTRIES = 0x01,
    CMSG_RESOLVE_QUEST = 0x02,
    SMSG_KILL_ENTRIES = 0x10,
    SMSG_QUEST_COORDS = 0x11,
}

function qnav.GetProtocol()
    return rawget(_G, "DCAddonProtocol")
end

-- World position -> (raw WorldMapArea id, normalized x/y), read live from the
-- client's WorldMapArea.dbc via mapUtils. Prefers the smallest containing ZONE
-- rect; continent rows (areaId 0) only when no zone rect contains the point.
function qnav.WorldPointToMapData(gameMapId, worldX, worldY)
    gameMapId = tonumber(gameMapId)
    worldX = tonumber(worldX)
    worldY = tonumber(worldY)
    if not gameMapId or not worldX or not worldY then
        return nil
    end

    local mapUtils = type(addon.GetMapUtils) == "function" and addon:GetMapUtils() or nil
    if not mapUtils or type(mapUtils.GetMapAreaIDsForMap) ~= "function" then
        return nil
    end

    local candidates = mapUtils.GetMapAreaIDsForMap(gameMapId)
    if not candidates then
        return nil
    end

    local bestId, bestX, bestY, bestWeight
    for i = 1, #candidates do
        local uiMapId = candidates[i]
        local id = uiMapId - 1
        local areaMapId, left, right, top, bottom, areaId = mapUtils.GetMapAreaBounds(uiMapId)
        if areaMapId == gameMapId then
            local normX = (left - worldY) / (left - right)
            local normY = (top - worldX) / (top - bottom)
            if normX >= 0 and normX <= 1 and normY >= 0 and normY <= 1 then
                local rectArea = math_abs(left - right) * math_abs(top - bottom)
                -- Zone rows always beat continent rows; smaller rect wins.
                local weight = (areaId and areaId ~= 0) and rectArea or (rectArea * 100000)
                if not bestWeight or weight < bestWeight then
                    bestWeight = weight
                    bestId = id
                    bestX = normX
                    bestY = normY
                end
            end
        end
    end

    return bestId, bestX, bestY
end

-- World position -> current UI map normalized coords, UNCLAMPED (cross-zone
-- targets extrapolate outside [0,1]; the projection handles that).
function qnav.WorldToCurrentMapUnclamped(uiMapId, gameMapId, worldX, worldY)
    uiMapId = tonumber(uiMapId)
    if not uiMapId then
        return nil
    end

    local mapUtils = type(addon.GetMapUtils) == "function" and addon:GetMapUtils() or nil
    if not mapUtils or type(mapUtils.GetMapAreaBounds) ~= "function" then
        return nil
    end

    local areaMapId, left, right, top, bottom = mapUtils.GetMapAreaBounds(uiMapId)
    if not areaMapId then
        return nil
    end

    if gameMapId ~= nil and areaMapId >= 0
        and tonumber(gameMapId) ~= tonumber(areaMapId) then
        return nil
    end

    return (left - worldY) / (left - right), (top - worldX) / (top - bottom)
end

-- ------------------------------------------------------------
-- Corpse navigation
-- ------------------------------------------------------------

function qnav.PushCorpseWaypointNative(mapId, x, y, worldZ)
    local fn = rawget(_G, "SetSuperTrackedCorpseWaypoint")
        or rawget(_G, "C_SuperTrack_SetSuperTrackedCorpseWaypoint")
    if type(fn) == "function" then
        pcall(fn, tonumber(mapId), tonumber(x), tonumber(y), tonumber(worldZ))
    end
end

function qnav.ClearCorpseWaypointNative()
    local fn = rawget(_G, "ClearSuperTrackedCorpseWaypoint")
        or rawget(_G, "C_SuperTrack_ClearSuperTrackedCorpseWaypoint")
    if type(fn) == "function" then
        pcall(fn)
    end
end

-- Highest-priority target: the player's corpse while a ghost.
function qnav.GetCorpseTarget(mapId)
    if addon.settings.navigation.corpseMarker == false then
        return nil
    end
    if not (UnitIsGhost and UnitIsGhost("player")) then
        return nil
    end

    local corpse = state.corpseLocation
    if not corpse or not corpse.m or not corpse.x or not corpse.y then
        return nil
    end

    local nx, ny = qnav.WorldToCurrentMapUnclamped(mapId, corpse.m, corpse.x, corpse.y)
    if not nx or not ny then
        return nil
    end

    return {
        source = "corpse",
        title = "Corpse",
        x = nx,
        y = ny,
        worldZ = corpse.z,
    }
end

-- Fed by the Graveyard module from the GRVY SMSG_CORPSE push.
function Navigation:SetCorpseLocation(gameMapId, worldX, worldY, worldZ)
    state.corpseLocation = {
        m = tonumber(gameMapId),
        x = tonumber(worldX),
        y = tonumber(worldY),
        z = tonumber(worldZ),
    }
    state.dirty = true
end

function Navigation:ClearCorpseLocation()
    state.corpseLocation = nil
    qnav.ClearCorpseWaypointNative()
    state.dirty = true
end

-- ------------------------------------------------------------
-- Quest highlight rings (native selection circles)
-- ------------------------------------------------------------

function qnav.ResolveHighlightNatives()
    local set = rawget(_G, "SetQuestHighlightEntries")
    local clear = rawget(_G, "ClearQuestHighlightEntries")
    if type(set) ~= "function" or type(clear) ~= "function" then
        return nil, nil
    end
    return set, clear
end

function qnav.ApplyHighlightEntries(entries)
    local set, clear = qnav.ResolveHighlightNatives()
    if not set then
        return
    end

    local count = math.min(#entries, 8)
    if count == 0 then
        pcall(clear)
        return
    end

    pcall(set, count,
        entries[1], entries[2], entries[3], entries[4],
        entries[5], entries[6], entries[7], entries[8])
end

-- Ring sets are keyed by quest AND completion state: open objectives ring
-- the kill/loot sources, a completed quest rings its creature quest ender.
-- Status is read from the quest log so the lookup flips the moment the log
-- does; the server pushes the turn-in set at completion, so the flip is
-- normally served from cache without a request.
function qnav.HighlightKey(questId)
    local complete = false
    local logIndex = type(FindQuestLogIndexByQuestId) == "function"
        and FindQuestLogIndexByQuestId(questId) or nil
    if logIndex and type(IsQuestLogIndexCompleted) == "function" then
        complete = IsQuestLogIndexCompleted(logIndex) and true or false
    end
    return questId .. ":" .. (complete and "1" or "0")
end

function qnav.OnKillEntries(data)
    if type(data) ~= "table" then
        return
    end

    -- The server answers QNAV, so the give-up guard in qnav.AllowRequest stays open.
    state.qnavAnyReplySeen = true

    local questId = tonumber(data.q)
    if not questId then
        return
    end

    state.qnavKillEntryCache = state.qnavKillEntryCache or {}

    -- {q, x=1}: the quest left the log (rewarded/abandoned). Drop both cached
    -- sets so a re-accepted repeatable quest resolves fresh, and clear the
    -- rings if it was the highlighted one.
    if tonumber(data.x) == 1 then
        state.qnavKillEntryCache[questId .. ":0"] = nil
        state.qnavKillEntryCache[questId .. ":1"] = nil
        if state.qnavHighlightQuestId == questId then
            state.qnavHighlightKey = nil
            local _, clear = qnav.ResolveHighlightNatives()
            if clear then
                pcall(clear)
            end
        end
        return
    end

    local entries = {}
    if type(data.e) == "table" then
        for i = 1, #data.e do
            local entry = tonumber(data.e[i])
            if entry and entry > 0 then
                entries[#entries + 1] = entry
            end
        end
    end

    local key = questId .. ":" .. (tonumber(data.c) == 1 and "1" or "0")
    state.qnavKillEntryCache[key] = entries

    -- Apply only when this exact (quest, status) set is the highlighted one
    -- (a slow reply must not ring a quest the player has switched away from;
    -- a pushed turn-in set waits for the quest log to flip on the next tick).
    if state.qnavHighlightKey == key then
        qnav.ApplyHighlightEntries(entries)
    end
end

-- Injects a live-resolved quest into the QuestMapData shape so the existing
-- seeding/cross-map/pin machinery picks it up unchanged.
function qnav.OnQuestCoords(data)
    if type(data) ~= "table" then
        return
    end

    state.qnavAnyReplySeen = true

    local questId = tonumber(data.q)
    if not questId then
        return
    end

    local mapData = addon.QuestMapData and addon.QuestMapData.quests
    if type(mapData) ~= "table" or mapData[questId] then
        return -- static data exists (or table missing); nothing to inject
    end

    local entry = { s = {}, r = {}, o = {} }
    local injectedAny = false

    local function Convert(list, out, isObjective)
        if type(list) ~= "table" then
            return
        end
        for i = 1, #list do
            local marker = list[i]
            local wmaId, nx, ny =
                qnav.WorldPointToMapData(marker and marker.m, marker and marker.x, marker and marker.y)
            if wmaId then
                out[#out + 1] = {
                    m = wmaId,
                    x = nx,
                    y = ny,
                    z = tonumber(marker.z),
                    i = isObjective and tonumber(marker.i) or nil,
                    k = marker.k,
                }
                injectedAny = true
            end
        end
    end

    Convert(data.o, entry.o, true)
    Convert(data.s, entry.s, false)
    Convert(data.r, entry.r, false)

    if injectedAny then
        mapData[questId] = entry
        state.dirty = true
    end
end

function qnav.EnsureHandlers()
    if state.qnavHandlersRegistered then
        return
    end

    local DC = qnav.GetProtocol()
    if not DC or type(DC.RegisterHandler) ~= "function" then
        return
    end

    DC:RegisterHandler(qnav.MODULE, qnav.SMSG_KILL_ENTRIES, qnav.OnKillEntries)
    DC:RegisterHandler(qnav.MODULE, qnav.SMSG_QUEST_COORDS, qnav.OnQuestCoords)
    state.qnavHandlersRegistered = true
end

-- Change-gated: keeps the DLL's ring entry set aligned with the currently
-- navigated quest. nil questId clears the rings.
-- Request rate caps. The navigated quest can legitimately OSCILLATE between
-- two candidates (nearest-quest flapping, followed/focused/watched precedence
-- churn), and the kill-entry request is REPLY-DEPENDENT: until a reply caches
-- the entries, a pure change-latch re-fires on every oscillation -- once per
-- update tick (0.15s). Against a server with QNAV disabled no reply ever
-- arrives, so that becomes a sustained ~7 req/s stream and the core's
-- DosProtection::EvaluateOpcode kicks the player. Upstream (WXL-UI-Tracker)
-- hit exactly this and fixed it with a 2s cooldown; these caps are the same
-- idea, plus a give-up so an unsupported server costs a handful of packets
-- rather than a trickle forever.
-- Kept on the qnav table, not as file-level locals: this chunk is at Lua's
-- 200-locals ceiling (see the header note on the qnav table).
qnav.REQUEST_COOLDOWN = 2      -- seconds between ANY two QNAV requests
qnav.QUEST_RETRY_COOLDOWN = 10 -- seconds before re-asking for the SAME quest
qnav.MAX_UNANSWERED = 3        -- give up for the session after this many silent requests

-- True when a QNAV request may go out now. Records the send when it allows one.
function qnav.AllowRequest(questId, sentAtTable)
    -- Server has never answered a QNAV request: assume the module is disabled
    -- (or the server predates it) and stop asking for the rest of the session.
    if not state.qnavAnyReplySeen
        and (state.qnavRequestCount or 0) >= qnav.MAX_UNANSWERED then
        return false
    end

    local now = GetTime() or 0

    if (now - (state.qnavLastRequestAt or -qnav.REQUEST_COOLDOWN)) < qnav.REQUEST_COOLDOWN then
        return false
    end

    local sentAt = sentAtTable and sentAtTable[questId]
    if sentAt and (now - sentAt) < qnav.QUEST_RETRY_COOLDOWN then
        return false
    end

    state.qnavLastRequestAt = now
    state.qnavRequestCount = (state.qnavRequestCount or 0) + 1
    if sentAtTable then
        sentAtTable[questId] = now
    end

    return true
end

function qnav.UpdateHighlight(questId)
    questId = tonumber(questId)
    if questId and questId <= 0 then
        questId = nil
    end

    if addon.settings.navigation.questHighlightRings == false then
        questId = nil
    end

    -- The highlight latch gates only the (native) ring updates. The request
    -- path below must stay reachable while a quest remains selected, so a
    -- rate-suppressed or lost request can still be retried later -- an early
    -- return on "unchanged" would leave that quest permanently unringed.
    -- The latch is the (quest, status) key: completing the quest changes the
    -- key, which swaps the rings from kill targets to the quest ender.
    local key = questId and qnav.HighlightKey(questId) or nil
    local changed = state.qnavHighlightKey ~= key
    state.qnavHighlightQuestId = questId
    state.qnavHighlightKey = key

    local _, clear = qnav.ResolveHighlightNatives()

    if not key then
        if changed and clear then
            pcall(clear)
        end
        return
    end

    local cached = state.qnavKillEntryCache and state.qnavKillEntryCache[key]
    if cached then
        if changed then
            qnav.ApplyHighlightEntries(cached)
        end
        return
    end

    -- No cache yet: drop the previous set's rings, then ask (rate-capped,
    -- per key so a status flip is not throttled by the earlier request).
    if changed and clear then
        pcall(clear)
    end

    state.qnavKillRequestedAt = state.qnavKillRequestedAt or {}
    if not qnav.AllowRequest(key, state.qnavKillRequestedAt) then
        return
    end

    qnav.EnsureHandlers()
    local DC = qnav.GetProtocol()
    if DC and type(DC.Request) == "function" then
        pcall(DC.Request, DC, qnav.MODULE, qnav.CMSG_KILL_ENTRIES, { q = questId })
    end
end

-- Deduped live-resolve request for quests missing from QuestMapData. Exposed
-- on the module table because SeedQuestPoiCacheFromMapData is defined
-- lexically earlier in this file (locals are not visible upward).
function Navigation.RequestQnavQuestResolve(questId)
    questId = tonumber(questId)
    if not questId or questId <= 0 then
        return
    end

    -- Permanent per-quest latch (a miss is a property of the generated table,
    -- not of the reply), plus the shared rate cap so a burst of misses -- e.g.
    -- a zone full of newly added quests -- cannot become a packet flood.
    state.qnavResolveRequested = state.qnavResolveRequested or {}
    if state.qnavResolveRequested[questId] then
        return
    end

    if not qnav.AllowRequest(questId, nil) then
        return -- no latch: retry on a later tick once the cooldown clears
    end
    state.qnavResolveRequested[questId] = true

    qnav.EnsureHandlers()
    local DC = qnav.GetProtocol()
    if DC and type(DC.Request) == "function" then
        pcall(DC.Request, DC, qnav.MODULE, qnav.CMSG_RESOLVE_QUEST, { q = questId })
    end
end

local function SelectQuestTarget(playerX, playerY, mapId)
    local followedTarget = GetFollowedQuestTarget(playerX, playerY, mapId)
    if followedTarget then
        return followedTarget
    end

    local focusedTarget = GetFocusedQuestTarget(playerX, playerY, mapId)
    if focusedTarget then
        if TryAutoSuperTrackQuestTarget(focusedTarget, mapId) then
            local autoTarget = GetFollowedQuestTarget(playerX, playerY, mapId)
            if autoTarget then
                return autoTarget
            end
        end
        return focusedTarget
    end

    local watchedTarget = GetWatchedQuestTarget(playerX, playerY, mapId)
    if watchedTarget then
        if TryAutoSuperTrackQuestTarget(watchedTarget, mapId) then
            local autoTarget = GetFollowedQuestTarget(playerX, playerY, mapId)
            if autoTarget then
                return autoTarget
            end
        end
        return watchedTarget
    end

    local questLogTarget = GetQuestLogTarget(playerX, playerY, mapId)
    if questLogTarget and TryAutoSuperTrackQuestTarget(questLogTarget, mapId) then
        local autoTarget = GetFollowedQuestTarget(playerX, playerY, mapId)
        if autoTarget then
            return autoTarget
        end
    end

    return questLogTarget
end

-- Finding the quest target walks every objective area of the quest, or of all
-- quests while none has a position here. An event or a player action (state.dirty)
-- resolves it at once, otherwise once a second is enough: the marker is projected
-- from the player's position on every update anyway.
local QUEST_TARGET_MAX_AGE = 1.0

local function SelectTarget(playerX, playerY, mapId)
    local fixedTarget = qnav.GetCorpseTarget(mapId) or GetManualTarget(mapId) or GetSuperTrackedNonQuestTarget(mapId)
    if fixedTarget then
        state.questTargetAt = nil
        return fixedTarget
    end

    local now = GetTime() or 0
    if state.questTargetAt and now - state.questTargetAt < QUEST_TARGET_MAX_AGE
        and state.questTargetMapId == mapId and state.questTargetFollowedId == state.followedQuestId then
        return state.questTarget
    end

    state.questTarget = SelectQuestTarget(playerX, playerY, mapId)
    state.questTargetAt = now
    state.questTargetMapId = mapId
    state.questTargetFollowedId = state.followedQuestId
    return state.questTarget
end

local function EnsureLiveGroupMarkerContainer()
    if state.groupMarkerContainer then
        return state.groupMarkerContainer
    end

    local container = CreateFrame("Frame", nil, UIParent)
    container:SetAllPoints(UIParent)
    container:SetFrameStrata("BACKGROUND")
    container:SetFrameLevel(4)
    container:EnableMouse(false)
    state.groupMarkerContainer = container
    return container
end

state.AcquireLiveGroupMarker = function(index)
    local existing = state.groupFrames[index]
    if existing then
        return existing
    end

    local container = EnsureLiveGroupMarkerContainer()
    if not container then
        return nil
    end

    local frame = CreateFrame("Frame", nil, container)
    frame:SetSize(88, 88)
    frame:EnableMouse(false)
    frame:SetFrameLevel(container:GetFrameLevel() + index)

    frame.Icon = frame:CreateTexture(nil, "ARTWORK")
    if TrySetTrackedIconAtlas(frame.Icon) then
        frame.iconBaseWidth = frame.Icon:GetWidth()
        frame.iconBaseHeight = frame.Icon:GetHeight()
        if not frame.iconBaseWidth or frame.iconBaseWidth <= 0 or not frame.iconBaseHeight or frame.iconBaseHeight <= 0 then
            frame.iconBaseWidth = ICON_WIDTH
            frame.iconBaseHeight = ICON_HEIGHT
        end
    else
        frame.Icon:SetTexture(TEXTURE_ATLAS)
        frame.Icon:SetTexCoord(unpack(ICON_TEXCOORD))
        frame.iconBaseWidth = ICON_WIDTH
        frame.iconBaseHeight = ICON_HEIGHT
    end
    frame.iconBaseWidth = frame.iconBaseWidth * state.liveGroupConfig.hudScale
    frame.iconBaseHeight = frame.iconBaseHeight * state.liveGroupConfig.hudScale
    frame.Icon:SetSize(frame.iconBaseWidth, frame.iconBaseHeight)
    frame.Icon:SetPoint("CENTER", frame, "CENTER", 0, 0)

    frame.Glow = frame:CreateTexture(nil, "BACKGROUND")
    frame.Glow:SetTexture("Interface\\Minimap\\UI-Minimap-Ping-Center")
    frame.Glow:SetBlendMode("ADD")
    frame.Glow:SetPoint("CENTER", frame.Icon, "CENTER", 0, 0)
    frame.Glow:SetSize(frame.iconBaseWidth * 1.8, frame.iconBaseHeight * 1.55)

    frame.Arrow = frame:CreateTexture(nil, "OVERLAY")
    if TrySetTrackedArrowAtlas(frame.Arrow) then
        frame.arrowBaseWidth = frame.Arrow:GetWidth()
        frame.arrowBaseHeight = frame.Arrow:GetHeight()
        if not frame.arrowBaseWidth or frame.arrowBaseWidth <= 0 or not frame.arrowBaseHeight or frame.arrowBaseHeight <= 0 then
            frame.arrowBaseWidth = ARROW_WIDTH
            frame.arrowBaseHeight = ARROW_HEIGHT
        end
    else
        frame.Arrow:SetTexture(TEXTURE_ATLAS)
        frame.Arrow:SetTexCoord(unpack(ARROW_TEXCOORD))
        frame.arrowBaseWidth = ARROW_WIDTH
        frame.arrowBaseHeight = ARROW_HEIGHT
    end
    frame.arrowBaseWidth = frame.arrowBaseWidth * state.liveGroupConfig.hudScale
    frame.arrowBaseHeight = frame.arrowBaseHeight * state.liveGroupConfig.hudScale
    frame.arrowAnchorY = ARROW_ANCHOR_Y * 0.65
    frame.Arrow:SetSize(frame.arrowBaseWidth, frame.arrowBaseHeight)
    frame.Arrow:SetPoint("CENTER", frame, "CENTER", 0, frame.arrowAnchorY)
    frame.Arrow:Hide()

    frame.Label = frame:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    frame.Label:SetPoint("TOP", frame.Icon, "BOTTOM", 0, -2)
    frame.Label:SetWidth(120)
    frame.Label:SetJustifyH("CENTER")
    frame.Label:SetShadowColor(0, 0, 0, 0.95)
    frame.Label:SetShadowOffset(1, -1)
    frame.Label:SetText("")
    frame.Label:Hide()

    state.groupFrames[index] = frame
    return frame
end

state.ClearLiveGroupHudMarkers = function()
    for index = 1, #state.groupFrames do
        local frame = state.groupFrames[index]
        frame:Hide()
        if frame.Label then
            frame.Label:SetText("")
            frame.Label:Hide()
        end
        if frame.Arrow then
            frame.Arrow:ClearAllPoints()
            frame.Arrow:SetPoint("CENTER", frame, "CENTER", 0, frame.arrowAnchorY or (ARROW_ANCHOR_Y * 0.65))
            frame.Arrow:Hide()
        end
    end
end

local function EnsureFrame()
    if state.frame then
        return state.frame
    end

    local frame = CreateFrame("Frame", "DCQOSNavigationFrame", UIParent)
    frame:SetSize(120, 120)
    frame:SetFrameStrata("BACKGROUND")
    frame:SetFrameLevel(5)
    frame:EnableMouse(false)
    frame:Hide()

    frame.Icon = frame:CreateTexture(nil, "ARTWORK")
    if TrySetTrackedIconAtlas(frame.Icon) then
        frame.iconBaseWidth = frame.Icon:GetWidth()
        frame.iconBaseHeight = frame.Icon:GetHeight()

        if not frame.iconBaseWidth or frame.iconBaseWidth <= 0 or not frame.iconBaseHeight or frame.iconBaseHeight <= 0 then
            frame.iconBaseWidth = ICON_WIDTH
            frame.iconBaseHeight = ICON_HEIGHT
            frame.Icon:SetSize(frame.iconBaseWidth, frame.iconBaseHeight)
        end
    else
        frame.Icon:SetTexture(TEXTURE_ATLAS)
        frame.Icon:SetTexCoord(unpack(ICON_TEXCOORD))
        frame.iconBaseWidth = ICON_WIDTH
        frame.iconBaseHeight = ICON_HEIGHT
        frame.Icon:SetSize(frame.iconBaseWidth, frame.iconBaseHeight)
    end
    frame.Icon:SetPoint("CENTER", frame, "CENTER", 0, 0)

    frame.IconShadow = frame:CreateTexture(nil, "BACKGROUND")
    if TrySetTrackedIconAtlas(frame.IconShadow) then
        frame.IconShadow:SetSize(frame.iconBaseWidth or ICON_WIDTH, frame.iconBaseHeight or ICON_HEIGHT)
    else
        frame.IconShadow:SetTexture(TEXTURE_ATLAS)
        frame.IconShadow:SetTexCoord(unpack(ICON_TEXCOORD))
        frame.IconShadow:SetSize(frame.iconBaseWidth or ICON_WIDTH, frame.iconBaseHeight or ICON_HEIGHT)
    end
    frame.IconShadow:SetPoint("CENTER", frame.Icon, "CENTER", 1, -1)
    frame.IconShadow:SetVertexColor(0, 0, 0, 0.45)

    -- No glow ring: the yellow "Ping-Expand" circle around the diamond read as
    -- clutter (user request to remove it). frame.IconGlow stays nil; every use
    -- site is already `if frame.IconGlow then`-guarded.

    frame.Arrow = frame:CreateTexture(nil, "OVERLAY")
    if TrySetTrackedArrowAtlas(frame.Arrow) then
        frame.arrowBaseWidth = frame.Arrow:GetWidth()
        frame.arrowBaseHeight = frame.Arrow:GetHeight()

        if not frame.arrowBaseWidth or frame.arrowBaseWidth <= 0 or not frame.arrowBaseHeight or frame.arrowBaseHeight <= 0 then
            frame.arrowBaseWidth = ARROW_WIDTH
            frame.arrowBaseHeight = ARROW_HEIGHT
            frame.Arrow:SetSize(frame.arrowBaseWidth, frame.arrowBaseHeight)
        end
    else
        frame.Arrow:SetTexture(TEXTURE_ATLAS)
        frame.Arrow:SetTexCoord(unpack(ARROW_TEXCOORD))
        frame.arrowBaseWidth = ARROW_WIDTH
        frame.arrowBaseHeight = ARROW_HEIGHT
        frame.Arrow:SetSize(frame.arrowBaseWidth, frame.arrowBaseHeight)
    end
    frame.Arrow:SetPoint("CENTER", frame, "CENTER", 0, ARROW_ANCHOR_Y)
    frame.Arrow:Hide()

    frame.DistanceText = frame:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    frame.DistanceText:SetPoint("TOP", frame.Icon, "BOTTOM", 0, -8)
    frame.DistanceText:SetTextColor(1.0, 0.82, 0.0)
    frame.DistanceText:SetText("")

    frame.EtaText = frame:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    frame.EtaText:SetPoint("TOP", frame.DistanceText, "BOTTOM", 0, -2)
    frame.EtaText:SetTextColor(0.75, 0.88, 1.0)
    frame.EtaText:SetText("")
    frame.EtaText:Hide()

    frame.WaypointText = frame:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    frame.WaypointText:SetPoint("TOP", frame.EtaText, "BOTTOM", 0, -2)
    frame.WaypointText:SetTextColor(0.85, 0.95, 1.0)
    frame.WaypointText:SetText("")
    frame.WaypointText:Hide()

    state.frame = frame
    return frame
end
-- C_Navigation.GetFrame and GetFrameState above reach it through this field.
Navigation._EnsureFrame = EnsureFrame

local function ClearPrimaryMarker()
    local frame = EnsureFrame()
    frame:Hide()
    frame:SetAlpha(1)
    frame.Icon:SetSize(frame.iconBaseWidth or ICON_WIDTH, frame.iconBaseHeight or ICON_HEIGHT)
    frame.Icon:SetVertexColor(1.0, 0.88, 0.32)
    if frame.IconShadow then
        frame.IconShadow:SetSize((frame.iconBaseWidth or ICON_WIDTH) + 2, (frame.iconBaseHeight or ICON_HEIGHT) + 2)
        frame.IconShadow:SetVertexColor(0, 0, 0, 0.45)
    end
    if frame.IconGlow then
        frame.IconGlow:SetSize((frame.iconBaseWidth or ICON_WIDTH) * 2.1, (frame.iconBaseHeight or ICON_HEIGHT) * 1.85)
        frame.IconGlow:SetVertexColor(1.0, 0.88, 0.32, 0.16)
    end
    frame.Arrow:SetSize(frame.arrowBaseWidth or ARROW_WIDTH, frame.arrowBaseHeight or ARROW_HEIGHT)
    frame.Arrow:SetVertexColor(1, 1, 1)
    frame.Arrow:ClearAllPoints()
    frame.Arrow:SetPoint("CENTER", frame, "CENTER", 0, ARROW_ANCHOR_Y)
    frame.Arrow:Hide()
    frame.DistanceText:SetText("")
    frame.EtaText:SetText("")
    frame.EtaText:Hide()
    if frame.WaypointText then
        frame.WaypointText:SetText("")
        frame.WaypointText:Hide()
    end
    state.target = nil
    state.lastDistance = nil
    state.lastFacing = nil
    state.lastDirection = nil
    state.lastRelative = nil
    state.lastPoiSource = nil
    state.lastProjectedRadius = nil
    state.lastClamped = nil
    state.arrivalAlertedAt = nil
    state.lastTargetKey = nil
    state.lastVisualTargetKey = nil
    state.transparentUntil = nil
    state.lastNavState = nil
    state.lastAlpha = nil
    ResetTravelMetrics()
end

local function ClearMarker()
    ClearPrimaryMarker()
        Navigation._ClearLiveGroupMarkers()
end

local function MaybeClearManualOnArrival(target, distanceYards)
    local settings = addon.settings.navigation
    if not settings.autoClearManualOnReach then
        return
    end
    if not target or target.source ~= "manual" then
        return
    end
    if not distanceYards or distanceYards > (settings.arrivalDistanceYards or 8) then
        return
    end

    local now = GetTime() or 0
    if now - (state.reachedMessageAt or 0) < 1.5 then
        return
    end

    settings.manual.active = false
    addon:SaveSettings()
    state.reachedMessageAt = now
    if addon.Notify then
        addon:Notify("Navigation destination reached.", "success", { title = "Navigation" })
    else
        addon:Print("Navigation: destination reached.", true)
    end
end

local function GetTargetWaypointText(target, mapId)
    if not target then
        return nil
    end

    local text = nil

    if mapId then
        local wx, wy, waypointText = ShimGetNextWaypointForMap(mapId)
        if waypointText then
            if target.x and target.y and wx and wy then
                local dx = math_abs(target.x - wx)
                local dy = math_abs(target.y - wy)
                if dx <= 0.005 and dy <= 0.005 then
                    text = waypointText
                end
            else
                text = waypointText
            end
        end
    end

    if (not text or text == "") and target.source == "manual" and target.title then
        text = target.title
    end

    if (not text or text == "") and target.questId and state.followedQuestId == target.questId and state.followedQuestTitle then
        text = state.followedQuestTitle
    end

    if not text or text == "" then
        text = target.title
    end

    if type(text) ~= "string" or text == "" then
        return nil
    end

    if string.len(text) > 72 then
        text = string.sub(text, 1, 69) .. "..."
    end

    return text
end

local function UpdateMarker()
    local settings = addon.settings.navigation
    -- Published arrival state (read by the WatchFrame in-range pulse). Reset up
    -- front so every early-return path below leaves it cleared.
    state.arrivalInRange = false
    if not settings.enabled then
        ClearMarker()
        return
    end

    MaybeSyncCurrentZoneMap(false)

    local playerX, playerY, mapId = GetPlayerMapPositionSafe()
    if not playerX or not playerY or not mapId then
        ClearMarker()
        return
    end

    local facing = (type(GetPlayerFacing) == "function") and (GetPlayerFacing() or 0) or 0
    if type(state.nativeNavigationSetPlayerState) == "function" then
        pcall(state.nativeNavigationSetPlayerState, tonumber(mapId), tonumber(playerX), tonumber(playerY), tonumber(facing or 0))
    end

    Navigation._UpdateLiveGroupMarkers(playerX, playerY, mapId, settings)

    local target = SelectTarget(playerX, playerY, mapId)
    if not target then
        qnav.UpdateHighlight(nil)
        ClearPrimaryMarker()
        return
    end

    -- Keep the DLL's quest-highlight ring entries aligned with the navigated
    -- quest (nil for corpse/manual/waypoint targets -> rings clear).
    qnav.UpdateHighlight(target.questId)

    local frame = EnsureFrame()
    frame:SetScale(settings.markerScale or 1.0)

    local navX, navY, navRadiusYards, boundaryPoints, insideQuestArea, areaCenterX, areaCenterY = ResolveQuestTargetNavigationPoint(playerX, playerY, mapId, target)
    navX = navX or target.x
    navY = navY or target.y
    target.boundaryPoints = boundaryPoints
    target.insideArea = insideQuestArea == true
    target.centerX = areaCenterX or target.x
    target.centerY = areaCenterY or target.y

    local visualX = target.x or navX
    local visualY = target.y or navY
    if target.questId and target.questId > 0 then
        visualX = target.centerX or target.x or navX
        visualY = target.centerY or target.y or navY
    else
        visualX = navX
        visualY = navY
    end

    target.navX = navX
    target.navY = navY
    target.visualX = visualX
    target.visualY = visualY
    target.radiusYards = navRadiusYards

    local distanceYards, dxYards, dyYards = ComputeDistanceYards(mapId, playerX, playerY, navX, navY)
    local projectionDistanceYards, projectionDxYards, projectionDyYards = ComputeDistanceYards(mapId, playerX, playerY, visualX, visualY)
    if not projectionDistanceYards then
        projectionDistanceYards = distanceYards
        projectionDxYards = dxYards
        projectionDyYards = dyYards
        visualX = navX
        visualY = navY
    end
    state.target = target
    state.lastDistance = distanceYards

    local targetKey = BuildTargetKey(target)
    UpdateTravelMetrics(distanceYards, targetKey)

    -- Keep native supertrack state aligned with the currently focused quest POI
    -- so native navigation frame projection can resolve active target geometry.
    if target and type(target.x) == "number" and type(target.y) == "number" and tonumber(mapId) then
        -- True ground height for the picked point (QuestMapData spawn Z). Passed
        -- to the native waypoint so the projection pins the marker on the real
        -- ground instead of tracing/approximating (the "floating in the sky /
        -- pinned on the mountain face" class of bugs).
        local waypointWorldZ = FindCachedWorldZ(tonumber(target.questId), tonumber(mapId), visualX, visualY)
            or tonumber(target.worldZ)

        local nativeSyncKey = string.format(
            "%d:%.5f:%.5f:%s:%s",
            tonumber(mapId) or 0,
            tonumber(visualX) or 0,
            tonumber(visualY) or 0,
            tostring(target.questId or ""),
            tostring(waypointWorldZ or "")
        )

        if nativeSyncKey ~= state.lastNativeNavigationSyncKey then
            state.lastNativeNavigationSyncKey = nativeSyncKey

            -- Corpse targets feed the DLL's dedicated corpse supertrack slot
            -- (highest projection priority + real IsSuperTrackingCorpse);
            -- any other target clears it.
            if target.source == "corpse" then
                qnav.PushCorpseWaypointNative(mapId, visualX, visualY, waypointWorldZ)
            else
                qnav.ClearCorpseWaypointNative()
            end

            local qid = tonumber(target.questId)
            if qid and qid > 0 and type(state.nativeSetSuperTrackedQuestID) == "function" then
                pcall(state.nativeSetSuperTrackedQuestID, qid)
            end

            if type(target.title) == "string" and target.title ~= ""
                and type(state.nativeSetSuperTrackedQuestName) == "function" then
                pcall(state.nativeSetSuperTrackedQuestName, target.title)
            end

            if type(state.nativeSetSuperTrackedQuestWaypointForMap) == "function" then
                pcall(state.nativeSetSuperTrackedQuestWaypointForMap, tonumber(mapId), visualX, visualY, waypointWorldZ)
            end
        end
    end

    MaybeClearManualOnArrival(target, distanceYards)

    local direction, relative = ComputeRelativeHeading(
        facing,
        playerX,
        playerY,
        visualX,
        visualY,
        projectionDxYards,
        projectionDyYards
    )

    -- Damp tiny heading noise so the marker stays visually fixed when aligned.
    local headingDeadzone = math_rad(1.25)
    if math_abs(relative) < headingDeadzone then
        relative = 0
    end

    state.lastFacing = facing
    state.lastDirection = direction
    state.lastRelative = relative

    local arrivalDistance = settings.arrivalDistanceYards or 8
    local arrived = distanceYards and distanceYards <= arrivalDistance
    local now = GetTime() or 0

    -- Publish arrival state so the quest tracker can pulse the tracked row in
    -- lock-step with the HUD marker below.
    state.arrivalInRange = arrived and true or false
    state.arrivalQuestId = tonumber(target.questId) or nil
    state.arrivalDistanceYards = distanceYards

    local iconBaseWidth = frame.iconBaseWidth or ICON_WIDTH
    local iconBaseHeight = frame.iconBaseHeight or ICON_HEIGHT
    local arrowBaseWidth = frame.arrowBaseWidth or ARROW_WIDTH
    local arrowBaseHeight = frame.arrowBaseHeight or ARROW_HEIGHT

    local iconR, iconG, iconB = 1.0, 0.88, 0.32
    if settings.colorizeArrow and not arrived then
        local headingR, headingG, headingB = GetHeadingColor(relative)
        iconR = (iconR * 0.62) + (headingR * 0.38)
        iconG = (iconG * 0.62) + (headingG * 0.38)
        iconB = (iconB * 0.62) + (headingB * 0.38)
    end

    local iconWidth = iconBaseWidth * 1.10
    local iconHeight = iconBaseHeight * 1.10

    if arrived then
        iconR, iconG, iconB = 0.20, 1.0, 0.35
        if settings.pulseOnArrival then
            local pulse = 1 + (0.12 * math_abs(math_sin(now * 7.5)))
            iconWidth = iconWidth * pulse
            iconHeight = iconHeight * pulse
        end
        if settings.playArrivalSound
            and type(PlaySound) == "function"
            and ((not state.arrivalAlertedAt) or (now - state.arrivalAlertedAt) > 2) then
            pcall(PlaySound, "MapPing")
            state.arrivalAlertedAt = now
        end
    else
        state.arrivalAlertedAt = nil
    end

    frame.Icon:SetSize(iconWidth, iconHeight)
    frame.Icon:SetVertexColor(iconR, iconG, iconB)
    frame.Arrow:SetSize(arrowBaseWidth, arrowBaseHeight)
    frame.Arrow:SetVertexColor(1, 1, 1)

    if frame.IconShadow then
        frame.IconShadow:SetSize(iconWidth + 2, iconHeight + 2)
        frame.IconShadow:SetVertexColor(0, 0, 0, arrived and 0.30 or 0.42)
    end

    if frame.IconGlow then
        local glowAlpha
        if arrived then
            glowAlpha = 0.30
            if settings.pulseOnArrival then
                glowAlpha = glowAlpha + (0.08 * math_abs(math_sin(now * 7.5)))
            end
        else
            glowAlpha = 0.18
        end

        frame.IconGlow:SetSize(iconWidth * 2.05, iconHeight * 1.85)
        frame.IconGlow:SetVertexColor(iconR, iconG, iconB, glowAlpha)
    end

    local projectionScale = settings.distanceScreenScale or 0.45
    if projectionScale < 0.05 then
        projectionScale = 0.05
    end

    local configuredYOffset = settings.inFrontYOffset
    local anchorYOffset
    if configuredYOffset == nil or configuredYOffset == -120 or configuredYOffset == 130 then
        -- Migrate legacy defaults so the marker follows POI-relative placement.
        anchorYOffset = 0
    else
        anchorYOffset = configuredYOffset
    end
    if anchorYOffset > 120 then
        anchorYOffset = 120
    elseif anchorYOffset < -260 then
        anchorYOffset = -260
    end

    local ellipseMajorAxis, ellipseMinorAxis = GetBlizzlikeEllipseRadii(settings)
    local projectedX
    local projectedY
    local clampedToEllipse = false
    local usingNativeProjection = false
    local nativeNavState = nil
    local fallbackRadius = nil

    -- Native-first path (Blizzard-like): when a native projection export exists,
    -- use it as authoritative frame position/state and only fall back to Lua math.
    local getNativeNavigationFrameState = nil
    if type(state.nativeNavigationGetFrameState) == "function" then
        getNativeNavigationFrameState = state.nativeNavigationGetFrameState
    elseif type(_G.GetNavigationFrameState) == "function" then
        getNativeNavigationFrameState = _G.GetNavigationFrameState
    elseif type(_G.C_Navigation_GetFrameState) == "function" then
        getNativeNavigationFrameState = _G.C_Navigation_GetFrameState
    end

    local rawX
    local rawY
    local useNativeProjection = getNativeNavigationFrameState
    local nativeUsedWorldProjection = nil

    if useNativeProjection then
        local ok, nativeX, nativeY, stateValue, clampedValue, worldProjectionValue = pcall(getNativeNavigationFrameState)
        if ok and type(nativeX) == "number" and type(nativeY) == "number" then
            -- PING-MIRROR conversion. The native returns the target's ABSOLUTE
            -- PercToScreenPos coordinates (exactly like the ping pipeline's
            -- ConvertCoordsToScreenSpace); convert to a UIParent CENTER offset
            -- the way PingSystem.lua does: divide by the effective scale, then
            -- subtract UIParent's true centre. (Deriving the centre natively via
            -- PercToScreenPos(0.5, 0.5) was wrong on the X axis and displaced
            -- every projection horizontally.)
            local uiScale = (UIParent and type(UIParent.GetEffectiveScale) == "function" and UIParent:GetEffectiveScale()) or 1
            if uiScale and uiScale > 0 then
                nativeX = nativeX / uiScale
                nativeY = nativeY / uiScale
            end
            local uiCenterX, uiCenterY
            if UIParent and type(UIParent.GetCenter) == "function" then
                uiCenterX, uiCenterY = UIParent:GetCenter()
            end
            if not uiCenterX or not uiCenterY then
                uiCenterX = ((UIParent and UIParent:GetWidth()) or 0) * 0.5
                uiCenterY = ((UIParent and UIParent:GetHeight()) or 0) * 0.5
            end
            nativeX = nativeX - uiCenterX
            nativeY = nativeY - uiCenterY

            projectedX = nativeX
            projectedY = nativeY
            rawX = nativeX
            rawY = nativeY
            nativeNavState = tonumber(stateValue)

            if type(worldProjectionValue) == "boolean" then
                nativeUsedWorldProjection = worldProjectionValue
            end

            -- Edge clamping is Lua-owned now (the native no longer clamps): an
            -- off-viewport target rides the screen-edge ellipse with the arrow.
            local outsideEllipse = false
            if ellipseMajorAxis > 0 and ellipseMinorAxis > 0 then
                outsideEllipse = ((nativeX * nativeX) / (ellipseMajorAxis * ellipseMajorAxis))
                    + ((nativeY * nativeY) / (ellipseMinorAxis * ellipseMinorAxis)) > 1
            end
            clampedToEllipse = (clampedValue == true) or (nativeNavState == NAV_STATE_OCCLUDED) or outsideEllipse

            if clampedToEllipse then
                local clampedX, clampedY = ClampPointToEllipse(nativeX, nativeY, ellipseMajorAxis, ellipseMinorAxis)
                projectedX = clampedX
                projectedY = clampedY
                if nativeNavState == NAV_STATE_IN_RANGE then
                    nativeNavState = NAV_STATE_OCCLUDED
                end
            end

            if nativeNavState == nil then
                nativeNavState = (clampedToEllipse and NAV_STATE_OCCLUDED or NAV_STATE_IN_RANGE)
            end

            usingNativeProjection = true

            if nativeNavState == NAV_STATE_INVALID then
                -- The target has no valid screen position (behind the camera).
                -- RETAIL semantics: the pin is CLAMPED to the screen edge with its
                -- directional arrow -- it never disappears when you turn around
                -- (hiding it here was the "arrow/diamond is missing" bug). The
                -- native returns (0,0) for this case, so discard its offsets and
                -- fall through to the Lua bearing edge-pin below.
                usingNativeProjection = false
                nativeNavState = nil
                projectedX = nil
                projectedY = nil
                rawX = nil
                rawY = nil
            end
        elseif ok then
            local nowStamp = GetTime() or 0
            if (nowStamp - (state.lastNativeProjectionNilAt or 0)) > 2.0 then
                state.lastNativeProjectionNilAt = nowStamp
                DebugNavigationProjection("native-frame-state unavailable (function returned nil); falling back to Lua projection", true)
            end
        end
    end

    if not usingNativeProjection then
        if type(projectionDxYards) ~= "number" or type(projectionDyYards) ~= "number" then
            DebugNavigationProjection("reject: missing map delta for target " .. tostring(targetKey), true)
            ClearPrimaryMarker()
            return
        end

        -- Bearing-only fallback. Without a native world projection the only truth we
        -- have is the target's DIRECTION, not its screen position -- placing the marker
        -- at distance*scale from screen center made it orbit the character whenever the
        -- camera turned (the "diamond circling the player" complaint). Retail/Ascension
        -- semantics for an unprojectable target are a CLAMPED EDGE INDICATOR: pin the
        -- marker on the edge ellipse along the bearing, directional arrow pointing out,
        -- and let the distance text carry the range. On arrival, park it just above the
        -- character instead (the target is effectively at the player).
        fallbackRadius = math_sqrt((projectionDxYards * projectionDxYards) + (projectionDyYards * projectionDyYards)) * projectionScale

        if arrived then
            rawX = 0
            rawY = (anchorYOffset ~= 0) and anchorYOffset or 60
            projectedX = rawX
            projectedY = rawY
            clampedToEllipse = false
        else
            -- Push well outside the ellipse so the clamp always lands ON the ring.
            local pushRadius = ellipseMajorAxis + ellipseMinorAxis
            rawX = math_sin(relative) * pushRadius
            rawY = math_cos(relative) * pushRadius
            projectedX, projectedY = ClampPointToEllipse(rawX, rawY, ellipseMajorAxis, ellipseMinorAxis)
            clampedToEllipse = true
        end
    end

    local projectionState = nativeNavState
    if projectionState == nil then
        projectionState = clampedToEllipse and NAV_STATE_OCCLUDED or NAV_STATE_IN_RANGE
    end

    if IsNavigationDebugOn() then
        local projectionDebugKey = string.format(
            "%s:%d:%d:%s",
            tostring(targetKey or "n/a"),
            math_floor((projectedX or 0) / 8),
            math_floor((projectedY or 0) / 8),
            clampedToEllipse and "1" or "0"
        )

        local dxDebug = tonumber(dxYards) or 0
        local dyDebug = tonumber(dyYards) or 0
        DebugNavigationProjection(
            string.format(
                "target=%s src=%s dist=%s dx=%.2f dy=%.2f rel=%.1f radius=%s rawX=%.2f rawY=%.2f px=%.2f py=%.2f clamp=%s state=%s",
                tostring(targetKey or "n/a"),
                tostring(usingNativeProjection and ((nativeUsedWorldProjection == true and "native-world") or "native-fallback") or (target.poiSource or target.source or "n/a")),
                distanceYards and string.format("%.1f", distanceYards) or "nil",
                dxDebug,
                dyDebug,
                math_deg(relative or 0),
                fallbackRadius and string.format("%.2f", fallbackRadius) or "n/a",
                rawX or 0,
                rawY or 0,
                projectedX or 0,
                projectedY or 0,
                tostring(clampedToEllipse == true),
                GetNavStateName(projectionState)
            ),
            false,
            projectionDebugKey
        )
    end

    DebugNativeProjectionStats()

    local projectedRadius = math_sqrt((projectedX * projectedX) + (projectedY * projectedY))

    state.lastPoiSource = target.poiSource
    state.lastProjectedRadius = projectedRadius
    state.lastClamped = clampedToEllipse

    if frame.IconGlow and clampedToEllipse and not arrived then
        frame.IconGlow:SetVertexColor(iconR, iconG, iconB, 0.10)
    end

    if state.lastVisualTargetKey ~= targetKey then
        state.lastVisualTargetKey = targetKey
        state.transparentUntil = now + 0.2
        frame:SetAlpha(0)
    end

    local navState = nativeNavState
    if navState == nil then
        if not distanceYards then
            navState = NAV_STATE_INVALID
        elseif clampedToEllipse then
            navState = NAV_STATE_OCCLUDED
        else
            navState = NAV_STATE_IN_RANGE
        end
    end

    -- Arrival override only. (The old Ascension distance rules -- hide beyond
    -- 1500yd, occlude beyond 727yd -- were removed: they assume a separate
    -- native in-world pin, and on this client they just made the supertracker
    -- invisible across the huge custom zones. Retail keeps the pin visible at
    -- any distance; the distance text carries the range.)
    if arrived then
        navState = NAV_STATE_IN_RADIUS
    end

    local alpha = GetEmulatedNavigationAlpha(frame, navState, clampedToEllipse, now)
    frame:SetAlpha(alpha)
    state.lastNavState = navState
    state.lastAlpha = alpha

    frame:ClearAllPoints()
    frame:SetPoint("CENTER", UIParent, "CENTER", projectedX, projectedY)

    if settings.colorizeArrow and not arrived then
        local r, g, b = GetHeadingColor(relative)
        frame.Arrow:SetVertexColor(r, g, b)
    else
        frame.Arrow:SetVertexColor(1, 1, 1)
    end

    -- Quest targets normally hide the pointer (the diamond sits ON the objective when a
    -- real projection exists), but an edge-clamped indicator without its directional
    -- arrow is just a floating diamond -- show the pointer whenever we're clamped.
    local showQuestArrow = clampedToEllipse or not (target and target.questId and target.questId > 0)

    if clampedToEllipse and showQuestArrow then
        local length = math_sqrt((projectedX * projectedX) + (projectedY * projectedY))
        if length > 0 then
            local toArrowX = projectedX / length
            local toArrowY = projectedY / length
            local angle = Atan2(toArrowX, toArrowY)

            if frame.Arrow.SetRotation then
                frame.Arrow:SetRotation(-angle)
            end

            local navFrameRadius = math_max(frame.Icon:GetWidth() or iconBaseWidth, frame.Icon:GetHeight() or iconBaseHeight)
            frame.Arrow:ClearAllPoints()
            frame.Arrow:SetPoint("CENTER", frame, "CENTER", toArrowX * navFrameRadius, toArrowY * navFrameRadius)
        else
            frame.Arrow:ClearAllPoints()
            frame.Arrow:SetPoint("CENTER", frame, "CENTER", 0, ARROW_ANCHOR_Y)
        end
        frame.Arrow:Show()
    else
        frame.Arrow:ClearAllPoints()
        frame.Arrow:SetPoint("CENTER", frame, "CENTER", 0, ARROW_ANCHOR_Y)
        frame.Arrow:Hide()
    end

    local waypointText = nil
    if settings.showWaypointText then
        waypointText = GetTargetWaypointText(target, mapId)
    end

    if (not clampedToEllipse) and settings.showDistance and distanceYards then
        if arrived then
            frame.DistanceText:SetText("Arrived")
            frame.DistanceText:SetTextColor(0.2, 1.0, 0.35)
        else
            frame.DistanceText:SetText(FormatDistance(distanceYards))
            frame.DistanceText:SetTextColor(1.0, 0.82, 0.0)
        end
        frame.DistanceText:Show()

        local etaText = (settings.showEta and not arrived) and FormatEta(state.etaSeconds) or nil
        if etaText then
            frame.EtaText:SetText(etaText)
            frame.EtaText:Show()
        else
            frame.EtaText:SetText("")
            frame.EtaText:Hide()
        end
    else
        frame.DistanceText:SetText("")
        frame.DistanceText:Hide()
        frame.EtaText:SetText("")
        frame.EtaText:Hide()
    end

    if (not clampedToEllipse) and waypointText then
        local anchorFrame = frame.Icon
        local yOffset = -8

        if frame.EtaText:IsShown() then
            anchorFrame = frame.EtaText
            yOffset = -2
        elseif frame.DistanceText:IsShown() then
            anchorFrame = frame.DistanceText
            yOffset = -2
        end

        frame.WaypointText:ClearAllPoints()
        frame.WaypointText:SetPoint("TOP", anchorFrame, "BOTTOM", 0, yOffset)
        frame.WaypointText:SetText(waypointText)
        frame.WaypointText:Show()
    else
        frame.WaypointText:SetText("")
        frame.WaypointText:Hide()
    end

    frame:Show()
end

-- Per-frame screen reposition (retail SuperTrackedFrame repositions EVERY frame).
-- The full UpdateMarker tick (0.15s) owns target selection / alpha / text; this
-- only re-projects the CURRENT target so the pin stays glued to the destination
-- while the camera moves between ticks -- sampling the projection at ~6.7Hz made
-- the diamond visibly swim behind the world ("position is not static").
local function RepositionMarker()
    local frame = state.frame
    if not frame or not frame:IsShown() then
        return
    end
    local target = state.target
    if not target then
        return
    end
    local settings = addon.settings and addon.settings.navigation
    if not settings or not settings.enabled then
        return
    end
    -- Arrived: UpdateMarker parks the marker above the character; leave it.
    if state.arrivalInRange then
        return
    end

    local ellipseMajorAxis, ellipseMinorAxis = GetBlizzlikeEllipseRadii(settings)
    local projectedX, projectedY
    local clamped = false

    local getFrameState = state.nativeNavigationGetFrameState
    if type(getFrameState) ~= "function" then
        if type(_G.GetNavigationFrameState) == "function" then
            getFrameState = _G.GetNavigationFrameState
        elseif type(_G.C_Navigation_GetFrameState) == "function" then
            getFrameState = _G.C_Navigation_GetFrameState
        end
    end

    if type(getFrameState) == "function" then
        local ok, nx, ny, stateValue, clampedValue = pcall(getFrameState)
        if ok and type(nx) == "number" and type(ny) == "number" then
            local navState = tonumber(stateValue)
            if navState ~= NAV_STATE_INVALID then
                -- Ping-mirror: absolute screen coords -> UIParent centre offset.
                local uiScale = (UIParent and UIParent:GetEffectiveScale()) or 1
                if uiScale > 0 then
                    nx = nx / uiScale
                    ny = ny / uiScale
                end
                local uiCenterX, uiCenterY
                if UIParent and type(UIParent.GetCenter) == "function" then
                    uiCenterX, uiCenterY = UIParent:GetCenter()
                end
                if not uiCenterX or not uiCenterY then
                    uiCenterX = ((UIParent and UIParent:GetWidth()) or 0) * 0.5
                    uiCenterY = ((UIParent and UIParent:GetHeight()) or 0) * 0.5
                end
                nx = nx - uiCenterX
                ny = ny - uiCenterY

                projectedX, projectedY = nx, ny
                local outsideEllipse = false
                if ellipseMajorAxis > 0 and ellipseMinorAxis > 0 then
                    outsideEllipse = ((nx * nx) / (ellipseMajorAxis * ellipseMajorAxis))
                        + ((ny * ny) / (ellipseMinorAxis * ellipseMinorAxis)) > 1
                end
                clamped = (clampedValue == true) or (navState == NAV_STATE_OCCLUDED) or outsideEllipse
                if clamped then
                    projectedX, projectedY = ClampPointToEllipse(nx, ny, ellipseMajorAxis, ellipseMinorAxis)
                end
            end
        end
    end

    if not projectedX then
        -- Bearing edge-pin fallback (also covers native INVALID = behind camera).
        local px, py, mapId = GetPlayerMapPositionSafe()
        if not px or not py or not mapId then
            return
        end
        local vx = target.visualX or target.x
        local vy = target.visualY or target.y
        if not vx or not vy then
            return
        end
        local dist, dx, dy = ComputeDistanceYards(mapId, px, py, vx, vy)
        if type(dx) ~= "number" or type(dy) ~= "number" then
            return
        end
        local facing = (type(GetPlayerFacing) == "function") and (GetPlayerFacing() or 0) or 0
        local _, relative = ComputeRelativeHeading(facing, px, py, vx, vy, dx, dy)
        if type(relative) ~= "number" then
            return
        end
        local pushRadius = ellipseMajorAxis + ellipseMinorAxis
        projectedX, projectedY = ClampPointToEllipse(
            math_sin(relative) * pushRadius,
            math_cos(relative) * pushRadius,
            ellipseMajorAxis,
            ellipseMinorAxis
        )
        clamped = true
    end

    frame:ClearAllPoints()
    frame:SetPoint("CENTER", UIParent, "CENTER", projectedX, projectedY)

    -- Keep the directional arrow riding the ring position between full ticks.
    if clamped and frame.Arrow and frame.Arrow:IsShown() and frame.Icon then
        local length = math_sqrt((projectedX * projectedX) + (projectedY * projectedY))
        if length > 0 then
            local toArrowX = projectedX / length
            local toArrowY = projectedY / length
            if frame.Arrow.SetRotation then
                frame.Arrow:SetRotation(-Atan2(toArrowX, toArrowY))
            end
            local navFrameRadius = math_max(frame.Icon:GetWidth() or 0, frame.Icon:GetHeight() or 0)
            frame.Arrow:ClearAllPoints()
            frame.Arrow:SetPoint("CENTER", frame, "CENTER", toArrowX * navFrameRadius, toArrowY * navFrameRadius)
        end
    end
end

function Navigation:SetManualWaypoint(x, y, mapId, label)
    x = NormalizeCoord(x)
    y = NormalizeCoord(y)
    if not x or not y then
        return false, "Coordinates must be between 0 and 1, or 0 and 100."
    end

    if not mapId then
        SafeSetMapToCurrentZone()
        mapId = (type(GetCurrentMapAreaID) == "function") and GetCurrentMapAreaID() or nil
    end

    if not mapId or mapId <= 0 then
        return false, "Unable to determine current map."
    end

    local manual = addon.settings.navigation.manual
    manual.active = true
    manual.mapId = mapId
    manual.x = x
    manual.y = y
    manual.label = (label and label ~= "") and tostring(label) or "Waypoint"

    -- Keep the extension waypoint cache in sync so compatibility shims stay coherent.
    if ShimSetUserWaypoint(mapId, x, y) and ShimHasUserWaypoint() then
        local syncedX, syncedY = ShimGetUserWaypointPositionForMap(mapId)
        if syncedX and syncedY then
            manual.x = syncedX
            manual.y = syncedY
        end
    end
    ShimSetSuperTrackedUserWaypoint(false)

    addon:SaveSettings()
    state.dirty = true

    return true
end

function Navigation:HasManualWaypoint()
    local manual = addon.settings.navigation.manual
    return manual and manual.active == true
end

function Navigation:ClearManualWaypoint()
    local manual = addon.settings.navigation.manual
    if not manual then
        return
    end

    manual.active = false
    ShimClearUserWaypoint()
    ShimSetSuperTrackedUserWaypoint(false)
    addon:SaveSettings()
    state.dirty = true
end

function Navigation:SetEditPreviewWaypoint()
    local playerX, playerY, mapId = GetPlayerMapPositionSafe()
    if not playerX or not playerY or not mapId or mapId <= 0 then
        return false, "Unable to determine your current map position."
    end

    local xOffset = playerX > 0.84 and -0.08 or 0.08
    local yOffset = playerY > 0.85 and -0.04 or 0.04
    local previewX = math.max(0.02, math.min(0.98, playerX + xOffset))
    local previewY = math.max(0.02, math.min(0.98, playerY + yOffset))

    return self:SetManualWaypoint(previewX, previewY, mapId, "Edit Preview")
end

local function EnsureQuestIsWatched(questLogIndex)
    if type(questLogIndex) ~= "number" or questLogIndex <= 0 then
        return false
    end

    if type(IsQuestWatched) == "function" and IsQuestWatched(questLogIndex) then
        return true
    end

    if type(AddQuestWatch) ~= "function" then
        return false
    end

    local beforeCount = (type(GetNumQuestWatches) == "function") and (GetNumQuestWatches() or 0) or nil
    local ok = pcall(AddQuestWatch, questLogIndex)
    if not ok then
        return false
    end

    if type(IsQuestWatched) == "function" then
        return IsQuestWatched(questLogIndex) and true or false
    end

    local afterCount = (type(GetNumQuestWatches) == "function") and (GetNumQuestWatches() or 0) or nil
    if beforeCount and afterCount then
        return afterCount >= beforeCount
    end

    return true
end

local function EnsureQuestSelectionFocused(questLogIndex, writeQuestLogSelection)
    if type(questLogIndex) ~= "number" or questLogIndex <= 0 then
        return false
    end

    local selected = false

    if writeQuestLogSelection and type(QuestLog_SetSelection) == "function" then
        state.selectionSyncInProgress = true
        pcall(QuestLog_SetSelection, questLogIndex)
        state.selectionSyncInProgress = false
        selected = true
    end

    if type(WorldMapQuestShowObjectives) == "function" then
        pcall(WorldMapQuestShowObjectives, questLogIndex)
    end

    return selected
end

local function GetWorldMapObjectiveQuestLogIndex()
    local selectedQuest = nil

    if WorldMapQuestScrollChildFrame and WorldMapQuestScrollChildFrame.selected then
        selectedQuest = WorldMapQuestScrollChildFrame.selected
    elseif WORLDMAP_SETTINGS then
        selectedQuest = WORLDMAP_SETTINGS.selectedQuest
    end

    if selectedQuest then
        local questLogIndex = tonumber(selectedQuest.questLogIndex or selectedQuest.questIndex)
        if questLogIndex and questLogIndex > 0 then
            return questLogIndex
        end

        local questId = tonumber(selectedQuest.questId)
        if questId and questId > 0 then
            questLogIndex = FindQuestLogIndexByQuestId(questId)
            if questLogIndex and questLogIndex > 0 then
                return questLogIndex
            end
        end
    end

    if state.followedQuestLogIndex and state.followedQuestLogIndex > 0 then
        return state.followedQuestLogIndex
    end

    return nil
end

Navigation._RefreshQuestTrackingVisuals = function()
    MaybeReloadMapForNavigation(false)

    -- The stock client asks for new objective positions only while the map is open.
    if type(QuestPOIUpdateIcons) == "function" then
        pcall(QuestPOIUpdateIcons)
    end
    if type(QuestLog_Update) == "function" then
        pcall(QuestLog_Update)
    end
    if type(QuestWatch_Update) == "function" then
        pcall(QuestWatch_Update)
    end
    if type(WatchFrame_Update) == "function" then
        pcall(WatchFrame_Update)
    end

    if WorldMapFrame and type(WorldMapFrame.IsShown) == "function" and WorldMapFrame:IsShown() then
        -- One idempotent entry point instead of a second full map-refresh orchestrator.
        -- Interface.lua owns the map window and already runs the exhaustive refresh on
        -- map events; re-driving WorldMapFrame_Update/UpdateQuests/QuestMapUpdateAllQuests
        -- here doubled every quest re-draw on super-track changes. Stock DisplayQuests
        -- updates quest data, picks the view only when quest state requires it, and is
        -- hooked by Core's world-map refresh dispatch, so the DC pin/label renderers
        -- (QuestMapPins, ZoneLabels, QuestFrames) all refresh off this single call.
        if type(WorldMapFrame_DisplayQuests) == "function" then
            pcall(WorldMapFrame_DisplayQuests)
        end
    end
end

Navigation._RequestQuestTrackingVisualRefresh = function()
    local now = GetTime() or 0
    if (now - (state.lastQuestVisualRefreshAt or 0)) < 0.03 then
        return
    end

    state.lastQuestVisualRefreshAt = now
    Navigation._RefreshQuestTrackingVisuals()
end

Navigation._RequestQuestTrackingVisualRefreshSettled = function(delay)
    if state.questVisualRefreshScheduled then
        return
    end

    local waitTime = tonumber(delay) or 0.05
    if waitTime < 0.01 then
        waitTime = 0.01
    end

    if addon and addon.DelayedCall then
        state.questVisualRefreshScheduled = true
        addon:DelayedCall(waitTime, function()
            state.questVisualRefreshScheduled = false
            Navigation._RequestQuestTrackingVisualRefresh()
        end)
        return
    end

    Navigation._RequestQuestTrackingVisualRefresh()
end

Navigation._RequestQuestTrackingVisualRefreshSequence = function(delay, includeSettled)
    Navigation._RequestQuestTrackingVisualRefresh()
    if includeSettled then
        Navigation._RequestQuestTrackingVisualRefreshSettled(delay)
    end
end

function Navigation:SetFollowQuestByLogIndex(questLogIndex, silent)
    questLogIndex = tonumber(questLogIndex)
    if not questLogIndex or questLogIndex <= 0 then
        return false, "Invalid quest index."
    end

    local title, isHeader = GetQuestTitleFromLogIndex(questLogIndex)
    if isHeader then
        return false, "Cannot follow a quest category header."
    end

    local playerX, playerY, mapId = GetPlayerMapPositionSafe()
    local isCompleted = IsQuestLogIndexCompleted(questLogIndex)
    local poiOptions = isCompleted and { bypassCache = true, clearQuestCache = true } or nil
    local qx, qy, questId = GetQuestPoiCoordsFromLogIndex(questLogIndex, playerX, playerY, mapId, poiOptions)
    local hasPoiOnCurrentMap = (qx and qy) and true or false
    local needsForcedMapSync = not hasPoiOnCurrentMap

    state.followedQuestLogIndex = questLogIndex
    state.followedQuestId = questId
    state.followedQuestTitle = title or ("Quest " .. tostring(questId or questLogIndex))
    -- Explicit follow: TryAutoSuperTrackQuestTarget re-stamps "auto" after
    -- calling this, so gold "followed" styling can mean "the player chose this".
    state.followSource = "user"

    EnsureQuestSelectionFocused(questLogIndex, false)

    local watchSynced = EnsureQuestIsWatched(questLogIndex)
    if watchSynced then
        needsForcedMapSync = true
    end

    local minimapTrackingSynced = false
    if addon.EnsureQuestMinimapTrackingEnabled then
        minimapTrackingSynced = addon:EnsureQuestMinimapTrackingEnabled()
    end
    if minimapTrackingSynced then
        needsForcedMapSync = true
    end

    if addon.settings.navigation.clearManualOnQuestSelect then
        local manual = addon.settings.navigation.manual
        if manual and manual.active then
            manual.active = false
            addon:SaveSettings()
        end
    end

    local performedForcedMapSync = false
    if needsForcedMapSync then
        MaybeSyncCurrentZoneMap(true)
        performedForcedMapSync = true
        playerX, playerY, mapId = GetPlayerMapPositionSafe()
        qx, qy, questId = GetQuestPoiCoordsFromLogIndex(questLogIndex, playerX, playerY, mapId, poiOptions)
        hasPoiOnCurrentMap = (qx and qy) and true or false

        if questId and questId > 0 then
            state.followedQuestId = questId
        end
    end

    local followedQuestId = tonumber(state.followedQuestId) or nil
    if followedQuestId and followedQuestId > 0 then
        ShimSetSuperTrackedQuestID(followedQuestId)
        ShimSetSuperTrackedUserWaypoint(false)
        ShimSetSuperTrackedQuestName(state.followedQuestTitle)
        if hasPoiOnCurrentMap and mapId and qx and qy then
            ShimSetSuperTrackedQuestWaypointForMap(mapId, qx, qy)
        end
    end

    Navigation._RequestQuestTrackingVisualRefreshSequence(0.05, performedForcedMapSync or not hasPoiOnCurrentMap)

    state.dirty = true
    if not silent then
        if hasPoiOnCurrentMap then
            if addon.Notify then
                addon:Notify("Following quest '" .. state.followedQuestTitle .. "'.", "info", { title = "Navigation" })
            else
                addon:Print("Navigation: following quest '" .. state.followedQuestTitle .. "'.", true)
            end
        else
            if addon.Notify then
                addon:Notify("Following quest '" .. state.followedQuestTitle .. "' with no POI on the current map yet.", "warning", { title = "Navigation" })
            else
                addon:Print("Navigation: following quest '" .. state.followedQuestTitle .. "' (no POI on current map yet).", true)
            end
        end
    end

    return true
end

function Navigation:ClearFollowQuest(silent)
    ShimSetSuperTrackedQuestID(0)
    ShimSetSuperTrackedQuestName(nil)

    state.followedQuestLogIndex = nil
    state.followedQuestId = nil
    state.followedQuestTitle = nil
    state.followSource = nil
    state.dirty = true

    if not silent then
        if addon.Notify then
            addon:Notify("Followed quest cleared.", "info", { title = "Navigation", chatFallback = false })
        else
            addon:Print("Navigation: followed quest cleared.", true)
        end
    end
end

function Navigation:GetSuperTrackedQuestID()
    local questId = ShimGetSuperTrackedQuestID()
    if questId and questId > 0 then
        return questId
    end

    questId = tonumber(state.followedQuestId)
    if questId and questId > 0 then
        return questId
    end

    return nil
end

-- True when the current follow came from autoSuperTrackWhenIdle rather than an
-- explicit player action. Styling consumers use this to keep the gold
-- "followed" treatment for player choices only; with no questId given it
-- answers for whatever quest is currently followed.
function Navigation:IsIdleAutoFollow(questId)
    if state.followSource ~= "auto" then
        return false
    end

    local followedQuestId = tonumber(state.followedQuestId)
    if not followedQuestId or followedQuestId <= 0 then
        return false
    end

    questId = tonumber(questId)
    if not questId or questId <= 0 then
        return true
    end

    return followedQuestId == questId
end

-- Returns true when the currently super-tracked objective is within arrival
-- distance and belongs to the given quest. Used by the quest tracker to pulse
-- the tracked row's in-range indicator in step with the HUD marker.
function Navigation:IsQuestInArrivalRange(questId)
    if not state.arrivalInRange then
        return false
    end

    questId = tonumber(questId)
    if not questId then
        return false
    end

    return tonumber(state.arrivalQuestId) == questId
end

function Navigation:SetFollowGroupMember(unitTokenOrGuid, silent)
    EnsureRetailNavigationApiShims()

    local contentId = type(unitTokenOrGuid) == "string" and unitTokenOrGuid:gsub("^%s+", ""):gsub("%s+$", "") or nil
    if not contentId or contentId == "" then
        return false, "Expected a party token, raid token, or unit GUID."
    end

    local unitToken = FindLiveGroupUnitTokenByContentId(contentId)
    if not unitToken then
        return false, "Group member not found."
    end

    local unitTarget = ResolveLiveGroupUnitTarget(unitToken)
    if not unitTarget then
        return false, "Group member position is unavailable on the current map."
    end

    local superTrackApi = rawget(_G, "C_SuperTrack")
    if type(superTrackApi) ~= "table" or type(superTrackApi.SetSuperTrackedContent) ~= "function" then
        return false, "Supertrack API is unavailable."
    end

    local trackedContentId = (type(unitTarget.guid) == "string" and unitTarget.guid ~= "") and unitTarget.guid or unitToken
    local ok, result = pcall(superTrackApi.SetSuperTrackedContent, "groupMember", trackedContentId)
    if not ok or result == false then
        return false, "Failed to set the tracked group member."
    end

    state.lastNativeNavigationSyncKey = nil

    if not silent and addon.Notify then
        addon:Notify("Following " .. tostring(unitTarget.title or unitToken), "success", { title = "Navigation" })
    end

    return true, unitToken, unitTarget.title or GetGroupUnitDisplayName(unitToken)
end

function Navigation:ClearFollowGroupMember()
    EnsureRetailNavigationApiShims()

    if not IsGroupNavigationTrackableType(state.retailSuperTrackedTrackableType) then
        return true
    end

    local superTrackApi = rawget(_G, "C_SuperTrack")
    if type(superTrackApi) ~= "table" or type(superTrackApi.ClearSuperTrackedContent) ~= "function" then
        return false, "Supertrack API is unavailable."
    end

    local ok, result = pcall(superTrackApi.ClearSuperTrackedContent)
    if not ok or result == false then
        return false, "Failed to clear the tracked group member."
    end

    state.lastNativeNavigationSyncKey = nil
    return true
end

function Navigation:GetLiveGroupTargets(maxCount)
    EnsureRetailNavigationApiShims()

    local targets = {}
    local playerX, playerY, playerMapId = GetPlayerMapPositionSafe()
    playerMapId = tonumber(playerMapId)
    if not playerX or not playerY or not playerMapId then
        return targets
    end

    local navigationApi = rawget(_G, "C_Navigation")
    IterateLiveGroupUnitTokens(function(unitToken)
        local unitTarget = ResolveLiveGroupUnitTarget(unitToken, playerMapId)
        if not unitTarget then
            return nil
        end

        local screenX, screenY, navState, clamped, usedWorldProjection, distanceYards = nil, nil, nil, nil, nil, nil
        if type(navigationApi) == "table" and type(navigationApi.GetProjectionForMapPoint) == "function" then
            screenX,
                screenY,
                navState,
                clamped,
                usedWorldProjection,
                distanceYards = navigationApi.GetProjectionForMapPoint(
                    unitTarget.mapId,
                    unitTarget.x,
                    unitTarget.y
                )
        end

        if distanceYards == nil then
            distanceYards = ComputeDistanceYards(
                unitTarget.mapId,
                playerX,
                playerY,
                unitTarget.x,
                unitTarget.y
            )
        end

        table.insert(targets, {
            unitToken = unitTarget.unitToken,
            guid = unitTarget.guid,
            title = unitTarget.title,
            mapId = unitTarget.mapId,
            x = unitTarget.x,
            y = unitTarget.y,
            screenX = tonumber(screenX),
            screenY = tonumber(screenY),
            navState = tonumber(navState) or NAV_STATE_INVALID,
            clamped = clamped == true,
            usedWorldProjection = usedWorldProjection == true,
            distanceYards = tonumber(distanceYards),
        })

        return nil
    end)

    table.sort(targets, function(left, right)
        local leftDistance = tonumber(left and left.distanceYards) or math.huge
        local rightDistance = tonumber(right and right.distanceYards) or math.huge
        if leftDistance ~= rightDistance then
            return leftDistance < rightDistance
        end

        return tostring(left and left.unitToken or "") < tostring(right and right.unitToken or "")
    end)

    maxCount = tonumber(maxCount)
    if maxCount and maxCount > 0 and #targets > maxCount then
        for index = #targets, maxCount + 1, -1 do
            table.remove(targets, index)
        end
    end

    return targets
end

Navigation._TrySetFollowFromQuestLogSelection = function(bypassSetting)
    if not bypassSetting and not addon.settings.navigation.followQuestFromTracker then
        return false
    end
    if type(GetQuestLogSelection) ~= "function" then
        return false
    end

    local questLogIndex = GetQuestLogSelection()
    if questLogIndex and questLogIndex > 0 then
        Navigation:SetFollowQuestByLogIndex(questLogIndex, true)
        return true
    end

    return false
end

Navigation._TrySetFollowFromWorldMapObjectiveSelection = function(bypassSetting)
    if not bypassSetting and not addon.settings.navigation.followQuestFromTracker then
        return false
    end

    local questLogIndex = GetWorldMapObjectiveQuestLogIndex()
    if questLogIndex and questLogIndex > 0 then
        Navigation:SetFollowQuestByLogIndex(questLogIndex, true)
        return true
    end

    return false
end

Navigation._ScheduleFollowFromQuestLogSelection = function()
    Navigation._TrySetFollowFromQuestLogSelection()

    if addon and addon.DelayedCall then
        addon:DelayedCall(0, Navigation._TrySetFollowFromQuestLogSelection)
        addon:DelayedCall(0.05, Navigation._TrySetFollowFromQuestLogSelection)
        addon:DelayedCall(0.15, Navigation._TrySetFollowFromQuestLogSelection)
    end
end

Navigation._PrimeQuestPoiButtonCacheFromVisibleButtons = function(force)
    if not _G then
        return
    end

    local now = GetTime() or 0
    if not force then
        local hasCache = state.questPoiButtons and next(state.questPoiButtons) ~= nil
        local minInterval = hasCache and 1.0 or 0.15
        if (now - (state.lastPoiButtonGlobalScanAt or 0)) < minInterval then
            return
        end
    end

    state.lastPoiButtonGlobalScanAt = now

    if not state.questPoiButtons then
        state.questPoiButtons = {}
    end

    for globalName, frame in pairs(_G) do
        if type(globalName) == "string"
            and string.sub(globalName, 1, 3) == "poi"
            and type(frame) == "table"
            and (type(frame.GetName) == "function" or type(frame.GetParent) == "function") then
            local questId = tonumber(frame.questId or frame.questID)
            if (not questId or questId <= 0) and frame.GetParent then
                local parent = frame:GetParent()
                if parent then
                    questId = tonumber(parent.questId or parent.questID)
                end
            end

            if questId and questId > 0 then
                local questLogIndex = FindQuestLogIndexByQuestId(questId)
                state.questPoiButtons[globalName] = {
                    questId = questId,
                    questLogIndex = questLogIndex,
                }
                frame.questId = questId
                frame.questID = questId
                frame.questLogIndex = questLogIndex
                frame.questIndex = questLogIndex
            end
        end
    end
end

Navigation._ResolveWatchIndexFromClickFrame = function(frame)
    if not frame then
        return nil
    end

    local watchIndex = frame.watchIndex or frame.questWatchIndex or frame.watchId or frame.watchID
    watchIndex = tonumber(watchIndex)
    if watchIndex and watchIndex > 0 then
        return watchIndex
    end

    local id = frame.id or (frame.GetID and frame:GetID()) or nil
    id = tonumber(id)
    if id and id > 0 and type(GetQuestIndexForWatch) == "function" then
        local watchQuestLogIndex = tonumber(GetQuestIndexForWatch(id))
        if watchQuestLogIndex and watchQuestLogIndex > 0 then
            return id
        end
    end

    if frame.GetParent then
        local parent = frame:GetParent()
        if parent and parent ~= frame then
            return Navigation._ResolveWatchIndexFromClickFrame(parent)
        end
    end

    return nil
end

Navigation._TagFrameTreeWithQuestData = function(root, questLogIndex, questId, watchIndex, depth)
    if not root or depth > 4 then
        return
    end

    if questLogIndex and questLogIndex > 0 then
        root.questLogIndex = questLogIndex
        root.questIndex = questLogIndex
    end
    if questId and questId > 0 then
        root.questId = questId
        root.questID = questId
    end
    if watchIndex and watchIndex > 0 then
        root.watchIndex = watchIndex
        root.questWatchIndex = watchIndex
    end

    if type(root.GetChildren) ~= "function" then
        return
    end

    local children = { root:GetChildren() }
    for i = 1, #children do
        Navigation._TagFrameTreeWithQuestData(children[i], questLogIndex, questId, watchIndex, depth + 1)
    end
end

Navigation._AnnotateWatchFrameQuestIndices = function()
    if not WatchFrame then
        return
    end
    -- 3.3.5 WatchFrame: WatchFrameItem<N> are the quest ITEM buttons and N
    -- counts only the quests that have an item, so N is not a watch index;
    -- stock stores the quest log index as the button's ID. The quest rows are
    -- the link buttons over each title (.type "QUEST", .index = watch index).
    for itemIndex = 1, tonumber(WATCHFRAME_NUM_ITEMS) or 0 do
        local button = _G and _G["WatchFrameItem" .. itemIndex] or nil
        local questLogIndex = button and button.GetID and tonumber(button:GetID()) or nil
        if questLogIndex and questLogIndex > 0 then
            Navigation._TagFrameTreeWithQuestData(button, questLogIndex, GetQuestIdFromLogIndex(questLogIndex), nil, 0)
        end
    end

    if type(WATCHFRAME_LINKBUTTONS) == "table" then
        for _, button in ipairs(WATCHFRAME_LINKBUTTONS) do
            local watchIndex = button.type == "QUEST" and tonumber(button.index) or nil
            local questLogIndex = watchIndex and ResolveQuestLogIndexFromWatchIndex(watchIndex) or nil
            if questLogIndex and questLogIndex > 0 then
                Navigation._TagFrameTreeWithQuestData(button, questLogIndex, GetQuestIdFromLogIndex(questLogIndex),
                    watchIndex, 0)
            end
        end
    end
end

Navigation._ResolveQuestLogIndexFromClickFrame = function(frame)
    if not frame then
        return nil
    end

    local questLogIndex

    local frameName = frame.GetName and frame:GetName() or nil
    if frameName and state.questPoiButtons and state.questPoiButtons[frameName] then
        local poiEntry = state.questPoiButtons[frameName]
        questLogIndex = tonumber(poiEntry.questLogIndex)
        if (not questLogIndex or questLogIndex <= 0) and tonumber(poiEntry.questId) then
            questLogIndex = FindQuestLogIndexByQuestId(tonumber(poiEntry.questId))
        end
        if questLogIndex and questLogIndex > 0 then
            frame.questLogIndex = questLogIndex
            frame.questIndex = questLogIndex
        end
    end

    if frame.questLogIndex and frame.questLogIndex > 0 then
        questLogIndex = frame.questLogIndex
    elseif frame.questIndex and frame.questIndex > 0 then
        questLogIndex = frame.questIndex
    else
        local watchIndex = Navigation._ResolveWatchIndexFromClickFrame(frame)
        if watchIndex and watchIndex > 0 then
            questLogIndex = ResolveQuestLogIndexFromWatchIndex(watchIndex)
        end

        local id = frame.id or (frame.GetID and frame:GetID()) or nil
        if (not questLogIndex or questLogIndex <= 0) and id and id > 0 then
            if type(GetQuestIndexForWatch) == "function" then
                local watchQuestLogIndex = GetQuestIndexForWatch(id)
                if watchQuestLogIndex and watchQuestLogIndex > 0 then
                    questLogIndex = watchQuestLogIndex
                end
            end

            if not questLogIndex and type(GetQuestLogTitle) == "function" then
                local _, _, _, _, isHeader = GetQuestLogTitle(id)
                if not isHeader then
                    questLogIndex = id
                end
            end
        end
    end

    local frameQuestId = frame.questId or frame.questID
    if (not questLogIndex or questLogIndex <= 0) and frameQuestId and frameQuestId > 0 then
        questLogIndex = FindQuestLogIndexByQuestId(frameQuestId)
    end

    if (not questLogIndex or questLogIndex <= 0) and frame.GetParent then
        local parent = frame:GetParent()
        if parent and parent ~= frame then
            questLogIndex = Navigation._ResolveQuestLogIndexFromClickFrame(parent)
        end
    end

    return questLogIndex
end

Navigation._WithQuestLogSelection = function(questLogIndex, callback)
    if type(callback) ~= "function" then
        return nil
    end

    if type(QuestLog_SetSelection) ~= "function" then
        local ok, result = pcall(callback)
        if ok then
            return result
        end
        return nil
    end

    local previousSelection = (type(GetQuestLogSelection) == "function") and GetQuestLogSelection() or nil

    state.selectionSyncInProgress = true
    pcall(QuestLog_SetSelection, questLogIndex)
    state.selectionSyncInProgress = false

    local ok, result = pcall(callback)

    if previousSelection and previousSelection > 0 then
        state.selectionSyncInProgress = true
        pcall(QuestLog_SetSelection, previousSelection)
        state.selectionSyncInProgress = false
    end

    if ok then
        return result
    end

    return nil
end

Navigation._CanShareQuestByLogIndex = function(questLogIndex)
    if type(IsInGroup) ~= "function" or not IsInGroup() then
        return false
    end
    if type(QuestLogPushQuest) ~= "function" then
        return false
    end
    if type(GetQuestLogPushable) ~= "function" then
        return true
    end

    local pushable = Navigation._WithQuestLogSelection(questLogIndex, function()
        local okWithArg, valueWithArg = pcall(GetQuestLogPushable, questLogIndex)
        if okWithArg and valueWithArg ~= nil then
            return valueWithArg
        end

        local okNoArg, valueNoArg = pcall(GetQuestLogPushable)
        if okNoArg then
            return valueNoArg
        end

        return nil
    end)

    if type(pushable) == "boolean" then
        return pushable
    end

    return tonumber(pushable) == 1
end

Navigation._ShareQuestByLogIndex = function(questLogIndex)
    if not Navigation._CanShareQuestByLogIndex(questLogIndex) then
        return false
    end

    local shared = Navigation._WithQuestLogSelection(questLogIndex, function()
        local ok = pcall(QuestLogPushQuest)
        return ok == true
    end)

    return shared == true
end

Navigation._CanAbandonQuestByLogIndex = function(questLogIndex)
    if type(SetAbandonQuest) ~= "function" or type(AbandonQuest) ~= "function" then
        return false
    end

    if type(GetQuestLogTitle) ~= "function" then
        return true
    end

    local _, _, _, _, isHeader = GetQuestLogTitle(questLogIndex)
    return not isHeader
end

Navigation._AbandonQuestByLogIndex = function(questLogIndex)
    if not Navigation._CanAbandonQuestByLogIndex(questLogIndex) then
        return false
    end

    local abandoned = Navigation._WithQuestLogSelection(questLogIndex, function()
        local okSet = pcall(SetAbandonQuest)
        if not okSet then
            return false
        end

        local okAbandon = pcall(AbandonQuest)
        return okAbandon == true
    end)

    return abandoned == true
end

Navigation._EnsureQuestContextMenuFrame = function()
    if state.questContextMenuFrame then
        return state.questContextMenuFrame
    end

    state.questContextMenuFrame = CreateFrame("Frame", "DCQoS_NavigationQuestContextMenu", UIParent, "UIDropDownMenuTemplate")
    return state.questContextMenuFrame
end

Navigation._ShowQuestContextMenu = function(questLogIndex, frame)
    if type(EasyMenu) ~= "function" then
        return false
    end

    local title, isHeader = GetQuestTitleFromLogIndex(questLogIndex)
    if isHeader then
        return false
    end

    local questId = GetQuestIdFromLogIndex(questLogIndex)
    local trackedQuestId = ShimGetSuperTrackedQuestID() or state.followedQuestId
    local isSuperTrackedQuest = trackedQuestId and questId and trackedQuestId == questId
    local canStopTracking = type(RemoveQuestWatch) == "function"
    local canShare = Navigation._CanShareQuestByLogIndex(questLogIndex)
    local canAbandon = Navigation._CanAbandonQuestByLogIndex(questLogIndex)

    local menu = {
        { text = title or ("Quest " .. tostring(questId or questLogIndex)), isTitle = true, notCheckable = true },
        {
            text = isSuperTrackedQuest and "Stop Super Tracking" or "Super Track Quest",
            notCheckable = true,
            func = function()
                if isSuperTrackedQuest then
                    Navigation:ClearFollowQuest(true)
                else
                    Navigation:SetFollowQuestByLogIndex(questLogIndex, true)
                end
                Navigation._RequestQuestTrackingVisualRefresh()
                state.dirty = true
            end,
        },
        {
            text = "View In Quest Log",
            notCheckable = true,
            func = function()
                EnsureQuestSelectionFocused(questLogIndex, true)
                state.dirty = true
            end,
        },
        {
            text = "Show Quest On Map",
            notCheckable = true,
            func = function()
                EnsureQuestSelectionFocused(questLogIndex, false)
                if type(WorldMapQuestShowObjectives) == "function" then
                    pcall(WorldMapQuestShowObjectives, questLogIndex)
                end
                MaybeSyncCurrentZoneMap(true)
                state.dirty = true
            end,
        },
        {
            text = "Stop Tracking",
            notCheckable = true,
            disabled = not canStopTracking,
            func = function()
                if canStopTracking then
                    pcall(RemoveQuestWatch, questLogIndex)
                    -- Keep follow/supertrack state independent from watch-list toggles.
                    Navigation._RequestQuestTrackingVisualRefresh()
                    state.dirty = true
                end
            end,
        },
        {
            text = "Share Quest",
            notCheckable = true,
            disabled = not canShare,
            func = function()
                Navigation._ShareQuestByLogIndex(questLogIndex)
            end,
        },
        {
            text = "Abandon Quest",
            notCheckable = true,
            disabled = not canAbandon,
            func = function()
                if Navigation._AbandonQuestByLogIndex(questLogIndex) then
                    if questId and state.followedQuestId == questId then
                        Navigation:ClearFollowQuest(true)
                    end
                    Navigation._RequestQuestTrackingVisualRefresh()
                    state.dirty = true
                end
            end,
        },
    }

    local menuFrame = Navigation._EnsureQuestContextMenuFrame()
    EasyMenu(menu, menuFrame, frame or "cursor", 0, 0, "MENU")

    return true
end

Navigation._TryShowQuestContextMenu = function(frame, button)
    if button ~= "RightButton" then
        return false
    end

    local questLogIndex = Navigation._ResolveQuestLogIndexFromClickFrame(frame)
    if not questLogIndex or questLogIndex <= 0 then
        return false
    end

    local now = GetTime() or 0
    if state.lastContextMenuQuestLogIndex == questLogIndex and (now - (state.lastContextMenuAt or 0)) < 0.1 then
        return true
    end

    if not Navigation._ShowQuestContextMenu(questLogIndex, frame) then
        return false
    end

    state.lastContextMenuQuestLogIndex = questLogIndex
    state.lastContextMenuAt = now
    return true
end

Navigation._ShouldSuppressDuplicateFollowClick = function(questLogIndex)
    local now = GetTime() or 0

    if state.lastFollowClickQuestLogIndex == questLogIndex and (now - (state.lastFollowClickAt or 0)) < 0.1 then
        return true
    end

    state.lastFollowClickQuestLogIndex = questLogIndex
    state.lastFollowClickAt = now
    return false
end

Navigation._TrySetFollowFromTrackerClickFrame = function(frame, silent, bypassSetting)
    if not bypassSetting and not addon.settings.navigation.followQuestFromTracker then
        return false
    end

    -- The tags go stale on every tracker layout (the item and link buttons are
    -- pooled and reassigned), so refresh them before reading one.
    if WatchFrame then
        Navigation._AnnotateWatchFrameQuestIndices()
    end
    local questLogIndex = Navigation._ResolveQuestLogIndexFromClickFrame(frame)
    if (not questLogIndex or questLogIndex <= 0) then
        Navigation._PrimeQuestPoiButtonCacheFromVisibleButtons()
        questLogIndex = Navigation._ResolveQuestLogIndexFromClickFrame(frame)
    end
    if questLogIndex and questLogIndex > 0 then
        if Navigation._ShouldSuppressDuplicateFollowClick(questLogIndex) then
            return true
        end
        Navigation:SetFollowQuestByLogIndex(questLogIndex, silent)
        return true
    end

    if Navigation._TrySetFollowFromWorldMapObjectiveSelection(bypassSetting) then
        return true
    end

    return false
end

Navigation._EnsureWatchFrameHooks = function()
    if not addon.settings.navigation.followQuestFromTracker then
        return
    end
    if not WatchFrame or type(WatchFrame.GetChildren) ~= "function" then
        return
    end

    local function TryHookFrame(frame)
        if not frame or frame._dcqosNavClickHooked or type(frame.HookScript) ~= "function" then
            return
        end
        -- Quest item buttons use the item; they neither follow nor open the menu
        local frameName = type(frame.GetName) == "function" and frame:GetName() or nil
        if frameName and frameName:find("^WatchFrameItem%d") then
            return
        end

        local hooked = false

        local okClick = pcall(frame.HookScript, frame, "OnClick", function(self, button)
            if Navigation._TryShowQuestContextMenu(self, button) then
                return
            end
            if not Navigation._TrySetFollowFromTrackerClickFrame(self, false) then
                Navigation._ScheduleFollowFromQuestLogSelection()
            end
        end)
        if okClick then
            hooked = true
        end

        local okMouse = pcall(frame.HookScript, frame, "OnMouseUp", function(self, button)
            if Navigation._TryShowQuestContextMenu(self, button) then
                return
            end
            if not Navigation._TrySetFollowFromTrackerClickFrame(self, false) then
                Navigation._ScheduleFollowFromQuestLogSelection()
            end
        end)
        if okMouse then
            hooked = true
        end

        if hooked then
            frame._dcqosNavClickHooked = true
        end
    end

    local function HookFrameTree(root, depth)
        if not root or depth > 3 then
            return
        end

        TryHookFrame(root)

        if type(root.GetChildren) ~= "function" then
            return
        end

        local children = { root:GetChildren() }
        for i = 1, #children do
            HookFrameTree(children[i], depth + 1)
        end
    end

    HookFrameTree(WatchFrame, 0)
    Navigation._AnnotateWatchFrameQuestIndices()
    state.watchFrameHooksInstalled = true
end

Navigation._EnsureSelectionHooks = function()
    if state.selectionHooksInstalled then
        return
    end
    if type(hooksecurefunc) ~= "function" then
        return
    end

    local hookedAny = false

    if type(QuestPOIButton_OnClick) == "function" then
        hooksecurefunc("QuestPOIButton_OnClick", function(frame, button)
            if Navigation._TryShowQuestContextMenu(frame, button) then
                return
            end
            if not Navigation._TrySetFollowFromTrackerClickFrame(frame, false) then
                Navigation._ScheduleFollowFromQuestLogSelection()
            end
        end)
        hookedAny = true
    end

    if type(WorldMapQuestPOI_OnClick) == "function" then
        hooksecurefunc("WorldMapQuestPOI_OnClick", function(frame, button)
            if Navigation._TryShowQuestContextMenu(frame, button) then
                return
            end
            if not Navigation._TrySetFollowFromTrackerClickFrame(frame, false) then
                Navigation._ScheduleFollowFromQuestLogSelection()
            end
        end)
        hookedAny = true
    end

    if type(QuestLogTitleButton_OnClick) == "function" then
        hooksecurefunc("QuestLogTitleButton_OnClick", function(frame, button)
            if Navigation._TryShowQuestContextMenu(frame, button) then
                return
            end
            if not Navigation._TrySetFollowFromTrackerClickFrame(frame, false) then
                Navigation._ScheduleFollowFromQuestLogSelection()
            end
        end)
        hookedAny = true
    end

    state.selectionHooksInstalled = hookedAny
end

Navigation._EnsurePoiDisplayHook = function()
    if state.poiDisplayHookInstalled then
        return
    end
    if type(hooksecurefunc) ~= "function" then
        return
    end

    local hooked = false

    if type(QuestPOI_DisplayButton) == "function" then
        hooksecurefunc("QuestPOI_DisplayButton", function(parentName, buttonType, buttonIndex, questId)
            CacheQuestPoiDisplayEntry(parentName, buttonType, buttonIndex, questId)
        end)
        hooked = true
    end

    state.poiDisplayHookInstalled = hooked
end

Navigation._EnsureSlashCommand = function()
    if SlashCmdList["DCQOSNAV"] then
        return
    end

    SLASH_DCQOSNAV1 = "/dcnav"
    SlashCmdList["DCQOSNAV"] = function(msg)
        local text = msg and tostring(msg) or ""
        text = text:gsub("^%s+", ""):gsub("%s+$", "")

        if text == "" then
            addon:Print("Usage: /dcnav <x> <y> | /dcnav follow [questLogIndex] | /dcnav status | /dcnav diag | /dcnav poi [questLogIndex] | /dcnav clear", true)
            return
        end

        if text == "clear" or text == "off" then
            Navigation:ClearManualWaypoint()
            Navigation:ClearFollowQuest(true)
            ShimClearAllSuperTracked()
            if addon.Notify then
                addon:Notify("Manual waypoint and followed quest cleared.", "info", { title = "Navigation" })
            else
                addon:Print("Navigation: manual waypoint and followed quest cleared.", true)
            end
            return
        end

        if text == "clearfollow" then
            Navigation:ClearFollowQuest(false)
            return
        end

        local poiIndexArg = text:match("^poi%s+(%d+)$")
        if text == "poi" or poiIndexArg then
            local hasQuestPoiIconInfo = type(QuestPOIGetIconInfo) == "function"

            if not hasQuestPoiIconInfo then
                addon:Print("Navigation: QuestPOIGetIconInfo is unavailable, showing cache-only data.", true)
            end

            local idx = tonumber(poiIndexArg) or state.followedQuestLogIndex
            if (not idx or idx <= 0) and type(GetQuestLogSelection) == "function" then
                idx = GetQuestLogSelection()
            end

            if not idx or idx <= 0 then
                addon:Print("Navigation: no quest index available. Use /dcnav poi <questLogIndex>.", true)
                return
            end

            local questId = GetQuestIdFromLogIndex(idx)
            local i1, i2, i3, i4, i5
            local iX, iY
            local q1, q2, q3, q4, q5
            local qX, qY

            if hasQuestPoiIconInfo then
                i1, i2, i3, i4, i5 = QuestPOIGetIconInfo(idx)
                iX, iY = ParseQuestPoiCoords(i1, i2, i3, i4, i5)

                q1, q2, q3, q4, q5 = QuestPOIGetIconInfo(questId)
                qX, qY = ParseQuestPoiCoords(q1, q2, q3, q4, q5)
            end

            local playerX, playerY, mapId = GetPlayerMapPositionSafe()
            local cX, cY, cCount = GetCachedQuestPoiCoords(questId, playerX, playerY, mapId)

            local function F(v)
                if v == nil then
                    return "nil"
                end
                if type(v) == "number" then
                    return string.format("%.3f", v)
                end
                return tostring(v)
            end

            addon:Print(
                string.format(
                    "Navigation POI: idx=%s questId=%s idxRaw=[%s,%s,%s,%s,%s] idxParsed=%s,%s idRaw=[%s,%s,%s,%s,%s] idParsed=%s,%s cacheCount=%s cacheBest=%s,%s",
                    tostring(idx),
                    tostring(questId),
                    F(i1), F(i2), F(i3), F(i4), F(i5),
                    F(iX), F(iY),
                    F(q1), F(q2), F(q3), F(q4), F(q5),
                    F(qX), F(qY),
                    tostring(cCount or 0),
                    F(cX), F(cY)
                ),
                true
            )
            return
        end

        if text == "diag" or text == "source" or text == "diagnostics" then
            local playerX, playerY, mapId = GetPlayerMapPositionSafe()

            local function HasFn(...)
                for i = 1, select("#", ...) do
                    if type(rawget(_G, (select(i, ...)))) == "function" then
                        return true
                    end
                end
                return false
            end

            -- Zone size + where it came from (mirrors mapUtils.GetMapAreaYards cascade).
            local zoneSource = "default"
            local nativeYardsFn = rawget(_G, "GetWorldMapAreaYards") or rawget(_G, "C_Map_GetWorldMapAreaYards")
            if mapId and mapId > 0 and type(nativeYardsFn) == "function" then
                local ok, w, h = pcall(nativeYardsFn, mapId)
                if ok and tonumber(w) and tonumber(h) and w > 0 and h > 0 then
                    zoneSource = "native"
                end
            end
            if zoneSource == "default" and mapId and type(mapUtils.GetMapAreaBounds) == "function"
                and mapUtils.GetMapAreaBounds(mapId) then
                zoneSource = "bounds"
            end

            local width, height = mapUtils.GetMapAreaYards(mapId)

            -- Resolve the current target source live so the report reflects what
            -- the navigation arrow is actually using right now.
            local target = state.target
            if not target and playerX and playerY and mapId then
                target = SelectTarget(playerX, playerY, mapId)
            end

            local function F(v, fmt)
                if type(v) ~= "number" then
                    return "n/a"
                end
                return string.format(fmt or "%.3f", v)
            end

            addon:Print("|cff66ccffNavigation diagnostics|r", true)
            addon:Print(string.format(
                "  uiMapID=%s  worldMapAreaID=%s  zone=%s x %s yd  (size source: %s)",
                tostring(mapId or "n/a"),
                tostring(mapId and (mapId - 1) or "n/a"),
                F(width, "%.0f"),
                F(height, "%.0f"),
                zoneSource
            ), true)
            addon:Print(string.format(
                "  native exports: WorldMapAreaYards=%s  TranslateMapPointToMap=%s  NavFrameState=%s",
                HasFn("GetWorldMapAreaYards", "C_Map_GetWorldMapAreaYards") and "yes" or "no",
                HasFn("TranslateMapPointToMap", "C_Map_TranslateMapPointToMap") and "yes" or "no",
                HasFn("GetNavigationFrameState", "C_Navigation_GetFrameState") and "yes" or "no"
            ), true)

            -- Native projection stats reveal whether the arrow is using the exact
            -- world-space projection (pins to the quest) or the fallback ring/orbit.
            local statsFn = rawget(_G, "GetNavigationProjectionDebugStats")
                or rawget(_G, "C_Navigation_GetProjectionDebugStats")
            if type(statsFn) == "function" then
                local sok, calls, _wAtt, wOk, fb, _fNoMap, _fNoTgt, _fNoMove, _fPlayer, fMapToWorld = pcall(statsFn)
                if sok then
                    local worldActive = (tonumber(wOk) or 0) > 0
                    addon:Print(string.format(
                        "  projection: %s  (world=%s fallback=%s mapToWorldFail=%s calls=%s)",
                        worldActive and "|cff44ff44WORLD (pins to quest)|r" or "|cffff6644FALLBACK (orbits player)|r",
                        tostring(tonumber(wOk) or 0),
                        tostring(tonumber(fb) or 0),
                        tostring(tonumber(fMapToWorld) or 0),
                        tostring(tonumber(calls) or 0)
                    ), true)
                    if (tonumber(fMapToWorld) or 0) > 0 and not worldActive then
                        addon:Print("  |cffffcc00-> map->world is failing (WorldMapArea read). Fully restart WoW so the latest DLL is loaded (not just /reload).|r", true)
                    end
                end
            end

            -- Axis-convention probe: projects the PLAYER's own position. The
            -- character renders just below screen centre, so the sign of offY
            -- reveals the raw screen-space orientation (Y-up vs Y-down) with
            -- live data. offY < 0 => raw output is Y-up (UIParent-like).
            local function ToUiOffset(absX, absY)
                local uiScale = (UIParent and UIParent:GetEffectiveScale()) or 1
                if uiScale <= 0 then uiScale = 1 end
                local cx, cy
                if UIParent and type(UIParent.GetCenter) == "function" then
                    cx, cy = UIParent:GetCenter()
                end
                cx = cx or (((UIParent and UIParent:GetWidth()) or 0) * 0.5)
                cy = cy or (((UIParent and UIParent:GetHeight()) or 0) * 0.5)
                return (absX / uiScale) - cx, (absY / uiScale) - cy
            end

            local probeFn = rawget(_G, "GetNavigationProjectionProbe")
            if type(probeFn) == "function" then
                local pok, absX, absY, p2x, p2y, p2z, behind = pcall(probeFn)
                if pok and type(absX) == "number" then
                    local ox, oy = ToUiOffset(absX, absY)
                    addon:Print(string.format(
                        "  probe(player): abs=(%.1f, %.1f)  uiOffset=(%.1f, %.1f)  pos2d=(%.4f, %.4f, %.3f)  behind=%s",
                        absX, absY, ox, oy, p2x or 0, p2y or 0, p2z or 0, tostring(behind)
                    ), true)
                elseif pok then
                    addon:Print("  probe(player): nil (no player/projection)", true)
                end
            end

            -- Target-side probe: the native's raw output for the CURRENT
            -- supertracked waypoint (what the HUD marker actually consumes),
            -- plus the final UIParent-space values after the Lua conversion.
            local fsFn = rawget(_G, "GetNavigationFrameState")
                or rawget(_G, "C_Navigation_GetFrameState")
            if type(fsFn) == "function" then
                local fok, nx, ny, navSt, navCl, navWp = pcall(fsFn)
                if fok and type(nx) == "number" then
                    local ox, oy = ToUiOffset(nx, ny)
                    addon:Print(string.format(
                        "  frameState(target): abs=(%.1f, %.1f)  uiOffset=(%.1f, %.1f)  state=%s clamped=%s worldProj=%s",
                        nx, ny, ox, oy,
                        tostring(navSt), tostring(navCl), tostring(navWp)
                    ), true)
                elseif fok then
                    addon:Print("  frameState(target): nil (no waypoint / projection unavailable)", true)
                end
            end
            if state.frame and state.frame.GetPoint and state.frame:GetNumPoints() > 0 then
                local pt, _, relPt, fx, fy = state.frame:GetPoint(1)
                addon:Print(string.format(
                    "  marker frame: pt=%s->%s off=(%.1f, %.1f) shown=%s alpha=%.2f scale=%.2f",
                    tostring(pt), tostring(relPt), fx or 0, fy or 0,
                    tostring(state.frame:IsShown()), state.frame:GetAlpha() or 0,
                    state.frame:GetScale() or 1
                ), true)
            end

            if target and target.x and target.y then
                local distanceYards = ComputeDistanceYards(mapId, playerX, playerY, target.x, target.y)
                addon:Print(string.format(
                    "  target: source=%s  coord-source=%s  q=%s  \"%s\"",
                    tostring(target.source or "n/a"),
                    tostring(target.poiSource or "n/a"),
                    tostring(target.questId or "n/a"),
                    tostring(target.title or "?")
                ), true)
                addon:Print(string.format(
                    "          at %s, %s  dist=%s yd  %s",
                    F(target.x), F(target.y),
                    F(distanceYards, "%.0f"),
                    (target.poiSource == "mapdata-xmap") and "|cffffcc00(cross-zone)|r" or ""
                ), true)
            else
                addon:Print("  target: none (no followed/selected/watched quest resolved)", true)
            end
            return
        end

        if text == "status" then
            local playerX, playerY, mapId = GetPlayerMapPositionSafe()
            local target = state.target

            local function FmtNumber(v, fmt)
                if type(v) ~= "number" then
                    return "n/a"
                end
                return string.format(fmt, v)
            end

            local targetText
            if target then
                targetText = string.format(
                    "%s q=%s %.3f, %.3f",
                    tostring(target.source or "unknown"),
                    tostring(target.questId or "n/a"),
                    target.x or 0,
                    target.y or 0
                )
            else
                targetText = "none"
            end

            addon:Print(
                string.format(
                    "Navigation status: map=%s player=%s,%s followedIndex=%s followedQuestId=%s followedTitle=%s target=%s poiSrc=%s dist=%s speed=%s eta=%s facing=%s dir=%s rel=%s proj=%s clamp=%s navState=%s alpha=%s",
                    tostring(mapId or "n/a"),
                    FmtNumber(playerX, "%.3f"),
                    FmtNumber(playerY, "%.3f"),
                    tostring(state.followedQuestLogIndex or "none"),
                    tostring(state.followedQuestId or "none"),
                    tostring(state.followedQuestTitle or "none"),
                    targetText,
                    tostring(state.lastPoiSource or (target and target.poiSource) or "n/a"),
                    FmtNumber(state.lastDistance, "%.1f yd"),
                    FmtNumber(state.speedYardsPerSec, "%.1f yd/s"),
                    FmtNumber(state.etaSeconds, "%.1f s"),
                    FmtNumber(state.lastFacing and math_deg(state.lastFacing), "%.1f deg"),
                    FmtNumber(state.lastDirection and math_deg(state.lastDirection), "%.1f deg"),
                    FmtNumber(state.lastRelative and math_deg(state.lastRelative), "%.1f deg"),
                    FmtNumber(state.lastProjectedRadius, "%.1f px"),
                    tostring(state.lastClamped and "yes" or "no"),
                    GetNavStateName(state.lastNavState),
                    FmtNumber(state.lastAlpha, "%.2f")
                ),
                true
            )
            return
        end

        if text == "minimap" or text == "debug minimap" then
            local playerX, playerY, mapId = GetPlayerMapPositionSafe()
            local followedQuestId = tonumber(state.followedQuestId)
            local followedQuestIndex = tonumber(state.followedQuestLogIndex)
            local idxX, idxY, idxQuestId, idxSource = nil, nil, nil, nil
            local cacheX, cacheY, cacheCount = nil, nil, nil
            local trackedQuestId = Navigation:GetSuperTrackedQuestID()
            local numTracking = type(GetNumTrackingTypes) == "function" and (GetNumTrackingTypes() or 0) or 0
            local trackingSummary = {}

            if followedQuestIndex and followedQuestIndex > 0 then
                idxX, idxY, idxQuestId, idxSource = GetQuestPoiCoordsFromLogIndex(followedQuestIndex, playerX, playerY, mapId, { bypassLock = true })
            end

            if followedQuestId and followedQuestId > 0 then
                cacheX, cacheY, cacheCount = GetCachedQuestPoiCoords(followedQuestId, playerX, playerY, mapId)
            end

            if type(GetTrackingInfo) == "function" then
                for i = 1, numTracking do
                    local name, texture, active = GetTrackingInfo(i)
                    if type(name) == "string" and name ~= "" then
                        local lowerName = string.lower(name)
                        if lowerName:find("quest", 1, true) or lowerName:find("objective", 1, true) then
                            table.insert(trackingSummary, string.format("%d:%s=%s", i, name, tostring(active == true)))
                        end
                    elseif type(texture) == "string" then
                        local lowerTexture = string.lower(texture)
                        if lowerTexture:find("trackquest", 1, true) then
                            table.insert(trackingSummary, string.format("%d:%s=%s", i, texture, tostring(active == true)))
                        end
                    end
                end
            end

            addon:Print(string.format(
                "Navigation minimap: map=%s followedIndex=%s followedQuestId=%s trackedQuestId=%s questPOI=%s tracking=[%s] poi=%s,%s poiQuestId=%s poiSrc=%s cache=%s,%s cacheCount=%s",
                tostring(mapId or "n/a"),
                tostring(followedQuestIndex or "none"),
                tostring(followedQuestId or "none"),
                tostring(trackedQuestId or "none"),
                tostring(type(GetCVar) == "function" and GetCVar("questPOI") or "n/a"),
                (#trackingSummary > 0) and table.concat(trackingSummary, " | ") or "none",
                idxX and string.format("%.3f", idxX) or "nil",
                idxY and string.format("%.3f", idxY) or "nil",
                tostring(idxQuestId or "none"),
                tostring(idxSource or "none"),
                cacheX and string.format("%.3f", cacheX) or "nil",
                cacheY and string.format("%.3f", cacheY) or "nil",
                tostring(cacheCount or 0)
            ), true)
            return
        end

        local followIndex = text:match("^follow%s+(%d+)$")
        if followIndex then
            local ok, err = Navigation:SetFollowQuestByLogIndex(tonumber(followIndex), false)
            if not ok then
                addon:Print("Navigation: " .. tostring(err), true)
            end
            return
        end

        if text == "follow" then
            if type(GetQuestLogSelection) ~= "function" then
                addon:Print("Navigation: quest selection API is unavailable.", true)
                return
            end

            local selected = GetQuestLogSelection()
            if not selected or selected <= 0 then
                addon:Print("Navigation: no quest selected. Click a quest in Objectives first.", true)
                return
            end

            local ok, err = Navigation:SetFollowQuestByLogIndex(selected, false)
            if not ok then
                addon:Print("Navigation: " .. tostring(err), true)
            end
            return
        end

        if text == "group" then
            local targets = Navigation:GetLiveGroupTargets(6)
            if #targets == 0 then
                addon:Print("Navigation: no live party or raid targets are available on the current map.", true)
                return
            end

            local summary = {}
            for index = 1, #targets do
                local target = targets[index]
                table.insert(summary, string.format(
                    "%s=%s %.1fyd %s clamp=%s",
                    tostring(target.unitToken or "?"),
                    tostring(target.title or "Group Member"),
                    tonumber(target.distanceYards) or -1,
                    GetNavStateName(target.navState),
                    tostring(target.clamped == true)
                ))
            end

            addon:Print("Navigation group targets: " .. table.concat(summary, " | "), true)
            return
        end

        if text == "group clear" then
            local ok, err = Navigation:ClearFollowGroupMember()
            if not ok then
                addon:Print("Navigation: " .. tostring(err), true)
            else
                addon:Print("Navigation: cleared tracked group member.", true)
            end
            return
        end

        local groupSpecifier = text:match("^group%s+(.+)$")
        if groupSpecifier then
            local ok, unitToken, displayName = Navigation:SetFollowGroupMember(groupSpecifier, true)
            if not ok then
                addon:Print("Navigation: " .. tostring(unitToken), true)
            else
                addon:Print("Navigation: following " .. tostring(displayName or unitToken) .. ".", true)
            end
            return
        end

        local xStr, yStr = text:match("^(%-?[%d%.]+)%s+(%-?[%d%.]+)$")
        if not xStr or not yStr then
            addon:Print("Usage: /dcnav <x> <y> | /dcnav follow [questLogIndex] | /dcnav group [party1|raid1|GUID|clear] | /dcnav status | /dcnav diag | /dcnav poi [questLogIndex] | /dcnav clear", true)
            return
        end

        local ok, err = Navigation:SetManualWaypoint(tonumber(xStr), tonumber(yStr))
        if ok then
            if addon.Notify then
                addon:Notify(string.format("Manual waypoint set to %.1f, %.1f", tonumber(xStr), tonumber(yStr)), "success", { title = "Navigation" })
            else
                addon:Print(string.format("Navigation: manual waypoint set to %.1f, %.1f", tonumber(xStr), tonumber(yStr)), true)
            end
        else
            addon:Print("Navigation: " .. tostring(err), true)
        end
    end
end

function Navigation.OnInitialize()
    addon:Debug("Navigation module initializing")

    EnsureQuestPoiCompatibilityShim()
    EnsureQuestWatchCompatibilityShim()
    EnsureRetailNavigationApiShims()
    ResolveSuperTrackShim()
    SyncFollowStateFromShim()

    EnsureFrame()
    Navigation._EnsureSlashCommand()
    Navigation._EnsureSelectionHooks()
    Navigation._EnsurePoiDisplayHook()
    Navigation._EnsureWatchFrameHooks()

    addon.Navigation = Navigation
end

function Navigation.OnEnable()
    addon:Debug("Navigation module enabling")

    EnsureQuestPoiCompatibilityShim()
    EnsureQuestWatchCompatibilityShim()
    EnsureRetailNavigationApiShims()
    ResolveSuperTrackShim()
    SyncFollowStateFromShim()

    Navigation._EnsureSelectionHooks()
    Navigation._EnsurePoiDisplayHook()
    Navigation._EnsureWatchFrameHooks()

    if addon.EnsureQuestMinimapTrackingEnabled then
        addon:EnsureQuestMinimapTrackingEnabled("Navigation.OnEnable")
    end

    if not state.eventFrame then
        state.eventFrame = CreateFrame("Frame")
        state.eventFrame:RegisterEvent("PLAYER_ENTERING_WORLD")
        state.eventFrame:RegisterEvent("ZONE_CHANGED")
        state.eventFrame:RegisterEvent("ZONE_CHANGED_INDOORS")
        state.eventFrame:RegisterEvent("ZONE_CHANGED_NEW_AREA")
        state.eventFrame:RegisterEvent("QUEST_LOG_UPDATE")
        state.eventFrame:RegisterEvent("QUEST_WATCH_UPDATE")
        if type(state.eventFrame.RegisterEvent) == "function" then
            pcall(state.eventFrame.RegisterEvent, state.eventFrame, "QUEST_ACCEPTED")
            pcall(state.eventFrame.RegisterEvent, state.eventFrame, "QUEST_TURNED_IN")
            pcall(state.eventFrame.RegisterEvent, state.eventFrame, "QUEST_WATCH_LIST_CHANGED")
            pcall(state.eventFrame.RegisterEvent, state.eventFrame, "SUPER_TRACKING_CHANGED")
            pcall(state.eventFrame.RegisterEvent, state.eventFrame, "SUPER_TRACKING_PATH_UPDATED")
        end
        if type(state.eventFrame.RegisterEvent) == "function" then
            pcall(state.eventFrame.RegisterEvent, state.eventFrame, "QUEST_POI_UPDATE")
        end
        state.eventFrame:SetScript("OnEvent", function(_, event, ...)
            Navigation._EnsureWatchFrameHooks()
            Navigation._EnsurePoiDisplayHook()
            Navigation._AnnotateWatchFrameQuestIndices()
            if event == "PLAYER_ENTERING_WORLD"
                or event == "ZONE_CHANGED"
                or event == "ZONE_CHANGED_INDOORS"
                or event == "ZONE_CHANGED_NEW_AREA" then
                ClearQuestPoiCache()
                if addon.EnsureQuestMinimapTrackingEnabled then
                    addon:EnsureQuestMinimapTrackingEnabled(event)
                end
            end

            if event == "QUEST_POI_UPDATE" then
                -- POI updates indicate objective movement/advancement; clear both
                -- cache and lock state so followed quests do not remain static.
                ClearQuestPoiCache()
            end

            if event == "QUEST_ACCEPTED" then
                local questId = tonumber((...))
                if questId and questId > 0 then
                    ClearQuestPoiCacheForQuest(questId)
                end
            end

            if event == "QUEST_TURNED_IN" then
                local questId = tonumber((...))
                if questId and questId > 0 then
                    ClearQuestPoiCacheForQuest(questId)
                    if state.followedQuestId == questId then
                        state.followedQuestId = nil
                        state.followedQuestLogIndex = nil
                        state.followedQuestTitle = nil
                    end
                end
            end

            if event == "QUEST_WATCH_LIST_CHANGED" then
                local questId, tracked = ...
                if tracked == false then
                    local normalizedQuestId = tonumber(questId)
                    if normalizedQuestId and normalizedQuestId > 0 and state.followedQuestId == normalizedQuestId then
                        state.followedQuestId = nil
                        state.followedQuestLogIndex = nil
                        state.followedQuestTitle = nil
                        state.followSource = nil
                    end
                end
            end

            if event == "SUPER_TRACKING_CHANGED" or event == "SUPER_TRACKING_PATH_UPDATED" then
                SyncFollowStateFromShim()
            end

            if event == "QUEST_LOG_UPDATE" and state.followedQuestId then
                -- QUEST_LOG_UPDATE is noisy in 3.3.5a; only drop lock when quest is no longer in log.
                local followedIndex = FindQuestLogIndexByQuestId(state.followedQuestId)
                if not followedIndex then
                    ClearQuestPoiCacheForQuest(state.followedQuestId)
                    ShimSetSuperTrackedQuestID(0)
                    state.followedQuestId = nil
                    state.followedQuestLogIndex = nil
                    state.followedQuestTitle = nil
                    state.followSource = nil
                else
                    state.followedQuestLogIndex = followedIndex
                    ClearQuestPoiCacheForQuest(state.followedQuestId)
                end
            end

            if event == "QUEST_LOG_UPDATE"
                or event == "QUEST_WATCH_UPDATE"
                or event == "QUEST_POI_UPDATE"
                or event == "SUPER_TRACKING_CHANGED"
                or event == "SUPER_TRACKING_PATH_UPDATED"
                or event == "QUEST_ACCEPTED"
                or event == "QUEST_TURNED_IN"
                or event == "QUEST_WATCH_LIST_CHANGED" then
                -- The stock handlers have updated the log, the tracker and an open
                -- map for this event already; one delayed refresh covers a burst.
                Navigation._RequestQuestTrackingVisualRefreshSettled(0.05)
            end

            state.dirty = true
        end)
    end

    if not state.ticker then
        state.ticker = CreateFrame("Frame")
    end

    state.ticker:SetScript("OnUpdate", function(_, elapsed)
        local settings = addon.settings.navigation
        local interval = settings.updateInterval or 0.15

        state.elapsed = state.elapsed + elapsed
        if state.elapsed < interval and not state.dirty then
            -- Between full updates, re-project the current target every frame so
            -- the pin stays glued to the destination while the camera moves.
            RepositionMarker()
            return
        end

        state.elapsed = 0
        if state.dirty then
            state.dirty = false
            state.questTargetAt = nil
        end
        UpdateMarker()
    end)

    state.dirty = true
end

function Navigation.OnDisable()
    addon:Debug("Navigation module disabling")

    if state.ticker then
        state.ticker:SetScript("OnUpdate", nil)
    end

    if state.eventFrame then
        state.eventFrame:UnregisterAllEvents()
        state.eventFrame:SetScript("OnEvent", nil)
        state.eventFrame = nil
    end

    ClearQuestPoiCache()

    ClearMarker()
end

function Navigation.CreateSettings(parent)
    local settings = addon.settings.navigation

    local title = parent:CreateFontString(nil, "ARTWORK", "GameFontNormalLarge")
    title:SetPoint("TOPLEFT", 16, -16)
    title:SetText("Navigation")

    local desc = parent:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    desc:SetPoint("TOPLEFT", title, "BOTTOMLEFT", 0, -8)
    desc:SetPoint("RIGHT", parent, "RIGHT", -16, 0)
    desc:SetJustifyH("LEFT")
    desc:SetText("Retail-style quest marker emulation for 3.3.5a. Left-clicking a quest in Objectives can set it as followed, right-click opens context actions; watched and quest-log POIs are used as fallback, with manual waypoints via /dcnav.")

    local yOffset = -78

    local enabledCb = addon:CreateCheckbox(parent)
    enabledCb:SetPoint("TOPLEFT", 16, yOffset)
    enabledCb.Text:SetText("Enable navigation marker")
    enabledCb:SetChecked(settings.enabled)
    enabledCb:SetScript("OnClick", function(self)
        addon:SetSetting("navigation.enabled", self:GetChecked())
        state.dirty = true
    end)
    yOffset = yOffset - 25

    local watchCb = addon:CreateCheckbox(parent)
    watchCb:SetPoint("TOPLEFT", 16, yOffset)
    watchCb.Text:SetText("Use watched quest POIs")
    watchCb:SetChecked(settings.useQuestWatch)
    watchCb:SetScript("OnClick", function(self)
        addon:SetSetting("navigation.useQuestWatch", self:GetChecked())
        state.dirty = true
    end)
    yOffset = yOffset - 25

    local logFallbackCb = addon:CreateCheckbox(parent)
    logFallbackCb:SetPoint("TOPLEFT", 16, yOffset)
    logFallbackCb.Text:SetText("Fallback to quest-log POIs when no watched quest POI is found")
    logFallbackCb:SetChecked(settings.useQuestLogFallback)
    logFallbackCb:SetScript("OnClick", function(self)
        addon:SetSetting("navigation.useQuestLogFallback", self:GetChecked())
        state.dirty = true
    end)
    yOffset = yOffset - 25

    local followTrackerCb = addon:CreateCheckbox(parent)
    followTrackerCb:SetPoint("TOPLEFT", 16, yOffset)
    followTrackerCb.Text:SetText("Clicking a quest in Objectives sets it as followed")
    followTrackerCb:SetChecked(settings.followQuestFromTracker)
    followTrackerCb:SetScript("OnClick", function(self)
        addon:SetSetting("navigation.followQuestFromTracker", self:GetChecked())
        state.dirty = true
    end)
    yOffset = yOffset - 25

    local reloadMapCb = addon:CreateCheckbox(parent)
    reloadMapCb:SetPoint("TOPLEFT", 16, yOffset)
    reloadMapCb.Text:SetText("Use ReloadMap() for navigation refreshes (opt-in, throttled)")
    reloadMapCb:SetChecked(settings.enableReloadMapRefresh)
    reloadMapCb:SetScript("OnClick", function(self)
        addon:SetSetting("navigation.enableReloadMapRefresh", self:GetChecked())
        state.lastReloadMapAt = 0
        state.dirty = true
    end)
    yOffset = yOffset - 25

    local autoSuperTrackCb = addon:CreateCheckbox(parent)
    autoSuperTrackCb:SetPoint("TOPLEFT", 16, yOffset)
    autoSuperTrackCb.Text:SetText("Auto-supertrack nearest/focused quest when nothing is tracked")
    autoSuperTrackCb:SetChecked(settings.autoSuperTrackWhenIdle)
    autoSuperTrackCb:SetScript("OnClick", function(self)
        addon:SetSetting("navigation.autoSuperTrackWhenIdle", self:GetChecked())
        state.dirty = true
    end)
    yOffset = yOffset - 25

    local clearManualOnQuestCb = addon:CreateCheckbox(parent)
    clearManualOnQuestCb:SetPoint("TOPLEFT", 16, yOffset)
    clearManualOnQuestCb.Text:SetText("Clear manual waypoint when a quest is explicitly followed")
    clearManualOnQuestCb:SetChecked(settings.clearManualOnQuestSelect)
    clearManualOnQuestCb:SetScript("OnClick", function(self)
        addon:SetSetting("navigation.clearManualOnQuestSelect", self:GetChecked())
    end)
    yOffset = yOffset - 25

    local nearestCb = addon:CreateCheckbox(parent)
    nearestCb:SetPoint("TOPLEFT", 16, yOffset)
    nearestCb.Text:SetText("Prefer nearest quest when no explicit followed quest")
    nearestCb:SetChecked(settings.preferNearestQuest)
    nearestCb:SetScript("OnClick", function(self)
        addon:SetSetting("navigation.preferNearestQuest", self:GetChecked())
        state.dirty = true
    end)
    yOffset = yOffset - 25

    local showDistCb = addon:CreateCheckbox(parent)
    showDistCb:SetPoint("TOPLEFT", 16, yOffset)
    showDistCb.Text:SetText("Show distance text when target is in front")
    showDistCb:SetChecked(settings.showDistance)
    showDistCb:SetScript("OnClick", function(self)
        addon:SetSetting("navigation.showDistance", self:GetChecked())
        state.dirty = true
    end)
    yOffset = yOffset - 25

    local showEtaCb = addon:CreateCheckbox(parent)
    showEtaCb:SetPoint("TOPLEFT", 16, yOffset)
    showEtaCb.Text:SetText("Show ETA text (running-speed estimate)")
    showEtaCb:SetChecked(settings.showEta)
    showEtaCb:SetScript("OnClick", function(self)
        addon:SetSetting("navigation.showEta", self:GetChecked())
        state.dirty = true
    end)
    yOffset = yOffset - 25

    -- Distance units: yards / meters / auto (cycles on click).
    local UNIT_LABELS = {
        yards = "Distance units: Yards",
        meters = "Distance units: Meters",
        auto = "Distance units: Auto (k-scaling)",
    }
    local UNIT_ORDER = { yards = "meters", meters = "auto", auto = "yards" }
    local unitsBtn = CreateFrame("Button", nil, parent, "UIPanelButtonTemplate")
    unitsBtn:SetSize(220, 22)
    unitsBtn:SetPoint("TOPLEFT", 16, yOffset)
    unitsBtn:SetText(UNIT_LABELS[settings.distanceUnits or "yards"] or UNIT_LABELS.yards)
    unitsBtn:SetScript("OnClick", function(self)
        local current = addon.settings.navigation.distanceUnits or "yards"
        local nextUnits = UNIT_ORDER[current] or "yards"
        addon:SetSetting("navigation.distanceUnits", nextUnits)
        self:SetText(UNIT_LABELS[nextUnits])
        state.dirty = true
    end)
    yOffset = yOffset - 30

    local corpseCb = addon:CreateCheckbox(parent)
    corpseCb:SetPoint("TOPLEFT", 16, yOffset)
    corpseCb.Text:SetText("Navigate to your corpse while dead (3D marker)")
    corpseCb:SetChecked(settings.corpseMarker ~= false)
    corpseCb:SetScript("OnClick", function(self)
        addon:SetSetting("navigation.corpseMarker", self:GetChecked())
        state.dirty = true
    end)
    yOffset = yOffset - 25

    local ringsCb = addon:CreateCheckbox(parent)
    ringsCb:SetPoint("TOPLEFT", 16, yOffset)
    ringsCb.Text:SetText("Highlight quest kill targets with selection circles (needs WotLKExtensions)")
    ringsCb:SetChecked(settings.questHighlightRings ~= false)
    ringsCb:SetScript("OnClick", function(self)
        addon:SetSetting("navigation.questHighlightRings", self:GetChecked())
        state.dirty = true
    end)
    yOffset = yOffset - 25

    local showWaypointTextCb = addon:CreateCheckbox(parent)
    showWaypointTextCb:SetPoint("TOPLEFT", 16, yOffset)
    showWaypointTextCb.Text:SetText("Show waypoint text under marker when unclamped")
    showWaypointTextCb:SetChecked(settings.showWaypointText)
    showWaypointTextCb:SetScript("OnClick", function(self)
        addon:SetSetting("navigation.showWaypointText", self:GetChecked())
        state.dirty = true
    end)
    yOffset = yOffset - 25

    local colorArrowCb = addon:CreateCheckbox(parent)
    colorArrowCb:SetPoint("TOPLEFT", 16, yOffset)
    colorArrowCb.Text:SetText("Color arrow by heading (red/yellow/green)")
    colorArrowCb:SetChecked(settings.colorizeArrow)
    colorArrowCb:SetScript("OnClick", function(self)
        addon:SetSetting("navigation.colorizeArrow", self:GetChecked())
        state.dirty = true
    end)
    yOffset = yOffset - 25

    local pulseArrivalCb = addon:CreateCheckbox(parent)
    pulseArrivalCb:SetPoint("TOPLEFT", 16, yOffset)
    pulseArrivalCb.Text:SetText("Pulse marker on arrival")
    pulseArrivalCb:SetChecked(settings.pulseOnArrival)
    pulseArrivalCb:SetScript("OnClick", function(self)
        addon:SetSetting("navigation.pulseOnArrival", self:GetChecked())
        state.dirty = true
    end)
    yOffset = yOffset - 25

    local arrivalSoundCb = addon:CreateCheckbox(parent)
    arrivalSoundCb:SetPoint("TOPLEFT", 16, yOffset)
    arrivalSoundCb.Text:SetText("Play arrival sound cue")
    arrivalSoundCb:SetChecked(settings.playArrivalSound)
    arrivalSoundCb:SetScript("OnClick", function(self)
        addon:SetSetting("navigation.playArrivalSound", self:GetChecked())
    end)
    yOffset = yOffset - 34

    local scaleSlider = addon:CreateSlider(parent)
    scaleSlider:SetPoint("TOPLEFT", 16, yOffset)
    scaleSlider:SetWidth(220)
    scaleSlider:SetMinMaxValues(0.5, 2.0)
    scaleSlider:SetValueStep(0.05)
    scaleSlider:SetValue(settings.markerScale or 1.0)
    scaleSlider.Text:SetText(string.format("Marker Scale: %.2f", settings.markerScale or 1.0))
    scaleSlider.Low:SetText("0.50")
    scaleSlider.High:SetText("2.00")
    scaleSlider:SetScript("OnValueChanged", function(self, value)
        local rounded = math_floor(value * 20 + 0.5) / 20
        self.Text:SetText(string.format("Marker Scale: %.2f", rounded))
        addon:SetSetting("navigation.markerScale", rounded)
        state.dirty = true
    end)
    yOffset = yOffset - 54

    local radiusSlider = addon:CreateSlider(parent)
    radiusSlider:SetPoint("TOPLEFT", 16, yOffset)
    radiusSlider:SetWidth(220)
    radiusSlider:SetMinMaxValues(120, 420)
    radiusSlider:SetValueStep(5)
    radiusSlider:SetValue(settings.ringRadius or 240)
    radiusSlider.Text:SetText("Max Marker Radius: " .. tostring(settings.ringRadius or 240))
    radiusSlider.Low:SetText("120")
    radiusSlider.High:SetText("420")
    radiusSlider:SetScript("OnValueChanged", function(self, value)
        local rounded = math_floor(value + 0.5)
        self.Text:SetText("Max Marker Radius: " .. tostring(rounded))
        addon:SetSetting("navigation.ringRadius", rounded)
        state.dirty = true
    end)
    yOffset = yOffset - 54

    local projectionSlider = addon:CreateSlider(parent)
    projectionSlider:SetPoint("TOPLEFT", 16, yOffset)
    projectionSlider:SetWidth(220)
    projectionSlider:SetMinMaxValues(0.10, 0.80)
    projectionSlider:SetValueStep(0.01)
    projectionSlider:SetValue(settings.distanceScreenScale or 0.45)
    projectionSlider.Text:SetText(string.format("Distance Projection: %.2f px/yd", settings.distanceScreenScale or 0.45))
    projectionSlider.Low:SetText("0.10")
    projectionSlider.High:SetText("0.80")
    projectionSlider:SetScript("OnValueChanged", function(self, value)
        local rounded = math_floor(value * 100 + 0.5) / 100
        self.Text:SetText(string.format("Distance Projection: %.2f px/yd", rounded))
        addon:SetSetting("navigation.distanceScreenScale", rounded)
        state.dirty = true
    end)
    yOffset = yOffset - 54

    local arcSlider = addon:CreateSlider(parent)
    arcSlider:SetPoint("TOPLEFT", 16, yOffset)
    arcSlider:SetWidth(220)
    arcSlider:SetMinMaxValues(10, 90)
    arcSlider:SetValueStep(1)
    arcSlider:SetValue(settings.frontArcDegrees or 40)
    arcSlider.Text:SetText("Front Arc: " .. tostring(settings.frontArcDegrees or 40) .. " degrees")
    arcSlider.Low:SetText("10")
    arcSlider.High:SetText("90")
    arcSlider:SetScript("OnValueChanged", function(self, value)
        local rounded = math_floor(value + 0.5)
        self.Text:SetText("Front Arc: " .. tostring(rounded) .. " degrees")
        addon:SetSetting("navigation.frontArcDegrees", rounded)
        state.dirty = true
    end)
    yOffset = yOffset - 54

    local frontOffsetSlider = addon:CreateSlider(parent)
    frontOffsetSlider:SetPoint("TOPLEFT", 16, yOffset)
    frontOffsetSlider:SetWidth(220)
    frontOffsetSlider:SetMinMaxValues(-260, 120)
    frontOffsetSlider:SetValueStep(2)
    frontOffsetSlider:SetValue(settings.inFrontYOffset or 0)
    frontOffsetSlider.Text:SetText("Screen Anchor Y Offset: " .. tostring(settings.inFrontYOffset or 0))
    frontOffsetSlider.Low:SetText("-260")
    frontOffsetSlider.High:SetText("120")
    frontOffsetSlider:SetScript("OnValueChanged", function(self, value)
        local rounded = math_floor(value + 0.5)
        self.Text:SetText("Screen Anchor Y Offset: " .. tostring(rounded))
        addon:SetSetting("navigation.inFrontYOffset", rounded)
        state.dirty = true
    end)
    yOffset = yOffset - 54

    local arrivalSlider = addon:CreateSlider(parent)
    arrivalSlider:SetPoint("TOPLEFT", 16, yOffset)
    arrivalSlider:SetWidth(220)
    arrivalSlider:SetMinMaxValues(2, 30)
    arrivalSlider:SetValueStep(1)
    arrivalSlider:SetValue(settings.arrivalDistanceYards or 8)
    arrivalSlider.Text:SetText("Arrival Distance: " .. tostring(settings.arrivalDistanceYards or 8) .. " yd")
    arrivalSlider.Low:SetText("2")
    arrivalSlider.High:SetText("30")
    arrivalSlider:SetScript("OnValueChanged", function(self, value)
        local rounded = math_floor(value + 0.5)
        self.Text:SetText("Arrival Distance: " .. tostring(rounded) .. " yd")
        addon:SetSetting("navigation.arrivalDistanceYards", rounded)
        state.dirty = true
    end)
    yOffset = yOffset - 54

    local clearOnReachCb = addon:CreateCheckbox(parent)
    clearOnReachCb:SetPoint("TOPLEFT", 16, yOffset)
    clearOnReachCb.Text:SetText("Auto-clear manual waypoint on arrival")
    clearOnReachCb:SetChecked(settings.autoClearManualOnReach)
    clearOnReachCb:SetScript("OnClick", function(self)
        addon:SetSetting("navigation.autoClearManualOnReach", self:GetChecked())
    end)
    yOffset = yOffset - 34

    local liveGroupHeader = parent:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    liveGroupHeader:SetPoint("TOPLEFT", 16, yOffset)
    liveGroupHeader:SetText("Live Group Follow")
    yOffset = yOffset - 24

    local liveGroupHudCb = addon:CreateCheckbox(parent)
    liveGroupHudCb:SetPoint("TOPLEFT", 16, yOffset)
    liveGroupHudCb.Text:SetText("Show pooled HUD markers for non-tracked party or raid members")
    liveGroupHudCb:SetChecked(settings.showLiveGroupHud ~= false)
    liveGroupHudCb:SetScript("OnClick", function(self)
        addon:SetSetting("navigation.showLiveGroupHud", self:GetChecked())
        state.dirty = true
    end)
    yOffset = yOffset - 25

    local liveGroupMinimapCb = addon:CreateCheckbox(parent)
    liveGroupMinimapCb:SetPoint("TOPLEFT", 16, yOffset)
    liveGroupMinimapCb.Text:SetText("Show pooled minimap markers for non-tracked party or raid members")
    liveGroupMinimapCb:SetChecked(settings.showLiveGroupMinimap ~= false)
    liveGroupMinimapCb:SetScript("OnClick", function(self)
        addon:SetSetting("navigation.showLiveGroupMinimap", self:GetChecked())
        state.dirty = true
    end)
    yOffset = yOffset - 34

    local liveGroupHudLimitSlider = addon:CreateSlider(parent)
    liveGroupHudLimitSlider:SetPoint("TOPLEFT", 16, yOffset)
    liveGroupHudLimitSlider:SetWidth(220)
    liveGroupHudLimitSlider:SetMinMaxValues(1, state.liveGroupConfig.hudSettingMaxCount)
    liveGroupHudLimitSlider:SetValueStep(1)
    liveGroupHudLimitSlider:SetValue(Navigation._GetLiveGroupHudMarkerLimit(settings))
    liveGroupHudLimitSlider.Text:SetText("Live Group HUD Limit: " .. tostring(Navigation._GetLiveGroupHudMarkerLimit(settings)))
    liveGroupHudLimitSlider.Low:SetText("1")
    liveGroupHudLimitSlider.High:SetText(tostring(state.liveGroupConfig.hudSettingMaxCount))
    liveGroupHudLimitSlider:SetScript("OnValueChanged", function(self, value)
        local rounded = math_floor(value + 0.5)
        self.Text:SetText("Live Group HUD Limit: " .. tostring(rounded))
        addon:SetSetting("navigation.liveGroupHudMaxMarkers", rounded)
        state.dirty = true
    end)
    yOffset = yOffset - 54

    local liveGroupMinimapLimitSlider = addon:CreateSlider(parent)
    liveGroupMinimapLimitSlider:SetPoint("TOPLEFT", 16, yOffset)
    liveGroupMinimapLimitSlider:SetWidth(220)
    liveGroupMinimapLimitSlider:SetMinMaxValues(1, state.liveGroupConfig.minimapSettingMaxCount)
    liveGroupMinimapLimitSlider:SetValueStep(1)
    liveGroupMinimapLimitSlider:SetValue(Navigation._GetLiveGroupMinimapPinLimit(settings))
    liveGroupMinimapLimitSlider.Text:SetText("Live Group Minimap Limit: " .. tostring(Navigation._GetLiveGroupMinimapPinLimit(settings)))
    liveGroupMinimapLimitSlider.Low:SetText("1")
    liveGroupMinimapLimitSlider.High:SetText(tostring(state.liveGroupConfig.minimapSettingMaxCount))
    liveGroupMinimapLimitSlider:SetScript("OnValueChanged", function(self, value)
        local rounded = math_floor(value + 0.5)
        self.Text:SetText("Live Group Minimap Limit: " .. tostring(rounded))
        addon:SetSetting("navigation.liveGroupMinimapMaxPins", rounded)
        state.dirty = true
    end)
    yOffset = yOffset - 54

    local manualHeader = parent:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    manualHeader:SetPoint("TOPLEFT", 16, yOffset)
    manualHeader:SetText("Manual Waypoint")
    yOffset = yOffset - 24

    local xEdit = CreateFrame("EditBox", nil, parent, "InputBoxTemplate")
    xEdit:SetSize(56, 20)
    xEdit:SetPoint("TOPLEFT", 16, yOffset)
    xEdit:SetAutoFocus(false)
    xEdit:SetText("")

    local yEdit = CreateFrame("EditBox", nil, parent, "InputBoxTemplate")
    yEdit:SetSize(56, 20)
    yEdit:SetPoint("LEFT", xEdit, "RIGHT", 10, 0)
    yEdit:SetAutoFocus(false)
    yEdit:SetText("")

    local hint = parent:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    hint:SetPoint("LEFT", yEdit, "RIGHT", 10, 0)
    hint:SetText("x y (0-1 or 0-100)")

    yOffset = yOffset - 30

    local setBtn = CreateFrame("Button", nil, parent, "UIPanelButtonTemplate")
    setBtn:SetSize(90, 22)
    setBtn:SetPoint("TOPLEFT", 16, yOffset)
    setBtn:SetText("Set Waypoint")
    setBtn:SetScript("OnClick", function()
        local x = tonumber(xEdit:GetText() or "")
        local y = tonumber(yEdit:GetText() or "")
        local ok, err = Navigation:SetManualWaypoint(x, y)
        if ok then
            addon:Print("Navigation: manual waypoint set.", true)
        else
            addon:Print("Navigation: " .. tostring(err), true)
        end
    end)

    local clearBtn = CreateFrame("Button", nil, parent, "UIPanelButtonTemplate")
    clearBtn:SetSize(90, 22)
    clearBtn:SetPoint("LEFT", setBtn, "RIGHT", 10, 0)
    clearBtn:SetText("Clear")
    clearBtn:SetScript("OnClick", function()
        Navigation:ClearManualWaypoint()
        addon:Print("Navigation: manual waypoint cleared.", true)
    end)

    yOffset = yOffset - 30

    local slashHelp = parent:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    slashHelp:SetPoint("TOPLEFT", 16, yOffset)
    slashHelp:SetText("Slash: /dcnav <x> <y>  |  /dcnav follow [questLogIndex]  |  /dcnav status  |  /dcnav diag  |  /dcnav poi [questLogIndex]  |  /dcnav clear")

    return yOffset - 40
end

addon:RegisterModule("Navigation", Navigation)
