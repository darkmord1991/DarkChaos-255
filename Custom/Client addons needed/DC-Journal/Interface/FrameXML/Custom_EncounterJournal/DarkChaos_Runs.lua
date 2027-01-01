-- =====================================================================
--  DarkChaos_Runs.lua
--  The run tracker: how long you need for a dungeon or raid, when every
--  boss fell, how often you have cleared it.
--
--  It listens to the boss tracker (DCBossTracker.lua, so the .toc loads this
--  file after it): the server sends the list of bosses when you come in and
--  one report for every kill. The clock starts with your first fight and
--  stops with the last boss of the page (DCJournal.lastBoss). Out of the
--  instance it goes on for a quarter of an hour, so that running back after a
--  death counts; a longer break does not.
--
--  Shown: the clock and the time of every kill on the boss tracker, one line
--  in the chat at the end, and in the journal a line on the page of the
--  instance with a tooltip, a check at the dead bosses of the instance you are
--  in and at the pages you have cleared. "/dcbosses time" hides the clock.
--
--  DCJournalDB.runs["Name-Realm"] = {
--    list   = { run, ... }    the newest last, KEPT for every map and difficulty
--    totals = { [map] = { [difficulty] = { label, last, runs = { [page] = n },
--               kills = { [report] = { n, best, name } } } } }
--  }
--  run = { m, d, label, level, at, start, seen, deaths, open, pages = { [page] = true },
--          kills = { [report] = seconds }, clear = { [page] = seconds }, had = { [report] = true } }
--  Reports are rows of DungeonEncounter.dbc; -1 second = killed, but nobody saw
--  when; had = dead before you came. Keystone runs have their own records in
--  DC-MythicPlus and are left out.
-- =====================================================================

DCJournal = DCJournal or {}
DCJournal.lastBoss = DCJournal.lastBoss or {}

local T = DCBossTracker
local BREAK = 15 * 60           -- seconds out of the instance that still belong to the run
local FORGET = 14 * 24 * 3600   -- a raid that nobody finished
local KEPT, LISTED = 10, 5      -- runs of one map and difficulty: in the memory, in the tooltip
local GREY, GREEN = "|cff808080", "|cff59ff59"

local run                       -- the run you are in
local ticker = CreateFrame("Frame")
ticker:Hide()

local function Store()
    DCJournalDB = DCJournalDB or {}
    DCJournalDB.runs = DCJournalDB.runs or {}
    local me = (UnitName("player") or "?") .. "-" .. (GetRealmName() or "?")
    local mine = DCJournalDB.runs[me] or { list = {}, totals = {} }
    DCJournalDB.runs[me] = mine
    return mine
end

function DCJournal.RunTimeShown()
    return not (DCJournalDB and DCJournalDB.hideRunTime)
end

function DCJournal.ShowRunTime(shown)
    DCJournalDB = DCJournalDB or {}
    DCJournalDB.hideRunTime = not shown or nil
    T.Layout()
end

local function Clock(seconds)
    if seconds < 3600 then return T.FormatClock(seconds) end
    return string.format("%d:%02d:%02d", math.floor(seconds / 3600), math.floor(seconds / 60) % 60, seconds % 60)
end

local pageOfBoss, pagesOfMap

local function Index()
    if pageOfBoss then return end
    pageOfBoss, pagesOfMap = {}, {}
    for page, last in pairs(DCJournal.lastBoss) do
        pagesOfMap[last.map] = pagesOfMap[last.map] or {}
        table.insert(pagesOfMap[last.map], page)
        for _, boss in ipairs(JOURNALENCOUNTER[page] or {}) do pageOfBoss[boss[1]] = page end
    end
end

-- The bosses of the journal a report stands for; more than one when only one of them comes, or one for each faction.
local function BossesOf(report)
    local ids = DCJournal.encounterBoss[report]
    return type(ids) == "number" and { ids } or ids or {}
end

