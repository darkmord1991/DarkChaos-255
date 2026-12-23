--[[
    DC-Welcome: Seasons Module
    ===========================
    
    Seasonal reward tracking, progress display, and reward notifications.
    
    Previously: Stand-alone DC-Seasons addon
    Now integrated into: DC-Welcome
    
    Features:
    - Reward popup notifications (tokens, essence)
    - Progress tracker (compact HUD widget)
    - Weekly stats tracking
    - DCAddonProtocol integration for server communication
    
    Author: DarkChaos-255
    Date: December 2025
]]

DCWelcome = DCWelcome or {}
DCWelcome.Seasons = DCWelcome.Seasons or {}

-------------------------------------------------------------------------------
-- Settings
-------------------------------------------------------------------------------

local function GetSettings()
    DCWelcomeDB = DCWelcomeDB or {}
    DCWelcomeDB.seasons = DCWelcomeDB.seasons or {
        autoShowTracker = false,
        enableSounds = true
    }
    return DCWelcomeDB.seasons
end

local function GetSetting(key)
    return GetSettings()[key]
end

local function SetSetting(key, value)
    GetSettings()[key] = value
end

-- Configuration
local Config = {
    FRAME_WIDTH = 300,
    FRAME_HEIGHT = 150,
    FADE_DURATION = 3.0,
    SLIDE_DURATION = 0.5
}

-- Frame references
local Frames = {
    rewardPopup = nil,
    progressTracker = nil
}

-- Data cache
local Data = {
    seasonNumber = nil,
    seasonName = nil,
    tokenItemId = 0,
    essenceItemId = 0,
    tokens = 0,              -- in the bags now
    essence = 0,
    totalTokens = 0,         -- earned this season
    totalEssence = 0,
    weeklyTokens = 0,
    weeklyEssence = 0,
    weeklyTokenCap = 1000,
    weeklyEssenceCap = 1000,
    quests = 0,
    worldBosses = 0,
    dungeonBosses = 0,
    chests = {},             -- Unclaimed weekly chests from SMSG_REWARDS (0x11)
    _chestsLoaded = false,
    _chestReminderShown = false,
    _claimingChestId = nil,
    _loaded = false,
    _showWeeklyView = true,  -- Toggle between weekly and total view
}

-- Export data
DCWelcome.Seasons.Data = Data
DCWelcome.Seasons.GetSetting = GetSetting
DCWelcome.Seasons.SetSetting = SetSetting

-- Get token and essence info from DCAddonProtocol if available
local function GetTokenInfo()
    local DCProtocol = rawget(_G, "DCAddonProtocol")
    local tokenID = 0
    local essenceID = 0

    if DCProtocol then
        tokenID = tonumber(DCProtocol.TOKEN_ITEM_ID) or 0
        essenceID = tonumber(DCProtocol.ESSENCE_ITEM_ID) or 0
    end

    tokenID = tonumber(Data.tokenItemId) or tokenID
    essenceID = tonumber(Data.essenceItemId) or essenceID

    if DCProtocol then
        return {
            tokenID = tokenID,
            essenceID = essenceID,
            getTokenIcon = function()
                return DCProtocol:GetTokenIcon(tokenID) or "Interface\\Icons\\INV_Misc_Token_ArgentDawn"
            end,
            getEssenceIcon = function()
                return DCProtocol:GetTokenIcon(essenceID) or "Interface\\Icons\\INV_Misc_Herb_Manathistle"
            end,
            formatToken = function(count)
                return DCProtocol:FormatTokenDisplay(tokenID, count) or ("|cffffd700" .. count .. " Tokens|r")
            end,
            formatEssence = function(count)
                return DCProtocol:FormatTokenDisplay(essenceID, count) or ("|cff0070dd" .. count .. " Essence|r")
            end,
        }
    else
        return {
            tokenID = tokenID,
            essenceID = essenceID,
            getTokenIcon = function() return "Interface\\Icons\\INV_Misc_Token_ArgentDawn" end,
            getEssenceIcon = function() return "Interface\\Icons\\INV_Misc_Herb_Manathistle" end,
            formatToken = function(count) return "|cffffd700" .. count .. " Tokens|r" end,
            formatEssence = function(count) return "|cff0070dd" .. count .. " Essence|r" end,
        }
    end
end

-- Convenience getter for other addons/scripts
function DCWelcome.Seasons:GetWeeklyTokens()
    return Data.weeklyTokens or 0
end

