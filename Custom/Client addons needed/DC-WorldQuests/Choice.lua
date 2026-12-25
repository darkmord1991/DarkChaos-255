--[[
    DC-WorldQuests Choice.lua
    =========================

    The choice of a reward. Retail's world quests have no choice, so there is no window of retail's to follow: this is
    the banner's dark bar with its golden lines, and the reward buttons are the ones of the quest window.

    It comes up when the server says that a finished quest waits for the choice (not in a fight: afterwards), and by a
    click on the quest's pin, its block or the board. Closing it loses nothing: the quest waits in the log.
]]

local _, WQ = ...
local L = WQ.L

local COLUMNS = 2
local BUTTON_WIDTH, BUTTON_HEIGHT = 170, 41
local GAP = 8
local MARGIN = 26
local TOP, BOTTOM = 92, 54
local ANSWER_SECONDS = 6                -- when no answer comes, the button works again

local window
local buttons = {}
local queue = {}                        -- what came up during a fight or behind another choice
local current

local function UpdateButtons()
    for _, button in ipairs(buttons) do
        if button:IsShown() then
            WQ.SetShown(button.mark, window.choice == button:GetID())
        end
    end
    if window.choice and not window.sent then
        window.accept:Enable()
    else
        window.accept:Disable()
    end
end

local function DrawItems()
    local missing = false
    for index, item in ipairs(current.ch) do
        local button = buttons[index]
        local name, color, icon, known = WQ.GetItem(item[1])
        missing = missing or not known
        button.icon:SetTexture(icon)
        button.name:SetText(name)
        button.name:SetTextColor(color[1], color[2], color[3])
        button.count:SetText((item[2] or 1) > 1 and item[2] or "")
        button.itemId = item[1]
    end
    window.missing = missing
end

local function ButtonOnEnter(self)
    GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
    GameTooltip:SetHyperlink("item:" .. self.itemId)
    if IsModifiedClick("COMPAREITEMS") and GameTooltip_ShowCompareItem then
        GameTooltip_ShowCompareItem()
    end
    GameTooltip:Show()
end

local function ButtonOnClick(self)
    local _, link = GetItemInfo(self.itemId)
    if link and IsModifiedClick() and HandleModifiedItemClick(link) then
        return
    end
    if window.sent then
        return
    end
    PlaySound("igMainMenuOptionCheckBoxOn")
    window.choice = self:GetID()
    UpdateButtons()
end

local function CreateButton(index)
    local button = CreateFrame("Button", "DCWorldQuestsChoiceItem" .. index, window)
    button:SetID(index)
    button:SetWidth(BUTTON_WIDTH)
    button:SetHeight(BUTTON_HEIGHT)

    -- QuestItemTemplate of the stock client: icon 39, name plate 128 x 64, wider here for the longer names
    button.icon = button:CreateTexture(nil, "BORDER")
    button.icon:SetWidth(39)
    button.icon:SetHeight(39)
    button.icon:SetPoint("TOPLEFT")
    local plate = button:CreateTexture(nil, "BACKGROUND")
    plate:SetTexture("Interface\\QuestFrame\\UI-QuestItemNameFrame")
    plate:SetWidth(BUTTON_WIDTH - 22)
    plate:SetHeight(64)
    plate:SetPoint("LEFT", button.icon, "RIGHT", -10, 0)
    button.name = button:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    button.name:SetWidth(BUTTON_WIDTH - 54)
    button.name:SetHeight(36)
    button.name:SetJustifyH("LEFT")
    button.name:SetPoint("LEFT", button.icon, "RIGHT", 7, 0)
    button.count = button:CreateFontString(nil, "OVERLAY", "NumberFontNormal")
    button.count:SetPoint("BOTTOMRIGHT", button.icon, "BOTTOMRIGHT", -5, 2)

    -- The golden frame of the chosen one
    button.mark = CreateFrame("Frame", nil, button)
    button.mark:SetPoint("TOPLEFT", -4, 4)
    button.mark:SetPoint("BOTTOMRIGHT", -4, -4)     -- the name plate's picture ends 8 before its edge
    button.mark:SetBackdrop({ edgeFile = "Interface\\Tooltips\\UI-Tooltip-Border", edgeSize = 14 })
    button.mark:SetBackdropBorderColor(1, 0.82, 0)
    button.mark:Hide()
    local shine = button:CreateTexture(nil, "HIGHLIGHT")
    shine:SetTexture("Interface\\Buttons\\ButtonHilight-Square")
    shine:SetBlendMode("ADD")
    shine:SetAllPoints(button.icon)

    button:SetScript("OnEnter", ButtonOnEnter)
    button:SetScript("OnLeave", function()
        GameTooltip:Hide()
    end)
    button:SetScript("OnClick", ButtonOnClick)
    return button