-- Is it always the same boss? The journal has some twice, one for each expansion.
local function OneName(ids)
    for index = 2, #ids do
        if EJ_GetEncounterInfo(ids[index]) ~= EJ_GetEncounterInfo(ids[1]) then return false end
    end
    return true
end

-- One map can have several pages, one for each wing. A boss without a page (a prisoner of the Violet Hold) belongs to the only one.
local function PageOf(report, map)
    Index()
    local pages = pagesOfMap[map]
    return pageOfBoss[BossesOf(report)[1]] or pages and #pages == 1 and pages[1] or nil
end

local function Ends(page, report)
    local last = DCJournal.lastBoss[page]
    for _, id in ipairs(last and last.reports or {}) do
        if id == report then return true end
    end
    return false
end

-- Whoever sees the last boss of a page dead has been through it: DarkChaos_Lock.lua opens it, for all characters.
local function Seen(report, map)
    local page = PageOf(report, map)
    if page and Ends(page, report) then DCJournal.OpenPage(page, "killed") end
end

function DCJournal.OpenPage(page, how)
    DCJournalDB = DCJournalDB or {}
    DCJournalDB.opened = DCJournalDB.opened or {}
    if DCJournalDB.opened[page] ~= "killed" then DCJournalDB.opened[page] = how end
end

-- ---------------------------------------------------------------------
--  The runs
-- ---------------------------------------------------------------------
local function Close(old)
    old.open, old.had = nil, nil
    if old == run then run = nil end
    local list, same = Store().list, 0
    for index = #list, 1, -1 do
        local other = list[index]
        if other == old and not next(old.kills) then
            table.remove(list, index)
        elseif other.m == old.m and other.d == old.d then
            same = same + 1
            if same > KEPT then table.remove(list, index) end
        end
    end
end

local function Open(map, difficulty, dead, now)
    local list = Store().list
    for index = #list, 1, -1 do
        local old = list[index]
        if old and old.open and now - old.seen > (next(old.kills) and FORGET or BREAK) then Close(old) end
    end
    run = { m = map, d = difficulty, label = T.DifficultyLabel(), level = UnitLevel("player"), at = now, seen = now, deaths = 0,
        open = true, pages = {}, kills = {}, clear = {}, had = dead }
    table.insert(list, run)
end

-- Still the same instance: nobody whom this run has seen dead lives again.
local function Same(old, dead, gap)
    local any = false
    for _, set in ipairs({ old.kills, old.had or {} }) do
        for report in pairs(set) do
            if not dead[report] then return false end
            any = true
        end
    end
    return any or gap <= BREAK
end

local function Say(page, seconds, before)
    if not seconds or not DCJournal.RunTimeShown() then return end
    local text = string.format(DCEJ_RUNS_SAY, EJ_GetInstanceInfo(page) or "", Clock(seconds))
    if before then
        text = text .. " " .. string.format(seconds < before and DCEJ_RUNS_SAY_NEW or DCEJ_RUNS_SAY_BEST, Clock(before))
    end
    DEFAULT_CHAT_FRAME:AddMessage("|cff00ff00[DC]|r " .. text)
end

local function Kill(report, seenIt)
    if not run or run.kills[report] or run.had[report] then return end
    local now, page = time(), PageOf(report, run.m)
    run.start, run.seen = run.start or run.at, now
    local seconds = seenIt and now - run.start or nil
    run.kills[report] = seconds or -1

    local totals = Store().totals
    totals[run.m] = totals[run.m] or {}
    local total = totals[run.m][run.d] or { runs = {}, kills = {} }
    totals[run.m][run.d] = total
    total.label, total.last = run.label, now
    if page and not run.pages[page] then
        run.pages[page] = true
        total.runs[page] = (total.runs[page] or 0) + 1
    end

    -- no record for whoever came when some of the bosses were dead
    local whole = seconds ~= nil
    for dead in pairs(run.had) do
        if PageOf(dead, run.m) == page then whole = false end
    end
    local kill = total.kills[report] or { n = 0 }
    total.kills[report] = kill
    local before = kill.best
    kill.n = kill.n + 1
    if whole and (not before or seconds < before) then kill.best = seconds end
    local index = T.state.byId[report]
    kill.name = index and T.state.bosses[index].name or kill.name

    if page and Ends(page, report) then
        run.clear[page] = seconds or -1
        Say(page, whole and seconds or nil, before)
        if #pagesOfMap[run.m] > 1 then              -- the next wing is a run of its own
            local map, difficulty, dead = run.m, run.d, {}
            for _, boss in ipairs(T.state.bosses) do dead[boss.id] = boss.killed or nil end
            dead[report] = true
            Close(run)
            Open(map, difficulty, dead, now)
        end
    end
