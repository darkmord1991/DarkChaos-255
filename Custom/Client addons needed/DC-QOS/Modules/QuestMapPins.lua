-- ============================================================
-- DC-QoS: Quest Map Pins Module
-- ============================================================

local addon = DCQOS
local questTrackingUtils = type(addon.GetQuestTrackingUtils) == "function" and addon:GetQuestTrackingUtils() or nil
local mapUtils = type(addon.GetMapUtils) == "function" and addon:GetMapUtils() or nil

local QuestMapPins = {
    displayName = "QuestMapPins",
    settingKey = "questMapPins",
    icon = "Interface\\Icons\\INV_Misc_Map_01",
    defaults = {
        questMapPins = {
            enabled = true,
            showAvailable = true,
            showTurnIns = true,
            showObjectives = true,
            hideTrivialStarts = true,
            showTeleports = false,
            showMapPOIs = true,
        },
    },
}

local LEATHER_TEXTURE = "Interface\\DC\\Shared\\FelLeather_512.tga"
local QUEST_TEXTURE_ROOT = "Interface\\AddOns\\DC-QOS\\Textures\\QuestFrame\\"
local AVAILABLE_ICON_TEXTURE = QUEST_TEXTURE_ROOT .. "availablequesticon"
local ACTIVE_ICON_TEXTURE = QUEST_TEXTURE_ROOT .. "activequesticon"
local DAILY_ICON_TEXTURE = QUEST_TEXTURE_ROOT .. "dailyquesticon"
local DAILY_ACTIVE_ICON_TEXTURE = QUEST_TEXTURE_ROOT .. "dailyactivequesticon"
local OBJECTIVE_ICON_TEXTURE = "Interface\\TargetingFrame\\UI-RaidTargetingIcon_3"
local TELEPORT_ICON_TEXTURE = "Interface\\Icons\\Spell_Arcane_Blink"
local FLIGHTMASTER_ICON_TEXTURE = "Interface\\TaxiFrame\\UI-Taxi-Icon-Green"
local GLOW_TEXTURE = "Interface\\Minimap\\UI-Minimap-Ping-Center"

local state = {
    overlay = nil,
    buttons = {},
    hooksInstalled = false,
    refreshQueued = {},
    eventFrame = nil,
    startsByMap = {},
    worldMapRefreshListener = nil,
    completedQuests = {},     -- quest id -> true, as the server last answered
    completedStale = true,    -- a quest was handed in since that answer
    completedQueriedAt = nil,
}

local function GetSettings()
    return addon.settings and addon.settings.questMapPins or addon.defaults.questMapPins
end

local function QueueRefresh(delaySeconds)
    local delay = tonumber(delaySeconds) or 0
    local key = string.format("%.2f", delay)
    if state.refreshQueued[key] then
        return
    end
    state.refreshQueued[key] = true

    if type(addon.DelayedCall) == "function" then
        addon:DelayedCall(delay, function()
            state.refreshQueued[key] = nil
            QuestMapPins:Refresh()
        end)
    else
        state.refreshQueued[key] = nil
        QuestMapPins:Refresh()
    end
end

local function GetDisplayedWorldMapId()
    if type(GetCurrentMapAreaID) ~= "function" then
        return nil
    end

    local mapId = tonumber(GetCurrentMapAreaID())
    if mapId and mapId > 0 then
        return mapId
    end

    return nil
end

local function GetQuestIdFromLogIndex(questLogIndex)
    if questTrackingUtils and type(questTrackingUtils.GetQuestIdFromLogIndex) == "function" then
        return questTrackingUtils.GetQuestIdFromLogIndex(questLogIndex, { allowQuestLogIndexFallback = true })
    end

    return nil
end

local function GetTrackedQuestId()
    if questTrackingUtils and type(questTrackingUtils.GetSuperTrackedQuestId) == "function" then
        return questTrackingUtils.GetSuperTrackedQuestId()
    end

    return nil
end

local function GetRecurringQuestType(questId)
    local lookup = addon and addon.QuestRecurringLookup or nil
    local byQuestId = lookup and lookup.byQuestId or nil
    if not byQuestId then
        return nil
    end

    return byQuestId[questId]
end

local function FormatQuestLabel(title, level)
    if type(level) == "number" and level > 0 then
        return string.format("[%d] %s", level, title or "Quest")
    end

    return title or "Quest"
end

local function GetActiveQuestLookup()
    local lookup = {}
    if type(GetNumQuestLogEntries) ~= "function" or type(GetQuestLogTitle) ~= "function" then
        return lookup
    end

    local numEntries = GetNumQuestLogEntries() or 0
    for questLogIndex = 1, numEntries do
        local title, level, _, _, isHeader, _, isComplete = GetQuestLogTitle(questLogIndex)
        if not isHeader then
            local questId = tonumber(GetQuestIdFromLogIndex(questLogIndex))
            if questId and questId > 0 then
                lookup[questId] = {
                    questId = questId,
                    questLogIndex = questLogIndex,
                    title = title,
                    level = tonumber(level) or 0,
                    isComplete = (isComplete == true or isComplete == 1),
                }
            end
        end
    end

    return lookup
end

-- The client only knows the finished quests after asking the server for them
-- (QUEST_QUERY_COMPLETE). Asked when the map is open, on the first look and
-- after a quest was handed in.
local COMPLETED_QUERY_INTERVAL_SECONDS = 10

