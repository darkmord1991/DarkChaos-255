--[[
    DC-Welcome WelcomeFrame.lua
    Main welcome popup frame with tabbed interface
    
    Tabs:
    - What's New: Season info, recent updates
    - Getting Started: New player guide
    - Features: DC system overviews
    - FAQ: Common questions
    - Community: Discord, website links
    
    Author: DarkChaos-255
    Date: January 2025
]]

local addonName = "DC-Welcome"
DCWelcome = DCWelcome or {}
local L = DCWelcome.L

local SERVER_PORTAL_ICON = (DCWelcome.ADDON_PATH or "Interface\\AddOns\\DC-Welcome\\") .. "Textures\\Icons\\ServerPortal_64.tga"

local ICON_MYTHICPLUS = (DCWelcome.ADDON_PATH or "Interface\\AddOns\\DC-Welcome\\") .. "Textures\\Icons\\MythicPlus_64.tga"
local ICON_MAPUPGRADES = (DCWelcome.ADDON_PATH or "Interface\\AddOns\\DC-Welcome\\") .. "Textures\\Icons\\Mapupgrades_64.tga"
local ICON_ITEMUPGRADE = (DCWelcome.ADDON_PATH or "Interface\\AddOns\\DC-Welcome\\") .. "Textures\\Icons\\ItemUpgrade_64.tga"
local ICON_AOESETTINGS = (DCWelcome.ADDON_PATH or "Interface\\AddOns\\DC-Welcome\\") .. "Textures\\Icons\\AOESettings_64.tga"
local ICON_HINTERLANDBG = (DCWelcome.ADDON_PATH or "Interface\\AddOns\\DC-Welcome\\") .. "Textures\\Icons\\HinterlandBG_64.tga"
local ICON_COLLECTION = (DCWelcome.ADDON_PATH or "Interface\\AddOns\\DC-Welcome\\") .. "Textures\\Icons\\Collection_64.tga"

local BG_FELLEATHER = "Interface\\DC\\Shared\\FelLeather_512.tga"
local BG_TINT_ALPHA = 0.60

-- =============================================================================
-- Frame Dimensions
-- =============================================================================

local FRAME_WIDTH = 700
local FRAME_HEIGHT = 500
local TAB_HEIGHT = 30
local CONTENT_PADDING = 15
local SCROLL_WIDTH = 630
local SCROLL_HEIGHT = 380

-- =============================================================================
-- Local Variables
-- =============================================================================

local frame = nil
local contentFrames = {}
local currentTab = "whatsnew"

-- =============================================================================
-- Utility Functions
-- =============================================================================

local function CreateTexture(parent, r, g, b, a)
    local tex = parent:CreateTexture(nil, "BACKGROUND")
    tex:SetAllPoints()
    tex:SetTexture(r, g, b, a or 1)  -- 3.3.5 uses SetTexture with RGBA
    return tex
end

local function CreateFontString(parent, fontObject, text)
    local fs = parent:CreateFontString(nil, "OVERLAY", fontObject or "GameFontNormal")
    if text then fs:SetText(text) end
    return fs
end

-- =============================================================================
-- Tab Button Creation
-- =============================================================================

local function CreateTabButton(parent, id, label, icon, xOffset)
    local btn = CreateFrame("Button", nil, parent)
    btn:SetSize(100, TAB_HEIGHT - 2)
    btn:SetPoint("TOPLEFT", xOffset, 0)
    btn.id = id
    
    -- Background
    local bg = btn:CreateTexture(nil, "BACKGROUND")
    bg:SetAllPoints()
    bg:SetTexture(0.15, 0.15, 0.15, 1) -- Solid color
    btn.bg = bg
    
    -- Active Accent (Bottom Line)
    local accent = btn:CreateTexture(nil, "ARTWORK")
    accent:SetHeight(3)
    accent:SetPoint("BOTTOMLEFT", 0, 0)
    accent:SetPoint("BOTTOMRIGHT", 0, 0)
    accent:SetTexture(1, 0.8, 0, 1) -- Gold
    accent:Hide()
    btn.accent = accent
    
    -- Icon
    if icon then
        local ico = btn:CreateTexture(nil, "ARTWORK")
        ico:SetSize(16, 16)
        ico:SetPoint("LEFT", 8, 0)
        ico:SetTexture(icon)
        btn.icon = ico
    end
    
    -- Label
    local txt = CreateFontString(btn, "GameFontNormalSmall", label)
    txt:SetWordWrap(false)
    if icon then
        txt:SetPoint("LEFT", btn.icon, "RIGHT", 5, 0)
    else
        txt:SetPoint("CENTER", 0, 0)
    end
    txt:SetTextColor(0.7, 0.7, 0.7)
    btn.text = txt
    
    -- Highlight
    btn:SetScript("OnEnter", function(self)
        if currentTab ~= self.id then
            self.bg:SetTexture(0.25, 0.25, 0.25, 1)
            self.text:SetTextColor(1, 1, 1)
        end
    end)
    
    btn:SetScript("OnLeave", function(self)
        if currentTab ~= self.id then
            self.bg:SetTexture(0.15, 0.15, 0.15, 1)
            self.text:SetTextColor(0.7, 0.7, 0.7)
        end
    end)
    
    btn:SetScript("OnClick", function(self)
        frame:SelectTab(self.id)
    end)
    
    return btn
end

-- =============================================================================
-- Content Frame Creation
-- =============================================================================

local function CreateScrollableContent(parent, id)
    local container = CreateFrame("Frame", nil, parent)
    container:SetSize(SCROLL_WIDTH + 20, SCROLL_HEIGHT)
    -- Position below title bar (50) + tabs (TAB_HEIGHT) + padding
    container:SetPoint("TOP", 0, -90)
    container:Hide()
    container.id = id
    
    -- Scroll frame with clipping
    local scrollFrame = CreateFrame("ScrollFrame", "DCWelcome_Scroll_" .. id, container, "UIPanelScrollFrameTemplate")
    scrollFrame:SetSize(SCROLL_WIDTH, SCROLL_HEIGHT - 10)
    scrollFrame:SetPoint("TOPLEFT", 0, 0)
    
    -- Scroll child
    local scrollChild = CreateFrame("Frame", nil, scrollFrame)
    scrollChild:SetSize(SCROLL_WIDTH - 20, 1)  -- Height set dynamically
    scrollFrame:SetScrollChild(scrollChild)
    container.scrollChild = scrollChild
    
    return container
end

-- =============================================================================
-- What's New Tab
-- =============================================================================