function DCWelcome.Seasons:GetInventoryTokens()
    return Data.tokens or 0
end

function DCWelcome.Seasons:GetTokenInfo()
    return GetTokenInfo()
end

-------------------------------------------------------------------------------
-- Utility
-------------------------------------------------------------------------------

local function ScheduleAfter(delay, callback)
    if type(callback) ~= "function" or (delay or 0) < 0 then return end
    local ticker = CreateFrame("Frame")
    ticker.elapsed = 0
    ticker:SetScript("OnUpdate", function(self, elapsed)
        self.elapsed = self.elapsed + elapsed
        if self.elapsed >= delay then
            self:SetScript("OnUpdate", nil)
            pcall(callback)
        end
    end)
end

-------------------------------------------------------------------------------
-- Reward Popup Frame
-------------------------------------------------------------------------------

function DCWelcome.Seasons:CreateRewardPopup()
    if Frames.rewardPopup then
        return Frames.rewardPopup
    end
    
    local tokenInfo = GetTokenInfo()
    
    local frame = CreateFrame("Frame", "DCWelcome_SeasonRewardPopup", UIParent)
    frame:SetSize(Config.FRAME_WIDTH, Config.FRAME_HEIGHT)
    frame:SetPoint("TOP", UIParent, "TOP", 0, -200)
    frame:SetFrameStrata("HIGH")
    frame:SetAlpha(0)
    frame:Hide()
    
    -- Background
    local bg = frame:CreateTexture(nil, "BACKGROUND")
    bg:SetAllPoints()
    bg:SetTexture(0, 0, 0, 0.8)
    
    -- Border
    local border = frame:CreateTexture(nil, "BORDER")
    border:SetAllPoints()
    border:SetTexture("Interface\\DialogFrame\\UI-DialogBox-Border")
    border:SetTexCoord(0.3, 0.7, 0.3, 0.7)
    
    -- Title
    local title = frame:CreateFontString(nil, "OVERLAY", "GameFontNormalLarge")
    title:SetPoint("TOP", frame, "TOP", 0, -10)
    title:SetText("|cff00ff00Seasonal Reward!|r")
    frame.title = title
    
    -- Token icon and amount
    local tokenIcon = frame:CreateTexture(nil, "OVERLAY")
    tokenIcon:SetSize(32, 32)
    tokenIcon:SetPoint("LEFT", frame, "LEFT", 20, 10)
    tokenIcon:SetTexture(tokenInfo.getTokenIcon())
    frame.tokenIcon = tokenIcon
    
    local tokenText = frame:CreateFontString(nil, "OVERLAY", "GameFontHighlightLarge")
    tokenText:SetPoint("LEFT", tokenIcon, "RIGHT", 10, 0)
    tokenText:SetText("|cffffd700+0 Tokens|r")
    frame.tokenText = tokenText
    
    -- Essence icon and amount
    local essenceIcon = frame:CreateTexture(nil, "OVERLAY")
    essenceIcon:SetSize(32, 32)
    essenceIcon:SetPoint("LEFT", frame, "LEFT", 20, -25)
    essenceIcon:SetTexture(tokenInfo.getEssenceIcon())
    frame.essenceIcon = essenceIcon
    
    local essenceText = frame:CreateFontString(nil, "OVERLAY", "GameFontHighlightLarge")
    essenceText:SetPoint("LEFT", essenceIcon, "RIGHT", 10, 0)
    essenceText:SetText("|cff00ffff+0 Essence|r")
    frame.essenceText = essenceText
    
    -- Source label
    local sourceText = frame:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    sourceText:SetPoint("BOTTOM", frame, "BOTTOM", 0, 15)
    sourceText:SetText("From: Unknown")
    frame.sourceText = sourceText
    
    Frames.rewardPopup = frame
    return frame
end