local function QueryCompletedQuests()
    if not state.completedStale or type(QueryQuestsCompleted) ~= "function" then
        return
    end

    local now = GetTime()
    if state.completedQueriedAt and now - state.completedQueriedAt < COMPLETED_QUERY_INTERVAL_SECONDS then
        return
    end
    state.completedQueriedAt = now
    QueryQuestsCompleted()
end

local function OnCompletedQuests()
    state.completedStale = false
    state.completedQuests = GetQuestsCompleted({})
end

local function IsQuestCompleted(questId)
    return state.completedQuests[questId] == true
end

local function IsTrivialQuest(level)
    level = tonumber(level)
    if not level or level <= 0 then
        return false
    end

    local playerLevel = type(UnitLevel) == "function" and tonumber(UnitLevel("player")) or nil
    if not playerLevel or playerLevel <= 0 then
        return false
    end

    local greenRange = type(GetQuestGreenRange) == "function" and tonumber(GetQuestGreenRange()) or nil
    if not greenRange or greenRange <= 0 then
        greenRange = 6
    end

    return level < (playerLevel - greenRange)
end

-- The quests that start on a map, worked out when the map is first shown. QuestMapData makes a quest's table when it is
-- asked for, so only the quests of this map are read, not all nine thousand.
local function GetStartsOnMap(mapId)
    local bucket = state.startsByMap[mapId]
    if bucket then
        return bucket
    end

    bucket = {}
    state.startsByMap[mapId] = bucket

    -- QuestMapData uses raw WorldMapArea ids; the world map (GetCurrentMapAreaID)
    -- uses UI map ids (WorldMapArea.ID + 1). Convert so the keys line up.
    local data = addon and addon.QuestMapData
    local worldMapAreaId = addon and addon:WorldMapAreaIdFromUiMapId(mapId)
    local questIds = data and data.quests and data.startsByMap and data.startsByMap[worldMapAreaId or 0]
    if type(questIds) ~= "string" then
        return bucket
    end

    for id in string.gmatch(questIds, "%d+") do
        local questId = tonumber(id)
        local quest = data.quests[questId]
        local starts = quest and quest.s
        if type(starts) == "table" then
            for i = 1, #starts do
                local marker = starts[i]
                local x = tonumber(marker.x)
                local y = tonumber(marker.y)
                if marker.m == worldMapAreaId and x and y then
                    bucket[#bucket + 1] = {
                        category = "start",
                        questId = questId,
                        mapId = mapId,
                        x = x,
                        y = y,
                        level = tonumber(quest.l) or 0,
                        title = quest.t,
                        sourceKind = marker.k,
                    }
                end
            end
        end
    end

    table.sort(bucket, function(left, right)
        if left.y ~= right.y then
            return left.y < right.y
        end
        if left.x ~= right.x then
            return left.x < right.x
        end
        return tostring(left.title or "") < tostring(right.title or "")
    end)

    return bucket
end

-- The native client QuestPOI system already draws objective/turn-in circles for
-- quests it has POI data for (and QuestTrackerMarkers decorates those). If we also
-- draw our QuestMapData pin at the same spot the player gets a doubled circle and a
-- stacked tooltip. QuestPOIGetIconInfo returns coordinates exactly when the native
-- POI is showing the quest on the current map, so we use it to defer. On realms
-- without POI data it returns nothing and our pins fill in as before.
local function NativePoiShowsQuest(questId)
    if type(QuestPOIGetIconInfo) ~= "function" then
        return false
    end

    local r = { pcall(QuestPOIGetIconInfo, questId) }
    if not r[1] then
        return false
    end

    for i = 2, 6 do
        local x = tonumber(r[i])
        local y = tonumber(r[i + 1])
        if x and y and x > 0 and x <= 1 and y > 0 and y <= 1
            and not (x == math.floor(x) and x <= 12) then
            return true
        end
    end

    return false
end

local mapUtils = type(addon.GetMapUtils) == "function" and addon:GetMapUtils() or nil
local ComputeDistanceYards = mapUtils and mapUtils.ComputeDistanceYards or nil

-- Retail draws one numbered pin per objective AREA, not one per spawn point. Group a
-- quest's objective/turn-in points so points within this many yards of each other
-- collapse into a single pin at their center.
local QUEST_AREA_CLUSTER_THRESHOLD_YARDS = 160

