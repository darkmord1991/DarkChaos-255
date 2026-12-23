-- ============================================================
-- DC-QoS: Quest Frames Module
-- ============================================================
-- Retail-inspired quest frame styling and follow controls for
-- the DarkChaos 3.3.5-compatible client.
-- ============================================================

local addon = DCQOS
local questTrackingUtils = type(addon.GetQuestTrackingUtils) == "function" and addon:GetQuestTrackingUtils() or nil

local QuestFrames = {
    displayName = "QuestFrames",
    settingKey = "questFrames",
    icon = "Interface\\Icons\\INV_Misc_Note_01",
    defaults = {
        questFrames = {
            enabled = true,
            retailSkin = true,
            showQuestIds = true,
            showQuestLevels = true,
            showFollowButton = true,
            decorateRewards = true,
            accentTrackedQuest = true,
        },
    },
}

local ASSET_ROOT = "Interface\\AddOns\\DC-QOS\\Textures\\QuestFrame\\"
local QUEST_BACKGROUND_TEXTURE = ASSET_ROOT .. "questbookbg"
local QUEST_LOG_BACKGROUND_TEXTURE = ASSET_ROOT .. "questlogbackground"
local QUEST_LOG_FRAME_TEXTURE = ASSET_ROOT .. "questlogframe"
local QUEST_LOG_DUAL_LEFT_TEXTURE = ASSET_ROOT .. "ui-questlogdualpane-left"
local QUEST_LOG_DUAL_RIGHT_TEXTURE = ASSET_ROOT .. "ui-questlogdualpane-right"
local QUEST_LOG_TOPLEFT_TEXTURE = ASSET_ROOT .. "ui-questlog-topleft"
local QUEST_LOG_TOPRIGHT_TEXTURE = ASSET_ROOT .. "ui-questlog-topright"
local QUEST_LOG_BOTTOMLEFT_TEXTURE = ASSET_ROOT .. "ui-questlog-botleft"
local QUEST_LOG_BOTTOMRIGHT_TEXTURE = ASSET_ROOT .. "ui-questlog-botright"
local QUEST_DIVIDER_TEXTURE = ASSET_ROOT .. "ui-horizontalbreak"
local QUEST_PORTRAIT_TEXTURE = ASSET_ROOT .. "questportrait"
local QUEST_DETAILS_TOPLEFT_TEXTURE = ASSET_ROOT .. "ui-questdetails-topleft"
local QUEST_DETAILS_TOPRIGHT_TEXTURE = ASSET_ROOT .. "ui-questdetails-topright"
local QUEST_DETAILS_BOTTOMLEFT_TEXTURE = ASSET_ROOT .. "ui-questdetails-botleft-buttons"
local QUEST_DETAILS_BOTTOMRIGHT_TEXTURE = ASSET_ROOT .. "ui-questdetails-botright-buttons"
local QUEST_GREETING_TOPLEFT_TEXTURE = ASSET_ROOT .. "ui-questgreeting-topleft"
local QUEST_GREETING_TOPRIGHT_TEXTURE = ASSET_ROOT .. "ui-questgreeting-topright"
local QUEST_GREETING_BOTTOMLEFT_TEXTURE = ASSET_ROOT .. "ui-questgreeting-botleft"
local QUEST_GREETING_BOTTOMRIGHT_TEXTURE = ASSET_ROOT .. "ui-questgreeting-botright"
local QUEST_ITEM_HIGHLIGHT_TEXTURE = ASSET_ROOT .. "ui-questitemhighlight"
local QUEST_TITLE_HIGHLIGHT_TEXTURE = ASSET_ROOT .. "ui-questtitlehighlight"
local QUEST_AVAILABLE_ICON_TEXTURE = ASSET_ROOT .. "availablequesticon"
local QUEST_ACTIVE_ICON_TEXTURE = ASSET_ROOT .. "activequesticon"
local QUEST_DAILY_ICON_TEXTURE = ASSET_ROOT .. "dailyquesticon"
local QUEST_DAILY_ACTIVE_ICON_TEXTURE = ASSET_ROOT .. "dailyactivequesticon"
local QUEST_INCOMPLETE_ICON_TEXTURE = ASSET_ROOT .. "incompletequesticon"

local HEADER_LAYOUT = {
    QuestFrame = { left = 80, right = -54, top = -18 },
    GreetingFrame = { left = 26, right = -48, top = -16 },
    QuestLogDetailFrame = { left = 24, right = -48, top = -16 },
}

local ROOT_FRAME_NAMES = {
    "QuestFrame",
    "GreetingFrame",
    "QuestLogDetailFrame",
}

local TITLE_TEXT_NAMES = {
    "QuestInfoTitleHeader",
    "QuestProgressTitleText",
}

local BODY_TEXT_NAMES = {
    "QuestInfoDescriptionText",
    "QuestInfoObjectivesText",
    "QuestInfoRewardText",
    "QuestInfoItemChooseText",
    "QuestInfoItemReceiveText",
    "QuestInfoSpellLearnText",
    "QuestInfoXPFrameReceiveText",
    "QuestInfoHonorFrameReceiveText",
    "QuestInfoArenaPointsFrameReceiveText",
    "QuestInfoTalentFrameReceiveText",
    "QuestInfoPlayerTitleFrameReceiveText",
    "QuestInfoReputationText",
    "QuestProgressText",
    "QuestRewardText",
    "GreetingText",
}

local SECTION_TEXT_NAMES = {
    "QuestInfoDescriptionHeader",
    "QuestInfoObjectivesHeader",
    "QuestInfoRewardsHeader",
    "QuestProgressRequiredItemsText",
    "CurrentQuestsText",
    "AvailableQuestsText",
}

local ACTION_BUTTON_NAMES = {
    "QuestFrameAcceptButton",
    "QuestFrameDeclineButton",
    "QuestFrameCompleteButton",
    "QuestFrameCompleteQuestButton",
    "QuestFrameGoodbyeButton",
    "QuestFrameCancelButton",
    "QuestRewardCancelButton",
}

local ITEM_BUTTON_GROUPS = {
    { prefix = "QuestInfoItem", count = 15 },
    { prefix = "QuestRewardItem", count = 15 },
    { prefix = "QuestProgressItem", count = 6 },
}

local SHARED_ITEM_HIGHLIGHT_NAMES = {
    "QuestInfoItemHighlight",
    "QuestRewardItemHighlight",
}

local MOVABLE_FRAME_LAYOUTS = {
    QuestLogFrame = { left = 48, right = -94, top = -4, height = 28 },
    QuestFrame = { left = 72, right = -56, top = -6, height = 28 },
    GreetingFrame = { left = 28, right = -48, top = -6, height = 24 },
    QuestLogDetailFrame = { left = 26, right = -48, top = -6, height = 24 },
}

local state = {
    eventFrame = nil,
    refreshQueued = {},
    hooksInstalled = false,
    worldMapHooksInstalled = false,
    worldMapRefreshListener = nil,
    lastWorldMapRefreshRequestAt = 0,
    movableHandles = {},
    questRegionLookup = nil,
    worldMapHoverQuestId = nil,
}

local ApplyFontStyle
local GetSelectedWorldMapQuestFrame

local function GetSettings()
    return addon.settings and addon.settings.questFrames or addon.defaults.questFrames
end

local function UseModernQuestWindowCompatibility()
    return type(addon.IsModernQuestWindowActive) == "function"
        and addon:IsModernQuestWindowActive()
end

local function IsShownWithText(region)
    if not region or type(region.IsShown) ~= "function" or not region:IsShown() then
        return false
    end

    local text = type(region.GetText) == "function" and region:GetText() or nil
    return type(text) == "string" and text ~= ""
end

local function IsShownFrame(frame)
    return frame and type(frame.IsShown) == "function" and frame:IsShown()
end

local function ShouldPreferStockQuestChrome(frame)
    if not frame then
        return false
    end

    local frameName = frame.GetName and frame:GetName() or nil
    if frameName == "QuestFrame" then
        if IsShownFrame(QuestFrameGreetingPanel) then
            return IsShownWithText(GreetingText)
        end

        if IsShownFrame(QuestFrameDetailPanel)
            or IsShownFrame(QuestFrameProgressPanel)
            or IsShownFrame(QuestFrameRewardPanel) then
            return IsShownWithText(QuestInfoTitleHeader)
                or IsShownWithText(QuestProgressTitleText)
        end

        return false
    end

    if frameName == "GreetingFrame" then
        return IsShownWithText(GreetingText)
    end

    if frameName == "QuestLogDetailFrame" then
        return IsShownWithText(QuestInfoTitleHeader)
    end

    return false
end

local function SetFrameShown(frame, shown)
    if not frame then
        return
    end

    if shown then
        frame:Show()
    else
        frame:Hide()
    end
end

local function QueueRefresh(delaySeconds)
    local key = tostring(delaySeconds or 0)
    if state.refreshQueued[key] then
        return
    end

    state.refreshQueued[key] = true
    addon:DelayedCall(delaySeconds or 0, function()
        state.refreshQueued[key] = nil
        QuestFrames:Refresh()
    end)
end

local function SetWorldMapHoverQuestId(questId)
    questId = tonumber(questId)
    if not questId or questId <= 0 then
        questId = nil
    end

    if state.worldMapHoverQuestId == questId then
        return
    end

    state.worldMapHoverQuestId = questId
    QueueRefresh(0)
end

local function ParseItemIdFromLink(link)
    if type(link) ~= "string" then
        return nil
    end

    local itemId = tonumber(link:match("item:(%d+):"))
    if itemId and itemId > 0 then
        return itemId
    end

    itemId = tonumber(link:match("item:(%d+)"))
    if itemId and itemId > 0 then
        return itemId
    end

    return nil
end

local function NormalizeItemTexturePath(texturePath)
    if type(texturePath) ~= "string" then
        return nil
    end

    texturePath = texturePath:gsub("^%s+", ""):gsub("%s+$", "")
    if texturePath == "" then
        return nil
    end

    return texturePath
end

local function IsPlaceholderItemTexture(texturePath)
    texturePath = NormalizeItemTexturePath(texturePath)
    if not texturePath then
        return true
    end

    local lowered = string.lower(texturePath)
    return lowered:find("quickslot", 1, true)
        or lowered:find("emptyslot", 1, true)
        or lowered:find("ui%-empty", 1, true)
end

local function StripQuestLevelPrefix(text)
    if type(text) ~= "string" then
        return text
    end

    return (text:gsub("^%[%d+%]%s*", ""))
end

local function BuildQuestDisplayTitle(title, level)
    title = StripQuestLevelPrefix(title or "")
    if title == "" then
        return title
    end

    if GetSettings().showQuestLevels and level and level > 0 then
        return string.format("[%d] %s", level, title)
    end

    return title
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

local function GetRecurringQuestFlags(questId, title, stockIsDaily)
    local recurrenceType = GetRecurringQuestType(questId, title)
    if not recurrenceType and stockIsDaily then
        recurrenceType = "daily"
    end

    local isWeekly = recurrenceType == "weekly"
    local isRecurring = recurrenceType == "daily" or isWeekly
    local isDaily = stockIsDaily or isRecurring

    return recurrenceType, isRecurring, isDaily, isWeekly
end

local GetQuestIdFromLogIndex = questTrackingUtils and questTrackingUtils.GetQuestIdFromLogIndex or function()
    return nil
end

local function BuildQuestRegionLookup()
    if state.questRegionLookup then
        return state.questRegionLookup
    end

    local lookup = {}
    if type(GetNumQuestLogEntries) ~= "function" or type(GetQuestLogTitle) ~= "function" then
        state.questRegionLookup = lookup
        return lookup
    end

    local currentRegion
    local regionOrder = 0
    local regionQuestOrder = 0
    local numEntries = GetNumQuestLogEntries() or 0

    for questLogIndex = 1, numEntries do
        local title, _, _, _, isHeader = GetQuestLogTitle(questLogIndex)
        if title then
            if isHeader then
                currentRegion = title
                regionOrder = regionOrder + 1
                regionQuestOrder = 0
            else
                regionQuestOrder = regionQuestOrder + 1
                lookup[questLogIndex] = {
                    regionName = currentRegion,
                    regionOrder = regionOrder > 0 and regionOrder or questLogIndex,
                    regionQuestOrder = regionQuestOrder,
                }
            end
        end
    end

    state.questRegionLookup = lookup
    return lookup
end

local function GetQuestRegionInfo(questLogIndex)
    questLogIndex = tonumber(questLogIndex)
    if not questLogIndex or questLogIndex <= 0 then
        return nil
    end

    return BuildQuestRegionLookup()[questLogIndex]