function DCWelcome.Seasons:ShowRewardPopup(tokens, essence, source)
    local frame = self:CreateRewardPopup()
    
    if tokens > 0 then
        frame.tokenText:SetText(string.format("|cffffd700+%d Tokens|r", tokens))
        frame.tokenIcon:Show()
    else
        frame.tokenText:SetText("")
        frame.tokenIcon:Hide()
    end
    
    if essence > 0 then
        frame.essenceText:SetText(string.format("|cff00ffff+%d Essence|r", essence))
        frame.essenceIcon:Show()
    else
        frame.essenceText:SetText("")
        frame.essenceIcon:Hide()
    end
    
    frame.sourceText:SetText("From: " .. (source or "Unknown"))
    
    frame:Show()
    UIFrameFadeIn(frame, Config.SLIDE_DURATION, 0, 1)

    -- A newer reward reuses the frame; the timers of the older one must not hide it.
    local showing = (frame.showing or 0) + 1
    frame.showing = showing
    ScheduleAfter(Config.FADE_DURATION + Config.SLIDE_DURATION, function()
        if frame.showing ~= showing then
            return
        end
        UIFrameFadeOut(frame, Config.SLIDE_DURATION, 1, 0)
        ScheduleAfter(Config.SLIDE_DURATION, function()
            if frame.showing == showing then
                frame:Hide()
            end
        end)
    end)
    
    if GetSetting("enableSounds") then
        PlaySound("LOOTWINDOWCOINSOUND")
    end
end

-------------------------------------------------------------------------------
-- Progress Tracker Frame
-------------------------------------------------------------------------------