local function PopulateWhatsNew(scrollChild)
    local yOffset = -10
    
    -- Season header
    local season = DCWelcome:GetCurrentSeason()
    local header = CreateFontString(scrollChild, "GameFontNormalLarge")
    header:SetPoint("TOP", 0, yOffset)
    header:SetText(string.format(L["WHATS_NEW_HEADER"], season.id or 1))
    header:SetTextColor(1, 0.82, 0)
    yOffset = yOffset - 30
    
    -- Intro text
    local intro = CreateFontString(scrollChild, "GameFontHighlight")
    intro:SetPoint("TOPLEFT", 10, yOffset)
    intro:SetWidth(SCROLL_WIDTH - 40)
    intro:SetJustifyH("LEFT")
    intro:SetText(L["WHATS_NEW_INTRO"])
    yOffset = yOffset - intro:GetStringHeight() - 20
    
    -- Features list
    local featuresHeader = CreateFontString(scrollChild, "GameFontNormal")
    featuresHeader:SetPoint("TOPLEFT", 10, yOffset)
    featuresHeader:SetText("|cffffd700Server Features:|r")
    yOffset = yOffset - 25
    
    for _, feature in ipairs(L["WHATS_NEW_FEATURES"]) do
        local bullet = CreateFontString(scrollChild, "GameFontHighlight")
        bullet:SetPoint("TOPLEFT", 20, yOffset)
        bullet:SetWidth(SCROLL_WIDTH - 60)
        bullet:SetJustifyH("LEFT")
        bullet:SetText("• " .. feature)
        yOffset = yOffset - bullet:GetStringHeight() - 8
    end
    
    -- Server info (if available)
    local info = DCWelcome:GetServerInfo()
    if info.name or info.maxLevel then
        yOffset = yOffset - 15
        
        local infoHeader = CreateFontString(scrollChild, "GameFontNormal")
        infoHeader:SetPoint("TOPLEFT", 10, yOffset)
        infoHeader:SetText("|cffffd700Server Info:|r")
        yOffset = yOffset - 20
        
        if info.maxLevel then
            local levelText = CreateFontString(scrollChild, "GameFontHighlight")
            levelText:SetPoint("TOPLEFT", 20, yOffset)
            levelText:SetText("• Max Level: |cff00ff00" .. info.maxLevel .. "|r")
            yOffset = yOffset - 18
        end
    end
    
    -- Set scroll child height
    scrollChild:SetHeight(math.abs(yOffset) + 20)
end

-- =============================================================================
-- Getting Started Tab
-- =============================================================================

local function PopulateGettingStarted(scrollChild)
    local yOffset = -10
    local info = DCWelcome:GetServerInfo() or {}
    local currentCap = tonumber(info.maxLevel) or 80
    
    -- Header
    local header = CreateFontString(scrollChild, "GameFontNormalLarge")
    header:SetPoint("TOP", 0, yOffset)
    header:SetText(L["GETTING_STARTED_HEADER"])
    header:SetTextColor(1, 0.82, 0) -- Gold
    yOffset = yOffset - 35
    
    -- Steps
    for i, step in ipairs(L["GETTING_STARTED_STEPS"]) do
        -- Step title
        local title = CreateFontString(scrollChild, "GameFontNormal")
        title:SetPoint("TOPLEFT", 10, yOffset)
        title:SetWidth(SCROLL_WIDTH - 40)
        title:SetJustifyH("LEFT")
        title:SetText(step.title)
        yOffset = yOffset - 22
        
        -- Step text
        local text = CreateFontString(scrollChild, "GameFontHighlight")
        text:SetPoint("TOPLEFT", 25, yOffset)
        text:SetWidth(SCROLL_WIDTH - 60)
        text:SetJustifyH("LEFT")
        text:SetText(step.text)
        yOffset = yOffset - text:GetStringHeight() - 20
    end

    yOffset = yOffset - 5
    local bracketHeader = CreateFontString(scrollChild, "GameFontNormal")
    bracketHeader:SetPoint("TOPLEFT", 10, yOffset)
    bracketHeader:SetText("|cffffd700Bracket Overview:|r")
    yOffset = yOffset - 22

    local bracketIntro = CreateFontString(scrollChild, "GameFontHighlight")
    bracketIntro:SetPoint("TOPLEFT", 25, yOffset)
    bracketIntro:SetWidth(SCROLL_WIDTH - 60)
    bracketIntro:SetJustifyH("LEFT")
    bracketIntro:SetText("DarkChaos opens progression in brackets instead of releasing the full 255 path at once. The live cap is currently |cffffff00" .. currentCap .. "|r.")
    yOffset = yOffset - bracketIntro:GetStringHeight() - 12

    local brackets = {
        { level = 80, desc = "Current live bracket cap. Mythic+ and the first major endgame systems open here." },
        { level = 100, desc = "Future bracket: The Nexus and The Oculus custom dungeon tier." },
        { level = 130, desc = "Future bracket: Gundrak and Ahn'kahet progression tier." },
        { level = 160, desc = "Future bracket: Auchenai Crypts, Mana-Tombs, Sethekk Halls, and Shadow Labyrinth." },
        { level = 200, desc = "Future bracket: late endgame tier and elite progression systems." },
        { level = 255, desc = "Future bracket: final planned cap and Prestige unlock." },
    }

    for _, bracket in ipairs(brackets) do
        local statusColor = "|cff888888"
        local statusText = "Future bracket"

        if bracket.level == currentCap then
            statusColor = "|cff00ff00"
            statusText = "Current live bracket"
        elseif bracket.level < currentCap then
            statusColor = "|cff00ccff"
            statusText = "Earlier bracket"
        end

        local bracketText = CreateFontString(scrollChild, "GameFontHighlight")
        bracketText:SetPoint("TOPLEFT", 25, yOffset)
        bracketText:SetWidth(SCROLL_WIDTH - 60)
        bracketText:SetJustifyH("LEFT")
        bracketText:SetText("|cfffff000Level " .. bracket.level .. "|r - " .. statusColor .. statusText .. "|r - " .. bracket.desc)
        yOffset = yOffset - bracketText:GetStringHeight() - 8
    end
    
    -- Helpful commands section
    yOffset = yOffset - 10
    local cmdHeader = CreateFontString(scrollChild, "GameFontNormal")
    cmdHeader:SetPoint("TOPLEFT", 10, yOffset)
    cmdHeader:SetText("|cffffd700Helpful Commands:|r")
    yOffset = yOffset - 22
    
    local commands = {
        { cmd = "/welcome", desc = "Open this welcome screen" },
        { cmd = "/faq", desc = "Open FAQ section" },
        { cmd = "/dcaddons", desc = "Open the addon hub" },
        { cmd = "/progression", desc = "Open the Path of Chaos, prestige talents and your progress" },
        { cmd = "/path", desc = "Open the Path of Chaos" },
        { cmd = "/dcendgame", desc = "Open the endgame director (keys, world, PvP)" },
        { cmd = ".hotspot status", desc = "View current hotspot zones" },
        { cmd = "/discord", desc = "Get Discord invite link" },
    }
    
    for _, cmdInfo in ipairs(commands) do
        local cmdText = CreateFontString(scrollChild, "GameFontHighlight")
        cmdText:SetPoint("TOPLEFT", 25, yOffset)
        cmdText:SetText("|cfffff000" .. cmdInfo.cmd .. "|r - " .. cmdInfo.desc)
        yOffset = yOffset - 18
    end
    
    scrollChild:SetHeight(math.abs(yOffset) + 20)