end

local function GetQuestLogInfo(questLogIndex)
    questLogIndex = tonumber(questLogIndex)
    if not questLogIndex or questLogIndex <= 0 or type(GetQuestLogTitle) ~= "function" then
        return nil
    end

    local title, level, tag, suggestedGroup, isHeader, isCollapsed, isComplete, frequency, questIdFromApi = GetQuestLogTitle(questLogIndex)
    if not title or isHeader then
        return nil
    end

    local questId = tonumber(questIdFromApi)
    if not questId or questId <= 0 then
        questId = GetQuestIdFromLogIndex(questLogIndex)
    end

    local regionInfo = GetQuestRegionInfo(questLogIndex)

    local stockIsDaily = (frequency == true or frequency == 1)
    local recurrenceType, isRecurring, isDaily, isWeekly = GetRecurringQuestFlags(questId, title, stockIsDaily)

    return {
        questLogIndex = questLogIndex,
        title = title,
        level = tonumber(level),
        tag = tag,
        suggestedGroup = tonumber(suggestedGroup),
        isComplete = (isComplete == true or isComplete == 1),
        isDaily = isDaily,
        isWeekly = isWeekly,
        isRecurring = isRecurring,
        recurrenceType = recurrenceType,
        questId = questId,
        regionName = regionInfo and regionInfo.regionName or nil,
        regionOrder = regionInfo and regionInfo.regionOrder or questLogIndex,
        regionQuestOrder = regionInfo and regionInfo.regionQuestOrder or questLogIndex,
    }
end

-- Rows under a collapsed header come after the ones GetNumQuestLogEntries counts
-- first, so the search goes on for as many rows as there are quests.
local function GetQuestLogScanEnd()
    if type(GetNumQuestLogEntries) ~= "function" then
        return 0
    end
    local shown, quests = GetNumQuestLogEntries()
    return (tonumber(shown) or 0) + (tonumber(quests) or 0)
end

local function GetQuestIdOfLogRow(questLogIndex)
    local title, _, _, _, isHeader, _, _, _, questId = GetQuestLogTitle(questLogIndex)
    if not title or isHeader then
        return nil
    end

    questId = tonumber(questId)
    if not questId or questId <= 0 then
        questId = GetQuestIdFromLogIndex(questLogIndex)
    end
    return questId
end

local function FindQuestLogIndexByQuestId(questId)
    questId = tonumber(questId)
    if not questId or questId <= 0 then
        return nil
    end

    for questLogIndex = 1, GetQuestLogScanEnd() do
        if GetQuestIdOfLogRow(questLogIndex) == questId then
            return questLogIndex, GetQuestLogInfo(questLogIndex)
        end
    end

    return nil
end

local function BuildQuestLogIndexLookup()
    local lookup = {}
    for questLogIndex = 1, GetQuestLogScanEnd() do
        local questId = GetQuestIdOfLogRow(questLogIndex)
        if questId and not lookup[questId] then
            lookup[questId] = questLogIndex
        end
    end
    return lookup
end

local function FindQuestLogInfoByTitle(title)
    title = StripQuestLevelPrefix(title)
    if type(title) ~= "string" or title == "" or type(GetNumQuestLogEntries) ~= "function" then
        return nil
    end

    local numEntries = GetNumQuestLogEntries() or 0
    for questLogIndex = 1, numEntries do
        local info = GetQuestLogInfo(questLogIndex)
        if info and StripQuestLevelPrefix(info.title) == title then
            return questLogIndex, info
        end
    end

    return nil
end

local GetSuperTrackedQuestId = questTrackingUtils and questTrackingUtils.GetSuperTrackedQuestId or function()
    return nil
end

local function DecorateQuestTitle(title, questId)
    if type(title) ~= "string" or title == "" then
        return title
    end

    if type(QuestUtils_DecorateQuestText) == "function" and questId and questId > 0 then
        local ok, decorated = pcall(QuestUtils_DecorateQuestText, questId, title, true)
        if ok and type(decorated) == "string" and decorated ~= "" then
            return decorated
        end
    end

    return title
end

local function BuildGreetingStatus()
    local parts = {}
    if type(GetNumActiveQuests) == "function" then
        table.insert(parts, string.format("%d Active", GetNumActiveQuests() or 0))
    end
    if type(GetNumAvailableQuests) == "function" then
        table.insert(parts, string.format("%d Available", GetNumAvailableQuests() or 0))
    end

    return table.concat(parts, "  |  ")
end

local function GetQuestDetailTextColors(isTracked, isComplete)
    local titleR, titleG, titleB = 0.93, 0.78, 0.24
    local sectionR, sectionG, sectionB = 0.74, 0.56, 0.18
    local bodyR, bodyG, bodyB = 0.26, 0.17, 0.08
    local objectiveR, objectiveG, objectiveB = 0.31, 0.21, 0.10

    if isTracked then
        titleR, titleG, titleB = 0.98, 0.84, 0.30
        sectionR, sectionG, sectionB = 0.80, 0.61, 0.20
    elseif isComplete then
        titleR, titleG, titleB = 0.37, 0.52, 0.23
        sectionR, sectionG, sectionB = 0.42, 0.51, 0.24
        objectiveR, objectiveG, objectiveB = 0.30, 0.39, 0.18
    end

    return titleR, titleG, titleB,
        sectionR, sectionG, sectionB,
        bodyR, bodyG, bodyB,
        objectiveR, objectiveG, objectiveB
end

local function GetQuestFrameContext(ownerFrame)
    local isGreeting = false
    if QuestFrameGreetingPanel and QuestFrameGreetingPanel.IsShown and QuestFrameGreetingPanel:IsShown() then
        isGreeting = true
    elseif GreetingFrame and GreetingFrame.IsShown and GreetingFrame:IsShown() then
        isGreeting = true
    end

    if isGreeting then
        local npcName = type(UnitName) == "function" and UnitName("questnpc") or nil
        if not npcName or npcName == "" then
            npcName = QUESTS_LABEL or "Quests"
        end

        return {
            ownerFrame = ownerFrame,
            title = npcName,
            meta = BuildGreetingStatus(),
            showFollow = false,
            isGreeting = true,
        }
    end

    local title = type(GetTitleText) == "function" and GetTitleText() or nil
    local questId = type(GetQuestID) == "function" and tonumber(GetQuestID()) or nil
    local questLogIndex
    local info

    if questId and questId > 0 then
        questLogIndex, info = FindQuestLogIndexByQuestId(questId)
    end

    if info then
        title = info.title or title
    elseif title and type(GetQuestLogSelection) == "function" then
        local selectedIndex = tonumber(GetQuestLogSelection())
        if selectedIndex and selectedIndex > 0 then
            local selectedInfo = GetQuestLogInfo(selectedIndex)
            if selectedInfo and selectedInfo.title == title then
                info = selectedInfo
                questLogIndex = selectedInfo.questLogIndex
                questId = selectedInfo.questId or questId
            end
        end
    end

    local recurrenceType = info and info.recurrenceType or GetRecurringQuestType(questId, title)
    local isWeekly = info and info.isWeekly or recurrenceType == "weekly"
    local isRecurring = info and info.isRecurring or recurrenceType == "daily" or isWeekly
    local isDaily = info and info.isDaily or isRecurring

    return {
        ownerFrame = ownerFrame,
        title = title,
        questId = questId,
        questLogIndex = questLogIndex,
        level = info and info.level or nil,
        tag = info and info.tag or nil,
        suggestedGroup = info and info.suggestedGroup or nil,
        isDaily = isDaily,
        isWeekly = isWeekly,
        isRecurring = isRecurring,
        recurrenceType = recurrenceType,
        isComplete = info and info.isComplete or false,
        showFollow = questLogIndex and questLogIndex > 0,
    }
end

local function GetQuestLogDetailContext(ownerFrame)
    local questLogIndex = type(GetQuestLogSelection) == "function" and tonumber(GetQuestLogSelection()) or nil
    local info = questLogIndex and GetQuestLogInfo(questLogIndex) or nil
    if not info then
        return {
            ownerFrame = ownerFrame,
            title = QUESTS_LABEL or "Quest Details",
            meta = "Quest details",
            showFollow = false,
        }
    end

    return {
        ownerFrame = ownerFrame,
        title = info.title,
        questId = info.questId,
        questLogIndex = info.questLogIndex,
        level = info.level,
        tag = info.tag,
        suggestedGroup = info.suggestedGroup,
        isDaily = info.isDaily,
        isWeekly = info.isWeekly,
        isRecurring = info.isRecurring,
        recurrenceType = info.recurrenceType,
        isComplete = info.isComplete,
        showFollow = true,
    }
end

local function ResolveQuestContext(ownerFrame)
    if not ownerFrame then
        return nil
    end

    local name = ownerFrame.GetName and ownerFrame:GetName() or nil
    if name == "QuestLogDetailFrame" then
        return GetQuestLogDetailContext(ownerFrame)
    end

    return GetQuestFrameContext(ownerFrame)
end

local function IsQuestTracked(context)
    if not context then
        return false
    end

    local trackedQuestId = GetSuperTrackedQuestId()
    if trackedQuestId and context.questId and trackedQuestId == context.questId then
        return true
    end

    if context.questLogIndex and type(GetQuestWatchIndex) == "function" then
        return GetQuestWatchIndex(context.questLogIndex) ~= nil
    end

    return false
end

local function BuildQuestMeta(context)
    if not context then
        return ""
    end

    if context.meta then
        return context.meta
    end

    local settings = GetSettings()
    local parts = {}

    if type(context.regionName) == "string" and context.regionName ~= "" then
        table.insert(parts, context.regionName)
    end

    if settings.showQuestLevels and context.level and context.level > 0 then
        table.insert(parts, string.format("Level %d", context.level))
    end

    if settings.showQuestIds and context.questId and context.questId > 0 then
        table.insert(parts, "#" .. tostring(context.questId))
    end

    if type(context.tag) == "string" and context.tag ~= "" then
        table.insert(parts, context.tag)
    end

    if context.recurrenceType == "daily" then
        table.insert(parts, DAILY or "Daily")
    elseif context.recurrenceType == "weekly" then
        table.insert(parts, WEEKLY or "Weekly")
    elseif context.isDaily then
        table.insert(parts, DAILY or "Daily")
    end

    if context.suggestedGroup and context.suggestedGroup > 0 then
        table.insert(parts, string.format("Group %d", context.suggestedGroup))
    end

    if context.isComplete then
        table.insert(parts, COMPLETE or "Complete")
    end

    if IsQuestTracked(context) then
        table.insert(parts, "Tracked")
    end

    return table.concat(parts, "  |  ")
end

local function LayoutHeader(header, showFollow)
    header.title:ClearAllPoints()
    header.meta:ClearAllPoints()

    header.title:SetPoint("TOPLEFT", header, "TOPLEFT", 0, 0)
    header.meta:SetPoint("TOPLEFT", header.title, "BOTTOMLEFT", 0, -2)

    if showFollow then
        header.title:SetPoint("RIGHT", header.follow, "LEFT", -10, 0)
        header.meta:SetPoint("RIGHT", header.follow, "LEFT", -10, 0)
    else
        header.title:SetPoint("RIGHT", header, "RIGHT", 0, 0)
        header.meta:SetPoint("RIGHT", header, "RIGHT", 0, 0)
    end
end

local function ToggleFollowForFrame(ownerFrame)
    local navigation = addon:GetModule("Navigation")
    if not navigation then
        return
    end

    local context = ResolveQuestContext(ownerFrame)
    if not context or not context.questLogIndex or context.questLogIndex <= 0 then
        return
    end

    if IsQuestTracked(context) and navigation.ClearFollowQuest then
        navigation:ClearFollowQuest()
    elseif navigation.SetFollowQuestByLogIndex then
        navigation:SetFollowQuestByLogIndex(context.questLogIndex)
    end

    QueueRefresh(0)
    QueueRefresh(0.05)
end