end

local ShowNext

local function SetWaiting(waiting)
    window.sent = waiting
    if window.timer then
        WQ.CancelTimer(window.timer)
        window.timer = nil
    end
    if waiting then
        window.timer = WQ.After(ANSWER_SECONDS, function()
            SetWaiting(nil)
            UpdateButtons()
        end)
    end
end

local function CreateWindow()
    window = CreateFrame("Frame", "DCWorldQuestsChoice", UIParent)
    window:SetFrameStrata("DIALOG")
    window:SetToplevel(true)
    window:EnableMouse(true)
    window:SetMovable(true)
    window:SetClampedToScreen(true)
    window:RegisterForDrag("LeftButton")
    window:SetScript("OnDragStart", window.StartMoving)
    window:SetScript("OnDragStop", window.StopMovingOrSizing)
    window:SetPoint("CENTER", UIParent, "CENTER", 0, 90)
    window:Hide()
    table.insert(UISpecialFrames, "DCWorldQuestsChoice")

    local ground = window:CreateTexture(nil, "BACKGROUND")
    ground:SetTexture(0, 0, 0, 0.82)
    ground:SetPoint("TOPLEFT", 0, -3)
    ground:SetPoint("BOTTOMRIGHT", 0, 3)
    for _, edge in ipairs({ "TOP", "BOTTOM" }) do
        local line = WQ.NewTexture(window, "BORDER", "banner-line", false)
        line:SetHeight(5)
        line:SetPoint("LEFT", window, edge .. "LEFT", -20, edge == "TOP" and -3 or 3)
        line:SetPoint("RIGHT", window, edge .. "RIGHT", 20, edge == "TOP" and -3 or 3)
    end
    local ornament = WQ.NewTexture(window, "ARTWORK", "banner-filigree")
    ornament:SetPoint("CENTER", window, "TOP", 0, -1)

    window.head = window:CreateFontString(nil, "ARTWORK", "GameFontHighlight")
    window.head:SetPoint("TOP", 0, -16)
    window.title = window:CreateFontString(nil, "ARTWORK", "GameFontNormalLarge")
    window.title:SetFont("Fonts\\MORPHEUS.TTF", 22)
    window.title:SetTextColor(1, 0.82, 0)
    window.title:SetPoint("TOP", 0, -34)
    window.ask = window:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    window.ask:SetPoint("TOP", 0, -66)
    window.ask:SetText(L.CHOOSE)
    window.error = window:CreateFontString(nil, "ARTWORK", "GameFontRedSmall")
    window.error:SetPoint("BOTTOM", 0, 42)

    window.accept = CreateFrame("Button", "DCWorldQuestsChoiceAccept", window, "UIPanelButtonTemplate")
    window.accept:SetWidth(150)
    window.accept:SetHeight(24)
    window.accept:SetPoint("BOTTOM", 0, 15)
    window.accept:SetText(L.COMPLETE_QUEST)
    window.accept:SetScript("OnClick", function()
        if window.choice and not window.sent then
            window.error:SetText("")
            SetWaiting(true)
            UpdateButtons()
            WQ:Complete(current.q, window.choice)
        end
    end)

    local close = CreateFrame("Button", "DCWorldQuestsChoiceClose", window, "UIPanelCloseButton")
    close:SetPoint("TOPRIGHT", 0, 0)
    close:SetScript("OnClick", function()
        window:Hide()
    end)

    -- Names that the client still asks the server for
    local elapsedTotal = 0
    window:SetScript("OnUpdate", function(self, elapsed)
        if not self.missing then
            return
        end
        elapsedTotal = elapsedTotal + elapsed
        if elapsedTotal >= 0.2 then
            elapsedTotal = 0
            DrawItems()
        end
    end)
    window:SetScript("OnHide", function()
        SetWaiting(nil)
        current = nil
        WQ.After(0, ShowNext)
    end)
