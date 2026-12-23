--[[
    DC-Progression Path\Data.lua
    ============================

    Client side of the Path of Chaos (server module PATH, DC/Progression/Path): the book of
    tasks and milestones, this account's progress, and the claims that pay Shop Points.

    The server decides everything. This file keeps a copy of what it was told and works out
    what to draw; a claim only ever asks.

    The book is static data, cached in saved variables by revision, so a login normally costs
    one short exchange. Progress is account-wide and is asked for fresh every login, and again
    whenever the window opens.

    DCPath stays the global it was in the standalone DC-Path addon: DC-Welcome's addon hub and
    other addons reach the Path through it.

    A task can also add prestige talent points to the account (wire key tp). They count when the
    task completes, so a task that pays nothing else has nothing to claim: the server marks it
    collected as it completes. A book that carries talent points is where the prestige feats live;
    an older server keeps them on the prestige Feats page instead (Prestige\Feats.lua).
]]

local P = DCProgression

DCPath = {}
local Path = DCPath
local Protocol = DCAddonProtocol
local MODULE = Protocol.Module.PATH
local Op = Protocol.Opcode.Path

local FLAG_COMPLETED, FLAG_CLAIMED = 1, 2

-- How long after entering the world to ask: the protocol's handshake goes first.
local LOGIN_REQUEST_DELAY = 2
-- A login credits every milestone at once, one server update per objective. Everything that
-- lands inside this window becomes one toast.
local TOAST_GATHER_SECONDS = 0.5

Path.enabled = true
Path.categories = {}
Path.tasks = {}
Path.taskById = {}
Path.tasksByCategory = {}
Path.state = {}
Path.points = 0
Path.earned = 0
Path.revision = 0
Path.stateLoaded = false

local function Print(text)
    DEFAULT_CHAT_FRAME:AddMessage("|cffFFCC00Path of Chaos:|r " .. text)
end
Path.Print = Print

-- ============================================================================
-- The book
-- ============================================================================

local function ReadCategory(raw)
    return {
        id = raw.i,
        name = raw.n,
        description = raw.d,
        icon = raw.k,
    }
end

local function ReadTask(raw)
    return {
        id = raw.i,
        category = raw.c,
        name = raw.n,
        description = raw.d,
        icon = raw.k,
        objective = raw.y,
        target = raw.g,
        prev = raw.v,
        points = raw.p,
        itemId = raw.ri,
        itemCount = raw.rn,
        collectionType = raw.ct,
        collectionEntry = raw.ce,
        talentPoints = raw.tp,
    }
end