local function ClusterQuestMarkerPoints(points, mapId)
    local clusters = {}
    for i = 1, #points do
        local point = points[i]
        local assigned = nil
        for c = 1, #clusters do
            local cluster = clusters[c]
            local distance
            if ComputeDistanceYards then
                distance = ComputeDistanceYards(mapId, cluster.x, cluster.y, point.x, point.y)
            else
                local dx = (cluster.x - point.x) * 10000
                local dy = (cluster.y - point.y) * 10000
                distance = math.sqrt((dx * dx) + (dy * dy))
            end
            if distance and distance <= QUEST_AREA_CLUSTER_THRESHOLD_YARDS then
                assigned = cluster
                break
            end
        end
        if not assigned then
            assigned = {
                sumX = 0,
                sumY = 0,
                count = 0,
                x = point.x,
                y = point.y,
                objectiveIndex = point.objectiveIndex,
                sourceKind = point.sourceKind,
            }
            clusters[#clusters + 1] = assigned
        end
        assigned.count = assigned.count + 1
        assigned.sumX = assigned.sumX + point.x
        assigned.sumY = assigned.sumY + point.y
        assigned.x = assigned.sumX / assigned.count
        assigned.y = assigned.sumY / assigned.count
    end
    return clusters
end

-- City pages without a WorldMapArea rectangle, by UI map id: the rectangle of
-- their first floor from DungeonMap.dbc, which Lua cannot read. The client
-- translates onto such a page only while the player stands in the city; with
-- this the pins whose zone the server named show from anywhere.
local CITY_PAGES = {
    -- Dalaran, Broken Isles (DungeonMap 2086)
    [1227] = { map = 1220, zone = 7502, left = 4873.33, right = 4050.08, top = -583.244, bottom = -1132.08 },
}

local function PlaceOnCityPage(uiMapId, pointMap, worldX, worldY, zoneId)
    local page = CITY_PAGES[tonumber(uiMapId) or 0]
    if not page or tonumber(pointMap) ~= page.map or tonumber(zoneId) ~= page.zone then
        return nil
    end
    if type(GetCurrentMapDungeonLevel) == "function" and (GetCurrentMapDungeonLevel() or 0) > 1 then
        return nil
    end

    local normX = (page.left - worldY) / (page.left - page.right)
    local normY = (page.top - worldX) / (page.top - page.bottom)
    if normX < 0 or normX > 1 or normY < 0 or normY > 1 then
        return nil
    end
    return normX, normY
end

local function GetVisibleMarkers(currentMapId)
    local settings = GetSettings()
    local markers = {}
    local activeQuestLookup = GetActiveQuestLookup()
    local trackedQuestId = tonumber(GetTrackedQuestId())
    -- Idle auto-follow keeps its function (click priority, waypoint) but not
    -- the gold "followed" pin styling -- that stays for explicit follows.
    local trackedIsAuto = trackedQuestId ~= nil
        and questTrackingUtils
        and type(questTrackingUtils.IsIdleAutoFollowedQuest) == "function"
        and questTrackingUtils.IsIdleAutoFollowedQuest(trackedQuestId) == true
        or false
    local data = addon and addon.QuestMapData and addon.QuestMapData.quests or nil

    -- Not every map area has a WorldMapArea rectangle. Dalaran's row (504) is
    -- 0/0/0/0 and so is Deeprun Tram's -- the client places its own markers on
    -- those maps through its world->map translation, so nothing in the DBC has
    -- to say where they are. The rectangle path reads no bounds there and
    -- therefore rejects every point, which emptied the whole POI and teleport
    -- layer on such a map; the smallest-rect owner test also handed Dalaran's
    -- points to Crystalsong Forest, the zone the city floats over.
    --
    -- The client translation is relative to the displayed map, so it only
    -- applies to the map the player is actually standing on.
    local useClientTranslation = type(mapUtils) == "table"
        and type(mapUtils.HasMapAreaBounds) == "function"
        and not mapUtils.HasMapAreaBounds(currentMapId)
    local playerGameMapId
    if useClientTranslation and type(mapUtils.GetPlayerPosition) == "function" then
        playerGameMapId = select(6, mapUtils.GetPlayerPosition())
    end

    local function PlaceWorldPoint(pointMap, worldX, worldY, worldZ, zoneId)
        local normX, normY = mapUtils.WorldToMapPosition(currentMapId, pointMap, worldX, worldY, true, zoneId)
        if normX and normY then
            return normX, normY
        end

        normX, normY = PlaceOnCityPage(currentMapId, pointMap, worldX, worldY, zoneId)
        if normX and normY then
            return normX, normY
        end

        if useClientTranslation and playerGameMapId
            and tonumber(pointMap) == playerGameMapId
            and type(mapUtils.WorldToDisplayedMapPosition) == "function" then
            return mapUtils.WorldToDisplayedMapPosition(pointMap, worldX, worldY, worldZ)
        end

        return nil
    end

    if settings.showAvailable then
        QueryCompletedQuests()
        local starts = GetStartsOnMap(currentMapId)
        for i = 1, #starts do
            local marker = starts[i]
            local questId = marker.questId
            if questId and not activeQuestLookup[questId] and not IsQuestCompleted(questId) then
                if not settings.hideTrivialStarts or not IsTrivialQuest(marker.level) then
                    marker.isTracked = trackedQuestId and trackedQuestId == questId or false
                    marker.isAutoTracked = marker.isTracked and trackedIsAuto or false
                    marker.recurrenceType = GetRecurringQuestType(questId)
                    markers[#markers + 1] = marker
                end
            end
        end
    end

    if type(data) == "table" then
        for questId, questState in pairs(activeQuestLookup) do
            local quest = data[questId]
            -- Defer objective/turn-in pins to the native QuestPOI to avoid duplicates.
            if quest and not NativePoiShowsQuest(questId) then
                if questState.isComplete then
                    if settings.showTurnIns and type(quest.r) == "table" then
                        local points = {}
                        for i = 1, #quest.r do
                            local marker = quest.r[i]
                            local x = tonumber(marker.x)
                            local y = tonumber(marker.y)
                            if x and y and addon:UiMapIdFromWorldMapAreaId(marker.m) == currentMapId then
                                points[#points + 1] = { x = x, y = y, sourceKind = marker.k }
                            end
                        end
                        local clusters = ClusterQuestMarkerPoints(points, currentMapId)
                        for c = 1, #clusters do
                            local cluster = clusters[c]
                            markers[#markers + 1] = {
                                category = "turnin",
                                questId = questId,
                                questLogIndex = questState.questLogIndex,
                                mapId = currentMapId,
                                x = cluster.x,
                                y = cluster.y,
                                level = questState.level,
                                title = questState.title or quest.t,
                                isTracked = trackedQuestId and trackedQuestId == questId or false,
                                isAutoTracked = trackedIsAuto and trackedQuestId == questId or false,
                                recurrenceType = GetRecurringQuestType(questId),
                                sourceKind = cluster.sourceKind,
                                areaCount = cluster.count,
                            }
                        end
                    end
                elseif settings.showObjectives and type(quest.o) == "table" then
                    local points = {}
                    for i = 1, #quest.o do
                        local marker = quest.o[i]
                        local x = tonumber(marker.x)
                        local y = tonumber(marker.y)
                        if x and y and addon:UiMapIdFromWorldMapAreaId(marker.m) == currentMapId then
                            points[#points + 1] = { x = x, y = y, objectiveIndex = tonumber(marker.i) or 0 }
                        end
                    end
                    local clusters = ClusterQuestMarkerPoints(points, currentMapId)
                    for c = 1, #clusters do
                        local cluster = clusters[c]
                        markers[#markers + 1] = {
                            category = "objective",
                            questId = questId,
                            questLogIndex = questState.questLogIndex,
                            mapId = currentMapId,
                            x = cluster.x,
                            y = cluster.y,
                            level = questState.level,
                            title = questState.title or quest.t,
                            isTracked = trackedQuestId and trackedQuestId == questId or false,
                            isAutoTracked = trackedIsAuto and trackedQuestId == questId or false,
                            recurrenceType = GetRecurringQuestType(questId),
                            objectiveIndex = cluster.objectiveIndex or 0,
                            areaCount = cluster.count,
                        }
                    end
                end
            end
        end
    end

    if settings.showTeleports and mapUtils and type(mapUtils.WorldToMapPosition) == "function"
        and addon.TeleportData and type(addon.TeleportData.GetTeleports) == "function" then
        -- Lazily sync the teleport list the first time the layer is shown.
        if type(addon.TeleportData.EnsureRequested) == "function" then
            addon.TeleportData:EnsureRequested()
        end

        local teleports = addon.TeleportData:GetTeleports()
        if type(teleports) == "table" then
            for i = 1, #teleports do
                local teleport = teleports[i]
                local normX, normY = PlaceWorldPoint(teleport.map, teleport.x, teleport.y, teleport.z)
                if normX and normY then
                    markers[#markers + 1] = {
                        category = "teleport",
                        teleportId = teleport.id,
                        mapId = currentMapId,
                        x = normX,
                        y = normY,
                        title = teleport.name or "Teleport",
                        worldMap = teleport.map,
                        worldX = teleport.x,
                        worldY = teleport.y,
                    }
                end
            end
        end
    end

    -- Server-fed map POIs (MapPOIData). Currently flight masters -- the layer
    -- custom maps without a taxi map rely on to show them at all. Icons and
    -- labels come from MapPOIData.TYPES, shared with the minimap layer
    -- (MapPOIMinimap), so a new POI kind renders in both places at once.
    if settings.showMapPOIs ~= false and mapUtils and type(mapUtils.WorldToMapPosition) == "function"
        and addon.MapPOIData and type(addon.MapPOIData.GetPOIsByType) == "function"
        and type(addon.MapPOIData.GetTypeKeys) == "function" then
        -- Lazily sync the POI list the first time the layer is shown.
        if type(addon.MapPOIData.EnsureRequested) == "function" then
            addon.MapPOIData:EnsureRequested()
        end

        local poiData = addon.MapPOIData
        local typeKeys = poiData:GetTypeKeys()
        for keyIndex = 1, #typeKeys do
            local poiType = typeKeys[keyIndex]
            local typeInfo = poiData:GetTypeInfo(poiType)
            local pois = poiData:GetPOIsByType(poiType)

            if typeInfo and type(pois) == "table" and poiData:IsTypeEnabled(poiType) then
                for i = 1, #pois do
                    local poi = pois[i]
                    local normX, normY = PlaceWorldPoint(poi.map, poi.x, poi.y, poi.z, poi.zone)
                    if normX and normY then
                        -- Flight masters: the faction's colours and name.
                        local side = poiData.GetSideInfo and poiData:GetSideInfo(poi.side)
                        markers[#markers + 1] = {
                            category = "poi",
                            poiType = poiType,
                            poiLabel = side and side.label or typeInfo.label,
                            poiLabelColor = side and side.iconColor,
                            poiIcon = typeInfo.worldIcon,
                            poiTexCoord = typeInfo.texCoord,
                            poiBorderColor = side and side.borderColor or typeInfo.borderColor,
                            poiIconColor = side and side.iconColor or typeInfo.iconColor,
                            mapId = currentMapId,
                            x = normX,
                            y = normY,
                            title = poi.name or typeInfo.label or "Point of Interest",
                            worldMap = poi.map,
                            worldX = poi.x,
                            worldY = poi.y,
                        }
                    end
                end
            end
        end
    end

    table.sort(markers, function(left, right)
        local function Priority(marker)
            if marker.isTracked then
                return 40
            end
            if marker.category == "turnin" then
                return 30
            end
            if marker.category == "teleport" then
                return 15
            end
            if marker.category == "poi" then
                return 12
            end
            if marker.category == "objective" then
                return 20
            end
            return 10
        end

        local leftPriority = Priority(left)
        local rightPriority = Priority(right)
        if leftPriority ~= rightPriority then
            return leftPriority < rightPriority
        end
        if left.questId ~= right.questId then
            return (left.questId or 0) < (right.questId or 0)
        end
        if left.y ~= right.y then
            return (left.y or 0) < (right.y or 0)
        end
        return (left.x or 0) < (right.x or 0)
    end)

    return markers
end

local function GetOverlayParent()
    return WorldMapButton or WorldMapDetailFrame or nil
end

local function HideUnusedButtons(startIndex)
    for index = startIndex, #state.buttons do
        local button = state.buttons[index]
        if button then
            button.questMarkerData = nil
            button:Hide()
        end
    end
end

local function GetNavigationModule()
    return addon and type(addon.GetModule) == "function" and addon:GetModule("Navigation") or nil
end

local function CanSetWaypoint()
    local navigation = GetNavigationModule()
    return navigation and type(navigation.SetManualWaypoint) == "function"
end

local function GetMarkerKindLabel(marker)
    if marker.category == "start" then
        return "Quest start"
    end
    if marker.category == "turnin" then
        return "Turn-in"
    end
    if marker.category == "objective" then
        return string.format("Objective %d", (tonumber(marker.objectiveIndex) or 0) + 1)
    end
    if marker.category == "teleport" then
        return "Teleport"
    end
    if marker.category == "poi" then
        return marker.poiLabel or "Point of Interest"
    end
    return "Quest"
end

local function OnMarkerEnter(self)
    local marker = self.questMarkerData
    if not marker or not GameTooltip then
        return
    end

    GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
    GameTooltip:ClearLines()
    GameTooltip:AddLine(FormatQuestLabel(marker.title, marker.level), 1.0, 0.84, 0.22)
    local kindColor = marker.poiLabelColor
    if kindColor then
        GameTooltip:AddLine(GetMarkerKindLabel(marker), kindColor[1], kindColor[2], kindColor[3])
    else
        GameTooltip:AddLine(GetMarkerKindLabel(marker), 0.88, 0.88, 0.88)
    end

    if tonumber(marker.areaCount) and marker.areaCount > 1 then
        GameTooltip:AddLine(string.format("Area of %d locations", marker.areaCount), 0.66, 0.78, 0.66)
    end

    if marker.recurrenceType == "daily" then
        GameTooltip:AddLine("Recurring: Daily", 0.50, 0.78, 1.0)
    elseif marker.recurrenceType == "weekly" then
        GameTooltip:AddLine("Recurring: Weekly", 0.50, 0.78, 1.0)
    end

    if marker.isTracked then
        if marker.isAutoTracked then
            GameTooltip:AddLine("Auto-followed by Navigation (nearest quest)", 0.85, 0.80, 0.62)
        else
            GameTooltip:AddLine("Currently followed by Navigation", 1.0, 0.90, 0.42)
        end
    end

    if marker.questLogIndex then
        GameTooltip:AddLine("Left-click: follow quest", 0.72, 0.90, 1.0)
        if CanSetWaypoint() then
            GameTooltip:AddLine("Shift-click: set waypoint here", 0.72, 0.90, 1.0)
        end
    elseif CanSetWaypoint() then
        GameTooltip:AddLine("Left-click: set waypoint here", 0.72, 0.90, 1.0)
    end

    GameTooltip:Show()
end

local function OnMarkerLeave()
    if GameTooltip then
        GameTooltip:Hide()
    end
end

local function SelectQuestMarker(marker)
    if not marker then
        return
    end

    local navigation = GetNavigationModule()
    if not navigation then
        return
    end

    if marker.questLogIndex and type(navigation.SetFollowQuestByLogIndex) == "function" then
        local ok = navigation:SetFollowQuestByLogIndex(marker.questLogIndex, false)
        if ok ~= false and type(QuestLog_SetSelection) == "function" then
            pcall(QuestLog_SetSelection, marker.questLogIndex)
        end
        QueueRefresh(0)
        return
    end

    if type(navigation.SetManualWaypoint) == "function" then
        navigation:SetManualWaypoint(marker.x, marker.y, marker.mapId, marker.title)
    end
end

local function OnMarkerClick(self)
    local marker = self.questMarkerData
    if not marker then
        return
    end

    local navigation = GetNavigationModule()
    if not navigation then
        return
    end

    if IsShiftKeyDown() and type(navigation.SetManualWaypoint) == "function" then
        navigation:SetManualWaypoint(marker.x, marker.y, marker.mapId, marker.title)
        return
    end

    SelectQuestMarker(marker)
end

local function EnsureOverlay()
    local parent = GetOverlayParent()
    if not parent then
        return nil
    end

    if state.overlay and state.overlay:GetParent() ~= parent then
        state.overlay:SetParent(parent)
        state.overlay:ClearAllPoints()
        state.overlay:SetAllPoints(parent)
    end

    if state.overlay then
        return state.overlay
    end

    local overlay = CreateFrame("Frame", nil, parent)
    overlay:SetAllPoints(parent)
    overlay:SetFrameStrata(parent:GetFrameStrata())
    overlay:SetFrameLevel((parent.GetFrameLevel and parent:GetFrameLevel() or 1) + 8)
    overlay:EnableMouse(false)
    overlay:SetScript("OnSizeChanged", function()
        QueueRefresh(0)
    end)

    state.overlay = overlay
    return overlay
end

local function EnsureButton(index)
    local button = state.buttons[index]
    if button then
        return button
    end

    local overlay = EnsureOverlay()
    if not overlay then
        return nil
    end

    button = CreateFrame("Button", nil, overlay)
    button:RegisterForClicks("LeftButtonUp")
    button:SetFrameStrata(overlay:GetFrameStrata())
    button:SetScript("OnEnter", OnMarkerEnter)
    button:SetScript("OnLeave", OnMarkerLeave)
    button:SetScript("OnClick", OnMarkerClick)

    if type(button.SetBackdrop) == "function" then
        button:SetBackdrop({
            bgFile = LEATHER_TEXTURE,
            edgeFile = "Interface\\Buttons\\WHITE8x8",
            tile = true,
            tileSize = 32,
            edgeSize = 1,
            insets = { left = 1, right = 1, top = 1, bottom = 1 },
        })
    end

    local shade = button:CreateTexture(nil, "BACKGROUND")
    shade:SetAllPoints(button)
    shade:SetTexture("Interface\\Buttons\\WHITE8x8")
    shade:SetVertexColor(0.06, 0.04, 0.02, 0.70)
    button.shade = shade

    local glow = button:CreateTexture(nil, "ARTWORK")
    glow:SetAllPoints(button)
    glow:SetTexture(GLOW_TEXTURE)
    glow:SetBlendMode("ADD")
    glow:SetAlpha(0)
    button.glow = glow

    local icon = button:CreateTexture(nil, "OVERLAY")
    icon:SetPoint("TOPLEFT", button, "TOPLEFT", 2, -2)
    icon:SetPoint("BOTTOMRIGHT", button, "BOTTOMRIGHT", -2, 2)
    button.icon = icon

    state.buttons[index] = button
    return button
end

local function ApplyMarkerStyle(button, marker, drawIndex)
    if not button or not marker then
        return
    end

    local recurrenceType = marker.recurrenceType
    -- Idle auto-follow keeps the plain category styling: the gold border,
    -- glow and size bump mean "the player followed this quest".
    local isTracked = marker.isTracked == true and marker.isAutoTracked ~= true
    local baseSize = marker.category == "objective" and 15 or 20
    if marker.category == "teleport" or marker.category == "poi" then
        baseSize = 16
    end
    if isTracked then
        baseSize = baseSize + 4
    end

    button:SetSize(baseSize, baseSize)
    button:SetFrameLevel((state.overlay and state.overlay:GetFrameLevel() or button:GetFrameLevel()) + drawIndex)

    local borderR, borderG, borderB, borderA = 0.36, 0.25, 0.10, 0.40
    local iconR, iconG, iconB, iconA = 1.0, 1.0, 1.0, 1.0
    local glowAlpha = 0
    local texture = AVAILABLE_ICON_TEXTURE

    if marker.category == "turnin" then
        texture = recurrenceType == "daily" and DAILY_ACTIVE_ICON_TEXTURE or ACTIVE_ICON_TEXTURE
        borderR, borderG, borderB, borderA = 0.42, 0.66, 0.28, 0.60
        iconR, iconG, iconB, iconA = 0.98, 0.98, 0.88, 1.0
    elseif marker.category == "objective" then
        texture = OBJECTIVE_ICON_TEXTURE
        borderR, borderG, borderB, borderA = 0.76, 0.56, 0.16, 0.60
        iconR, iconG, iconB, iconA = 0.98, 0.84, 0.30, 1.0
    elseif marker.category == "teleport" then
        texture = TELEPORT_ICON_TEXTURE
        borderR, borderG, borderB, borderA = 0.55, 0.35, 0.85, 0.62
        iconR, iconG, iconB, iconA = 0.82, 0.72, 1.0, 1.0
    elseif marker.category == "poi" then
        texture = marker.poiIcon or FLIGHTMASTER_ICON_TEXTURE
        local border = marker.poiBorderColor
        if type(border) == "table" then
            borderR, borderG, borderB, borderA = border[1], border[2], border[3], border[4]
        else
            borderR, borderG, borderB, borderA = 0.24, 0.62, 0.28, 0.62
        end
        local iconColor = marker.poiIconColor
        if type(iconColor) == "table" then
            iconR, iconG, iconB, iconA = iconColor[1], iconColor[2], iconColor[3], iconColor[4]
        else
            iconR, iconG, iconB, iconA = 1.0, 1.0, 1.0, 1.0
        end
    elseif recurrenceType == "daily" then
        texture = DAILY_ICON_TEXTURE
        borderR, borderG, borderB, borderA = 0.26, 0.48, 0.78, 0.58
        iconR, iconG, iconB, iconA = 0.72, 0.88, 1.0, 1.0
    end

    if isTracked then
        glowAlpha = 0.78
        borderR, borderG, borderB, borderA = 1.0, 0.82, 0.28, 0.84
        if marker.category == "objective" then
            iconR, iconG, iconB = 1.0, 0.90, 0.44
        end
    end

    if type(button.SetBackdropColor) == "function" then
        button:SetBackdropColor(0.05, 0.04, 0.02, 0.82)
    end
    if type(button.SetBackdropBorderColor) == "function" then
        button:SetBackdropBorderColor(borderR, borderG, borderB, borderA)
    end

    button.glow:SetAlpha(glowAlpha)
    button.icon:SetTexture(texture)
    button.icon:SetVertexColor(iconR, iconG, iconB, iconA)

    -- Trim the border off Interface\Icons art (POI types opt in via texCoord).
    local texCoord = marker.poiTexCoord
    if type(texCoord) == "table" then
        button.icon:SetTexCoord(texCoord[1] or 0, texCoord[2] or 1, texCoord[3] or 0, texCoord[4] or 1)
    else
        button.icon:SetTexCoord(0, 1, 0, 1)
    end
end

local function PositionButton(button, marker)
    local overlay = state.overlay
    if not button or not overlay or not marker then
        return
    end

    local width = overlay:GetWidth()
    local height = overlay:GetHeight()
    if not width or width <= 0 or not height or height <= 0 then
        button:Hide()
        return
    end

    button:ClearAllPoints()
    button:SetPoint("CENTER", overlay, "TOPLEFT", marker.x * width, -(marker.y * height))
end

local function InstallHooks()
    if state.hooksInstalled then
        return
    end

    local function RequestRefresh()
        QueueRefresh(0)
        QueueRefresh(0.06)
    end

    state.worldMapRefreshListener = RequestRefresh
    if type(addon.RegisterWorldMapRefreshListener) == "function" then
        addon:RegisterWorldMapRefreshListener("QuestMapPinsWorldMap", RequestRefresh)
    end

    if WorldMapFrame and type(WorldMapFrame.HookScript) == "function" then
        WorldMapFrame:HookScript("OnHide", function()
            if state.overlay then
                state.overlay:Hide()
            end
            HideUnusedButtons(1)
        end)
    end

    if type(GetQuestReward) == "function" then
        hooksecurefunc("GetQuestReward", function()
            state.completedStale = true
        end)
    end

    state.hooksInstalled = true
end

function QuestMapPins:Refresh()
    local settings = GetSettings()
    if not settings.enabled then
        if state.overlay then
            state.overlay:Hide()
        end
        HideUnusedButtons(1)
        return
    end

    if not WorldMapFrame or not WorldMapFrame.IsShown or not WorldMapFrame:IsShown() then
        if state.overlay then
            state.overlay:Hide()
        end
        HideUnusedButtons(1)
        return
    end

    local currentMapId = GetDisplayedWorldMapId()
    if not currentMapId then
        if state.overlay then
            state.overlay:Hide()
        end
        HideUnusedButtons(1)
        return
    end

    -- A dungeon floor drawn over a terrain map (DefaultDungeonFloor -1, e.g. the temple levels of the Isles of
    -- Giants map) keeps the zone's map id, but its art has its own DungeonMap rectangle: markers normalized to the
    -- zone would land on the wrong spots.
    if type(DungeonUsesTerrainMap) == "function" and DungeonUsesTerrainMap()
        and type(GetCurrentMapDungeonLevel) == "function" and (GetCurrentMapDungeonLevel() or 0) > 1 then
        if state.overlay then
            state.overlay:Hide()
        end
        HideUnusedButtons(1)
        return
    end

    local markers = GetVisibleMarkers(currentMapId)
    if #markers == 0 then
        if state.overlay then
            state.overlay:Hide()
        end
        HideUnusedButtons(1)
        return
    end

    local overlay = EnsureOverlay()
    if not overlay then
        return
    end
    overlay:Show()

    for index = 1, #markers do
        local marker = markers[index]
        local button = EnsureButton(index)
        if button and marker.x and marker.y then
            marker.mapId = currentMapId
            button.questMarkerData = marker
            ApplyMarkerStyle(button, marker, index)
            PositionButton(button, marker)
            button:Show()
        end
    end

    HideUnusedButtons(#markers + 1)
end

function QuestMapPins.OnInitialize()
    addon:RegisterSettingsKeywords("QuestMapPins", {
        "questie",
        "quest map",
        "world map",
        "quest markers",
        "quest starts",
        "kill markers",
        "turn in",
        "flight master",
        "taxi",
    })
end

function QuestMapPins.OnEnable()
    InstallHooks()

    if state.worldMapRefreshListener and type(addon.RegisterWorldMapRefreshListener) == "function" then
        addon:RegisterWorldMapRefreshListener("QuestMapPinsWorldMap", state.worldMapRefreshListener)
    end

    if not state.eventFrame then
        state.eventFrame = CreateFrame("Frame")
        state.eventFrame:SetScript("OnEvent", function(_, event)
            if event == "QUEST_QUERY_COMPLETE" then
                OnCompletedQuests()
            end
            -- Opening the map refreshes the pins, so a closed map needs nothing.
            if WorldMapFrame and WorldMapFrame:IsShown() then
                QueueRefresh(0.05)
            end
        end)
    end

    state.eventFrame:UnregisterAllEvents()
    state.eventFrame:RegisterEvent("PLAYER_ENTERING_WORLD")
    state.eventFrame:RegisterEvent("QUEST_LOG_UPDATE")
    state.eventFrame:RegisterEvent("QUEST_WATCH_UPDATE")
    state.eventFrame:RegisterEvent("QUEST_QUERY_COMPLETE")
    state.eventFrame:RegisterEvent("SUPER_TRACKING_CHANGED")

    QueueRefresh(0)
end

function QuestMapPins.OnDisable()
    if type(addon.UnregisterWorldMapRefreshListener) == "function" then
        addon:UnregisterWorldMapRefreshListener("QuestMapPinsWorldMap")
    end

    if state.eventFrame then
        state.eventFrame:UnregisterAllEvents()
    end
    if state.overlay then
        state.overlay:Hide()
    end
    HideUnusedButtons(1)
end

function QuestMapPins.CreateSettings(parent)
    local settings = GetSettings()

    local title = parent:CreateFontString(nil, "ARTWORK", "GameFontNormalLarge")
    title:SetPoint("TOPLEFT", 16, -16)
    title:SetText("Quest Map")

    local desc = parent:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    desc:SetPoint("TOPLEFT", title, "BOTTOMLEFT", 0, -8)
    desc:SetWidth(460)
    desc:SetJustifyH("LEFT")
    desc:SetText("Questie-style world-map pins for available quest starts plus active objective and turn-in markers, reusing DC-QOS Navigation for follow and waypoint clicks.")

    local yOffset = -76

    local enabledCb = addon:CreateCheckbox(parent)
    enabledCb:SetPoint("TOPLEFT", 16, yOffset)
    enabledCb.Text:SetText("Enable Questie-style world-map pins")
    enabledCb:SetChecked(settings.enabled ~= false)
    enabledCb:SetScript("OnClick", function(self)
        addon:SetSetting("questMapPins.enabled", self:GetChecked())
        QueueRefresh(0)
    end)
    yOffset = yOffset - 28

    local availableCb = addon:CreateCheckbox(parent)
    availableCb:SetPoint("TOPLEFT", 16, yOffset)
    availableCb.Text:SetText("Show available quest starts on the current map")
    availableCb:SetChecked(settings.showAvailable ~= false)
    availableCb:SetScript("OnClick", function(self)
        addon:SetSetting("questMapPins.showAvailable", self:GetChecked())
        QueueRefresh(0)
    end)
    yOffset = yOffset - 28

    local trivialCb = addon:CreateCheckbox(parent)
    trivialCb:SetPoint("TOPLEFT", 16, yOffset)
    trivialCb.Text:SetText("Hide trivial available starts")
    trivialCb:SetChecked(settings.hideTrivialStarts ~= false)
    trivialCb:SetScript("OnClick", function(self)
        addon:SetSetting("questMapPins.hideTrivialStarts", self:GetChecked())
        QueueRefresh(0)
    end)
    yOffset = yOffset - 28

    local objectivesCb = addon:CreateCheckbox(parent)
    objectivesCb:SetPoint("TOPLEFT", 16, yOffset)
    objectivesCb.Text:SetText("Show active quest objective markers")
    objectivesCb:SetChecked(settings.showObjectives ~= false)
    objectivesCb:SetScript("OnClick", function(self)
        addon:SetSetting("questMapPins.showObjectives", self:GetChecked())
        QueueRefresh(0)
    end)
    yOffset = yOffset - 28

    local turnInCb = addon:CreateCheckbox(parent)
    turnInCb:SetPoint("TOPLEFT", 16, yOffset)
    turnInCb.Text:SetText("Show turn-in markers for completed active quests")
    turnInCb:SetChecked(settings.showTurnIns ~= false)
    turnInCb:SetScript("OnClick", function(self)
        addon:SetSetting("questMapPins.showTurnIns", self:GetChecked())
        QueueRefresh(0)
    end)
    yOffset = yOffset - 28

    local teleportCb = addon:CreateCheckbox(parent)
    teleportCb:SetPoint("TOPLEFT", 16, yOffset)
    teleportCb.Text:SetText("Show teleport / travel destinations on the map")
    teleportCb:SetChecked(settings.showTeleports == true)
    teleportCb:SetScript("OnClick", function(self)
        addon:SetSetting("questMapPins.showTeleports", self:GetChecked())
        if self:GetChecked() and addon.TeleportData
            and type(addon.TeleportData.EnsureRequested) == "function" then
            addon.TeleportData:EnsureRequested()
        end
        QueueRefresh(0)
    end)
    yOffset = yOffset - 28

    local flightCb = addon:CreateCheckbox(parent)
    flightCb:SetPoint("TOPLEFT", 16, yOffset)
    flightCb.Text:SetText("Show flight masters on the world map")
    flightCb:SetChecked(settings.showMapPOIs ~= false)
    flightCb:SetScript("OnClick", function(self)
        addon:SetSetting("questMapPins.showMapPOIs", self:GetChecked())
        if self:GetChecked() and addon.MapPOIData
            and type(addon.MapPOIData.EnsureRequested) == "function" then
            addon.MapPOIData:EnsureRequested()
        end
        QueueRefresh(0)
    end)

    return yOffset - 50
end

addon:RegisterModule("QuestMapPins", QuestMapPins)