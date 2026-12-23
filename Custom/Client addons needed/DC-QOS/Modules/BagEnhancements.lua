-- ============================================================
-- DC-QoS: BagEnhancements Module (Hybrid Support)
-- ============================================================
-- Supports both Unified (OneBag) and Default (Blizzard) views.
-- ============================================================

local addon = DCQOS

-- True only when debug output would actually be printed (addon:Debug's own
-- gate). Checking "if addon.Debug then" is always true -- it's a function --
-- so the string/table building before those calls ran on every event.
local function IsDebug()
    local comm = addon.settings and addon.settings.communication
    return comm and comm.debugMode
end

local function NotifyBag(message, level, opts)
    if addon.Notify then
        addon:Notify(message, level or "info", opts or { title = "Bags" })
    else
        addon:Print(message, true)
    end
end

-- ============================================================
-- Module Configuration
-- ============================================================
local BagEnhancements = {
    displayName = "Bags",
    settingKey = "bags",
    icon = "Interface\\Icons\\INV_Misc_Bag_07",
}

-- ============================================================
-- Default Settings
-- ============================================================
local defaults = {
    bags = {
        enabled = true,
        oneBag = true,          -- Enable unified bag view
        qualityBorders = true,
        junkHighlight = true,
        newItemGlow = true,
        newItemDuration = 30,
        searchHighlight = true,
        fadeNonMatch = true,
        fadeAlpha = 0.2,
        showIlvl = true,
        markReagentBag = true,  -- Tint the reagent bag's slots (DarkChaos native client)
        columns = 10,           -- Number of columns in inventory
        bankColumns = 14,       -- Number of columns in bank
        scale = 1.0,
    },
}

for k, v in pairs(defaults) do addon.defaults[k] = v end

-- Match DC-Leaderboards UI style across DC addons
local BG_FELLEATHER = "Interface\\DC\\Shared\\FelLeather_512.tga"
local BG_TINT_ALPHA = 0.60
local FRAME_BG_INSET = 10

local function ApplyLeaderboardsStyle(frame)
    if not frame or frame.__dcLeaderboardsStyle then return end
    frame.__dcLeaderboardsStyle = true

    if frame.SetBackdropColor then
        frame:SetBackdropColor(0, 0, 0, 0)
    end

    local bg = frame:CreateTexture(nil, "BACKGROUND", nil, 0)
    bg:SetPoint("TOPLEFT", frame, "TOPLEFT", FRAME_BG_INSET,
        -FRAME_BG_INSET)
    bg:SetPoint("BOTTOMRIGHT", frame, "BOTTOMRIGHT",
        -FRAME_BG_INSET, FRAME_BG_INSET)
    bg:SetTexture(BG_FELLEATHER)
    if bg.SetHorizTile then bg:SetHorizTile(false) end
    if bg.SetVertTile then bg:SetVertTile(false) end

    local tint = frame:CreateTexture(nil, "BACKGROUND", nil, 1)
    tint:SetAllPoints(bg)
    tint:SetTexture(0, 0, 0, BG_TINT_ALPHA)

    frame.__dcBg = bg
    frame.__dcTint = tint
end

-- ============================================================
-- Constants & State
-- ============================================================
local FRAMES = {
    inventory = {
        name = "Inventory",
        bags = {0, 1, 2, 3, 4},
        title = "Inventory",
        colsSetting = "columns",
    },
    bank = {
        name = "Bank",
        bags = {-1, 5, 6, 7, 8, 9, 10, 11},
        title = "Bank",
        colsSetting = "bankColumns",
    }
}

-- DarkChaos native client: the reagent bag is container 12 (REAGENTBAG_CONTAINER, set once the server has sent the
-- slot). It joins the inventory frame then; on any other client the global stays nil and the frame keeps bags 0-4
local function SyncReagentBag()
    local def = FRAMES.inventory
    if REAGENTBAG_CONTAINER and not def.reagentBag then
        def.reagentBag = REAGENTBAG_CONTAINER
        tinsert(def.bags, REAGENTBAG_CONTAINER)
    end
end

-- The reagent bag's slots are tinted in the light blue of the client's "Crafting Reagent" tooltip line, so they stand
-- out among the other bags' slots. A profession bag in that slot is tinted too: it is the slot that is marked
local REAGENT_SLOT_COLOR = { 0.40, 0.73, 1.00 }

local function IsMarkedReagentBag(bag)
    return REAGENTBAG_CONTAINER ~= nil and bag == REAGENTBAG_CONTAINER and addon.settings.bags.markReagentBag
end

local frames = {}       -- [name] = Frame
local bagProxies = {}   -- [bagID] = Frame
local itemButtons = {}  -- [bagID][slot] = Button
local newItems = {}     -- [bag:slot] = time
local searchBoxes = {}  -- [frameName] = EditBox
local activeSortState = nil
local LayoutFrame
local RefreshShownFrames

local SORT_BUTTON_TEXT = "Sort"
local SORT_BUSY_TEXT = "Busy"
local SORT_STEP_DELAY = 0.05

-- ============================================================
-- Helper Functions
-- ============================================================
local function GetItemKey(bag, slot) return bag .. ":" .. slot end

local function ToDebugString(value)
    if value == nil then return "nil" end

    local valueType = type(value)
    if valueType == "string" then return value end
    if valueType == "number" then return "" .. value end
    if valueType == "boolean" then
        return value and "true" or "false"
    end

    local ok, result = pcall(tostring, value)
    if ok and result then
        return result
    end

    return "<" .. valueType .. ">"
end

local function NormalizeSearchText(text)
    if not text then return "" end
    text = text:lower()
    text = text:gsub("^%s+", "")
    text = text:gsub("%s+$", "")
    return text
end

local function CursorHasPayload()
    if GetCursorInfo then
        return GetCursorInfo() ~= nil
    end

    if CursorHasItem then
        return CursorHasItem()
    end

    return false
end

local function GetBagFamilyMask(bag)
    local _, family = GetContainerNumFreeSlots(bag)
    return tonumber(family) or 0
end

local function GetItemIdFromLink(link)
    if not link then return 0 end
    return tonumber(string.match(link, "item:(%d+)")) or 0
end

local function IsBagSlotLocked(lockedValue)
    -- Some client forks can return extra numeric flags in this slot.
    -- Treat only strict lock values as locked to avoid accidental greyscale.
    return lockedValue == true or lockedValue == 1
end

local function IsItemIdListed(list, itemId)
    if not list or not itemId or itemId <= 0 then return false end
    return list[itemId] == true or list[tostring(itemId)] == true
end

-- ============================================================
-- New Items
-- ============================================================
-- ITEM_PUSH tells that an item came in, but not into which slot (its arguments are the bag's inventory id and the
-- icon). The slot is the one whose content changed at the same moment; either event can come first.
local PUSH_WINDOW = 0.5
local slotItems, slotCounts = {}, {} -- [bag][slot], as of the last BAG_UPDATE
local recentChanges = {}             -- [bag:slot] = time
local pushUntil = 0