end

local function Leave()
    if run then run.seen = time() end
    run = nil
    ticker:Hide()
end

local function Arrive()
    local state = T.state
    if not state.mapId or #state.bosses == 0 then return Leave() end
    local dead = {}
    for _, boss in ipairs(state.bosses) do
        if boss.killed then
            dead[boss.id] = true
            Seen(boss.id, state.mapId)
        end
    end
    if run and (run.m ~= state.mapId or run.d ~= state.difficulty) or T.mplus.active then Leave() end
    if T.mplus.active then return end

    local now, found, gap = time(), run, 0
    if not found then
        for _, old in ipairs(Store().list) do
            if old.open and old.m == state.mapId and old.d == state.difficulty then found = old end
        end
        gap = found and now - found.seen or 0
    end
    if found and not Same(found, dead, gap) then
        Close(found)
        found = nil
    end
    if not found then
        Open(state.mapId, state.difficulty, dead, now)
    else
        run = found
        run.seen = now
        if gap > BREAK and run.start then run.start = run.start + gap end
        for report in pairs(dead) do
            if gap > BREAK then
                run.had[report] = not run.kills[report] or nil
            else
                Kill(report, false)
            end
        end
    end
    if not run.start and UnitAffectingCombat("player") then run.start = now end
end

-- ---------------------------------------------------------------------
--  The clock on the boss tracker
-- ---------------------------------------------------------------------
local function ShowClock()
    local _, done = next(run.clear)
    if done == -1 then done = nil end
    if not done and not run.start then return end
    local label, seconds = T.DifficultyLabel(), done or time() - run.start
    T.stage.sub:SetText((label ~= "" and label .. "   " or "") .. (done and GREEN or "|cffffffff") .. Clock(seconds) .. "|r")
end