local function EnsureFrameSkin(frame)
    if not frame or frame.__dcqosQuestSkin then
        return frame and frame.__dcqosQuestSkin or nil
    end

    local frameName = frame.GetName and frame:GetName() or nil
    local backgroundTexture = QUEST_BACKGROUND_TEXTURE
    local left, right, top, bottom = 0.08, 0.92, 0.06, 0.94
    if frameName == "QuestLogDetailFrame" then
        backgroundTexture = QUEST_LOG_BACKGROUND_TEXTURE
        left, right, top, bottom = 0, 1, 0, 1
    end

    local skin = CreateFrame("Frame", nil, frame)
    skin:SetPoint("TOPLEFT", frame, "TOPLEFT", 10, -24)
    skin:SetPoint("BOTTOMRIGHT", frame, "BOTTOMRIGHT", -10, 10)
    skin:SetFrameStrata(frame:GetFrameStrata())
    skin:SetFrameLevel(math.max(frame:GetFrameLevel() - 1, 0))
    skin:EnableMouse(false)

    local bg = skin:CreateTexture(nil, "BORDER")
    bg:SetAllPoints(skin)
    bg:SetTexture(backgroundTexture)
    bg:SetTexCoord(left, right, top, bottom)
    bg:SetAlpha(0.98)
    skin.bg = bg

    local shadow = skin:CreateTexture(nil, "BORDER")
    shadow:SetAllPoints(skin)
    shadow:SetTexture("Interface\\Buttons\\WHITE8x8")
    shadow:SetVertexColor(0.02, 0.02, 0.02, 0.18)
    skin.shadow = shadow

    local border = skin:CreateTexture(nil, "ARTWORK")
    border:SetPoint("TOPLEFT", skin, "TOPLEFT", -1, 1)
    border:SetPoint("BOTTOMRIGHT", skin, "BOTTOMRIGHT", 1, -1)
    border:SetTexture("Interface\\Buttons\\WHITE8x8")
    border:SetVertexColor(0.24, 0.18, 0.08, 0.92)
    skin.border = border

    local topTint = skin:CreateTexture(nil, "ARTWORK")
    topTint:SetPoint("TOPLEFT", skin, "TOPLEFT", 0, 0)
    topTint:SetPoint("TOPRIGHT", skin, "TOPRIGHT", 0, 0)
    topTint:SetHeight(74)
    topTint:SetTexture("Interface\\Buttons\\WHITE8x8")
    topTint:SetVertexColor(0.30, 0.18, 0.04, 0.16)
    skin.topTint = topTint

    local shellTopLeft = skin:CreateTexture(nil, "OVERLAY")
    shellTopLeft:SetPoint("TOPLEFT", skin, "TOPLEFT", 0, 0)
    shellTopLeft:SetPoint("TOPRIGHT", skin, "TOP", 0, 0)
    shellTopLeft:SetHeight(104)
    shellTopLeft:SetAlpha(0.92)
    skin.shellTopLeft = shellTopLeft

    local shellTopRight = skin:CreateTexture(nil, "OVERLAY")
    shellTopRight:SetPoint("TOPLEFT", skin, "TOP", 0, 0)
    shellTopRight:SetPoint("TOPRIGHT", skin, "TOPRIGHT", 0, 0)
    shellTopRight:SetHeight(104)
    shellTopRight:SetAlpha(0.92)
    skin.shellTopRight = shellTopRight

    local shellBottomLeft = skin:CreateTexture(nil, "OVERLAY")
    shellBottomLeft:SetPoint("BOTTOMLEFT", skin, "BOTTOMLEFT", 0, 0)
    shellBottomLeft:SetPoint("BOTTOMRIGHT", skin, "BOTTOM", 0, 0)
    shellBottomLeft:SetHeight(120)
    shellBottomLeft:SetAlpha(0.94)
    skin.shellBottomLeft = shellBottomLeft

    local shellBottomRight = skin:CreateTexture(nil, "OVERLAY")
    shellBottomRight:SetPoint("BOTTOMLEFT", skin, "BOTTOM", 0, 0)
    shellBottomRight:SetPoint("BOTTOMRIGHT", skin, "BOTTOMRIGHT", 0, 0)
    shellBottomRight:SetHeight(120)
    shellBottomRight:SetAlpha(0.94)
    skin.shellBottomRight = shellBottomRight

    frame.__dcqosQuestSkin = skin
    return skin
end

local function GetFrameShellLayout(frame)
    if not frame then
        return nil
    end

    local frameName = frame.GetName and frame:GetName() or nil
    if frameName == "QuestLogDetailFrame" then
        return {
            topLeft = QUEST_LOG_TOPLEFT_TEXTURE,
            topRight = QUEST_LOG_TOPRIGHT_TEXTURE,
            bottomLeft = QUEST_LOG_BOTTOMLEFT_TEXTURE,
            bottomRight = QUEST_LOG_BOTTOMRIGHT_TEXTURE,
            topHeight = 88,
            bottomHeight = 106,
        }
    end

    if frameName == "GreetingFrame"
        or (frameName == "QuestFrame"
            and QuestFrameGreetingPanel
            and QuestFrameGreetingPanel.IsShown
            and QuestFrameGreetingPanel:IsShown()) then
        return {
            topLeft = QUEST_GREETING_TOPLEFT_TEXTURE,
            topRight = QUEST_GREETING_TOPRIGHT_TEXTURE,
            bottomLeft = QUEST_GREETING_BOTTOMLEFT_TEXTURE,
            bottomRight = QUEST_GREETING_BOTTOMRIGHT_TEXTURE,
            topHeight = 96,
            bottomHeight = 116,
        }
    end

    return {
        topLeft = QUEST_DETAILS_TOPLEFT_TEXTURE,
        topRight = QUEST_DETAILS_TOPRIGHT_TEXTURE,
        bottomLeft = QUEST_DETAILS_BOTTOMLEFT_TEXTURE,
        bottomRight = QUEST_DETAILS_BOTTOMRIGHT_TEXTURE,
        topHeight = 96,
        bottomHeight = 128,
    }
end

local function UpdateFrameShell(frame, skin)
    if not frame or not skin then
        return
    end

    local settings = GetSettings()
    local layout = settings.retailSkin and GetFrameShellLayout(frame) or nil
    local showShell = layout ~= nil and frame.IsShown and frame:IsShown()

    SetFrameShown(skin.shellTopLeft, showShell)
    SetFrameShown(skin.shellTopRight, showShell)
    SetFrameShown(skin.shellBottomLeft, showShell)
    SetFrameShown(skin.shellBottomRight, showShell)

    if not showShell then
        return
    end

    skin.shellTopLeft:SetTexture(layout.topLeft)
    skin.shellTopRight:SetTexture(layout.topRight)
    skin.shellBottomLeft:SetTexture(layout.bottomLeft)
    skin.shellBottomRight:SetTexture(layout.bottomRight)

    skin.shellTopLeft:SetHeight(layout.topHeight)
    skin.shellTopRight:SetHeight(layout.topHeight)
    skin.shellBottomLeft:SetHeight(layout.bottomHeight)
    skin.shellBottomRight:SetHeight(layout.bottomHeight)
end

local function EnsureHeader(frame)
    if not frame then
        return nil
    end

    if frame.__dcqosQuestHeader then
        return frame.__dcqosQuestHeader
    end

    local layout = HEADER_LAYOUT[frame:GetName()] or HEADER_LAYOUT.QuestLogDetailFrame
    local header = CreateFrame("Frame", nil, frame)
    header.ownerFrame = frame
    header:SetHeight(36)
    header:SetPoint("TOPLEFT", frame, "TOPLEFT", layout.left, layout.top)
    header:SetPoint("TOPRIGHT", frame, "TOPRIGHT", layout.right, layout.top)

    local title = header:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    title:SetJustifyH("LEFT")
    title:SetTextColor(1.0, 0.88, 0.36)
    title:SetShadowOffset(1, -1)
    title:SetShadowColor(0, 0, 0, 0.8)
    header.title = title

    local meta = header:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    meta:SetJustifyH("LEFT")
    meta:SetTextColor(0.88, 0.78, 0.48)
    header.meta = meta

    local divider = header:CreateTexture(nil, "ARTWORK")
    divider:SetPoint("TOPLEFT", header, "BOTTOMLEFT", -10, -2)
    divider:SetPoint("TOPRIGHT", header, "BOTTOMRIGHT", 10, -2)
    divider:SetHeight(18)
    divider:SetTexture(QUEST_DIVIDER_TEXTURE)
    divider:SetAlpha(0.85)
    header.divider = divider

    local follow = addon:CreateActionButton(header, "Follow", 94, 22)
    follow:SetPoint("TOPRIGHT", header, "TOPRIGHT", 0, 1)
    follow:SetScript("OnClick", function(self)
        ToggleFollowForFrame(self:GetParent().ownerFrame)
    end)
    header.follow = follow

    LayoutHeader(header, true)

    frame.__dcqosQuestHeader = header
    addon:RegisterScalableFrame(header)
    return header
end

local function EnsurePortraitAccent()
    if not QuestFramePortrait then
        return
    end

    if not QuestFramePortrait.__dcqosPortraitAccent then
        local ring = QuestFramePortrait:GetParent():CreateTexture(nil, "OVERLAY")
        ring:SetPoint("CENTER", QuestFramePortrait, "CENTER", 0, 0)
        ring:SetTexture(QUEST_PORTRAIT_TEXTURE)
        ring:SetAlpha(0.90)
        QuestFramePortrait.__dcqosPortraitAccent = ring
    end

    if QuestFramePortrait.SetTexCoord then
        QuestFramePortrait:SetTexCoord(0, 1, 0, 1)
    end

    local size = math.max(QuestFramePortrait:GetWidth() or 0, QuestFramePortrait:GetHeight() or 0) + 26
    QuestFramePortrait.__dcqosPortraitAccent:SetWidth(size)
    QuestFramePortrait.__dcqosPortraitAccent:SetHeight(size)
end

local function EnsureQuestLogChrome()
    if not QuestLogFrame then
        return nil
    end

    if QuestLogFrame.__dcqosQuestLogChrome then
        return QuestLogFrame.__dcqosQuestLogChrome
    end

    local chrome = CreateFrame("Frame", nil, QuestLogFrame)
    chrome:SetPoint("TOPLEFT", QuestLogFrame, "TOPLEFT", 10, -24)
    chrome:SetPoint("BOTTOMRIGHT", QuestLogFrame, "BOTTOMRIGHT", -10, 10)
    chrome:SetFrameStrata(QuestLogFrame:GetFrameStrata())
    chrome:SetFrameLevel(math.max(QuestLogFrame:GetFrameLevel() - 1, 0))
    chrome:EnableMouse(false)

    local bg = chrome:CreateTexture(nil, "BORDER")
    bg:SetAllPoints(chrome)
    bg:SetTexture(QUEST_LOG_BACKGROUND_TEXTURE)
    bg:SetAlpha(0.96)
    chrome.bg = bg

    local leftPane = chrome:CreateTexture(nil, "ARTWORK")
    leftPane:SetPoint("TOPLEFT", chrome, "TOPLEFT", 6, -4)
    leftPane:SetPoint("BOTTOM", chrome, "BOTTOM", -3, 4)
    leftPane:SetTexture(QUEST_LOG_DUAL_LEFT_TEXTURE)
    leftPane:SetAlpha(0.30)
    chrome.leftPane = leftPane

    local rightPane = chrome:CreateTexture(nil, "ARTWORK")
    rightPane:SetPoint("TOP", chrome, "TOP", 3, -4)
    rightPane:SetPoint("BOTTOMRIGHT", chrome, "BOTTOMRIGHT", -6, 4)
    rightPane:SetTexture(QUEST_LOG_DUAL_RIGHT_TEXTURE)
    rightPane:SetAlpha(0.30)
    chrome.rightPane = rightPane

    local frameArt = chrome:CreateTexture(nil, "OVERLAY")
    frameArt:SetAllPoints(chrome)
    frameArt:SetTexture(QUEST_LOG_FRAME_TEXTURE)
    frameArt:SetAlpha(0.94)
    chrome.frameArt = frameArt

    QuestLogFrame.__dcqosQuestLogChrome = chrome
    return chrome
end

local function UpdateQuestLogChrome()
    local chrome = EnsureQuestLogChrome()
    if not chrome then
        return
    end

    local settings = GetSettings()
    local isShown = settings.retailSkin and QuestLogFrame and QuestLogFrame.IsShown and QuestLogFrame:IsShown()
    SetFrameShown(chrome, isShown and true or false)
end

local function GetButtonFontString(button)
    if not button then
        return nil
    end

    if type(button.GetFontString) == "function" then
        local fontString = button:GetFontString()
        if fontString then
            return fontString
        end
    end

    if button.Text then
        return button.Text
    end

    if type(button.GetRegions) == "function" then
        local regions = { button:GetRegions() }
        for i = 1, #regions do
            local region = regions[i]
            if region and type(region.GetObjectType) == "function" and region:GetObjectType() == "FontString" then
                return region
            end
        end
    end

    return nil
end

