--[[
    DC-Professions Overview.lua
    ===========================

    The overview: three primary profession cards on the left, the three secondary skills on the
    right, Artisan's Tokens and the profession quests in the log below.

    A card shows the skill on a track to 750: the part the current rank opens is lit, a tick marks
    every rank cap. Under it the next rank, and what it still needs. A profession with a kit (the
    gatherers, Alchemy, Enchanting, Jewelcrafting, Inscription) shows its three pieces, lit for the
    ones in the bags; the best piece the skill is enough for takes the uncommon one's place. An empty primary card
    says whether the slot is free or opens at level 80.

    From the server (P.status, when DC-AddonProtocol is there): the recipes known of those the character
    can learn on each card, the title at Chaos Master, and in the footer this week's crafts and gathers (and
    crafting orders filled, once there are some) with the places on the weekly boards.
]]

local P = DCProfessions
local UI = P.UI

local LEFT_X, RIGHT_X = 24, 384
local TOP_Y = -50
local CARD_WIDTH, CARD_HEIGHT, CARD_GAP = 352, 112, 8
local BAR_WIDTH, BAR_HEIGHT = CARD_WIDTH - 20, 14
local MAX_QUEST_LINES = 3
local UNKNOWN_ICON = "Interface\\Icons\\INV_Misc_QuestionMark"
local TOKEN_ICON = "Interface\\Icons\\INV_Misc_Coin_17"

local function NeedsText(nextRank, state)
    if state == "level" then
        return "level " .. nextRank.level
    elseif state == "skill" then
        return "skill " .. nextRank.skill
    end
    return "level " .. nextRank.level .. " and skill " .. nextRank.skill
end

-- ============================================================================
-- Cards
-- ============================================================================

local function CreateCard(page, x, y, primary)
    local card = UI.CreatePanel(page)
    card:SetSize(CARD_WIDTH, CARD_HEIGHT)
    card:SetPoint("TOPLEFT", page, "TOPLEFT", x, y)
    card.primary = primary

    card.icon, card.iconEdge = UI.CreateIcon(card, 36)
    card.iconEdge:SetPoint("TOPLEFT", card, "TOPLEFT", 10, -10)

    card.name = card:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    card.name:SetPoint("TOPLEFT", card.iconEdge, "TOPRIGHT", 8, -2)
    card.name:SetSize(210, 16)
    card.name:SetJustifyH("LEFT")

    card.rank = card:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    card.rank:SetPoint("TOPLEFT", card.name, "BOTTOMLEFT", 0, -3)
    card.rank:SetSize(180, 14)
    card.rank:SetJustifyH("LEFT")

    -- Recipes known of those the character can learn (server status), right of the rank.
    card.recipes = card:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    card.recipes:SetPoint("TOPRIGHT", card, "TOPRIGHT", -10, -31)
    card.recipes:SetSize(110, 14)
    card.recipes:SetJustifyH("RIGHT")

    -- The track to the last cap: dark, lit up to the rank cap, filled up to the skill.
    local bar = CreateFrame("StatusBar", nil, card)
    bar:SetSize(BAR_WIDTH, BAR_HEIGHT)
    bar:SetPoint("TOPLEFT", card, "TOPLEFT", 10, -54)
    bar:SetStatusBarTexture(UI.BAR_TEXTURE)
    bar:SetStatusBarColor(0.85, 0.65, 0.1)
    bar:SetMinMaxValues(0, P.MAX_SKILL)
    bar.background = bar:CreateTexture(nil, "BACKGROUND")
    bar.background:SetAllPoints()
    bar.background:SetTexture(0, 0, 0, 0.7)
    bar.cap = bar:CreateTexture(nil, "BORDER")
    bar.cap:SetPoint("TOPLEFT", bar, "TOPLEFT", 0, 0)
    bar.cap:SetHeight(BAR_HEIGHT)
    bar.cap:SetTexture(0.3, 0.3, 0.3, 0.8)
    for index = 1, #P.RANKS - 1 do
        local tick = bar:CreateTexture(nil, "OVERLAY")
        tick:SetSize(1, BAR_HEIGHT)
        tick:SetPoint("TOPLEFT", bar, "TOPLEFT", math.floor(BAR_WIDTH * P.RANKS[index].cap / P.MAX_SKILL), 0)
        tick:SetTexture(0, 0, 0, 0.8)
    end
    bar.text = bar:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    bar.text:SetPoint("CENTER", bar, "CENTER", 0, 0)
    card.bar = bar

    card.next = card:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    card.next:SetPoint("TOPLEFT", card, "TOPLEFT", 10, -72)
    card.next:SetSize(BAR_WIDTH, 14)
    card.next:SetJustifyH("LEFT")

    UI.CreateKitRow(card, 10, -90)

    if primary then
        card.unlearn = CreateFrame("Button", nil, card, "UIPanelButtonTemplate")
        card.unlearn:SetSize(72, 20)
        card.unlearn:SetPoint("TOPRIGHT", card, "TOPRIGHT", -8, -8)
        card.unlearn:SetText("Unlearn")
        card.unlearn:SetScript("OnClick", function()
            if card.entry then
                StaticPopup_Show("DC_PROFESSIONS_UNLEARN", card.entry.name, nil, card.entry.name)
            end
        end)
    end
    return card
