--[[
    DC-Progression Prestige\Talents.lua
    ===================================

    The prestige talent tree, laid out after WoW Forever's Legacy window (Blizzard_LegacySystem):
    tree cards down the left, the selected tree's nodes on the right, the point summary and the
    Apply / Undo / Reset buttons under them.
]]

local P = DCProgression
local UI = P.UI
local PT = P.Prestige

local CONTENT_WIDTH = PT.CONTENT_WIDTH
local CONTENT_HEIGHT = PT.CONTENT_HEIGHT

local TREE_CARD_WIDTH = 170
local TREE_CARD_HEIGHT = 70
local TREE_PANEL_WIDTH = CONTENT_WIDTH - TREE_CARD_WIDTH - 20
local TREE_PANEL_HEIGHT = CONTENT_HEIGHT - 60
local NODE_SIZE = 42
local NODE_ROW_SPACING = 110
local NODE_TOP = -40

local ShowIf, EnableIf, IconPath = UI.ShowIf, UI.EnableIf, UI.IconPath

local content

local function FormatValue(value)
    if math.floor(value) == value then
        return tostring(math.floor(value))
    end
    return string.format("%.1f", value)
end

local function FormatDescription(talent, rank)
    local value = (talent.value or 0) * math.max(rank, 1)
    return (string.gsub(talent.desc or "", "{v}", FormatValue(value)))
end

