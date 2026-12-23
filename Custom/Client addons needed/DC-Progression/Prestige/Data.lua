--[[
    DC-Progression Prestige\Data.lua
    ================================

    Prestige talents, the reward track and feats: the state the three prestige pages draw.
    Moved here from DC-Welcome's PrestigeTalents.lua; the server side and the wire are unchanged.

    Server side: src/server/scripts/DC/Progression/Prestige/dc_prestige_talents.cpp,
    addon module PRES:
      CMSG 0x03 GET_TALENTS, 0x05 RESET_TALENTS, 0x06 GET_CHALLENGES, 0x07 GET_REWARDS,
           0x08 CLAIM_REWARD {threshold}, 0x09 APPLY_TALENTS {ranks = {{id, rank}, ...}}
      SMSG 0x13 TALENTS, 0x14 TALENT_RESULT, 0x15 CHALLENGES, 0x16 REWARDS, 0x17 CHALLENGE_EARNED

    - Points are earned account-wide: one per prestige level on any character, plus the points of
      every completed feat (an achievement; the server calls them challenges). Each character
      spends the pool on its own, up to the server's spend cap.
    - The account total also unlocks the reward track, claimed once per account.
    - Tree changes are staged locally (left click adds, right click removes a staged point) and
      committed with Apply; Undo drops them, Reset refunds everything.
    - Trees, talents, feats and rewards come from the server; nothing is hard-coded here.

    "Feats" is a name on the client only. "Challenge" already means the Challenge Modes and the
    Iron, Speed and Solo prestige challenges, and the Path of Chaos counts those.

    Since the feats moved into the Path of Chaos (dc_path_tasks.reward_talent_points) the server
    sends them as Path tasks, the Path announces them, and the Feats page hides. Everything here
    about feats is for a server from before that move.
]]

local P = DCProgression
local PT = {}
P.Prestige = PT

local MODULE = "PRES"
local CMSG_GET_TALENTS = 0x03
local CMSG_RESET_TALENTS = 0x05
local CMSG_GET_CHALLENGES = 0x06
local CMSG_GET_REWARDS = 0x07
local CMSG_CLAIM_REWARD = 0x08
local CMSG_APPLY_TALENTS = 0x09
local SMSG_TALENTS = 0x13
local SMSG_TALENT_RESULT = 0x14
local SMSG_CHALLENGES = 0x15
local SMSG_REWARDS = 0x16
local SMSG_CHALLENGE_EARNED = 0x17

-- Where the prestige pages lay out their content, in window coordinates.
PT.CONTENT_LEFT = 20
PT.CONTENT_TOP = -52
PT.CONTENT_WIDTH = P.WINDOW_WIDTH - 40
PT.CONTENT_HEIGHT = 480

-- =============================================================================
-- State
-- =============================================================================

PT.state = {
    loaded = false,
    enabled = true,
    prestigePoints = 0,
    challengePoints = 0,
    accountPoints = 0,
    spendCap = 0,
    spent = 0,
    resetCost = 0,
    trees = {},
    talents = {},
    byId = {},
    staged = {},        -- talent id -> staged rank (only entries above the committed rank)
}

PT.challenges = {
    loaded = false,
    list = {},
    categories = {},    -- ordered { name, items = {...} }
}

PT.rewards = {
    loaded = false,
    accountPoints = 0,
    list = {},
}

PT.selectedTree = 0
PT.selectedCategory = nil

-- =============================================================================
-- Requests
-- =============================================================================

local function Request(opcode, payload)
    local protocol = rawget(_G, "DCAddonProtocol")
    if protocol and protocol.Request then
        protocol:Request(MODULE, opcode, payload or {})
    end
end

function PT:RequestAll()
    Request(CMSG_GET_TALENTS)
    -- The Feats page hides once the feats are tasks of the Path.
    if not DCPath:CarriesTalentPoints() then
        Request(CMSG_GET_CHALLENGES)
    end
    Request(CMSG_GET_REWARDS)
end

function PT:ClaimReward(threshold)
    Request(CMSG_CLAIM_REWARD, { threshold = threshold })