local function GetButtonFontStrings(button)
    if not button then
        return {}
    end

    local fontStrings = {}
    local seen = {}

    local function Add(fontString)
        if fontString and not seen[fontString] then
            seen[fontString] = true
            table.insert(fontStrings, fontString)
        end
    end

    Add(GetButtonFontString(button))

    if button.Text then
        Add(button.Text)
    end
    if button.Name then
        Add(button.Name)
    end

    if type(button.GetRegions) == "function" then
        local regions = { button:GetRegions() }
        for i = 1, #regions do
            local region = regions[i]
            if region and type(region.GetObjectType) == "function" and region:GetObjectType() == "FontString" then
                Add(region)
            end
        end
    end

    return fontStrings
end

local function GetQuestItemNameLabel(button)
    if not button then
        return nil
    end

    local buttonName = button.GetName and button:GetName() or nil
    if buttonName and _G[buttonName .. "Name"] then
        return _G[buttonName .. "Name"]
    end

    if button.Name then
        return button.Name
    end

    local fontStrings = GetButtonFontStrings(button)
    for i = 1, #fontStrings do
        local fontString = fontStrings[i]
        local text = fontString.GetText and fontString:GetText() or nil
        if text and text ~= "" then
            return fontString
        end
    end

    return fontStrings[1]
end

local function ButtonLooksLikeQuestItem(button)
    if not button or (button.IsShown and not button:IsShown()) then
        return false
    end

    local buttonName = button.GetName and button:GetName() or nil
    if type(buttonName) == "string" then
        local lower = string.lower(buttonName)
        if lower:find("quest", 1, true) and lower:find("item", 1, true) then
            return true
        end
    end

    local nameLabel = GetQuestItemNameLabel(button)
    local text = nameLabel and nameLabel.GetText and nameLabel:GetText() or nil
    if type(text) == "string" and text ~= "" then
        if button.Icon or button.icon or button.IconTexture or button.iconTexture then
            return true
        end

        if buttonName and (_G[buttonName .. "IconTexture"] or _G[buttonName .. "Icon"]) then
            return true
        end
    end

    return false
end

local function ResolveTextureRegion(object)
    if not object then
        return nil
    end

    if type(object.SetTexture) == "function" then
        return object
    end

    if type(object.GetHighlightTexture) == "function" then
        local highlightTexture = object:GetHighlightTexture()
        if highlightTexture and type(highlightTexture.SetTexture) == "function" then
            return highlightTexture
        end
    end

    if object.HighlightTexture and type(object.HighlightTexture.SetTexture) == "function" then
        return object.HighlightTexture
    end

    if type(object.GetRegions) == "function" then
        local regions = { object:GetRegions() }
        for i = 1, #regions do
            local region = regions[i]
            if region
                and type(region.GetObjectType) == "function"
                and region:GetObjectType() == "Texture"
                and type(region.SetTexture) == "function" then
                return region
            end
        end
    end

    return nil
end

local function CollectQuestItemIconRegions(button)
    if not button then
        return {}
    end

    local buttonName = button.GetName and button:GetName() or nil
    local iconCandidates = {
        button.IconTexture,
        button.iconTexture,
        button.Icon,
        button.icon,
    }
    local fallbackCandidates = {}

    local function AddCandidate(list, region)
        if region then
            table.insert(list, region)
        end
    end

    if buttonName then
        AddCandidate(iconCandidates, _G[buttonName .. "IconTexture"])
        AddCandidate(iconCandidates, _G[buttonName .. "Icon"])
    end

    if type(button.GetNormalTexture) == "function" then
        AddCandidate(fallbackCandidates, button:GetNormalTexture())
    end
    if type(button.GetPushedTexture) == "function" then
        AddCandidate(fallbackCandidates, button:GetPushedTexture())
    end

    local regions = {}
    local seen = {}

    local function AddRegion(region)
        if region
            and not seen[region]
            and type(region.GetObjectType) == "function"
            and region:GetObjectType() == "Texture"
            and type(region.SetTexture) == "function" then
            seen[region] = true
            table.insert(regions, region)
        end
    end

    for i = 1, #iconCandidates do
        AddRegion(iconCandidates[i])
    end

    if #regions == 0 then
        for i = 1, #fallbackCandidates do
            AddRegion(fallbackCandidates[i])
        end
    end

    return regions
end

local function ResolveQuestItemTexture(button)
    if not button then
        return nil
    end

    local itemType = button.type
    if type(itemType) == "string" then
        itemType = string.lower(itemType)
    end

    local itemIndex = button.GetID and tonumber(button:GetID()) or nil
    local texture = nil

    if itemType == "choice" and itemIndex and itemIndex > 0 then
        if type(GetQuestLogChoiceInfo) == "function" then
            local _, tex = GetQuestLogChoiceInfo(itemIndex)
            texture = NormalizeItemTexturePath(tex) or texture
        end
        if not texture and type(GetQuestItemInfo) == "function" then
            local _, tex = GetQuestItemInfo(itemType, itemIndex)
            texture = NormalizeItemTexturePath(tex) or texture
        end
    elseif itemType == "reward" and itemIndex and itemIndex > 0 then
        if type(GetQuestLogRewardInfo) == "function" then
            local _, tex = GetQuestLogRewardInfo(itemIndex)
            texture = NormalizeItemTexturePath(tex) or texture
        end
        if not texture and type(GetQuestItemInfo) == "function" then
            local _, tex = GetQuestItemInfo(itemType, itemIndex)
            texture = NormalizeItemTexturePath(tex) or texture
        end
    elseif itemType == "spell" then
        if type(GetQuestLogRewardSpell) == "function" then
            local tex = GetQuestLogRewardSpell()
            texture = NormalizeItemTexturePath(tex) or texture
        end
    elseif itemType and itemIndex and itemIndex > 0 and type(GetQuestItemInfo) == "function" then
        local _, tex = GetQuestItemInfo(itemType, itemIndex)
        texture = NormalizeItemTexturePath(tex) or texture
    end

    if texture and not IsPlaceholderItemTexture(texture) then
        return texture
    end

    local link = nil
    if itemType and itemIndex and itemIndex > 0 and type(GetQuestLogItemLink) == "function" then
        local ok, value = pcall(GetQuestLogItemLink, itemType, itemIndex)
        if ok and type(value) == "string" and value ~= "" then
            link = value
        end
    end
    if (not link or link == "") and itemType and itemIndex and itemIndex > 0 and type(GetQuestItemLink) == "function" then
        local ok, value = pcall(GetQuestItemLink, itemType, itemIndex)
        if ok and type(value) == "string" and value ~= "" then
            link = value
        end
    end

    if link and type(GetItemIcon) == "function" then
        local ok, icon = pcall(GetItemIcon, link)
        icon = NormalizeItemTexturePath(icon)
        if ok and icon and not IsPlaceholderItemTexture(icon) then
            return icon
        end

        local itemId = ParseItemIdFromLink(link)
        if itemId and itemId > 0 then
            ok, icon = pcall(GetItemIcon, itemId)
            icon = NormalizeItemTexturePath(icon)
            if ok and icon and not IsPlaceholderItemTexture(icon) then
                return icon
            end
        end
    end

    if texture and not IsPlaceholderItemTexture(texture) then
        return texture
    end

    return "Interface\\Icons\\INV_Misc_QuestionMark"
end

local function ApplyQuestItemTexture(button, iconRegion, iconRegions)
    if not button then
        return
    end

    local regions = iconRegions
    if type(regions) ~= "table" then
        regions = CollectQuestItemIconRegions(button)
    end
    if iconRegion and #regions == 0 then
        table.insert(regions, iconRegion)
    end

    local texture = ResolveQuestItemTexture(button)
    if not texture or IsPlaceholderItemTexture(texture) then
        texture = "Interface\\Icons\\INV_Misc_QuestionMark"
    end

    if type(SetItemButtonTexture) == "function" then
        pcall(SetItemButtonTexture, button, texture)
    end

    for i = 1, #regions do
        local region = regions[i]
        if region and region.SetTexture then
            region:SetTexture(texture)
        end
        if region and region.SetVertexColor then
            region:SetVertexColor(1, 1, 1)
        end
        if region and region.SetBlendMode then
            region:SetBlendMode("BLEND")
        end
    end

    if type(SetItemButtonTextureVertexColor) == "function" then
        pcall(SetItemButtonTextureVertexColor, button, 1.0, 1.0, 1.0)
    end
    if type(SetItemButtonNameFrameVertexColor) == "function" then
        pcall(SetItemButtonNameFrameVertexColor, button, 1.0, 1.0, 1.0)
    end

    if button.GetNormalTexture then
        local normalTexture = button:GetNormalTexture()
        if normalTexture and normalTexture.SetVertexColor then
            normalTexture:SetVertexColor(1, 1, 1)
        end
    end
    if button.GetPushedTexture then
        local pushedTexture = button:GetPushedTexture()
        if pushedTexture and pushedTexture.SetVertexColor then
            pushedTexture:SetVertexColor(1, 1, 1)
        end
    end
end

local function GetQuestItemNameFrameRegion(button)
    if not button then
        return nil
    end

    local buttonName = button.GetName and button:GetName() or nil
    local candidates = {
        button.NameFrame,
        button.nameFrame,
        button.__dcqosQuestItemNameFrame,
    }

    if buttonName then
        table.insert(candidates, _G[buttonName .. "NameFrame"])
    end

    for i = 1, #candidates do
        local region = candidates[i]
        if region and type(region.GetObjectType) == "function" then
            local objType = region:GetObjectType()
            local isHideable = type(region.Hide) == "function" or type(region.SetAlpha) == "function"
            if (objType == "Texture" or objType == "Frame" or objType == "Button") and isHideable then
                return region
            end
        end
    end

    return nil
end

local function TextureRegionInList(region, regions)
    if not region or type(regions) ~= "table" then
        return false
    end

    for i = 1, #regions do
        if regions[i] == region then
            return true
        end
    end

    return false
end

local function HideQuestItemTextureRegion(region, iconRegions)
    if not region or TextureRegionInList(region, iconRegions) then
        return
    end

    if region.SetAlpha then
        region:SetAlpha(0)
    end
    if region.Hide then
        region:Hide()
    end
end

local function GetQuestItemNameColor(button)
    if not button or type(GetQuestItemInfo) ~= "function" then
        return 0.40, 0.25, 0.12
    end

    local itemType = button.type
    if type(itemType) == "string" then
        itemType = string.lower(itemType)
    end

    local itemIndex = button.GetID and tonumber(button:GetID()) or nil
    if not itemType or not itemIndex or itemIndex <= 0 then
        return 0.40, 0.25, 0.12
    end

    local _, _, _, quality = GetQuestItemInfo(itemType, itemIndex)
    quality = tonumber(quality)
    if quality and quality > 1 and type(GetItemQualityColor) == "function" then
        local r, g, b = GetItemQualityColor(quality)
        if r and g and b then
            return r, g, b
        end
    end

    return 0.40, 0.25, 0.12
end

local function EnsureMovableFrame(frame)
    if not frame then
        return nil
    end

    local frameName = frame.GetName and frame:GetName() or nil
    local layout = MOVABLE_FRAME_LAYOUTS[frameName]
    if not layout then
        return nil
    end

    if frame.__dcqosQuestMoveHandle then
        if frame.__dcqosQuestMoveHandle.SetHighlightTexture then
            frame.__dcqosQuestMoveHandle:SetHighlightTexture(nil)
        end
        return frame.__dcqosQuestMoveHandle
    end

    if frame.SetMovable then
        frame:SetMovable(true)
    end
    if frame.SetClampedToScreen then
        frame:SetClampedToScreen(true)
    end

    local handle = CreateFrame("Button", nil, frame)
    handle:SetPoint("TOPLEFT", frame, "TOPLEFT", layout.left, layout.top)
    handle:SetPoint("TOPRIGHT", frame, "TOPRIGHT", layout.right, layout.top)
    handle:SetHeight(layout.height)
    handle:RegisterForDrag("LeftButton")
    handle:SetFrameStrata(frame:GetFrameStrata())
    handle:SetFrameLevel((frame.GetFrameLevel and frame:GetFrameLevel() or 0) + 20)
    handle:EnableMouse(true)
    if handle.SetHighlightTexture then
        handle:SetHighlightTexture(nil)
    end
    if handle.SetHitRectInsets then
        handle:SetHitRectInsets(0, 0, 0, 0)
    end
    handle:SetScript("OnDragStart", function(self)
        local parent = self:GetParent()
        if not parent then
            return
        end
        if InCombatLockdown and InCombatLockdown() then
            return
        end
        parent:StartMoving()
    end)
    handle:SetScript("OnDragStop", function(self)
        local parent = self:GetParent()
        if not parent then
            return
        end
        parent:StopMovingOrSizing()
        if parent.SetUserPlaced then
            parent:SetUserPlaced(true)
        end
    end)
    handle:SetScript("OnMouseDown", function(self, button)
        if button ~= "LeftButton" then
            return
        end

        local parent = self:GetParent()
        if not parent then
            return
        end
        if InCombatLockdown and InCombatLockdown() then
            return
        end

        parent:StartMoving()
    end)
    handle:SetScript("OnMouseUp", function(self, button)
        if button ~= "LeftButton" then
            return
        end

        local parent = self:GetParent()
        if not parent then
            return
        end

        parent:StopMovingOrSizing()
        if parent.SetUserPlaced then
            parent:SetUserPlaced(true)
        end
    end)

    frame.__dcqosQuestMoveHandle = handle
    state.movableHandles[frameName] = handle
    return handle