end

local function Open(choice)
    if not window then
        CreateWindow()
    end
    local same = current and current.q == choice.q
    current = choice

    window.head:SetText(choice.weekly and L.WEEKLY_COMPLETE or L.COMPLETE)
    window.title:SetText(choice.t)
    if not same then
        window.choice = nil
        window.error:SetText("")
    end
    SetWaiting(nil)

    local rows = math.ceil(#choice.ch / COLUMNS)
    for index in ipairs(choice.ch) do
        local button = buttons[index]
        if not button then
            button = CreateButton(index)
            buttons[index] = button
        end
        local column, row = (index - 1) % COLUMNS, math.floor((index - 1) / COLUMNS)
        button:ClearAllPoints()
        button:SetPoint("TOPLEFT", MARGIN + column * (BUTTON_WIDTH + GAP), -TOP - row * (BUTTON_HEIGHT + GAP))
        button:Show()
    end
    for index = #choice.ch + 1, #buttons do
        buttons[index]:Hide()
    end
    window:SetWidth(2 * MARGIN + COLUMNS * BUTTON_WIDTH + (COLUMNS - 1) * GAP)
    window:SetHeight(TOP + rows * (BUTTON_HEIGHT + GAP) + BOTTOM)
    DrawItems()
    window:Show()
    UpdateButtons()
end

function ShowNext()
    if #queue > 0 and not InCombatLockdown() and not (window and window:IsShown()) then
        Open(table.remove(queue, 1))
    end
end

local function Enqueue(choice)
    for index = #queue, 1, -1 do
        if queue[index].q == choice.q then
            table.remove(queue, index)
        end
    end
    queue[#queue + 1] = choice
end

-- By a click: at once, in place of another choice that is open.
function WQ:OpenChoice(questId, title, items)
    if window and window:IsShown() and current and current.q ~= questId then
        Enqueue(current)
    end
    Open({ q = questId, t = title, ch = items, weekly = WQ.IsBoardQuest(questId) })
end

function WQ:CloseChoice()
    wipe(queue)
    if window then
        window:Hide()
    end
end

function WQ.GetChoice()
    return window, buttons, current
end

WQ:Listen("CHOOSE", function(choice)
    WQ.PrepareItems(choice.ch)
    choice.weekly = WQ.IsBoardQuest(choice.q)
    if window and window:IsShown() and current.q == choice.q then
        Open(choice)                    -- the server asks again: the bags were full
    else
        Enqueue(choice)
        ShowNext()
    end
end)

WQ:Listen("DONE", function(done)
    for index = #queue, 1, -1 do
        if queue[index].q == done.q then
            table.remove(queue, index)
        end
    end
    if window and window:IsShown() and current.q == done.q then
        window:Hide()
    end
end)

WQ:Listen("ERROR", function(questId, text)
    if window and window:IsShown() and current.q == questId then
        window.error:SetText(text or "")
        SetWaiting(nil)
        UpdateButtons()
    end
end)

WQ:OnEvent("PLAYER_REGEN_ENABLED", function()
    ShowNext()
end)
