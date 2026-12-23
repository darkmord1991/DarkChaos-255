--[[
    DC-Progression Overview.lua
    ===========================

    The page the window opens on: where the account stands, at a glance.

    - Five boxes: Mythic+ rating, prestige level, season, achievement points, the alt bonus.
    - One card per track: the Path of Chaos, prestige talents, the reward track. Each opens its
      page; the Path card can also claim everything that is ready.
    - The open Path tasks nearest to done, and this week's bars: vault, keys, season points,
      prestige experience.

    The boxes and bars read DC-Welcome's progress data (DCWelcome:GetProgress(), refreshed by
    PROGRESS_UPDATED) and show "---" without it. The cards read this addon's own Path and prestige
    state. This page took over from DC-Welcome's Progress tab, which now sums it up in three lines.
]]

local P = DCProgression
local UI = P.UI
local Path = DCPath
local PT = P.Prestige

local LEFT = 24
local CONTENT_WIDTH = P.WINDOW_WIDTH - 2 * LEFT

local BOX_TOP = -90
local BOX_WIDTH = 152
local BOX_HEIGHT = 70
local BOX_GAP = (CONTENT_WIDTH - 5 * BOX_WIDTH) / 4

local CARDS_TITLE_TOP = -170
local CARD_TOP = -188
local CARD_GAP = 13
local CARD_WIDTH = math.floor((CONTENT_WIDTH - 2 * CARD_GAP) / 3)
local CARD_HEIGHT = 146

local LOWER_TITLE_TOP = -346
local LOWER_TOP = -366
local TASKS_WIDTH = 476
local TASK_ROW_HEIGHT = 36
local TASK_ROW_GAP = 4
local TASK_COUNT = 3
local WEEK_LEFT = 520
local WEEK_WIDTH = LEFT + CONTENT_WIDTH - WEEK_LEFT
local WEEK_ROW_HEIGHT = 30
local WEEK_ROW_GAP = 4

local NO_VALUE = "---"
local GOLD = UI.GOLD
local FormatNumber, ShowIf, EnableIf, IconPath = UI.FormatNumber, UI.ShowIf, UI.EnableIf, UI.IconPath

local page

-- ============================================================================
-- Where the numbers come from
-- ============================================================================

local function GetWelcome()
    local welcome = rawget(_G, "DCWelcome")
    if type(welcome) == "table" then
        return welcome
    end
    return nil
end

local function GetProgress()
    local welcome = GetWelcome()
    if welcome and type(welcome.GetProgress) == "function" then
        return welcome:GetProgress() or {}
    end
    return {}
end

-- Another window takes over the screen: this one steps aside, as DC-Welcome did.
local function OpenLeaderboards(categoryId, subcategoryId)
    local welcome = GetWelcome()
    if welcome and type(welcome.OpenLeaderboards) == "function" then
        P:Close()
        return welcome:OpenLeaderboards(categoryId, subcategoryId)
    end
    P.Print("The Leaderboards addon is not loaded.")
    return false
end

local function OpenAchievements()
    if ToggleAchievementFrame then
        P:Close()
        ToggleAchievementFrame()
        return
    end
    OpenLeaderboards("achieve", "achieve_points")
end

local function OpenGreatVault()
    local hud = rawget(_G, "DCMythicPlusHUD")
    if hud and hud.GreatVault and hud.GreatVault.Toggle then
        P:Close()
        hud.GreatVault:Toggle()
    elseif SlashCmdList["DCM"] then
        P:Close()
        SlashCmdList["DCM"]("vault")
    else
        P.Print("The Great Vault is not available.")
    end
end

local function ToggleSeasonTracker()
    local welcome = GetWelcome()
    if welcome and welcome.Seasons and welcome.Seasons.ToggleProgressTracker then
        welcome.Seasons:ToggleProgressTracker()
    else
        P.Print("The season tracker is not available.")
    end
end

local function RequestProgress()
    local welcome = GetWelcome()
    if welcome and type(welcome.RequestProgressData) == "function" then
        welcome:RequestProgressData()
    end
end