end

local function GetSelectedWorldMapQuestInfo()
    local selectedQuest = GetSelectedWorldMapQuestFrame()
    if not selectedQuest then
        return nil
    end

    local questLogIndex = tonumber(selectedQuest.questLogIndex or selectedQuest.questIndex)
    local info = questLogIndex and GetQuestLogInfo(questLogIndex) or nil
    local questId = tonumber(selectedQuest.questId or (info and info.questId))

    if not info and questId and questId > 0 then
        local resolvedIndex, resolvedInfo = FindQuestLogIndexByQuestId(questId)
        if resolvedInfo then
            questLogIndex = resolvedIndex
            info = resolvedInfo
        end
    end

    if info then
        return info
    end

    local titleFont = GetButtonFontString(selectedQuest)
    local title = titleFont and titleFont.GetText and StripQuestLevelPrefix(titleFont:GetText() or "") or nil
    if title and title ~= "" then
        return {
            title = title,
            questId = questId,
            questLogIndex = questLogIndex,
        }
    end

    return nil
end

GetSelectedWorldMapQuestFrame = function()
    if WorldMapQuestScrollChildFrame and WorldMapQuestScrollChildFrame.selected then
        return WorldMapQuestScrollChildFrame.selected
    end

    if WORLDMAP_SETTINGS then
        return WORLDMAP_SETTINGS.selectedQuest
    end

    return nil
end

local function InstallWorldMapHooks()
    if state.worldMapHooksInstalled then
        return
    end

    local function RequestRefresh()
        local now = (type(GetTime) == "function" and GetTime()) or 0
        if (now - (state.lastWorldMapRefreshRequestAt or 0)) < 0.08 then
            return
        end

        state.lastWorldMapRefreshRequestAt = now
        QueueRefresh(0.02)
        QueueRefresh(0.08)
    end

    state.worldMapRefreshListener = RequestRefresh
    if type(addon.RegisterWorldMapRefreshListener) == "function" then
        addon:RegisterWorldMapRefreshListener("QuestFramesWorldMap", RequestRefresh)
    end

    state.worldMapHooksInstalled = true
end

local function ApplyFontStyleRecursive(root, depth, titlePattern)
    if not root or depth > 4 then
        return
    end

    if root.GetObjectType and root:GetObjectType() == "FontString" then
        local text = root.GetText and root:GetText() or nil
        if type(text) == "string" and text ~= "" then
            if titlePattern and titlePattern(text) then
                ApplyFontStyle(root, 12, 1, 1.0, 0.86, 0.28)
            else
                ApplyFontStyle(root, 11, 1, 0.96, 0.90, 0.76)
            end
        end
    end

    if type(root.GetRegions) == "function" then
        local regions = { root:GetRegions() }
        for i = 1, #regions do
            ApplyFontStyleRecursive(regions[i], depth + 1, titlePattern)
        end
    end

    if type(root.GetChildren) == "function" then
        local children = { root:GetChildren() }
        for i = 1, #children do
            ApplyFontStyleRecursive(children[i], depth + 1, titlePattern)
        end
    end
end

local function UpdateMovableFrames()
    local questLogHandle = EnsureMovableFrame(QuestLogFrame)
    if questLogHandle then
        SetFrameShown(questLogHandle, QuestLogFrame and QuestLogFrame.IsShown and QuestLogFrame:IsShown())
    end

    for _, frameName in ipairs(ROOT_FRAME_NAMES) do
        local frame = _G[frameName]
        local handle = EnsureMovableFrame(frame)
        if handle then
            SetFrameShown(handle, frame and frame.IsShown and frame:IsShown())
        end
    end
end

local function GetQuestRowIconRegion(button)
    if not button or not button.__dcqosQuestRow then
        return nil
    end

    local buttonName = button.GetName and button:GetName() or nil
    return button.QuestIcon or (buttonName and _G[buttonName .. "QuestIcon"]) or nil
end

local function GetGreetingQuestButtonInfo(button)
    if not button then
        return nil
    end

    local questIndex = tonumber(button:GetID())
    if not questIndex or questIndex <= 0 then
        return nil
    end

    local isActive = button.isActive == 1
    local title
    if isActive and type(GetActiveTitle) == "function" then
        title = GetActiveTitle(questIndex)
    elseif not isActive and type(GetAvailableTitle) == "function" then
        title = GetAvailableTitle(questIndex)
    end

    if not title or title == "" then
        local fontString = GetButtonFontString(button)
        title = fontString and fontString.GetText and fontString:GetText() or nil
        title = StripQuestLevelPrefix(title)
    end

    if not title or title == "" then
        return nil
    end

    local questLogIndex, info = FindQuestLogInfoByTitle(title)
    local recurrenceType = info and info.recurrenceType or GetRecurringQuestType(nil, title)
    local isWeekly = info and info.isWeekly or recurrenceType == "weekly"
    local isRecurring = info and info.isRecurring or recurrenceType == "daily" or isWeekly

    return {
        title = title,
        isActive = isActive,
        isComplete = info and info.isComplete or false,
        isRecurring = isRecurring,
        recurrenceType = recurrenceType,
        questLogIndex = questLogIndex,
        questId = info and info.questId or nil,
    }
end

local function EnsureQuestRowButton(button, highlightTexture)
    if not button then
        return
    end

    if button.__dcqosQuestRow == nil then
        button.__dcqosQuestRow = true

        local fontString = GetButtonFontString(button)

        local highlight = button:CreateTexture(nil, "BACKGROUND")
        highlight:SetTexture(highlightTexture)
        highlight:SetBlendMode("ADD")
        highlight:SetAlpha(0)
        if fontString then
            highlight:SetPoint("TOPLEFT", fontString, "TOPLEFT", -16, 6)
            highlight:SetPoint("BOTTOMRIGHT", fontString, "BOTTOMRIGHT", 18, -6)
        else
            highlight:SetAllPoints(button)
        end
        button.__dcqosQuestRowHighlight = highlight

        if type(button.HookScript) == "function" then
            button:HookScript("OnEnter", function(self)
                QueueRefresh(0)
            end)
            button:HookScript("OnLeave", function(self)
                QueueRefresh(0)
            end)
            button:HookScript("OnShow", function(self)
                QueueRefresh(0)
            end)
        end
    end
end

local function UpdateQuestRowButton(button)
    if not button or not button.__dcqosQuestRow then
        return
    end

    local fontString = GetButtonFontString(button)
    local textVisible = fontString and fontString.GetText and fontString:GetText()
    local greetingInfo = GetGreetingQuestButtonInfo(button)
    local hover = type(button.IsMouseOver) == "function" and button:IsMouseOver() or false

    if button.__dcqosQuestRowHighlight then
        button.__dcqosQuestRowHighlight:SetAlpha((hover and textVisible and textVisible ~= "") and 0.30 or 0)
    end

    local icon = GetQuestRowIconRegion(button)
    if icon and icon.SetTexture then
        if greetingInfo then
            local texturePath
            if greetingInfo.isActive then
                if greetingInfo.isRecurring then
                    texturePath = QUEST_DAILY_ACTIVE_ICON_TEXTURE
                elseif greetingInfo.isComplete then
                    texturePath = QUEST_ACTIVE_ICON_TEXTURE
                else
                    texturePath = QUEST_INCOMPLETE_ICON_TEXTURE
                end
            else
                texturePath = greetingInfo.isRecurring and QUEST_DAILY_ICON_TEXTURE or QUEST_AVAILABLE_ICON_TEXTURE
            end

            icon:SetTexture(texturePath)
            if icon.SetTexCoord then
                icon:SetTexCoord(0, 1, 0, 1)
            end
            if icon.SetVertexColor then
                icon:SetVertexColor(1, 1, 1, 1)
            end
            if icon.Show then
                icon:Show()
            end
        elseif icon.Hide then
            icon:Hide()
        end
    end

    if fontString then
        if greetingInfo and greetingInfo.isComplete then
            ApplyFontStyle(fontString, 11, 1, 0.74, 0.88, 0.60)
        else
            ApplyFontStyle(fontString, 11, 1, 0.92, 0.84, 0.60)
        end
    end
end

local function EnsureWorldMapQuestRowChrome(button)
    local markers = addon and addon.QuestTrackerMarkers or nil
    if not markers or type(markers.EnsureWorldMapQuestRowChrome) ~= "function" then
        return nil
    end

    return markers.EnsureWorldMapQuestRowChrome(button, {
        getTitleFontString = GetButtonFontString,
        setHoverQuestId = SetWorldMapHoverQuestId,
        getHoverQuestId = function()
            return state.worldMapHoverQuestId
        end,
        queueRefresh = QueueRefresh,
    })
end

local function UpdateWorldMapQuestPoi(button, isTracked, isSelected, isWatched, isComplete, isHover, isDaily)
    local markers = addon and addon.QuestTrackerMarkers or nil
    if not markers or type(markers.UpdateWorldMapQuestPoi) ~= "function" then
        return
    end

    markers.UpdateWorldMapQuestPoi(button, {
        isTracked = isTracked,
        isSelected = isSelected,
        isWatched = isWatched,
        isComplete = isComplete,
        isHover = isHover,
        isDaily = isDaily,
        setHoverQuestId = SetWorldMapHoverQuestId,
        getHoverQuestId = function()
            return state.worldMapHoverQuestId
        end,
        selectQuest = function(ownerButton)
            if not ownerButton then
                return
            end

            local questLogIndex = tonumber(ownerButton.questLogIndex or ownerButton.questIndex)
            local questId = tonumber(ownerButton.questId or ownerButton.questID)

            if (not questLogIndex or questLogIndex <= 0) and questId and questId > 0 then
                questLogIndex = FindQuestLogIndexByQuestId(questId)
            end

            if questLogIndex and questLogIndex > 0 and type(QuestLog_SetSelection) == "function" then
                pcall(QuestLog_SetSelection, questLogIndex)
            end

            if type(WorldMapFrame_SelectQuestFrame) == "function" then
                pcall(WorldMapFrame_SelectQuestFrame, ownerButton)
            end

            QueueRefresh(0)
        end,
        resolveTextureRegion = ResolveTextureRegion,
    })
end

-- The areas of the hovered, selected and tracked quest are drawn on the map. An
-- area drawn here stays until it is taken off again, so the ones no longer
-- wanted are.
local drawnQuestBlobs = {}
local function UpdateWorldMapQuestBlobState(selectedQuestId, hoveredQuestId, trackedQuestId)
    if not WorldMapBlobFrame or type(WorldMapBlobFrame.DrawQuestBlob) ~= "function" then
        return
    end

    for questId in pairs(drawnQuestBlobs) do
        if questId ~= selectedQuestId and questId ~= hoveredQuestId and questId ~= trackedQuestId then
            drawnQuestBlobs[questId] = nil
            pcall(WorldMapBlobFrame.DrawQuestBlob, WorldMapBlobFrame, questId, false)
        end
    end

    local function Draw(questId)
        if questId and questId > 0 then
            drawnQuestBlobs[questId] = true
            pcall(WorldMapBlobFrame.DrawQuestBlob, WorldMapBlobFrame, questId, true)
        end
    end
    Draw(selectedQuestId)
    Draw(trackedQuestId)
    Draw(hoveredQuestId)
end

local function IsWorldMapQuestSectionHeaderText(text)
    if type(text) ~= "string" then
        return false
    end

    local trimmed = text:gsub("^%s+", ""):gsub("%s+$", "")
    if trimmed == "" then
        return false
    end

    local lowered = string.lower(trimmed)
    if lowered == "description" or lowered == "objectives" or lowered == "rewards" or lowered == "experience:" then
        return true
    end

    return trimmed:find(":$") ~= nil and trimmed:find("^%d") == nil
end

