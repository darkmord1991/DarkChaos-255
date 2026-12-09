--[[
    DC-Progression Prestige\Rewards.lua
    ===================================

    The prestige reward track, like WoW Forever's: the account's prestige talent points on one
    bar, and a card per reward with its marker on the bar under it. Every point counts here,
    spent or not, and each reward is claimed once per account and arrives by mail.
]]

local P = DCProgression
local UI = P.UI
local PT = P.Prestige

local CONTENT_WIDTH = PT.CONTENT_WIDTH
local CARD_TOP = -130
local CARD_HEIGHT = 230
local CARD_GAP = 10

local content

local function CreatePage(page)
    content = CreateFrame("Frame", nil, page)
    content:SetPoint("TOPLEFT", page, "TOPLEFT", PT.CONTENT_LEFT, PT.CONTENT_TOP)
    content:SetSize(CONTENT_WIDTH, PT.CONTENT_HEIGHT)
    page.content = content

    content.total = content:CreateFontString(nil, "OVERLAY", "GameFontNormalHuge")
    content.total:SetPoint("TOP", 0, -10)

    content.subtitle = content:CreateFontString(nil, "OVERLAY", "GameFontHighlight")
    content.subtitle:SetPoint("TOP", content.total, "BOTTOM", 0, -6)
    content.subtitle:SetText("Account prestige talent points. Every point counts here, spent or not.")
    content.subtitle:SetTextColor(0.75, 0.75, 0.75)

    local bar = CreateFrame("StatusBar", nil, content)
    bar:SetSize(CONTENT_WIDTH - 40, 16)
    bar:SetPoint("TOP", 0, -90)
    bar:SetStatusBarTexture(UI.BAR_TEXTURE)
    bar:SetStatusBarColor(0.95, 0.75, 0.15)
    bar:SetMinMaxValues(0, 1)
    bar.bg = bar:CreateTexture(nil, "BACKGROUND")
    bar.bg:SetAllPoints()
    bar.bg:SetTexture(0, 0, 0, 0.7)
    bar.border = CreateFrame("Frame", nil, bar)
    bar.border:SetPoint("TOPLEFT", -4, 4)
    bar.border:SetPoint("BOTTOMRIGHT", 4, -4)
    bar.border:SetBackdrop({ edgeFile = "Interface\\Tooltips\\UI-Tooltip-Border", edgeSize = 12 })
    bar.border:SetBackdropBorderColor(0.7, 0.6, 0.3, 1)
    content.bar = bar
    content.markers = {}
    content.cards = {}
end

local function GetCard(index)
    local card = content.cards[index]
    if card then
        return card
    end

    card = UI.CreatePanel(content, 0.6)

    card.threshold = card:CreateFontString(nil, "OVERLAY", "GameFontNormalLarge")
    card.threshold:SetPoint("TOP", 0, -12)

    card.iconButton = CreateFrame("Button", nil, card)
    card.iconButton:SetSize(52, 52)
    card.iconButton:SetPoint("TOP", 0, -40)
    card.icon = card.iconButton:CreateTexture(nil, "ARTWORK")
    card.icon:SetAllPoints()
    card.iconButton:SetScript("OnEnter", function(self)
        if card.itemId then
            GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
            GameTooltip:SetHyperlink("item:" .. card.itemId)
            GameTooltip:Show()
        end
    end)
    card.iconButton:SetScript("OnLeave", function()
        GameTooltip:Hide()
    end)
    card.iconButton:SetScript("OnClick", function()
        if card.itemId and IsModifiedClick("DRESSUP") then
            DressUpItemLink("item:" .. card.itemId)
        end
    end)

    card.name = card:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    card.name:SetPoint("TOP", card.iconButton, "BOTTOM", 0, -10)
    card.name:SetJustifyH("CENTER")

    card.kind = card:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    card.kind:SetPoint("TOP", card.name, "BOTTOM", 0, -4)
    card.kind:SetTextColor(0.7, 0.7, 0.7)

    card.status = card:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    card.status:SetPoint("BOTTOM", 0, 20)

    card.claim = CreateFrame("Button", nil, card, "UIPanelButtonTemplate")
    card.claim:SetSize(100, 24)
    card.claim:SetPoint("BOTTOM", 0, 16)
    card.claim:SetText("Claim")
    card.claim:SetScript("OnClick", function(button)
        if card.thresholdValue then
            button:Disable()
            PT:ClaimReward(card.thresholdValue)
        end
    end)

    content.cards[index] = card
    return card
