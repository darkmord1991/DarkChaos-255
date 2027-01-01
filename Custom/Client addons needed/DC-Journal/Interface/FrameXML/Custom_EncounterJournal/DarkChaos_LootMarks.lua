-- =====================================================================
--  DarkChaos_LootMarks.lua
--  Two marks on the loot rows and the filter "only upgrades":
--    green arrow, "+12%"   better than what you wear (Item Score of DC-QOS)
--    violet robe           you do not have this look yet (DC-Collection)
--  Both answers come from those addons. Without one of them its mark, and
--  without DC-QOS the filter button, is simply not there.
-- =====================================================================

DCJournal = DCJournal or {}
DCJournal.onlyUpgrades = false

local ARROW = "Interface\\Buttons\\UI-MicroStream-Green"     -- points down, so it is drawn upside down
local LOOK = "Interface\\Minimap\\ObjectIconsAtlas"           -- the violet robe on that sheet
local NAME_WIDTH, PERCENT_WIDTH = 250, 44

-- item -> percent, or false; true = better than an empty slot, without a number
local upgrades, usable = {}, {}

function DCJournal.ForgetUpgrades()
    wipe(upgrades)
    wipe(usable)
end

-- The score needs the client's own data of an item, not only the name and icon of the journal's list. What the client
-- does not know yet is asked for at the server, and the page is drawn again when it has come.
local awaited, watching = {}, false

local function RefreshLoot()
    if EncounterJournal and EncounterJournal:IsVisible() and EncounterJournal.encounter.info.lootScroll:IsVisible() then
        EJ_InvalidateLootData()
        EncounterJournal_LootUpdate()
    end
end

local arrivals = { RefreshLoot }