local function StyleWorldMapQuestDetailTextRecursive(root, depth, selectedTitle, isTracked, isComplete, useBodyColorForSecondaryText)
    if not root or depth > 4 then
        return
    end

    local titleR, titleG, titleB,
        sectionR, sectionG, sectionB,
        bodyR, bodyG, bodyB,
        objectiveR, objectiveG, objectiveB =
        GetQuestDetailTextColors(isTracked, isComplete)

    if root.GetObjectType and root:GetObjectType() == "FontString" then
        local text = root.GetText and root:GetText() or nil
        if type(text) == "string" and text ~= "" then
            local strippedText = StripQuestLevelPrefix(text)
            if selectedTitle and strippedText == StripQuestLevelPrefix(selectedTitle) then
                ApplyFontStyle(root, 11, 1, titleR, titleG, titleB)
            elseif useBodyColorForSecondaryText and (text:find("^%s*[%-%d]", 1) or text:find("^%s*%d+/%d+")) then
                ApplyFontStyle(root, 10, 1, bodyR, bodyG, bodyB)
            elseif text:find("^%s*[%-%d]", 1) or text:find("^%s*%d+/%d+") then
                ApplyFontStyle(root, 10, 1, objectiveR, objectiveG, objectiveB)
            elseif IsWorldMapQuestSectionHeaderText(text) and not useBodyColorForSecondaryText then
                ApplyFontStyle(root, 10, 1, sectionR, sectionG, sectionB)
            else
                ApplyFontStyle(root, 10, 1, bodyR, bodyG, bodyB)
            end
        end
    end

    if type(root.GetRegions) == "function" then
        local regions = { root:GetRegions() }
        for i = 1, #regions do
            StyleWorldMapQuestDetailTextRecursive(regions[i], depth + 1, selectedTitle, isTracked, isComplete, useBodyColorForSecondaryText)
        end
    end

    if type(root.GetChildren) == "function" then
        local children = { root:GetChildren() }
        for i = 1, #children do
            StyleWorldMapQuestDetailTextRecursive(children[i], depth + 1, selectedTitle, isTracked, isComplete, useBodyColorForSecondaryText)
        end
    end
end

local function StyleWorldMapQuestRows()
    local scrollChild = WorldMapQuestScrollChildFrame
    if not scrollChild or type(scrollChild.GetChildren) ~= "function" then
        return
    end

    local trackedQuestId = GetSuperTrackedQuestId()
    -- Idle auto-follow demotes to the subdued watched styling below: the gold
    -- row treatment stays reserved for quests the player explicitly followed.
    local trackedIsAuto = trackedQuestId
        and questTrackingUtils
        and type(questTrackingUtils.IsIdleAutoFollowedQuest) == "function"
        and questTrackingUtils.IsIdleAutoFollowedQuest(trackedQuestId) == true
        or false
    local hoveredQuestId = state.worldMapHoverQuestId
    local selectedQuest = GetSelectedWorldMapQuestFrame()
    local selectedQuestId = tonumber(selectedQuest and (selectedQuest.questId or selectedQuest.questID) or nil)
    local children = { scrollChild:GetChildren() }
    local questLogIndexById = BuildQuestLogIndexLookup()
    local entries = {}

    for i = 1, #children do
        local child = children[i]
        local questId = child and (child.questId or child.questID) or nil
        questId = tonumber(questId)
        if questId and questId > 0 then
            -- The stock row already carries a valid index, and WorldMapQuestPOI_OnEnter reads
            -- it for the tooltip: keep it when the log scan does not find the quest.
            local questLogIndex = questLogIndexById[questId] or tonumber(child.questLogIndex)
            if questLogIndex and questLogIndex <= 0 then
                questLogIndex = nil
            end
            local info = questLogIndex and GetQuestLogInfo(questLogIndex) or nil
            table.insert(entries, {
                button = child,
                questId = questId,
                questLogIndex = questLogIndex,
                info = info,
                title = info and info.title or nil,
                level = info and info.level or nil,
            })
        end
    end

    for i = 1, #entries do
        local entry = entries[i]
        local child = entry.button
        local questId = entry.questId
        local questLogIndex = entry.questLogIndex
        local info = entry.info
        local title = entry.title
        local level = entry.level
        local isDaily = info and info.isDaily or false
        local isComplete = info and info.isComplete or false
        local isWatched = info and IsQuestTracked(info) or false
        local isTracked = trackedQuestId and trackedQuestId == questId or false
        if isTracked and trackedIsAuto then
            isTracked = false
            isWatched = true
        end
        local isSelected = child == selectedQuest
        local isHover = hoveredQuestId == questId
            or (type(child.IsMouseOver) == "function" and child:IsMouseOver() or false)
            or (child.poiIcon and type(child.poiIcon.IsMouseOver) == "function" and child.poiIcon:IsMouseOver() or false)
        local fontStrings = GetButtonFontStrings(child)
        local rowChrome = EnsureWorldMapQuestRowChrome(child)

        child.questId = questId
        child.questID = questId
        child.questLogIndex = questLogIndex
        child.questIndex = questLogIndex
        if child.poiIcon then
            child.poiIcon.questId = questId
            child.poiIcon.questID = questId
            child.poiIcon.questLogIndex = questLogIndex
            child.poiIcon.questIndex = questLogIndex
        end

        if rowChrome then
            local borderR, borderG, borderB, borderA = 0.28, 0.20, 0.10, 0.22
            local bgAlpha = 0.58
            local accentR, accentG, accentB, accentA = 0.72, 0.58, 0.28, 0.18
            local boxR, boxG, boxB, boxA = 0.72, 0.66, 0.50, 0.92
            local checkR, checkG, checkB, checkA = 0.90, 0.82, 0.48, 0
            local iconR, iconG, iconB, iconA = 0.92, 0.82, 0.46, 0.36
            local dotAlpha = 0
            local glowAlpha = 0
            local pulseAlpha = 0

            if isDaily then
                borderR, borderG, borderB, borderA = 0.28, 0.52, 0.86, 0.38
                accentR, accentG, accentB, accentA = 0.34, 0.68, 1.0, 0.32
                boxR, boxG, boxB, boxA = 0.42, 0.72, 1.0, 0.90
                checkR, checkG, checkB, checkA = 0.58, 0.84, 1.0, 0
                iconR, iconG, iconB, iconA = 0.54, 0.80, 1.0, 0.58
            end

            if isTracked then
                if isDaily then
                    borderR, borderG, borderB, borderA = 0.36, 0.70, 1.0, 0.88
                    accentR, accentG, accentB, accentA = 0.42, 0.76, 1.0, 1
                    boxR, boxG, boxB, boxA = 0.50, 0.80, 1.0, 1
                    checkR, checkG, checkB, checkA = 0.70, 0.90, 1.0, 1
                    iconR, iconG, iconB, iconA = 0.70, 0.90, 1.0, 1
                else
                    borderR, borderG, borderB, borderA = 0.95, 0.78, 0.26, 0.82
                    accentR, accentG, accentB, accentA = 0.95, 0.78, 0.26, 1
                    boxR, boxG, boxB, boxA = 0.98, 0.84, 0.36, 1
                    checkR, checkG, checkB, checkA = 0.98, 0.88, 0.36, 1
                    iconR, iconG, iconB, iconA = 0.98, 0.88, 0.36, 1
                end
                bgAlpha = 0.74
                glowAlpha = 0.46
                pulseAlpha = 0.84
            elseif isSelected then
                if isDaily then
                    borderR, borderG, borderB, borderA = 0.34, 0.66, 0.96, 0.72
                    accentR, accentG, accentB, accentA = 0.42, 0.72, 1.0, 0.84
                    boxR, boxG, boxB, boxA = 0.48, 0.78, 1.0, 1
                    checkR, checkG, checkB, checkA = 0.66, 0.88, 1.0, isWatched and 1 or 0
                    iconR, iconG, iconB, iconA = 0.66, 0.88, 1.0, 0.92
                else
                    borderR, borderG, borderB, borderA = 0.90, 0.72, 0.28, 0.64
                    accentR, accentG, accentB, accentA = 0.92, 0.76, 0.30, 0.84
                    boxR, boxG, boxB, boxA = 0.92, 0.78, 0.38, 1
                    checkR, checkG, checkB, checkA = 0.94, 0.84, 0.46, isWatched and 1 or 0
                    iconR, iconG, iconB, iconA = 0.96, 0.86, 0.48, 0.9
                end
                bgAlpha = 0.70
                glowAlpha = 0.28
                pulseAlpha = 0.42
            elseif isWatched then
                if isDaily then
                    borderR, borderG, borderB, borderA = 0.32, 0.62, 0.92, 0.56
                    accentR, accentG, accentB, accentA = 0.40, 0.70, 1.0, 0.70
                    boxR, boxG, boxB, boxA = 0.46, 0.78, 1.0, 1
                    checkR, checkG, checkB, checkA = 0.62, 0.86, 1.0, 1
                    iconR, iconG, iconB, iconA = 0.62, 0.84, 1.0, 0.84
                else
                    borderR, borderG, borderB, borderA = 0.74, 0.62, 0.32, 0.48
                    accentR, accentG, accentB, accentA = 0.86, 0.72, 0.34, 0.70
                    boxR, boxG, boxB, boxA = 0.88, 0.76, 0.40, 1
                    checkR, checkG, checkB, checkA = 0.90, 0.78, 0.40, 1
                    iconR, iconG, iconB, iconA = 0.92, 0.80, 0.44, 0.8
                end
                bgAlpha = 0.66
            elseif isComplete then
                borderR, borderG, borderB, borderA = 0.44, 0.62, 0.30, 0.52
                bgAlpha = 0.62
                accentR, accentG, accentB, accentA = 0.56, 0.82, 0.40, 0.62
                boxR, boxG, boxB, boxA = 0.58, 0.76, 0.42, 0.92
                iconR, iconG, iconB, iconA = 0.76, 0.92, 0.64, 0.72
                dotAlpha = 0.96
            elseif isHover then
                borderR, borderG, borderB, borderA = 0.54, 0.42, 0.20, 0.40
                bgAlpha = 0.64
                accentR, accentG, accentB, accentA = 0.82, 0.68, 0.30, 0.42
                iconR, iconG, iconB, iconA = 0.96, 0.86, 0.48, 0.54
                glowAlpha = 0.16
            end

            rowChrome:SetBackdropColor(0.05, 0.04, 0.02, bgAlpha)
            rowChrome:SetBackdropBorderColor(borderR, borderG, borderB, borderA)
            rowChrome.accent:SetVertexColor(accentR, accentG, accentB, 1)
            rowChrome.accent:SetAlpha(accentA)
            rowChrome.glow:SetAlpha(glowAlpha)
            rowChrome.trackBox:SetVertexColor(boxR, boxG, boxB, boxA)
            if rowChrome.trackIcon then
                rowChrome.trackIcon:SetVertexColor(iconR, iconG, iconB, iconA)
            end
            rowChrome.trackCheck:SetVertexColor(checkR, checkG, checkB, 1)
            rowChrome.trackCheck:SetAlpha(checkA)
            rowChrome.trackPulse:SetAlpha(pulseAlpha)
            rowChrome.completeDot:SetAlpha(dotAlpha)
        end

        UpdateWorldMapQuestPoi(child, isTracked, isSelected, isWatched, isComplete, isHover, isDaily)

        for j = 1, #fontStrings do
            local fontString = fontStrings[j]
            local text = fontString.GetText and fontString:GetText() or nil
            if type(text) == "string" and text ~= "" then
                if title and StripQuestLevelPrefix(text) == StripQuestLevelPrefix(title) then
                    local displayTitle = BuildQuestDisplayTitle(title, level)
                    if fontString:GetText() ~= displayTitle then
                        fontString:SetText(displayTitle)
                    end
                    if isTracked then
                        if isDaily then
                            ApplyFontStyle(fontString, 11, 1, 0.70, 0.90, 1.0)
                        else
                            ApplyFontStyle(fontString, 11, 1, 1.0, 0.90, 0.42)
                        end
                    elseif isSelected then
                        if isDaily then
                            ApplyFontStyle(fontString, 11, 1, 0.68, 0.88, 1.0)
                        else
                            ApplyFontStyle(fontString, 11, 1, 0.99, 0.90, 0.52)
                        end
                    elseif isWatched then
                        if isDaily then
                            ApplyFontStyle(fontString, 11, 1, 0.66, 0.86, 1.0)
                        else
                            ApplyFontStyle(fontString, 11, 1, 0.96, 0.90, 0.68)
                        end
                    elseif isComplete then
                        ApplyFontStyle(fontString, 11, 1, 0.74, 0.88, 0.60)
                    elseif isDaily then
                        ApplyFontStyle(fontString, 11, 1, 0.62, 0.84, 1.0)
                    else
                        ApplyFontStyle(fontString, 11, 1, 0.96, 0.88, 0.64)
                    end
                elseif text:find("^%s*[%-%d]", 1) then
                    if isTracked or isSelected then
                        ApplyFontStyle(fontString, 10, 1, 0.96, 0.92, 0.80)
                    elseif isComplete then
                        ApplyFontStyle(fontString, 10, 1, 0.78, 0.90, 0.72)
                    else
                        ApplyFontStyle(fontString, 10, 1, 0.92, 0.88, 0.74)
                    end
                end
            end
        end

        if child.__dcqosWorldQuestHighlight then
            child.__dcqosWorldQuestHighlight:Hide()
        end

        if child.__dcqosWorldQuestAccent then
            child.__dcqosWorldQuestAccent:Hide()
        end

        if questLogIndex and questLogIndex > 0 then
            child.questLogIndex = questLogIndex
            child.questIndex = questLogIndex
        end
    end

    UpdateWorldMapQuestBlobState(selectedQuestId, hoveredQuestId, trackedQuestId)