local function TrackBagContents(bag)
    if not addon.settings.bags.newItemGlow then return end

    local now = GetTime()
    local firstLook = not slotItems[bag]
    if firstLook then
        slotItems[bag], slotCounts[bag] = {}, {}
    end

    local items, counts = slotItems[bag], slotCounts[bag]
    for slot = 1, math.max(GetContainerNumSlots(bag) or 0, #items) do
        local itemId = GetItemIdFromLink(GetContainerItemLink(bag, slot))
        local _, count = GetContainerItemInfo(bag, slot)
        count = count or 0

        local oldId, oldCount = items[slot] or 0, counts[slot] or 0
        if itemId ~= oldId or count ~= oldCount then
            items[slot], counts[slot] = itemId, count
            local key = GetItemKey(bag, slot)
            local gained = not firstLook and itemId ~= 0 and (itemId ~= oldId or count > oldCount)
            if gained and now <= pushUntil then
                newItems[key] = now
            else
                if itemId ~= oldId then
                    newItems[key] = nil
                end
                recentChanges[key] = gained and now or nil
            end
        end
    end
end

local function OnItemPush()
    local now = GetTime()
    pushUntil = now + PUSH_WINDOW
    for key, changedAt in pairs(recentChanges) do
        if now - changedAt <= PUSH_WINDOW then
            newItems[key] = now
        end
        recentChanges[key] = nil
    end
end

local function GetJunkStateForItem(itemId, quality)
    local vendorSettings = addon.settings and addon.settings.vendorPlus
    local poorQuality = (quality == 0)

    if not vendorSettings then
        return poorQuality, false
    end

    local isCustomJunk = IsItemIdListed(vendorSettings.junkList, itemId)
    local isNeverSell = IsItemIdListed(vendorSettings.neverSellList, itemId)
    local isJunk = (poorQuality or isCustomJunk) and not isNeverSell

    return isJunk, isNeverSell
end

-- A level-scaling item's template level is a placeholder (1 on Blizzard's heirlooms, 80 on ours).
-- The tooltip prints what its stats are worth at the owner's level, and only with this CVar on.
local HEIRLOOM_QUALITY = 7
local ITEM_LEVEL_LINE = string.gsub(ITEM_LEVEL or "Item Level %d", "%%d", "(%%d+)")
local levelScanner

local function ScanBagItemLevel(bag, slot)
    if not levelScanner then
        levelScanner = CreateFrame("GameTooltip", "DCQoSBagLevelScan", nil, "GameTooltipTemplate")
    end

    local shown = GetCVar("showItemLevel")

    if shown == "0" then
        SetCVar("showItemLevel", "1")
    end

    levelScanner:SetOwner(UIParent, "ANCHOR_NONE")
    levelScanner:SetBagItem(bag, slot)
    local level

    for i = 2, levelScanner:NumLines() do
        local left = _G["DCQoSBagLevelScanTextLeft" .. i]
        level = tonumber(string.match(left and left:GetText() or "", ITEM_LEVEL_LINE))

        if level then
            break
        end
    end

    levelScanner:Hide()

    if shown == "0" then
        SetCVar("showItemLevel", shown)
    end

    return level
end

local function GetSortRecord(bag, slot)
    local texture, count, locked, quality, readable, lootable, link =
        GetContainerItemInfo(bag, slot)

    if not link then
        link = GetContainerItemLink(bag, slot)
    end

    if not texture then
        return nil
    end

    local itemName, itemQuality, itemLevel, itemType, itemSubType, equipLoc
    if link then
        itemName, _, itemQuality, itemLevel, _, itemType, itemSubType,
            _, equipLoc = GetItemInfo(link)
    end

    if (not quality or quality < 0) and itemQuality then
        quality = itemQuality
    end

    return {
        bag = bag,
        slot = slot,
        count = count or 1,
        equipLoc = (equipLoc and _G[equipLoc]) or equipLoc or "",
        itemId = GetItemIdFromLink(link),
        itemLevel = itemLevel or 0,
        itemSubType = itemSubType or "",
        itemType = itemType or "",
        link = link,
        locked = locked,
        name = itemName or link or "",
        quality = quality or -1,
    }
end

local function CompareSortRecords(left, right)
    if not left then return false end
    if not right then return true end

    if left.quality ~= right.quality then
        return left.quality > right.quality
    end

    if left.itemType ~= right.itemType then
        return left.itemType < right.itemType
    end

    if left.itemSubType ~= right.itemSubType then
        return left.itemSubType < right.itemSubType
    end

    if left.equipLoc ~= right.equipLoc then
        return left.equipLoc < right.equipLoc
    end

    if left.itemLevel ~= right.itemLevel then
        return left.itemLevel > right.itemLevel
    end

    if left.name ~= right.name then
        return left.name < right.name
    end

    if left.count ~= right.count then
        return left.count > right.count
    end

    if left.itemId ~= right.itemId then
        return left.itemId < right.itemId
    end

    if left.bag ~= right.bag then
        return left.bag < right.bag
    end

    return left.slot < right.slot
end

local function BuildSortGroups(frameDefName)
    SyncReagentBag()
    local def = FRAMES[frameDefName]
    if not def then return {} end

    local groups = {}
    local groupsByFamily = {}

    for _, bag in ipairs(def.bags) do
        local numSlots = GetContainerNumSlots(bag)
        if numSlots and numSlots > 0 then
            local family = GetBagFamilyMask(bag)
            if bag == def.reagentBag and family == 0 then
                -- A reagent bag takes only trade goods, reagents and gems: it sorts on its own. A profession bag in
                -- that slot sorts with the other bags of its family
                family = "reagent"
            end

            if not groupsByFamily[family] then
                groupsByFamily[family] = {}
                tinsert(groups, groupsByFamily[family])
            end

            for slot = 1, numSlots do
                tinsert(groupsByFamily[family], {
                    bag = bag,
                    slot = slot,
                })
            end
        end
    end

    return groups
end

local function GroupHasLockedItems(group)
    for _, slotRef in ipairs(group) do
        local record = GetSortRecord(slotRef.bag, slotRef.slot)
        if record and record.locked then
            return true
        end
    end

    return false
end

