--[[
    DC-Collection UI/MyCollectionFrame.lua
    ======================================

    "My Collection" Overview Tab
    Shows statistics per collectable type and recent additions.

    Features:
    - Collection statistics cards (mounts, pets, appearances, titles, etc.)
    - Recent additions carousel with mixed icons
    - Progress bars per category
    - Quick access to each collection type

    Author: DarkChaos-255
    Version: 1.0.0
    
    3.3.5a Compatibility Notes:
    - Uses standard WoW 3.3.5a API
    - GetItemInfo returns: name, link, quality, iLevel, reqLevel, class, subclass, maxStack, equipSlot, texture
    - GetSpellInfo returns: name, rank, icon, cost, isFunnel, powerType, castTime, minRange, maxRange
    - No C_* APIs available in 3.3.5a
]]

local DC = DCCollection
local L = DC and DC.L or {}

local MyCollection = {}
DC.MyCollection = MyCollection

-- ============================================================================
-- CONSTANTS
-- ============================================================================

local STAT_CARD_WIDTH = 150
local STAT_CARD_HEIGHT = 80
local RECENT_ICON_SIZE = 48
local MAX_RECENT_ITEMS = 12
local QUESTION_MARK_ICON = "Interface\\Icons\\INV_Misc_QuestionMark"

-- Collection type definitions with icons and display info
local COLLECTION_TYPES = {
    { key = "mounts",    name = "Mounts",      icon = "Interface\\Icons\\Ability_Mount_RidingHorse",       color = {0.4, 0.8, 1.0} },
    { key = "pets",      name = "Pets",        icon = "Interface\\Icons\\INV_Box_PetCarrier_01",           color = {0.2, 0.9, 0.4} },
    { key = "transmog",  name = "Appearances", icon = "Interface\\Icons\\INV_Chest_Cloth_17",              color = {0.9, 0.6, 0.2} },
    { key = "titles",    name = "Titles",      icon = "Interface\\Icons\\INV_Scroll_11",                   color = {0.8, 0.8, 0.2} },
    { key = "heirlooms", name = "Heirlooms",   icon = "Interface\\Icons\\INV_Sword_43",                    color = {0.9, 0.8, 0.5} },
    { key = "toys",      name = "Toys",        icon = "Interface\\Icons\\INV_Misc_Toy_10",                 color = {0.4, 0.8, 0.9} },
}

