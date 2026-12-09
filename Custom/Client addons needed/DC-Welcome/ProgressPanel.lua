--[[
    DC-Welcome ProgressPanel.lua
    The Progress tab: a short summary of where the character stands, and the way into
    DC-Progression's window, which holds the full view (the overview, the Path of Chaos,
    prestige talents, the reward track and feats).

    The numbers come from DC-Progression's own state (DCPath, DCProgression.Prestige) and from
    the progress data this addon collects (DCWelcome:GetProgress()). The tab still reads
    sensibly when DC-Progression is not loaded: it says so and keeps the seasonal lines.

    Author: DarkChaos-255
    Date: December 2025, slimmed down November 2026 when DC-Progression took the full view over
]]

DCWelcome = DCWelcome or {}

local LINE_WIDTH = 560
local NO_VALUE = "---"

local C_Timer_After = DCWelcome.After or function(delay, callback)
    local frame = CreateFrame("Frame")
    frame.elapsed = 0
    frame:SetScript("OnUpdate", function(self, elapsed)
        self.elapsed = self.elapsed + elapsed
        if self.elapsed >= delay then
            self:SetScript("OnUpdate", nil)
            callback()
        end
    end)
end

local function GetProgression()
    local progression = rawget(_G, "DCProgression")
    if type(progression) == "table" and type(progression.Open) == "function" then
        return progression
    end
    return nil
end

-- 1234567 -> 1,234,567
local function FormatNumber(value)
    local text = tostring(math.floor(tonumber(value) or 0))
    local formatted = text:reverse():gsub("(%d%d%d)", "%1,"):reverse()
    return (formatted:gsub("^,", ""))
end

local function Label(text)
    return "|cffffd100" .. text .. ":|r "
end

-- ============================================================================
-- The lines
-- ============================================================================

local function PathLine()
    local path = rawget(_G, "DCPath")
    if not GetProgression() or type(path) ~= "table" or type(path.GetTotals) ~= "function" then
        return Label("Path of Chaos") .. "|cff888888enable DC-Progression to follow it here|r"
    end
    if not path.enabled then
        return Label("Path of Chaos") .. "not available on this server right now"
    end

    local claimed, total, claimable = path:GetTotals()
    if total == 0 then
        return Label("Path of Chaos") .. "loading..."
    end

    local text = ("%d / %d tasks collected"):format(claimed, total)
    if claimable > 0 then
        text = text .. (", |cff66ff66%d ready to claim|r"):format(claimable)
    end
    return Label("Path of Chaos") .. text .. ", " .. FormatNumber(path.points) .. " Shop Points"
end