end

local function UpdateQuestInfoTitles()
    local questInfoContext
    if QuestFrame and QuestFrame.IsShown and QuestFrame:IsShown() then
        questInfoContext = GetQuestFrameContext(QuestFrame)
    else
        questInfoContext = GetQuestLogDetailContext(QuestLogDetailFrame or QuestLogFrame)
    end

    if QuestInfoTitleHeader and questInfoContext and questInfoContext.title then
        local displayTitle = BuildQuestDisplayTitle(questInfoContext.title, questInfoContext.level)
        displayTitle = DecorateQuestTitle(displayTitle, questInfoContext.questId)
        if displayTitle and displayTitle ~= "" and QuestInfoTitleHeader:GetText() ~= displayTitle then
            QuestInfoTitleHeader:SetText(displayTitle)
        end
    end

    if QuestProgressTitleText and QuestFrame and QuestFrame.IsShown and QuestFrame:IsShown() then
        local progressContext = GetQuestFrameContext(QuestFrame)
        if progressContext and progressContext.title then
            local progressTitle = BuildQuestDisplayTitle(progressContext.title, progressContext.level)
            if progressTitle and progressTitle ~= "" and QuestProgressTitleText:GetText() ~= progressTitle then
                QuestProgressTitleText:SetText(progressTitle)
            end
        end
    end
end

-- The reward value lines pair a QuestFont label with an embossed
-- NumberFontNormalLarge value ("Experience: 450") that reads terribly on the
-- map's parchment. Force clean glyphs with a soft shadow on both, and let the
-- value reuse the label's font + colour so the line reads as one piece. Runs
-- after the recursive stylers, which keep each string's original font file.
local function StyleQuestRewardValueText()
    for _, prefix in ipairs({
        "QuestInfoXPFrame", "QuestInfoHonorFrame",
        "QuestInfoArenaPointsFrame", "QuestInfoTalentFrame",
    }) do
        local label = _G[prefix .. "ReceiveText"]
        local value = _G[prefix .. "Points"]
        local font = label and label.GetFont and label:GetFont() or nil
        for _, text in ipairs({ label, value }) do
            if text and font and text.SetFont then
                text:SetFont(font, 13, "")
                if text.SetShadowColor then
                    text:SetShadowColor(0, 0, 0, 0.65)
                end
                if text.SetShadowOffset then
                    text:SetShadowOffset(1, -1)
                end
            end
        end
        if label and value and label.GetTextColor and value.SetTextColor then
            local r, g, b = label:GetTextColor()
            if r then
                value:SetTextColor(r, g, b)
            end
        end
    end
end

local function StyleWorldMapQuestPanels()
    -- WorldMapTrackQuest stays a plain stock checkbox: the StyleActionButton
    -- box/border frame around it read as clutter on the map art.

    StyleWorldMapQuestRows()

    local selectedQuestInfo = GetSelectedWorldMapQuestInfo()
    if selectedQuestInfo and selectedQuestInfo.title then
        local isTracked = IsQuestTracked(selectedQuestInfo)
        local isComplete = selectedQuestInfo.isComplete or false
        StyleWorldMapQuestDetailTextRecursive(WorldMapQuestDetailScrollFrame, 0, selectedQuestInfo.title, isTracked, isComplete)
        StyleWorldMapQuestDetailTextRecursive(WorldMapQuestRewardScrollFrame, 0, selectedQuestInfo.title, isTracked, isComplete, true)
        StyleQuestRewardValueText()
    end
end

local function StyleQuestRowButtons()
    local misses = 0
    for index = 1, 64 do
        local button = _G["QuestTitleButton" .. index]
        if button then
            EnsureQuestRowButton(button, QUEST_TITLE_HIGHLIGHT_TEXTURE)
            UpdateQuestRowButton(button)
            misses = 0
        else
            misses = misses + 1
            if misses >= 8 and index > 8 then
                break
            end
        end
    end
end

ApplyFontStyle = function(fontString, minSize, sizeDelta, r, g, b)
    if not fontString or not fontString.GetFont or not fontString.SetFont then
        return
    end

    local font, size, flags = fontString:GetFont()
    if not font or not size then
        return
    end

    if not fontString.__dcqosQuestFont then
        fontString.__dcqosQuestFont = {
            font = font,
            size = size,
            flags = flags,
        }
    end

    local original = fontString.__dcqosQuestFont
    fontString:SetFont(original.font, math.max(minSize, original.size + sizeDelta), original.flags)
    if fontString.SetTextColor then
        fontString:SetTextColor(r, g, b)
    end
end

local function StyleQuestText()
    local activeContext = ResolveQuestContext(QuestFrame)
    if not activeContext or not activeContext.title then
        activeContext = ResolveQuestContext(QuestLogDetailFrame)
    end

    local tracked = IsQuestTracked(activeContext)
    local isComplete = activeContext and activeContext.isComplete or false
    local preferStockChrome = UseModernQuestWindowCompatibility()
        or ShouldPreferStockQuestChrome(QuestFrame)
        or ShouldPreferStockQuestChrome(QuestLogDetailFrame)
    local titleR, titleG, titleB,
        sectionR, sectionG, sectionB,
        bodyR, bodyG, bodyB =
        GetQuestDetailTextColors(
            GetSettings().accentTrackedQuest and tracked,
            isComplete
        )

    for _, name in ipairs(TITLE_TEXT_NAMES) do
        ApplyFontStyle(_G[name], 13, preferStockChrome and 0 or 2, titleR, titleG, titleB)
    end

    for _, name in ipairs(BODY_TEXT_NAMES) do
        ApplyFontStyle(_G[name], 12, preferStockChrome and 0 or 1, bodyR, bodyG, bodyB)
    end

    for _, name in ipairs(SECTION_TEXT_NAMES) do
        ApplyFontStyle(_G[name], 11, preferStockChrome and 0 or 1, sectionR, sectionG, sectionB)
    end

    StyleQuestRewardValueText()

    UpdateQuestInfoTitles()
end

local function UpdateQuestItemNameFrame(button, nameLabel)
    if not button or not nameLabel then
        return
    end

    local nameFrame = GetQuestItemNameFrameRegion(button)
    if nameFrame then
        if nameFrame.SetAlpha then
            nameFrame:SetAlpha(0)
        end
        if nameFrame.Hide then
            nameFrame:Hide()
        end
    end
end

local function StyleQuestItemButton(button)
    if not button then
        return
    end

    if not ButtonLooksLikeQuestItem(button) then
        return
    end

    if not button.__dcqosQuestItem then
        button.__dcqosQuestItem = true

        local iconFrame = CreateFrame("Frame", nil, button)
        iconFrame:EnableMouse(false)
        if type(iconFrame.SetBackdrop) == "function" then
            iconFrame:SetBackdrop({
                edgeFile = "Interface\\Buttons\\WHITE8x8",
                edgeSize = 1,
                insets = { left = 0, right = 0, top = 0, bottom = 0 },
            })
            iconFrame:SetBackdropBorderColor(0.92, 0.84, 0.66, 0.95)
        end
        iconFrame:Show()
        button.__dcqosQuestItemFrame = iconFrame

        -- Hover-only glow: kept on the OVERLAY layer so it never sits on top of
        -- the icon while idle. Alpha is forced to 0 here and only the OnEnter
        -- script raises it. The previous BACKGROUND-layer dark fill behind the
        -- icon was removed because some QuestProgressItem buttons render the
        -- icon at the BACKGROUND draw layer too, which made the fill cover the
        -- item art with a solid gold/brown block.
        local highlight = iconFrame:CreateTexture(nil, "OVERLAY")
        highlight:SetTexture(QUEST_ITEM_HIGHLIGHT_TEXTURE)
        highlight:SetBlendMode("ADD")
        highlight:SetAlpha(0)
        highlight:Hide()
        button.__dcqosQuestItemHighlight = highlight

        button:HookScript("OnEnter", function(self)
            if self.__dcqosQuestItemHighlight then
                self.__dcqosQuestItemHighlight:Show()
                self.__dcqosQuestItemHighlight:SetAlpha(0.6)
            end
        end)

        button:HookScript("OnLeave", function(self)
            if self.__dcqosQuestItemHighlight then
                self.__dcqosQuestItemHighlight:SetAlpha(0)
                self.__dcqosQuestItemHighlight:Hide()
            end
        end)
    end

    -- Make sure any legacy decoration we used to add no longer paints over the
    -- icon (older saved state may still hold a reference to the dark BG block).
    if button.__dcqosQuestItemBorder then
        if button.__dcqosQuestItemBorder.Hide then
            button.__dcqosQuestItemBorder:Hide()
        end
        if button.__dcqosQuestItemBorder.SetTexture then
            button.__dcqosQuestItemBorder:SetTexture(nil)
        end
    end

    if button.__dcqosQuestItemBg then
        button.__dcqosQuestItemBg:Hide()
    end

    local iconRegions = CollectQuestItemIconRegions(button)
    local iconRegion = iconRegions[1]
    if not iconRegion and type(button.GetNormalTexture) == "function" then
        iconRegion = button:GetNormalTexture()
        if iconRegion then
            table.insert(iconRegions, iconRegion)
        end
    end

    ApplyQuestItemTexture(button, iconRegion, iconRegions)

    if type(button.GetNormalTexture) == "function" then
        HideQuestItemTextureRegion(button:GetNormalTexture(), iconRegions)
    end
    if type(button.GetPushedTexture) == "function" then
        HideQuestItemTextureRegion(button:GetPushedTexture(), iconRegions)
    end
    if type(button.GetHighlightTexture) == "function" then
        HideQuestItemTextureRegion(button:GetHighlightTexture(), iconRegions)
    end

    local iconAnchor = iconRegion or button

    if iconRegion and iconRegion.SetAlpha then
        iconRegion:SetAlpha(1)
    end
    if iconRegion and iconRegion.Show then
        iconRegion:Show()
    end
    local iconFrameAnchor = button.__dcqosQuestItemFrame or iconAnchor
    if button.__dcqosQuestItemFrame then
        button.__dcqosQuestItemFrame:ClearAllPoints()
        button.__dcqosQuestItemFrame:SetPoint("TOPLEFT", iconAnchor, "TOPLEFT", -2, 2)
        button.__dcqosQuestItemFrame:SetPoint("BOTTOMRIGHT", iconAnchor, "BOTTOMRIGHT", 2, -2)
        if type(button.__dcqosQuestItemFrame.SetBackdropBorderColor) == "function" then
            button.__dcqosQuestItemFrame:SetBackdropBorderColor(0.92, 0.84, 0.66, 0.95)
        end
        button.__dcqosQuestItemFrame:Show()
    end
    if button.__dcqosQuestItemHighlight then
        button.__dcqosQuestItemHighlight:ClearAllPoints()
        button.__dcqosQuestItemHighlight:SetAllPoints(iconFrameAnchor)
    end
    if button.__dcqosQuestItemBorder and button.__dcqosQuestItemBorder.ClearAllPoints then
        -- Legacy decoration: keep it parked off the icon so saved references
        -- can never bleed gold back over the artwork.
        button.__dcqosQuestItemBorder:ClearAllPoints()
        if button.__dcqosQuestItemBorder.Hide then
            button.__dcqosQuestItemBorder:Hide()
        end
    end

    local nameLabel = GetQuestItemNameLabel(button)
    if nameLabel then
        local nameR, nameG, nameB = GetQuestItemNameColor(button)
        UpdateQuestItemNameFrame(button, nameLabel)
        ApplyFontStyle(nameLabel, 11, 1, nameR, nameG, nameB)
    end

    if iconRegion and iconRegion.SetTexCoord then
        iconRegion:SetTexCoord(0.07, 0.93, 0.07, 0.93)
    end
