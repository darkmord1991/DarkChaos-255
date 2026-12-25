--[[
    DC-WorldQuests Toast.lua
    ========================

    "World Quest Complete!" (retail: WorldQuestCompleteAlertFrameTemplate, AlertFrameSystems.xml). Money, reputation
    and items hang as small round pictures on its upper edge. The mouse on it stops it from fading. A second one waits
    for the first.
]]

local _, WQ = ...
local L = WQ.L

local FADE_IN, WAIT, FADE_OUT = 0.2, 4.05, 1.5
local SPACING = 36
local ALERT_BOTTOM = 128
local ICON_MONEY = "Interface\\Icons\\INV_Misc_Coin_02"
local ICON_REPUTATION = "Interface\\Icons\\Achievement_Reputation_01"

local toast
local queue = {}
local rewards = {}

local function RewardOnEnter(self)
    toast.hold = true
    GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
    if self.itemId then
        GameTooltip:SetHyperlink("item:" .. self.itemId)
    else
        GameTooltip:AddLine(L.YOU_RECEIVED)
        for _, line in ipairs(self.text) do
            GameTooltip:AddLine(line, 1, 1, 1)
        end
    end
    GameTooltip:Show()
end

local function RewardOnLeave()
    toast.hold = nil
    GameTooltip:Hide()
end

local function GetReward(index)
    local reward = rewards[index]
    if not reward then
        reward = CreateFrame("Button", "DCWorldQuestsToastReward" .. index, toast)
        reward:SetWidth(36)
        reward:SetHeight(36)
        reward.icon = reward:CreateTexture(nil, "ARTWORK")
        reward.icon:SetWidth(27)
        reward.icon:SetHeight(27)
        reward.icon:SetPoint("CENTER", -3, 3)
        local ring = reward:CreateTexture(nil, "OVERLAY")
        ring:SetTexture("Interface\\LFGFrame\\UI-LFG-ICON-REWARDRING")
        ring:SetTexCoord(0, 0.675, 0, 0.675)
        ring:SetAllPoints(reward)
        reward.count = reward:CreateFontString(nil, "OVERLAY", "NumberFontNormalSmall")
        reward.count:SetPoint("BOTTOMRIGHT", -6, 6)
        reward:SetScript("OnEnter", RewardOnEnter)
        reward:SetScript("OnLeave", RewardOnLeave)
        rewards[index] = reward
    end
    reward.itemId, reward.text = nil, nil
    reward.count:SetText("")
    reward:Show()
    return reward
end

local ShowNext

local function OnUpdate(self, elapsed)
    self.now = self.now + elapsed
    if self.now < FADE_IN then
        self:SetAlpha(self.now / FADE_IN)
    elseif self.now < FADE_IN + WAIT then
        self:SetAlpha(1)
    elseif self.hold then
        self.now = FADE_IN + WAIT
        self:SetAlpha(1)
    elseif self.now < FADE_IN + WAIT + FADE_OUT then
        self:SetAlpha(1 - (self.now - FADE_IN - WAIT) / FADE_OUT)
    else
        self:Hide()
        ShowNext()
        return
    end

    -- The shine: 0.2 s up, then 260 to the right in 0.85 s, gone in the last 0.5 s
    local shine = self.now
    if shine < 0.2 then
        self.shine:SetAlpha(shine / 0.2)
    elseif shine < 1.05 then
        self.shine:SetPoint("BOTTOMLEFT", 260 * (shine - 0.2) / 0.85, 3)
        self.shine:SetAlpha(math.min(1, (1.05 - shine) / 0.5))
    else
        self.shine:SetAlpha(0)
    end
end