local function Decorate()
    local shown = run and T.frame and T.state.mapId and not T.mplus.active and not T.state.collapsed and DCJournal.RunTimeShown()
    if not shown then
        ticker:Hide()
        return
    end
    for index = 1, math.min(#T.state.bosses, T.MAX_LINES) do
        local boss, line = T.state.bosses[index], T.lines[index]
        local seconds = run.kills[boss.id]
        if line and boss.killed and seconds and seconds >= 0 then
            local after = string.format(" %s(%s)|r", GREY, Clock(seconds))
            line.text:SetText(string.format("1/1 %s defeated", boss.name or "") .. after)
            if (line.text:GetStringWidth() or 0) > (line.text:GetWidth() or 0) then line.text:SetText("1/1 " .. (boss.name or "") .. after) end
        end
    end
    ShowClock()
    ticker.wait = 0
    if run.start and not next(run.clear) then ticker:Show() else ticker:Hide() end
end

ticker:SetScript("OnUpdate", function(self, elapsed)
    self.wait = self.wait + elapsed
    if self.wait < 1 then return end
    self.wait = 0
    if run and T.frame:IsShown() then ShowClock() end
end)

-- ---------------------------------------------------------------------
--  What the journal asks
-- ---------------------------------------------------------------------
-- { runs, cleared, best, bestLabel, modes = { { label, runs, cleared, best, last, total } }, last = { run, ... } } of a page, the mode
-- of the last visit first; nil when you never killed anybody there.
function DCJournal.RunsOf(page)
    local last = DCJournal.lastBoss[page]
    if not last then return nil end
    local store, all = Store(), { runs = 0, cleared = 0, modes = {}, last = {} }
    for _, total in pairs(store.totals[last.map] or {}) do
        local mode = { label = total.label, runs = total.runs[page] or 0, cleared = 0, last = total.last, total = total }
        for _, report in ipairs(last.reports) do
            local kill = total.kills[report]
            if kill then
                mode.cleared = mode.cleared + kill.n
                if kill.best and (not mode.best or kill.best < mode.best) then mode.best = kill.best end
            end
        end
        if mode.runs > 0 then
            all.runs, all.cleared = all.runs + mode.runs, all.cleared + mode.cleared
            table.insert(all.modes, mode)
        end
    end
    if all.runs == 0 then return nil end
    table.sort(all.modes, function(a, b) return a.last > b.last end)
    for _, mode in ipairs(all.modes) do             -- of the last visit, unless that one has none yet
        if mode.best and not all.best then all.best, all.bestLabel = mode.best, mode.label end
    end
    for index = #store.list, 1, -1 do
        local old = store.list[index]
        if old.m == last.map and old.pages[page] and #all.last < LISTED then table.insert(all.last, old) end
    end
    return all
end

local function Times(count, once, more)
    return count == 1 and once or string.format(more, count)
end

local function Label(label)
    return label and label ~= "" and label or DCEJ_RUNS_NORMAL
end

local function BestText(all)
    local text = string.format(DCEJ_RUNS_BEST, Clock(all.best))
    return #all.modes > 1 and text .. " (" .. Label(all.bestLabel) .. ")" or text
end

-- The kills of one mode in the order of the path.
local function KillsOf(page, total)
    local number, kills = {}, {}
    for _, boss in ipairs(DCJournal.BossesByNumber(page)) do number[boss.id] = boss end
    for report, kill in pairs(total.kills) do
        local ids, boss = BossesOf(report), nil
        for _, id in ipairs(ids) do boss = boss or number[id] end
        if boss then
            table.insert(kills, { number = boss.number, name = OneName(ids) and boss.name or kill.name or boss.name, n = kill.n, best = kill.best })
        end
    end
    table.sort(kills, function(a, b) return a.number < b.number end)
    return kills
end

local function FillTooltip(page, all)
    GameTooltip:SetText(DCEJ_RUNS_TITLE, 1, 1, 1)
    for _, mode in ipairs(all.modes) do
        GameTooltip:AddDoubleLine(string.format("%s: %s, %s", Label(mode.label), Times(mode.runs, DCEJ_RUNS_ONE, DCEJ_RUNS_MANY),
            string.format(DCEJ_RUNS_OF_THEM, mode.cleared)), mode.best and Clock(mode.best) or "-", nil, nil, nil, 1, 1, 1)
    end

    GameTooltip:AddLine(" ")
    GameTooltip:AddLine(DCEJ_RUNS_LAST, 1, 1, 1)
    for _, old in ipairs(all.last) do
        local text = string.format(DCEJ_RUNS_LINE, date("%d %b %Y", old.at), Label(old.label), old.level or 0)
        if (old.deaths or 0) > 0 then text = text .. ", " .. Times(old.deaths, DCEJ_RUNS_DEATH, DCEJ_RUNS_DEATHS) end
        local seconds, count = old.clear[page], 0
        for report in pairs(old.kills) do
            if PageOf(report, old.m) == page then count = count + 1 end
        end
        local right = seconds and (seconds >= 0 and Clock(seconds) or DCEJ_RUNS_DONE)
            or old == run and DCEJ_RUNS_NOW or Times(count, DCEJ_RUNS_BOSS, DCEJ_RUNS_BOSSES)
        local c = seconds and 1 or 0.6
        GameTooltip:AddDoubleLine(text, right, nil, nil, nil, c, c, c)
    end

    GameTooltip:AddLine(" ")
    GameTooltip:AddDoubleLine(string.format(DCEJ_RUNS_KILLS, Label(all.modes[1].label)), DCEJ_RUNS_FASTEST, 1, 1, 1, 1, 1, 1)
    for _, kill in ipairs(KillsOf(page, all.modes[1].total)) do
        GameTooltip:AddDoubleLine(string.format("%s  %s%dx|r", kill.name, GREY, kill.n), kill.best and Clock(kill.best) or "-", nil, nil, nil, 1, 1, 1)
    end
    GameTooltip:AddLine(" ")
    GameTooltip:AddLine(DCEJ_RUNS_HINT, 0.6, 0.6, 0.6, 1)
end

-- ---------------------------------------------------------------------
--  On the pages
-- ---------------------------------------------------------------------
local panel

-- Across from the button for the map, on the same shade.
local function BuildPanel()
    panel = CreateFrame("Button", "EncounterJournalRuns", EncounterJournal.encounter.instance)
    panel:SetSize(150, 32)
    panel:SetPoint("BOTTOMRIGHT", -36, 126)
    local shade = panel:CreateTexture(nil, "BACKGROUND")
    shade:SetTexture("Interface\\EncounterJournal\\UI-EncounterJournalTextures")
    shade:SetTexCoord(0.3359375, 0.00195313, 0.85253906, 0.90136719)
    shade:SetSize(171, 50)
    shade:SetPoint("RIGHT", 3, 5)
    panel.cleared = panel:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    panel.cleared:SetPoint("TOPRIGHT", 0, -2)
    panel.best = panel:CreateFontString(nil, "ARTWORK", "GameFontHighlightSmall")
    panel.best:SetPoint("TOPRIGHT", panel.cleared, "BOTTOMRIGHT", 0, -2)
    panel:SetScript("OnEnter", function(self)
        local all = DCJournal.RunsOf(self.page)
        if not all then return end
        GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
        FillTooltip(self.page, all)
        GameTooltip:Show()
    end)
    panel:SetScript("OnLeave", function() GameTooltip:Hide() end)
end

local function BossTooltip(button)
    local page, id = EncounterJournal.instanceID, button.encounterID
    if DCJournal.IsLocked and DCJournal.IsLocked(page) then
        GameTooltip:SetOwner(button, "ANCHOR_RIGHT")
        GameTooltip:SetText(button:GetText(), 1, 1, 1)
        GameTooltip:AddLine(DCJournal.LockText(page), nil, nil, nil, 1)
        GameTooltip:Show()
        return
    end
    local all = DCJournal.RunsOf(page)
    local lines = {}
    for _, mode in ipairs(all and all.modes or {}) do
        for report, kill in pairs(mode.total.kills) do
            local ids = BossesOf(report)
            for _, other in ipairs(ids) do
                if other == id and OneName(ids) then
                    table.insert(lines, { Label(mode.label) .. ": " .. Times(kill.n, DCEJ_RUNS_KILLED_ONCE, DCEJ_RUNS_KILLED), kill.best })
                end
            end
        end
    end
    if #lines == 0 then return end
    GameTooltip:SetOwner(button, "ANCHOR_RIGHT")
    GameTooltip:SetText(button:GetText(), 1, 1, 1)
    for _, line in ipairs(lines) do
        GameTooltip:AddDoubleLine(line[1], line[2] and Clock(line[2]) or " ", nil, nil, nil, 1, 1, 1)
    end
    GameTooltip:Show()
end

local function MarkBosses(page)
    local killed = DCJournal.Progress(page).killed
    local index, button = 1, _G["EncounterJournalBossButton1"]
    while button do
        if not button.check then
            button.check = button:CreateTexture(nil, "OVERLAY")
            button.check:SetTexture(T.ICON_CHECK)
            button.check:SetSize(18, 18)
            button.check:SetPoint("RIGHT", -16, -3)
            button:SetScript("OnEnter", BossTooltip)
            button:SetScript("OnLeave", function() GameTooltip:Hide() end)
        end
        button.check:SetShown(killed[button.encounterID] or false)
        index = index + 1
        button = _G["EncounterJournalBossButton" .. index]
    end
end

local function ShowRuns(page)
    if not panel then BuildPanel() end
    local all = DCJournal.RunsOf(page)
    panel.page = page
    panel:SetShown(all ~= nil and not (DCJournal.IsLocked and DCJournal.IsLocked(page)))
    if all then
        panel.cleared:SetText(all.cleared == 0 and DCEJ_RUNS_NONE or Times(all.cleared, DCEJ_RUNS_CLEARED_ONCE, DCEJ_RUNS_CLEARED))
        panel.best:SetText(all.best and BestText(all) or Times(all.runs, DCEJ_RUNS_ONE, DCEJ_RUNS_MANY))
    end
end

function DCJournal.RefreshRuns()
    if not EncounterJournal or not EncounterJournal:IsShown() or not EncounterJournal.encounter:IsShown() then return end
    ShowRuns(EncounterJournal.instanceID)
    MarkBosses(EncounterJournal.instanceID)
end

hooksecurefunc("EncounterJournal_DisplayInstance", function(page)
    ShowRuns(page)
    MarkBosses(page)
end)
hooksecurefunc("EncounterJournal_DisplayEncounter", function() MarkBosses(EncounterJournal.instanceID) end)

-- A check on the tile of a page you have cleared, and the times in its tooltip.
hooksecurefunc(DCJournal, "UpdateTile", function(button)
    local all = DCJournal.RunsOf(button.instanceID)
    if not button.check then
        button.check = button:CreateTexture(nil, "OVERLAY")
        button.check:SetTexture(T.ICON_CHECK)
        button.check:SetSize(18, 18)
        button.check:SetPoint("BOTTOMRIGHT", -8, 7)
    end
    button.check:SetShown(all ~= nil and all.cleared > 0)
end)

local plainTooltip = DCJournal.ShowTileTooltip
function DCJournal.ShowTileTooltip(button)
    local shown, all = plainTooltip(button), DCJournal.RunsOf(button.instanceID)
    if not all or all.cleared == 0 then return shown end
    if not shown then
        GameTooltip:SetOwner(button, "ANCHOR_RIGHT")
        GameTooltip:SetText(button.tooltipTitle or "", 1, 1, 1)
    end
    GameTooltip:AddLine(Times(all.cleared, DCEJ_RUNS_CLEARED_ONCE, DCEJ_RUNS_CLEARED), 0.35, 1, 0.35)
    if all.best then GameTooltip:AddLine(BestText(all), 1, 1, 1) end
    GameTooltip:Show()
    return true
end

-- ---------------------------------------------------------------------
--  What happens
-- ---------------------------------------------------------------------
hooksecurefunc(T, "OnList", function()
    Arrive()
    Decorate()
    DCJournal.RefreshRuns()
end)
hooksecurefunc(T, "OnEncounter", function(data)
    local report = type(data) == "table" and tonumber(data.e)
    if not report or data.k == false or not T.state.byId[report] then return end
    Seen(report, T.state.mapId)
    Kill(report, true)
    Decorate()
    if DCJournal.RefreshLock then DCJournal.RefreshLock() end
    DCJournal.RefreshRuns()
end)
hooksecurefunc(T, "Layout", Decorate)
-- A keystone was used: that run is none of ours. The server withdraws its list then, while you are still inside.
hooksecurefunc(T, "OnClear", function()
    if run and IsInInstance() then Close(run) end
    Leave()
end)
hooksecurefunc(T, "SetMythicPlus", function()
    if run then Close(run) end
end)

local events = CreateFrame("Frame")
events:RegisterEvent("PLAYER_REGEN_DISABLED")
events:RegisterEvent("PLAYER_DEAD")
events:RegisterEvent("PLAYER_LEAVING_WORLD")
events:RegisterEvent("PLAYER_LOGOUT")
events:SetScript("OnEvent", function(_, event)
    if event == "PLAYER_REGEN_DISABLED" then
        if run and not run.start then
            run.start = time()
            Decorate()
        end
    elseif event == "PLAYER_DEAD" then
        if run then run.deaths = run.deaths + 1 end
    else
        Leave()
    end
end)