-- Class-gated quick-access shortcuts (Forms/Beastmaster). These don't have a
-- collected/total concept in this addon's data model, so the card just opens
-- the tab instead of showing a progress bar. Mirrors the same class checks
-- MainFrame.lua uses to decide whether the Forms/Beastmaster tabs exist at all.
local function BuildOverviewCardTypes()
    local types = {}
    for _, typeDef in ipairs(COLLECTION_TYPES) do
        types[#types + 1] = typeDef
    end

    if DC and DC.FormModule and type(DC.FormModule.PlayerHasForms) == "function"
        and DC.FormModule:PlayerHasForms() then
        types[#types + 1] = { key = "forms", name = "Forms",
            icon = "Interface\\Icons\\Ability_Druid_CatForm", color = {0.4, 0.9, 0.6}, noStats = true }
    end

    if select(2, UnitClass("player")) == "HUNTER" then
        types[#types + 1] = { key = "beast", name = "Beastmaster",
            icon = "Interface\\Icons\\Ability_Hunter_BeastCall", color = {0.9, 0.5, 0.3}, noStats = true }
    end

    return types
end

-- ============================================================================
-- UTILITY FUNCTIONS
-- ============================================================================

local function SafeGetText(key, fallback)
    if L and L[key] and L[key] ~= "" then
        return L[key]
    end
    return fallback
end

local function FormatNumber(num)
    if not num or num == 0 then return "0" end
    if num >= 1000 then
        return string.format("%.1fk", num / 1000)
    end
    return tostring(num)
end

local function GetCollectionStats(collType)
    if collType == "heirlooms" and DC and DC.HeirloomModule and type(DC.HeirloomModule.GetStats) == "function" then
        local ok, stats = pcall(DC.HeirloomModule.GetStats, DC.HeirloomModule)
        if ok and type(stats) == "table" and type(stats.total) == "number" and stats.total > 0 then
            return {
                collected = tonumber(stats.owned) or 0,
                total = stats.total,
            }
        end
    end

    if collType == "transmog" and DC and DC.Wardrobe and type(DC.Wardrobe.GetOverviewStats) == "function" then
        local ok, stats = pcall(DC.Wardrobe.GetOverviewStats, DC.Wardrobe)
        if ok and type(stats) == "table" and type(stats.total) == "number" and stats.total > 0 then
            return {
                collected = tonumber(stats.collected) or 0,
                total = stats.total,
            }
        end
    end

    -- Returns { collected = X, total = Y } from server data
    local stats = DC.collectionStats or {}
    local typeStats = stats[collType] or {}
    
    return {
        collected = typeStats.collected or 0,
        total = typeStats.total or 0,
    }
end

local function GetRecentAdditions()
    -- Returns array of { type, id, name, icon, timestamp } sorted by most recent
    local recent = DC.recentAdditions or {}
    
    -- Sort by timestamp descending
    table.sort(recent, function(a, b)
        return (a.timestamp or 0) > (b.timestamp or 0)
    end)
    
    return recent
end

local function OpenWardrobeInMainUI()
    if not DC then
        return
    end

    if type(DC.ShowMainFrame) == "function" then
        DC:ShowMainFrame()
    elseif type(DC.ShowMainUI) == "function" then
        DC:ShowMainUI()
    end

    if type(DC.SelectTab) == "function" then
        DC:SelectTab("wardrobe")
    end
end

local function ToPositiveNumber(value)
    local n = tonumber(value)
    if n and n > 0 then
        return n
    end
    return nil
end

local function ResolveRecentCollectionType(rawType)
    local collType = rawType

    if DC and type(DC.NormalizeCollectionType) == "function" then
        collType = DC:NormalizeCollectionType(rawType)
    elseif type(rawType) == "string" then
        collType = string.lower(rawType)
    end

    if collType == "companions" then
        return "pets"
    end

    return collType
end

-- Returns definition, collection type, and the key the definition was found
-- under (chat links need that key, not just the definition).
local function ResolveRecentDefinitionKey(data)
    if not DC or type(DC.GetDefinition) ~= "function" or type(data) ~= "table" then
        return nil, ResolveRecentCollectionType(data and data.type), nil
    end

    local collType = ResolveRecentCollectionType(data.type)

    -- Appended one at a time: a nil dropped into the middle of a table
    -- constructor cuts ipairs short and silently skips the later candidates.
    local candidates = {}
    local function AddCandidate(value)
        local n = ToPositiveNumber(value)
        if n then
            candidates[#candidates + 1] = n
        end
    end
    AddCandidate(data.id)
    AddCandidate(data.itemId)
    AddCandidate(data.spellId)

    for _, candidate in ipairs(candidates) do
        local def = DC:GetDefinition(collType, candidate)
        if def then
            return def, collType, candidate
        end
    end

    return nil, collType, candidates[1]
end

local function ResolveRecentDefinition(data)
    local def, collType = ResolveRecentDefinitionKey(data)
    return def, collType
end

local function ResolveRecentTooltipIds(data, def)
    local itemId = ToPositiveNumber(data and data.itemId)
    local spellId = ToPositiveNumber(data and data.spellId)

    if type(def) == "table" then
        if not itemId then
            itemId = ToPositiveNumber(def.itemId or def.item_id or def.itemID)
        end
        if not spellId then
            spellId = ToPositiveNumber(def.spellId or def.spell_id or def.spellID)
        end
    end

    return itemId, spellId
end

local function ResolveRecentIcon(data, def, collType)
    local icon = data and data.icon
    if type(icon) == "string" and icon ~= "" and icon ~= QUESTION_MARK_ICON then
        return icon
    end

    local resolveId = ToPositiveNumber(data and data.id)
    local itemId, spellId = ResolveRecentTooltipIds(data, def)
    if not resolveId then
        resolveId = itemId or spellId
    end

    if DC and type(DC.ResolveDefinitionIcon) == "function" then
        local resolved = DC:ResolveDefinitionIcon(collType, resolveId, def)
        if type(resolved) == "string" and resolved ~= "" then
            return resolved
        end
    end

    if itemId and type(GetItemInfo) == "function" then
        local itemIcon = select(10, GetItemInfo(itemId))
        if itemIcon and itemIcon ~= "" then
            return itemIcon
        end
    end

    if spellId and type(GetSpellInfo) == "function" then
        local _, _, spellIcon = GetSpellInfo(spellId)
        if spellIcon and spellIcon ~= "" then
            return spellIcon
        end
    end

    return QUESTION_MARK_ICON
end

local function GetRecentTypeDisplayInfo(rawType)
    local recentType = ResolveRecentCollectionType(rawType)
    if type(recentType) == "string" then
        recentType = string.lower(recentType)
    end

    for _, typeDef in ipairs(COLLECTION_TYPES) do
        if typeDef.key == recentType then
            return typeDef.name, typeDef.color
        end
    end

    local aliases = {
        mount = "mounts",
        mounts = "mounts",
        pet = "pets",
        pets = "pets",
        companion = "pets",
        companions = "pets",
        transmog = "transmog",
        appearance = "transmog",
        appearances = "transmog",
        title = "titles",
        titles = "titles",
        heirloom = "heirlooms",
        heirlooms = "heirlooms",
        toy = "toys",
        toys = "toys",
    }

    local canonical = aliases[recentType or ""]
    if canonical then
        for _, typeDef in ipairs(COLLECTION_TYPES) do
            if typeDef.key == canonical then
                return typeDef.name, typeDef.color
            end
        end
    end

    local label = tostring(recentType or rawType or "Unknown")
    label = string.gsub(label, "_", " ")
    label = string.gsub(label, "(%a)([%w']*)", function(first, rest)
        return string.upper(first) .. string.lower(rest)
    end)

    return label, { 1, 1, 1 }
end

local function FindRecentTargetInList(list, recentData)
    if type(list) ~= "table" or type(recentData) ~= "table" then
        return nil, nil
    end

    local wantedId = tostring(recentData.id or "")
    local wantedSpellId = ToPositiveNumber(recentData.spellId)
    local wantedItemId = ToPositiveNumber(recentData.itemId)
    local wantedName =
        type(recentData.name) == "string" and string.lower(recentData.name) or nil

    local function Matches(entry)
        if type(entry) ~= "table" then
            return false
        end

        local def = entry.definition or {}

        if wantedId ~= "" and tostring(entry.id or "") == wantedId then
            return true
        end

        if wantedSpellId then
            local spellId =
                ToPositiveNumber(entry.spellId) or
                ToPositiveNumber(entry.spell_id) or
                ToPositiveNumber(def.spellId) or
                ToPositiveNumber(def.spell_id)
            if spellId and spellId == wantedSpellId then
                return true
            end
        end

        if wantedItemId then
            local itemId =
                ToPositiveNumber(entry.itemId) or
                ToPositiveNumber(entry.item_id) or
                ToPositiveNumber(def.itemId) or
                ToPositiveNumber(def.item_id)
            if itemId and itemId == wantedItemId then
                return true
            end
        end

        if wantedName and wantedName ~= "" then
            local entryName = entry.name or def.name
            if type(entryName) == "string" and string.lower(entryName) == wantedName then
                return true
            end
        end

        return false
    end

    for idx, entry in ipairs(list) do
        if Matches(entry) then
            return entry, idx
        end
    end

    return nil, nil
end

local function EstimateButtonsPerPage(container, petButtonMode)
    if not container then
        return 1
    end

    local count = 0
    for _, child in ipairs({ container:GetChildren() }) do
        if petButtonMode then
            if child and child.petData then
                count = count + 1
            end
        else
            if child and child.GetObjectType and child:GetObjectType() == "Button" then
                count = count + 1
            end
        end
    end

    if count > 0 then
        return count
    end

    return 1
end

local function FocusRecentMount(data)
    if not DC then
        return
    end

    if type(DC.SelectTab) == "function" then
        DC:SelectTab("mounts")
    end

    if type(DC.GetFilteredItems) ~= "function" then
        return
    end

    local items = DC:GetFilteredItems() or {}
    local target, targetIndex = FindRecentTargetInList(items, data)
    if not target then
        return
    end

    DC.selectedItem = target

    if targetIndex and targetIndex > 0 then
        local mountListChild =
            DC.MainFrame and DC.MainFrame.Content and DC.MainFrame.Content.mountListChild
        local perPage = EstimateButtonsPerPage(mountListChild, false)
        DC.currentPage = math.max(1, math.ceil(targetIndex / perPage))
    end

    if type(DC.PopulateMountList) == "function" then
        DC:PopulateMountList()
    end

    if type(DC.UpdateMountPreview) == "function" then
        DC:UpdateMountPreview(target)
    end
end

local function FocusRecentPet(data)
    if not DC then
        return
    end

    if type(DC.SelectTab) == "function" then
        DC:SelectTab("pets")
    end

    local petJournal = DC.PetJournal
    if not petJournal then
        return
    end

    if type(petJournal.UpdatePetList) == "function" then
        petJournal:UpdatePetList()
    end

    local pets = petJournal.filteredPets or {}
    local target, targetIndex = FindRecentTargetInList(pets, data)
    if not target then
        return
    end

    if targetIndex and targetIndex > 0 then
        local scrollChild =
            petJournal.frame and petJournal.frame.listFrame and petJournal.frame.listFrame.scrollChild
        local perPage = EstimateButtonsPerPage(scrollChild, true)
        petJournal.currentPage = math.max(1, math.ceil(targetIndex / perPage))
    end

    if type(petJournal.RefreshList) == "function" then
        petJournal:RefreshList()
    end

    if type(petJournal.SelectPet) == "function" then
        petJournal:SelectPet(target)
    end
end

local function FocusRecentGridItem(tabKey, data)
    if not DC then
        return
    end

    if type(DC.SelectTab) == "function" then
        DC:SelectTab(tabKey)
    end

    if type(DC.GetFilteredItems) ~= "function" then
        return
    end

    local items = DC:GetFilteredItems() or {}
    local target, targetIndex = FindRecentTargetInList(items, data)
    if not target then
        return
    end

    if targetIndex and targetIndex > 0 then
        local scrollChild =
            DC.MainFrame and DC.MainFrame.Content and DC.MainFrame.Content.scrollChild
        local perPage = EstimateButtonsPerPage(scrollChild, false)
        DC.currentPage = math.max(1, math.ceil(targetIndex / perPage))
    end

    if type(DC.PopulateGrid) == "function" then
        DC:PopulateGrid()
    end

    if type(DC.UpdateDetailsPanel) == "function" then
        DC:UpdateDetailsPanel(target)
    end
end

local function FocusRecentTransmog(data)
    OpenWardrobeInMainUI()

    if not DC or not DC.Wardrobe or type(DC.Wardrobe.PreviewAppearance) ~= "function" then
        return
    end

    local previewItemId = ToPositiveNumber(data and data.itemId) or ToPositiveNumber(data and data.id)
    if not previewItemId then
        return
    end

    local function Preview()
        DC.Wardrobe:PreviewAppearance(previewItemId)
        if type(DC.Wardrobe.ShowTooltipPreview) == "function" then
            DC.Wardrobe:ShowTooltipPreview(previewItemId)
        end
    end

    if type(DC.After) == "function" then
        DC.After(0.05, Preview)
    else
        Preview()
    end
end

-- Focus a collection entry (mount/pet/appearance/title/heirloom/toy) in the main
-- UI. Shared by the recent-additions strip below and by the mount/pet chat
-- links in Modules/CollectionLinks.lua.
--
-- data: { type = "mounts"|"pets"|..., id = <definition key>, spellId/itemId =
-- optional secondary keys, name = optional display name }
local function OpenRecentItem(data)
    local collType = ResolveRecentCollectionType(data and data.type)

    if collType == "mounts" then
        FocusRecentMount(data)
    elseif collType == "pets" then
        FocusRecentPet(data)
    elseif collType == "transmog" then
        FocusRecentTransmog(data)
    elseif collType == "titles" or collType == "heirlooms" or collType == "toys" then
        FocusRecentGridItem(collType, data)
    elseif type(DC.SelectTab) == "function" and type(collType) == "string" and collType ~= "" then
        DC:SelectTab(collType)
    end
end

function DC:FocusCollectionEntry(data)
    OpenRecentItem(data)
end

-- ============================================================================
-- FRAME CREATION
-- ============================================================================

function MyCollection:Create(parent)
    if self.frame then
        return self.frame
    end

    local frame = CreateFrame("Frame", "DCMyCollectionFrame", parent)
    frame:SetAllPoints(parent)
    frame:Hide()

    -- Header
    local header = frame:CreateFontString(nil, "OVERLAY", "GameFontNormalLarge")
    header:SetPoint("TOPLEFT", frame, "TOPLEFT", 10, -10)
    header:SetText("My Collection")
    frame.header = header

    -- Refresh button (fallback when initial sync hasn't populated yet)
    local refreshBtn = CreateFrame("Button", nil, frame, "UIPanelButtonTemplate")
    refreshBtn:SetSize(90, 22)
    refreshBtn:SetPoint("TOPRIGHT", frame, "TOPRIGHT", -12, -10)
    refreshBtn:SetText("Refresh")
    refreshBtn:SetScript("OnClick", function()
        if DC and type(DC.RequestInitialDataWithRetry) == "function" then
            DC:RequestInitialDataWithRetry(8, 1)
        elseif DC and type(DC.RequestInitialData) == "function" then
            DC:RequestInitialData(false)
        elseif DC and type(DC.RequestStats) == "function" then
            DC:RequestStats()
        end
    end)
    frame.refreshBtn = refreshBtn

    local loadingText = frame:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    loadingText:SetPoint("TOPRIGHT", refreshBtn, "BOTTOMRIGHT", 0, -6)
    loadingText:SetJustifyH("RIGHT")
    loadingText:SetTextColor(0.8, 0.8, 0.8)
    loadingText:SetText("Loading...")
    loadingText:Hide()
    frame.loadingText = loadingText

    -- Stats container
    local statsContainer = CreateFrame("Frame", nil, frame)
    statsContainer:SetPoint("TOPLEFT", header, "BOTTOMLEFT", 0, -15)
    statsContainer:SetPoint("TOPRIGHT", frame, "TOPRIGHT", -10, 0)
    frame.statsContainer = statsContainer

    -- Create stat cards
    frame.statCards = {}
    self:CreateStatCards(frame, BuildOverviewCardTypes())

    -- Recent Additions section
    local recentHeader = frame:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    recentHeader:SetPoint("TOPLEFT", statsContainer, "BOTTOMLEFT", 0, -20)
    recentHeader:SetText("Recent Additions")
    frame.recentHeader = recentHeader

    -- Recent additions container
    local recentContainer = CreateFrame("Frame", nil, frame)
    recentContainer:SetPoint("TOPLEFT", recentHeader, "BOTTOMLEFT", 0, -10)
    recentContainer:SetPoint("RIGHT", frame, "RIGHT", -10, 0)
    recentContainer:SetHeight(RECENT_ICON_SIZE + 30)
    
    recentContainer.bg = recentContainer:CreateTexture(nil, "BACKGROUND")
    recentContainer.bg:SetAllPoints()
    recentContainer.bg:SetTexture(0, 0, 0, 0.3)

    recentContainer.emptyText = recentContainer:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    recentContainer.emptyText:SetPoint("CENTER", recentContainer, "CENTER", 0, 0)
    recentContainer.emptyText:SetTextColor(0.7, 0.7, 0.7)
    recentContainer.emptyText:SetText("No recent additions yet.")
    recentContainer.emptyText:Hide()
    
    frame.recentContainer = recentContainer
    frame.recentIcons = {}
    self:CreateRecentIcons(frame)

    -- Refresh recent icons as item info streams in.
    local itemInfoListener = CreateFrame("Frame", nil, frame)
    itemInfoListener:RegisterEvent("GET_ITEM_INFO_RECEIVED")
    itemInfoListener:SetScript("OnEvent", function()
        if frame:IsShown() then
            self:UpdateRecentIcons()
        end
    end)
    frame.itemInfoListener = itemInfoListener

    self.frame = frame
    return frame
end

-- ============================================================================
-- STAT CARDS
-- ============================================================================

function MyCollection:CreateStatCards(parent, typesList)
    local container = parent.statsContainer
    local cols = 3
    local padding = 10
    local cardWidth = STAT_CARD_WIDTH
    local cardHeight = STAT_CARD_HEIGHT

    typesList = typesList or COLLECTION_TYPES
    parent.cardTypes = typesList
    local total = #typesList

    local rows = math.max(1, math.ceil(total / cols))
    container:SetHeight(rows * (cardHeight + padding) + 10)

    for i, typeDef in ipairs(typesList) do
        local row = math.floor((i - 1) / cols)
        local col = (i - 1) % cols

        -- Center the last row if it has fewer than 'cols' items
        local rowFirstIndex = row * cols + 1
        local remaining = total - rowFirstIndex + 1
        local itemsInRow = math.min(cols, remaining)
        local offsetX = 0
        if itemsInRow < cols then
            offsetX = ((cols - itemsInRow) * (cardWidth + padding)) / 2
        end

        local card = CreateFrame("Button", nil, container)
        card:SetSize(cardWidth, cardHeight)
        card:SetPoint("TOPLEFT", container, "TOPLEFT", offsetX + col * (cardWidth + padding), -row * (cardHeight + padding))
        card.typeDef = typeDef

        -- Background
        card.bg = card:CreateTexture(nil, "BACKGROUND")
        card.bg:SetAllPoints()
        card.bg:SetTexture(0.1, 0.1, 0.1, 0.8)

        -- Border highlight
        card.border = card:CreateTexture(nil, "BORDER")
        card.border:SetPoint("TOPLEFT", -1, 1)
        card.border:SetPoint("BOTTOMRIGHT", 1, -1)
        card.border:SetTexture(typeDef.color[1], typeDef.color[2], typeDef.color[3], 0.3)

        -- Icon
        card.icon = card:CreateTexture(nil, "ARTWORK")
        card.icon:SetSize(32, 32)
        card.icon:SetPoint("LEFT", card, "LEFT", 10, 0)
        card.icon:SetTexture(typeDef.icon)

        -- Name
        card.name = card:CreateFontString(nil, "OVERLAY", "GameFontNormal")
        card.name:SetPoint("TOPLEFT", card.icon, "TOPRIGHT", 10, 0)
        card.name:SetText(typeDef.name)
        card.name:SetTextColor(typeDef.color[1], typeDef.color[2], typeDef.color[3])

        -- Count text
        card.count = card:CreateFontString(nil, "OVERLAY", "GameFontHighlightLarge")
        card.count:SetPoint("TOPLEFT", card.name, "BOTTOMLEFT", 0, -5)

        if typeDef.noStats then
            -- Quick-access shortcut (Forms/Beastmaster): no collected/total
            -- concept in this addon's data model, so just invite the click.
            card.count:SetText("Click to open")
            card.count:SetTextColor(0.7, 0.7, 0.7)
        else
            card.count:SetText("0 / 0")

            -- Mini progress bar
            card.bar = CreateFrame("StatusBar", nil, card)
            card.bar:SetSize(cardWidth - 54, 6)
            card.bar:SetPoint("BOTTOMLEFT", card, "BOTTOMLEFT", 44, 10)
            card.bar:SetStatusBarTexture("Interface\\TargetingFrame\\UI-StatusBar")
            card.bar:SetStatusBarColor(typeDef.color[1], typeDef.color[2], typeDef.color[3])
            card.bar:SetMinMaxValues(0, 1)
            card.bar:SetValue(0)

            card.bar.bg = card.bar:CreateTexture(nil, "BACKGROUND")
            card.bar.bg:SetAllPoints()
            card.bar.bg:SetTexture(0, 0, 0, 0.5)
        end

        -- Click to open that collection tab
        card:SetScript("OnClick", function()
            if typeDef.key == "transmog" then
                OpenWardrobeInMainUI()
            elseif DC.SelectTab then
                DC:SelectTab(typeDef.key)
            end
        end)

        card:SetScript("OnEnter", function(self)
            self.bg:SetTexture(0.2, 0.2, 0.2, 0.9)
            GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
            GameTooltip:AddLine(typeDef.name)
            if not typeDef.noStats then
                local stats = GetCollectionStats(typeDef.key)
                GameTooltip:AddLine(string.format("Collected: %d / %d", stats.collected, stats.total), 1, 1, 1)
                if stats.total > 0 then
                    local pct = math.floor((stats.collected / stats.total) * 100)
                    GameTooltip:AddLine(string.format("Progress: %d%%", pct), 0.7, 0.7, 0.7)
                end
            end
            GameTooltip:AddLine(" ")
            GameTooltip:AddLine("Click to view", 0.7, 0.7, 0.7)
            GameTooltip:Show()
        end)

        card:SetScript("OnLeave", function(self)
            self.bg:SetTexture(0.1, 0.1, 0.1, 0.8)
            GameTooltip:Hide()
        end)

        parent.statCards[typeDef.key] = card
    end
end

-- ============================================================================
-- RECENT ADDITIONS ICONS
-- ============================================================================

function MyCollection:CreateRecentIcons(parent)
    local container = parent.recentContainer
    local padding = 8

    for i = 1, MAX_RECENT_ITEMS do
        local btn = CreateFrame("Button", nil, container)
        btn:SetSize(RECENT_ICON_SIZE, RECENT_ICON_SIZE)
        btn:SetPoint("LEFT", container, "LEFT", (i - 1) * (RECENT_ICON_SIZE + padding) + 10, 0)
        btn.index = i

        -- Background
        btn.bg = btn:CreateTexture(nil, "BACKGROUND")
        btn.bg:SetAllPoints()
        btn.bg:SetTexture(0, 0, 0, 0.5)

        -- Icon
        btn.icon = btn:CreateTexture(nil, "ARTWORK")
        btn.icon:SetPoint("TOPLEFT", 2, -2)
        btn.icon:SetPoint("BOTTOMRIGHT", -2, 2)
        btn.icon:SetTexture("Interface\\Icons\\INV_Misc_QuestionMark")

        -- Type indicator (small colored dot)
        btn.typeIndicator = btn:CreateTexture(nil, "OVERLAY")
        btn.typeIndicator:SetSize(8, 8)
        btn.typeIndicator:SetPoint("BOTTOMRIGHT", btn, "BOTTOMRIGHT", -2, 2)
        btn.typeIndicator:SetTexture("Interface\\BUTTONS\\WHITE8x8")
        btn.typeIndicator:SetVertexColor(1, 1, 1)

        -- Border for rarity
        btn.rarityBorder = btn:CreateTexture(nil, "BORDER")
        btn.rarityBorder:SetPoint("TOPLEFT", -1, 1)
        btn.rarityBorder:SetPoint("BOTTOMRIGHT", 1, -1)
        btn.rarityBorder:SetTexture(1, 1, 1, 0.3)

        -- "NEW" badge
        btn.newBadge = btn:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
        btn.newBadge:SetPoint("TOP", btn, "TOP", 0, -2)
        btn.newBadge:SetText("NEW")
        btn.newBadge:SetTextColor(0.1, 1, 0.1)
        btn.newBadge:Hide()

        btn:SetScript("OnEnter", function(self)
            if not self.itemData then return end
            GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
            
            local data = self.itemData
            local def, collType = ResolveRecentDefinition(data)
            local itemId, spellId = ResolveRecentTooltipIds(data, def)
            local displayName = data.name or (def and def.name) or "Unknown"

            GameTooltip:AddLine(displayName, 1, 1, 1)
            
            -- Show type
            local typeLabel, typeColor = GetRecentTypeDisplayInfo(data.type)
            GameTooltip:AddLine(typeLabel, typeColor[1], typeColor[2], typeColor[3])

            -- If item, show item tooltip
            if itemId then
                GameTooltip:AddLine(" ")
                GameTooltip:SetHyperlink("item:" .. itemId)
            elseif spellId then
                GameTooltip:AddLine(" ")
                local spellName = GetSpellInfo(spellId)
                if spellName then
                    GameTooltip:AddLine("Spell: " .. spellName, 0.7, 0.7, 0.7)
                end
            elseif collType == "titles" and def and def.name then
                GameTooltip:AddLine("Title: " .. def.name, 0.7, 0.7, 0.7)
            end

            -- Timestamp
            if data.timestamp then
                local ago = time() - data.timestamp
                local agoText = "just now"
                if ago > 86400 then
                    agoText = math.floor(ago / 86400) .. " days ago"
                elseif ago > 3600 then
                    agoText = math.floor(ago / 3600) .. " hours ago"
                elseif ago > 60 then
                    agoText = math.floor(ago / 60) .. " minutes ago"
                end
                GameTooltip:AddLine("Added: " .. agoText, 0.5, 0.5, 0.5)
            end

            GameTooltip:Show()
        end)

        btn:SetScript("OnLeave", function()
            GameTooltip:Hide()
        end)

        btn:SetScript("OnClick", function(self)
            if not self.itemData then return end
            local data = self.itemData

            -- Shift-click links the entry into chat, like an item link.
            if IsModifiedClick("CHATLINK") and type(DC.LinkCollectionEntryToChat) == "function" then
                local def, collType, key = ResolveRecentDefinitionKey(data)
                if (collType == "mounts" or collType == "pets") and key
                    and DC:LinkCollectionEntryToChat(collType, key, def) then
                    return
                end
            end

            OpenRecentItem(data)
        end)

        btn:Hide()
        table.insert(parent.recentIcons, btn)
    end
end

-- ============================================================================
-- PROGRESS BARS
-- ============================================================================

function MyCollection:CreateProgressBars(parent)
    local container = parent.progressContainer
    local barHeight = 20
    local padding = 5

    for i, typeDef in ipairs(COLLECTION_TYPES) do
        local barFrame = CreateFrame("Frame", nil, container)
        barFrame:SetSize(container:GetWidth() or 400, barHeight)
        barFrame:SetPoint("TOPLEFT", container, "TOPLEFT", 0, -(i - 1) * (barHeight + padding))
        barFrame.typeDef = typeDef

        -- Label
        barFrame.label = barFrame:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
        barFrame.label:SetPoint("LEFT", barFrame, "LEFT", 0, 0)
        barFrame.label:SetWidth(80)
        barFrame.label:SetJustifyH("LEFT")
        barFrame.label:SetText(typeDef.name)
        barFrame.label:SetTextColor(typeDef.color[1], typeDef.color[2], typeDef.color[3])

        -- Progress bar
        barFrame.bar = CreateFrame("StatusBar", nil, barFrame)
        barFrame.bar:SetPoint("LEFT", barFrame.label, "RIGHT", 10, 0)
        barFrame.bar:SetSize(200, barHeight - 4)
        barFrame.bar:SetStatusBarTexture("Interface\\TargetingFrame\\UI-StatusBar")
        barFrame.bar:SetStatusBarColor(typeDef.color[1], typeDef.color[2], typeDef.color[3])
        barFrame.bar:SetMinMaxValues(0, 1)
        barFrame.bar:SetValue(0)

        barFrame.bar.bg = barFrame.bar:CreateTexture(nil, "BACKGROUND")
        barFrame.bar.bg:SetAllPoints()
        barFrame.bar.bg:SetTexture(0.1, 0.1, 0.1, 0.8)

        -- Percentage text
        barFrame.pct = barFrame:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
        barFrame.pct:SetPoint("LEFT", barFrame.bar, "RIGHT", 10, 0)
        barFrame.pct:SetText("0%")

        -- Count text
        barFrame.countText = barFrame:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
        barFrame.countText:SetPoint("LEFT", barFrame.pct, "RIGHT", 10, 0)
        barFrame.countText:SetText("(0/0)")
        barFrame.countText:SetTextColor(0.7, 0.7, 0.7)

        parent.progressBars[typeDef.key] = barFrame
    end
end

-- ============================================================================
-- UPDATE FUNCTIONS
-- ============================================================================

function MyCollection:Update()
    if not self.frame or not self.frame:IsShown() then return end

    -- If stats haven't arrived yet, show a small loading hint.
    local hasAnyTotals = false
    if DC and DC.collectionStats then
        for _, typeDef in ipairs(COLLECTION_TYPES) do
            local s = DC.collectionStats[typeDef.key]
            if s and type(s) == "table" and (s.total or 0) > 0 then
                hasAnyTotals = true
                break
            end
        end
    end

    if self.frame.loadingText then
        local shouldShow = not hasAnyTotals
        if type(self.frame.loadingText.SetShown) == "function" then
            if shouldShow then
                self.frame.loadingText:Show()
            else
                self.frame.loadingText:Hide()
            end
        else
            if shouldShow then
                self.frame.loadingText:Show()
            else
                self.frame.loadingText:Hide()
            end
        end
    end

    self:UpdateStatCards()
    self:UpdateRecentIcons()
    self:UpdateProgressBars()
end

function MyCollection:UpdateStatCards()
    if not self.frame or not self.frame.statCards then return end

    for key, card in pairs(self.frame.statCards) do
        if not (card.typeDef and card.typeDef.noStats) then
            local stats = GetCollectionStats(key)
            card.count:SetText(string.format("%d / %d", stats.collected, stats.total))

            local pct = 0
            if stats.total > 0 then
                pct = stats.collected / stats.total
            end
            card.bar:SetValue(pct)
        end
    end
end

function MyCollection:UpdateRecentIcons()
    if not self.frame or not self.frame.recentIcons then return end

    local recent = GetRecentAdditions()

    for i, btn in ipairs(self.frame.recentIcons) do
        local data = recent[i]

        if data then
            btn:Show()
            btn.itemData = data

            local def, collType = ResolveRecentDefinition(data)
            local itemId, spellId = ResolveRecentTooltipIds(data, def)

            if def then
                if not data.name and type(def.name) == "string" and def.name ~= "" then
                    data.name = def.name
                end
                if not data.itemId and itemId then
                    data.itemId = itemId
                end
                if not data.spellId and spellId then
                    data.spellId = spellId
                end
            end

            -- Set icon
            local icon = ResolveRecentIcon(data, def, collType)
            if (not data.icon or data.icon == "" or data.icon == QUESTION_MARK_ICON) and icon and icon ~= QUESTION_MARK_ICON then
                data.icon = icon
            end
            btn.icon:SetTexture(icon or QUESTION_MARK_ICON)

            -- Set type indicator color
            local typeColor = {0.5, 0.5, 0.5}
            for _, typeDef in ipairs(COLLECTION_TYPES) do
                if typeDef.key == data.type then
                    typeColor = typeDef.color
                    break
                end
            end
            btn.typeIndicator:SetVertexColor(typeColor[1], typeColor[2], typeColor[3])

            -- Show NEW badge for items added in last 24 hours
            if data.timestamp and (time() - data.timestamp) < 86400 then
                btn.newBadge:Show()
            else
                btn.newBadge:Hide()
            end

            -- Rarity border
            if data.rarity and ITEM_QUALITY_COLORS and ITEM_QUALITY_COLORS[data.rarity] then
                local c = ITEM_QUALITY_COLORS[data.rarity]
                btn.rarityBorder:SetVertexColor(c.r, c.g, c.b, 0.6)
            else
                btn.rarityBorder:SetVertexColor(1, 1, 1, 0.2)
            end
        else
            btn:Hide()
            btn.itemData = nil
        end
    end

    if self.frame.recentContainer and self.frame.recentContainer.emptyText then
        if recent and #recent > 0 then
            self.frame.recentContainer.emptyText:Hide()
        else
            self.frame.recentContainer.emptyText:Show()
        end
    end
end

function MyCollection:UpdateProgressBars()
    if not self.frame or not self.frame.progressBars then return end

    for key, barFrame in pairs(self.frame.progressBars) do
        local stats = GetCollectionStats(key)

        local pct = 0
        if stats.total > 0 then
            pct = stats.collected / stats.total
        end

        barFrame.bar:SetValue(pct)
        barFrame.pct:SetText(string.format("%d%%", math.floor(pct * 100)))
        barFrame.countText:SetText(string.format("(%d/%d)", stats.collected, stats.total))
    end
end

-- ============================================================================
-- SHOW / HIDE
-- ============================================================================

function MyCollection:Show()
    if not self.frame then
        return
    end

    -- The main collection frame already owns the unified startup sync path.
    -- When the overview tab is shown as part of that open flow, requesting
    -- initial data again just duplicates the cache-fresh lightweight sync.
    local requestedStats = false
    if DC and DC.RequestStats then
        DC:RequestStats()
        requestedStats = true
    end

    if not requestedStats and DC and DC.RequestRecentAdditions then
        DC:RequestRecentAdditions()
    end

    self.frame:Show()
    self:Update()
end

function MyCollection:Hide()
    if self.frame then
        self.frame:Hide()
    end
end

function DC:RequestRecentAdditions()
    -- The collection stats payload already includes recent additions by default
    -- on the current server contract, so reuse the normal stats request path.
    if type(self.RequestStats) == "function" then
        return self:RequestStats()
    end

    if self.SendMessage then
        return self:SendMessage(self.Opcodes.CMSG_GET_STATS, { includeRecent = true })
    end

    return false
end

-- ============================================================================
-- HANDLER FOR STATS RESPONSE
-- ============================================================================

-- This should be called when SMSG_STATS is received
function DC:HandleStatsResponse(data)
    if not data then return end

    -- Store stats
    self.collectionStats = self.collectionStats or {}
    
    if data.mounts then
        self.collectionStats.mounts = { collected = data.mounts.collected or 0, total = data.mounts.total or 0 }
    end
    if data.pets then
        local collected = data.pets.collected or 0
        local total = data.pets.total or 0

        -- Prefer local companion ownership if the server stats aren't synced yet.
        if self.PetModule and type(self.PetModule.GetStats) == "function" then
            if type(self.PetModule.RefreshKnownPetsCache) == "function" then
                pcall(self.PetModule.RefreshKnownPetsCache, self.PetModule)
            end
            local ok, stats = pcall(self.PetModule.GetStats, self.PetModule)
            if ok and type(stats) == "table" then
                if type(stats.owned) == "number" and stats.owned > collected then
                    collected = stats.owned
                end
                if type(stats.total) == "number" and stats.total > 0 and stats.total > (total or 0) then
                    total = stats.total
                end
            end
        end

        self.collectionStats.pets = { collected = collected, total = total }
    end
    if data.transmog then
        self.collectionStats.transmog = { collected = data.transmog.collected or 0, total = data.transmog.total or 0 }
    end
    if data.titles then
        self.collectionStats.titles = { collected = data.titles.collected or 0, total = data.titles.total or 0 }
    end
    if data.heirlooms then
        local collected = data.heirlooms.collected or 0
        local total = data.heirlooms.total or 0

        if self.HeirloomModule and type(self.HeirloomModule.GetStats) == "function" then
            local ok, stats = pcall(self.HeirloomModule.GetStats, self.HeirloomModule)
            if ok and type(stats) == "table" then
                -- Prefer local deduped heirloom stats when definitions are available.
                if type(stats.total) == "number" and stats.total > 0 then
                    total = stats.total
                    if type(stats.owned) == "number" then
                        collected = stats.owned
                    end
                end
            end
        end

        self.collectionStats.heirlooms = { collected = collected, total = total }
    end
    if data.toys then
        self.collectionStats.toys = { collected = data.toys.collected or 0, total = data.toys.total or 0 }
    end

    -- Store recent additions
    if data.recent then
        self.recentAdditions = data.recent
    end

    -- Update UI
    if self.MyCollection then
        self.MyCollection:Update()
    end
end