end

function PT:ResetTalents()
    Request(CMSG_RESET_TALENTS)
end

P:OnOpen(function()
    PT:RequestAll()
end)

-- =============================================================================
-- Tree staging
-- =============================================================================

function PT:GetRank(talent)
    return self.state.staged[talent.id] or talent.rank
end

function PT:StagedSpent()
    local spent = 0
    for _, talent in ipairs(self.state.talents) do
        spent = spent + self:GetRank(talent)
    end
    return spent
end

function PT:StagedTreeSpent(tree)
    local spent = 0
    for _, talent in ipairs(self.state.talents) do
        if talent.tree == tree then
            spent = spent + self:GetRank(talent)
        end
    end
    return spent
end

function PT:Unspent()
    return math.max(0, self.state.spendCap - self:StagedSpent())
end

-- What this character could still spend on the server, staged points aside.
function PT:CommittedUnspent()
    return math.max(0, self.state.spendCap - self.state.spent)
end

function PT:HasChanges()
    return next(self.state.staged) ~= nil
end

-- A node unlocks when it has no prerequisites or ANY prerequisite is maxed.
function PT:IsUnlocked(talent)
    if #talent.prereqs == 0 then
        return true
    end
    for _, prereqId in ipairs(talent.prereqs) do
        local prereq = self.state.byId[prereqId]
        if prereq and self:GetRank(prereq) >= prereq.maxRank then
            return true
        end
    end
    return false
end

function PT:CanIncrease(talent)
    local s = self.state
    return s.loaded and s.enabled
        and self:GetRank(talent) < talent.maxRank
        and self:Unspent() > 0
        and self:IsUnlocked(talent)
end

function PT:CanDecrease(talent)
    local staged = self.state.staged[talent.id]
    if not staged or staged <= talent.rank then
        return false
    end

    -- Removing the point must not strand a node that depends on this one.
    self.state.staged[talent.id] = staged - 1
    local ok = true
    for _, other in ipairs(self.state.talents) do
        if self:GetRank(other) > 0 and not self:IsUnlocked(other) then
            ok = false
            break
        end
    end
    self.state.staged[talent.id] = staged
    return ok
end

function PT:Stage(talent, delta)
    local newRank = self:GetRank(talent) + delta
    if newRank <= talent.rank then
        self.state.staged[talent.id] = nil
    else
        self.state.staged[talent.id] = newRank
    end
    P:SetStatus("")
    P:RefreshWindow()
end