-- ============================================================================
-- Building blocks
-- ============================================================================

local function ShowTooltip(owner, title, lines)
    GameTooltip:SetOwner(owner, "ANCHOR_RIGHT")
    GameTooltip:AddLine(title, GOLD[1], GOLD[2], GOLD[3])
    for _, line in ipairs(lines) do
        GameTooltip:AddLine(line, 0.85, 0.85, 0.85, true)
    end
    GameTooltip:Show()
end

-- A clickable stretch of the page with a tooltip. tooltip is a function returning the lines.
local function MakeClickable(frame, title, tooltip, onClick)
    frame:EnableMouse(true)
    frame:SetScript("OnEnter", function(self)
        local lines = tooltip and tooltip() or {}
        if onClick then
            lines[#lines + 1] = "|cff66ff66Click to open.|r"
        end
        ShowTooltip(self, title, lines)
    end)
    frame:SetScript("OnLeave", function()
        GameTooltip:Hide()
    end)
    if onClick then
        frame:SetScript("OnMouseUp", function(_, button)
            if button == "LeftButton" then
                onClick()
            end
        end)
    end
end

local function CreateStatBox(index, label, icon, color, tooltip, onClick)
    local box = CreateFrame("Frame", nil, page)
    box:SetSize(BOX_WIDTH, BOX_HEIGHT)
    box:SetPoint("TOPLEFT", page, "TOPLEFT", LEFT + (index - 1) * (BOX_WIDTH + BOX_GAP), BOX_TOP)

    box.background = box:CreateTexture(nil, "BACKGROUND")
    box.background:SetAllPoints()
    box.background:SetTexture(0, 0, 0, 0.45)

    box.accent = box:CreateTexture(nil, "BORDER")
    box.accent:SetPoint("TOPLEFT", box, "TOPLEFT", 0, 0)
    box.accent:SetPoint("BOTTOMRIGHT", box, "TOPRIGHT", 0, -3)
    box.accent:SetTexture(color[1], color[2], color[3], 1)

    local iconEdge
    box.icon, iconEdge = UI.CreateIcon(box, 22)
    iconEdge:SetPoint("TOP", box, "TOP", 0, -8)
    box.icon:SetTexture(IconPath(icon))

    box.value = box:CreateFontString(nil, "OVERLAY", "GameFontNormalLarge")
    box.value:SetPoint("TOP", iconEdge, "BOTTOM", 0, -3)
    box.value:SetSize(BOX_WIDTH - 8, 18)
    box.value:SetText(NO_VALUE)

    box.label = box:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    box.label:SetPoint("BOTTOM", box, "BOTTOM", 0, 5)
    box.label:SetSize(BOX_WIDTH - 8, UI.SMALL_LINE_HEIGHT)
    box.label:SetText(label)

    MakeClickable(box, label, tooltip, onClick)
    return box
end

local function CreateCard(index, title, subtitle, icon, onOpen)
    local card = CreateFrame("Frame", nil, page)
    card:SetSize(CARD_WIDTH, CARD_HEIGHT)
    card:SetPoint("TOPLEFT", page, "TOPLEFT", LEFT + (index - 1) * (CARD_WIDTH + CARD_GAP), CARD_TOP)

    card.background = card:CreateTexture(nil, "BACKGROUND")
    card.background:SetAllPoints()
    card.background:SetTexture(0, 0, 0, 0.45)

    -- The state stripe the Path rows wear: gold while something waits.
    card.stripe = card:CreateTexture(nil, "BORDER")
    card.stripe:SetPoint("TOPLEFT", card, "TOPLEFT", 0, 0)
    card.stripe:SetPoint("BOTTOMRIGHT", card, "BOTTOMLEFT", 3, 0)
    card.stripe:SetTexture(GOLD[1], GOLD[2], GOLD[3], 1)
    card.stripe:Hide()

    local iconEdge
    card.icon, iconEdge = UI.CreateIcon(card, 36)
    iconEdge:SetPoint("TOPLEFT", card, "TOPLEFT", 10, -10)
    card.icon:SetTexture(IconPath(icon))

    card.title = card:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    card.title:SetPoint("TOPLEFT", card, "TOPLEFT", 56, -12)
    card.title:SetSize(CARD_WIDTH - 66, UI.NAME_HEIGHT)
    card.title:SetJustifyH("LEFT")
    card.title:SetText(title)

    card.subtitle = card:CreateFontString(nil, "OVERLAY", "GameFontDisableSmall")
    card.subtitle:SetPoint("TOPLEFT", card, "TOPLEFT", 56, -30)
    card.subtitle:SetSize(CARD_WIDTH - 66, UI.SMALL_LINE_HEIGHT)
    card.subtitle:SetJustifyH("LEFT")
    card.subtitle:SetText(subtitle)

    card.value = card:CreateFontString(nil, "OVERLAY", "GameFontHighlightLarge")
    card.value:SetPoint("TOPLEFT", card, "TOPLEFT", 12, -56)
    card.value:SetSize(CARD_WIDTH - 24, 20)
    card.value:SetJustifyH("LEFT")

    card.detail = card:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    card.detail:SetPoint("TOPLEFT", card, "TOPLEFT", 12, -78)
    card.detail:SetSize(CARD_WIDTH - 24, UI.SMALL_LINE_HEIGHT)
    card.detail:SetJustifyH("LEFT")

    card.bar = UI.CreateProgressBar(card)
    card.bar:SetSize(CARD_WIDTH - 24, 12)
    card.bar:SetPoint("TOPLEFT", card, "TOPLEFT", 12, -98)
    card.bar:SetStatusBarColor(GOLD[1], GOLD[2], GOLD[3])

    card.open = CreateFrame("Button", nil, card, "UIPanelButtonTemplate")
    card.open:SetSize(76, 22)
    card.open:SetPoint("BOTTOMRIGHT", card, "BOTTOMRIGHT", -10, 8)
    card.open:SetText("Open")
    card.open:SetScript("OnClick", onOpen)

    return card
end

-- One of this week's bars: a label and a count on one line, the bar under them.
local function CreateWeekBar(index, label, color, tooltip, onClick)
    local row = CreateFrame("Frame", nil, page)
    row:SetSize(WEEK_WIDTH, WEEK_ROW_HEIGHT)
    row:SetPoint("TOPLEFT", page, "TOPLEFT", WEEK_LEFT, LOWER_TOP - (index - 1) * (WEEK_ROW_HEIGHT + WEEK_ROW_GAP))

    row.label = row:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    row.label:SetPoint("TOPLEFT", row, "TOPLEFT", 0, 0)
    row.label:SetSize(WEEK_WIDTH - 110, UI.SMALL_LINE_HEIGHT)
    row.label:SetJustifyH("LEFT")
    row.label:SetText(label)

    row.count = row:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    row.count:SetPoint("TOPRIGHT", row, "TOPRIGHT", 0, 0)
    row.count:SetSize(100, UI.SMALL_LINE_HEIGHT)
    row.count:SetJustifyH("RIGHT")

    row.bar = UI.CreateProgressBar(row)
    row.bar:SetPoint("BOTTOMLEFT", row, "BOTTOMLEFT", 0, 2)
    row.bar:SetSize(WEEK_WIDTH, 10)
    row.bar:SetStatusBarColor(color[1], color[2], color[3])

    MakeClickable(row, label, tooltip, onClick)
    return row
end

local function SetWeekBar(row, current, max)
    if current == nil then
        row.count:SetText(NO_VALUE)
        row.bar:SetMinMaxValues(0, 1)
        row.bar:SetValue(0)
        return
    end
    max = math.max(tonumber(max) or 1, 1)
    current = tonumber(current) or 0
    row.count:SetText(FormatNumber(current) .. " / " .. FormatNumber(max))
    row.bar:SetMinMaxValues(0, max)
    row.bar:SetValue(math.min(current, max))
end

local function CreateTaskRow(index)
    local row = CreateFrame("Button", nil, page)
    row:SetSize(TASKS_WIDTH, TASK_ROW_HEIGHT)
    row:SetPoint("TOPLEFT", page, "TOPLEFT", LEFT, LOWER_TOP - (index - 1) * (TASK_ROW_HEIGHT + TASK_ROW_GAP))

    row.background = row:CreateTexture(nil, "BACKGROUND")
    row.background:SetAllPoints()
    row.background:SetTexture(0, 0, 0, 0.45)

    row.highlight = row:CreateTexture(nil, "HIGHLIGHT")
    row.highlight:SetAllPoints()
    row.highlight:SetTexture(1, 1, 1, 0.06)

    local iconEdge
    row.icon, iconEdge = UI.CreateIcon(row, 28)
    iconEdge:SetPoint("LEFT", row, "LEFT", 4, 0)

    row.name = row:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    row.name:SetPoint("TOPLEFT", row, "TOPLEFT", 40, -3)
    row.name:SetSize(TASKS_WIDTH - 40 - 92, UI.NAME_HEIGHT)
    row.name:SetJustifyH("LEFT")

    row.bar = UI.CreateProgressBar(row)
    row.bar:SetPoint("BOTTOMLEFT", row, "BOTTOMLEFT", 40, 5)
    row.bar:SetSize(TASKS_WIDTH - 40 - 92, 10)
    row.bar:SetStatusBarColor(GOLD[1], GOLD[2], GOLD[3])

    row.count = row:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    row.count:SetPoint("RIGHT", row, "RIGHT", -8, 0)
    row.count:SetSize(80, UI.SMALL_LINE_HEIGHT)
    row.count:SetJustifyH("RIGHT")

    row:SetScript("OnEnter", function(self)
        if self.task then
            ShowTooltip(self, self.task.name, { self.task.description or "", "|cff66ff66Click to open it on the Path.|r" })
        end
    end)
    row:SetScript("OnLeave", function()
        GameTooltip:Hide()
    end)
    row:SetScript("OnClick", function(self)
        if self.task then
            Path:ShowCategory(self.task.category)
        end
    end)

    return row
end

-- ============================================================================
-- The page
-- ============================================================================

local function AltBonusLines()
    local progress = GetProgress()
    local level = progress.altBonusLevel or 0
    local percent = progress.altBonusPercent or level * 5
    return {
        "Each max-level character on the account adds +5% experience, up to 25%.",
        ("Max-level alts: %d / 5, bonus +%d%%."):format(level, percent),
    }
end

local function CreatePage(frame)
    page = frame

    page.player = page:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    page.player:SetPoint("TOPLEFT", page, "TOPLEFT", LEFT, -50)
    page.player:SetSize(CONTENT_WIDTH, UI.NAME_HEIGHT)
    page.player:SetJustifyH("LEFT")

    page.season = page:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    page.season:SetPoint("TOPLEFT", page, "TOPLEFT", LEFT, -69)
    page.season:SetSize(CONTENT_WIDTH, UI.SMALL_LINE_HEIGHT)
    page.season:SetJustifyH("LEFT")

    page.boxes = {
        mythic = CreateStatBox(1, "M+ Rating", "Achievement_challengemode_gold", { 1, 0.5, 0 },
            function() return { "Your Mythic+ score this season." } end,
            function() OpenLeaderboards("mplus", "mplus_score") end),
        prestige = CreateStatBox(2, "Prestige", "Achievement_level_80", { 0.64, 0.21, 0.93 },
            function() return { "Your prestige level on this character." } end,
            function() OpenLeaderboards("prestige", "prestige_level") end),
        season = CreateStatBox(3, "Season Rank", "Achievement_arena_2v2_7", { 0, 0.8, 1 },
            function() return { "Where you stand in the current season." } end,
            function() OpenLeaderboards("seasons", "season_tokens") end),
        achievements = CreateStatBox(4, "Achievements", "Achievement_guildperk_workingovertime", { 1, 0.84, 0 },
            function() return { "Achievement points on this character." } end,
            OpenAchievements),
        alt = CreateStatBox(5, "Alt Bonus", "Spell_Holy_BlessingOfStrength", { 0.2, 0.8, 0.4 },
            AltBonusLines,
            function() OpenLeaderboards("prestige", "prestige_level") end),
    }

    local cardsTitle = page:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    cardsTitle:SetPoint("TOPLEFT", page, "TOPLEFT", LEFT, CARDS_TITLE_TOP)
    cardsTitle:SetText("Your tracks")

    page.cards = {
        path = CreateCard(1, "Path of Chaos", "Tasks across every system, for Shop Points",
            "Spell_Fire_FelFlameRing", function() P:SelectPage("path") end),
        talents = CreateCard(2, "Prestige Talents", "Account points, spent per character",
            "Achievement_Level_80", function() P:SelectPage("talents") end),
        rewards = CreateCard(3, "Reward Track", "Cosmetics for your account's points",
            "INV_Misc_Coin_17", function() P:SelectPage("rewards") end),
    }

    local pathCard = page.cards.path
    pathCard.claimAll = CreateFrame("Button", nil, pathCard, "UIPanelButtonTemplate")
    pathCard.claimAll:SetSize(90, 22)
    pathCard.claimAll:SetPoint("BOTTOMLEFT", pathCard, "BOTTOMLEFT", 10, 8)
    pathCard.claimAll:SetText("Claim All")
    pathCard.claimAll:SetScript("OnClick", function(button)
        button:Disable()
        Path:ClaimAll()
    end)

    local tasksTitle = page:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    tasksTitle:SetPoint("TOPLEFT", page, "TOPLEFT", LEFT, LOWER_TITLE_TOP)
    tasksTitle:SetText("Next on the Path")

    page.taskRows = {}
    for index = 1, TASK_COUNT do
        page.taskRows[index] = CreateTaskRow(index)
    end

    page.noTasks = page:CreateFontString(nil, "OVERLAY", "GameFontDisable")
    page.noTasks:SetPoint("TOPLEFT", page, "TOPLEFT", LEFT + 8, LOWER_TOP - 10)
    page.noTasks:SetSize(TASKS_WIDTH - 16, UI.NAME_HEIGHT)
    page.noTasks:SetJustifyH("LEFT")

    local weekTitle = page:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    weekTitle:SetPoint("TOPLEFT", page, "TOPLEFT", WEEK_LEFT, LOWER_TITLE_TOP)
    weekTitle:SetText("This week")

    page.week = {
        vault = CreateWeekBar(1, "Weekly Vault", { 0.8, 0.6, 0.2 },
            function() return { "Great Vault slots unlocked this week." } end, OpenGreatVault),
        keys = CreateWeekBar(2, "M+ Keys This Week", { 1, 0.5, 0 },
            function() return { "Mythic+ keystones finished this week." } end,
            function() OpenLeaderboards("mplus", "mplus_runs") end),
        season = CreateWeekBar(3, "Season Points", { 0, 0.7, 0.9 },
            function() return { "Season points earned this week." } end, ToggleSeasonTracker),
        prestigeXP = CreateWeekBar(4, "Prestige XP", { 0.7, 0.3, 0.9 },
            function() return { "Experience toward your next prestige level." } end,
            function() OpenLeaderboards("prestige", "prestige_points") end),
    }

    page.refresh = CreateFrame("Button", nil, page, "UIPanelButtonTemplate")
    page.refresh:SetSize(100, 22)
    page.refresh:SetPoint("BOTTOMLEFT", page, "BOTTOMLEFT", LEFT, 18)
    page.refresh:SetText("Refresh")
    page.refresh:SetScript("OnClick", function()
        P:RunOpenHooks()
    end)

    page.tracker = CreateFrame("Button", nil, page, "UIPanelButtonTemplate")
    page.tracker:SetSize(130, 22)
    page.tracker:SetPoint("LEFT", page.refresh, "RIGHT", 8, 0)
    page.tracker:SetText("Season Tracker")
    page.tracker:SetScript("OnClick", ToggleSeasonTracker)

    page.leaderboards = CreateFrame("Button", nil, page, "UIPanelButtonTemplate")
    page.leaderboards:SetSize(130, 22)
    page.leaderboards:SetPoint("LEFT", page.tracker, "RIGHT", 8, 0)
    page.leaderboards:SetText("Leaderboards")
    page.leaderboards:SetScript("OnClick", function()
        OpenLeaderboards("seasons")
    end)
end

local function DrawHeader(progress)
    local name = UnitName("player") or ""
    local _, classFile = UnitClass("player")
    local colors = rawget(_G, "RAID_CLASS_COLORS")
    local color = colors and classFile and colors[classFile] or { r = 1, g = 1, b = 1 }
    page.player:SetText(("|cff%02x%02x%02x%s|r - Level %d"):format(
        math.floor(color.r * 255), math.floor(color.g * 255), math.floor(color.b * 255),
        name, UnitLevel("player") or 0))

    local welcome = GetWelcome()
    local season = welcome and type(welcome.GetCurrentSeason) == "function" and welcome:GetCurrentSeason()
    if type(season) == "table" then
        local ends = "active"
        if season.endTimestamp and season.endTimestamp > 0 then
            ends = "ends " .. date("%Y-%m-%d", season.endTimestamp)
        end
        page.season:SetText(("|cffffd100Season:|r %s, %s"):format(season.name or ("Season " .. (season.id or 1)), ends))
    else
        page.season:SetText("")
    end
end

local function DrawBoxes(progress)
    local boxes = page.boxes
    boxes.mythic.value:SetText(progress.mythicRating and FormatNumber(progress.mythicRating) or NO_VALUE)
    boxes.prestige.value:SetText(progress.prestigeLevel and tostring(progress.prestigeLevel) or NO_VALUE)
    boxes.season.value:SetText(progress.seasonRank and tostring(progress.seasonRank) or NO_VALUE)

    local achievements = progress.achievementPoints
    if achievements == nil and GetTotalAchievementPoints then
        achievements = GetTotalAchievementPoints()
    end
    boxes.achievements.value:SetText(achievements and FormatNumber(achievements) or NO_VALUE)

    if progress.altBonusLevel == nil then
        boxes.alt.value:SetText(NO_VALUE)
    elseif progress.altBonusLevel > 0 then
        local percent = progress.altBonusPercent or progress.altBonusLevel * 5
        boxes.alt.value:SetText(("%d |cff88ff88(+%d%%)|r"):format(progress.altBonusLevel, percent))
    else
        boxes.alt.value:SetText("0")
    end
end

local function DrawPathCard()
    local card = page.cards.path
    local claimed, total, claimable = Path:GetTotals()

    if not Path.enabled then
        card.value:SetText("Not available")
        card.detail:SetText("The Path of Chaos is switched off on this server.")
    elseif total == 0 then
        card.value:SetText("Loading...")
        card.detail:SetText("")
    else
        card.value:SetText(("%d / %d collected"):format(claimed, total))
        if claimable > 0 then
            card.detail:SetText(("|cffffd100%d ready to claim|r, %s Shop Points"):format(
                claimable, FormatNumber(Path.points)))
        else
            card.detail:SetText(FormatNumber(Path.points) .. " Shop Points")
        end
    end

    card.bar:SetMinMaxValues(0, math.max(total, 1))
    card.bar:SetValue(claimed)
    card.bar.text:SetText("")
    ShowIf(card.stripe, Path.enabled and claimable > 0)
    EnableIf(card.claimAll, Path.enabled and claimable > 0)
end

local function DrawTalentsCard()
    local card = page.cards.talents
    local s = PT.state

    if not s.enabled then
        card.value:SetText("Not available")
        card.detail:SetText("Prestige talents are disabled on this realm.")
        card.bar:SetMinMaxValues(0, 1)
        card.bar:SetValue(0)
    elseif not s.loaded then
        card.value:SetText("Loading...")
        card.detail:SetText("")
        card.bar:SetMinMaxValues(0, 1)
        card.bar:SetValue(0)
    else
        local unspent = PT:CommittedUnspent()
        card.value:SetText(("%d %s to spend"):format(unspent, unspent == 1 and "point" or "points"))
        card.detail:SetText(("%d / %d spent, %d account points"):format(s.spent, s.spendCap, s.accountPoints))
        card.bar:SetMinMaxValues(0, math.max(s.spendCap, 1))
        card.bar:SetValue(s.spent)
    end
    card.bar.text:SetText("")
    ShowIf(card.stripe, s.loaded and s.enabled and PT:CommittedUnspent() > 0)
end

local function DrawRewardsCard()
    local card = page.cards.rewards
    local r = PT.rewards
    local ready = PT:ClaimableRewards()

    if not r.loaded then
        card.value:SetText(PT.state.enabled and "Loading..." or "Not available")
        card.detail:SetText("")
        card.bar:SetMinMaxValues(0, 1)
        card.bar:SetValue(0)
    else
        card.value:SetText(("%d account %s"):format(r.accountPoints, r.accountPoints == 1 and "point" or "points"))
        local nextReward = PT:NextReward()
        if ready > 0 then
            card.detail:SetText(("|cffffd100%d %s ready to claim|r"):format(ready, ready == 1 and "reward" or "rewards"))
        elseif nextReward then
            local name = nextReward.name ~= "" and nextReward.name or ("item #" .. nextReward.item)
            card.detail:SetText(("Next at %d: %s"):format(nextReward.threshold, name))
        elseif #r.list > 0 then
            card.detail:SetText("Every reward unlocked")
        else
            card.detail:SetText("")
        end
        card.bar:SetMinMaxValues(0, 1)
        card.bar:SetValue(PT.TrackFill and PT.TrackFill(r.accountPoints, r.list) or 0)
    end
    card.bar.text:SetText("")
    ShowIf(card.stripe, ready > 0)
end

local function DrawTasks()
    local tasks = {}
    if Path.enabled then
        tasks = Path:GetClosestTasks(TASK_COUNT)
    end

    for index, row in ipairs(page.taskRows) do
        local task = tasks[index]
        row.task = task
        if task then
            local progress, target = Path:GetProgress(task)
            row.icon:SetTexture(IconPath(task.icon))
            row.name:SetText(task.name)
            row.bar:SetMinMaxValues(0, math.max(target, 1))
            row.bar:SetValue(progress)
            row.bar.text:SetText("")
            row.count:SetText(FormatNumber(progress) .. " / " .. FormatNumber(target))
            row:Show()
        else
            row:Hide()
        end
    end

    local message
    if not Path.enabled then
        message = "The Path of Chaos is not available."
    elseif #Path.tasks == 0 then
        message = "Loading the Path of Chaos..."
    elseif #tasks == 0 then
        message = "Every open task on the Path is done."
    end
    page.noTasks:SetText(message or "")
    ShowIf(page.noTasks, message ~= nil)
end

local function DrawWeek(progress)
    local week = page.week
    SetWeekBar(week.vault, progress.weeklyVaultProgress, 3)
    SetWeekBar(week.keys, progress.keysThisWeek, 10)
    SetWeekBar(week.season, progress.seasonPoints, progress.seasonPointsMax or 1000)
    SetWeekBar(week.prestigeXP, progress.prestigeXP, progress.prestigeXPMax or 100)
end

local function Draw()
    local progress = GetProgress()
    DrawHeader(progress)
    DrawBoxes(progress)
    DrawPathCard()
    DrawTalentsCard()
    DrawRewardsCard()
    DrawTasks()
    DrawWeek(progress)
end

P:RegisterPage({
    id = "overview",
    order = 1,
    title = "Your Progress",
    tabTooltip = "Overview",
    icon = "INV_Misc_Note_02",
    create = CreatePage,
    refresh = Draw,
})

-- DC-Welcome collects the boxes' numbers from several server modules and announces each change.
P:OnOpen(RequestProgress)

local welcome = GetWelcome()
if welcome and type(welcome.EventBus) == "table" and type(welcome.EventBus.On) == "function" then
    welcome.EventBus:On("PROGRESS_UPDATED", function()
        P:NotifyChanged("progress")
    end)
end