function DCWelcome.Seasons:CreateProgressTracker()
    if Frames.progressTracker then
        return Frames.progressTracker
    end
    
    local frame = CreateFrame("Frame", "DCWelcome_SeasonTracker", UIParent)
    frame:SetSize(250, 140)
    frame:SetPoint("TOPRIGHT", UIParent, "TOPRIGHT", -10, -150)
    frame:SetFrameStrata("MEDIUM")
    frame:SetMovable(true)
    frame:EnableMouse(true)
    frame:RegisterForDrag("LeftButton")
    frame:SetScript("OnDragStart", frame.StartMoving)
    frame:SetScript("OnDragStop", frame.StopMovingOrSizing)

    local BG_FELLEATHER = "Interface\\DC\\Shared\\FelLeather_512.tga"
    local BG_TINT_ALPHA = 0.60
    
    -- Background
    local bg = frame:CreateTexture(nil, "BACKGROUND", nil, -8)
    bg:SetAllPoints()
    bg:SetTexture(BG_FELLEATHER)

    local bgTint = frame:CreateTexture(nil, "BACKGROUND", nil, -7)
    bgTint:SetAllPoints(bg)
    bgTint:SetTexture(0, 0, 0, BG_TINT_ALPHA)

    local border = CreateFrame("Frame", nil, frame)
    border:SetAllPoints()
    border:SetBackdrop({
        edgeFile = "Interface\\DialogFrame\\UI-DialogBox-Border",
        edgeSize = 32,
        insets = { left = 11, right = 12, top = 12, bottom = 11 }
    })
    
    -- Season Title
    local seasonTitle = frame:CreateFontString(nil, "OVERLAY", "GameFontNormalLarge")
    seasonTitle:SetPoint("TOP", frame, "TOP", 0, -5)
    seasonTitle:SetText("|cffFFD700Season 1|r")
    frame.seasonTitle = seasonTitle
    
    -- Season Name subtitle
    local seasonName = frame:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    seasonName:SetPoint("TOP", seasonTitle, "BOTTOM", 0, -2)
    seasonName:SetText("|cff00ff00Season of Discovery|r")
    frame.seasonName = seasonName
    
    -- Token progress bar
    local tokenBar = CreateFrame("StatusBar", nil, frame)
    tokenBar:SetSize(220, 18)
    tokenBar:SetPoint("TOP", seasonName, "BOTTOM", 0, -8)
    tokenBar:SetStatusBarTexture("Interface\\TargetingFrame\\UI-StatusBar")
    tokenBar:SetStatusBarColor(1, 0.82, 0)
    tokenBar:SetMinMaxValues(0, 1)
    tokenBar:SetValue(0)
    frame.tokenBar = tokenBar
    
    local tokenBarBG = tokenBar:CreateTexture(nil, "BACKGROUND")
    tokenBarBG:SetAllPoints()
    tokenBarBG:SetTexture("Interface\\TargetingFrame\\UI-StatusBar")
    tokenBarBG:SetVertexColor(0.2, 0.2, 0.2)
    
    local tokenBarText = tokenBar:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    tokenBarText:SetPoint("CENTER", tokenBar, "CENTER")
    tokenBarText:SetText("0 / 5000 Tokens")
    frame.tokenBarText = tokenBarText
    
    -- Make token bar clickable to toggle between weekly and total view
    tokenBar:EnableMouse(true)
    tokenBar:SetScript("OnMouseDown", function(self)
        Data._showWeeklyView = not Data._showWeeklyView
        DCWelcome.Seasons:UpdateProgressTracker()
        if Data._showWeeklyView then
            print("|cffFFD700[Seasons]|r Switched to |cffFFD700Weekly|r view")
        else
            print("|cffFFD700[Seasons]|r Switched to |cffffd700Total|r view - Total Tokens: " .. (Data.totalTokens or 0))
        end
    end)
    tokenBar:SetScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_TOP")
        GameTooltip:AddLine("Token Progress", 1, 0.82, 0)
        if Data._showWeeklyView then
            GameTooltip:AddLine("Weekly: " .. (Data.weeklyTokens or 0) .. " / " .. (Data.weeklyTokenCap or 1000), 0.7, 0.7, 0.7)
            GameTooltip:AddLine("Total Collected: " .. (Data.totalTokens or 0), 0.5, 0.5, 0.5)
        else
            GameTooltip:AddLine("Total Collected: " .. (Data.totalTokens or 0), 0.7, 0.7, 0.7)
            GameTooltip:AddLine("Weekly: " .. (Data.weeklyTokens or 0) .. " / " .. (Data.weeklyTokenCap or 1000), 0.5, 0.5, 0.5)
        end
        GameTooltip:AddLine("Click to toggle view", 0.5, 1, 0.5)
        GameTooltip:Show()
    end)
    tokenBar:SetScript("OnLeave", function(self) GameTooltip:Hide() end)
    
    -- Essence progress bar
    local essenceBar = CreateFrame("StatusBar", nil, frame)
    essenceBar:SetSize(220, 18)
    essenceBar:SetPoint("TOP", tokenBar, "BOTTOM", 0, -5)
    essenceBar:SetStatusBarTexture("Interface\\TargetingFrame\\UI-StatusBar")
    essenceBar:SetStatusBarColor(0, 1, 1)
    essenceBar:SetMinMaxValues(0, 1)
    essenceBar:SetValue(0)
    frame.essenceBar = essenceBar
    
    local essenceBarBG = essenceBar:CreateTexture(nil, "BACKGROUND")
    essenceBarBG:SetAllPoints()
    essenceBarBG:SetTexture("Interface\\TargetingFrame\\UI-StatusBar")
    essenceBarBG:SetVertexColor(0.2, 0.2, 0.2)
    
    local essenceBarText = essenceBar:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    essenceBarText:SetPoint("CENTER", essenceBar, "CENTER")
    essenceBarText:SetText("0 / 2500 Essence")
    frame.essenceBarText = essenceBarText
    
    -- Make essence bar clickable to toggle between weekly and total view
    essenceBar:EnableMouse(true)
    essenceBar:SetScript("OnMouseDown", function(self)
        Data._showWeeklyView = not Data._showWeeklyView
        DCWelcome.Seasons:UpdateProgressTracker()
        if Data._showWeeklyView then
            print("|cffFFD700[Seasons]|r Switched to |cffFFD700Weekly|r view")
        else
            print("|cffFFD700[Seasons]|r Switched to |cff00ffff|cff00ffffTotal|r view - Total Essence: " .. (Data.totalEssence or 0))
        end
    end)
    essenceBar:SetScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_TOP")
        GameTooltip:AddLine("Essence Progress", 0, 1, 1)
        if Data._showWeeklyView then
            GameTooltip:AddLine("Weekly: " .. (Data.weeklyEssence or 0) .. " / " .. (Data.weeklyEssenceCap or 1000), 0.7, 0.7, 0.7)
            GameTooltip:AddLine("Total Collected: " .. (Data.totalEssence or 0), 0.5, 0.5, 0.5)
        else
            GameTooltip:AddLine("Total Collected: " .. (Data.totalEssence or 0), 0.7, 0.7, 0.7)
            GameTooltip:AddLine("Weekly: " .. (Data.weeklyEssence or 0) .. " / " .. (Data.weeklyEssenceCap or 1000), 0.5, 0.5, 0.5)
        end
        GameTooltip:AddLine("Click to toggle view", 0.5, 1, 0.5)
        GameTooltip:Show()
    end)
    essenceBar:SetScript("OnLeave", function(self) GameTooltip:Hide() end)
    
    -- Stats text
    local statsText = frame:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    statsText:SetPoint("TOP", essenceBar, "BOTTOM", 0, -5)
    statsText:SetText("Quests: 0 | Bosses: 0")
    frame.statsText = statsText

    -- Weekly chest: what last week's chest holds, and the claim button.
    local chestText = frame:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    chestText:SetPoint("TOPLEFT", frame, "TOPLEFT", 18, -110)
    chestText:SetPoint("RIGHT", frame, "RIGHT", -84, 0)
    chestText:SetJustifyH("LEFT")
    chestText:SetText("Weekly chest: none")
    frame.chestText = chestText

    local claimBtn = CreateFrame("Button", "DCWelcome_SeasonChestClaimButton", frame, "UIPanelButtonTemplate")
    claimBtn:SetSize(64, 20)
    claimBtn:SetPoint("TOPRIGHT", frame, "TOPRIGHT", -16, -106)
    claimBtn:SetText("Claim")
    claimBtn:SetScript("OnClick", function()
        DCWelcome.Seasons:ClaimChests()
    end)
    claimBtn:Disable()
    frame.claimButton = claimBtn
    
    -- Close button
    local closeBtn = CreateFrame("Button", nil, frame, "UIPanelCloseButton")
    closeBtn:SetPoint("TOPRIGHT", frame, "TOPRIGHT", 2, 2)
    closeBtn:SetScript("OnClick", function() frame:Hide() end)
    
    frame:Hide()
    Frames.progressTracker = frame
    return frame