local function MoveOrSwapSlots(targetSlot, sourceSlot)
    if not targetSlot or not sourceSlot then return true end
    if targetSlot.bag == sourceSlot.bag and targetSlot.slot == sourceSlot.slot then
        return true
    end

    local targetHasItem = GetContainerItemInfo(targetSlot.bag, targetSlot.slot)
    local sourceHasItem = GetContainerItemInfo(sourceSlot.bag, sourceSlot.slot)

    if not sourceHasItem then
        return true
    end

    if ClearCursor then
        ClearCursor()
    end

    PickupContainerItem(sourceSlot.bag, sourceSlot.slot)
    if not CursorHasPayload() then
        return false
    end

    PickupContainerItem(targetSlot.bag, targetSlot.slot)
    if targetHasItem and CursorHasPayload() then
        PickupContainerItem(sourceSlot.bag, sourceSlot.slot)
    end

    if CursorHasPayload() and ClearCursor then
        ClearCursor()
    end

    return not CursorHasPayload()
end

local function UpdateSortButtons()
    for frameName, frame in pairs(frames) do
        local button = frame and frame.sortButton
        if button then
            local isActive = activeSortState and activeSortState.frameDefName == frameName
            button:SetText(isActive and SORT_BUSY_TEXT or SORT_BUTTON_TEXT)

            if activeSortState then
                button:Disable()
            else
                button:Enable()
            end
        end
    end
end

local function FinishBagSort(message, level)
    local frameDefName = activeSortState and activeSortState.frameDefName

    activeSortState = nil
    UpdateSortButtons()

    if frameDefName and frames[frameDefName] and frames[frameDefName]:IsShown() then
        LayoutFrame(frameDefName)
    end

    if message then
        NotifyBag(message, level, { title = "Bags" })
    end
end

local function ContinueBagSort()
    local state = activeSortState
    if not state then return end

    while state do
        if state.groupIndex > #state.groups then
            if state.swapCount == 0 then
                FinishBagSort("Bags are already sorted.", "info")
            else
                FinishBagSort("Bag sorting complete.", "success")
            end
            return
        end

        local group = state.groups[state.groupIndex]
        if GroupHasLockedItems(group) then
            state.lockRetryCount = (state.lockRetryCount or 0) + 1
            if state.lockRetryCount > 40 then
                FinishBagSort("Cannot sort while items are locked.", "warning")
                return
            end

            addon:DelayedCall(SORT_STEP_DELAY, ContinueBagSort)
            return
        end

        state.lockRetryCount = 0

        if state.slotIndex >= #group then
            state.groupIndex = state.groupIndex + 1
            state.slotIndex = 1
        else
            local currentIndex = state.slotIndex
            local bestIndex = currentIndex
            local bestRecord = GetSortRecord(
                group[currentIndex].bag,
                group[currentIndex].slot
            )

            for idx = currentIndex + 1, #group do
                local candidate = group[idx]
                local candidateRecord = GetSortRecord(candidate.bag, candidate.slot)
                if CompareSortRecords(candidateRecord, bestRecord) then
                    bestIndex = idx
                    bestRecord = candidateRecord
                end
            end

            state.slotIndex = state.slotIndex + 1

            if bestIndex ~= currentIndex then
                local success = MoveOrSwapSlots(group[currentIndex], group[bestIndex])
                if not success then
                    FinishBagSort("Bag sort stopped because an item could not be moved.", "warning")
                    return
                end

                state.swapCount = state.swapCount + 1

                -- Refresh immediately so the player sees each item settle
                -- into place as the sort progresses, instead of the frame
                -- sitting static until the whole sort finishes.
                if addon.settings.bags.oneBag and frames[state.frameDefName]
                    and frames[state.frameDefName]:IsShown() then
                    LayoutFrame(state.frameDefName)
                end

                addon:DelayedCall(SORT_STEP_DELAY, ContinueBagSort)
                return
            end
        end

        state = activeSortState
    end
end

local function StartBagSort(frameDefName)
    if activeSortState then
        NotifyBag("Bag sorting is already in progress.", "info", { title = "Bags", chatFallback = false })
        return
    end

    if InCombatLockdown and InCombatLockdown() then
        NotifyBag("Cannot sort bags in combat.", "warning", { title = "Bags" })
        return
    end

    if CursorHasPayload() then
        NotifyBag("Cannot sort while the cursor is busy.", "warning", { title = "Bags" })
        return
    end

    local groups = BuildSortGroups(frameDefName)
    if #groups == 0 then
        NotifyBag("No bag slots are available to sort.", "warning", { title = "Bags" })
        return
    end

    activeSortState = {
        frameDefName = frameDefName,
        groupIndex = 1,
        groups = groups,
        slotIndex = 1,
        swapCount = 0,
    }

    UpdateSortButtons()
    ContinueBagSort()
end

local function IsItemNew(bag, slot)
    local settings = addon.settings.bags
    if not settings.newItemGlow then return false end
    local key = GetItemKey(bag, slot)
    local acquireTime = newItems[key]
    if not acquireTime then return false end
    if (GetTime() - acquireTime) > settings.newItemDuration then
        newItems[key] = nil
        return false
    end
    return true
end

-- ============================================================
-- Visuals (Shared)
-- ============================================================
local function CreateButtonVisuals(button)
    if button._dcqosVisuals then return button._dcqosVisuals end
    
    local visuals = {}
    
    -- Border
    local border = button:CreateTexture(nil, "OVERLAY")
    border:SetTexture("Interface\\Buttons\\UI-ActionButton-Border")
    border:SetBlendMode("ADD")
    border:SetAlpha(0.8)
    border:SetWidth(button:GetWidth() * 1.7)
    border:SetHeight(button:GetHeight() * 1.7)
    border:SetPoint("CENTER", button, "CENTER", 0, 0)
    border:Hide()
    visuals.border = border
    
    -- Dim (Junk)
    local dim = button:CreateTexture(nil, "OVERLAY")
    dim:SetAllPoints()
    dim:SetTexture(0, 0, 0, 0.35)
    dim:Hide()
    visuals.dim = dim
    
    -- New Item Glow
    local glow = button:CreateTexture(nil, "OVERLAY")
    glow:SetAllPoints()
    glow:SetTexture("Interface\\Buttons\\UI-ActionButton-Border")
    glow:SetBlendMode("ADD")
    glow:SetVertexColor(0.2, 1.0, 0.2, 0.6)
    glow:Hide()
    visuals.glow = glow

    -- Search highlight
    local searchGlow = button:CreateTexture(nil, "OVERLAY")
    searchGlow:SetAllPoints()
    searchGlow:SetTexture("Interface\\Buttons\\UI-ActionButton-Border")
    searchGlow:SetBlendMode("ADD")
    searchGlow:SetVertexColor(1.0, 0.82, 0.2, 0.6)
    searchGlow:Hide()
    visuals.searchGlow = searchGlow
    
    -- ILvl
    local ilvl = button:CreateFontString(nil, "OVERLAY", "NumberFontNormalSmall")
    ilvl:SetPoint("TOPLEFT", 2, -2)
    ilvl:SetTextColor(1, 1, 0)
    ilvl:Hide()
    visuals.ilvl = ilvl
    
    button._dcqosVisuals = visuals
    return visuals
