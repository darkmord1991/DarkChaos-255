--[[
    DC-Welcome FAQ.lua
    Expandable FAQ system with search and categories
    
    Features:
    - Collapsible FAQ entries
    - Search/filter functionality
    - Category organization
    - Server-synced FAQ updates
    
    Author: DarkChaos-255
    Date: January 2025
]]

local addonName = "DC-Welcome"
DCWelcome = DCWelcome or {}
local L = DCWelcome.L

-- =============================================================================
-- FAQ Data Extension
-- =============================================================================

-- Categories for organizing FAQ entries
DCWelcome.FAQCategories = {
    { id = "general", name = "General", icon = "Interface\\Icons\\INV_Misc_QuestionMark" },
    { id = "mythicplus", name = "Mythic+", icon = "Interface\\Icons\\Achievement_challengemode_gold" },
    { id = "prestige", name = "Prestige", icon = "Interface\\Icons\\Achievement_level_80" },
    { id = "systems", name = "Server Systems", icon = "Interface\\Icons\\Trade_Engineering" },
    { id = "community", name = "Community", icon = (DCWelcome.ADDON_PATH or "Interface\\AddOns\\DC-Welcome\\") .. "Textures\\Icons\\ServerPortal_64.tga" },
}

DCWelcome.ObsoleteFAQQuestions = {
    ["how do i get tier 11 gear?"] = true,
    ["how do i get tier 12 gear?"] = true,
}