end

local function ShowEntry(card, entry, level)
    card.entry = entry
    card.icon:SetTexture(P:GetIcon(entry.def))
    card.icon:SetVertexColor(1, 1, 1)
    card.name:SetText(entry.name)
    UI.SetColor(card.name, UI.GOLD)

    local rank = P.RANKS[P:RankIndex(entry.maxRank)]
    local nextRank, state = P:NextRank(entry.skill, entry.maxRank, level)
    local title = entry.skill >= P.TITLE_SKILL and P:GetTitleText(entry.def.id)
    -- The title stands with the last rank below; before that it follows the rank's name.
    card.rank:SetText((rank and rank.name or "") .. (nextRank and title and ", " .. title or ""))
    UI.SetColor(card.rank, UI.WHITE)

    card.bar:Show()
    card.bar:SetValue(math.min(entry.skill, P.MAX_SKILL))
    card.bar.cap:SetWidth(math.max(1, math.floor(BAR_WIDTH * math.min(entry.maxRank, P.MAX_SKILL) / P.MAX_SKILL)))
    card.bar.text:SetText(entry.skill .. " / " .. entry.maxRank)

    local recipes = P.status and P.status.recipes[entry.def.id]
    if recipes and recipes.total > 0 then
        card.recipes:SetText("Recipes " .. recipes.known .. " / " .. recipes.total)
        UI.SetColor(card.recipes, recipes.known >= recipes.total and UI.GREEN or UI.WHITE)
    else
        card.recipes:SetText("")
    end

    if not nextRank then
        card.next:SetText(title and ("The highest rank. Title: " .. title) or "The highest rank.")
        UI.SetColor(card.next, UI.GOLD)
    elseif state == "ready" then
        card.next:SetText("Ready to train: " .. nextRank.name .. " (" .. nextRank.cap .. ")")
        UI.SetColor(card.next, UI.GREEN)
    else
        card.next:SetText("Next: " .. nextRank.name .. " (" .. nextRank.cap .. ") needs " .. NeedsText(nextRank, state))
        UI.SetColor(card.next, UI.GREY)
    end

    UI.ShowKit(card, entry.def, entry.skill)
    if card.unlearn then
        UI.ShowIf(card.unlearn, entry.abandonable)
    end
    card:Show()
end

-- An empty card: a free or locked primary slot, or a secondary skill not learnt yet.
local function ShowEmpty(card, icon, name, rankText, nextText)
    card.entry = nil
    card.icon:SetTexture(icon)
    card.icon:SetVertexColor(0.5, 0.5, 0.5)
    card.name:SetText(name)
    UI.SetColor(card.name, UI.GREY)
    card.rank:SetText(rankText)
    UI.SetColor(card.rank, UI.GREY)
    card.bar:Hide()
    card.recipes:SetText("")
    card.next:SetText(nextText)
    UI.SetColor(card.next, UI.GREY)
    UI.ShowKit(card, nil)
    if card.unlearn then
        card.unlearn:Hide()
    end
    card:Show()
end

-- ============================================================================
-- Tokens and quests
-- ============================================================================

local QUEST_KINDS = { daily = " (daily)", task = " (master's task)", capstone = " (capstone)" }

local function CreateFooter(page)
    local panel = UI.CreatePanel(page, 0.45)
    panel:SetPoint("TOPLEFT", page, "TOPLEFT", LEFT_X, TOP_Y - 20 - 3 * (CARD_HEIGHT + CARD_GAP) - 2)
    panel:SetSize(RIGHT_X + CARD_WIDTH - LEFT_X, 84)

    panel.tokenIcon, panel.tokenEdge = UI.CreateIcon(panel, 28)
    panel.tokenEdge:SetPoint("TOPLEFT", panel, "TOPLEFT", 12, -12)
    panel.tokenIcon:SetTexture(GetItemIcon and GetItemIcon(P.TOKEN_ITEM) or TOKEN_ICON)

    panel.tokens = panel:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    panel.tokens:SetPoint("TOPLEFT", panel.tokenEdge, "TOPRIGHT", 8, -1)

    panel.tokenHint = panel:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    panel.tokenHint:SetPoint("TOPLEFT", panel.tokenEdge, "BOTTOMLEFT", 0, -6)
    panel.tokenHint:SetSize(270, 28)
    panel.tokenHint:SetJustifyH("LEFT")
    panel.tokenHint:SetJustifyV("TOP")

    panel.questHeading = UI.CreateHeading(panel, "Profession quests")
    panel.questHeading:SetPoint("TOPLEFT", panel, "TOPLEFT", 300, -10)

    panel.questLines = {}
    for index = 1, MAX_QUEST_LINES do
        local line = panel:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
        line:SetPoint("TOPLEFT", panel.questHeading, "BOTTOMLEFT", 0, -4 - (index - 1) * 16)
        line:SetSize(400, 14)
        line:SetJustifyH("LEFT")
        panel.questLines[index] = line
    end
    return panel
end