end

local function UpdateButtonVisuals(button, bag, slot, searchText)
    local settings = addon.settings.bags
    if not settings.enabled then return end
    
    local visuals = CreateButtonVisuals(button)
    
    visuals.border:Hide()
    visuals.dim:Hide()
    visuals.glow:Hide()
    visuals.searchGlow:Hide()
    visuals.ilvl:Hide()
    button:SetAlpha(1)
    
    local texture, count, locked, quality, readable, lootable, link = GetContainerItemInfo(bag, slot)

    if not link then
        link = GetContainerItemLink(bag, slot)
    end
    
    if not texture then return end

    if quality ~= nil then
        quality = tonumber(quality)
    end
    
    -- Quality Fallback
    if (not quality or quality < 0) and link then
        local _, _, q = GetItemInfo(link)
        if q then quality = q end
    end

    local itemId = GetItemIdFromLink(link)
    local isJunk, isNeverSell = GetJunkStateForItem(itemId, quality)
    
    -- 1. Quality / Classification Border
    if settings.qualityBorders and quality and quality >= 0 then
        local r, g, b = GetItemQualityColor(quality)
        visuals.border:SetVertexColor(r, g, b)
        visuals.border:Show()
    end

    -- 2. Junk / Never-Sell overrides
    if settings.junkHighlight then
        if isJunk then
            visuals.dim:Show()
            visuals.border:SetVertexColor(0.90, 0.25, 0.25)
            visuals.border:Show()
        elseif isNeverSell then
            -- Items explicitly marked as valuable should be visually distinct.
            visuals.border:SetVertexColor(0.25, 0.70, 1.00)
            visuals.border:Show()
        end
    end
    
    -- 3. New Item
    if IsItemNew(bag, slot) then
        visuals.glow:Show()
    end
    
    -- 4. ILvl
    if settings.showIlvl and link then
        local _, _, _, itemLevel = GetItemInfo(link)
        if quality == HEIRLOOM_QUALITY then
            itemLevel = ScanBagItemLevel(bag, slot) or itemLevel
        end
        if itemLevel and itemLevel > 1 then
            visuals.ilvl:SetText(itemLevel)
            visuals.ilvl:Show()
        end
    end
    
    -- 5. Search
    local search = NormalizeSearchText(searchText)
    if settings.searchHighlight and search ~= "" then
        local match = false
        if link then
            local name, _, _, _, _, type, subtype, _, equipLoc = GetItemInfo(link)
            
            if name and name:lower():find(search, 1, true) then match = true end
            if type and type:lower():find(search, 1, true) then match = true end
            if subtype and subtype:lower():find(search, 1, true) then match = true end
            if equipLoc and _G[equipLoc] and _G[equipLoc]:lower():find(search, 1, true) then match = true end
        end
        
        if match then
            visuals.searchGlow:Show()
            button:SetAlpha(1)
        elseif settings.fadeNonMatch then
            button:SetAlpha(settings.fadeAlpha)
            visuals.border:Hide()
        end
    end
end

-- ============================================================
-- OneBag Implementation
-- ============================================================
local function CreateBagProxy(bagID, parent)
    if bagProxies[bagID] then return bagProxies[bagID] end
    local f = CreateFrame("Frame", "DCQoS_BagProxy_" .. bagID, parent)
    f:SetID(bagID)
    bagProxies[bagID] = f
    return f
end

-- The main bank slots are inventory slots to the client: SetBagItem, which the container template's handler calls,
-- answers nothing for bag -1.
local function BankItemButton_OnEnter(self)
    GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
    GameTooltip:SetInventoryItem("player", BankButtonIDToInvSlotID(self:GetID()))
    CursorUpdate(self)
end

local function GetOrCreateButton(bag, slot, parentFrame)
    if not itemButtons[bag] then itemButtons[bag] = {} end
    if itemButtons[bag][slot] then return itemButtons[bag][slot] end
    
    local proxy = CreateBagProxy(bag, parentFrame)
    local name = "DCQoS_Item_" .. bag .. "_" .. slot
    
    local button = CreateFrame("Button", name, proxy, "ContainerFrameItemButtonTemplate")
    if ContainerFrameItemButton_OnLoad then
        ContainerFrameItemButton_OnLoad(button)
    end
    button:SetID(slot)
    button.bag = bag  -- Store bag ID for tooltip/click handling
    if bag == BANK_CONTAINER then
        button:SetScript("OnEnter", BankItemButton_OnEnter)
        button.UpdateTooltip = BankItemButton_OnEnter
    end
    
    itemButtons[bag][slot] = button
    return button
end