end

-- =============================================================================
-- Features Tab (Expandable Cards)
-- =============================================================================

-- Track expanded state for each feature card
local expandedFeatures = {}

local function CreateExpandableFeatureCard(parent, feature, yOffset, index)
    local CARD_WIDTH = SCROLL_WIDTH - 30
    local HEADER_HEIGHT = 60
    local featureId = feature.id or ("feature_" .. index)
    
    -- Main card container - starts at header height, grows when expanded
    local card = CreateFrame("Button", "DCWelcome_Feature_" .. featureId, parent)
    card:SetSize(CARD_WIDTH, HEADER_HEIGHT)
    card:SetPoint("TOPLEFT", 10, yOffset)
    card.featureId = featureId
    card.isExpanded = expandedFeatures[featureId] or false
    
    -- Background for entire card
    local bg = CreateTexture(card, 0.15, 0.15, 0.15, 0.95)
    card.bg = bg
    
    -- Left color bar (accent) - anchored to full card height
    local colorBar = card:CreateTexture(nil, "ARTWORK")
    colorBar:SetWidth(4)
    colorBar:SetPoint("TOPLEFT", 5, -5)
    colorBar:SetPoint("BOTTOMLEFT", 5, 5)
    local r, g, b = 0.5, 0.5, 1  -- Default blue
    if feature.color then
        r, g, b = unpack(feature.color)
    end
    colorBar:SetTexture(r, g, b, 1)
    card.colorBar = colorBar
    
    -- =========================================================================
    -- HEADER SECTION (always visible)
    -- =========================================================================
    local headerFrame = CreateFrame("Frame", nil, card)
    headerFrame:SetSize(CARD_WIDTH - 20, HEADER_HEIGHT)
    headerFrame:SetPoint("TOPLEFT", 15, 0)
    
    -- Icon (left side of header)
    local icon = headerFrame:CreateTexture(nil, "ARTWORK")
    icon:SetSize(40, 40)
    icon:SetPoint("LEFT", 5, 0)
    icon:SetTexture(feature.icon)
    card.icon = icon
    
    -- Feature name (next to icon)
    local name = CreateFontString(headerFrame, "GameFontNormalLarge")
    name:SetPoint("TOPLEFT", icon, "TOPRIGHT", 10, -5)
    name:SetText(feature.name)
    card.nameText = name
    
    -- Short description (below name)
    local shortDesc = CreateFontString(headerFrame, "GameFontHighlight")
    shortDesc:SetPoint("TOPLEFT", name, "BOTTOMLEFT", 0, -2)
    shortDesc:SetWidth(CARD_WIDTH - 130)
    shortDesc:SetJustifyH("LEFT")
    shortDesc:SetText(feature.shortDesc or "")
    card.shortDesc = shortDesc
    
    -- Expand/collapse indicator (right side)
    local expandIcon = headerFrame:CreateTexture(nil, "OVERLAY")
    expandIcon:SetSize(16, 16)
    expandIcon:SetPoint("RIGHT", -5, 0)
    expandIcon:SetTexture("Interface\\Buttons\\UI-PlusButton-Up")
    card.expandIcon = expandIcon
    
    -- =========================================================================
    -- EXPANDED CONTENT SECTION (hidden by default)
    -- =========================================================================
    local expandedFrame = CreateFrame("Frame", nil, card)
    expandedFrame:SetSize(CARD_WIDTH - 30, 1)  -- Height set dynamically
    expandedFrame:SetPoint("TOPLEFT", 20, -HEADER_HEIGHT)
    expandedFrame:Hide()
    card.expandedFrame = expandedFrame
    
    -- Build expanded content
    local expYOffset = -8
    
    -- Full description
    if feature.fullDesc then
        local fullDescText = CreateFontString(expandedFrame, "GameFontHighlight")
        fullDescText:SetPoint("TOPLEFT", 0, expYOffset)
        fullDescText:SetWidth(CARD_WIDTH - 60)
        fullDescText:SetJustifyH("LEFT")
        fullDescText:SetText(feature.fullDesc)
        expYOffset = expYOffset - fullDescText:GetStringHeight() - 10
    end
    
    -- How to access
    if feature.howTo then
        local howToLabel = CreateFontString(expandedFrame, "GameFontNormal")
        howToLabel:SetPoint("TOPLEFT", 0, expYOffset)
        howToLabel:SetText("|cffffd700How to Access:|r")
        expYOffset = expYOffset - 16
        
        local howToText = CreateFontString(expandedFrame, "GameFontHighlight")
        howToText:SetPoint("TOPLEFT", 10, expYOffset)
        howToText:SetWidth(CARD_WIDTH - 70)
        howToText:SetJustifyH("LEFT")
        howToText:SetText(feature.howTo)
        expYOffset = expYOffset - howToText:GetStringHeight() - 10
    end
    
    -- Key features/bullets
    if feature.bullets and #feature.bullets > 0 then
        local bulletsLabel = CreateFontString(expandedFrame, "GameFontNormal")
        bulletsLabel:SetPoint("TOPLEFT", 0, expYOffset)
        bulletsLabel:SetText("|cffffd700Key Features:|r")
        expYOffset = expYOffset - 16
        
        for _, bullet in ipairs(feature.bullets) do
            local bulletText = CreateFontString(expandedFrame, "GameFontHighlight")
            bulletText:SetPoint("TOPLEFT", 10, expYOffset)
            bulletText:SetWidth(CARD_WIDTH - 70)
            bulletText:SetJustifyH("LEFT")
            bulletText:SetText("• " .. bullet)
            expYOffset = expYOffset - bulletText:GetStringHeight() - 3
        end
        expYOffset = expYOffset - 5
    end
    
    -- Unlock requirement
    if feature.unlock then
        local unlockText = CreateFontString(expandedFrame, "GameFontNormalSmall")
        unlockText:SetPoint("TOPLEFT", 0, expYOffset)
        unlockText:SetText("|cff888888" .. feature.unlock .. "|r")
        expYOffset = expYOffset - 16
    end
    
    -- Commands
    if feature.commands and #feature.commands > 0 then
        local cmdLabel = CreateFontString(expandedFrame, "GameFontNormal")
        cmdLabel:SetPoint("TOPLEFT", 0, expYOffset)
        cmdLabel:SetText("|cffffd700Commands:|r")
        expYOffset = expYOffset - 16
        
        for _, cmd in ipairs(feature.commands) do
            local cmdText = CreateFontString(expandedFrame, "GameFontHighlight")
            cmdText:SetPoint("TOPLEFT", 10, expYOffset)
            cmdText:SetText("|cfffff000" .. cmd.cmd .. "|r - " .. cmd.desc)
            expYOffset = expYOffset - 14
        end
    end
    
    -- Calculate and store expanded height
    local expandedHeight = math.abs(expYOffset) + 5
    expandedFrame:SetHeight(expandedHeight)
    card.expandedHeight = expandedHeight
    card.headerHeight = HEADER_HEIGHT
    
    -- =========================================================================
    -- CLICK HANDLER - Expand/Collapse
    -- =========================================================================
    card:SetScript("OnClick", function(self)
        self.isExpanded = not self.isExpanded
        expandedFeatures[self.featureId] = self.isExpanded
        
        if self.isExpanded then
            -- Show expanded content, grow card
            self.expandedFrame:Show()
            self.expandIcon:SetTexture("Interface\\Buttons\\UI-MinusButton-Up")
            self:SetHeight(self.headerHeight + self.expandedHeight)
        else
            -- Hide expanded content, shrink card
            self.expandedFrame:Hide()
            self.expandIcon:SetTexture("Interface\\Buttons\\UI-PlusButton-Up")
            self:SetHeight(self.headerHeight)
        end
        
        -- Trigger layout refresh to reposition cards below this one
        DCWelcome:RefreshFeaturesLayout()
    end)
    
    -- Hover effects
    card:SetScript("OnEnter", function(self)
        self.bg:SetTexture(0.2, 0.2, 0.2, 0.98)
    end)
    
    card:SetScript("OnLeave", function(self)
        self.bg:SetTexture(0.15, 0.15, 0.15, 0.95)
    end)
    
    -- Return card and its current height
    return card, HEADER_HEIGHT