function PT:ApplyStaged()
    if not self:HasChanges() then
        return
    end

    local ranks = {}
    for id, rank in pairs(self.state.staged) do
        ranks[#ranks + 1] = { id = id, rank = rank }
    end
    self.awaitingApply = true
    Request(CMSG_APPLY_TALENTS, { ranks = ranks })
    P:RefreshWindow()
end

function PT:UndoStaged()
    wipe(self.state.staged)
    P:SetStatus("")
    P:RefreshWindow()
end

-- =============================================================================
-- Reward track
-- =============================================================================

function PT:ClaimableRewards()
    local count = 0
    if not self.rewards.loaded then
        return 0
    end
    for _, reward in ipairs(self.rewards.list) do
        if not reward.claimed and self.rewards.accountPoints >= reward.threshold then
            count = count + 1
        end
    end
    return count
end

-- The first reward the account has not reached yet, or nil.
function PT:NextReward()
    for _, reward in ipairs(self.rewards.list) do
        if self.rewards.accountPoints < reward.threshold then
            return reward
        end
    end
    return nil
end

-- =============================================================================
-- Unviewed feats (badge)
-- =============================================================================

-- Feats are account-wide, and so are the saved variables.
local function GetFeatDB()
    local db = P:GetDB()
    db.feats = db.feats or {}
    db.feats.unviewed = db.feats.unviewed or {}
    return db.feats
end
PT.GetFeatDB = GetFeatDB

-- DC-Welcome kept the marks before this addon took the prestige window over.
local function TakeOverWelcomeMarks()
    local welcomeDB = rawget(_G, "DCWelcomeDB")
    local old = type(welcomeDB) == "table" and type(welcomeDB.prestigeChallenges) == "table"
        and welcomeDB.prestigeChallenges.unviewed
    if type(old) ~= "table" then
        return
    end

    local unviewed = GetFeatDB().unviewed
    for id, marked in pairs(old) do
        if marked then
            unviewed[id] = true
        end
    end
    welcomeDB.prestigeChallenges = nil
end

P:OnLoad(TakeOverWelcomeMarks)

function PT:IsUnviewed(id)
    return GetFeatDB().unviewed[id] == true
end

function PT:HasUnviewed(category)
    local unviewed = GetFeatDB().unviewed
    for id in pairs(unviewed) do
        if not category then
            return true
        end
        for _, item in ipairs(category.items) do
            if item.id == id then
                return true
            end
        end
    end
    return false
end

function PT:MarkCategoryViewed(category)
    local unviewed = GetFeatDB().unviewed
    local changed = false
    for _, item in ipairs(category.items) do
        if unviewed[item.id] then
            unviewed[item.id] = nil
            changed = true
        end
    end
    if changed then
        P:UpdateBadges()
    end
end

-- =============================================================================
-- Protocol handlers
-- =============================================================================

local function OnTalents(data)
    if type(data) ~= "table" then
        return
    end

    local s = PT.state
    s.enabled = data.enabled ~= false
    s.loaded = data.loaded == true
    -- Asked too early after the login: the server sends only the talents again by itself.
    if s.loaded and PT.rewards.notReady then
        PT.rewards.notReady = nil
        Request(CMSG_GET_REWARDS)
    end
    s.prestigePoints = tonumber(data.prestigePoints) or 0
    s.challengePoints = tonumber(data.challengePoints) or 0
    s.accountPoints = tonumber(data.accountPoints) or 0
    s.spendCap = tonumber(data.spendCap) or 0
    s.spent = tonumber(data.spent) or 0
    s.resetCost = tonumber(data.resetCost) or 0
    s.trees = type(data.trees) == "table" and data.trees or {}
    s.talents = {}
    s.byId = {}

    if type(data.talents) == "table" then
        for _, t in ipairs(data.talents) do
            local prereqs = {}
            if type(t.prereqs) == "table" then
                for _, id in ipairs(t.prereqs) do
                    prereqs[#prereqs + 1] = tonumber(id)
                end
            end
            local talent = {
                id = tonumber(t.id) or 0,
                tree = tonumber(t.tree) or 0,
                row = tonumber(t.row) or 1,
                col = tonumber(t.col) or 1,
                maxRank = tonumber(t.maxRank) or 1,
                rank = tonumber(t.rank) or 0,
                prereqs = prereqs,
                name = t.name or "?",
                desc = t.desc or "",
                value = tonumber(t.value) or 0,
                icon = t.icon,
            }
            s.talents[#s.talents + 1] = talent
            s.byId[talent.id] = talent
        end
    end

    -- After an apply the server state is authoritative; otherwise keep staged
    -- ranks that are still above the committed ones.
    if PT.awaitingApply then
        PT.awaitingApply = false
        wipe(s.staged)
    else
        for id, rank in pairs(s.staged) do
            local talent = s.byId[id]
            if not talent or rank <= talent.rank then
                s.staged[id] = nil
            end
        end
    end

    P:NotifyChanged("prestige")
end

local function OnTalentResult(data)
    if type(data) ~= "table" then
        return
    end

    if data.ok then
        P:SetStatus("")
        if data.action == "claim" then
            UIErrorsFrame:AddMessage("Reward claimed - check your mailbox!", 0.3, 1, 0.3)
        end
    else
        PT.awaitingApply = false
        P:SetStatus(data.error or "")
        P:RefreshWindow()
    end
end

local function OnChallenges(data)
    if type(data) ~= "table" then
        return
    end

    local c = PT.challenges
    c.loaded = data.loaded == true
    c.list = {}
    c.categories = {}
    local byName = {}

    if type(data.challenges) == "table" then
        for _, entry in ipairs(data.challenges) do
            local item = {
                id = tonumber(entry.id) or 0,
                points = tonumber(entry.points) or 0,
                category = entry.category or "General",
                completed = entry.completed == true,
            }
            c.list[#c.list + 1] = item
            local category = byName[item.category]
            if not category then
                category = { name = item.category, items = {} }
                byName[item.category] = category
                c.categories[#c.categories + 1] = category
            end
            category.items[#category.items + 1] = item
        end
    end

    P:NotifyChanged("prestige")
end

local function OnRewards(data)
    if type(data) ~= "table" then
        return
    end

    local r = PT.rewards
    r.loaded = data.loaded == true
    r.notReady = not r.loaded
    r.accountPoints = tonumber(data.accountPoints) or 0
    r.list = {}
    if type(data.rewards) == "table" then
        for _, entry in ipairs(data.rewards) do
            r.list[#r.list + 1] = {
                threshold = tonumber(entry.threshold) or 0,
                item = tonumber(entry.item) or 0,
                count = tonumber(entry.count) or 1,
                type = entry.type,
                name = entry.name or "",
                quality = tonumber(entry.quality) or 1,
                claimed = entry.claimed == true,
            }
        end
    end

    P:NotifyChanged("prestige")
end

local function OnChallengeEarned(data)
    if type(data) ~= "table" then
        return
    end

    -- Feats in the Path's book raise the Path's own toast as their task completes; this only
    -- has to bring the point totals up to date.
    if DCPath:CarriesTalentPoints() then
        if P:IsOpen() then
            PT:RequestAll()
        end
        return
    end

    local id = tonumber(data.id)
    local points = tonumber(data.points) or 0
    if id then
        GetFeatDB().unviewed[id] = true
    end

    local name, icon
    if id then
        local _
        _, name, _, _, _, _, _, _, _, icon = GetAchievementInfo(id)
    end
    P:ShowToast(("Prestige feat: +%d talent %s"):format(points, points == 1 and "point" or "points"),
        name or "Feat complete", icon or "Achievement_Quests_Completed_08", "feats")

    if P:IsOpen() then
        PT:RequestAll()
    end
    P:UpdateBadges()
end

local protocol = rawget(_G, "DCAddonProtocol")
if protocol and protocol.RegisterHandler then
    protocol:RegisterHandler(MODULE, SMSG_TALENTS, OnTalents)
    protocol:RegisterHandler(MODULE, SMSG_TALENT_RESULT, OnTalentResult)
    protocol:RegisterHandler(MODULE, SMSG_CHALLENGES, OnChallenges)
    protocol:RegisterHandler(MODULE, SMSG_REWARDS, OnRewards)
    protocol:RegisterHandler(MODULE, SMSG_CHALLENGE_EARNED, OnChallengeEarned)
end

StaticPopupDialogs["DC_PRESTIGE_TALENTS_RESET"] = {
    text = "Refund all prestige talent points on this character?\nCost: %s",
    button1 = YES,
    button2 = NO,
    OnAccept = function()
        PT:ResetTalents()
    end,
    timeout = 0,
    whileDead = true,
    hideOnEscape = true,
}

-- =============================================================================
-- The old entry points
-- =============================================================================

-- DC-Welcome owned the prestige window, and DC-QOS's talent frame and the Challenge Mode Manager
-- open it through DCWelcome.PrestigeTalents with the old page numbers: 1 Reward Track,
-- 2 Challenges, 3 Tree.
local LEGACY_PAGES = { [1] = "rewards", [2] = "feats", [3] = "talents" }

function PT:Open(page)
    local id = LEGACY_PAGES[page] or (type(page) == "string" and P.pages[page] and page) or "talents"

    -- Feats the Path carries are a category of the Path.
    if id == "feats" and not P:IsPageAvailable("feats") then
        local category = DCPath:FeatCategory()
        if category then
            DCPath:ShowCategory(category)
            return
        end
        id = "talents"
    end

    P:Open(id)
end

function PT:Toggle()
    P:Toggle("talents")
end

local welcome = rawget(_G, "DCWelcome")
if type(welcome) == "table" then
    welcome.PrestigeTalents = PT
end
