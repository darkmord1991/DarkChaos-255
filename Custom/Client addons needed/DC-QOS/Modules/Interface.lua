-- ============================================================
-- DC-QoS: Interface Module
-- ============================================================
-- Interface and UI enhancements
-- Adapted from Leatrix Plus for WoW 3.3.5a compatibility
-- ============================================================

local addon = DCQOS

-- ============================================================
-- Module Configuration
-- ============================================================
local Interface = {
    displayName = "Interface",
    settingKey = "interface",
    icon = "Interface\\Icons\\INV_Misc_EngGizmos_01",
}

-- Event frames storage for cleanup (must be defined before functions that use it)
local eventFrames = {}
local zoomSettingHookRegistered = false
local questLevelHookRegistered = false

local combatPlatesState = { active = false, previousShowEnemies = nil }
local gryphonState = { active = false, leftShown = nil, rightShown = nil }
local minimapState = { active = false, mouseWheelEnabled = nil, onMouseWheel = nil, zoomInShown = nil, zoomOutShown = nil }
local cameraZoomState = { active = false, previousMaxFactor = nil }
local buffFrameState = {
    active = false,
    pendingRestore = false,
    restoreFrame = nil,
    offsetX = 0,
    offsetY = 0,
    buffPoint = nil,
    tempEnchantPoint = nil,
}

local function GetManagedEventFrame(key)
    if not eventFrames[key] then
        eventFrames[key] = CreateFrame("Frame")
    end
    return eventFrames[key]
end

local function CapturePoint(frame)
    if not frame or not frame.GetPoint then
        return nil
    end

    local point, relativeTo, relativePoint, x, y = frame:GetPoint()
    if not point then
        return nil
    end

    return {
        point = point,
        relativeTo = relativeTo,
        relativePoint = relativePoint,
        x = x or 0,
        y = y or 0,
    }
end

local function RestorePoint(frame, pointData)
    if not frame or not pointData then
        return
    end

    frame:ClearAllPoints()
    frame:SetPoint(
        pointData.point,
        pointData.relativeTo,
        pointData.relativePoint,
        pointData.x or 0,
        pointData.y or 0
    )
end

local function SafeSetCVar(name, value)
    if type(SetCVar) ~= "function" then
        return false
    end

    local ok = pcall(SetCVar, name, value)
    return ok and true or false
end

local function GetClampedZoomFactor(value)
    local zoom = tonumber(value) or 4
    if zoom < 1 then
        zoom = 1
    elseif zoom > 4 then
        zoom = 4
    end
    return math.floor((zoom * 10) + 0.5) / 10
end

-- ============================================================
-- Combat Nameplates
-- ============================================================
local function SetupCombatPlates()
    local settings = addon.settings.interface
    if not settings.enabled or not settings.combatPlates then return end

    local frame = GetManagedEventFrame("combatPlates")
    frame:UnregisterAllEvents()
    frame:SetScript("OnEvent", nil)

    if addon.settings.nameplatesPlus and addon.settings.nameplatesPlus.enabled then
        SafeSetCVar("nameplateShowEnemies", "1")
        combatPlatesState.active = false
        combatPlatesState.previousShowEnemies = nil
        return
    end

    if not combatPlatesState.active and type(GetCVar) == "function" then
        combatPlatesState.previousShowEnemies = GetCVar("nameplateShowEnemies")
    end
    combatPlatesState.active = true

    frame:RegisterEvent("PLAYER_REGEN_DISABLED")  -- Enter combat
    frame:RegisterEvent("PLAYER_REGEN_ENABLED")   -- Leave combat
    frame:SetScript("OnEvent", function(self, event)
        if event == "PLAYER_REGEN_DISABLED" then
            SafeSetCVar("nameplateShowEnemies", "1")
        else
            SafeSetCVar("nameplateShowEnemies", "0")
        end
    end)
    
    -- Set initial state based on current combat status
    if UnitAffectingCombat("player") then
        SafeSetCVar("nameplateShowEnemies", "1")
    else
        SafeSetCVar("nameplateShowEnemies", "0")
    end
end

-- ============================================================
-- Auto Quest Watch
-- ============================================================
local function SetupAutoQuestWatch()
    local settings = addon.settings.interface
    if not settings.enabled or not settings.autoQuestWatch then return end

    local frame = GetManagedEventFrame("autoQuestWatch")
    frame:UnregisterAllEvents()
    frame:RegisterEvent("QUEST_ACCEPTED")
    frame:SetScript("OnEvent", function(self, event, questLogIndex, questId)
        if questLogIndex then
            AddQuestWatch(questLogIndex)
        end
    end)
end