-- func is called whenever an item that was asked for has arrived.
function DCJournal.OnItemsArrived(func)
    arrivals[#arrivals + 1] = func
end

local function Watch(attempt)
    local arrived = false
    for itemID in pairs(awaited) do
        if GetItemInfo(itemID) then
            awaited[itemID] = nil
            arrived = true
        end
    end
    if arrived then
        for _, func in ipairs(arrivals) do func() end
    end
    if next(awaited) and attempt < 8 then
        C_Timer.After(attempt * 0.5, function() Watch(attempt + 1) end)
    else
        watching = false
        wipe(awaited)       -- no answer: asked again the next time the item is shown
    end
end

function DCJournal.AwaitItem(itemID)
    if awaited[itemID] or not (C_Timer and C_Timer.After) then return end
    awaited[itemID] = true
    DCJournal.RequestItem(itemID, true)
    if not watching then
        watching = true
        C_Timer.After(0.3, function() Watch(1) end)
    end
end

local function ItemScore()
    local module = DCQOS and DCQOS.modules and DCQOS.modules.ItemScore
    return module and module.GetUpgradeStatus and module
end

-- The game writes in red what keeps you from wearing an item: class, armor type, level, skill.
local scanner
local function CanWear(link, itemID)
    if usable[itemID] == nil then
        if not scanner then
            scanner = CreateFrame("GameTooltip", "DCJournalScanTooltip", nil, "GameTooltipTemplate")
        end
        scanner:SetOwner(UIParent, "ANCHOR_NONE")
        scanner:SetHyperlink(link)
        local lines = scanner:NumLines() or 0
        if lines == 0 then return false end
        local red = false
        for i = 2, lines do
            for _, side in ipairs({ "TextLeft", "TextRight" }) do
                local text = _G["DCJournalScanTooltip" .. side .. i]
                if text and text:IsShown() and text:GetText() then
                    local r, g, b = text:GetTextColor()
                    if r > 0.9 and g < 0.2 and b < 0.2 then red = true end
                end
            end
        end
        scanner:Hide()
        usable[itemID] = not red
    end
    return usable[itemID]
end

-- How much better than your own item: a percentage, true for an empty slot, false for "no".
function DCJournal.GetUpgrade(itemID, link)
    local known = upgrades[itemID]
    if known ~= nil then return known end

    local score = ItemScore()
    if not score or not link then return false end
    if not GetItemInfo(itemID) then
        DCJournal.AwaitItem(itemID)
        return false
    end

    local status, value, gain, percent = score.GetUpgradeStatus(link)
    local result = false
    if status == "upgrade" and CanWear(link, itemID) then
        -- All of the score is gain: the slot is empty, and the 100 % that are given for it say nothing.
        result = percent and gain ~= value and math.floor(percent + 0.5) or true
    end
    upgrades[itemID] = result
    return result
end

-- Worn, but never seen on you. The collection knows a picture number for some of them all the same.
local UNSEEN = { INVTYPE_NECK = true, INVTYPE_FINGER = true, INVTYPE_TRINKET = true, INVTYPE_RELIC = true }

-- true: the item has a look of its own that you do not have. Quiet until your collection has arrived from the server.
function DCJournal.IsLookMissing(itemID)
    local wardrobe = DCCollection and DCCollection.Wardrobe
    if not wardrobe or not wardrobe.IsLookOfItemCollected or not itemID then return false end
    if not DCCollection:HasCurrentTransmogOwnedState() then return false end
    if UNSEEN[select(9, EJ_GetItemInfo(itemID)) or ""] then return false end
    local collected, hasLook = wardrobe:IsLookOfItemCollected(itemID)
    return hasLook and not collected
end

-- --- the rows ---------------------------------------------------------

-- The two marks on the icon of a row; the quest page has them on its rewards.
function DCJournal.CreateItemMarks(row)
    row.dcArrow = row:CreateTexture(nil, "OVERLAY")
    row.dcArrow:SetTexture(ARROW)
    row.dcArrow:SetTexCoord(0, 1, 1, 0)
    row.dcArrow:SetSize(20, 20)
    row.dcArrow:SetPoint("BOTTOMRIGHT", row.icon, "BOTTOMRIGHT", 4, -3)

    row.dcLook = row:CreateTexture(nil, "OVERLAY")
    row.dcLook:SetTexture(LOOK)
    row.dcLook:SetTexCoord(691 / 1024, 724 / 1024, 622 / 1024, 654 / 1024)
    row.dcLook:SetSize(18, 18)
    row.dcLook:SetPoint("TOPLEFT", row.icon, "TOPLEFT", -4, 4)
end

function DCJournal.MarkItem(row, itemID, link)
    row.dcUpgrade = link and DCJournal.GetUpgrade(itemID, link)
    row.dcArrow:SetShown(row.dcUpgrade and true or false)
    row.dcLookMissing = DCJournal.IsLookMissing(itemID)
    row.dcLook:SetShown(row.dcLookMissing)
end

local function CreateMarks(row)
    DCJournal.CreateItemMarks(row)
    row.dcPercent = row:CreateFontString(nil, "OVERLAY", "GameFontGreenSmall")
    row.dcPercent:SetPoint("TOPRIGHT", row.name, "TOPLEFT", 264, 0)
    row.dcPercent:SetJustifyH("RIGHT")
end

local function MarkRow(row)
    if not row.dcArrow then CreateMarks(row) end

    DCJournal.MarkItem(row, row.itemID, row.link)
    local upgrade = row.dcUpgrade
    row.dcPercent:SetText(type(upgrade) == "number" and ("+%d%%"):format(upgrade) or "")
    row.name:SetWidth(type(upgrade) == "number" and NAME_WIDTH - PERCENT_WIDTH or NAME_WIDTH)
end

hooksecurefunc("EncounterJournal_SetLootButton", MarkRow)

hooksecurefunc("EncounterJournal_SetTooltip", function(link)
    local owner = link and GameTooltip:GetOwner()
    if owner and owner.dcLookMissing then
        GameTooltip:AddLine(DCEJ_LOOK_MISSING, 0.78, 0.55, 1)
        GameTooltip:Show()
    end
end)

-- --- the filter -------------------------------------------------------

local toggle, empty

local function UpdateToggle()
    toggle:SetShown(ItemScore() ~= nil)
    toggle.arrow:SetDesaturated(not DCJournal.onlyUpgrades)
    toggle.arrow:SetAlpha(DCJournal.onlyUpgrades and 1 or 0.6)
    toggle.ring:SetShown(DCJournal.onlyUpgrades)
end

function DCJournal.SetOnlyUpgrades(on)
    DCJournal.onlyUpgrades = on and ItemScore() ~= nil or false
    EJ_InvalidateLootData()
    MountJournal_UpdateScrollPos(EncounterJournal.encounter.info.lootScroll, 1)
    EncounterJournal_LootUpdate()
end

local function CreateToggle(lootScroll)
    toggle = CreateFrame("Button", "EncounterJournalOnlyUpgradesButton", lootScroll)
    toggle:SetSize(26, 26)
    toggle:SetPoint("TOPRIGHT", EncounterJournal.encounter.info, "TOPRIGHT", -112, -13)     -- between slot and difficulty

    toggle.ring = toggle:CreateTexture(nil, "BACKGROUND")
    toggle.ring:SetTexture("Interface\\Buttons\\CheckButtonHilight")
    toggle.ring:SetBlendMode("ADD")
    toggle.ring:SetAllPoints()

    toggle.arrow = toggle:CreateTexture(nil, "ARTWORK")
    toggle.arrow:SetTexture(ARROW)
    toggle.arrow:SetTexCoord(0, 1, 1, 0)
    toggle.arrow:SetAllPoints()
    toggle:SetHighlightTexture("Interface\\Buttons\\ButtonHilight-Square", "ADD")

    toggle:SetScript("OnClick", function()
        PlaySound("igMainMenuOptionCheckBoxOn")
        DCJournal.SetOnlyUpgrades(not DCJournal.onlyUpgrades)
    end)
    toggle:SetScript("OnEnter", function(self)
        GameTooltip:SetOwner(self, "ANCHOR_RIGHT")
        GameTooltip:SetText(DCEJ_ONLY_UPGRADES, 1, 1, 1)
        GameTooltip:AddLine(DCEJ_ONLY_UPGRADES_TEXT, nil, nil, nil, true)
        GameTooltip:Show()
    end)
    toggle:SetScript("OnLeave", function() GameTooltip:Hide() end)

    empty = lootScroll:CreateFontString(nil, "ARTWORK", "GameFontBlack")
    empty:SetPoint("CENTER", lootScroll, "CENTER", -10, 40)
    empty:SetWidth(260)
    empty:SetText(DCEJ_NO_UPGRADES)
end

hooksecurefunc("EncounterJournal_LootUpdate", function()
    if not toggle then CreateToggle(EncounterJournal.encounter.info.lootScroll) end
    UpdateToggle()
    empty:SetShown(DCJournal.onlyUpgrades and EJ_GetNumLoot() == 0)
end)

-- Other equipment, another level or other talents: every score is a new question.
local watcher = CreateFrame("Frame")
for _, event in ipairs({ "PLAYER_EQUIPMENT_CHANGED", "PLAYER_LEVEL_UP", "CHARACTER_POINTS_CHANGED", "ACTIVE_TALENT_GROUP_CHANGED" }) do
    watcher:RegisterEvent(event)
end
watcher:SetScript("OnEvent", function()
    DCJournal.ForgetUpgrades()
    RefreshLoot()
end)