-- Quest overlay, as stock ContainerFrame_Update (and WoW Forever's retail bag) does it: "!" on an item that
-- starts a quest not yet in the log, a gold border on quest items and on starters whose quest is accepted.
-- The template already owns the texture ($parentIconQuestTexture); it only needs filling.
local function UpdateButtonQuestTexture(button, bag, slot)
    local questTexture = _G[button:GetName() .. "IconQuestTexture"]
    if not questTexture then return end

    local isQuestItem, questId, isActive = GetContainerItemQuestInfo(bag, slot)
    if questId and not isActive then
        questTexture:SetTexture(TEXTURE_ITEM_QUEST_BANG or "Interface\\ContainerFrame\\UI-Icon-QuestBang")
        questTexture:Show()
    elseif questId or isQuestItem then
        questTexture:SetTexture(TEXTURE_ITEM_QUEST_BORDER or "Interface\\ContainerFrame\\UI-Icon-QuestBorder")
        questTexture:Show()
    else
        questTexture:Hide()
    end
end

local function UpdateButtonCooldown(button, bag, slot)
    local cooldown = _G[button:GetName() .. "Cooldown"]
    if cooldown then
        local start, duration, enable = GetContainerItemCooldown(bag, slot)
        CooldownFrame_SetTimer(cooldown, start, duration, enable)
    end
end

-- Update the item display on a button (texture, count, quality)
local function UpdateButtonItem(button, bag, slot)
    local texture, count, locked, quality, readable, lootable, link = GetContainerItemInfo(bag, slot)

    if not link then
        link = GetContainerItemLink(bag, slot)
    end
    
    -- Set item texture
    SetItemButtonTexture(button, addon:FixItemIcon(texture, link))
    
    -- Set item count
    SetItemButtonCount(button, count)
    
    -- Set locked state (grayed out)
    SetItemButtonDesaturated(button, IsBagSlotLocked(locked))

    UpdateButtonQuestTexture(button, bag, slot)

    UpdateButtonCooldown(button, bag, slot)

    -- Update normal texture for empty slots
    local normalTexture = _G[button:GetName() .. "NormalTexture"]
    if normalTexture then
        if texture then
            normalTexture:SetTexture("Interface\\Buttons\\UI-Quickslot2")
        else
            normalTexture:SetTexture("Interface\\Buttons\\UI-Quickslot")
        end
        if IsMarkedReagentBag(bag) then
            normalTexture:SetVertexColor(REAGENT_SLOT_COLOR[1], REAGENT_SLOT_COLOR[2], REAGENT_SLOT_COLOR[3])
        else
            normalTexture:SetVertexColor(1, 1, 1)
        end
    end
end

LayoutFrame = function(frameDefName)
    local frame = frames[frameDefName]
    if not frame then return end
    SyncReagentBag()
    
    local def = FRAMES[frameDefName]
    local settings = addon.settings.bags
    local cols = settings[def.colsSetting] or 10
    local size = 37
    local spacing = 2
    local padding = 10
    
    local col, row = 0, 0
    local searchText = NormalizeSearchText(frame.searchBox:GetText())
    
    -- Clear all buttons first to prevent ghost items (e.g. when swapping to smaller bags)
    for _, bag in ipairs(def.bags) do
        if itemButtons[bag] then
            for _, button in pairs(itemButtons[bag]) do
                button:Hide()
            end
        end
    end
    
    for _, bag in ipairs(def.bags) do
        local numSlots = GetContainerNumSlots(bag)
        for slot = 1, numSlots do
            local button = GetOrCreateButton(bag, slot, frame)
            -- Note: button parent is already set to proxy (for correct BagID), do not reparent to frame
            button:ClearAllPoints()
            button:SetPoint("TOPLEFT", frame, "TOPLEFT", padding + (col * (size + spacing)), -padding - 40 - (row * (size + spacing)))
            button:Show()
            
            -- Update base item display (texture, count, cooldown)
            UpdateButtonItem(button, bag, slot)
            -- Update visual overlays (borders, glows, search)
            UpdateButtonVisuals(button, bag, slot, searchText)
            
            col = col + 1
            if col >= cols then
                col = 0
                row = row + 1
            end
        end
    end
    
    if col == 0 then row = row - 1 end
    local width = (cols * (size + spacing)) + (padding * 2) - spacing
    local baseHeight = ((row + 1) * (size + spacing)) + padding + 40 + 5
    
    -- Add extra height for bank bag slots container
    local height = baseHeight
    if frameDefName == "bank" then
        height = baseHeight + 130  -- Extra space for bag slots + purchase (increased)
    end
    
    frame:SetSize(width, height)
    
    -- Update Info
    if frame.infoText then
        local free, total = 0, 0
        for _, bag in ipairs(def.bags) do
            local f, t = GetContainerNumFreeSlots(bag), GetContainerNumSlots(bag)
            free = free + f
            total = total + t
        end
        frame.infoText:SetText(string.format("Free: %d / %d", free, total))
    end
    
    -- Update Money
    if frameDefName == "inventory" and frame.moneyFrame then
        MoneyFrame_Update(frame.moneyFrame:GetName(), GetMoney())
    end
end

local function CreateBagFrame(frameDefName)
    if frames[frameDefName] then return frames[frameDefName] end
    
    local def = FRAMES[frameDefName]
    local f = CreateFrame("Frame", "DCQoS_" .. frameDefName, UIParent)
    f:SetFrameStrata("HIGH")
    f:SetToplevel(true)
    f:EnableMouse(true)
    f:SetMovable(true)
    f:SetClampedToScreen(true)
    
    f:SetBackdrop({
        bgFile = "Interface\\DialogFrame\\UI-DialogBox-Background",
        edgeFile = "Interface\\DialogFrame\\UI-DialogBox-Border",
        tile = true, tileSize = 32, edgeSize = 32,
        insets = { left = 11, right = 12, top = 12, bottom = 11 }
    })
    ApplyLeaderboardsStyle(f)
    
    f:SetScript("OnMouseDown", function(self, button)
        if button == "LeftButton" then self:StartMoving() end
    end)
    f:SetScript("OnMouseUp", function(self) self:StopMovingOrSizing() end)
    
    local close = CreateFrame("Button", nil, f, "UIPanelCloseButton")
    close:SetPoint("TOPRIGHT", -2, -2)
    
    local title = f:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    title:SetPoint("TOPLEFT", 10, -10)
    title:SetText(def.title)
    
    -- Search
    local search = CreateFrame("EditBox", "DCQoS_"..frameDefName.."_Search", f, "InputBoxTemplate")
    search:SetSize(120, 20)
    search:SetPoint("TOP", f, "TOP", 0, -30) -- Centered horizontally, moved up 2 pixels
    search:SetAutoFocus(false)
    search:SetScript("OnTextChanged", function(self)
        LayoutFrame(frameDefName)
    end)
    search:SetScript("OnEscapePressed", function(self) self:ClearFocus() self:SetText("") end)
    f.searchBox = search

    local sortBtn = CreateFrame("Button", nil, f, "UIPanelButtonTemplate")
    sortBtn:SetSize(50, 20)
    sortBtn:SetPoint("RIGHT", search, "LEFT", -6, 0)
    sortBtn:SetText("Sort")
    sortBtn:SetScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_TOP")
        GameTooltip:AddLine("Sort bags", 1, 1, 1)
        GameTooltip:AddLine("Click to auto-sort your bag items.", 0.8, 0.8, 0.8)
        GameTooltip:Show()
    end)
    sortBtn:SetScript("OnLeave", function()
        GameTooltip:Hide()
    end)
    sortBtn:SetScript("OnClick", function()
        StartBagSort(frameDefName)
    end)
    f.sortButton = sortBtn
    
    local ph = search:CreateFontString(nil, "ARTWORK", "GameFontDisableSmall")
    ph:SetPoint("LEFT", 5, 0)
    ph:SetText("Search...")
    search:SetScript("OnEditFocusGained", function() ph:Hide() end)
    search:SetScript("OnEditFocusLost", function(self) if self:GetText()=="" then ph:Show() end end)
    
    -- Info (moved to top bar, next to title)
    local info = f:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    info:SetPoint("LEFT", title, "RIGHT", 10, 0)
    f.infoText = info
    
    -- Money (moved to top bar, anchored after info with fixed width spacing)
    if frameDefName == "inventory" then
        local money = CreateFrame("Frame", "DCQoS_MoneyFrame", f, "SmallMoneyFrameTemplate")
        money:SetPoint("LEFT", info, "RIGHT", 15, 0)  -- Fixed position after info text
        f.moneyFrame = money
    end
    
    -- Position at bottom-right (like Blizzard bags)
    f:SetPoint("BOTTOMRIGHT", UIParent, "BOTTOMRIGHT", -20, 120)
    f:Hide()
    
    -- Force refresh when shown
    f:SetScript("OnShow", function(self)
        if IsDebug() then
            addon:Debug("Frame " .. frameDefName .. " shown, forcing refresh")
        end
        LayoutFrame(frameDefName)
    end)

    if frameDefName == "bank" then
        -- The stock window stays open off-screen and holds the bank session. While it is open, a right-click on an
        -- item in the bags puts the item into the bank, so it must close together with this window.
        f:SetScript("OnHide", function(self)
            if not self:IsShown() and BankFrame and BankFrame:IsShown() then
                HideUIPanel(BankFrame)
            end
        end)
    end

    -- Register for Escape key closing
    tinsert(UISpecialFrames, f:GetName())
    
    frames[frameDefName] = f
    return f