local TOKEN_HINT = "Dailies and work orders pay them; the Artisan Quartermaster in the Jade Forest takes them."

-- "#3" for a place on a board, nothing off it.
local function PlaceText(place)
    return (place and place > 0) and (" (#" .. place .. ")") or ""
end

-- This week on the boards, or the token hint while the server says nothing about weeks.
local function WeekText(week)
    local prize = {}
    for index, tokens in ipairs(week.prize) do
        prize[index] = tostring(tokens)
    end
    local prizeText = #prize > 0 and (" Places 1-" .. #prize .. " win " .. table.concat(prize, "/") .. " tokens:"
        .. " /lb prof") or " /lb prof"
    local orders = week.orders or 0
    if week.crafts == 0 and week.gathers == 0 and orders == 0 then
        return "This week: nothing crafted or gathered for the boards yet." .. prizeText
    end
    local text = "This week: " .. week.crafts .. " crafts" .. PlaceText(week.craftPlace) .. ", " .. week.gathers
        .. " gathers" .. PlaceText(week.gatherPlace)
    -- Crafting orders filled: only once there are some, so the line stays two lines short.
    if orders > 0 then
        text = text .. ", " .. orders .. " orders" .. PlaceText(week.orderPlace)
    end
    return text .. "." .. prizeText
end

local function ShowFooter(panel)
    panel.tokens:SetText("Artisan's Tokens: " .. P:GetTokenCount())
    local week = P.status and P.status.week
    if week then
        panel.tokenHint:SetText(WeekText(week))
        UI.SetColor(panel.tokenHint, UI.WHITE)
    else
        panel.tokenHint:SetText(TOKEN_HINT)
        UI.SetColor(panel.tokenHint, UI.GREY)
    end

    local quests = P:ReadQuests()
    for index, line in ipairs(panel.questLines) do
        line:SetText("")
        UI.SetColor(line, UI.WHITE)
    end
    if #quests == 0 then
        local line = panel.questLines[1]
        line:SetText("None in your log. The Grand Master trainers in the Jade Forest give a profession daily.")
        line:SetHeight(28)
        UI.SetColor(line, UI.GREY)
        return
    end
    panel.questLines[1]:SetHeight(14)
    for index = 1, math.min(#quests, MAX_QUEST_LINES) do
        local quest = quests[index]
        local line = panel.questLines[index]
        if index == MAX_QUEST_LINES and #quests > MAX_QUEST_LINES then
            line:SetText("... and " .. (#quests - MAX_QUEST_LINES + 1) .. " more")
            UI.SetColor(line, UI.GREY)
        else
            local text = quest.title .. (QUEST_KINDS[quest.kind] or "")
            if quest.complete then
                line:SetText(text .. " - ready to turn in")
                UI.SetColor(line, UI.GREEN)
            else
                line:SetText(text)
            end
        end
    end
end

-- ============================================================================
-- The page
-- ============================================================================

local function Create(page)
    local primaryHeading = UI.CreateHeading(page, "Primary professions")
    primaryHeading:SetPoint("TOPLEFT", page, "TOPLEFT", LEFT_X + 4, TOP_Y)
    local secondaryHeading = UI.CreateHeading(page, "Secondary skills")
    secondaryHeading:SetPoint("TOPLEFT", page, "TOPLEFT", RIGHT_X + 4, TOP_Y)

    page.primary, page.secondary = {}, {}
    for index = 1, 3 do
        local y = TOP_Y - 20 - (index - 1) * (CARD_HEIGHT + CARD_GAP)
        page.primary[index] = CreateCard(page, LEFT_X, y, true)
        page.secondary[index] = CreateCard(page, RIGHT_X, y, false)
    end
    page.footer = CreateFooter(page)
end

local function Refresh(page)
    local skills = P:ReadSkills()
    local level = UnitLevel("player") or 1
    local slots = P:PrimarySlots(#skills.primary)

    for index, card in ipairs(page.primary) do
        local entry = skills.primary[index]
        if entry then
            ShowEntry(card, entry, level)
        elseif index <= slots.known + slots.free then
            ShowEmpty(card, UNKNOWN_ICON, "Free profession slot", "",
                "Any profession trainer teaches the Apprentice rank.")
        elseif slots.locked and index == P.MAX_PRIMARY then
            ShowEmpty(card, UNKNOWN_ICON, "Third profession", "Locked",
                "Opens at level " .. P.THIRD_SLOT_LEVEL .. ".")
        else
            card.entry = nil
            card:Hide()
        end
    end

    for index, skillId in ipairs(P.SECONDARY_ORDER) do
        local card = page.secondary[index]
        local entry = skills.secondary[skillId]
        if entry then
            ShowEntry(card, entry, level)
        else
            local def = P.byId[skillId]
            ShowEmpty(card, P:GetIcon(def), def.name, "Not learnt",
                "Any " .. def.name .. " trainer teaches it; it takes no profession slot.")
        end
    end

    ShowFooter(page.footer)
end

P:RegisterPage({
    id = "overview",
    order = 1,
    title = "Professions",
    icon = "Interface\\Icons\\INV_Misc_Book_11",
    create = Create,
    refresh = Refresh,
})