function Path:UseCatalog(revision, categories, tasks)
    self.revision = revision
    self.categories = categories
    self.tasks = tasks
    self.taskById = {}
    self.tasksByCategory = {}
    self.talentTaskCount = 0

    for _, category in ipairs(categories) do
        self.tasksByCategory[category.id] = {}
    end

    for _, task in ipairs(tasks) do
        self.taskById[task.id] = task
        local list = self.tasksByCategory[task.category]
        if list then
            list[#list + 1] = task
        end
        if (task.talentPoints or 0) > 0 then
            self.talentTaskCount = self.talentTaskCount + 1
        end
    end
end

-- The prestige feats live in this book once it carries talent points.
function Path:CarriesTalentPoints()
    return (self.talentTaskCount or 0) > 0
end

-- Where the feats are: the category holding the most tasks that pay talent points (the first of
-- equals). A few other tasks pay some too, Hardcore Legend among them.
function Path:FeatCategory()
    local best, bestCount = nil, 0
    for _, category in ipairs(self.categories) do
        local count = 0
        for _, task in ipairs(self.tasksByCategory[category.id] or {}) do
            if (task.talentPoints or 0) > 0 then
                count = count + 1
            end
        end
        if count > bestCount then
            best, bestCount = category.id, count
        end
    end
    return best
end

-- What a claim hands out. Talent points are counted on completion and are not part of it.
function Path:HasClaimable(task)
    return (task.points or 0) > 0 or task.itemId ~= nil or task.collectionType ~= nil
end

local function SaveCatalog()
    P:GetDB().pathCatalog = {
        revision = Path.revision,
        categories = Path.categories,
        tasks = Path.tasks,
    }
end

local function LoadSavedCatalog()
    local saved = P:GetDB().pathCatalog
    if type(saved) == "table" and type(saved.tasks) == "table" and type(saved.categories) == "table" then
        Path:UseCatalog(saved.revision or 0, saved.categories, saved.tasks)
    end
end

-- ============================================================================
-- Reading the state
-- ============================================================================

local function FlagsOf(taskId)
    local entry = Path.state[taskId]
    return entry and entry.flags or 0
end

function Path:IsCompleted(taskId)
    return bit.band(FlagsOf(taskId), FLAG_COMPLETED) ~= 0
end

function Path:IsClaimed(taskId)
    return bit.band(FlagsOf(taskId), FLAG_CLAIMED) ~= 0
end

function Path:GetProgress(task)
    local entry = self.state[task.id]
    local progress = entry and entry.progress or 0
    if self:IsCompleted(task.id) then
        progress = task.target
    end
    return math.min(progress, task.target), task.target
end

-- A task opens once the one before it is complete. A prerequisite the book no longer has
-- locks nothing; the server reads it the same way.
function Path:IsLocked(task)
    local prev = task.prev
    return prev ~= nil and prev ~= 0 and self.taskById[prev] ~= nil and not self:IsCompleted(prev)
end

function Path:CanClaim(task)
    return self:IsCompleted(task.id) and not self:IsClaimed(task.id) and not self:IsLocked(task)
end

function Path:GetCategoryProgress(categoryId)
    local claimed, claimable = 0, 0
    local tasks = self.tasksByCategory[categoryId] or {}
    for _, task in ipairs(tasks) do
        if self:IsClaimed(task.id) then
            claimed = claimed + 1
        elseif self:CanClaim(task) then
            claimable = claimable + 1
        end
    end
    return claimed, #tasks, claimable
end

function Path:GetTotals()
    local claimed, claimable = 0, 0
    for _, task in ipairs(self.tasks) do
        if self:IsClaimed(task.id) then
            claimed = claimed + 1
        elseif self:CanClaim(task) then
            claimable = claimable + 1
        end
    end
    return claimed, #self.tasks, claimable
end

-- The open tasks nearest to done, for the overview: unlocked, not yet complete, the largest
-- share of their target first. Ties keep the book's order, so a fresh account sees the first
-- tasks of the book.
function Path:GetClosestTasks(count)
    local candidates = {}
    for index, task in ipairs(self.tasks) do
        if not self:IsCompleted(task.id) and not self:IsLocked(task) then
            local progress, target = self:GetProgress(task)
            candidates[#candidates + 1] = {
                task = task,
                share = target > 0 and progress / target or 0,
                index = index,
            }
        end
    end

    table.sort(candidates, function(a, b)
        if a.share ~= b.share then
            return a.share > b.share
        end
        return a.index < b.index
    end)

    local result = {}
    for index = 1, math.min(count, #candidates) do
        result[index] = candidates[index].task
    end
    return result
end

-- ============================================================================
-- Requests
-- ============================================================================

function Path:RequestCatalog()
    Protocol:Request(MODULE, Op.CMSG_GET_CATALOG, { rev = self.revision })
end

function Path:RequestState()
    Protocol:Request(MODULE, Op.CMSG_GET_STATE, {})
end

function Path:Claim(taskId)
    Protocol:Request(MODULE, Op.CMSG_CLAIM, { id = taskId })
end

function Path:ClaimAll()
    Protocol:Request(MODULE, Op.CMSG_CLAIM_ALL, {})
end

-- Opening the window asks for fresh state, which also makes the server recount the collection.
P:OnOpen(function()
    Path:RequestState()
    if #Path.tasks == 0 then
        Path:RequestCatalog()
    end
end)

-- ============================================================================
-- Toasts
-- ============================================================================

local pendingToast = {}

local function ShowPendingToast()
    local count = #pendingToast
    if count == 0 then
        return
    end

    local title, text, icon
    if count == 1 then
        local task = pendingToast[1]
        local talent = task.talentPoints or 0
        if talent > 0 then
            title = ("Path of Chaos: +%d talent %s"):format(talent, talent == 1 and "point" or "points")
        else
            title = "Path of Chaos: task complete"
        end
        text = task.name
        icon = task.icon
    else
        title = "Path of Chaos"
        text = count .. " tasks complete"
        icon = "INV_Misc_Coin_16"
    end

    pendingToast = {}
    P:ShowToast(title, text, icon, "path")
end

local toastTimer = CreateFrame("Frame")
toastTimer:Hide()
toastTimer:SetScript("OnUpdate", function(self, elapsed)
    self.remaining = self.remaining - elapsed
    if self.remaining <= 0 then
        self:Hide()
        ShowPendingToast()
    end
end)

local function QueueToast(task)
    pendingToast[#pendingToast + 1] = task
    toastTimer.remaining = TOAST_GATHER_SECONDS
    toastTimer:Show()
end

-- ============================================================================
-- Server messages
-- ============================================================================

local catalogPages = nil

local function OnCatalog(data)
    -- The first page starts a fresh book, so an interrupted transfer cannot leave one half old.
    if data.page == 1 or not catalogPages or catalogPages.revision ~= data.rev then
        catalogPages = { revision = data.rev, categories = {}, tasks = {}, received = 0 }
    end
    catalogPages.received = catalogPages.received + 1

    for _, raw in ipairs(data.c or {}) do
        catalogPages.categories[#catalogPages.categories + 1] = ReadCategory(raw)
    end

    for _, raw in ipairs(data.t or {}) do
        catalogPages.tasks[#catalogPages.tasks + 1] = ReadTask(raw)
    end

    if data.page >= data.pages then
        local book = catalogPages
        catalogPages = nil
        -- A book with a page missing is not kept: it would be saved as complete under the new revision.
        if book.received == data.pages then
            Path:UseCatalog(book.revision, book.categories, book.tasks)
            SaveCatalog()
            Path:NotifyChanged()
        end
    end
end

local function OnCatalogCurrent()
    Path:NotifyChanged()
end

local function ApplyEntry(row)
    Path.state[row[1]] = { progress = row[2], flags = row[3] }
end

-- The shop draws this balance too, and may be open while a reward is claimed.
local function SyncCollectionBalance()
    local collection = rawget(_G, "DCCollection")
    if not collection or type(collection.currency) ~= "table" then
        return
    end

    collection.currency.points = Path.points
    if type(collection.UpdateShopUI) == "function" then
        collection:UpdateShopUI()
    end
end

local function OnState(data)
    local firstState = not Path.stateLoaded

    Path.enabled = data.enabled ~= false
    Path.points = data.points or 0
    Path.earned = data.earned or 0
    Path.state = {}
    for _, row in ipairs(data.t or {}) do
        ApplyEntry(row)
    end
    Path.stateLoaded = true
    SyncCollectionBalance()

    if firstState and Path.enabled then
        local _, _, claimable = Path:GetTotals()
        if claimable == 1 then
            Print("1 reward is ready to collect. Type |cffffffff/path|r.")
        elseif claimable > 1 then
            Print(("%d rewards are ready to collect. Type |cffffffff/path|r."):format(claimable))
        end
    end

    Path:NotifyChanged()
end

local function OnTaskUpdate(data)
    Path.points = data.points or Path.points
    SyncCollectionBalance()

    for _, row in ipairs(data.u or {}) do
        local wasCompleted = Path:IsCompleted(row[1])
        ApplyEntry(row)

        local task = Path.taskById[row[1]]
        if task and not wasCompleted and Path:IsCompleted(row[1]) then
            QueueToast(task)
        end
    end

    Path:NotifyChanged()
end

local function OnClaimResult(data)
    Path.points = data.points or Path.points
    SyncCollectionBalance()

    for _, taskId in ipairs(data.ids or {}) do
        local entry = Path.state[taskId] or { progress = 0, flags = FLAG_COMPLETED }
        entry.flags = bit.bor(entry.flags, FLAG_COMPLETED, FLAG_CLAIMED)
        Path.state[taskId] = entry
    end

    if data.ok and (data.paid or 0) > 0 then
        Print(("You earned |cffffffff%d|r Shop Points."):format(data.paid))
    elseif data.ok then
        Print("Reward collected.")
    elseif data.msg and data.msg ~= "" then
        Print(data.msg)
    end

    Path:NotifyChanged()
end

Protocol:RegisterHandler(MODULE, Op.SMSG_CATALOG, OnCatalog)
Protocol:RegisterHandler(MODULE, Op.SMSG_CATALOG_CURRENT, OnCatalogCurrent)
Protocol:RegisterHandler(MODULE, Op.SMSG_STATE, OnState)
Protocol:RegisterHandler(MODULE, Op.SMSG_TASK_UPDATE, OnTaskUpdate)
Protocol:RegisterHandler(MODULE, Op.SMSG_CLAIM_RESULT, OnClaimResult)

function Path:NotifyChanged()
    P:NotifyChanged("path")
end

-- The window, on the Path page.
function Path:Toggle()
    P:Toggle("path")
end

function Path:Open()
    P:Open("path")
end

-- ============================================================================
-- Login
-- ============================================================================

P:OnLoad(LoadSavedCatalog)

local loginTimer = CreateFrame("Frame")
loginTimer:RegisterEvent("PLAYER_ENTERING_WORLD")
loginTimer:SetScript("OnEvent", function(self)
    -- Once: a loading screen changes nothing the server would not push on its own.
    self:UnregisterEvent("PLAYER_ENTERING_WORLD")
    self.remaining = LOGIN_REQUEST_DELAY
    self:SetScript("OnUpdate", function(timer, elapsed)
        timer.remaining = timer.remaining - elapsed
        if timer.remaining <= 0 then
            timer:SetScript("OnUpdate", nil)
            Path:RequestCatalog()
            Path:RequestState()
        end
    end)
end)