local function CreateToast()
    toast = CreateFrame("Button", "DCWorldQuestsToast", UIParent)
    toast:SetFrameStrata("DIALOG")
    toast:SetWidth(337)
    toast:SetHeight(78)
    toast:RegisterForClicks("RightButtonUp")
    toast:Hide()

    toast.icon = toast:CreateTexture(nil, "BACKGROUND")
    toast.icon:SetWidth(45)
    toast.icon:SetHeight(45)
    toast.icon:SetPoint("BOTTOMLEFT", 13, 18)
    toast.icon:SetTexture(WQ.TEXTURES .. "ToastIcon")
    local art = WQ.NewTexture(toast, "BORDER", "toast")
    art:SetPoint("CENTER")

    toast.text = toast:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    toast.text:SetWidth(200)
    toast.text:SetHeight(12)
    toast.text:SetPoint("TOP", 25, -24)
    toast.name = toast:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    toast.name:SetWidth(214)
    toast.name:SetHeight(14)
    toast.name:SetPoint("TOP", 25, -39)

    toast.shine = toast:CreateTexture(nil, "OVERLAY")
    toast.shine:SetTexture("Interface\\AchievementFrame\\UI-Achievement-Alert-Glow")
    toast.shine:SetTexCoord(0.78125, 0.912109375, 0, 0.28125)
    toast.shine:SetBlendMode("ADD")
    toast.shine:SetWidth(67)
    toast.shine:SetHeight(72)

    toast:SetScript("OnUpdate", OnUpdate)
    toast:SetScript("OnEnter", function(self)
        self.hold = true
    end)
    toast:SetScript("OnLeave", function(self)
        self.hold = nil
    end)
    toast:SetScript("OnClick", function(self)
        self:Hide()
        ShowNext()
    end)
end

local function FillRewards(done)
    local count = 0
    if done.g > 0 then
        count = count + 1
        local reward = GetReward(count)
        SetPortraitToTexture(reward.icon, ICON_MONEY)
        reward.text = { WQ.FormatMoney(done.g) }
    end
    if #done.rep > 0 then
        count = count + 1
        local reward = GetReward(count)
        SetPortraitToTexture(reward.icon, ICON_REPUTATION)
        reward.text = {}
        for _, reputation in ipairs(done.rep) do
            table.insert(reward.text, L.REPUTATION:format(reputation[2], WQ.FactionName(reputation[1])))
        end
    end
    for _, item in ipairs(done.it) do
        count = count + 1
        local _, _, icon = WQ.GetItem(item[1])
        local reward = GetReward(count)
        SetPortraitToTexture(reward.icon, icon)
        reward.itemId = item[1]
        if (item[2] or 1) > 1 then
            reward.count:SetText(item[2])
        end
    end
    for index = count + 1, #rewards do
        rewards[index]:Hide()
    end

    -- StandardRewardAlertFrame_AdjustRewardAnchors
    for index = 1, count do
        rewards[index]:ClearAllPoints()
        rewards[index]:SetPoint("TOP", toast, "TOP", -SPACING / 2 * count + 41 + SPACING * (index - 1), 8)
    end
end

function ShowNext()
    local done = table.remove(queue, 1)
    if not done then
        return
    end

    toast.text:SetText(done.weekly and L.WEEKLY_COMPLETE or L.COMPLETE)
    toast.name:SetText(done.t)
    FillRewards(done)

    -- Above the client's own achievement toasts, which come up in the same place.
    local bottom = ALERT_BOTTOM
    for index = 1, 2 do
        local alert = _G["AchievementAlertFrame" .. index]
        if alert and alert:IsShown() and alert:GetTop() then
            bottom = math.max(bottom, alert:GetTop() + 10)
        end
    end
    toast:ClearAllPoints()
    toast:SetPoint("BOTTOM", UIParent, "BOTTOM", 0, bottom)
    toast.shine:ClearAllPoints()
    toast.shine:SetPoint("BOTTOMLEFT", 0, 3)
    toast.shine:SetAlpha(0)
    toast.now, toast.hold = 0, nil
    toast:SetAlpha(0)
    toast:Show()
    WQ.PlayFile("Complete")
end

function WQ:ShowToast(done)
    if not toast then
        CreateToast()
    end
    queue[#queue + 1] = done
    if not toast:IsShown() then
        ShowNext()
    end
end

function WQ.GetToast()
    return toast, rewards
end

WQ:Listen("DONE", function(done)
    WQ:ShowToast(done)
end)