end

local function PopulateFeatures(scrollChild)
    local yOffset = -5
    
    -- Compact intro text (header moved to tab already)
    local intro = CreateFontString(scrollChild, "GameFontHighlight")
    intro:SetPoint("TOP", 0, yOffset)
    intro:SetText("|cff888888Click any feature card to expand details|r")
    yOffset = yOffset - 20
    
    -- Store intro height for layout refresh
    scrollChild.introHeight = 25
    
    -- Feature cards with extended data
    local features = {
        {
            id = "mythicplus",
            name = L["FEATURE_MYTHIC"].name,
            icon = ICON_MYTHICPLUS,
            color = {1, 0.5, 0},  -- Orange
            shortDesc = "Scale dungeon difficulty with keystones, affixes, and weekly vault progress!",
            fullDesc = L["FEATURE_MYTHIC"].desc,
            howTo = "At level 80, take your first keystone from the Mythic+ Keystone Vendor. Set the dungeon to Mythic difficulty, enter, then click the Font of Power at the entrance to consume the key and start the run. Manage everything else with the DC-MythicPlus suite.",
            bullets = {
                "Keystones come from the Keystone Vendor, which reissues at your earned level",
                "Keystones scale well beyond base Heroic difficulty",
                "Beat the timer to upgrade your keystone",
                "Weekly affixes change how each run plays",
                "DC-MythicPlus includes HUD, group finder, and live-run tools",
                "Successful runs feed weekly Great Vault progress",
                "Seasonal leaderboards track the strongest pushes",
            },
            unlock = L["FEATURE_MYTHIC"].unlock,
            commands = {
                { cmd = "/dcm", desc = "Open Mythic+ HUD and tools" },
                { cmd = "/dcgf", desc = "Open Mythic+ Group Finder" },
            },
        },
        {
            id = "progression",
            name = L["FEATURE_PRESTIGE"].name,
            icon = L["FEATURE_PRESTIGE"].icon,
            color = {0.64, 0.21, 0.93},  -- Purple
            shortDesc = "Tasks that pay Shop Points, prestige talents, and the long road to 255 - in one window.",
            fullDesc = L["FEATURE_PRESTIGE"].desc,
            howTo = "Type /progression for the whole picture, /path for the Path of Chaos and /ptalents for prestige talents. Finished Path tasks wait for you to claim them; prestige talents are staged in the tree and committed with Apply.",
            bullets = {
                "Path of Chaos: tasks and milestones across every system, shared by your account",
                "Each finished task pays Shop Points for the Collection shop",
                "Prestige talent points come from prestige levels and feats, and every character spends them on its own",
                "Your account's talent points also unlock a cosmetic reward track",
                "Prestige itself is planned for the future level-255 bracket, at +1% permanent stats per prestige by default",
            },
            unlock = L["FEATURE_PRESTIGE"].unlock,
            commands = {
                { cmd = "/progression", desc = "Open the progression window on its overview" },
                { cmd = "/path", desc = "Open the Path of Chaos" },
                { cmd = "/ptalents", desc = "Open prestige talents" },
                { cmd = ".prestige info", desc = "Inspect prestige settings once the 255 bracket is live" },
            },
        },
        {
            id = "hotspots",
            name = L["FEATURE_HOTSPOTS"].name,
            icon = ICON_MAPUPGRADES,
            color = {0, 0.8, 1},  -- Cyan
            shortDesc = "Rotating bonus zones with map support and world-content markers!",
            fullDesc = L["FEATURE_HOTSPOTS"].desc,
            howTo = "Hotspots rotate every few hours. Use .hotspot status for the active zone list, then open DC-Mapupgrades to see markers and related world content on the map.",
            bullets = {
                "Bonus XP in hotspot zones",
                "World-map pins for hotspots and world content",
                "Quick launch to map settings with /dcmap",
                "Useful while leveling and during open-world farming",
                "Pairs well with teleporter travel routes",
            },
            unlock = L["FEATURE_HOTSPOTS"].unlock,
            commands = {
                { cmd = ".hotspot status", desc = "Show current hotspot zones" },
                { cmd = "/dcmap", desc = "Open the map upgrades panel" },
            },
        },
        {
            id = "itemupgrade",
            name = L["FEATURE_UPGRADE"].name,
            icon = ICON_ITEMUPGRADE,
            color = {0, 0.44, 0.87},  -- Blue
            shortDesc = "Enhance gear and heirlooms with DarkChaos upgrade systems!",
            fullDesc = L["FEATURE_UPGRADE"].desc,
            howTo = "Collect upgrade tokens from progression content, then open DC-ItemUpgrade or use the related upgrade flow to improve eligible items.",
            bullets = {
                "Upgrade supported endgame items through token-based progression",
                "Secondary heirloom tab handles heirloom improvements",
                "Works alongside Mythic+ and seasonal reward loops",
                "Helps bridge gearing between progression tiers",
                "Live token counts are surfaced in the addon UI",
            },
            unlock = L["FEATURE_UPGRADE"].unlock,
            commands = {
                { cmd = "/dcu", desc = "Open the item upgrade interface" },
                { cmd = "/upgrade", desc = "Open the current upgrade panel" },
            },
        },
        {
            id = "seasons",
            name = L["FEATURE_SEASONS"].name,
            icon = L["FEATURE_SEASONS"].icon,
            color = {1, 0.84, 0},  -- Gold
            shortDesc = "Track season tokens, essence, rankings, and reward progress!",
            fullDesc = L["FEATURE_SEASONS"].desc,
            howTo = "Use /seasonal to toggle the season tracker. DC-Welcome also surfaces season points, rank, and weekly activity from the server.",
            bullets = {
                "Season token and essence tracking",
                "Reward popups for seasonal activity",
                "Leaderboard integration through DC-Leaderboards",
                "Season tab summarizes current synced season data",
                "Progress tab combines season, Mythic+, and prestige status",
            },
            unlock = L["FEATURE_SEASONS"].unlock,
            commands = {
                { cmd = "/seasonal", desc = "Toggle the season tracker" },
                { cmd = "/lb", desc = "Open leaderboards" },
            },
        },
        {
            id = "aoeloot",
            name = L["FEATURE_AOE_LOOT"].name,
            icon = ICON_AOESETTINGS,
            color = {0, 1, 0},  -- Green
            shortDesc = "Loot nearby corpses in one click with fast farming controls!",
            fullDesc = L["FEATURE_AOE_LOOT"].desc,
            howTo = "AOE Looting is enabled by default. Use /aoeloot or /dcaoe to adjust filters and related collection behavior.",
            bullets = {
                "Loot all nearby corpses with one click",
                "Quality filters keep junk collection under control",
                "Auto-skinning and convenience options are available",
                "Useful for large farming pulls and event cleanup",
                "Configured through the dedicated DC-AOESettings panel",
            },
            unlock = L["FEATURE_AOE_LOOT"].unlock,
            commands = {
                { cmd = "/aoeloot", desc = "Open AOE Loot settings" },
                { cmd = "/dcaoe", desc = "Open the advanced AOE settings panel" },
            },
        },
        {
            id = "hlbg",
            name = L["FEATURE_HLBG"] and L["FEATURE_HLBG"].name or "|cffff0000Hinterland Battleground|r",
            icon = ICON_HINTERLANDBG,
            color = {1, 0, 0},  -- Red
            shortDesc = "Open-world PvP with objectives and raid-style gameplay!",
            fullDesc = L["FEATURE_HLBG"] and L["FEATURE_HLBG"].desc or "Open-world PvP zone with objective-based gameplay.",
            howTo = "Open the Hinterland BG section of the Group Finder to join the queue or watch the running match. The match HUD appears by itself once you are in.",
            bullets = {
                "Queue status and joining in the Group Finder",
                "Match HUD with resources, players, kills, time, and affix",
                "Watch a running match without joining it",
                "Integrated with seasonal competition systems",
                "Player rankings in the leaderboards",
            },
            unlock = L["FEATURE_HLBG"] and L["FEATURE_HLBG"].unlock or "Unlocks at level 80",
            commands = {
                { cmd = "/hlbg", desc = "Toggle the Hinterland BG section of the Group Finder" },
                { cmd = "/hlbg settings", desc = "Open the match HUD settings" },
            },
        },
        {
            id = "challenge",
            name = L["FEATURE_CHALLENGE"] and L["FEATURE_CHALLENGE"].name or "|cffff6600Challenge Modes|r",
            icon = L["FEATURE_CHALLENGE"] and L["FEATURE_CHALLENGE"].icon or "Interface\\Icons\\Spell_Shadow_DeathScream",
            color = {1, 0.4, 0},  -- Orange-red
            shortDesc = "Hardcore, Iron Man, and self-restricted character paths!",
            fullDesc = L["FEATURE_CHALLENGE"] and L["FEATURE_CHALLENGE"].desc or "Hardcore, Semi-Hardcore, Iron Man, and Self-Crafted modes.",
            howTo = "Use the Challenge Mode Manager or the server's challenge UI flow to inspect current challenge-mode options and rewards.",
            bullets = {
                "Hardcore and death-sensitive challenge paths",
                "Iron Man and Self-Crafted style restrictions",
                "Special titles and progression achievements",
                "Separate from Prestige and seasonal systems",
                "Best suited for players who want a fresh reroll path",
            },
            unlock = L["FEATURE_CHALLENGE"] and L["FEATURE_CHALLENGE"].unlock or "Available at character creation",
        },
        {
            id = "dungeonquests",
            name = L["FEATURE_DUNGEON_QUESTS"] and L["FEATURE_DUNGEON_QUESTS"].name or "|cff00ff99Dungeon Quest System|r",
            icon = L["FEATURE_DUNGEON_QUESTS"] and L["FEATURE_DUNGEON_QUESTS"].icon or "Interface\\Icons\\INV_Scroll_03",
            color = {0, 1, 0.6},  -- Teal-green
            shortDesc = "Supported dungeon content can include bonus objectives and progression hooks!",
            fullDesc = L["FEATURE_DUNGEON_QUESTS"] and L["FEATURE_DUNGEON_QUESTS"].desc or "Daily and weekly dungeon objectives.",
            howTo = "Follow the dungeon-specific quest flow or personal quest NPC prompts when they appear in supported content.",
            bullets = {
                "Bonus objectives layered onto supported dungeon runs",
                "Extra rewards tied to completion and difficulty",
                "Useful alongside Mythic+ and custom dungeon tiers",
                "May include personal NPC prompts or event hooks",
                "Progression details depend on the active content tier",
            },
            unlock = L["FEATURE_DUNGEON_QUESTS"] and L["FEATURE_DUNGEON_QUESTS"].unlock or "Unlocks at level 80",
        },
        {
            id = "vault",
            name = L["FEATURE_VAULT"] and L["FEATURE_VAULT"].name or "|cffa335eeItem Vault|r",
            icon = L["FEATURE_VAULT"] and L["FEATURE_VAULT"].icon or "Interface\\Icons\\INV_Misc_Bag_CoreFelclothBag",
            color = {0.64, 0.21, 0.93},  -- Purple
            shortDesc = "Weekly reward progress based on your successful Mythic+ activity!",
            fullDesc = L["FEATURE_VAULT"] and L["FEATURE_VAULT"].desc or "Weekly reward caches from M+ and raids.",
            howTo = "Complete successful Mythic+ runs during the week. DC-Welcome tracks your current weekly vault progress in the Progress tab.",
            bullets = {
                "Weekly reward choices tied to Mythic+ completion",
                "More successful runs unlock better choice depth",
                "Progress tab shows vault progress and keys this week",
                "Pairs with seasonal and Mythic+ leaderboards",
                "Reset and reward timing follow the live server schedule",
            },
            unlock = L["FEATURE_VAULT"] and L["FEATURE_VAULT"].unlock or "Unlocks at level 80",
        },
        {
            id = "collections",
            name = L["FEATURE_COLLECTIONS"].name,
            icon = ICON_COLLECTION,
            color = {0.1, 0.8, 0.2},  -- Fel Green
            shortDesc = "Mounts, pets, toys, heirlooms, titles, and appearances in one browser!",
            fullDesc = L["FEATURE_COLLECTIONS"].desc,
            howTo = "Open DC-Collection with /dcc or from the Addons tab. Anything you learn is recorded server-side, so the collection follows you across characters.",
            bullets = {
                "Mounts, battle pets, toys, heirlooms, and titles in one place",
                "Wardrobe-style appearance browsing with live model previews",
                "Wishlist entries and zone hints for what you are still missing",
                "Account-wide, synced from the server rather than scanned locally",
                "Pairs with the AOE Loot filters while farming collectibles",
            },
            unlock = L["FEATURE_COLLECTIONS"].unlock,
            commands = {
                { cmd = "/dcc", desc = "Open the collection browser" },
            },
        },
        {
            id = "housing",
            name = L["FEATURE_HOUSING"].name,
            icon = L["FEATURE_HOUSING"].icon,
            color = {0.85, 0.65, 0.3},  -- Warm bronze
            shortDesc = "Instanced guild houses you can decorate room by room!",
            fullDesc = L["FEATURE_HOUSING"].desc,
            howTo = "Speak to the Guild House Manager to reach your guild's house, then use /dch for the decoration catalog and /dch edit to place, move, and remove decorations.",
            bullets = {
                "Each guild gets its own instanced house",
                "Decoration catalog with categories and search",
                "Edit mode for placing, moving, and removing objects",
                "Per-house decoration budget scales with house level",
                "Permissions decide who may spawn, move, or delete decor",
            },
            unlock = L["FEATURE_HOUSING"].unlock,
            commands = {
                { cmd = "/dch", desc = "Open the decoration catalog" },
                { cmd = "/dch edit", desc = "Toggle housing edit mode" },
            },
        },
    }
    
    -- Store cards for layout refresh
    scrollChild.featureCards = {}
    
    for i, feature in ipairs(features) do
        local card, cardHeight = CreateExpandableFeatureCard(scrollChild, feature, yOffset, i)
        table.insert(scrollChild.featureCards, card)
        yOffset = yOffset - cardHeight - 8
    end
    
    scrollChild:SetHeight(math.abs(yOffset) + 20)
    scrollChild.baseYOffset = yOffset
    scrollChild.introHeight = 25  -- Height of intro text area
