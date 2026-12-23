-- DC-MythicPlus/UI/MythicTab.lua
-- Dungeon list and leader-side applicant panel of the Group Finder

local addonName = "DC-MythicPlus"
local namespace = _G.DCMythicPlusHUD or {}
_G.DCMythicPlusHUD = namespace

local GF = namespace.GroupFinder
if not GF then return end

-- Match DC-Leaderboards UI style across DC addons
local BG_FELLEATHER = "Interface\\DC\\Shared\\FelLeather_512.tga"
local BG_TINT_ALPHA = 0.60

local function ApplyLeaderboardsStyle(frame)
    if not frame or frame.__dcLeaderboardsStyle then return end
    frame.__dcLeaderboardsStyle = true

    if frame.SetBackdropColor then
        frame:SetBackdropColor(0, 0, 0, 0)
    end

    local bg = frame:CreateTexture(nil, "BACKGROUND", nil, 0)
    bg:SetAllPoints()
    bg:SetTexture(BG_FELLEATHER)
    if bg.SetHorizTile then bg:SetHorizTile(false) end
    if bg.SetVertTile then bg:SetVertTile(false) end

    local tint = frame:CreateTexture(nil, "BACKGROUND", nil, 1)
    tint:SetAllPoints()
    tint:SetTexture(0, 0, 0, BG_TINT_ALPHA)

    frame.__dcBg = bg
    frame.__dcTint = tint
end

-- =====================================================================
-- Helper Functions for Friend/Guild checking
-- =====================================================================

-- Check if a player is on the friend list
function GF:IsPlayerFriend(name)
    if not name then return false end
    local numFriends = GetNumFriends()
    for i = 1, numFriends do
        local friendName = GetFriendInfo(i)
        if friendName and friendName:lower() == name:lower() then
            return true
        end
    end
    return false
end

-- Check if a player is in the same guild
function GF:IsPlayerInGuild(name)
    if not name then return false end
    if not IsInGuild() then return false end
    
    local numMembers = GetNumGuildMembers()
    for i = 1, numMembers do
        local guildMemberName = GetGuildRosterInfo(i)
        if guildMemberName then
            -- Remove realm name if present
            local shortName = guildMemberName:match("([^-]+)")
            if shortName and shortName:lower() == name:lower() then
                return true
            end
        end
    end
    return false
end

-- =====================================================================
-- Mythic+ Data
-- =====================================================================

-- Dungeon list - populated from server or fallback to defaults
local DUNGEON_LIST = {}
local dungeonListLoaded = false