-- ============================================================
-- Quest Level Text + Objectives tracker (WoW Forever rules)
-- ============================================================
-- The stock 3.3.5 WatchFrame keeps doing the layout; this pass runs after each
-- WatchFrame_Update and changes what Forever's Blizzard_QuestObjectiveTracker
-- does differently.
--
-- How stock lays quests out: each watched quest is a run of loose
-- WatchFrameLine frames chained under WatchFrameLines - the title, one line per
-- UNFINISHED objective, then a money line; or the title and one completion line
-- once the quest is complete. There is no per-quest frame. The only per-quest
-- record is the link button over the title: .type "QUEST", .index = watch index,
-- .startLine/.lastLine = the quest's range in WATCHFRAME_QUESTLINES.
-- WatchFrameItem<N> are the quest ITEM buttons, and N counts only the quests
-- that have an item, so they are never quest rows.
--
-- Differences from Forever this pass removes:
--  * Finished objectives stay listed, grey with a check, in objective order
--    (Forever's "Complete" lines). Stock drops them, so an incomplete quest
--    whose listed objectives are all done - the last requirement is one the
--    client cannot list, such as a scripted event - showed only its title.
--  * A complete quest whose completion text and objectives text are both
--    empty (the client falls back from one to the other) says "Ready for
--    turn-in" instead of showing an empty line. A failed quest says "Failed".
--  * The header shows only while a quest block is drawn. Stock shows
--    "Objectives (N)" whenever a quest is WATCHED, even when every one was
--    filtered out or did not fit, and collapses the empty frame under it.
--  * Titles read "[level] Title", with "+" for elite quests, like Forever's
--    quest title prefix.
-- Added lines are kept only while the tracker still fits above WatchFrame's
-- bottom edge, the same rule stock uses to stop adding quests.
local function SetupQuestLevelText()
    if questLevelHookRegistered then return end
    questLevelHookRegistered = true

    local function StripQuestLevelPrefix(text)
        if type(text) ~= "string" then
            return text
        end
        return (text:gsub("^%[%d+%+?%]%s*", ""))
    end

    -- Everything for the tracker hangs off one table: Lua 5.1 allows 200
    -- locals per function.
    local T = {
        extraLines = {},
        usedExtra = 0,
        READY_TEXT = QUEST_WATCH_QUEST_READY or "Ready for turn-in",
        FAILED_TEXT = FAILED or "Failed",
        -- Forever's OBJECTIVE_TRACKER_COLOR "Complete" and "Failed"
        -- (DIM_RED_FONT_COLOR). "Normal" is the stock line default.
        COLOR_COMPLETE = { 0.6, 0.6, 0.6 },
        COLOR_FAILED = { 0.8, 0.1, 0.1 },
        CHECK_DASH = "|TInterface\\Buttons\\UI-CheckBox-Check:12:12:0:0|t",
    }

    function T.LineHeight()
        return WATCHFRAME_LINEHEIGHT or 16
    end

    function T.AcquireLine()
        T.usedExtra = T.usedExtra + 1
        local line = T.extraLines[T.usedExtra]
        if not line then
            -- WatchFrameLineTemplate finds its dash and text through $parent,
            -- so the line needs a global name.
            line = CreateFrame("Frame", "DCQOSWatchFrameExtraLine" .. T.usedExtra, WatchFrameLines,
                "WatchFrameLineTemplate")
            T.extraLines[T.usedExtra] = line
        end
        line:Reset()
        return line
    end

    function T.ReleaseLines()
        for i = 1, #T.extraLines do
            T.extraLines[i]:Hide()
        end
        T.usedExtra = 0
    end

    function T.ReverseObjective(text)
        if type(WatchFrame_ReverseQuestObjective) == "function" then
            return WatchFrame_ReverseQuestObjective(text)
        end
        return text
    end

    function T.FillLine(line, text, color, dash, narrowForItem)
        line.dash:SetText(dash)
        line.text:SetText(text)
        line.text:SetTextColor(color[1], color[2], color[3])
        local usedWidth = line.dash:GetStringWidth() or 0
        if narrowForItem then
            usedWidth = usedWidth + (WATCHFRAME_ITEM_WIDTH or 33)
        end
        line.text:SetWidth((WATCHFRAME_MAXLINEWIDTH or 192) - usedWidth)
        local textHeight = line.text:GetHeight() or 0
        if textHeight > T.LineHeight() then
            line:SetHeight(textHeight + 4)
        end
        line:Show()
    end

    function T.Chain(frame, previous, offset)
        frame:SetPoint("TOPRIGHT", previous, "BOTTOMRIGHT", 0, offset)
        frame:SetPoint("TOPLEFT", previous, "BOTTOMLEFT", 0, offset)
    end

    function T.ApplyTitlePrefix(titleLine, title, level, questTag)
        level = tonumber(level)
        local text = titleLine and titleLine.text
        if not text or not level or level <= 0 then
            return
        end

        local width = text:GetWidth() or 0
        if width <= 0 then
            return
        end

        local elite = (ELITE and questTag == ELITE) and "+" or ""
        local plainWidth = text:GetStringWidth() or 0
        text:SetText(string.format("[%d%s] %s", level, elite, StripQuestLevelPrefix(title)))
        local prefixedWidth = text:GetStringWidth() or 0

        -- Stock sized the line for the plain title (one line, or two at
        -- WATCHFRAME_MULTIPLE_LINEHEIGHT). Keep the prefix only while it needs
        -- no more lines than that; otherwise it would draw over the next line.
        local fits = prefixedWidth <= width or (plainWidth > width and prefixedWidth <= width * 2 - 20)
        if not fits then
            text:SetText(title)
        end
    end

    -- Display order of a quest's objectives with the finished ones put back:
    -- { stockIndex = n } keeps the n-th stock line, { text = ... } is a
    -- finished objective. nil = leave the block exactly as stock drew it.
    function T.ObjectiveEntries(questIndex, stockLineCount)
        local entries = {}
        local unfinished = 0
        local anyFinished = false
        local numObjectives = GetNumQuestLeaderBoards(questIndex) or 0
        for j = 1, numObjectives do
            local text, _, finished = GetQuestLogLeaderBoard(j, questIndex)
            if finished then
                if type(text) == "string" and text ~= "" then
                    table.insert(entries, { text = T.ReverseObjective(text) })
                    anyFinished = true
                end
            else
                unfinished = unfinished + 1
                table.insert(entries, { stockIndex = unfinished })
            end
        end

        local requiredMoney = GetQuestLogRequiredMoney(questIndex) or 0
        local hasMoneyLine = requiredMoney > (GetMoney() or 0)
        if hasMoneyLine then
            table.insert(entries, { stockIndex = unfinished + 1 })
        end

        -- Stock draws one line per unfinished objective plus the money line.
        -- Anything else (stock forced the quest "complete" because the client
        -- lists no objective for it, or the data changed) is left alone.
        if not anyFinished or unfinished + (hasMoneyLine and 1 or 0) ~= stockLineCount then
            return nil
        end
        return entries
    end

    -- Put the block's lines back into the plain stock chain.
    function T.RestoreBlock(block)
        local previous = block.titleLine
        for i = 1, #block.stockLines do
            local line = block.stockLines[i]
            if block.hidStock then
                line:Show()
            end
            T.Chain(line, previous, WATCHFRAMELINES_FONTSPACING or 0)
            previous = line
        end
        for i = 1, #block.extras do
            block.extras[i]:Hide()
        end
        block.chainEnd = previous
        if block.nextTitle then
            T.Chain(block.nextTitle, previous, -(WATCHFRAME_QUEST_OFFSET or 10))
        end
        block.decorated = false
    end

    function T.DecorateBlock(block, settings)
        local questIndex = GetQuestIndexForWatch(block.button.index)
        if not questIndex then
            return
        end

        local title, level, questTag, _, isHeader, _, isComplete = GetQuestLogTitle(questIndex)
        if not title or isHeader then
            return
        end

        if settings.questLevelText then
            T.ApplyTitlePrefix(block.titleLine, title, level, questTag)
        end

        if isComplete == 1 then
            local line = block.stockLines[1]
            local text = line and line.text:GetText()
            if #block.stockLines == 1 and (text == nil or text == "") then
                line.text:SetText(T.READY_TEXT)
                line.text:SetTextColor(T.COLOR_COMPLETE[1], T.COLOR_COMPLETE[2], T.COLOR_COMPLETE[3])
                line.dash:Hide()
            end
            return
        end

        local entries
        if isComplete == -1 then
            entries = { { text = T.FAILED_TEXT, color = T.COLOR_FAILED, dash = "" } }
            block.hidStock = true
        elseif settings.trackerFinishedObjectives ~= false then
            entries = T.ObjectiveEntries(questIndex, #block.stockLines)
        end
        if not entries then
            return
        end

        if block.hidStock then
            for i = 1, #block.stockLines do
                block.stockLines[i]:Hide()
            end
        end

        -- Stock narrows the first two visual lines for the quest item button.
        local _, item = GetQuestLogSpecialItemInfo(questIndex)
        local visualLines = block.titleLine:GetHeight() > T.LineHeight() and 2 or 1
        local previous = block.titleLine
        for _, entry in ipairs(entries) do
            local frame
            if entry.stockIndex then
                frame = block.stockLines[entry.stockIndex]
            else
                frame = T.AcquireLine()
                T.FillLine(frame, entry.text, entry.color or T.COLOR_COMPLETE, entry.dash or T.CHECK_DASH,
                    item ~= nil and visualLines < 2)
                table.insert(block.extras, frame)
            end
            T.Chain(frame, previous, WATCHFRAMELINES_FONTSPACING or 0)
            visualLines = visualLines + (frame:GetHeight() > T.LineHeight() and 2 or 1)
            previous = frame
        end

        block.chainEnd = previous
        if block.nextTitle then
            T.Chain(block.nextTitle, previous, -(WATCHFRAME_QUEST_OFFSET or 10))
        end
        block.decorated = true
    end

    function T.CollectBlocks()
        local blocks = {}
        local questLines = WATCHFRAME_QUESTLINES
        if type(WATCHFRAME_LINKBUTTONS) ~= "table" or type(questLines) ~= "table" then
            return blocks
        end

        for _, button in ipairs(WATCHFRAME_LINKBUTTONS) do
            local startLine = tonumber(button.startLine)
            local lastLine = tonumber(button.lastLine)
            if button.type == "QUEST" and tonumber(button.index) and startLine and lastLine
                and questLines[startLine] then
                local block = {
                    button = button,
                    titleLine = questLines[startLine],
                    stockLines = {},
                    extras = {},
                    nextTitle = questLines[lastLine + 1],
                }
                for i = startLine + 1, lastLine do
                    if questLines[i] then
                        table.insert(block.stockLines, questLines[i])
                    end
                end
                block.chainEnd = block.stockLines[#block.stockLines] or block.titleLine
                block.startLine = startLine
                table.insert(blocks, block)
            end
        end

        table.sort(blocks, function(a, b)
            return a.startLine < b.startLine
        end)
        return blocks
    end

    function T.Overflows(blocks)
        local last = blocks[#blocks]
        local bottom = last and last.chainEnd and last.chainEnd:GetBottom()
        local frameBottom = WatchFrame:GetBottom()
        return bottom and frameBottom and bottom < frameBottom
    end

    function T.SyncHeader()
        if not (WatchFrameHeader and WatchFrameHeader:IsShown()) then
            return
        end
        -- nextOffset is where the next handler would start; still at the
        -- initial offset means no handler drew a line.
        if (WatchFrame.nextOffset or 0) >= (WATCHFRAME_INITIAL_OFFSET or 0) then
            WatchFrameHeader:Hide()
            if WatchFrameCollapseExpandButton then
                WatchFrameCollapseExpandButton:Hide()
            end
        end
    end

    function T.Pass()
        if not WatchFrame or WatchFrame.updating then
            return
        end

        T.ReleaseLines()
        local settings = addon.settings and addon.settings.interface
        if not settings or not settings.enabled then
            return
        end

        local blocks = T.CollectBlocks()
        for i = 1, #blocks do
            T.DecorateBlock(blocks[i], settings)
        end

        -- Undo the latest decorated blocks until the tracker fits again.
        local index = #blocks
        while index > 0 and T.Overflows(blocks) do
            if blocks[index].decorated then
                T.RestoreBlock(blocks[index])
            end
            index = index - 1
        end

        T.SyncHeader()
    end

    -- Hook the quest log title button update
    hooksecurefunc("QuestLog_Update", function()
        local settings = addon.settings and addon.settings.interface
        if not settings or not settings.enabled or not settings.questLevelText then
            return
        end

        local numQuests = QUESTS_DISPLAYED or 6
        for i = 1, numQuests do
            local questLogTitle = _G["QuestLogTitle" .. i]
            if questLogTitle then
                local questIndex = questLogTitle:GetID()
                local title, level, _, _, isHeader = GetQuestLogTitle(questIndex)

                if title and not isHeader then
                    local baseTitle = StripQuestLevelPrefix(title)
                    local displayTitle = baseTitle
                    if type(level) == "number" and level > 0 then
                        displayTitle = string.format("[%d] %s", level, baseTitle)
                    end

                    if type(questLogTitle.GetText) == "function"
                        and type(questLogTitle.SetText) == "function"
                        and questLogTitle:GetText() ~= displayTitle then
                        questLogTitle:SetText(displayTitle)
                    end
                end
            end
        end
    end)

    if type(WatchFrame_Update) == "function" then
        -- Runs right after every stock layout, so the pass always starts from
        -- the plain stock chain. Never call T.Pass on its own: it relies on
        -- stock having re-anchored its lines first.
        hooksecurefunc("WatchFrame_Update", T.Pass)
        pcall(WatchFrame_Update)
    end
end

-- ============================================================
-- Hide Gryphons (MainMenuBar art)
-- ============================================================
local function SetupHideGryphons()
    local settings = addon.settings.interface
    if not settings.enabled or not settings.hideGryphons then return end

    if not gryphonState.active then
        if MainMenuBarLeftEndCap and MainMenuBarLeftEndCap.IsShown then
            gryphonState.leftShown = MainMenuBarLeftEndCap:IsShown()
        end
        if MainMenuBarRightEndCap and MainMenuBarRightEndCap.IsShown then
            gryphonState.rightShown = MainMenuBarRightEndCap:IsShown()
        end
    end
    gryphonState.active = true
    
    if MainMenuBarLeftEndCap then
        MainMenuBarLeftEndCap:Hide()
    end
    if MainMenuBarRightEndCap then
        MainMenuBarRightEndCap:Hide()
    end
end

-- ============================================================
-- Buff/Aura Frame Position
-- ============================================================
-- Vertical inset reserved for the DC-InfoBar: everything we place along the
-- top edge hangs off UIParent shifted down by this amount so nothing crosses
-- into the bar. When the bar frame isn't created yet (addon load order) we
-- assume its default height rather than anchoring to the screen top, so the
-- frames never start underneath it and get corrected to the exact height by
-- the delayed re-applies.
local function GetTopBarInset()
    local bar = _G.DCInfoBarFrame
    if bar and bar:IsShown() then
        local bottom = bar:GetBottom()
        local screenTop = UIParent:GetTop() or UIParent:GetHeight()
        if bottom and screenTop and bottom > screenTop * 0.5 then
            return bottom - screenTop
        end
        return 0 -- bar docked to the bottom of the screen
    end
    return -22 -- DC-InfoBar default height
end
-- Modules/Minimap.lua hangs MinimapCluster off the same inset, so the minimap
-- and the auras beside it stay level under the bar.
addon.GetTopBarInset = GetTopBarInset

-- Horizontal clearance for the minimap button ring. The Minimap module lays the
-- stock buttons and every addon icon out on a ring around the map that the
-- player can drag them along (Modules/Minimap.lua, ButtonRing), and the cluster
-- is scaled by the user's minimap size setting, so how far left those buttons
-- reach is not a constant we can bake into the default offset. Measure it
-- instead and keep the aura columns clear of it -- stock anchors the debuff row
-- off TemporaryEnchantFrame at -180, right underneath the icons, so a lone
-- debuff (Deserter after a dungeon drop) lands behind them. Never nudges right
-- of the configured offset, only further left.
local BUFF_MINIMAP_GAP = 8

-- Buttons on or beside the minimap all sit in this size window; anything
-- outside it is cluster chrome (backdrop, zone text) that would drag the
-- measurement far past the actual icons.
local MINIMAP_ICON_MIN_SIZE = 16
local MINIMAP_ICON_MAX_SIZE = 48

-- Stock buttons on the ring that are nested under MinimapBackdrop rather than
-- being direct children of the map, so the child scan below would miss them.
local MINIMAP_RING_BUTTONS = {
    "MiniMapTracking",
    "MiniMapBattlefieldFrame",
    "MiniMapWorldMapButton",
    "MiniMapLFGFrame",
    "GameTimeFrame",
    "MiniMapMailFrame",
    "MinimapZoomIn",
    "MinimapZoomOut",
}

local buffSettingHookRegistered = false

local function GetLeftInUIParentUnits(frame)
    if not frame or type(frame.GetLeft) ~= "function" then return nil end

    local left = frame:GetLeft()
    if not left then return nil end

    local scale = (type(frame.GetEffectiveScale) == "function" and frame:GetEffectiveScale()) or 1
    local uiScale = (UIParent and UIParent:GetEffectiveScale()) or 1
    if not uiScale or uiScale <= 0 then return nil end

    return left * scale / uiScale
end

local function IsMinimapIconLike(frame)
    -- IsVisible, not IsShown: a button under a hidden parent takes no space.
    -- The alpha check drops the world map button, which the Minimap module
    -- keeps shown but fully faded when "Hide world map button" is on.
    if not frame or type(frame.IsVisible) ~= "function" or not frame:IsVisible() then return false end
    if type(frame.GetAlpha) == "function" and frame:GetAlpha() <= 0 then return false end
    if frame == Minimap or frame == MinimapCluster then return false end

    local w = (type(frame.GetWidth) == "function" and frame:GetWidth()) or 0
    local h = (type(frame.GetHeight) == "function" and frame:GetHeight()) or 0

    return w >= MINIMAP_ICON_MIN_SIZE and w <= MINIMAP_ICON_MAX_SIZE
        and h >= MINIMAP_ICON_MIN_SIZE and h <= MINIMAP_ICON_MAX_SIZE
end

-- Left-most edge any minimap icon reaches, expressed the way the buff anchor
-- wants it: an offset from UIParent's right edge. nil when nothing measurable
-- is up yet (early login, minimap not laid out).
local function GetMinimapClearanceOffsetX()
    if not (UIParent and Minimap) then return nil end

    local screenRight = UIParent:GetRight()
    if not screenRight then return nil end

    local leftMost

    local function consider(frame)
        if not IsMinimapIconLike(frame) then return end
        local left = GetLeftInUIParentUnits(frame)
        if left and (not leftMost or left < leftMost) then
            leftMost = left
        end
    end

    local function scan(parent)
        if not parent or type(parent.GetChildren) ~= "function" then return end
        local children = { parent:GetChildren() }
        for i = 1, #children do
            consider(children[i])
        end
    end

    for i = 1, #MINIMAP_RING_BUTTONS do
        consider(_G[MINIMAP_RING_BUTTONS[i]])
    end
    scan(Minimap)
    scan(MinimapCluster)

    if not leftMost then return nil end

    -- Stay inside the option slider's floor so the auras can never be pushed
    -- somewhere the user cannot drag them back from.
    return math.max(-400, math.floor(leftMost - screenRight - BUFF_MINIMAP_GAP))
end

-- Cached because the SetPoint hook below runs every frame while a temporary
-- weapon enchant is up; only the (event/timer driven) re-applies re-measure.
local function ResolveBuffFrameOffsetX()
    local offsetX = buffFrameState.offsetX or 0

    local clearance = GetMinimapClearanceOffsetX()
    if clearance and clearance < offsetX then
        offsetX = clearance
    end

    buffFrameState.resolvedOffsetX = offsetX
    return offsetX
end

-- The InfoBar inset, cached like resolvedOffsetX: GetTopBarInset reads two
-- screen rects, and the anchor hook below runs every frame. The full
-- re-applies and the 4 Hz layout driver re-read it.
local function ResolveTopBarInset()
    local inset = GetTopBarInset()
    buffFrameState.resolvedTopInset = inset
    return inset
end

-- Anchor offsets come back from GetPoint as the client's 32-bit floats.
local function SameOffset(a, b)
    return a ~= nil and b ~= nil and math.abs(a - b) < 0.01
end

-- True when `frame` hangs by its TOPRIGHT, and only by it, off relativeTo's
-- TOPRIGHT at (offsetX, offsetY): re-anchoring it there again would only cost
-- a layout pass.
local function IsAnchoredTopRight(frame, relativeTo, offsetX, offsetY)
    if type(frame.GetNumPoints) ~= "function" or frame:GetNumPoints() ~= 1 then
        return false
    end

    local point, anchor, relativePoint, x, y = frame:GetPoint(1)
    return point == "TOPRIGHT" and anchor == relativeTo and relativePoint == "TOPRIGHT"
        and SameOffset(x, offsetX) and SameOffset(y, offsetY)
end

-- BuffFrame and TemporaryEnchantFrame have to move as one unit. Stock
-- BuffFrame.lua anchors only the FIRST buff row to BuffFrame; row two
-- (BuffButton_UpdateAnchors, index == BUFFS_PER_ROW+1) and the entire debuff
-- row (DebuffButton_UpdateAnchors, index == 1) hang off TempEnchant1, a child
-- of TemporaryEnchantFrame. The two are independent top-level frames, so the
-- instant one carries a different offset than the other, row two slides out of
-- line with row one on screen. Never SetPoint one of them on its own -- but a
-- frame that already sits on the pin is left alone.
local function PinAuraFrames(offsetX, offsetY)
    if BuffFrame and not IsAnchoredTopRight(BuffFrame, UIParent, offsetX, offsetY) then
        BuffFrame._dcqosRepositioning = true
        BuffFrame:ClearAllPoints()
        BuffFrame:SetPoint("TOPRIGHT", UIParent, "TOPRIGHT", offsetX, offsetY)
        BuffFrame._dcqosRepositioning = nil
    end

    if TemporaryEnchantFrame
        and not IsAnchoredTopRight(TemporaryEnchantFrame, UIParent, offsetX, offsetY) then
        TemporaryEnchantFrame._dcqosRepositioning = true
        TemporaryEnchantFrame:ClearAllPoints()
        TemporaryEnchantFrame:SetPoint("TOPRIGHT", UIParent, "TOPRIGHT", offsetX, offsetY)
        TemporaryEnchantFrame._dcqosRepositioning = nil
    end
end

-- Offsets the anchor hooks re-apply. resolvedOffsetX is a measurement, so it
-- must not be re-derived every frame -- but when it has been invalidated,
-- measure once and cache instead of falling back to the raw setting: that
-- fallback is what let BuffFrame snap to the configured offset while
-- TemporaryEnchantFrame stayed on the (further left) measured one. The
-- InfoBar inset is cached the same way (ResolveTopBarInset).
local function CurrentAuraOffsets()
    local offsetX = buffFrameState.resolvedOffsetX
    if not offsetX then
        offsetX = ResolveBuffFrameOffsetX()
    end

    local inset = buffFrameState.resolvedTopInset
    if not inset then
        inset = ResolveTopBarInset()
    end

    return offsetX, inset + buffFrameState.offsetY
end

-- Stock TemporaryEnchantFrame_OnUpdate re-anchors BuffFrame every frame while
-- no weapon enchant is up (TemporaryEnchantFrame_Hide), so this hook is hot.
-- It re-pins whichever of the two frames is off the pin, from cached offsets
-- (no screen-rect reads here); the 4 Hz layout driver re-reads the InfoBar
-- inset, which keeps the rows aligned when its height changes between full
-- re-applies.
local function InstallAuraAnchorHook(frame)
    if not frame or frame._dcqosAnchorHooked then return end

    frame._dcqosAnchorHooked = true
    hooksecurefunc(frame, "SetPoint", function(self)
        if not buffFrameState.active or self._dcqosRepositioning then return end
        PinAuraFrames(CurrentAuraOffsets())
    end)
end

-- Pinning both frames is not enough on its own: stock only ever aligns them by
-- accident. TempEnchant1 is the anchor for the second buff row AND for the
-- whole debuff block, so those rows track the temporary-enchant slot rather
-- than the buff block -- which is why they wander right, into the minimap
-- button column that the buff block itself is measured to clear.
--
-- Re-anchor the two row-heads onto BuffFrame instead. Vertical geometry is
-- reproduced exactly as stock computed it (TempEnchant1 sits one button height
-- below BuffFrame's top, so every stock offset is restated with that height
-- folded in); only the horizontal reference changes, so every row now
-- right-aligns to the same edge as row one.
-- Patching only the row heads still left rows 2+ chained through TempEnchant1,
-- so every aura button is now placed directly on a grid hung off BuffFrame.
-- Column and row come from the button's own index, so nothing depends on where
-- a previous button, or the temporary-enchant frame, happens to sit.
--
-- The grid reproduces stock geometry exactly: 5px between columns
-- (BuffButton_UpdateAnchors "RIGHT"/"LEFT" -5), BUFF_ROW_SPACING between rows,
-- and one empty row between the last buff row and the first debuff row (stock
-- leaves that gap so buff duration text has somewhere to go).
local AURA_COLUMN_GAP = 5
local auraGridHookInstalled = false
local auraGridHooks = {}
local auraGridPlacements = 0

local function AuraButtonSize(button)
    local w = button and button:GetWidth()
    local h = button and button:GetHeight()
    if not w or w <= 0 then w = 30 end
    if not h or h <= 0 then h = 30 end
    return w, h
end

-- BuffFrame_Update places every aura twice (the per-button hook, then the full
-- sweep) and the 4 Hz driver sweeps them all again, so a button that already
-- sits on its grid slot is left alone; only a real move re-anchors it (and
-- counts as a placement in /dcqos auras).
local function PlaceAuraButton(button, column, row, spacing)
    local w, h = AuraButtonSize(button)
    local x = -(column * (w + AURA_COLUMN_GAP))
    local y = -(row * (h + spacing))
    if IsAnchoredTopRight(button, BuffFrame, x, y) then
        return
    end

    auraGridPlacements = auraGridPlacements + 1
    button:ClearAllPoints()
    button:SetPoint("TOPRIGHT", BuffFrame, "TOPRIGHT", x, y)
end

-- TemporaryEnchantFrame now shares BuffFrame's right edge (it has to, or the
-- enchant icons sit in the minimap button column), which means the enchant
-- buttons occupy the first grid slots of row one. Buffs are shifted right past
-- them -- the same "slack" later clients apply -- so nothing overlaps.
local function VisibleEnchantCount()
    local count = 0
    for i = 1, 2 do
        local button = _G["TempEnchant" .. i]
        if button and button:IsShown() then
            count = count + 1
        end
    end
    return count
end

local function PlaceBuffButton(buttonName, index)
    if not buffFrameState.active or not BuffFrame then return end
    if buttonName ~= "BuffButton" then return end

    local button = _G[buttonName .. index]
    if not button then return end

    local perRow = BUFFS_PER_ROW or 8
    local slot = (index - 1) + VisibleEnchantCount()

    PlaceAuraButton(button, slot % perRow, math.floor(slot / perRow), BUFF_ROW_SPACING or 0)
end

local function PlaceDebuffButton(buttonName, index)
    if not buffFrameState.active or not BuffFrame then return end

    local button = _G[buttonName .. index]
    if not button then return end

    local perRow = BUFFS_PER_ROW or 8
    local buffRows = math.ceil(((BUFF_ACTUAL_DISPLAY or 0) + VisibleEnchantCount()) / perRow)
    local row = math.max(1, buffRows) + 1 + math.floor((index - 1) / perRow)

    PlaceAuraButton(button, (index - 1) % perRow, row, BUFF_ROW_SPACING or 0)
end

-- Sweep every visible aura button onto the grid. The per-button hooks above
-- handle the normal path, but this pass owes nothing to them: it is what makes
-- the layout hold even if stock re-anchors a button through a path we do not
-- hook, and it also covers the enchant slack changing (applying or losing a
-- weapon enchant never fires UNIT_AURA, so nothing else would re-run).
local function RelayoutAllAuras()
    if not buffFrameState.active or not BuffFrame then return end

    local perRow = BUFFS_PER_ROW or 8
    local spacing = BUFF_ROW_SPACING or 0
    local enchants = VisibleEnchantCount()

    local buffs = 0
    for i = 1, (BUFF_MAX_DISPLAY or 32) do
        local button = _G["BuffButton" .. i]
        if button and button:IsShown() then
            local slot = buffs + enchants
            PlaceAuraButton(button, slot % perRow, math.floor(slot / perRow), spacing)
            buffs = buffs + 1
        end
    end

    local buffRows = math.max(1, math.ceil((buffs + enchants) / perRow))
    local debuffs = 0
    for i = 1, (DEBUFF_MAX_DISPLAY or 16) do
        local button = _G["DebuffButton" .. i]
        if button and button:IsShown() then
            PlaceAuraButton(button, debuffs % perRow,
                buffRows + 1 + math.floor(debuffs / perRow), spacing)
            debuffs = debuffs + 1
        end
    end
end

-- Without a weapon enchant stock hides the two enchant buttons and re-anchors
-- BuffFrame on every frame, and the hook above pins BuffFrame again: two
-- layout passes a frame for nothing. So their parent rests, hidden like the
-- buttons in it, until there is an enchant; the driver below looks for one.
-- Stock tidies up after the last enchant itself before the frame may rest.
local function RestTemporaryEnchants()
    local frame = TemporaryEnchantFrame
    if not frame then return end

    local mainHand, _, _, offHand = GetWeaponEnchantInfo()
    if mainHand or offHand or (BuffFrame.numEnchants or 0) > 0 or VisibleEnchantCount() > 0 then
        frame:Show()
    else
        frame:Hide()
    end
end

local function StartAuraLayoutDriver()
    local driver = GetManagedEventFrame("buffLayoutDriver")
    if driver._dcqosDriving then return end

    driver._dcqosDriving = true
    driver._dcqosElapsed = 0
    driver:SetScript("OnUpdate", function(self, elapsed)
        if not buffFrameState.active then return end

        self._dcqosElapsed = (self._dcqosElapsed or 0) + elapsed
        if self._dcqosElapsed < 0.25 then return end
        self._dcqosElapsed = 0

        -- The anchor hook works from the cached InfoBar inset; follow a change
        -- of the bar's height here, four times a second, instead of reading
        -- two screen rects on every frame.
        local inset = buffFrameState.resolvedTopInset
        if inset ~= ResolveTopBarInset() then
            PinAuraFrames(CurrentAuraOffsets())
        end

        RestTemporaryEnchants()
        RelayoutAllAuras()
    end)
end

-- Dumped by /dcqos auras. Every right edge below has to read the same number;
-- if TempEnchant1 disagrees with BuffFrame the grid above is not being applied.
function Interface.DumpAuraAnchors()
    -- addon:Print stays silent unless forceShow is passed, so every line here
    -- forces. Without it the whole dump printed nothing at all.
    local function say(text)
        addon:Print(text, true)
    end

    local function edge(frame, label)
        if not frame then
            say(label .. ": <missing>")
            return
        end
        local right = frame:GetRight()
        local point, relativeTo, relativePoint, x, y = nil, nil, nil, nil, nil
        if frame.GetNumPoints and frame:GetNumPoints() > 0 then
            point, relativeTo, relativePoint, x, y = frame:GetPoint(1)
        end
        say(string.format("%s: right=%s shown=%s point=%s->%s@%s,%s rel=%s",
            label,
            right and string.format("%.1f", right) or "nil",
            tostring(frame:IsShown()),
            tostring(point), tostring(relativePoint),
            x and string.format("%.1f", x) or "nil",
            y and string.format("%.1f", y) or "nil",
            (relativeTo and relativeTo.GetName and relativeTo:GetName()) or "?"))
    end

    say(string.format("active=%s gridHook=%s placements=%d offsetX=%s resolvedX=%s enchants=%d",
        tostring(buffFrameState.active), tostring(auraGridHookInstalled),
        auraGridPlacements,
        tostring(buffFrameState.offsetX), tostring(buffFrameState.resolvedOffsetX),
        VisibleEnchantCount()))
    for _, name in ipairs({ "BuffButton_UpdateAnchors", "DebuffButton_UpdateAnchors", "BuffFrame_Update" }) do
        say(string.format("  %s: %s (type=%s)", name, auraGridHooks[name] or "not tried", type(_G[name])))
    end
    say(string.format("BUFFS_PER_ROW=%s BUFF_ROW_SPACING=%s BUFF_ACTUAL_DISPLAY=%s DEBUFF_ACTUAL_DISPLAY=%s",
        tostring(BUFFS_PER_ROW), tostring(BUFF_ROW_SPACING),
        tostring(BUFF_ACTUAL_DISPLAY), tostring(DEBUFF_ACTUAL_DISPLAY)))
    edge(UIParent, "UIParent")
    edge(Minimap, "Minimap")
    edge(BuffFrame, "BuffFrame")
    edge(TemporaryEnchantFrame, "TemporaryEnchantFrame")
    edge(TempEnchant1, "TempEnchant1")
    edge(_G["BuffButton1"], "BuffButton1")
    edge(_G["BuffButton" .. ((BUFFS_PER_ROW or 8) + 1)], "BuffButton row2")
    edge(_G["DebuffButton1"], "DebuffButton1")
end

-- Not every stock aura entry point is a hookable global in this client: an
-- all-or-nothing install left gridHook false and every hook-based attempt at
-- this bug silently did nothing. Install whatever exists, one at a time, and
-- record it -- RelayoutAllAuras is the guarantee either way, the hooks only
-- make placement immediate instead of up to one driver tick late.
local function InstallAuraGridHook()
    if auraGridHookInstalled then return end
    auraGridHookInstalled = true

    local function tryHook(name, handler)
        if type(_G[name]) ~= "function" then
            auraGridHooks[name] = "missing"
            return
        end
        local ok = pcall(hooksecurefunc, name, handler)
        auraGridHooks[name] = ok and "hooked" or "failed"
    end

    tryHook("BuffButton_UpdateAnchors", PlaceBuffButton)
    tryHook("DebuffButton_UpdateAnchors", PlaceDebuffButton)
    tryHook("BuffFrame_Update", RelayoutAllAuras)
end

local function ApplyBuffFramePosition()
    if InCombatLockdown() then return end

    local offsetX = ResolveBuffFrameOffsetX()
    local offsetY = ResolveTopBarInset() + buffFrameState.offsetY

    if BuffFrame then
        if not buffFrameState.buffPoint then
            buffFrameState.buffPoint = CapturePoint(BuffFrame)
        end

        BuffFrame:SetMovable(true)
        BuffFrame:SetUserPlaced(true)
    end

    if TemporaryEnchantFrame and not buffFrameState.tempEnchantPoint then
        buffFrameState.tempEnchantPoint = CapturePoint(TemporaryEnchantFrame)
    end

    PinAuraFrames(offsetX, offsetY)

    InstallAuraAnchorHook(BuffFrame)
    InstallAuraAnchorHook(TemporaryEnchantFrame)
    InstallAuraGridHook()
    StartAuraLayoutDriver()

    -- Buttons that already exist keep the anchors stock gave them until the
    -- next UNIT_AURA, so push one refresh through to re-run the hooks now.
    if type(BuffFrame_Update) == "function" then
        BuffFrame_Update()
    end
end

local function RestoreBuffFramePosition()
    if InCombatLockdown() then
        buffFrameState.pendingRestore = true
        if not buffFrameState.restoreFrame then
            buffFrameState.restoreFrame = CreateFrame("Frame")
        end
        buffFrameState.restoreFrame:UnregisterAllEvents()
        buffFrameState.restoreFrame:RegisterEvent("PLAYER_REGEN_ENABLED")
        buffFrameState.restoreFrame:SetScript("OnEvent", function(self)
            self:UnregisterAllEvents()
            self:SetScript("OnEvent", nil)
            RestoreBuffFramePosition()
        end)
        return false
    end

    buffFrameState.pendingRestore = false
    if buffFrameState.restoreFrame then
        buffFrameState.restoreFrame:UnregisterAllEvents()
        buffFrameState.restoreFrame:SetScript("OnEvent", nil)
    end

    if BuffFrame then
        BuffFrame._dcqosRepositioning = true
        RestorePoint(BuffFrame, buffFrameState.buffPoint)
        BuffFrame._dcqosRepositioning = nil
        if BuffFrame.SetUserPlaced then
            BuffFrame:SetUserPlaced(false)
        end
    end

    if TemporaryEnchantFrame then
        RestorePoint(TemporaryEnchantFrame, buffFrameState.tempEnchantPoint)
    end

    return true
end

local function SetupBuffFramePosition()
    local settings = addon.settings.interface

    -- One-time migration (v3): the anchor used to hang off MinimapCluster's
    -- left edge, so offsets saved for that geometry are meaningless against
    -- the new below-the-infobar anchor. Reset them and enable the feature.
    -- Also drop the old -3 player-frame nudge that caused downward drift.
    -- (v2 was burned: it briefly lived in the defaults, so MergeDefaults
    -- stamped it into saved profiles without the migration ever running.)
    if (settings.buffFrameAnchorVersion or 1) < 3 then
        settings.buffFrameAnchorVersion = 3
        settings.buffFrameMove = true
        settings.buffFrameOffsetX = -210
        settings.buffFrameOffsetY = -6
        if settings.playerFrameOffsetY == -3 then
            settings.playerFrameOffsetY = 0
        end
        addon:SaveSettings()
    end

    if not settings.enabled or not settings.buffFrameMove then return end

    buffFrameState.active = true
    buffFrameState.pendingRestore = false
    if buffFrameState.restoreFrame then
        buffFrameState.restoreFrame:UnregisterAllEvents()
        buffFrameState.restoreFrame:SetScript("OnEvent", nil)
    end
    buffFrameState.offsetX = settings.buffFrameOffsetX or 0
    buffFrameState.offsetY = settings.buffFrameOffsetY or 0
    buffFrameState.resolvedOffsetX = nil
    buffFrameState.resolvedTopInset = nil

    -- Use a frame to handle positioning after combat/loading
    local positioner = GetManagedEventFrame("buffPositioner")
    positioner:UnregisterAllEvents()
    positioner:RegisterEvent("PLAYER_ENTERING_WORLD")
    positioner:RegisterEvent("PLAYER_REGEN_ENABLED")
    positioner:SetScript("OnEvent", ApplyBuffFramePosition)
    
    -- Apply immediately if not in combat
    if not InCombatLockdown() then
        ApplyBuffFramePosition()
    end
    
    -- Also try after a short delay for late-loading UI. The last pass is what
    -- catches addon minimap icons that only register themselves once their own
    -- addon has finished loading, so the clearance measurement sees them.
    addon:DelayedCall(0.5, ApplyBuffFramePosition)
    addon:DelayedCall(2.0, ApplyBuffFramePosition)
    addon:DelayedCall(5.0, ApplyBuffFramePosition)
    addon:DelayedCall(12.0, ApplyBuffFramePosition)

    -- Resizing/moving the minimap moves the button ring with it, so the
    -- clearance has to be re-measured when those settings change -- and
    -- whenever the ring itself changes (a button dragged, a queue eye or mail
    -- icon appearing), since any of those can be the new left-most icon.
    if not buffSettingHookRegistered then
        buffSettingHookRegistered = true
        addon:RegisterEvent("MINIMAP_BUTTONS_LAYOUT", function()
            if buffFrameState.active then
                addon:DelayedCall(0.1, ApplyBuffFramePosition)
            end
        end)
        addon:RegisterEvent("SETTING_CHANGED", function(path)
            if path == "minimap.enabled" or path == "minimap.size"
                or path == "minimap.x" or path == "minimap.buttonGap"
                or path == "interface.buffFrameOffsetX" or path == "interface.buffFrameOffsetY" then
                if path == "interface.buffFrameOffsetX" then
                    buffFrameState.offsetX = addon.settings.interface.buffFrameOffsetX or 0
                elseif path == "interface.buffFrameOffsetY" then
                    buffFrameState.offsetY = addon.settings.interface.buffFrameOffsetY or 0
                end
                addon:DelayedCall(0.1, ApplyBuffFramePosition)
            end
        end)
    end
end

-- ============================================================
-- Enhanced Minimap
-- ============================================================
local function SetupEnhancedMinimap()
    if not Minimap then
        return
    end

    if not minimapState.active then
        minimapState.active = true
        minimapState.mouseWheelEnabled = Minimap.IsMouseWheelEnabled and Minimap:IsMouseWheelEnabled() or false
        minimapState.onMouseWheel = Minimap.GetScript and Minimap:GetScript("OnMouseWheel") or nil
        minimapState.zoomInShown = MinimapZoomIn and MinimapZoomIn.IsShown and MinimapZoomIn:IsShown() or false
        minimapState.zoomOutShown = MinimapZoomOut and MinimapZoomOut.IsShown and MinimapZoomOut:IsShown() or false
    end

    -- Allow scrolling to zoom minimap
    Minimap:EnableMouseWheel(true)
    Minimap:SetScript("OnMouseWheel", function(self, delta)
        if delta > 0 then
            MinimapZoomIn:Click()
        else
            MinimapZoomOut:Click()
        end
    end)
    
    -- Hide minimap zoom buttons
    MinimapZoomIn:Hide()
    MinimapZoomOut:Hide()
end

-- ============================================================
-- Camera Zoom Distance
-- ============================================================
local function ApplyCameraZoomDistance()
    local settings = addon.settings.interface
    if not settings or not settings.enabled then return end

    if settings.extendedCameraZoom then
        local zoomFactor = GetClampedZoomFactor(settings.maxZoomFactor)
        SafeSetCVar("cameraDistanceMaxFactor", tostring(zoomFactor))
    else
        SafeSetCVar("cameraDistanceMaxFactor", "1")
    end
end

local function SetupCameraZoomDistance()
    local settings = addon.settings.interface
    if not settings or not settings.enabled then return end

    if not cameraZoomState.active and type(GetCVar) == "function" then
        cameraZoomState.previousMaxFactor = GetCVar("cameraDistanceMaxFactor")
    end
    cameraZoomState.active = true

    ApplyCameraZoomDistance()

    local frame = GetManagedEventFrame("cameraZoom")
    frame:UnregisterAllEvents()
    frame:RegisterEvent("PLAYER_ENTERING_WORLD")
    frame:SetScript("OnEvent", function()
        ApplyCameraZoomDistance()
    end)

    addon:DelayedCall(1.0, ApplyCameraZoomDistance)

    if not zoomSettingHookRegistered then
        zoomSettingHookRegistered = true
        addon:RegisterEvent("SETTING_CHANGED", function(path)
            if path == "interface.enabled" or path == "interface.extendedCameraZoom" or path == "interface.maxZoomFactor" then
                ApplyCameraZoomDistance()
            end
        end)
    end
end

-- ============================================================
-- Player Frame Offset
-- ============================================================
-- Stock X anchors from FrameXML; both frames share one Y so they stay level.
-- ringX: further right with a dragon ring (PortraitRings.lua), whose wing would
-- be cut off at the edge of the screen otherwise.
local UNIT_FRAME_ANCHORS = {
    { name = "PlayerFrame", x = -19, ringX = 18 },
    { name = "TargetFrame", x = 250, ringX = 0 },
}

local afterCombat = CreateFrame("Frame")

local function PlaceUnitFrames()
    local settings = addon.settings.interface
    if not settings.enabled then return end

    -- Both frames are protected
    if InCombatLockdown() then
        afterCombat:RegisterEvent("PLAYER_REGEN_ENABLED")
        return
    end

    -- The dragon ring of elite creatures and of PortraitRings.lua begins 2px
    -- below the top of the frame rect, the plain ring about 10px. Leave room
    -- for the dragon: the info bar is drawn over the frames and would cut it.
    local top = GetTopBarInset() + 2 + (settings.playerFrameOffsetY or 0)
    local hasRing = (settings.portraitRing or "none") ~= "none"

    -- Re-assert absolute anchors: relative nudges accumulated drift via
    -- module re-enables and the client layout cache once a frame counted
    -- as user-placed. Explicit Frame Mover placements still win.
    local fm = addon.settings.frameMover
    for _, info in ipairs(UNIT_FRAME_ANCHORS) do
        local frame = _G[info.name]
        if frame and not (fm and fm.enabled and fm.frames and fm.frames[info.name]) then
            frame:ClearAllPoints()
            frame:SetPoint("TOPLEFT", UIParent, "TOPLEFT", info.x + (hasRing and info.ringX or 0), top)
            if frame.IsUserPlaced and frame:IsUserPlaced() then
                pcall(frame.SetUserPlaced, frame, false)
            end
        end
    end
end

afterCombat:SetScript("OnEvent", function(self)
    self:UnregisterEvent("PLAYER_REGEN_ENABLED")
    PlaceUnitFrames()
end)

addon.PlaceUnitFrames = PlaceUnitFrames

local function SetupPlayerFrameOffset()
    if not addon.settings.interface.enabled then return end

    -- Apply after UI loads (and again once late-loading bars have settled)
    addon:DelayedCall(0.5, PlaceUnitFrames)
    addon:DelayedCall(2.0, PlaceUnitFrames)
end

-- ============================================================
-- Module Callbacks
-- ============================================================
function Interface.OnInitialize()
    addon:Debug("Interface module initializing")
end

function Interface.OnEnable()
    addon:Debug("Interface module enabling")

    -- Make sure native quest objective POIs are enabled. Without these the
    -- world map only ever shows the questlist numbers (no shaded POI areas)
    -- and the minimap never decorates tracked quests with their objective
    -- marker dots. They are CVars/state Blizzard otherwise leaves at the
    -- player's last setting, so we re-assert them whenever the addon loads.
    if type(SetCVar) == "function" then
        pcall(SetCVar, "questPOI", "1")
    end
    if _G and _G.SHOW_QUEST_OBJECTIVES_ON_MAP ~= "1" then
        _G.SHOW_QUEST_OBJECTIVES_ON_MAP = "1"
    end
    if WatchFrame then
        WatchFrame.showObjectives = true
    end
    if WorldMapQuestShowObjectives
        and type(WorldMapQuestShowObjectives.SetChecked) == "function" then
        local objectiveChecked = WorldMapQuestShowObjectives.GetChecked
            and WorldMapQuestShowObjectives:GetChecked()
        WorldMapQuestShowObjectives:SetChecked(true)
        if objectiveChecked == false
            and type(WorldMapQuestShowObjectives_Toggle) == "function" then
            pcall(WorldMapQuestShowObjectives_Toggle)
        end
    end
    if type(WatchFrame_Update) == "function" then
        pcall(WatchFrame_Update)
    end

    SetupCombatPlates()
    SetupAutoQuestWatch()
    SetupQuestLevelText()
    SetupHideGryphons()
    if not (addon.settings.minimap and addon.settings.minimap.enabled) then
        SetupEnhancedMinimap()
    end
    SetupCameraZoomDistance()
    SetupBuffFramePosition()
    SetupPlayerFrameOffset()
end

function Interface.OnDisable()
    addon:Debug("Interface module disabling")
    -- Unregister all event frames to clean up
    for _, frame in pairs(eventFrames) do
        if frame and frame.UnregisterAllEvents then
            frame:UnregisterAllEvents()
            frame:SetScript("OnEvent", nil)
        end
    end

    if combatPlatesState.active then
        SafeSetCVar("nameplateShowEnemies", tostring(combatPlatesState.previousShowEnemies or "0"))
        combatPlatesState.active = false
        combatPlatesState.previousShowEnemies = nil
    end

    if cameraZoomState.active then
        SafeSetCVar("cameraDistanceMaxFactor", tostring(cameraZoomState.previousMaxFactor or "1"))
        cameraZoomState.active = false
        cameraZoomState.previousMaxFactor = nil
    end

    if gryphonState.active then
        if MainMenuBarLeftEndCap then
            if gryphonState.leftShown then MainMenuBarLeftEndCap:Show() else MainMenuBarLeftEndCap:Hide() end
        end
        if MainMenuBarRightEndCap then
            if gryphonState.rightShown then MainMenuBarRightEndCap:Show() else MainMenuBarRightEndCap:Hide() end
        end
        gryphonState.active = false
        gryphonState.leftShown = nil
        gryphonState.rightShown = nil
    end

    if minimapState.active and Minimap then
        if Minimap.EnableMouseWheel and minimapState.mouseWheelEnabled ~= nil then
            Minimap:EnableMouseWheel(minimapState.mouseWheelEnabled)
        end
        if Minimap.SetScript then
            Minimap:SetScript("OnMouseWheel", minimapState.onMouseWheel)
        end
        if MinimapZoomIn then
            if minimapState.zoomInShown then MinimapZoomIn:Show() else MinimapZoomIn:Hide() end
        end
        if MinimapZoomOut then
            if minimapState.zoomOutShown then MinimapZoomOut:Show() else MinimapZoomOut:Hide() end
        end
        minimapState.active = false
        minimapState.mouseWheelEnabled = nil
        minimapState.onMouseWheel = nil
        minimapState.zoomInShown = nil
        minimapState.zoomOutShown = nil
    end

    if buffFrameState.active then
        buffFrameState.active = false
        if TemporaryEnchantFrame then
            TemporaryEnchantFrame:Show()
        end
        RestoreBuffFramePosition()
    end

    if type(QuestLog_Update) == "function" then
        pcall(QuestLog_Update)
    end
end

-- ============================================================
-- Camera, sound and color options of the DarkChaos client (console variables, kept by the client itself). A client without
-- them answers nil for the first and gets no controls.
-- ============================================================
local CAMERA_SLIDERS = {
    { cvar = "dcCameraFov", text = "Field of view (degrees)", min = 50, max = 110, step = 5, factor = 1 },
    { cvar = "dcCameraShake", text = "Camera shake (%)", min = 0, max = 100, step = 5, factor = 100 },
    { cvar = "dcCameraShoulder", text = "Action camera: to the side (yards)", min = -4, max = 4, step = 0.5, factor = 1 },
    { cvar = "dcCameraLow", text = "Action camera: character lower (%)", min = 0, max = 100, step = 5, factor = 100 },
}

local SOUND_SLIDERS = {
    { cvar = "dcSoundWalls", text = "Muffled behind walls and doors (%)", min = 0, max = 100, step = 5, factor = 100,
      tip = "Sounds behind a wall, a hill or a closed door are duller and quieter, less so when there is a way around. 0 is the original." },
    { cvar = "dcSoundFar", text = "Muffled from far away (%)", min = 0, max = 100, step = 5, factor = 100,
      tip = "Sounds lose their high tones with the distance, from 25 yards on. 0 is the original." },
}

-- One of the two filters at a time, the strength for both
local COLOR_FILTERS = {
    { value = 1, text = "Red-green color filter (red- and green-blind)",
      tip = "Reds turn pinkish, over the whole picture and the interface: red and green, orange and green, and purple and blue come apart. Red and purple move closer together." },
    { value = 2, text = "Blue-yellow color filter (blue-blind)",
      tip = "Yellows turn a little orange and purples a little blue, over the whole picture and the interface: red and purple come apart, and purple areas on the ground stand out more. Purple and blue move closer together." },
}

local COLOR_SLIDERS = {
    { cvar = "dcColorBlindStrength", text = "Strength of the color filter (%)", min = 0, max = 100, step = 5, factor = 100,
      tip = "Less for weak color vision. Around half, reds on the ground can stand out less than without the filter." },
}

local function HasClientVariable(name)
    return type(GetCVar) == "function" and GetCVar(name) ~= nil
end

local function CreateVariableSliders(parent, yOffset, sliders)
    for _, info in ipairs(sliders) do
        local slider = addon:CreateSlider(parent)
        slider:SetPoint("TOPLEFT", 16, yOffset)
        slider:SetWidth(220)
        slider:SetMinMaxValues(info.min, info.max)
        slider:SetValueStep(info.step)
        slider.Text:SetText(info.text)
        slider.Low:SetText(tostring(info.min))
        slider.High:SetText(tostring(info.max))
        slider:SetValue((tonumber(GetCVar(info.cvar)) or 0) * info.factor)
        slider:SetScript("OnValueChanged", function(self, value)
            -- The slider reports values between its steps while it is dragged
            local rounded = math.floor(value / info.step + 0.5) * info.step
            if self._dcqosLastValue == rounded then return end
            self._dcqosLastValue = rounded
            SafeSetCVar(info.cvar, tostring(rounded / info.factor))
        end)
        if info.tip then
            slider:SetScript("OnEnter", function(self)
                GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
                GameTooltip:SetText(info.text)
                GameTooltip:AddLine(info.tip, 1, 1, 1, true)
                GameTooltip:Show()
            end)
            slider:SetScript("OnLeave", function() GameTooltip:Hide() end)
        end
        yOffset = yOffset - 50
    end

    return yOffset
end

local function CreateSoundOptions(parent, yOffset)
    if not HasClientVariable("dcSoundWalls") then
        return yOffset
    end

    local header = parent:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    header:SetPoint("TOPLEFT", 16, yOffset)
    header:SetText("Sound")
    return CreateVariableSliders(parent, yOffset - 35, SOUND_SLIDERS)
end

local function CreateColorOptions(parent, yOffset)
    if not HasClientVariable("dcColorBlind") then
        return yOffset
    end

    local header = parent:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    header:SetPoint("TOPLEFT", 16, yOffset)
    header:SetText("Color-blind players")
    yOffset = yOffset - 25

    local boxes = {}
    for _, info in ipairs(COLOR_FILTERS) do
        local box = addon:CreateCheckbox(parent)
        boxes[info.value] = box
        box:SetPoint("TOPLEFT", 16, yOffset)
        box.Text:SetText(info.text)
        box:SetChecked(tonumber(GetCVar("dcColorBlind")) == info.value)
        box:SetScript("OnClick", function(self)
            local on = self:GetChecked()
            SafeSetCVar("dcColorBlind", on and tostring(info.value) or "0")
            for value, other in pairs(boxes) do
                other:SetChecked(on and value == info.value or false)
            end
        end)
        box:SetScript("OnEnter", function(self)
            GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
            GameTooltip:SetText(info.text)
            GameTooltip:AddLine(info.tip, 1, 1, 1, true)
            GameTooltip:Show()
        end)
        box:SetScript("OnLeave", function() GameTooltip:Hide() end)
        yOffset = yOffset - 25
    end

    return CreateVariableSliders(parent, yOffset - 20, COLOR_SLIDERS)
end

local function CreateCameraOptions(parent, yOffset)
    if not HasClientVariable("dcCameraFov") then
        return yOffset
    end

    yOffset = CreateVariableSliders(parent, yOffset, CAMERA_SLIDERS)

    local steadyCb = addon:CreateCheckbox(parent)
    steadyCb:SetPoint("TOPLEFT", 16, yOffset)
    steadyCb.Text:SetText("Steady camera (against motion sickness)")
    steadyCb:SetChecked(tonumber(GetCVar("dcCameraSteady")) == 1)
    steadyCb:SetScript("OnClick", function(self)
        SafeSetCVar("dcCameraSteady", self:GetChecked() and "1" or "0")
    end)
    steadyCb:SetScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
        GameTooltip:SetText("Steady camera")
        GameTooltip:AddLine("No shakes, no bobbing and no rocking with the mount, and your character stays in the middle of the picture. Switches the action camera off while it is on.", 1, 1, 1, true)
        GameTooltip:Show()
    end)
    steadyCb:SetScript("OnLeave", function() GameTooltip:Hide() end)

    return yOffset - 35
end

-- ============================================================
-- Settings Panel Creation
-- ============================================================
function Interface.CreateSettings(parent)
    local settings = addon.settings.interface
    
    -- Title
    local title = parent:CreateFontString(nil, "ARTWORK", "GameFontNormalLarge")
    title:SetPoint("TOPLEFT", 16, -16)
    title:SetText("Interface Settings")
    
    -- Description
    local desc = parent:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    desc:SetPoint("TOPLEFT", title, "BOTTOMLEFT", 0, -8)
    desc:SetText("Configure interface enhancements and UI modifications.")
    desc:SetPoint("RIGHT", parent, "RIGHT", -16, 0)
    desc:SetJustifyH("LEFT")
    
    local yOffset = -70
    
    -- ============================================================
    -- Combat Section
    -- ============================================================
    local combatHeader = parent:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    combatHeader:SetPoint("TOPLEFT", 16, yOffset)
    combatHeader:SetText("Combat")
    yOffset = yOffset - 25
    
    -- Combat Nameplates
    local combatPlatesCb = addon:CreateCheckbox(parent)
    combatPlatesCb:SetPoint("TOPLEFT", 16, yOffset)
    combatPlatesCb.Text:SetText("Show Enemy Nameplates in Combat Only")
    combatPlatesCb:SetChecked(settings.combatPlates)
    combatPlatesCb:SetScript("OnClick", function(self)
        addon:SetSetting("interface.combatPlates", self:GetChecked())
        addon:Print("Requires /reload to take effect", true)
    end)
    yOffset = yOffset - 35
    
    -- ============================================================
    -- Quest Section
    -- ============================================================
    local questHeader = parent:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    questHeader:SetPoint("TOPLEFT", 16, yOffset)
    questHeader:SetText("Quests")
    yOffset = yOffset - 25
    
    -- Auto Quest Watch
    local autoQuestCb = addon:CreateCheckbox(parent)
    autoQuestCb:SetPoint("TOPLEFT", 16, yOffset)
    autoQuestCb.Text:SetText("Auto-add Quests to Watch List")
    autoQuestCb:SetChecked(settings.autoQuestWatch)
    autoQuestCb:SetScript("OnClick", function(self)
        addon:SetSetting("interface.autoQuestWatch", self:GetChecked())
        addon:Print("Requires /reload to take effect", true)
    end)
    yOffset = yOffset - 25

    -- Finished objectives (WoW Forever tracker rule)
    local finishedObjectivesCb = addon:CreateCheckbox(parent)
    finishedObjectivesCb:SetPoint("TOPLEFT", 16, yOffset)
    finishedObjectivesCb.Text:SetText("Keep finished objectives in the quest tracker")
    finishedObjectivesCb:SetChecked(settings.trackerFinishedObjectives ~= false)
    finishedObjectivesCb:SetScript("OnClick", function(self)
        addon:SetSetting("interface.trackerFinishedObjectives", self:GetChecked() and true or false)
        if type(WatchFrame_Update) == "function" then
            pcall(WatchFrame_Update)
        end
    end)
    yOffset = yOffset - 25

    -- ============================================================
    -- Camera Section
    -- ============================================================
    local cameraHeader = parent:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    cameraHeader:SetPoint("TOPLEFT", 16, yOffset)
    cameraHeader:SetText("Camera")
    yOffset = yOffset - 25

    local zoomCb = addon:CreateCheckbox(parent)
    zoomCb:SetPoint("TOPLEFT", 16, yOffset)
    zoomCb.Text:SetText("Allow further camera zoom out")
    zoomCb:SetChecked(settings.extendedCameraZoom)
    zoomCb:SetScript("OnClick", function(self)
        addon:SetSetting("interface.extendedCameraZoom", self:GetChecked())
        ApplyCameraZoomDistance()
    end)
    yOffset = yOffset - 30

    local zoomSlider = addon:CreateSlider(parent)
    zoomSlider:SetPoint("TOPLEFT", 16, yOffset)
    zoomSlider:SetWidth(220)
    zoomSlider:SetMinMaxValues(1, 4)
    zoomSlider:SetValueStep(0.1)
    zoomSlider.Text:SetText("Camera Max Zoom Factor")
    zoomSlider.Low:SetText("1.0")
    zoomSlider.High:SetText("4.0")
    zoomSlider:SetValue(GetClampedZoomFactor(settings.maxZoomFactor))
    zoomSlider:SetScript("OnValueChanged", function(self, value)
        local rounded = GetClampedZoomFactor(value)
        if self._dcqosLastValue == rounded then return end
        self._dcqosLastValue = rounded
        addon:SetSetting("interface.maxZoomFactor", rounded)
        if settings.extendedCameraZoom then
            ApplyCameraZoomDistance()
        end
    end)
    yOffset = yOffset - 55

    yOffset = CreateCameraOptions(parent, yOffset)
    yOffset = CreateSoundOptions(parent, yOffset)
    yOffset = CreateColorOptions(parent, yOffset)

    -- Targeting.lua; a client without the functions has none
    if addon.CreateTargetingOptions then
        yOffset = addon:CreateTargetingOptions(parent, yOffset)
    end

    -- ReadAloud.lua, likewise
    if addon.CreateReadAloudOptions then
        yOffset = addon:CreateReadAloudOptions(parent, yOffset)
    end

    -- ============================================================
    -- Buff/Aura Frame Section
    -- ============================================================
    local auraHeader = parent:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    auraHeader:SetPoint("TOPLEFT", 16, yOffset)
    auraHeader:SetText("Buff/Aura Frame")
    yOffset = yOffset - 25

    local moveBuffCb = addon:CreateCheckbox(parent)
    moveBuffCb:SetPoint("TOPLEFT", 16, yOffset)
    moveBuffCb.Text:SetText("Move Buff/Aura frame")
    moveBuffCb:SetChecked(settings.buffFrameMove)
    moveBuffCb:SetScript("OnClick", function(self)
        addon:SetSetting("interface.buffFrameMove", self:GetChecked())
        addon:Print("Requires /reload to take effect", true)
    end)
    yOffset = yOffset - 30

    local offsetXSlider = addon:CreateSlider(parent)
    offsetXSlider:SetPoint("TOPLEFT", 16, yOffset)
    offsetXSlider:SetWidth(200)
    offsetXSlider:SetMinMaxValues(-400, 200)
    offsetXSlider:SetValueStep(5)
    offsetXSlider.Text:SetText("Buff Frame X Offset")
    offsetXSlider.Low:SetText("-400")
    offsetXSlider.High:SetText("200")
    offsetXSlider:SetValue(settings.buffFrameOffsetX or 0)
    offsetXSlider:SetScript("OnValueChanged", function(self, value)
        addon:SetSetting("interface.buffFrameOffsetX", math.floor(value + 0.5))
        addon:PromptReloadUI()
    end)
    yOffset = yOffset - 50

    local offsetYSlider = addon:CreateSlider(parent)
    offsetYSlider:SetPoint("TOPLEFT", 16, yOffset)
    offsetYSlider:SetWidth(200)
    offsetYSlider:SetMinMaxValues(-200, 200)
    offsetYSlider:SetValueStep(5)
    offsetYSlider.Text:SetText("Buff Frame Y Offset")
    offsetYSlider.Low:SetText("-200")
    offsetYSlider.High:SetText("200")
    offsetYSlider:SetValue(settings.buffFrameOffsetY or 0)
    offsetYSlider:SetScript("OnValueChanged", function(self, value)
        addon:SetSetting("interface.buffFrameOffsetY", math.floor(value + 0.5))
        addon:PromptReloadUI()
    end)
    yOffset = yOffset - 50
    
    -- Quest Level Text
    local questLevelCb = addon:CreateCheckbox(parent)
    questLevelCb:SetPoint("TOPLEFT", 16, yOffset)
    questLevelCb.Text:SetText("Show Quest Levels in Quest Log and Tracker")
    questLevelCb:SetChecked(settings.questLevelText)
    questLevelCb:SetScript("OnClick", function(self)
        addon:SetSetting("interface.questLevelText", self:GetChecked())
        addon:Print("Requires /reload to take effect", true)
    end)
    yOffset = yOffset - 35
    
    -- ============================================================
    -- Appearance Section
    -- ============================================================
    local appearanceHeader = parent:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    appearanceHeader:SetPoint("TOPLEFT", 16, yOffset)
    appearanceHeader:SetText("Appearance")
    yOffset = yOffset - 25
    
    -- Hide Gryphons
    local hideGryphonsCb = addon:CreateCheckbox(parent)
    hideGryphonsCb:SetPoint("TOPLEFT", 16, yOffset)
    hideGryphonsCb.Text:SetText("Hide Action Bar Gryphons")
    hideGryphonsCb:SetChecked(settings.hideGryphons)
    hideGryphonsCb:SetScript("OnClick", function(self)
        addon:SetSetting("interface.hideGryphons", self:GetChecked())
        addon:Print("Requires /reload to take effect", true)
    end)
    yOffset = yOffset - 35

    -- PortraitRings.lua
    if addon.CreatePortraitRingOptions then
        yOffset = addon:CreatePortraitRingOptions(parent, yOffset)
    end
    
    -- ============================================================
    -- Info Section
    -- ============================================================
    local infoHeader = parent:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    infoHeader:SetPoint("TOPLEFT", 16, yOffset)
    infoHeader:SetText("Minimap")
    yOffset = yOffset - 25
    
    local minimapInfo = parent:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    minimapInfo:SetPoint("TOPLEFT", 16, yOffset)
    minimapInfo:SetText("• Mouse scroll to zoom minimap\n• Zoom buttons are automatically hidden")
    minimapInfo:SetTextColor(0.7, 0.7, 0.7)
    minimapInfo:SetJustifyH("LEFT")
    
    return yOffset - 60
end

-- ============================================================
-- /dcmapdiag - dump world-map frame geometry (to diagnose layout without
-- blind iteration). Reports the window + detail frame + fill scale + whether
-- the fullscreen-map mod is present, so exact numbers can be reported back.
-- ============================================================
SLASH_DCMAPDIAG1 = "/dcmapdiag"
SlashCmdList["DCMAPDIAG"] = function()
    local function line(fmt, ...)
        DEFAULT_CHAT_FRAME:AddMessage("|cff66ccff[dcmapdiag]|r " .. string.format(fmt, ...))
    end
    local function dump(name, f)
        if not f then line("%s = nil", name); return end
        local w = f.GetWidth and f:GetWidth() or -1
        local h = f.GetHeight and f:GetHeight() or -1
        local s = f.GetScale and f:GetScale() or -1
        local shown = f.IsShown and f:IsShown()
        local pt, rel, relpt, x, y = "-", "-", "-", 0, 0
        if f.GetPoint and f:GetNumPoints() > 0 then
            pt, rel, relpt, x, y = f:GetPoint(1)
        end
        line("%s: %.0fx%.0f scale=%.3f shown=%s pt=%s->%s(%s) off=%.0f,%.0f",
            name, w, h, s, tostring(shown), tostring(pt), tostring(relpt),
            rel and rel.GetName and (rel:GetName() or "?") or "-", x or 0, y or 0)
    end
    line("UIParent: %.0fx%.0f  size(cvar)=%s", UIParent:GetWidth(), UIParent:GetHeight(),
        tostring(WORLDMAP_SETTINGS and WORLDMAP_SETTINGS.size))
    dump("WorldMapFrame", WorldMapFrame)
    dump("WorldMapDetailFrame", WorldMapDetailFrame)
    dump("WorldMapButton", WorldMapButton)
    dump("WorldMapPositioningGuide", WorldMapPositioningGuide)
    dump("WorldMapDetailTile1", _G["WorldMapDetailTile1"])
    dump("WorldMapDetailTile12", _G["WorldMapDetailTile12"])
    line("SetupFullscreenScale global type = %s", type(rawget(_G, "SetupFullscreenScale")))
end

-- ============================================================
-- Register Module
-- ============================================================
addon:RegisterModule("Interface", Interface)