end

-- Refresh layout when cards expand/collapse
function DCWelcome:RefreshFeaturesLayout()
    local scrollChild = contentFrames and contentFrames.features and contentFrames.features.scrollChild
    if not scrollChild or not scrollChild.featureCards then return end
    
    -- Start below intro text
    local yOffset = -(scrollChild.introHeight or 25)
    
    for _, card in ipairs(scrollChild.featureCards) do
        card:ClearAllPoints()
        card:SetPoint("TOPLEFT", 10, yOffset)
        local height = card:GetHeight()
        yOffset = yOffset - height - 6
    end
    
    scrollChild:SetHeight(math.abs(yOffset) + 20)
end

-- =============================================================================
-- FAQ Tab
-- =============================================================================

local function CreateFAQEntry(parent, entry, yOffset, index)
    local container = CreateFrame("Frame", nil, parent)
    container:SetSize(SCROLL_WIDTH - 30, 20)  -- Height set dynamically
    container:SetPoint("TOPLEFT", 10, yOffset)
    
    -- Question (collapsible header)
    local question = CreateFrame("Button", nil, container)
    question:SetSize(SCROLL_WIDTH - 30, 24)
    question:SetPoint("TOPLEFT", 0, 0)
    
    local qBg = CreateTexture(question, 0.15, 0.15, 0.15, 0.8)
    
    local qText = CreateFontString(question, "GameFontNormal")
    qText:SetPoint("LEFT", 10, 0)
    qText:SetText("|cffffd700Q:|r " .. entry.question)
    
    -- Answer (always visible for simplicity)
    local answer = CreateFontString(container, "GameFontHighlight")
    answer:SetPoint("TOPLEFT", 15, -30)
    answer:SetWidth(SCROLL_WIDTH - 60)
    answer:SetJustifyH("LEFT")
    answer:SetText("|cff888888A:|r " .. entry.answer)
    
    local totalHeight = 30 + answer:GetStringHeight() + 10
    container:SetHeight(totalHeight)
    
    return totalHeight