-- Extended FAQ entries with categories
DCWelcome.ExtendedFAQ = {
    -- General
    {
        id = 1,
        category = "general",
        question = "What makes DarkChaos-255 different from other servers?",
        answer = "DarkChaos-255 uses bracketed progression toward a long-term level 255 plan, while combining Mythic+, challenge modes, custom dungeon tiers, and a full client addon suite for long-term play.",
    },
    {
        id = 2,
        category = "general",
        question = "Is this server pay-to-win?",
        answer = "No. All gear and power progression can be achieved through gameplay. Our shop offers cosmetics and convenience items only. Donate to support the server, not to gain advantage.",
    },
    {
        id = 3,
        category = "general",
        question = "What is the current max level?",
        answer = "The current live max level is 80. DarkChaos progresses in brackets, with future caps planned for 100, 130, 160, 200, and eventually 255.",
    },
    {
        id = 4,
        category = "general",
        question = "How do I navigate the world?",
        answer = "Use the server teleporter network and the DC-Mapupgrades addon for hotspots, world-content markers, and navigation help. You can also use .hotspot status for the current bonus zones.",
    },
    {
        id = 5,
        category = "general",
        question = "Where do I find all DarkChaos addons?",
        answer = "Open the Addons tab in DC-Welcome or type /dcaddons. From there you can launch DC-MythicPlus, DC-QOS, DC-Collection, DC-InfoBar, DC-Mapupgrades, DC-Journal, DC-Housing, and the rest of the client suite.",
    },
    
    -- Mythic+
    {
        id = 10,
        category = "mythicplus",
        question = "How do I get my first keystone?",
        answer = "Talk to the Mythic+ Keystone Vendor at level 80 and take a keystone from its gossip menu. The vendor reissues at the level you have earned, so it also replaces a key you lost to full bags. Keys upgrade when you beat the timer and deplete when you do not.",
    },
    {
        id = 11,
        category = "mythicplus",
        question = "What are affixes?",
        answer = "Affixes are modifiers that add difficulty to M+ runs. They rotate weekly. Examples: Fortified (stronger trash), Tyrannical (stronger bosses), Bolstering (enemies buff nearby mobs on death).",
    },
    {
        id = 12,
        category = "mythicplus",
        question = "How does the timer work?",
        answer = "Each dungeon has a par time. Beat it to upgrade your key (+1 level, or +2/+3 for very fast runs). Fail and your key depletes (lowered by 1 level).",
    },
    {
        id = 13,
        category = "mythicplus",
        question = "How do I find groups for Mythic+?",
        answer = "Use the DC-MythicPlus group finder with /dcgf, or open the Mythic+ suite from the Addons tab. The addon handles group browsing, activity tools, and related M+ UI features.",
    },
    
    -- Prestige
    {
        id = 20,
        category = "prestige",
        question = "What is the Prestige system?",
        answer = "Prestige is planned for the future 255 bracket. Once that bracket is live and characters can reach it, prestige will reset a capped character back to level 1 for long-term progression rewards.",
    },
    {
        id = 21,
        category = "prestige",
        question = "What bonuses does Prestige give?",
        answer = "The planned prestige setup grants +1% to all stats per prestige level and can unlock prestige-related titles or rewards. The separate alt bonus system is also tied to later max-level progression once higher brackets are available.",
    },
    {
        id = 22,
        category = "prestige",
        question = "Do I lose my gear when I prestige?",
        answer = "The planned prestige flow is built to preserve your progress where possible, with the exact retention rules controlled by the live server setup when the 255 bracket opens.",
    },
    {
        id = 23,
        category = "prestige",
        question = "Is there a max Prestige level?",
        answer = "The planned prestige cap is 10 by default. Once the 255 bracket is live, .prestige info can be used to inspect the active prestige settings and your current status.",
    },
    {
        id = 24,
        category = "prestige",
        question = "What is the Prestige alt bonus?",
        answer = "The planned alt bonus grants +5% XP per max-level character, up to +25%. It becomes relevant once later progression brackets and the eventual 255 cap are live.",
    },
    
    -- Server Systems
    {
        id = 30,
        category = "systems",
        question = "How do Hotspots work?",
        answer = "Hotspots rotate on a timer and provide bonus XP plus world-map support through DC-Mapupgrades. Use .hotspot status for the active zones and /dcmap (or the legacy /dchotspot) for the client map tools.",
    },
    {
        id = 31,
        category = "systems",
        question = "How do Item Upgrades work?",
        answer = "Open DC-ItemUpgrade from the Addons tab or use /dcu. Upgrade tokens come from progression content, and the addon also supports heirloom upgrades through its secondary interface.",
    },
    {
        id = 32,
        category = "systems",
        question = "What custom dungeons are available?",
        answer = "DarkChaos progression includes later custom dungeon brackets at level 100 (The Nexus, The Oculus), 130 (Gundrak, Ahn'kahet), and 160 (Auchenai Crypts, Mana-Tombs, Sethekk Halls, Shadow Labyrinth). Those brackets open as progression advances beyond the current level-80 cap.",
    },
    {
        id = 33,
        category = "systems",
        question = "What is the Hinterland Battleground?",
        answer = "Hinterland BG is DarkChaos's open-world PvP battleground with its own match HUD and seasonal support. Type /hlbg to open its section of the Group Finder, where you join the queue or watch the running match.",
    },
    {
        id = 34,
        category = "systems",
        question = "How does AOE Looting work?",
        answer = "Loot one corpse to collect nearby corpses in range. Configure it with /aoeloot or through DC-AOESettings for quality filters, auto-skinning, and related behavior.",
    },
    {
        id = 35,
        category = "systems",
        question = "What does DC-QOS do?",
        answer = "DC-QOS packages tooltip upgrades, automation helpers, cooldown text, bag and vendor improvements, mail helpers, nameplates, and other quality-of-life features under one addon.",
    },
    {
        id = 36,
        category = "systems",
        question = "How do I browse mounts, pets, toys, and appearances?",
        answer = "Open DC-Collection with /dcc or from the Addons tab. It brings together collections, titles, heirlooms, toys, and wardrobe-style appearance browsing in one interface.",
    },
    {
        id = 37,
        category = "systems",
        question = "Are there quests that explain the custom systems?",
        answer = "Yes. Hervikus the Chaotic in Azshara Crater starts the introduction line at level 1 (teleporters, flight paths, your first item upgrade, and your first heirloom upgrade). At level 80 Chronicler Vaelin in the Jade Forest player base continues it with keystones, a Mythic+ run, guild housing, and the Hinterland Battleground.",
    },
    {
        id = 38,
        category = "systems",
        question = "How does guild housing work?",
        answer = "Speak to the Guild House Manager to reach your guild's instanced house. Use /dch for the decoration catalog and /dch edit to place, move, or remove decorations. Each house has a decoration budget that grows with house level, and guild permissions decide who may edit it.",
    },
    {
        id = 39,
        category = "systems",
        question = "Is there an Adventure Guide / Encounter Journal?",
        answer = "Yes. DC-Journal backports the Encounter Journal to 3.3.5 with DarkChaos instances, boss abilities, and loot tables. Open it with /adventure or /ej, or from the Addons tab. /dcbosses opens the companion boss tracker.",
    },

    -- Community
    {
        id = 40,
        category = "community",
        question = "How do I join the Discord?",
        answer = "Use /discord in-game or copy the Discord link from the Community tab in DC-Welcome.",
    },
    {
        id = 41,
        category = "community",
        question = "Where is the source code?",
        answer = "The current repository, changelog history, and project files live at https://github.com/darkmord1991/DarkChaos-255",
    },
    {
        id = 42,
        category = "community",
        question = "How do I report a bug?",
        answer = "Use the GitHub issue tracker or the Discord bug-report channels. Include what happened, where it happened, and how to reproduce it.",
    },
    {
        id = 43,
        category = "community",
        question = "Where can I find current guides and setup notes?",
        answer = "Check the README and the Information folder in the GitHub repository. DC-Welcome's Community tab also keeps the latest project links together in one place.",
    },
}