end

function DCWelcome.Seasons:UpdateProgressTracker()
    local frame = Frames.progressTracker
    if not frame then return end
    
    if not Data._loaded then
        if frame.seasonTitle then
            frame.seasonTitle:SetText("|cffFFD700Season...|r")
        end
        if frame.seasonName then
            frame.seasonName:SetText("|cff888888Loading...|r")
        end
        frame.tokenBar:SetValue(0)
        frame.tokenBarText:SetText("Loading...")
        frame.essenceBar:SetValue(0)
        frame.essenceBarText:SetText("Loading...")
        frame.statsText:SetText("Waiting for server data...")
        return
    end
    
    if frame.seasonTitle then
        frame.seasonTitle:SetText(string.format("|cffFFD700Season %d|r", Data.seasonNumber or 1))
    end
    if frame.seasonName then
        frame.seasonName:SetText(string.format("|cff00ff00%s|r", Data.seasonName or ""))
    end
    
    -- Display bars in toggled view (weekly or total)
    if Data._showWeeklyView then
        -- Weekly view
        local tokenPercent = Data.weeklyTokens / math.max(Data.weeklyTokenCap, 1)
        frame.tokenBar:SetValue(math.min(tokenPercent, 1))
        frame.tokenBarText:SetText(string.format("%d / %d Tokens (Weekly)", Data.weeklyTokens, Data.weeklyTokenCap))
        
        local essencePercent = Data.weeklyEssence / math.max(Data.weeklyEssenceCap, 1)
        frame.essenceBar:SetValue(math.min(essencePercent, 1))
        frame.essenceBarText:SetText(string.format("%d / %d Essence (Weekly)", Data.weeklyEssence, Data.weeklyEssenceCap))
    else
        -- Total collected view (use totalCap as reference, typically much higher)
        local totalCap = math.max(Data.weeklyTokenCap * 10, 10000)  -- Assume total cap is 10x weekly cap
        local tokenPercent = (Data.totalTokens or 0) / totalCap
        frame.tokenBar:SetValue(math.min(tokenPercent, 1))
        frame.tokenBarText:SetText(string.format("%d Total Tokens Collected", Data.totalTokens or 0))
        
        local totalEssenceCap = math.max(Data.weeklyEssenceCap * 10, 10000)
        local essencePercent = (Data.totalEssence or 0) / totalEssenceCap
        frame.essenceBar:SetValue(math.min(essencePercent, 1))
        frame.essenceBarText:SetText(string.format("%d Total Essence Collected", Data.totalEssence or 0))
    end
    
    frame.statsText:SetText(string.format("Quests: %d | Bosses: %d", Data.quests, Data.worldBosses + Data.dungeonBosses))

    DCWelcome.Seasons:UpdateChestLine()
end

-------------------------------------------------------------------------------
-- Weekly Chest
-------------------------------------------------------------------------------