end

local function StripBankFrameVisuals()
    if not BankFrame then return end

    local regions = {
        BankFramePortrait,
        BankFrameTitleText,
        BankFrameBg,
        BankFrameBackground,
        BankFrameTopLeft,
        BankFrameTopRight,
        BankFrameBottomLeft,
        BankFrameBottomRight,
        BankFrameTexture0,
        BankFrameTexture1,
        BankFrameTexture2,
        BankFrameTexture3,
        BankFrameCloseButton,
        BankFrameMoneyFrame,
    }

    for _, region in ipairs(regions) do
        if region then
            region:Hide()
        end
    end

    if BankFrame.SetBackdrop then
        BankFrame:SetBackdrop(nil)
    end
    if BankFrame.SetBackdropColor then
        BankFrame:SetBackdropColor(0, 0, 0, 0)
    end
    if BankFrame.SetBackdropBorderColor then
        BankFrame:SetBackdropBorderColor(0, 0, 0, 0)
    end
end

-- ============================================================
-- Default Frame Support (Fallback)
-- ============================================================
local function UpdateDefaultContainerFrame(frame)
    local settings = addon.settings.bags
    if settings.oneBag then return end -- Don't touch if OneBag is on
    
    local bag = frame:GetID()
    local name = frame:GetName()
    
    if not bag or not name then return end
    
    local numSlots = GetContainerNumSlots(bag)
    for slot = 1, numSlots do
        local button = _G[name .. "Item" .. slot]
        if button then
            UpdateButtonVisuals(button, bag, slot, "")
        end
    end
end

local function UpdateDefaultBankFrame()
    local settings = addon.settings.bags
    if settings.oneBag then return end
    
    local bag = -1
    for slot = 1, 28 do
        local button = _G["BankFrameItem" .. slot]
        if button then
            UpdateButtonVisuals(button, bag, slot, "")
        end
    end
end

-- ============================================================
-- Event Handlers
-- ============================================================
local function OnBagUpdate(bag)
    if bag ~= nil then
        bag = tonumber(bag) or bag
    end
    local settings = addon.settings.bags
    
    -- Debug logging
    if IsDebug() then
        addon:Debug("OnBagUpdate fired for bag: " .. ToDebugString(bag))
    end
    
    if settings.oneBag then
        -- OneBag Mode - always refresh shown frames.
        -- Filtering by the reported bagID used to skip refreshes whose bagID
        -- didn't match a frame's slot list. That filter missed cases like
        -- replacing an equipped bag (dragging a new bag onto slot 1-4):
        -- the container's identity/size changes but the event doesn't always
        -- reliably report the affected bagID, leaving the OneBag view stale
        -- until it was closed and reopened. A full layout refresh is cheap,
        -- so just always do it for any bag-content change while shown.
        RefreshShownFrames()
        if IsDebug() then
            addon:Debug("OneBag frame refreshed for bag " .. ToDebugString(bag))
        end
    else
        -- Default Mode
        for i = 1, 13 do
            local frame = _G["ContainerFrame" .. i]
            if frame and frame:IsShown() and frame:GetID() == bag then
                UpdateDefaultContainerFrame(frame)
            end
        end
        if bag == -1 and BankFrame and BankFrame:IsShown() then
            UpdateDefaultBankFrame()
        end
    end
end

local function IsOneBagFrameShown()
    return (frames.inventory and frames.inventory:IsShown()) or (frames.bank and frames.bank:IsShown())
end

-- One looted item or one accepted quest sends several events: the layout runs once, in the next frame.
local refreshQueued
RefreshShownFrames = function()
    if refreshQueued or (addon.settings.bags.oneBag and not IsOneBagFrameShown()) then return end
    refreshQueued = true

    addon:DelayedCall(0, function()
        refreshQueued = nil
        if addon.settings.bags.oneBag then
            if frames.inventory and frames.inventory:IsShown() then LayoutFrame("inventory") end
            if frames.bank and frames.bank:IsShown() then LayoutFrame("bank") end
        else
            for i = 1, 13 do
                local f = _G["ContainerFrame"..i]
                if f and f:IsShown() then UpdateDefaultContainerFrame(f) end
            end
            if BankFrame and BankFrame:IsShown() then UpdateDefaultBankFrame() end
        end
    end)
end

-- Every spell the player casts sends BAG_UPDATE_COOLDOWN; only the swipes change.
local function RefreshCooldowns()
    for frameName, frame in pairs(frames) do
        if frame:IsShown() then
            for _, bag in ipairs(FRAMES[frameName].bags) do
                for slot, button in pairs(itemButtons[bag] or {}) do
                    if button:IsShown() then
                        UpdateButtonCooldown(button, bag, slot)
                    end
                end
            end
        end
    end
end

local function OpenInventory()
    if not addon.settings.bags.oneBag then return end
    local firstTime = not frames.inventory
    local f = CreateBagFrame("inventory")
    if IsDebug() then
        addon:Debug("OpenInventory called, showing=" .. ToDebugString(not f:IsShown()))
    end

    -- OnShow lays the window out; while it is open the bag events keep it current
    f:Show()
    if firstTime then
        -- Item data can still be on its way right after login
        addon:DelayedCall(0.1, RefreshShownFrames)
    end

    -- Hide default bags
    for i = 1, 13 do
        local def = _G["ContainerFrame"..i]
        if def then def:Hide() end
    end
end

local function CloseInventory()
    if frames.inventory then frames.inventory:Hide() end
end