end

local function PopulateFAQ(scrollChild)
    local yOffset = -10
    
    -- Header
    local header = CreateFontString(scrollChild, "GameFontNormalLarge")
    header:SetPoint("TOP", 0, yOffset)
    header:SetText(L["FAQ_HEADER"])
    header:SetTextColor(1, 0.82, 0) -- Gold
    yOffset = yOffset - 35
    
    local faqEntries = (DCWelcome.GetFAQEntries and DCWelcome:GetFAQEntries()) or {}

    if #faqEntries == 0 then
        local empty = CreateFontString(scrollChild, "GameFontHighlight")
        empty:SetPoint("TOP", 0, yOffset)
        empty:SetText("FAQ data is still loading. Try again in a moment.")
        yOffset = yOffset - 25
    else
        for i, entry in ipairs(faqEntries) do
            local height = CreateFAQEntry(scrollChild, entry, yOffset, i)
            yOffset = yOffset - height - 10
        end
    end
    
    scrollChild:SetHeight(math.abs(yOffset) + 20)
end

-- =============================================================================
-- Community/Links Tab
-- =============================================================================

local function CreateLinkCard(parent, linkInfo, yOffset)
    local card = CreateFrame("Button", nil, parent)
    card:SetSize(SCROLL_WIDTH - 30, 60)
    card:SetPoint("TOPLEFT", 10, yOffset)
    
    -- Background
    local bg = CreateTexture(card, 0.15, 0.15, 0.15, 0.9)
    card.bg = bg
    
    -- Icon
    local icon = card:CreateTexture(nil, "ARTWORK")
    icon:SetSize(40, 40)
    icon:SetPoint("LEFT", 15, 0)
    icon:SetTexture(linkInfo.icon)
    
    -- Name
    local name = CreateFontString(card, "GameFontNormal")
    name:SetPoint("TOPLEFT", icon, "TOPRIGHT", 15, -5)
    name:SetText("|cff00ccff" .. linkInfo.name .. "|r")
    
    -- URL
    local url = CreateFontString(card, "GameFontHighlight")
    url:SetPoint("TOPLEFT", name, "BOTTOMLEFT", 0, -3)
    url:SetText("|cfffff000" .. linkInfo.url .. "|r")
    
    -- Description
    local desc = CreateFontString(card, "GameFontHighlightSmall")
    desc:SetPoint("TOPLEFT", url, "BOTTOMLEFT", 0, -3)
    desc:SetText("|cff888888" .. linkInfo.desc .. "|r")
    
    -- Hover effect
    card:SetScript("OnEnter", function(self)
        self.bg:SetTexture(0.2, 0.2, 0.2, 0.95)
        GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
        GameTooltip:SetText("Click to copy: " .. linkInfo.url, 1, 1, 1)
        GameTooltip:Show()
    end)
    
    card:SetScript("OnLeave", function(self)
        self.bg:SetTexture(0.15, 0.15, 0.15, 0.9)
        GameTooltip:Hide()
    end)
    
    -- Click to copy
    card:SetScript("OnClick", function()
        if DCWelcome and DCWelcome.CopyToChatInput then
            DCWelcome:CopyToChatInput(linkInfo.url, L["MSG_LINK_COPIED"])
        elseif ChatFrame1EditBox then
            ChatFrame1EditBox:SetText(linkInfo.url)
            ChatFrame1EditBox:Show()
            ChatFrame1EditBox:SetFocus()
            ChatFrame1EditBox:HighlightText()
            DCWelcome.Print(L["MSG_LINK_COPIED"])
        end
    end)
    
    return card