local function PrestigeLine(progress)
    local parts = {}
    if progress.prestigeLevel then
        parts[#parts + 1] = "level " .. tostring(progress.prestigeLevel)
    end

    local progression = GetProgression()
    local prestige = progression and progression.Prestige
    local state = prestige and prestige.state
    if state and state.loaded and state.enabled then
        local unspent = math.max(0, (state.spendCap or 0) - (state.spent or 0))
        parts[#parts + 1] = ("%d talent %s to spend"):format(unspent, unspent == 1 and "point" or "points")
        local ready = prestige.ClaimableRewards and prestige:ClaimableRewards() or 0
        if ready > 0 then
            parts[#parts + 1] = ("|cff66ff66%d %s ready to claim|r"):format(ready, ready == 1 and "reward" or "rewards")
        end
    end

    return Label("Prestige") .. (#parts > 0 and table.concat(parts, ", ") or NO_VALUE)
end

local function MythicLine(progress)
    local parts = {}
    parts[#parts + 1] = "rating " .. (progress.mythicRating and FormatNumber(progress.mythicRating) or NO_VALUE)
    if progress.keysThisWeek ~= nil then
        parts[#parts + 1] = ("%d keys this week"):format(progress.keysThisWeek)
    end
    if progress.weeklyVaultProgress ~= nil then
        parts[#parts + 1] = ("vault %d / 3"):format(progress.weeklyVaultProgress)
    end
    return Label("Mythic+") .. table.concat(parts, ", ")
end

local function SeasonLine(progress)
    local season = (DCWelcome.GetCurrentSeason and DCWelcome:GetCurrentSeason()) or {}
    local parts = { season.name or ("Season " .. (season.id or 1)) }
    if progress.seasonRank then
        parts[#parts + 1] = "rank " .. tostring(progress.seasonRank)
    end
    if progress.seasonPoints ~= nil then
        parts[#parts + 1] = FormatNumber(progress.seasonPoints) .. " season points"
    end
    return Label("Season") .. table.concat(parts, ", ")
end

-- ============================================================================
-- The tab
-- ============================================================================

local function CreateButton(parent, width, text, onClick)
    local button = CreateFrame("Button", nil, parent, "UIPanelButtonTemplate")
    button:SetSize(width, 26)
    button:SetText(text)
    button:SetScript("OnClick", onClick)
    return button
end

local function OpenProgression(page)
    local progression = GetProgression()
    if not progression then
        DCWelcome.Print("Enable the DC-Progression addon to open the progress window.")
        return
    end
    if DCWelcome.HideWelcome then
        DCWelcome:HideWelcome()
    end
    progression:Open(page)
end

function DCWelcome:PopulateProgressPanel(scrollChild)
    local yOffset = -10

    local header = scrollChild:CreateFontString(nil, "OVERLAY", "GameFontNormalLarge")
    header:SetPoint("TOP", 0, yOffset)
    header:SetText("|cffffd700Your Progress|r")
    yOffset = yOffset - 25

    local subtitle = scrollChild:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    subtitle:SetPoint("TOP", 0, yOffset)
    subtitle:SetText("|cff888888The Path of Chaos, prestige talents and your season share one window: /progression|r")
    yOffset = yOffset - 30

    scrollChild.player = scrollChild:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    scrollChild.player:SetPoint("TOPLEFT", 20, yOffset)
    yOffset = yOffset - 28

    scrollChild.lines = {}
    for index = 1, 4 do
        local line = scrollChild:CreateFontString(nil, "OVERLAY", "GameFontHighlight")
        line:SetPoint("TOPLEFT", 20, yOffset)
        line:SetWidth(LINE_WIDTH)
        line:SetJustifyH("LEFT")
        scrollChild.lines[index] = line
        yOffset = yOffset - 24
    end
    yOffset = yOffset - 12

    scrollChild.openButton = CreateButton(scrollChild, 170, "Open Progression", function()
        OpenProgression("overview")
    end)
    scrollChild.openButton:SetPoint("TOPLEFT", 20, yOffset)

    scrollChild.pathButton = CreateButton(scrollChild, 130, "Path of Chaos", function()
        OpenProgression("path")
    end)
    scrollChild.pathButton:SetPoint("LEFT", scrollChild.openButton, "RIGHT", 10, 0)

    scrollChild.talentsButton = CreateButton(scrollChild, 130, "Prestige Talents", function()
        OpenProgression("talents")
    end)
    scrollChild.talentsButton:SetPoint("LEFT", scrollChild.pathButton, "RIGHT", 10, 0)
    yOffset = yOffset - 40

    scrollChild.note = scrollChild:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    scrollChild.note:SetPoint("TOPLEFT", 20, yOffset)
    scrollChild.note:SetWidth(LINE_WIDTH)
    scrollChild.note:SetJustifyH("LEFT")
    yOffset = yOffset - 40

    scrollChild:SetHeight(math.abs(yOffset) + 20)

    function scrollChild:Refresh()
        local progress = DCWelcome:GetProgress() or {}

        local name = UnitName("player") or ""
        local _, classFile = UnitClass("player")
        local color = (RAID_CLASS_COLORS and RAID_CLASS_COLORS[classFile]) or { r = 1, g = 1, b = 1 }
        self.player:SetText(("|cff%02x%02x%02x%s|r - Level %d"):format(
            math.floor(color.r * 255), math.floor(color.g * 255), math.floor(color.b * 255),
            name, UnitLevel("player") or 0))

        self.lines[1]:SetText(PathLine())
        self.lines[2]:SetText(PrestigeLine(progress))
        self.lines[3]:SetText(MythicLine(progress))
        self.lines[4]:SetText(SeasonLine(progress))

        local available = GetProgression() ~= nil
        for _, button in ipairs({ self.openButton, self.pathButton, self.talentsButton }) do
            if available then
                button:Enable()
            else
                button:Disable()
            end
        end
        if available then
            self.note:SetText("|cff888888/progression opens the window from anywhere; /path and /ptalents go"
                .. " straight to their pages.|r")
        else
            self.note:SetText("|cffff8080The DC-Progression addon is not loaded. Enable it for the Path of Chaos,"
                .. " prestige talents and the full progress overview.|r")
        end
    end

    scrollChild:SetScript("OnShow", function(self)
        self:Refresh()
    end)

    DCWelcome.EventBus:On("PROGRESS_UPDATED", function()
        scrollChild:Refresh()
    end)

    local progression = GetProgression()
    if progression and type(progression.OnChange) == "function" then
        progression:OnChange(function(source)
            -- "progress" changes arrive through PROGRESS_UPDATED above as well.
            if source ~= "progress" then
                scrollChild:Refresh()
            end
        end)
    end

    scrollChild:Refresh()
    C_Timer_After(0.5, function()
        DCWelcome:RequestProgressData()
    end)
end