local function EmbedBankBagSlots(bankFrame)
    if not BankFrame then return end
    if bankFrame._bankSlotsEmbedded then return end
    bankFrame._bankSlotsEmbedded = true

    -- Create a container for bank bag slots at the bottom of the DC bank frame
    local bagSlotsContainer = CreateFrame("Frame", nil, bankFrame)
    bagSlotsContainer:SetSize(400, 130)
    bagSlotsContainer:SetPoint("BOTTOM", bankFrame, "BOTTOM", 0, 8)
    bankFrame.bagSlotsContainer = bagSlotsContainer

    -- Title for bag slots
    local bagSlotsTitle = bagSlotsContainer:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    bagSlotsTitle:SetPoint("TOP", bagSlotsContainer, "TOP", 0, 0)
    bagSlotsTitle:SetText("Bag Slots")

    -- Reparent the bank bag slot buttons (BankSlotsFrame children)
    local slotSize = 37
    local spacing = 4
    local numBankSlots = NUM_BANKBAGSLOTS or 7
    local totalWidth = (numBankSlots * slotSize) + ((numBankSlots - 1) * spacing)
    local startX = -totalWidth / 2 + slotSize / 2

    for i = 1, numBankSlots do
        local bagSlot = _G["BankFrameBag" .. i]
        if bagSlot then
            bagSlot:SetParent(bagSlotsContainer)
            bagSlot:ClearAllPoints()
            bagSlot:SetPoint("CENTER", bagSlotsContainer, "TOP", startX + ((i - 1) * (slotSize + spacing)), -35)
            bagSlot:Show()
        end
    end

    -- Reparent purchase info text (Do you wish to purchase...)
    if BankFramePurchaseInfo then
        BankFramePurchaseInfo:SetParent(bagSlotsContainer)
        BankFramePurchaseInfo:ClearAllPoints()
        BankFramePurchaseInfo:SetPoint("TOP", bagSlotsContainer, "TOP", 0, -60)
        BankFramePurchaseInfo:Show()
    end

    -- Reparent cost text
    if BankFrameSlotCost then
        BankFrameSlotCost:SetParent(bagSlotsContainer)
        BankFrameSlotCost:ClearAllPoints()
        BankFrameSlotCost:SetPoint("BOTTOM", bagSlotsContainer, "BOTTOM", -40, 10)
        BankFrameSlotCost:Show()
    end

    -- Reparent purchase button
    if BankFramePurchaseButton then
        BankFramePurchaseButton:SetParent(bagSlotsContainer)
        BankFramePurchaseButton:ClearAllPoints()
        BankFramePurchaseButton:SetPoint("BOTTOM", bagSlotsContainer, "BOTTOM", 40, 8)
        BankFramePurchaseButton:Show()
    end
end

local function OpenBank()
    if not addon.settings.bags.oneBag then return end
    local f = CreateBagFrame("bank")
    f:ClearAllPoints()
    -- Position at original Blizzard bank frame location (top-right area)
    f:SetPoint("TOPLEFT", UIParent, "TOPLEFT", 70, -104)
    if f:IsShown() then
        LayoutFrame("bank")
    else
        f:Show()
    end

    -- Embed bag slot purchase area into our frame
    EmbedBankBagSlots(f)

    -- Completely hide the Blizzard BankFrame but keep it "open" for server interaction
    if BankFrame then
        StripBankFrameVisuals()

        -- Hide the main item slots (we show them in our frame)
        for slot = 1, 28 do
            local button = _G["BankFrameItem" .. slot]
            if button then button:Hide() end
        end

        -- Move BankFrame off-screen but keep it enabled for purchase functionality
        BankFrame:ClearAllPoints()
        BankFrame:SetPoint("TOPLEFT", UIParent, "TOPLEFT", -5000, 5000)
        BankFrame:SetAlpha(0)
    end
end

local function CloseBank()
    if frames.bank then frames.bank:Hide() end
    if BankFrame then
        BankFrame:SetAlpha(1)
        HideUIPanel(BankFrame)
    end
end

-- ============================================================
-- Module Lifecycle
-- ============================================================
function BagEnhancements.OnInitialize()
    addon:Debug("BagEnhancements initialized")
end