end

local function PopulateCommunity(scrollChild)
    local yOffset = -10
    local info = DCWelcome:GetServerInfo() or {}
    local season = DCWelcome:GetCurrentSeason() or {}
    
    -- Header
    local header = CreateFontString(scrollChild, "GameFontNormalLarge")
    header:SetPoint("TOP", 0, yOffset)
    header:SetText(L["LINKS_HEADER"])
    header:SetTextColor(1, 0.82, 0) -- Gold
    yOffset = yOffset - 25
    
    -- Intro
    local intro = CreateFontString(scrollChild, "GameFontHighlight")
    intro:SetPoint("TOP", 0, yOffset)
    intro:SetText(L["LINKS_INTRO"])
    yOffset = yOffset - 30

    local summary = CreateFontString(scrollChild, "GameFontHighlight")
    summary:SetPoint("TOP", 0, yOffset)
    summary:SetWidth(SCROLL_WIDTH - 40)
    summary:SetJustifyH("CENTER")
    summary:SetText("|cff00ff00" .. (info.name or "DarkChaos-255") .. "|r  •  " ..
        "Season: |cff00ccff" .. (season.name or "Season 1") .. "|r  •  " ..
        "Players Online: |cffffff00" .. tostring(info.playersOnline or "Unknown") .. "|r")
    yOffset = yOffset - summary:GetStringHeight() - 20
    
    -- Link cards
    local links = (DCWelcome.GetCommunityLinks and DCWelcome:GetCommunityLinks()) or {
        L["LINK_DISCORD"],
        L["LINK_WEBSITE"],
        L["LINK_WIKI"],
        L["LINK_DONATE"],
    }
    
    for _, linkInfo in ipairs(links) do
        CreateLinkCard(scrollChild, linkInfo, yOffset)
        yOffset = yOffset - 70
    end
    
    scrollChild:SetHeight(math.abs(yOffset) + 20)
end

-- =============================================================================
-- Main Frame Creation
-- =============================================================================