-- Sum of every unclaimed chest (normally one: last week's).
local function GetChestTotals()
    local tokens, essence = 0, 0
    for _, chest in ipairs(Data.chests) do
        tokens = tokens + (tonumber(chest.tokens) or 0)
        essence = essence + (tonumber(chest.essence) or 0)
    end
    return tokens, essence
end

function DCWelcome.Seasons:GetPendingChests()
    return Data.chests
end

function DCWelcome.Seasons:UpdateChestLine()
    local frame = Frames.progressTracker
    if not frame or not frame.chestText then return end

    local count = #Data.chests
    if count == 0 then
        frame.chestText:SetText("|cff888888Weekly chest: none|r")
        frame.claimButton:Disable()
        return
    end

    local tokens, essence = GetChestTotals()
    local label = count > 1 and string.format("%d weekly chests", count) or "Weekly chest"
    frame.chestText:SetText(string.format("|cff00ff00%s:|r %d tokens, %d essence", label, tokens, essence))
    if Data._claimingChestId then
        frame.claimButton:Disable()
    else
        frame.claimButton:Enable()
    end
end

-- Claims the first unclaimed chest; the claim result claims the next one.
function DCWelcome.Seasons:ClaimChests()
    if Data._claimingChestId then return end

    local chest = Data.chests[1]
    if not chest then
        print("|cff00ff00[Seasons]|r You have no weekly chest to claim.")
        return
    end

    if not DCWelcome.Seasons.ClaimReward then
        print("|cffff0000[Seasons]|r Not connected to the server; try again in a moment.")
        return
    end

    Data._claimingChestId = tonumber(chest.id)
    DCWelcome.Seasons:UpdateChestLine()
    DCWelcome.Seasons.ClaimReward(Data._claimingChestId)
end

function DCWelcome.Seasons:ToggleProgressTracker()
    local frame = self:CreateProgressTracker()
    if frame:IsShown() then
        frame:Hide()
    else
        frame:Show()
        self:UpdateProgressTracker()
    end
end

-------------------------------------------------------------------------------
-- DCAddonProtocol Handlers
-------------------------------------------------------------------------------

local function RegisterHandlers()
    if DCWelcome and type(DCWelcome.IsCommunicationEnabled) == "function" then
        if not DCWelcome:IsCommunicationEnabled() then
            -- Communication disabled in DC-Welcome settings.
            return
        end
    elseif type(DCWelcomeDB) == "table" and DCWelcomeDB.enableCommunication == false then
        return
    end

    local DC = rawget(_G, "DCAddonProtocol")
    if not DC then
        ScheduleAfter(1, RegisterHandlers)
        return
    end
    
    -- SMSG_CURRENT_SEASON (0x10)
    DC:RegisterHandler("SEAS", 0x10, function(data)
        if type(data) == "table" then
            Data.seasonNumber = data.seasonId or data.id or 1
            Data.seasonName = data.name or data.seasonName or "Unknown Season"
            Data.tokenItemId = tonumber(data.tokenId or data.tokenID) or Data.tokenItemId
            Data.essenceItemId = tonumber(data.essenceId or data.essenceID) or Data.essenceItemId
            Data.startTime = data.startTime
            Data.endTime = data.endTime
            Data.daysRemaining = data.daysRemaining
            if data.tokenCap then Data.weeklyTokenCap = data.tokenCap end
            if data.essenceCap then Data.weeklyEssenceCap = data.essenceCap end

            local central = rawget(_G, "DCAddonProtocol")
            if central then
                if Data.tokenItemId and Data.tokenItemId > 0 then
                    central.TOKEN_ITEM_ID = Data.tokenItemId
                end
                if Data.essenceItemId and Data.essenceItemId > 0 then
                    central.ESSENCE_ITEM_ID = Data.essenceItemId
                end
            end
        end
        Data._loaded = true
        DCWelcome.Seasons:UpdateProgressTracker()
    end)
    
    -- SMSG_PROGRESS (0x12)
    DC:RegisterHandler("SEAS", 0x12, function(data)
        if type(data) == "table" then
            Data.seasonNumber = data.seasonId or Data.seasonNumber or 1
            Data.seasonLevel = data.level or data.seasonLevel or 1
            Data.tokenItemId = tonumber(data.tokenId or data.tokenID) or Data.tokenItemId
            Data.essenceItemId = tonumber(data.essenceId or data.essenceID) or Data.essenceItemId
            
            -- Current token/essence counts (actual inventory items)
            Data.tokens = data.tokens or 0
            Data.essence = data.essence or 0
            Data.totalTokens = data.totalTokens or 0
            Data.totalEssence = data.totalEssence or 0
            
            -- Weekly progress tracking
            Data.weeklyTokens = data.weeklyTokens or data.tokens or 0
            Data.weeklyEssence = data.weeklyEssence or data.essence or 0
            Data.weeklyTokenCap = data.tokenCap or data.xpToNextLevel or 1000
            Data.weeklyEssenceCap = data.essenceCap or 1000
            
            -- Activity tracking
            Data.totalPoints = data.totalPoints or 0
            Data.rank = data.rank
            Data.tier = data.tier
            Data.quests = data.quests or 0
            Data.worldBosses = data.worldBosses or 0
            Data.dungeonBosses = data.dungeonBosses or data.bosses or 0

            local central = rawget(_G, "DCAddonProtocol")
            if central then
                if Data.tokenItemId and Data.tokenItemId > 0 then
                    central.TOKEN_ITEM_ID = Data.tokenItemId
                end
                if Data.essenceItemId and Data.essenceItemId > 0 then
                    central.ESSENCE_ITEM_ID = Data.essenceItemId
                end
                if type(central.SetServerCurrencyBalance) == "function" then
                    central:SetServerCurrencyBalance(Data.tokens or 0, Data.essence or 0)
                end
            end
        end
        Data._loaded = true
        DCWelcome.Seasons:UpdateProgressTracker()
    end)
    
    -- SMSG_REWARDS (0x11): unclaimed weekly chests for this season
    DC:RegisterHandler("SEAS", 0x11, function(data)
        Data.chests = {}
        if type(data) == "table" and type(data.rewards) == "table" then
            for _, reward in ipairs(data.rewards) do
                if type(reward) == "table" and tonumber(reward.id) then
                    table.insert(Data.chests, {
                        id = tonumber(reward.id),
                        tokens = tonumber(reward.tokens) or 0,
                        essence = tonumber(reward.essence) or 0,
                        slotsUnlocked = tonumber(reward.slotsUnlocked) or 0,
                        weekTimestamp = tonumber(reward.weekTimestamp) or 0,
                    })
                end
            end
        end
        Data._chestsLoaded = true

        if #Data.chests > 0 and not Data._chestReminderShown then
            Data._chestReminderShown = true
            local tokens, essence = GetChestTotals()
            print(string.format("|cff00ff00[Seasons]|r Your weekly chest holds |cffffd700%d tokens|r and "
                .. "|cff00ffff%d essence|r. Type |cffffcc00/seasonal claim|r to claim it.", tokens, essence))
        end

        DCWelcome.Seasons:UpdateChestLine()
    end)

    -- SMSG_REWARD_CLAIMED (0x13): result 0 = claimed (the server also says
    -- what it paid in chat), 1 = already claimed, other = failed.
    DC:RegisterHandler("SEAS", 0x13, function(data)
        local result = type(data) == "table" and tonumber(data.result) or 4
        local rewardId = type(data) == "table" and tonumber(data.rewardId) or nil
        local wasClaiming = Data._claimingChestId
        Data._claimingChestId = nil

        if result == 0 or result == 1 then
            for i = #Data.chests, 1, -1 do
                if Data.chests[i].id == rewardId then
                    table.remove(Data.chests, i)
                end
            end
        else
            print("|cffff0000[Seasons]|r The weekly chest could not be claimed. Please try again.")
        end

        DCWelcome.Seasons:UpdateChestLine()

        -- Claim the next chest, if this was a claim of ours that went through.
        if wasClaiming and (result == 0 or result == 1) and #Data.chests > 0 then
            DCWelcome.Seasons:ClaimChests()
        elseif DCWelcome.Seasons.RequestSeasonData then
            DCWelcome.Seasons.RequestSeasonData()
        end
    end)

    -- SMSG_REWARD_EARNED (0x17)
    DC:RegisterHandler("SEAS", 0x17, function(data)
        local tokens, essence, source
        
        if type(data) == "table" then
            tokens = data.tokens or 0
            essence = data.essence or 0
            source = data.source or data.reason or "Unknown"
        end
        
        if tokens > 0 or essence > 0 then
            DCWelcome.Seasons:ShowRewardPopup(tokens, essence, source)
            Data.weeklyTokens = (Data.weeklyTokens or 0) + tokens
            Data.weeklyEssence = (Data.weeklyEssence or 0) + essence
            DCWelcome.Seasons:UpdateProgressTracker()
        end
    end)
    
    -- Request functions
    DCWelcome.Seasons.RequestSeasonData = function()
        if DC and (not (type(DCWelcomeDB) == "table" and DCWelcomeDB.enableCommunication == false)) then
            DC:Request("SEAS", 0x01, {})
            DC:Request("SEAS", 0x03, {})
            DC:Request("SEAS", 0x02, {})  -- unclaimed weekly chests
        end
    end
    
    DCWelcome.Seasons.RequestRewards = function()
        if DC and (not (type(DCWelcomeDB) == "table" and DCWelcomeDB.enableCommunication == false)) then
            DC:Request("SEAS", 0x02, {})
        end
    end
    
    DCWelcome.Seasons.ClaimReward = function(rewardId)
        if DC and (not (type(DCWelcomeDB) == "table" and DCWelcomeDB.enableCommunication == false)) then
            DC:Request("SEAS", 0x04, { rewardId = rewardId })
        end
    end
end

-------------------------------------------------------------------------------
-- Slash Commands
-------------------------------------------------------------------------------

SLASH_DCSEASONS1 = "/seasonal"
SLASH_DCSEASONS2 = "/season"
SLASH_DCSEASONS3 = "/dcseasons"

SlashCmdList["DCSEASONS"] = function(msg)
    local cmd = string.lower(msg or "")
    
    if cmd == "show" or cmd == "toggle" or cmd == "" then
        DCWelcome.Seasons:ToggleProgressTracker()
    elseif cmd == "hide" then
        if Frames.progressTracker then
            Frames.progressTracker:Hide()
        end
    elseif cmd == "test" then
        DCWelcome.Seasons:ShowRewardPopup(150, 75, "Test Quest")
        Data.weeklyTokens = Data.weeklyTokens + 150
        Data.weeklyEssence = Data.weeklyEssence + 75
        DCWelcome.Seasons:UpdateProgressTracker()
    elseif cmd == "claim" then
        DCWelcome.Seasons:ClaimChests()
    elseif cmd == "chest" then
        if #Data.chests == 0 then
            print("|cff00ff00[Seasons]|r You have no weekly chest to claim.")
        else
            local tokens, essence = GetChestTotals()
            print(string.format("|cff00ff00[Seasons]|r Weekly chest: |cffffd700%d tokens|r, |cff00ffff%d essence|r. "
                .. "Type |cffffcc00/seasonal claim|r to claim it.", tokens, essence))
        end
    elseif cmd == "refresh" or cmd == "sync" then
        if DCWelcome.Seasons.RequestSeasonData then
            DCWelcome.Seasons.RequestSeasonData()
            print("|cff00ff00[DC-Welcome]|r Requesting season data...")
        end
    elseif cmd == "status" then
        local dcAvail = rawget(_G, "DCAddonProtocol") and "YES" or "NO"
        print("|cff00ff00[DC-Welcome]|r Season status:")
        print("  DCAddonProtocol: " .. dcAvail)
        print("  Season: " .. (Data.seasonNumber or "?") .. " - " .. (Data.seasonName or "Unknown"))
        print("  Tokens: " .. (Data.weeklyTokens or 0) .. "/" .. (Data.weeklyTokenCap or 1000))
        print("  Essence: " .. (Data.weeklyEssence or 0) .. "/" .. (Data.weeklyEssenceCap or 1000))
    else
        print("|cff00ff00[DC-Welcome]|r Season commands:")
        print("  /seasonal show - Toggle progress tracker")
        print("  /seasonal hide - Hide progress tracker")
        print("  /seasonal chest - Show your weekly chest")
        print("  /seasonal claim - Claim your weekly chest")
        print("  /seasonal refresh - Request data from server")
        print("  /seasonal status - Show protocol status")
        print("  /seasonal test - Test reward popup")
    end
end

-------------------------------------------------------------------------------
-- Initialization
-------------------------------------------------------------------------------

local function Initialize()
    RegisterHandlers()
    
    if GetSetting("autoShowTracker") then
        DCWelcome.Seasons:CreateProgressTracker()
        if Frames.progressTracker then
            Frames.progressTracker:Show()
            DCWelcome.Seasons:UpdateProgressTracker()
        end
    end
    
    -- Request season data after delay
    ScheduleAfter(3, function()
        if DCWelcome.Seasons.RequestSeasonData then
            DCWelcome.Seasons.RequestSeasonData()
        end
    end)
end

local initFrame = CreateFrame("Frame")
initFrame:RegisterEvent("PLAYER_LOGIN")
initFrame:SetScript("OnEvent", function(self, event)
    if event == "PLAYER_LOGIN" then
        Initialize()
        self:UnregisterEvent("PLAYER_LOGIN")
    end
end)

-- Mark as loaded
DCWelcome.Seasons.loaded = true