end

local function StyleQuestItems(mapShown)
    if not GetSettings().decorateRewards then
        return
    end

    for _, group in ipairs(ITEM_BUTTON_GROUPS) do
        for index = 1, group.count do
            StyleQuestItemButton(_G[group.prefix .. index])
        end
    end

    for _, name in ipairs(SHARED_ITEM_HIGHLIGHT_NAMES) do
        local source = _G[name]
        local highlight = ResolveTextureRegion(source)
        if highlight and not highlight.__dcqosQuestItemSharedHighlight then
            highlight:SetTexture(QUEST_ITEM_HIGHLIGHT_TEXTURE)
            if highlight.SetBlendMode then
                highlight:SetBlendMode("ADD")
            end
            highlight.__dcqosQuestItemSharedHighlight = true
        end
    end

    if not mapShown then
        return
    end

    local function StyleButtonsInFrame(root, depth)
        if not root or depth > 4 then
            return
        end

        if root.GetObjectType and root:GetObjectType() == "Button" then
            StyleQuestItemButton(root)
        end

        if type(root.GetChildren) ~= "function" then
            return
        end

        local children = { root:GetChildren() }
        for i = 1, #children do
            StyleButtonsInFrame(children[i], depth + 1)
        end
    end

    StyleButtonsInFrame(WorldMapQuestRewardScrollFrame, 0)
    StyleButtonsInFrame(WorldMapQuestDetailScrollFrame, 0)
end

local function StyleActionButtons()
    for _, name in ipairs(ACTION_BUTTON_NAMES) do
        local button = _G[name]
        if button then
            addon:StyleActionButton(button)
        end
    end
end

local function UpdateFrameHeader(frame)
    if not frame then
        return
    end

    local settings = GetSettings()
    local preferStockChrome = UseModernQuestWindowCompatibility()
        or ShouldPreferStockQuestChrome(frame)
    local skin = EnsureFrameSkin(frame)
    local header = EnsureHeader(frame)
    local isShown = frame.IsShown and frame:IsShown()

    if skin then
        local showSkin = settings.retailSkin and isShown and not preferStockChrome
        SetFrameShown(skin, showSkin)
        if showSkin then
            UpdateFrameShell(frame, skin)
        end
        if skin.border then
            skin.border:SetVertexColor(0.24, 0.18, 0.08, showSkin and 0.62 or 0.92)
        end
        if skin.topTint then
            skin.topTint:SetAlpha(showSkin and 0.08 or 0.16)
        end
    end

    if not isShown or preferStockChrome then
        header:Hide()
        return
    end

    local context = ResolveQuestContext(frame)
    header:Show()
    header.title:SetText(DecorateQuestTitle(context and context.title or (QUESTS_LABEL or "Quests"), context and context.questId or nil) or "")
    header.meta:SetText(BuildQuestMeta(context) or "")

    local showFollow = settings.showFollowButton and context and context.showFollow
    SetFrameShown(header.follow, showFollow and true or false)
    LayoutHeader(header, showFollow)

    if showFollow then
        if IsQuestTracked(context) then
            header.follow:SetText("Clear Follow")
        else
            header.follow:SetText("Follow")
        end
        if context.questLogIndex and context.questLogIndex > 0 and addon:GetModule("Navigation") then
            header.follow:Enable()
        else
            header.follow:Disable()
        end
    end

    SetFrameShown(header.divider, settings.retailSkin)
end

local function RefreshAllFrames()
    local preferStockChrome = UseModernQuestWindowCompatibility()
        or ShouldPreferStockQuestChrome(QuestFrame)
        or ShouldPreferStockQuestChrome(QuestLogDetailFrame)

    for _, name in ipairs(ROOT_FRAME_NAMES) do
        local frame = _G[name]
        if frame then
            UpdateFrameHeader(frame)
        end
    end

    UpdateQuestLogChrome()
    UpdateMovableFrames()
    EnsurePortraitAccent()
    if QuestFramePortrait and QuestFramePortrait.__dcqosPortraitAccent then
        local showPortrait = GetSettings().retailSkin
            and not preferStockChrome
            and QuestFrame
            and QuestFrame.IsShown
            and QuestFrame:IsShown()
        SetFrameShown(QuestFramePortrait.__dcqosPortraitAccent, showPortrait and true or false)
    end
end

local function InstallHooks()
    if state.hooksInstalled then
        return
    end

    local hookNames = {
        "QuestInfo_Display",
        "QuestInfo_ShowRewards",
        "QuestLog_Update",
        "QuestLog_UpdateQuestDetails",
        "QuestFrame_SetPortrait",
        "QuestFrameGreetingPanel_OnShow",
        "QuestFrameProgressPanel_OnShow",
        "QuestFrameRewardPanel_OnShow",
    }

    for _, name in ipairs(hookNames) do
        if type(_G[name]) == "function" then
            hooksecurefunc(name, function()
                QueueRefresh(0)
            end)
        end
    end

    InstallWorldMapHooks()
    state.hooksInstalled = true
end

function QuestFrames:Refresh()
    if not GetSettings().enabled then
        return
    end

    -- Only what is on screen is styled. The windows get one more pass after the
    -- last one closed, and one at the start to create their parts.
    local mapShown = WorldMapFrame and WorldMapFrame:IsShown()
    local windowShown = IsShownFrame(QuestLogFrame)
    for _, name in ipairs(ROOT_FRAME_NAMES) do
        windowShown = windowShown or IsShownFrame(_G[name])
    end
    local windowPass = windowShown or state.windowsStyled ~= false
    state.windowsStyled = windowShown and true or false
    if not mapShown and not windowPass then
        return
    end

    state.questRegionLookup = nil

    StyleQuestText()
    if windowPass then
        StyleQuestRowButtons()
        StyleActionButtons()
    end
    if mapShown then
        StyleWorldMapQuestPanels()
    end
    StyleQuestItems(mapShown)
    if windowPass then
        RefreshAllFrames()
    end
end

function QuestFrames.OnInitialize()
    addon:RegisterSettingsKeywords("QuestFrames", {
        "quest",
        "quest frame",
        "retail quest",
        "quest rewards",
        "follow quest",
        "quest greeting",
    })
end

function QuestFrames.OnEnable()
    InstallHooks()

    if state.worldMapRefreshListener and type(addon.RegisterWorldMapRefreshListener) == "function" then
        addon:RegisterWorldMapRefreshListener("QuestFramesWorldMap", state.worldMapRefreshListener)
    end

    -- Re-render the quest log + objective tracker when the tracked quest changes
    -- (3.3.5a has no SUPER_TRACKING_CHANGED event; Navigation broadcasts instead).
    if type(addon.RegisterQuestTrackingListener) == "function" then
        addon:RegisterQuestTrackingListener("QuestFrames", function()
            QueueRefresh(0)
            QueueRefresh(0.05)
        end)
    end

    if not state.eventFrame then
        state.eventFrame = CreateFrame("Frame")
        state.eventFrame:SetScript("OnEvent", function(_, event)
            QueueRefresh(0)
            -- A window that just opened may still be filled by its own handler.
            if event ~= "QUEST_LOG_UPDATE" and event ~= "QUEST_WATCH_UPDATE" then
                QueueRefresh(0.05)
            end
        end)
    end

    state.eventFrame:UnregisterAllEvents()
    state.eventFrame:RegisterEvent("PLAYER_ENTERING_WORLD")
    state.eventFrame:RegisterEvent("QUEST_GREETING")
    state.eventFrame:RegisterEvent("QUEST_DETAIL")
    state.eventFrame:RegisterEvent("QUEST_PROGRESS")
    state.eventFrame:RegisterEvent("QUEST_COMPLETE")
    state.eventFrame:RegisterEvent("QUEST_FINISHED")
    state.eventFrame:RegisterEvent("QUEST_LOG_UPDATE")
    state.eventFrame:RegisterEvent("QUEST_WATCH_UPDATE")
    state.eventFrame:RegisterEvent("SUPER_TRACKING_CHANGED")

    QueueRefresh(0)
    QueueRefresh(0.10)
end

function QuestFrames.OnDisable()
    if type(addon.UnregisterWorldMapRefreshListener) == "function" then
        addon:UnregisterWorldMapRefreshListener("QuestFramesWorldMap")
    end

    if state.eventFrame then
        state.eventFrame:UnregisterAllEvents()
    end

    for _, name in ipairs(ROOT_FRAME_NAMES) do
        local frame = _G[name]
        if frame and frame.__dcqosQuestSkin then
            frame.__dcqosQuestSkin:Hide()
        end
        if frame and frame.__dcqosQuestHeader then
            frame.__dcqosQuestHeader:Hide()
        end
    end

    if QuestFramePortrait and QuestFramePortrait.__dcqosPortraitAccent then
        QuestFramePortrait.__dcqosPortraitAccent:Hide()
    end

    if QuestLogFrame and QuestLogFrame.__dcqosQuestLogChrome then
        QuestLogFrame.__dcqosQuestLogChrome:Hide()
    end

    for _, handle in pairs(state.movableHandles) do
        if handle then
            handle:Hide()
        end
    end
end

function QuestFrames.CreateSettings(parent)
    local settings = GetSettings()

    local title = parent:CreateFontString(nil, "ARTWORK", "GameFontNormalLarge")
    title:SetPoint("TOPLEFT", 16, -16)
    title:SetText("Quest Frames")

    local desc = parent:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    desc:SetPoint("TOPLEFT", title, "BOTTOMLEFT", 0, -8)
    desc:SetWidth(420)
    desc:SetJustifyH("LEFT")
    desc:SetText("Retail-inspired skinning for the main quest, greeting, progress, reward, and quest-detail frames, plus direct follow controls that reuse DC-QOS Navigation.")

    local yOffset = -76

    local retailSkin = addon:CreateCheckbox(parent)
    retailSkin:SetPoint("TOPLEFT", 16, yOffset)
    retailSkin.Text:SetText("Use retail quest frame shell")
    retailSkin:SetChecked(settings.retailSkin)
    retailSkin:SetScript("OnClick", function(self)
        addon:SetSetting("questFrames.retailSkin", self:GetChecked())
        QueueRefresh(0)
    end)
    yOffset = yOffset - 28

    local showIds = addon:CreateCheckbox(parent)
    showIds:SetPoint("TOPLEFT", 16, yOffset)
    showIds.Text:SetText("Show quest IDs in quest headers")
    showIds:SetChecked(settings.showQuestIds)
    showIds:SetScript("OnClick", function(self)
        addon:SetSetting("questFrames.showQuestIds", self:GetChecked())
        QueueRefresh(0)
    end)
    yOffset = yOffset - 28

    local showLevels = addon:CreateCheckbox(parent)
    showLevels:SetPoint("TOPLEFT", 16, yOffset)
    showLevels.Text:SetText("Show quest levels in quest headers")
    showLevels:SetChecked(settings.showQuestLevels)
    showLevels:SetScript("OnClick", function(self)
        addon:SetSetting("questFrames.showQuestLevels", self:GetChecked())
        QueueRefresh(0)
    end)
    yOffset = yOffset - 28

    local showFollow = addon:CreateCheckbox(parent)
    showFollow:SetPoint("TOPLEFT", 16, yOffset)
    showFollow.Text:SetText("Show Follow button on quest detail views")
    showFollow:SetChecked(settings.showFollowButton)
    showFollow:SetScript("OnClick", function(self)
        addon:SetSetting("questFrames.showFollowButton", self:GetChecked())
        QueueRefresh(0)
    end)
    yOffset = yOffset - 28

    local decorateRewards = addon:CreateCheckbox(parent)
    decorateRewards:SetPoint("TOPLEFT", 16, yOffset)
    decorateRewards.Text:SetText("Retouch reward and required-item buttons")
    decorateRewards:SetChecked(settings.decorateRewards)
    decorateRewards:SetScript("OnClick", function(self)
        addon:SetSetting("questFrames.decorateRewards", self:GetChecked())
        QueueRefresh(0)
    end)
    yOffset = yOffset - 28

    local accentTracked = addon:CreateCheckbox(parent)
    accentTracked:SetPoint("TOPLEFT", 16, yOffset)
    accentTracked.Text:SetText("Accent the currently followed quest")
    accentTracked:SetChecked(settings.accentTrackedQuest)
    accentTracked:SetScript("OnClick", function(self)
        addon:SetSetting("questFrames.accentTrackedQuest", self:GetChecked())
        QueueRefresh(0)
    end)

    return yOffset - 50
end

addon:RegisterModule("QuestFrames", QuestFrames)