function DCWelcome:CreateWelcomeFrame()
    if frame then return frame end
    
    -- Main frame
    frame = CreateFrame("Frame", "DCWelcomeFrame", UIParent)
    frame:SetSize(FRAME_WIDTH, FRAME_HEIGHT)
    frame:SetPoint("CENTER")
    frame:SetFrameStrata("DIALOG")
    frame:EnableMouse(true)
    frame:SetMovable(true)
    frame:SetClampedToScreen(true)
    frame:RegisterForDrag("LeftButton")
    frame:SetScript("OnDragStart", function(self) self:StartMoving() end)
    frame:SetScript("OnDragStop", function(self) self:StopMovingOrSizing() end)
    frame:Hide()
    
    -- Background
    frame:SetBackdrop({
        bgFile = "Interface\\DialogFrame\\UI-DialogBox-Background",
        edgeFile = "Interface\\DialogFrame\\UI-DialogBox-Border",
        tile = true, tileSize = 32, edgeSize = 32,
        insets = { left = 11, right = 12, top = 12, bottom = 11 }
    })
    -- Keep the default bgFile fully transparent; we draw our own stretched background below.
    frame:SetBackdropColor(0, 0, 0, 0)

    local felBg = frame:CreateTexture(nil, "BACKGROUND")
    felBg:SetAllPoints()
    felBg:SetTexture(BG_FELLEATHER)
    if felBg.SetHorizTile then felBg:SetHorizTile(false) end
    if felBg.SetVertTile then felBg:SetVertTile(false) end
    frame.felBg = felBg

    local felBgTint = frame:CreateTexture(nil, "BACKGROUND")
    felBgTint:SetAllPoints()
    felBgTint:SetTexture(0, 0, 0, BG_TINT_ALPHA)
    frame.felBgTint = felBgTint
    
    -- Title Header Background
    local titleBg = frame:CreateTexture(nil, "ARTWORK")
    titleBg:SetTexture("Interface\\DialogFrame\\UI-DialogBox-Header")
    titleBg:SetWidth(350)
    titleBg:SetHeight(64)
    titleBg:SetPoint("TOP", 0, 12)
    
    -- Title text
    local title = CreateFontString(frame, "GameFontNormalLarge")
    title:SetPoint("TOP", titleBg, "TOP", 0, -14)
    title:SetText(L["WELCOME_TITLE"])
    title:SetTextColor(1, 0.82, 0) -- Gold
    
    -- Subtitle
    local subtitle = CreateFontString(frame, "GameFontHighlightSmall")
    subtitle:SetPoint("TOP", title, "BOTTOM", 0, -2)
    subtitle:SetText(L["WELCOME_SUBTITLE"])
    subtitle:SetTextColor(0.7, 0.7, 0.7)

    -- Fit the header texture to the longest line (within frame bounds)
    local function Clamp(v, minv, maxv)
        if v < minv then return minv end
        if v > maxv then return maxv end
        return v
    end
    local maxTextWidth = math.max(title:GetStringWidth() or 0, subtitle:GetStringWidth() or 0)
    local desired = math.floor(maxTextWidth + 70)
    titleBg:SetWidth(Clamp(desired, 350, FRAME_WIDTH - 80))
    
    -- Close button
    local closeBtn = CreateFrame("Button", nil, frame, "UIPanelCloseButton")
    closeBtn:SetPoint("TOPRIGHT", -5, -5)
    closeBtn:SetScript("OnClick", function() frame:Hide() end)
    
    -- Tab container
    local tabContainer = CreateFrame("Frame", nil, frame)
    tabContainer:SetSize(FRAME_WIDTH - 30, TAB_HEIGHT)
    tabContainer:SetPoint("TOP", 0, -55)
    
    -- Create tabs (8 tabs with adjusted width to fit)
    -- Each icon is unique across the tab bar and distinct from the feature/stat
    -- icons it could be confused with (Progress no longer reuses the Mythic+
    -- trophy; Addons no longer reuses the per-card settings gear).
    local tabs = {
        { id = "whatsnew", label = L["TAB_WHATS_NEW"], icon = "Interface\\Icons\\Spell_Holy_Restoration" },
        { id = "getstarted", label = L["TAB_GETTING_STARTED"], icon = "Interface\\Icons\\INV_Misc_Book_09" },
        { id = "features", label = L["TAB_FEATURES"], icon = "Interface\\Icons\\Spell_Nature_EnchantArmor" },
        { id = "addons", label = L["TAB_ADDONS"] or "Addons", icon = "Interface\\Icons\\INV_Misc_Gear_01" },
        { id = "progress", label = L["TAB_PROGRESS"] or "Progress", icon = "Interface\\Icons\\INV_Misc_Note_02" },
        { id = "endgame", label = L["TAB_ENDGAME"] or "Endgame", icon = "Interface\\Icons\\INV_Misc_PocketWatch_01" },
        { id = "faq", label = L["TAB_FAQ"], icon = "Interface\\Icons\\INV_Misc_QuestionMark" },
        { id = "community", label = L["TAB_LINKS"], icon = SERVER_PORTAL_ICON },
    }
    
    frame.tabs = {}
    local tabX = 0
    local tabSpacing = 2
    local containerWidth = tabContainer:GetWidth() or (FRAME_WIDTH - 30)
    local tabCount = #tabs
    local TAB_BUTTON_WIDTH = math.floor((containerWidth - (tabSpacing * (tabCount - 1))) / tabCount)
    for _, tabInfo in ipairs(tabs) do
        local tab = CreateTabButton(tabContainer, tabInfo.id, tabInfo.label, tabInfo.icon, tabX)
        tab:SetWidth(TAB_BUTTON_WIDTH)

        -- Prevent long labels from wrapping/overlapping other tabs
        local textPadding = tab.icon and 30 or 10
        tab.text:SetWidth(math.max(10, TAB_BUTTON_WIDTH - textPadding))
        frame.tabs[tabInfo.id] = tab
        tabX = tabX + TAB_BUTTON_WIDTH + tabSpacing
    end
    
    -- Create content frames
    contentFrames.whatsnew = CreateScrollableContent(frame, "whatsnew")
    contentFrames.getstarted = CreateScrollableContent(frame, "getstarted")
    contentFrames.features = CreateScrollableContent(frame, "features")
    contentFrames.addons = CreateScrollableContent(frame, "addons")
    contentFrames.progress = CreateScrollableContent(frame, "progress")
    contentFrames.endgame = CreateScrollableContent(frame, "endgame")
    contentFrames.faq = CreateScrollableContent(frame, "faq")
    contentFrames.community = CreateScrollableContent(frame, "community")
    
    -- Store content frames reference for other modules
    DCWelcome.contentFrames = contentFrames
    
    -- Populate content
    PopulateWhatsNew(contentFrames.whatsnew.scrollChild)
    PopulateGettingStarted(contentFrames.getstarted.scrollChild)
    PopulateFeatures(contentFrames.features.scrollChild)
    DCWelcome:PopulateAddonsPanel(contentFrames.addons.scrollChild)
    
    -- Populate progress panel if function exists
    if DCWelcome.PopulateProgressPanel then
        DCWelcome:PopulateProgressPanel(contentFrames.progress.scrollChild)
    end
    if DCWelcome.PopulateEndgameDirectorPanel then
        DCWelcome:PopulateEndgameDirectorPanel(contentFrames.endgame.scrollChild)
    end
    
    PopulateFAQ(contentFrames.faq.scrollChild)
    PopulateCommunity(contentFrames.community.scrollChild)
    
    -- Bottom buttons
    local bottomBtns = CreateFrame("Frame", nil, frame)
    bottomBtns:SetSize(FRAME_WIDTH - 30, 30)
    bottomBtns:SetPoint("BOTTOM", 0, 15)
    
    -- Close button
    local closeMainBtn = CreateFrame("Button", nil, bottomBtns, "UIPanelButtonTemplate")
    closeMainBtn:SetSize(100, 25)
    closeMainBtn:SetPoint("RIGHT", -10, 0)
    closeMainBtn:SetText(L["BTN_CLOSE"])
    closeMainBtn:SetScript("OnClick", function() frame:Hide() end)
    
    -- Don't show again checkbox
    local dontShowCheck = CreateFrame("CheckButton", nil, bottomBtns, "UICheckButtonTemplate")
    dontShowCheck:SetSize(24, 24)
    dontShowCheck:SetPoint("LEFT", 10, 0)
    dontShowCheck:SetChecked(DCWelcomeDB and DCWelcomeDB.dismissed)
    
    local dontShowText = CreateFontString(bottomBtns, "GameFontNormalSmall")
    dontShowText:SetPoint("LEFT", dontShowCheck, "RIGHT", 5, 0)
    dontShowText:SetText(L["BTN_DONT_SHOW"])
    
    dontShowCheck:SetScript("OnClick", function(self)
        if self:GetChecked() then
            DCWelcome:DismissWelcome()
        else
            DCWelcome.SaveSetting("dismissed", false)
        end
    end)
    
    -- Tab switching
    function frame:SelectTab(tabId)
        currentTab = tabId
        
        -- Update tab appearances
        for id, tab in pairs(frame.tabs) do
            if id == tabId then
                tab.bg:SetTexture(0.25, 0.25, 0.25, 1)
                tab.text:SetTextColor(1, 1, 1)
                tab.accent:Show()
            else
                tab.bg:SetTexture(0.15, 0.15, 0.15, 1)
                tab.text:SetTextColor(0.7, 0.7, 0.7)
                tab.accent:Hide()
            end
        end
        
        -- Show/hide content frames
        for id, content in pairs(contentFrames) do
            if id == tabId then
                content:Show()
            else
                content:Hide()
            end
        end
    end
    
    -- Update What's New content
    function frame:UpdateWhatsNew()
        -- Clear and repopulate What's New
        local scrollChild = contentFrames.whatsnew.scrollChild
        -- For now, just repopulate
        -- In a full implementation, we'd clear existing elements first
    end
    
    -- Make frame closable with Escape
    tinsert(UISpecialFrames, "DCWelcomeFrame")
    
    -- Select first tab
    frame:SelectTab("whatsnew")
    
    -- Store reference
    DCWelcome:SetWelcomeFrame(frame)
    
    return frame
end

-- Helper print function
DCWelcome.Print = function(msg)
    if DEFAULT_CHAT_FRAME then
        DEFAULT_CHAT_FRAME:AddMessage("|cff00ff00[DC-Welcome]|r " .. (msg or ""))
    end
end

DCWelcome.SaveSetting = function(key, value)
    DCWelcomeDB = DCWelcomeDB or {}
    DCWelcomeDB[key] = value
end