local function ShowTalentTooltip(button)
    local talent = button.talent
    if not talent then
        return
    end

    local rank = PT:GetRank(talent)
    GameTooltip:SetOwner(button, "ANCHOR_RIGHT")
    GameTooltip:AddLine(talent.name, 1, 1, 1)
    GameTooltip:AddLine(string.format("Rank %d/%d", rank, talent.maxRank), 1, 1, 1)

    if rank > 0 then
        GameTooltip:AddLine(FormatDescription(talent, rank), 1, 0.82, 0, true)
    end

    if rank < talent.maxRank then
        if rank > 0 then
            GameTooltip:AddLine(" ")
            GameTooltip:AddLine("Next rank:", 1, 1, 1)
        end
        GameTooltip:AddLine(FormatDescription(talent, rank + 1), 1, 0.82, 0, true)

        if not PT:IsUnlocked(talent) then
            local names = {}
            for _, prereqId in ipairs(talent.prereqs) do
                local prereq = PT.state.byId[prereqId]
                if prereq then
                    names[#names + 1] = prereq.name
                end
            end
            GameTooltip:AddLine("Requires " .. table.concat(names, " or ") .. " at max rank", 1, 0.1, 0.1, true)
        elseif PT:Unspent() > 0 then
            GameTooltip:AddLine("Left-click to add a point", 0, 1, 0)
        end
    end

    if PT.state.staged[talent.id] then
        GameTooltip:AddLine("Right-click to remove a staged point", 0.6, 0.6, 0.6)
    end

    GameTooltip:Show()
end

local function CreatePage(page)
    content = CreateFrame("Frame", nil, page)
    content:SetPoint("TOPLEFT", page, "TOPLEFT", PT.CONTENT_LEFT, PT.CONTENT_TOP)
    content:SetSize(CONTENT_WIDTH, CONTENT_HEIGHT)
    page.content = content

    -- Tree selection column (left), like Forever's LegacyTreeSelectionPanel.
    content.cards = {}
    for i = 1, 3 do
        local card = CreateFrame("Button", nil, content)
        card:SetSize(TREE_CARD_WIDTH, TREE_CARD_HEIGHT)
        card:SetPoint("TOPLEFT", 0, -(i - 1) * (TREE_CARD_HEIGHT + 10))
        card:SetBackdrop({
            bgFile = "Interface\\Tooltips\\UI-Tooltip-Background",
            edgeFile = "Interface\\Tooltips\\UI-Tooltip-Border",
            tile = true, tileSize = 16, edgeSize = 16,
            insets = { left = 4, right = 4, top = 4, bottom = 4 },
        })
        card:SetBackdropColor(0, 0, 0, 0.6)

        card.icon = card:CreateTexture(nil, "ARTWORK")
        card.icon:SetSize(44, 44)
        card.icon:SetPoint("LEFT", 12, 0)

        card.name = card:CreateFontString(nil, "OVERLAY", "GameFontNormal")
        card.name:SetPoint("TOPLEFT", card.icon, "TOPRIGHT", 10, -4)

        card.points = card:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
        card.points:SetPoint("TOPLEFT", card.name, "BOTTOMLEFT", 0, -6)

        card:SetHighlightTexture("Interface\\QuestFrame\\UI-QuestTitleHighlight", "ADD")
        card:SetScript("OnClick", function()
            PT.selectedTree = i - 1
            PlaySound("igCharacterInfoTab")
            P:RefreshWindow()
        end)
        content.cards[i] = card
    end

    -- Selected tree panel (right).
    local panel = UI.CreatePanel(content, 0.45)
    panel:SetSize(TREE_PANEL_WIDTH, TREE_PANEL_HEIGHT)
    panel:SetPoint("TOPLEFT", TREE_CARD_WIDTH + 20, 0)
    panel.header = panel:CreateFontString(nil, "OVERLAY", "GameFontNormalLarge")
    panel.header:SetPoint("TOPLEFT", 14, -12)
    panel.spent = panel:CreateFontString(nil, "OVERLAY", "GameFontHighlight")
    panel.spent:SetPoint("TOPRIGHT", -14, -14)
    panel.nodes = {}
    panel.lines = {}
    content.panel = panel

    -- Point summary (bottom left), like Forever's LegacyTreePointSummary.
    local summary = CreateFrame("Frame", nil, content)
    summary:SetSize(TREE_CARD_WIDTH + 200, 36)
    summary:SetPoint("TOPLEFT", 0, -(TREE_PANEL_HEIGHT + 16))
    summary:EnableMouse(true)
    summary.text = summary:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    summary.text:SetPoint("LEFT")
    summary:SetScript("OnEnter", function(self)
        local s = PT.state
        GameTooltip:SetOwner(self, "ANCHOR_TOPLEFT")
        GameTooltip:AddLine("Prestige Talent Points", 1, 1, 1)
        GameTooltip:AddLine(string.format("Account total: %d", s.accountPoints), 1, 0.82, 0)
        GameTooltip:AddLine(string.format("  from prestige levels: %d", s.prestigePoints), 0.8, 0.8, 0.8)
        GameTooltip:AddLine(string.format("  from feats: %d", s.challengePoints), 0.8, 0.8, 0.8)
        GameTooltip:AddLine(string.format("Each character can spend up to %d.", s.spendCap), 0.8, 0.8, 0.8, true)
        GameTooltip:AddLine("Points you cannot spend still count toward the Reward Track.", 0.8, 0.8, 0.8, true)
        GameTooltip:Show()
    end)
    summary:SetScript("OnLeave", function()
        GameTooltip:Hide()
    end)
    content.summary = summary

    local apply = CreateFrame("Button", nil, content, "UIPanelButtonTemplate")
    apply:SetSize(140, 24)
    apply:SetPoint("TOPRIGHT", 0, -(TREE_PANEL_HEIGHT + 20))
    apply:SetText("Apply Changes")
    apply:SetScript("OnClick", function()
        PT:ApplyStaged()
    end)
    content.apply = apply

    local undo = CreateFrame("Button", nil, content, "UIPanelButtonTemplate")
    undo:SetSize(90, 24)
    undo:SetPoint("RIGHT", apply, "LEFT", -8, 0)
    undo:SetText("Undo")
    undo:SetScript("OnClick", function()
        PT:UndoStaged()
    end)
    content.undo = undo

    local reset = CreateFrame("Button", nil, content, "UIPanelButtonTemplate")
    reset:SetSize(90, 24)
    reset:SetPoint("RIGHT", apply, "LEFT", -8, 0)
    reset:SetText("Reset")
    reset:SetScript("OnClick", function()
        StaticPopup_Show("DC_PRESTIGE_TALENTS_RESET", UI.FormatMoney(PT.state.resetCost))
    end)
    content.reset = reset
end

local function GetNode(panel, index)
    local button = panel.nodes[index]
    if button then
        return button
    end

    button = CreateFrame("Button", nil, panel)
    button:SetSize(NODE_SIZE, NODE_SIZE)
    button:SetFrameLevel(panel:GetFrameLevel() + 3)
    button:RegisterForClicks("LeftButtonUp", "RightButtonUp")

    button.icon = button:CreateTexture(nil, "ARTWORK")
    button.icon:SetAllPoints()

    button.border = button:CreateTexture(nil, "OVERLAY")
    button.border:SetTexture("Interface\\Buttons\\UI-ActionButton-Border")
    button.border:SetBlendMode("ADD")
    button.border:SetSize(NODE_SIZE * 1.8, NODE_SIZE * 1.8)
    button.border:SetPoint("CENTER")

    button.rankBg = button:CreateTexture(nil, "OVERLAY")
    button.rankBg:SetTexture(0, 0, 0, 0.8)
    button.rankBg:SetSize(30, 13)
    button.rankBg:SetPoint("BOTTOMRIGHT", 8, -6)

    button.rank = button:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    button.rank:SetPoint("CENTER", button.rankBg, "CENTER", 0, 0)

    button.label = button:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    button.label:SetPoint("TOP", button, "BOTTOM", 0, -8)
    button.label:SetWidth(120)

    button:SetHighlightTexture("Interface\\Buttons\\ButtonHilight-Square", "ADD")
    button:SetScript("OnEnter", ShowTalentTooltip)
    button:SetScript("OnLeave", function()
        GameTooltip:Hide()
    end)
    button:SetScript("OnClick", function(self, mouseButton)
        local talent = self.talent
        if not talent then
            return
        end
        if mouseButton == "RightButton" then
            if PT:CanDecrease(talent) then
                PT:Stage(talent, -1)
            end
        elseif PT:CanIncrease(talent) then
            PT:Stage(talent, 1)
        end
        ShowTalentTooltip(self)
    end)

    panel.nodes[index] = button
    return button
end

-- Axis-aligned connector segment, coordinates relative to the panel's TOPLEFT.
local function DrawSegment(panel, index, x1, y1, x2, y2, active)
    local line = panel.lines[index]
    if not line then
        line = panel:CreateTexture(nil, "ARTWORK")
        panel.lines[index] = line
    end
    if active then
        line:SetTexture(1, 0.82, 0, 0.9)
    else
        line:SetTexture(0.45, 0.45, 0.45, 0.8)
    end
    line:ClearAllPoints()
    line:SetPoint("TOPLEFT", panel, "TOPLEFT", math.min(x1, x2) - 1, math.max(y1, y2) + 1)
    line:SetSize(math.abs(x2 - x1) + 3, math.abs(y2 - y1) + 3)
    line:Show()
end

local function NodePosition(talent)
    local columnWidth = TREE_PANEL_WIDTH / 4
    local x = columnWidth * talent.col
    local y = NODE_TOP - 20 - (talent.row - 1) * NODE_ROW_SPACING
    return x, y -- centre-top of the node
end

local function Draw()
    local s = PT.state

    for i, card in ipairs(content.cards) do
        local def = s.trees[i]
        if def then
            card.icon:SetTexture(IconPath(def.icon))
            card.name:SetText(def.name or "")
            card.points:SetText(string.format("%d points spent", PT:StagedTreeSpent(def.id)))
            if def.id == PT.selectedTree then
                card:SetBackdropBorderColor(1, 0.82, 0, 1)
            else
                card:SetBackdropBorderColor(0.5, 0.5, 0.5, 0.9)
            end
            card:Show()
        else
            card:Hide()
        end
    end

    local panel = content.panel
    local treeDef = s.trees[PT.selectedTree + 1]
    panel.header:SetText(treeDef and treeDef.name or "")
    panel.spent:SetText(string.format("%d points", PT:StagedTreeSpent(PT.selectedTree)))

    for _, node in ipairs(panel.nodes) do
        node:Hide()
    end
    for _, line in ipairs(panel.lines) do
        line:Hide()
    end

    -- Connectors first (below the nodes): parent bottom -> midpoint -> child top.
    local lineIndex = 0
    for _, talent in ipairs(s.talents) do
        if talent.tree == PT.selectedTree then
            local cx, cy = NodePosition(talent)
            for _, prereqId in ipairs(talent.prereqs) do
                local prereq = s.byId[prereqId]
                if prereq and prereq.tree == talent.tree then
                    local px, py = NodePosition(prereq)
                    py = py - NODE_SIZE
                    local midY = (py + cy) / 2
                    local active = PT:GetRank(prereq) >= prereq.maxRank
                    lineIndex = lineIndex + 1
                    DrawSegment(panel, lineIndex, px, py, px, midY, active)
                    lineIndex = lineIndex + 1
                    DrawSegment(panel, lineIndex, px, midY, cx, midY, active)
                    lineIndex = lineIndex + 1
                    DrawSegment(panel, lineIndex, cx, midY, cx, cy, active)
                end
            end
        end
    end

    local index = 0
    for _, talent in ipairs(s.talents) do
        if talent.tree == PT.selectedTree then
            index = index + 1
            local node = GetNode(panel, index)
            node.talent = talent

            local x, y = NodePosition(talent)
            node:ClearAllPoints()
            node:SetPoint("TOPLEFT", panel, "TOPLEFT", x - NODE_SIZE / 2, y)

            local rank = PT:GetRank(talent)
            node.icon:SetTexture(IconPath(talent.icon))
            node.rank:SetText(string.format("%d/%d", rank, talent.maxRank))
            node.label:SetText(talent.name)

            local staged = s.staged[talent.id] ~= nil
            if rank >= talent.maxRank then
                node.icon:SetDesaturated(nil)
                node.icon:SetVertexColor(1, 1, 1)
                node.rank:SetTextColor(1, 0.82, 0)
                node.border:SetVertexColor(1, 0.82, 0)
                node.border:Show()
            elseif PT:IsUnlocked(talent) and (rank > 0 or PT:Unspent() > 0) then
                node.icon:SetDesaturated(nil)
                node.icon:SetVertexColor(1, 1, 1)
                node.rank:SetTextColor(0.1, 1, 0.1)
                node.border:SetVertexColor(0.1, 1, 0.1)
                node.border:Show()
            else
                node.icon:SetDesaturated(1)
                node.icon:SetVertexColor(0.6, 0.6, 0.6)
                node.rank:SetTextColor(0.5, 0.5, 0.5)
                node.border:Hide()
            end
            if staged then
                node.rank:SetTextColor(0.4, 0.8, 1)
            end
            node:Show()
        end
    end

    if not s.enabled then
        content.summary.text:SetText("Prestige talents are disabled on this realm.")
    elseif not s.loaded then
        content.summary.text:SetText("Loading...")
    else
        content.summary.text:SetText(string.format(
            "|cff54ff9a%d|r points available  |cff8a8a8a(%d / %d spent)|r",
            PT:Unspent(), PT:StagedSpent(), s.spendCap))
    end

    local hasChanges = PT:HasChanges()
    EnableIf(content.apply, hasChanges and not PT.awaitingApply)
    ShowIf(content.undo, hasChanges)
    ShowIf(content.reset, not hasChanges)
    EnableIf(content.reset, s.loaded and s.spent > 0)
end

P:RegisterPage({
    id = "talents",
    order = 3,
    title = "Prestige Talents",
    tabTooltip = "Prestige Talents",
    icon = "Achievement_Level_80",
    create = CreatePage,
    refresh = Draw,
    badge = function()
        local s = PT.state
        return s.loaded and s.enabled and PT:CommittedUnspent() > 0
    end,
})
