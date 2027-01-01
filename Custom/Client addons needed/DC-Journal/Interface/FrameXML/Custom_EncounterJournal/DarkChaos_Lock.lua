-- =====================================================================
--  DarkChaos_Lock.lua
--  For those who want to find out themselves: with the lock on the list page
--  closed, a dungeon or raid shows its loot, the abilities of its bosses, its
--  map and the running path only after you have killed its last boss. Name,
--  picture, story, the names of the bosses and the quests stay. Off by
--  default; the setting and the open pages count for all characters.
--
--  A page opens by
--    * the last boss (DCJournal.lastBoss) dead in front of you, also in a
--      keystone run: DarkChaos_Runs.lua remembers it, whether the lock is
--      closed or not,
--    * an achievement or statistic that proves the kill, for the time before,
--    * the button on the page.
--  A page whose last boss the server does not report is never closed.
--
--  DCJournalDB.lock = true, DCJournalDB.opened = { [page] = "killed" or "shown" }
-- =====================================================================

DCJournal = DCJournal or {}
DCJournal.lastBoss = DCJournal.lastBoss or {}

local LOCKED, OPEN = "Interface\\Buttons\\LockButton-Locked-Up", "Interface\\Buttons\\LockButton-Unlocked-Up"

function DCJournal.LockMode()
    return DCJournalDB ~= nil and DCJournalDB.lock == true
end

-- pcall: the numbers are from the client's own tables, but a player may have older ones.
local function Proven(page)
    local last = DCJournal.lastBoss[page]
    for _, id in ipairs(last.achievements or {}) do
        local ok, _, _, _, done = pcall(GetAchievementInfo, id)
        if ok and done then return true end
    end
    for _, id in ipairs(last.statistics or {}) do
        local ok, count = pcall(GetStatistic, id)
        if ok and (tonumber(string.match(tostring(count), "^%d+")) or 0) > 0 then return true end
    end
    return false
end

function DCJournal.IsLocked(page)
    if not DCJournal.LockMode() or not DCJournal.lastBoss[page] then return false end
    if DCJournalDB.opened and DCJournalDB.opened[page] then return false end
    if Proven(page) then
        DCJournal.OpenPage(page, "killed")
        return false
    end
    return true
end