-- =============================================================================
-- FAQ Search & Filter Functions
-- =============================================================================

function DCWelcome:SearchFAQ(query)
    if not query or query == "" then
        return self.ExtendedFAQ
    end
    
    query = string.lower(query)
    local results = {}
    
    for _, entry in ipairs(self.ExtendedFAQ) do
        local qLower = string.lower(entry.question)
        local aLower = string.lower(entry.answer)
        
        if string.find(qLower, query, 1, true) or string.find(aLower, query, 1, true) then
            table.insert(results, entry)
        end
    end
    
    return results
end

function DCWelcome:GetFAQByCategory(categoryId)
    if not categoryId or categoryId == "all" then
        return self.ExtendedFAQ
    end
    
    local results = {}
    for _, entry in ipairs(self.ExtendedFAQ) do
        if entry.category == categoryId then
            table.insert(results, entry)
        end
    end
    
    return results
end

function DCWelcome:GetFAQEntry(id)
    for _, entry in ipairs(self.ExtendedFAQ) do
        if entry.id == id then
            return entry
        end
    end
    return nil
end

-- =============================================================================
-- FAQ Panel Creation (Standalone Window)
-- =============================================================================

local faqFrame = nil

function DCWelcome:CreateFAQPanel()
    if faqFrame then return faqFrame end
    
    local PANEL_WIDTH = 500
    local PANEL_HEIGHT = 450
    
    faqFrame = CreateFrame("Frame", "DCWelcomeFAQPanel", UIParent)
    faqFrame:SetSize(PANEL_WIDTH, PANEL_HEIGHT)
    faqFrame:SetPoint("CENTER")
    faqFrame:SetFrameStrata("DIALOG")
    faqFrame:EnableMouse(true)
    faqFrame:SetMovable(true)
    faqFrame:SetClampedToScreen(true)
    faqFrame:RegisterForDrag("LeftButton")
    faqFrame:SetScript("OnDragStart", function(self) self:StartMoving() end)
    faqFrame:SetScript("OnDragStop", function(self) self:StopMovingOrSizing() end)
    faqFrame:Hide()

    local BG_FELLEATHER = "Interface\\DC\\Shared\\FelLeather_512.tga"
    local BG_TINT_ALPHA = 0.60
    
    -- Background
    local bg = faqFrame:CreateTexture(nil, "BACKGROUND", nil, -8)
    bg:SetAllPoints()
    bg:SetTexture(BG_FELLEATHER)

    local bgTint = faqFrame:CreateTexture(nil, "BACKGROUND", nil, -7)
    bgTint:SetAllPoints(bg)
    bgTint:SetTexture(0, 0, 0, BG_TINT_ALPHA)
    
    -- Border
    local border = CreateFrame("Frame", nil, faqFrame)
    border:SetAllPoints()
    border:SetBackdrop({
        edgeFile = "Interface\\DialogFrame\\UI-DialogBox-Border",
        edgeSize = 32,
        insets = { left = 11, right = 12, top = 12, bottom = 11 }
    })
    
    -- Title
    local title = faqFrame:CreateFontString(nil, "OVERLAY", "GameFontNormalLarge")
    title:SetPoint("TOP", 0, -15)
    title:SetText("|cff00ccffFrequently Asked Questions|r")
    
    -- Close button
    local closeBtn = CreateFrame("Button", nil, faqFrame, "UIPanelCloseButton")
    closeBtn:SetPoint("TOPRIGHT", -5, -5)
    
    -- Search box
    local searchBox = CreateFrame("EditBox", "DCWelcomeFAQSearch", faqFrame, "InputBoxTemplate")
    searchBox:SetSize(200, 20)
    searchBox:SetPoint("TOPLEFT", 20, -45)
    searchBox:SetAutoFocus(false)
    searchBox:SetMaxLetters(50)
    
    local searchLabel = faqFrame:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    searchLabel:SetPoint("BOTTOMLEFT", searchBox, "TOPLEFT", 0, 2)
    searchLabel:SetText("Search:")
    
    -- Category dropdown (3.3.5 compatible)
    local catDropdown = CreateFrame("Frame", "DCWelcomeFAQCategoryDropdown", faqFrame, "UIDropDownMenuTemplate")
    catDropdown:SetPoint("LEFT", searchBox, "RIGHT", 10, -2)
    UIDropDownMenu_SetWidth(catDropdown, 120)
    
    local selectedCategory = "all"
    -- Forward declare - will be assigned after PopulateFAQEntries is defined
    local OnCategorySelect
    
    local function InitCategoryDropdown(self, level)
        level = level or 1
        local info = UIDropDownMenu_CreateInfo()
        
        -- "All" option
        info.text = "All Categories"
        info.value = "all"
        info.func = function(self, arg1) OnCategorySelect(self, arg1) end
        info.arg1 = "all"
        info.checked = (selectedCategory == "all")
        UIDropDownMenu_AddButton(info, level)
        
        -- Category options
        for _, cat in ipairs(DCWelcome.FAQCategories) do
            info = UIDropDownMenu_CreateInfo()
            info.text = cat.name
            info.value = cat.id
            info.func = function(self, arg1) OnCategorySelect(self, arg1) end
            info.arg1 = cat.id
            info.checked = (selectedCategory == cat.id)
            info.icon = cat.icon
            UIDropDownMenu_AddButton(info, level)
        end
    end
    
    UIDropDownMenu_Initialize(catDropdown, InitCategoryDropdown)
    UIDropDownMenu_SetText(catDropdown, "All Categories")
    
    faqFrame.categoryDropdown = catDropdown
    faqFrame.selectedCategory = function() return selectedCategory end
    
    -- Scroll frame
    local scrollFrame = CreateFrame("ScrollFrame", "DCWelcomeFAQScroll", faqFrame, "UIPanelScrollFrameTemplate")
    scrollFrame:SetSize(PANEL_WIDTH - 50, PANEL_HEIGHT - 110)
    scrollFrame:SetPoint("TOPLEFT", 15, -75)
    
    local scrollChild = CreateFrame("Frame", nil, scrollFrame)
    scrollChild:SetSize(PANEL_WIDTH - 70, 1)
    scrollFrame:SetScrollChild(scrollChild)
    faqFrame.scrollChild = scrollChild
    
    -- Entry frames storage
    faqFrame.entryFrames = {}
    
    local function LayoutFAQEntries()
        local height = 0
        for _, entryFrame in ipairs(faqFrame.entryFrames) do
            if entryFrame:IsShown() then
                height = height + entryFrame:GetHeight() + 5
            end
        end
        scrollChild:SetHeight(math.max(1, height))
    end

    -- Populate FAQ (defined as local for dropdown callback reference). The
    -- entry frames are reused: a search runs this for every key pressed.
    local function PopulateFAQEntries(entries)
        local frames = faqFrame.entryFrames
        for index, entry in ipairs(entries) do
            if not frames[index] then
                frames[index] = DCWelcome:CreateCollapsibleFAQEntry(scrollChild, frames[index - 1], LayoutFAQEntries)
            end
            frames[index]:SetEntry(entry)
            frames[index]:Show()
        end
        for index = #entries + 1, #frames do
            frames[index]:Hide()
        end
        LayoutFAQEntries()
    end
    
    -- Store reference for external access
    faqFrame.PopulateFAQEntries = PopulateFAQEntries
    
    -- Update OnCategorySelect to use the local function (now it's defined)
    OnCategorySelect = function(self, categoryId)
        selectedCategory = categoryId
        local catName = "All Categories"
        for _, cat in ipairs(DCWelcome.FAQCategories) do
            if cat.id == categoryId then
                catName = cat.name
                break
            end
        end
        UIDropDownMenu_SetText(catDropdown, catName)
        
        -- Apply filter combined with search
        local query = searchBox:GetText()
        local results
        if categoryId == "all" then
            results = DCWelcome:SearchFAQ(query)
        else
            local catResults = DCWelcome:GetFAQByCategory(categoryId)
            if query and query ~= "" then
                results = {}
                local queryLower = string.lower(query)
                for _, entry in ipairs(catResults) do
                    if string.find(string.lower(entry.question), queryLower, 1, true) or 
                       string.find(string.lower(entry.answer), queryLower, 1, true) then
                        table.insert(results, entry)
                    end
                end
            else
                results = catResults
            end
        end
        PopulateFAQEntries(results)
        CloseDropDownMenus()
    end
    
    -- Initial population
    PopulateFAQEntries(DCWelcome.ExtendedFAQ)
    
    -- Search handler (respects category filter)
    searchBox:SetScript("OnTextChanged", function(self)
        local query = self:GetText()
        local results
        if selectedCategory == "all" then
            results = DCWelcome:SearchFAQ(query)
        else
            local catResults = DCWelcome:GetFAQByCategory(selectedCategory)
            if query and query ~= "" then
                results = {}
                local queryLower = string.lower(query)
                for _, entry in ipairs(catResults) do
                    if string.find(string.lower(entry.question), queryLower, 1, true) or 
                       string.find(string.lower(entry.answer), queryLower, 1, true) then
                        table.insert(results, entry)
                    end
                end
            else
                results = catResults
            end
        end
        PopulateFAQEntries(results)
    end)
    
    tinsert(UISpecialFrames, "DCWelcomeFAQPanel")
    
    return faqFrame
end

-- Each entry hangs below the one before it, so an opened answer moves the rest.
function DCWelcome:CreateCollapsibleFAQEntry(parent, previous, onResize)
    local ENTRY_WIDTH = 430
    
    local container = CreateFrame("Frame", nil, parent)
    container:SetSize(ENTRY_WIDTH, 28)
    if previous then
        container:SetPoint("TOPLEFT", previous, "BOTTOMLEFT", 0, -5)
    else
        container:SetPoint("TOPLEFT", 0, 0)
    end
    
    -- Question header (clickable)
    local header = CreateFrame("Button", nil, container)
    header:SetSize(ENTRY_WIDTH, 24)
    header:SetPoint("TOPLEFT", 0, 0)
    
    local headerBg = header:CreateTexture(nil, "BACKGROUND")
    headerBg:SetAllPoints()
    headerBg:SetTexture(0.12, 0.18, 0.12, 0.9)
    header.bg = headerBg
    
    -- Expand/collapse indicator
    local indicator = header:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    indicator:SetPoint("LEFT", 8, 0)
    indicator:SetText("|cffffd700▶|r")
    header.indicator = indicator
    
    -- Question text
    local qText = header:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    qText:SetPoint("LEFT", 25, 0)
    qText:SetWidth(ENTRY_WIDTH - 35)
    qText:SetJustifyH("LEFT")
    
    -- Answer text (initially hidden)
    local answerFrame = CreateFrame("Frame", nil, container)
    answerFrame:SetSize(ENTRY_WIDTH - 20, 20)
    answerFrame:SetPoint("TOPLEFT", 15, -28)
    answerFrame:Hide()
    
    local answerBg = answerFrame:CreateTexture(nil, "BACKGROUND")
    answerBg:SetAllPoints()
    answerBg:SetTexture(0.08, 0.08, 0.08, 0.7)
    
    local aText = answerFrame:CreateFontString(nil, "OVERLAY", "GameFontHighlight")
    aText:SetPoint("TOPLEFT", 10, -8)
    aText:SetWidth(ENTRY_WIDTH - 40)
    aText:SetJustifyH("LEFT")
    
    -- State
    local isExpanded = false
    local answerHeight = 20
    
    local function SetExpanded(expanded)
        isExpanded = expanded
        
        if isExpanded then
            answerFrame:Show()
            indicator:SetText("|cffffd700▼|r")
            headerBg:SetTexture(0.15, 0.22, 0.15, 0.95)
            container:SetHeight(28 + answerHeight + 5)
        else
            answerFrame:Hide()
            indicator:SetText("|cffffd700▶|r")
            headerBg:SetTexture(0.12, 0.18, 0.12, 0.9)
            container:SetHeight(28)
        end
    end
    
    function container:SetEntry(entry)
        qText:SetText(entry.question)
        aText:SetText(entry.answer)
        answerHeight = aText:GetStringHeight() + 20
        answerFrame:SetHeight(answerHeight)
        SetExpanded(false)
    end
    
    header:SetScript("OnClick", function()
        SetExpanded(not isExpanded)
        onResize()
    end)
    
    header:SetScript("OnEnter", function(self)
        self.bg:SetTexture(0.18, 0.25, 0.18, 0.95)
    end)
    
    header:SetScript("OnLeave", function(self)
        if isExpanded then
            self.bg:SetTexture(0.15, 0.22, 0.15, 0.95)
        else
            self.bg:SetTexture(0.12, 0.18, 0.12, 0.9)
        end
    end)
    
    return container
end

function DCWelcome:ShowFAQ()
    local panel = DCWelcome:CreateFAQPanel()
    if panel then
        panel:Show()
    end
end

-- =============================================================================
-- Enhanced /faq command
-- =============================================================================

-- Update existing slash command
local originalFaqHandler = SlashCmdList["DCFAQ"]
SlashCmdList["DCFAQ"] = function(msg)
    local args = {}
    for word in string.gmatch(msg or "", "%S+") do
        table.insert(args, string.lower(word))
    end
    
    local cmd = args[1] or ""
    
    if cmd == "search" then
        local query = table.concat(args, " ", 2)
        local results = DCWelcome:SearchFAQ(query)
        if #results > 0 then
            DCWelcome.Print("Found " .. #results .. " FAQ entries:")
            for i, entry in ipairs(results) do
                if i <= 5 then
                    DCWelcome.Print("  |cffffd700Q:|r " .. entry.question)
                end
            end
            if #results > 5 then
                DCWelcome.Print("  ... and " .. (#results - 5) .. " more. Use /faq panel to browse.")
            end
        else
            DCWelcome.Print("No FAQ entries found for: " .. query)
        end
    elseif cmd == "panel" or cmd == "browse" then
        DCWelcome:ShowFAQ()
    elseif cmd == "list" then
        DCWelcome.Print("FAQ Categories:")
        for _, cat in ipairs(DCWelcome.FAQCategories) do
            local count = #DCWelcome:GetFAQByCategory(cat.id)
            DCWelcome.Print("  |cff00ccff" .. cat.name .. "|r (" .. count .. " entries)")
        end
    else
        -- Default: show in welcome frame
        if originalFaqHandler then
            originalFaqHandler(msg)
        else
            DCWelcome:ShowWelcomeTab("faq")
        end
    end
end