function BagEnhancements.OnEnable()
    local settings = addon.settings.bags

    local function IsOneBagEnabled()
        return addon.settings and addon.settings.bags and addon.settings.bags.oneBag
    end
    
    -- ============================================================
    -- OneBag Mode: Replace bag functions (like Bagnon)
    -- ============================================================
    if settings.oneBag and not BagEnhancements.oneBagHooksInstalled then
        local function IsInventoryBagSlot(bagSlot)
            SyncReagentBag()
            for _, b in ipairs(FRAMES.inventory.bags) do
                if b == bagSlot then
                    return true
                end
            end
            return false
        end

        local function HideDefaultBags()
            for i = 1, 13 do
                local f = _G["ContainerFrame"..i]
                if f then f:Hide() end
            end
        end

        local function IsAnyInventoryContainerShown()
            for i = 1, 13 do
                local f = _G["ContainerFrame"..i]
                if f and f:IsShown() and IsInventoryBagSlot(f:GetID()) then
                    return true
                end
            end
            return false
        end

        local function SyncInventoryToBlizzardState()
            if not IsOneBagEnabled() then return end
            if IsAnyInventoryContainerShown() then
                OpenInventory()
                HideDefaultBags()
            else
                CloseInventory()
            end
        end

        local function QueueSyncInventoryToBlizzardState()
            if not IsOneBagEnabled() then return end
            addon:DelayedCall(0, function()
                if not IsOneBagEnabled() then
                    return
                end
                SyncInventoryToBlizzardState()
            end)
        end

        -- The stock functions toggle the stock bag windows, which never stay open here, so to them every call is an
        -- opening. What the player wants follows from the state of this window before the call. ToggleBackpack and
        -- OpenAllBags call ToggleBag themselves: all calls in one frame are one toggle.
        local toggleQueued, wasShown, keepOpen

        local function QueueToggleInventory()
            if toggleQueued or not IsOneBagEnabled() then return end
            toggleQueued = true
            wasShown = frames.inventory and frames.inventory:IsShown()
            addon:DelayedCall(0, function()
                local close = wasShown and not keepOpen
                toggleQueued, wasShown, keepOpen = nil, nil, nil
                if not IsOneBagEnabled() then return end

                HideDefaultBags()
                if close then
                    CloseInventory()
                else
                    OpenInventory()
                end
            end)
        end

        -- For the calls that mean "open", such as a vendor or mailbox opening the bags: they pass through
        -- ToggleBackpack as well and must not close an open window.
        local function ForceOpenInventory()
            if not IsOneBagEnabled() then return end
            keepOpen = toggleQueued
            OpenInventory()
            HideDefaultBags()
        end

        hooksecurefunc("OpenBackpack", ForceOpenInventory)

        hooksecurefunc("ToggleBackpack", QueueToggleInventory)

        hooksecurefunc("ToggleBag", function(bagSlot)
            if not IsOneBagEnabled() then return end
            if not IsInventoryBagSlot(bagSlot) then return end
            QueueToggleInventory()
        end)

        if ToggleAllBags then
            hooksecurefunc("ToggleAllBags", QueueToggleInventory)
        end

        hooksecurefunc("OpenAllBags", function(forceOpen)
            if forceOpen or not toggleQueued then
                ForceOpenInventory()
            else
                HideDefaultBags()
            end
        end)

        hooksecurefunc("OpenBag", function(bagSlot)
            if not IsInventoryBagSlot(bagSlot) then return end
            ForceOpenInventory()
        end)
        
        -- Hook CloseAllBags (cannot replace, needed for combat/game menu)
        hooksecurefunc("CloseAllBags", function()
            QueueSyncInventoryToBlizzardState()
        end)
        
        -- Hook CloseBackpack
        hooksecurefunc("CloseBackpack", function()
            QueueSyncInventoryToBlizzardState()
        end)

        BagEnhancements.oneBagHooksInstalled = true
    end
    
    -- Default Frame Hooks (Fallback for non-OneBag mode)
    if not BagEnhancements.defaultHooksInstalled then
        hooksecurefunc("ContainerFrame_Update", function(frame)
            if not IsOneBagEnabled() then
                UpdateDefaultContainerFrame(frame)
            end
        end)
        
        if BankFrame_UpdateItems then
            hooksecurefunc("BankFrame_UpdateItems", function()
                if not IsOneBagEnabled() then
                    UpdateDefaultBankFrame()
                end
            end)
        end

        BagEnhancements.defaultHooksInstalled = true
    end
    
    -- Events
    local ev = BagEnhancements.eventFrame
    if not ev then
        ev = CreateFrame("Frame")
        BagEnhancements.eventFrame = ev
    end

    ev:UnregisterAllEvents()
    ev:RegisterEvent("BAG_UPDATE")
    ev:RegisterEvent("PLAYER_MONEY")
    ev:RegisterEvent("GET_ITEM_INFO_RECEIVED")
    ev:RegisterEvent("BAG_UPDATE_DELAYED")
    ev:RegisterEvent("BAG_UPDATE_COOLDOWN")
    ev:RegisterEvent("ITEM_PUSH")
    ev:RegisterEvent("PLAYERBANKSLOTS_CHANGED")
    ev:RegisterEvent("PLAYERBANKBAGSLOTS_CHANGED")
    ev:RegisterEvent("PLAYER_EQUIPMENT_CHANGED")
    ev:RegisterEvent("BANKFRAME_OPENED")
    ev:RegisterEvent("BANKFRAME_CLOSED")
    -- Accepting/finishing a quest turns a starter's "!" into a border (or back); no bag event fires for it.
    ev:RegisterEvent("QUEST_ACCEPTED")
    ev:RegisterEvent("UNIT_QUEST_LOG_CHANGED")

    -- What is in the bags now is not new
    SyncReagentBag()
    for _, bag in ipairs(FRAMES.inventory.bags) do
        TrackBagContents(bag)
    end

    ev:SetScript("OnEvent", function(self, event, ...)
        if IsDebug() then
            local argStr = select("#", ...) > 0 and table.concat({...}, ", ") or "none"
            addon:Debug("BagEnhancements event: " .. event .. " args: " .. argStr)
        end
        
        if event == "BAG_UPDATE" then
            local bag = tonumber((...))
            if bag and bag >= 0 and (bag <= NUM_BAG_SLOTS or bag == REAGENTBAG_CONTAINER) then
                TrackBagContents(bag)
            end
            OnBagUpdate(...)
        elseif event == "BAG_UPDATE_DELAYED" then
            if IsDebug() then
                addon:Debug("BAG_UPDATE_DELAYED - forcing refresh")
            end
            RefreshShownFrames()
        elseif event == "BAG_UPDATE_COOLDOWN" then
            RefreshCooldowns()
        elseif event == "PLAYERBANKSLOTS_CHANGED" then
            if settings.oneBag then
                RefreshShownFrames()
            elseif not settings.oneBag and BankFrame and BankFrame:IsShown() then
                UpdateDefaultBankFrame()
            end
        elseif event == "PLAYERBANKBAGSLOTS_CHANGED" or event == "PLAYER_EQUIPMENT_CHANGED" then
            -- Bag slots (backpack bags 1-4, bank bags) are equipment slots.
            -- Unequipping an empty bag removes its container without any
            -- item changing bags, so no BAG_UPDATE fires for it at all -
            -- these events are the only signal that a slot's bag came off.
            RefreshShownFrames()
        elseif event == "ITEM_PUSH" then
            OnItemPush()
            RefreshShownFrames()
        elseif event == "PLAYER_MONEY" then
            if frames.inventory and frames.inventory:IsShown() then
                MoneyFrame_Update(frames.inventory.moneyFrame:GetName(), GetMoney())
            end
        elseif event == "GET_ITEM_INFO_RECEIVED" then
            RefreshShownFrames()
        elseif event == "QUEST_ACCEPTED" or (event == "UNIT_QUEST_LOG_CHANGED" and ... == "player") then
            -- Default mode: stock ContainerFrame already handles these itself.
            if settings.oneBag then
                RefreshShownFrames()
            end
        elseif event == "BANKFRAME_OPENED" then
            if settings.oneBag then
                OpenBank()
                OpenInventory()
            end
        elseif event == "BANKFRAME_CLOSED" then
            if settings.oneBag then
                CloseBank()
                CloseInventory()
            end
        end
    end)

    if IsDebug() then
        addon:Debug("Bag Enhancements Loaded. OneBag Mode: " .. ToDebugString(settings.oneBag))
    end
end

function BagEnhancements.OnDisable()
    if BagEnhancements.eventFrame then
        BagEnhancements.eventFrame:UnregisterAllEvents()
        BagEnhancements.eventFrame:SetScript("OnEvent", nil)
    end
    if frames.inventory then frames.inventory:Hide() end
    if frames.bank then frames.bank:Hide() end
end

-- ============================================================
-- Settings
-- ============================================================
function BagEnhancements.CreateSettings(parent)
    local settings = addon.settings.bags
    local yOffset = -20
    
    local function CreateCb(text, key)
        local cb = addon:CreateCheckbox(parent)
        cb:SetPoint("TOPLEFT", 16, yOffset)
        cb.Text:SetText(text)
        cb:SetChecked(settings[key])
        cb:SetScript("OnClick", function(self)
            addon:SetSetting("bags." .. key, self:GetChecked())
            -- Force refresh
            if key == "oneBag" then
                ReloadUI() -- Safest way to switch modes
            elseif key == "markReagentBag" then
                RefreshShownFrames()
            end
        end)
        yOffset = yOffset - 30
        return cb
    end
    
    CreateCb("Enable OneBag View (Requires Reload)", "oneBag")
    CreateCb("Show Quality Borders", "qualityBorders")
    CreateCb("Highlight Junk Items (red border + dim)", "junkHighlight")
    CreateCb("Show Item Level", "showIlvl")
    CreateCb("Mark Reagent Bag Slots", "markReagentBag")
    CreateCb("Enable Search", "searchHighlight")
    
    return yOffset
end

addon:RegisterModule("BagEnhancements", BagEnhancements)