-- "Opens when Onyxia is dead."
function DCJournal.LockText(page)
    local names, seen = {}, {}
    for _, report in ipairs(DCJournal.lastBoss[page].reports) do
        local ids = DCJournal.encounterBoss[report]
        for _, id in ipairs(type(ids) == "number" and { ids } or ids or {}) do
            local name = EJ_GetEncounterInfo(id)
            if name and not seen[name] then
                seen[name] = true
                names[#names + 1] = name
            end
        end
    end
    return string.format(DCEJ_LOCK_TEXT, table.concat(names, DCEJ_LOCK_OR))
end

-- ---------------------------------------------------------------------
--  The page of an instance
-- ---------------------------------------------------------------------
local panel

local function BuildPanel()
    local parent = EncounterJournal.encounter.instance
    panel = CreateFrame("Frame", "EncounterJournalLock", parent)
    panel:SetSize(324, 32)
    panel:SetPoint("BOTTOMLEFT", 33, 126)
    local shade = panel:CreateTexture(nil, "BACKGROUND")
    shade:SetTexture("Interface\\EncounterJournal\\UI-EncounterJournalTextures")
    shade:SetTexCoord(0.00195313, 0.3359375, 0.85253906, 0.90136719)
    shade:SetSize(300, 50)
    shade:SetPoint("LEFT", -3, 5)
    local icon = panel:CreateTexture(nil, "ARTWORK")
    icon:SetTexture(LOCKED)
    icon:SetSize(32, 32)
    icon:SetPoint("LEFT")
    panel.text = panel:CreateFontString(nil, "ARTWORK", "GameFontNormal")
    panel.text:SetJustifyH("LEFT")
    panel.text:SetSize(180, 32)
    panel.text:SetPoint("LEFT", icon, "RIGHT", 4, 0)
    local button = CreateFrame("Button", "EncounterJournalLockButton", panel, "EJButtonTemplate")
    button:SetText(DCEJ_LOCK_SHOW)
    button:SetPoint("RIGHT", -13, 0)
    button:SetScript("OnClick", function()
        PlaySound("igMainMenuOption")
        DCJournal.OpenPage(EncounterJournal.instanceID, "shown")
        EncounterJournal_DisplayInstance(EncounterJournal.instanceID, true)
    end)
end

local plainHasMap = DCJournal.HasMapPage
function DCJournal.HasMapPage(page)
    return not DCJournal.IsLocked(page) and plainHasMap(page)
end

local plainNumLoot, plainLoot = EJ_GetNumLoot, EJ_GetLootInfoByIndex
function EJ_GetNumLoot()
    if EncounterJournal and DCJournal.IsLocked(EncounterJournal.instanceID) then return 0 end
    return plainNumLoot()
end
function EJ_GetLootInfoByIndex(index)
    if EncounterJournal and DCJournal.IsLocked(EncounterJournal.instanceID) then return nil end
    return plainLoot(index)
end

hooksecurefunc("EncounterJournal_DisplayInstance", function(page)
    local locked, info = DCJournal.IsLocked(page), EncounterJournal.encounter.info
    if locked then
        info.overviewTab:Click()                    -- the loot may have been open on the page before
        if not panel then BuildPanel() end
        panel.text:SetText(DCJournal.LockText(page))
        EncounterJournal.encounter.instance.mapButton:Hide()
    end
    if panel then panel:SetShown(locked) end
    EncounterJournal_SetTabEnabled(info.lootTab, not locked)
end)

-- Every way to a boss goes through here: his button, a search result, a link in the chat, the map.
local plainEncounter = EncounterJournal_DisplayEncounter
function EncounterJournal_DisplayEncounter(encounterID, noButton)
    local page = select(6, EJ_GetEncounterInfo(encounterID))
    if page and DCJournal.IsLocked(page) then
        return EncounterJournal_DisplayInstance(page, EncounterJournal.instanceID == page)
    end
    return plainEncounter(encounterID, noButton)
end

local plainOpen = EncounterJournal_OpenJournal
function EncounterJournal_OpenJournal(difficultyID, instanceID, encounterID, sectionID, creatureID, itemID, tierIndex)
    if instanceID and DCJournal.IsLocked(instanceID) then encounterID, sectionID, creatureID, itemID = nil, nil, nil, nil end
    return plainOpen(difficultyID, instanceID, encounterID, sectionID, creatureID, itemID, tierIndex)
end

-- ---------------------------------------------------------------------
--  The list
-- ---------------------------------------------------------------------
hooksecurefunc(DCJournal, "UpdateTile", function(button)
    local locked = DCJournal.IsLocked(button.instanceID)
    if locked and not button.lock then
        button.lock = button:CreateTexture(nil, "OVERLAY")
        button.lock:SetTexture(LOCKED)
        button.lock:SetSize(28, 28)
        button.lock:SetPoint("BOTTOMRIGHT", -4, 3)
    end
    if button.lock then button.lock:SetShown(locked) end
    local bright = locked and 0.45 or 1
    button.bgImage:SetVertexColor(bright, bright, bright)
end)

local plainTooltip = DCJournal.ShowTileTooltip
function DCJournal.ShowTileTooltip(button)
    local shown = plainTooltip(button)
    if not DCJournal.IsLocked(button.instanceID) then return shown end
    if not shown then
        GameTooltip:SetOwner(button, "ANCHOR_RIGHT")
        GameTooltip:SetText(button.tooltipTitle or "", 1, 1, 1)
    end
    GameTooltip:AddLine(DCJournal.LockText(button.instanceID), nil, nil, nil, 1)
    GameTooltip:Show()
    return true
end

local switch

local function ShowSwitch()
    switch:SetNormalTexture(DCJournal.LockMode() and LOCKED or OPEN)
end

local function SwitchTooltip()
    GameTooltip:SetOwner(switch, "ANCHOR_BOTTOMRIGHT")
    GameTooltip:SetText(DCJournal.LockMode() and DCEJ_LOCK_ON or DCEJ_LOCK_OFF, 1, 1, 1)
    GameTooltip:AddLine(DCEJ_LOCK_HINT, nil, nil, nil, 1)
    GameTooltip:AddLine(DCJournal.LockMode() and DCEJ_LOCK_CLICK_ON or DCEJ_LOCK_CLICK_OFF, 0.35, 1, 0.35, 1)
    if DCJournal.LockMode() then GameTooltip:AddLine(DCEJ_LOCK_CLICK_AGAIN, 0.35, 1, 0.35, 1) end
    GameTooltip:Show()
end

-- The pages that were opened by hand are closed again; those with a dead boss stay open.
function DCJournal.CloseShownPages()
    for page, how in pairs(DCJournalDB and DCJournalDB.opened or {}) do
        if how == "shown" then DCJournalDB.opened[page] = nil end
    end
end

switch = CreateFrame("Button", "EncounterJournalLockSwitch", EncounterJournal.instanceSelect)
switch:SetSize(32, 32)
switch:SetPoint("RIGHT", EncounterJournal.instanceSelect.tierDropDown, "LEFT", 14, 2)
switch:SetHighlightTexture("Interface\\Buttons\\ButtonHilight-Square", "ADD")
switch:RegisterForClicks("LeftButtonUp", "RightButtonUp")
switch:SetScript("OnClick", function(_, mouse)
    if mouse == "RightButton" then
        if not DCJournal.LockMode() then return end
        DCJournal.CloseShownPages()
    else
        DCJournalDB = DCJournalDB or {}
        DCJournalDB.lock = not DCJournalDB.lock or nil
    end
    PlaySound("igMainMenuOptionCheckBoxOn")
    ShowSwitch()
    SwitchTooltip()
    EncounterJournal_ListInstances()
end)
switch:SetScript("OnEnter", SwitchTooltip)
switch:SetScript("OnLeave", function() GameTooltip:Hide() end)
switch:SetScript("OnShow", ShowSwitch)
ShowSwitch()

-- The last boss has died while his page was on the screen.
function DCJournal.RefreshLock()
    if panel and panel:IsVisible() and not DCJournal.IsLocked(EncounterJournal.instanceID) then
        EncounterJournal_DisplayInstance(EncounterJournal.instanceID, true)
    end
end