-- Default dungeon data (fallback if server doesn't respond)
local DEFAULT_DUNGEONS = {
    { id = 574, name = "Utgarde Keep", short = "UK", mapId = 574 },
    { id = 576, name = "The Nexus", short = "NEX", mapId = 576 },
    { id = 601, name = "Azjol-Nerub", short = "AN", mapId = 601 },
    { id = 619, name = "Ahn'kahet: The Old Kingdom", short = "OK", mapId = 619 },
    { id = 600, name = "Drak'Tharon Keep", short = "DTK", mapId = 600 },
    { id = 608, name = "Violet Hold", short = "VH", mapId = 608 },
    { id = 604, name = "Gundrak", short = "GD", mapId = 604 },
    { id = 599, name = "Halls of Stone", short = "HOS", mapId = 599 },
    { id = 602, name = "Halls of Lightning", short = "HOL", mapId = 602 },
    { id = 578, name = "The Oculus", short = "OCC", mapId = 578 },
    { id = 575, name = "Utgarde Pinnacle", short = "UP", mapId = 575 },
    { id = 595, name = "The Culling of Stratholme", short = "COS", mapId = 595 },
    { id = 650, name = "Trial of the Champion", short = "TOC", mapId = 650 },
    { id = 632, name = "The Forge of Souls", short = "FOS", mapId = 632 },
    { id = 658, name = "Pit of Saron", short = "POS", mapId = 658 },
    { id = 668, name = "Halls of Reflection", short = "HOR", mapId = 668 },
}

local function CopyDungeonRecord(source)
    return {
        id = source.id or source.mapId or source.map_id or 0,
        name = source.name or source.dungeon_name or "Unknown",
        short = source.short or source.shortName or source.short_name or "",
        timer = source.timer or source.timeLimit or source.baseTimer
            or source.base_timer or source.timer_seconds or 1800,
        bosses = source.bosses or source.boss_count or 0,
        difficulty = source.difficulty or source.difficulty_rating or 5,
        mapId = source.mapId or source.map_id or source.id or 0,
        artKey = source.artKey,
    }
end

local function LoadLocalDungeonFallbackList()
    if type(namespace.GetMythicPlusDungeonList) ~= "function" then
        return false
    end

    local rows = namespace.GetMythicPlusDungeonList()
    if type(rows) ~= "table" or #rows <= 0 then
        return false
    end

    for _, row in ipairs(rows) do
        table.insert(DUNGEON_LIST, CopyDungeonRecord(row))
    end

    return true
end

-- Initialize dungeon list with defaults
local function InitializeDungeonList()
    if dungeonListLoaded then return end

    if not LoadLocalDungeonFallbackList() then
        for _, d in ipairs(DEFAULT_DUNGEONS) do
            table.insert(DUNGEON_LIST, CopyDungeonRecord(d))
        end
    end

    dungeonListLoaded = true
end

-- Function to update dungeon list from server data
function GF:UpdateDungeonList(dungeonData)
    if not dungeonData or type(dungeonData) ~= "table" then 
        -- Use defaults if no data
        InitializeDungeonList()
        return 
    end
    
    wipe(DUNGEON_LIST)
    for _, d in ipairs(dungeonData) do
        local merged = d
        if type(namespace.ApplyMythicPlusDungeonDescriptor) == "function" then
            merged = namespace.ApplyMythicPlusDungeonDescriptor(d)
        end

        table.insert(DUNGEON_LIST, {
            id = merged.id or merged.mapId or merged.map_id
                or merged.dungeon_id or 0,
            name = merged.name or merged.dungeon_name or "Unknown",
            short = merged.short or merged.shortName
                or merged.short_name or "",
            timer = merged.timer or merged.timeLimit or merged.baseTimer
                or merged.base_timer or 1800,
            bosses = merged.bosses or merged.boss_count or 0,
            difficulty = merged.difficulty or merged.difficulty_rating or 5,
            mapId = merged.mapId or merged.map_id or merged.id or 0,
            artKey = merged.artKey,
        })
    end
    
    dungeonListLoaded = true

    -- Share the server list with the rest of the finder (Mythic+ portal seed,
    -- create dialog) and fill the portal if it is waiting for data.
    self.serverDungeonList = {}
    for _, d in ipairs(DUNGEON_LIST) do
        table.insert(self.serverDungeonList, d)
    end
    if self.TrySeedPendingMythicPortal then
        self:TrySeedPendingMythicPortal()
    end

    GF.Print("Dungeon list updated: " .. #DUNGEON_LIST .. " dungeons from server")
end

-- Name of a dungeon map: this list, then the queue catalog (nil: unknown).
function GF:DungeonName(mapId)
    for _, dungeon in ipairs(DUNGEON_LIST) do
        if tonumber(dungeon.mapId) == mapId then
            return dungeon.name
        end
    end
    local catalog = self.queueCatalog
    for _, dungeon in ipairs(catalog and catalog.dungeons or {}) do
        if tonumber(dungeon.mapId) == mapId then
            return dungeon.name
        end
    end
end

InitializeDungeonList()

-- =====================================================================
-- Applicant Management System (Leader View)
-- =====================================================================
-- This section handles viewing and managing applicants when you're a group leader.
-- Retail-like behavior: See applicant's Name, Class, Role, Item Level, Rating

-- Open applications for the player's own listings, oldest first; each one carries its listingId.
local pendingApplicants = {}
-- Own listings made in this session (after a /reload only their applicants name them).
local ownListings = {}

-- Without a listingId (servers up to December 2026 left it out) every application of that player goes.
local function RemoveApplicant(listingId, guid)
    for i = #pendingApplicants, 1, -1 do
        local app = pendingApplicants[i]
        if app.guid == guid and (listingId == nil or app.listingId == listingId) then
            table.remove(pendingApplicants, i)
        end
    end
end

local function RemoveListing(listingId)
    ownListings[listingId] = nil
    for i = #pendingApplicants, 1, -1 do
        if pendingApplicants[i].listingId == listingId then
            table.remove(pendingApplicants, i)
        end
    end
end

-- Class colors for display
local CLASS_COLORS = {
    ["WARRIOR"] = "C79C6E",
    ["PALADIN"] = "F58CBA",
    ["HUNTER"] = "ABD473",
    ["ROGUE"] = "FFF569",
    ["PRIEST"] = "FFFFFF",
    ["DEATHKNIGHT"] = "C41F3B",
    ["SHAMAN"] = "0070DE",
    ["MAGE"] = "69CCF0",
    ["WARLOCK"] = "9482C9",
    ["DRUID"] = "FF7D0A",
}

-- Class ID to class name mapping (server sends class as number)
local CLASS_ID_TO_NAME = {
    [1] = "WARRIOR",
    [2] = "PALADIN",
    [3] = "HUNTER",
    [4] = "ROGUE",
    [5] = "PRIEST",
    [6] = "DEATHKNIGHT",
    [7] = "SHAMAN",
    [8] = "MAGE",
    [9] = "WARLOCK",
    [11] = "DRUID",
}

-- Role text display
local ROLE_DISPLAY = {
    tank = "|TInterface\\LFGFrame\\UI-LFG-ICON-PORTRAITROLES:14:14:0:0:64:64:0:19:22:41|t Tank",
    healer = "|TInterface\\LFGFrame\\UI-LFG-ICON-PORTRAITROLES:14:14:0:0:64:64:20:39:1:20|t Healer",
    dps = "|TInterface\\LFGFrame\\UI-LFG-ICON-PORTRAITROLES:14:14:0:0:64:64:20:39:22:41|t DPS",
}

-- Called when the server sends a new application notification
function GF:OnNewApplication(data)
    if not data then return end
    
    local listingId = tonumber(data.listingId)
    if not listingId then return end

    -- Add applicant to pending list
    -- Convert class ID to name if server sends a number
    local className = data.playerClass or data.class or "WARRIOR"
    if type(className) == "number" then
        className = CLASS_ID_TO_NAME[className] or "WARRIOR"
    end
    
    local applicant = {
        listingId = listingId,
        guid = data.playerGuid or data.guid or "",
        name = data.playerName or data.name or "Unknown",
        class = className,
        role = data.role or "dps",
        itemLevel = tonumber(data.playerIlvl or data.itemLevel or data.ilvl) or 0,
        rating = tonumber(data.playerRating or data.rating or data.mplusRating) or 0,
        message = data.message or "",
        timestamp = time(),
        isFriend = data.isFriend or GF:IsPlayerFriend(data.playerName or data.name),
        isGuild = data.isGuild or GF:IsPlayerInGuild(data.playerName or data.name),
    }
    
    RemoveApplicant(listingId, applicant.guid)
    table.insert(pendingApplicants, applicant)
    
    -- Play sound to alert leader
    PlaySound("RaidWarning")
    
    -- Show notification
    local colorCode = CLASS_COLORS[applicant.class:upper()] or "FFFFFF"
    local roleDisplay = ROLE_DISPLAY[applicant.role] or applicant.role
    local extras = ""
    if applicant.isFriend then extras = extras .. " |cff00ccff[Friend]|r" end
    if applicant.isGuild then extras = extras .. " |cff44ff44[Guild]|r" end
    
    GF.Print(string.format(
        "|cffffff00New Applicant:|r |cff%s%s|r - %s (iLvl: %d, Rating: %d)%s",
        colorCode, applicant.name, roleDisplay, applicant.itemLevel, applicant.rating, extras
    ))
    
    self:ShowApplicantPanel()
end

-- Store listing ID when we create a group
function GF:OnListingCreated(data)
    if data and data.listingId then
        ownListings[tonumber(data.listingId) or data.listingId] = true
    end
end

-- Called when application status changes (applicant's perspective)
function GF:OnApplicationStatusChanged(data)
    if self.RefreshMyQueues then
        self:RefreshMyQueues()
    end
end

-- Called when group composition changes
function GF:OnGroupUpdated(data)
    if not data then return end

    local listingId = tonumber(data.listingId)
    local action = data.action or "updated"

    if data.playerGuid
        and (action == "accepted" or action == "declined" or action == "application_cancelled") then
        RemoveApplicant(listingId, data.playerGuid)
    end

    if action == "delisted" or action == "expired" or action == "ready" then
        if listingId then
            RemoveListing(listingId)
        end
        if not next(ownListings) and #pendingApplicants == 0 then
            self:HideApplicantPanel()
        end

        -- The list on screen still shows the listing that is gone.
        local kind = self.compactSelectedKind
        if kind == "mythic" or kind == "raid" or kind == "quest" or kind == "other" then
            self:SearchCustomCategory(kind)
        end
    end

    self:RefreshApplicantPanel()
end

-- Create the applicant management panel (floating frame for leaders)
function GF:CreateApplicantPanel()
    if self.ApplicantFrame then return end
    
    local frame = CreateFrame("Frame", "DCGroupFinderApplicants", UIParent)
    frame:SetSize(420, 300)
    frame:SetPoint("CENTER", UIParent, "CENTER", 250, 0)
    frame:SetFrameStrata("DIALOG")
    frame:SetFrameLevel(50)
    frame:SetMovable(true)
    frame:EnableMouse(true)
    frame:RegisterForDrag("LeftButton")
    frame:SetScript("OnDragStart", frame.StartMoving)
    frame:SetScript("OnDragStop", frame.StopMovingOrSizing)
    frame:SetClampedToScreen(true)
    frame:Hide()
    
    frame:SetBackdrop({
        bgFile = "Interface\\DialogFrame\\UI-DialogBox-Background",
        edgeFile = "Interface\\DialogFrame\\UI-DialogBox-Border",
        tile = true, tileSize = 32, edgeSize = 32,
        insets = { left = 11, right = 12, top = 12, bottom = 11 }
    })
    ApplyLeaderboardsStyle(frame)
    
    -- Title bar
    local titleBar = CreateFrame("Frame", nil, frame)
    titleBar:SetPoint("TOPLEFT", 0, 0)
    titleBar:SetPoint("TOPRIGHT", 0, 0)
    titleBar:SetHeight(26)
    titleBar.bg = titleBar:CreateTexture(nil, "BACKGROUND")
    titleBar.bg:SetAllPoints()
    titleBar.bg:SetTexture(0.15, 0.12, 0.08, 1)
    
    local title = titleBar:CreateFontString(nil, "OVERLAY", "GameFontNormalLarge")
    title:SetPoint("LEFT", 12, 0)
    title:SetText("|cffffd700Applicants|r")
    frame.title = title
    
    -- Close button
    local closeBtn = CreateFrame("Button", nil, titleBar, "UIPanelCloseButton")
    closeBtn:SetPoint("TOPRIGHT", 2, 2)
    closeBtn:SetScript("OnClick", function() frame:Hide() end)
    
    -- Applicant count
    local countText = titleBar:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    countText:SetPoint("RIGHT", closeBtn, "LEFT", -10, 0)
    countText:SetText("0 pending")
    frame.countText = countText
    
    -- Column headers
    local headerBar = CreateFrame("Frame", nil, frame)
    headerBar:SetPoint("TOPLEFT", titleBar, "BOTTOMLEFT", 0, -1)
    headerBar:SetPoint("TOPRIGHT", titleBar, "BOTTOMRIGHT", 0, -1)
    headerBar:SetHeight(20)
    headerBar.bg = headerBar:CreateTexture(nil, "BACKGROUND")
    headerBar.bg:SetAllPoints()
    headerBar.bg:SetTexture(0.1, 0.1, 0.12, 1)
    
    local headers = {
        { text = "NAME", x = 12 },
        { text = "ROLE", x = 120 },
        { text = "ILVL", x = 190 },
        { text = "RATING", x = 240 },
        { text = "ACTIONS", x = 310 },
    }
    for _, h in ipairs(headers) do
        local txt = headerBar:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
        txt:SetPoint("LEFT", h.x, 0)
        txt:SetText("|cff666666" .. h.text .. "|r")
    end
    
    -- Scroll frame for applicants
    local scrollFrame = CreateFrame("ScrollFrame", "DCApplicantScroll", frame, "UIPanelScrollFrameTemplate")
    scrollFrame:SetPoint("TOPLEFT", headerBar, "BOTTOMLEFT", 0, -2)
    scrollFrame:SetPoint("BOTTOMRIGHT", -24, 40)
    
    local scrollChild = CreateFrame("Frame", nil, scrollFrame)
    scrollChild:SetSize(380, 1)
    scrollFrame:SetScrollChild(scrollChild)
    frame.scrollChild = scrollChild
    
    -- Empty state
    local emptyText = frame:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    emptyText:SetPoint("CENTER", scrollFrame, "CENTER", 0, 10)
    emptyText:SetText("|cff666666No pending applicants|r")
    frame.emptyText = emptyText
    
    -- Bottom bar with actions
    local bottomBar = CreateFrame("Frame", nil, frame)
    bottomBar:SetPoint("BOTTOMLEFT", 0, 0)
    bottomBar:SetPoint("BOTTOMRIGHT", 0, 0)
    bottomBar:SetHeight(36)
    bottomBar.bg = bottomBar:CreateTexture(nil, "BACKGROUND")
    bottomBar.bg:SetAllPoints()
    bottomBar.bg:SetColorTexture(0.1, 0.1, 0.12, 1)
    
    -- Decline All button
    local declineAllBtn = CreateFrame("Button", nil, bottomBar, "UIPanelButtonTemplate")
    declineAllBtn:SetSize(100, 24)
    declineAllBtn:SetPoint("LEFT", 12, 0)
    declineAllBtn:SetText("Decline All")
    declineAllBtn:GetFontString():SetTextColor(1, 0.4, 0.4)
    declineAllBtn:SetScript("OnClick", function()
        GF:DeclineAllApplicants()
    end)
    
    -- Refresh button
    local refreshBtn = CreateFrame("Button", nil, bottomBar, "UIPanelButtonTemplate")
    refreshBtn:SetSize(80, 24)
    refreshBtn:SetPoint("RIGHT", -12, 0)
    refreshBtn:SetText("Refresh")
    refreshBtn:SetScript("OnClick", function()
        GF:RefreshApplicantPanel()
    end)
    
    self.ApplicantFrame = frame
end

-- Populate the applicant panel with current applicants
function GF:RefreshApplicantPanel()
    if not self.ApplicantFrame then
        self:CreateApplicantPanel()
    end
    
    local frame = self.ApplicantFrame
    local scrollChild = frame.scrollChild
    
    -- Clear existing rows (pooled: hide, don't destroy)
    frame.applicantRowPool = frame.applicantRowPool or {}
    for _, row in ipairs(frame.applicantRowPool) do
        row:Hide()
    end

    local applicants = pendingApplicants
    local severalListings = false
    for _, applicant in ipairs(applicants) do
        severalListings = severalListings or applicant.listingId ~= applicants[1].listingId
    end
    
    -- Update count
    frame.countText:SetText(#applicants .. " pending")
    
    -- Show/hide empty state
    if #applicants == 0 then
        frame.emptyText:Show()
        scrollChild:SetHeight(1)
        return
    end
    frame.emptyText:Hide()
    
    local yOffset = 0
    local rowHeight = 44
    
    for i, applicant in ipairs(applicants) do
        local row = frame.applicantRowPool[i]
        if not row then
            row = CreateFrame("Frame", nil, scrollChild)

            row.bg = row:CreateTexture(nil, "BACKGROUND")
            row.bg:SetAllPoints()

            -- Name with class color and markers
            row.nameText = row:CreateFontString(nil, "OVERLAY", "GameFontNormal")
            row.nameText:SetPoint("TOPLEFT", 10, -6)

            -- Class text (smaller, below name)
            row.classText = row:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
            row.classText:SetPoint("TOPLEFT", 10, -20)

            -- Role
            row.roleText = row:CreateFontString(nil, "OVERLAY", "GameFontNormal")
            row.roleText:SetPoint("LEFT", 120, 0)

            -- Item Level (color coded)
            row.ilvlText = row:CreateFontString(nil, "OVERLAY", "GameFontNormal")
            row.ilvlText:SetPoint("LEFT", 190, 0)

            -- M+ Rating (color coded)
            row.ratingText = row:CreateFontString(nil, "OVERLAY", "GameFontNormal")
            row.ratingText:SetPoint("LEFT", 240, 0)

            -- Accept button
            row.acceptBtn = CreateFrame("Button", nil, row, "UIPanelButtonTemplate")
            row.acceptBtn:SetSize(50, 20)
            row.acceptBtn:SetPoint("LEFT", 310, 5)
            row.acceptBtn:SetText("Invite")
            row.acceptBtn:GetFontString():SetTextColor(0.4, 1, 0.4)

            -- Decline button
            row.declineBtn = CreateFrame("Button", nil, row, "UIPanelButtonTemplate")
            row.declineBtn:SetSize(50, 20)
            row.declineBtn:SetPoint("LEFT", 310, -15)
            row.declineBtn:SetText("Decline")
            row.declineBtn:GetFontString():SetTextColor(1, 0.4, 0.4)

            -- Message indicator
            row.msgIcon = row:CreateFontString(nil, "OVERLAY", "GameFontNormal")
            row.msgIcon:SetPoint("LEFT", 95, 0)
            row.msgIcon:SetText("|TInterface\\Icons\\INV_Letter_15:12:12|t")

            frame.applicantRowPool[i] = row
        end

        row:SetParent(scrollChild)
        row:ClearAllPoints()
        row:SetSize(scrollChild:GetWidth() - 4, rowHeight - 2)
        row:SetPoint("TOPLEFT", 2, -yOffset)

        -- Alternating background
        if i % 2 == 0 then
            row.bg:SetColorTexture(0.08, 0.08, 0.10, 1)
        else
            row.bg:SetColorTexture(0.06, 0.06, 0.08, 1)
        end

        -- Friend/Guild highlight
        if applicant.isGuild then
            row.bg:SetColorTexture(0.05, 0.12, 0.05, 1)
        elseif applicant.isFriend then
            row.bg:SetColorTexture(0.05, 0.08, 0.12, 1)
        end

        local colorCode = CLASS_COLORS[applicant.class:upper()] or "FFFFFF"
        local markerStr = ""
        if applicant.isFriend then markerStr = markerStr .. " |cff00ccff(F)|r" end
        if applicant.isGuild then markerStr = markerStr .. " |cff44ff44(G)|r" end
        row.nameText:SetText("|cff" .. colorCode .. applicant.name .. "|r" .. markerStr)

        local className = applicant.class:sub(1,1):upper() .. applicant.class:sub(2):lower()
        if severalListings then
            className = className .. ", listing " .. applicant.listingId
        end
        row.classText:SetText("|cff888888" .. className .. "|r")

        row.roleText:SetText(ROLE_DISPLAY[applicant.role] or applicant.role)

        local ilvl = applicant.itemLevel or 0
        local ilvlColor = "ffffff"
        if ilvl >= 264 then ilvlColor = "a335ee" -- Epic (ICC level)
        elseif ilvl >= 245 then ilvlColor = "0070dd" -- Rare+
        elseif ilvl >= 219 then ilvlColor = "1eff00" -- Uncommon
        else ilvlColor = "888888" end
        row.ilvlText:SetText("|cff" .. ilvlColor .. ilvl .. "|r")

        local rating = applicant.rating or 0
        local ratingColor = "ffffff"
        if rating >= 3000 then ratingColor = "ff8000" -- Orange (very high)
        elseif rating >= 2500 then ratingColor = "a335ee" -- Purple
        elseif rating >= 2000 then ratingColor = "0070dd" -- Blue
        elseif rating >= 1500 then ratingColor = "1eff00" -- Green
        elseif rating >= 1000 then ratingColor = "ffff00" -- Yellow
        else ratingColor = "888888" end
        row.ratingText:SetText("|cff" .. ratingColor .. rating .. "|r")

        row.acceptBtn:SetScript("OnClick", function()
            GF:AcceptApplicant(applicant.listingId, applicant.guid, applicant.name)
        end)

        row.declineBtn:SetScript("OnClick", function()
            GF:DeclineApplicant(applicant.listingId, applicant.guid, applicant.name)
        end)

        -- Message tooltip on hover
        if applicant.message and applicant.message ~= "" then
            row:EnableMouse(true)
            row:SetScript("OnEnter", function(self)
                GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
                GameTooltip:AddLine("Applicant Message:", 1, 0.82, 0)
                GameTooltip:AddLine(GF.EscapeText(applicant.message), 1, 1, 1, true)
                GameTooltip:AddLine(" ")
                GameTooltip:AddLine("Applied: " .. date("%H:%M:%S", applicant.timestamp), 0.6, 0.6, 0.6)
                GameTooltip:Show()
            end)
            row:SetScript("OnLeave", function() GameTooltip:Hide() end)
            row.msgIcon:Show()
        else
            row:EnableMouse(false)
            row:SetScript("OnEnter", nil)
            row:SetScript("OnLeave", nil)
            row.msgIcon:Hide()
        end

        row:Show()

        yOffset = yOffset + rowHeight
    end

    scrollChild:SetHeight(math.max(yOffset, 1))
end

-- Show the applicant panel
function GF:ShowApplicantPanel()
    if not self.ApplicantFrame then
        self:CreateApplicantPanel()
    end
    self:RefreshApplicantPanel()
    self.ApplicantFrame:Show()
end

-- Hide the applicant panel
function GF:HideApplicantPanel()
    if self.ApplicantFrame then
        self.ApplicantFrame:Hide()
    end
end

-- Accept an applicant. The server puts them into the party itself; its "accepted" reply takes the row away
-- (OnGroupUpdated), so a refused one stays in the list.
function GF:AcceptApplicant(listingId, applicantGuid, applicantName)
    GF.Print("Inviting " .. applicantName .. "...")

    local DC = rawget(_G, "DCAddonProtocol")
    if DC and DC.GroupFinder then
        DC.GroupFinder.AcceptApplicant(listingId, applicantGuid)
    end
end

-- Decline an applicant
function GF:DeclineApplicant(listingId, applicantGuid, applicantName)
    GF.Print("Declining " .. applicantName .. "...")

    local DC = rawget(_G, "DCAddonProtocol")
    if DC and DC.GroupFinder then
        DC.GroupFinder.DeclineApplicant(listingId, applicantGuid)
    end

    RemoveApplicant(listingId, applicantGuid)
    self:RefreshApplicantPanel()
end

-- Decline all applicants
function GF:DeclineAllApplicants()
    local DC = rawget(_G, "DCAddonProtocol")
    for _, app in ipairs(pendingApplicants) do
        if DC and DC.GroupFinder then
            DC.GroupFinder.DeclineApplicant(app.listingId, app.guid)
        end
    end

    pendingApplicants = {}
    self:RefreshApplicantPanel()
end

-- Slash command to open or hide the applicant panel
SLASH_DCAPPLICANTS1 = "/dcapplicants"
SlashCmdList["DCAPPLICANTS"] = function(msg)
    if msg == "hide" then
        GF:HideApplicantPanel()
    else
        GF:ShowApplicantPanel()
    end
end

GF.Print("Dungeon list and applicant module loaded")