end

-- Bar fill such that each card's marker sits under the card, like Forever's track.
local function TrackFill(points, list)
    local n = #list
    if n == 0 then
        return 0
    end
    local function Pos(i)
        return (i - 0.5) / n
    end

    if points <= list[1].threshold then
        return Pos(1) * points / math.max(list[1].threshold, 1)
    end
    for i = 1, n - 1 do
        local lo, hi = list[i].threshold, list[i + 1].threshold
        if points <= hi then
            return Pos(i) + (Pos(i + 1) - Pos(i)) * (points - lo) / math.max(hi - lo, 1)
        end
    end
    local last = list[n].threshold
    local step = n > 1 and (last - list[n - 1].threshold) or last
    return math.min(1, Pos(n) + (1 - Pos(n)) * (points - last) / math.max(step, 1))
end
PT.TrackFill = TrackFill

local function Draw()
    local r = PT.rewards
    local list = r.list
    local points = r.accountPoints

    content.total:SetText(r.loaded and tostring(points) or "...")
    content.bar:SetValue(TrackFill(points, list))

    local n = math.max(#list, 1)
    local barWidth = content.bar:GetWidth()
    local cardWidth = math.min(170, (CONTENT_WIDTH - CARD_GAP * (n - 1)) / n)
    local totalWidth = cardWidth * n + CARD_GAP * (n - 1)
    local startX = (CONTENT_WIDTH - totalWidth) / 2

    for i, reward in ipairs(list) do
        local marker = content.markers[i]
        if not marker then
            marker = content.bar:CreateTexture(nil, "OVERLAY")
            marker:SetSize(4, 22)
            content.markers[i] = marker
        end
        marker:ClearAllPoints()
        marker:SetPoint("CENTER", content.bar, "LEFT", barWidth * (i - 0.5) / n, 0)
        if points >= reward.threshold then
            marker:SetTexture(1, 0.9, 0.4, 1)
        else
            marker:SetTexture(0.4, 0.4, 0.4, 1)
        end
        marker:Show()

        local card = GetCard(i)
        card:SetSize(cardWidth, CARD_HEIGHT)
        card:ClearAllPoints()
        card:SetPoint("TOPLEFT", content, "TOPLEFT", startX + (i - 1) * (cardWidth + CARD_GAP), CARD_TOP)

        card.itemId = reward.item
        card.thresholdValue = reward.threshold
        card.threshold:SetText(reward.threshold .. " points")
        card.icon:SetTexture(GetItemIcon(reward.item) or UI.IconPath(nil))

        local color = ITEM_QUALITY_COLORS[reward.quality or 1]
        local name = reward.name ~= "" and reward.name or ("Item #" .. reward.item)
        card.name:SetWidth(cardWidth - 16)
        card.name:SetText((color and color.hex or "|cffffffff") .. name .. "|r")
        card.kind:SetText(reward.type and (reward.type:gsub("^%l", string.upper)) or "")

        local unlocked = points >= reward.threshold
        if reward.claimed then
            card.status:SetText("|cff54ff9aClaimed|r")
            card.status:Show()
            card.claim:Hide()
            card.icon:SetDesaturated(nil)
            card:SetBackdropBorderColor(0.3, 0.8, 0.3, 1)
        elseif unlocked then
            card.status:Hide()
            card.claim:Show()
            card.claim:Enable()
            card.icon:SetDesaturated(nil)
            card:SetBackdropBorderColor(1, 0.82, 0, 1)
        else
            card.status:SetText(string.format("|cff8a8a8a%d more points|r", reward.threshold - points))
            card.status:Show()
            card.claim:Hide()
            card.icon:SetDesaturated(1)
            card:SetBackdropBorderColor(0.4, 0.4, 0.4, 0.9)
        end
        card:Show()
    end

    for i = #list + 1, #content.cards do
        content.cards[i]:Hide()
    end
    for i = #list + 1, #content.markers do
        content.markers[i]:Hide()
    end
end

P:RegisterPage({
    id = "rewards",
    order = 4,
    title = "Prestige Reward Track",
    tabTooltip = "Prestige Reward Track",
    icon = "INV_Misc_Coin_17",
    create = CreatePage,
    refresh = Draw,
    badge = function()
        return PT:ClaimableRewards() > 0
    end,
})
