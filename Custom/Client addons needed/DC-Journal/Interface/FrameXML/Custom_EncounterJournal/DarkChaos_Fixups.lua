-- =====================================================================
--  DarkChaos_Fixups.lua
--  Two runtime repairs that only show up once custom content is in the
--  journal. Loaded LAST so both wrappers sit on top of everything else.
--
--  1. BOSS PORTRAITS
--     Texture:SetPortrait(displayID) (SharedExtendedMethods.lua) is just
--     SetTexture("Interface\PORTRAITS\Portrait_model_<id>"). Blizzard only
--     ships that .blp for a curated set of display ids, and NO custom DC
--     display id has one -- so the call silently fails and the texture keeps
--     whatever it was showing before. Because the boss buttons are global
--     frames recycled between instances, that meant Crescent Grove rendered
--     Blackfathom Deeps' boss art, and the first instance opened in a session
--     rendered the template's red "?".
--
--     Fixed by resetting to a known-good texture BEFORE attempting the
--     portrait (so a miss can never inherit stale art). The missing pictures are
--     photographed by _tools/dc-journal/ej_portraits.py; for a creature it has
--     not seen yet a live 3D model stands in the medallion. Bosses that do have hand-made UI-EJ-BOSS-*
--     art never reach this path and are untouched.
--
--  2. LOOT THAT ARRIVES LATE
--     EJ_BuildLootData drops any item whose GetItemInfo() is still nil, and
--     custom items are not in the 3.3.5 client's item DB -- the client has to
--     ask the server for them, which does not finish before the loot list is
--     built. Nothing ever rebuilt the list afterwards, so a fresh session
--     showed an empty Loot tab for every custom instance.
--
--     Fixed by priming every loot id of the instance being opened, filling the
--     journal's own row cache the moment each answer lands, and forcing the
--     loot list to rebuild.
-- =====================================================================

DCJournal = DCJournal or {}

local FALLBACK_ICON  = "Interface\\EncounterJournal\\UI-EJ-BOSS-Default"
local PORTRAIT_PATH  = "Interface\\PORTRAITS\\Portrait_model_"
-- Banners of bosses without art of their own; both kinds come from _tools/dc-journal/ej_portraits.py.
local BANNER_PATH    = "Interface\\EncounterJournal\\UI-EJ-BOSS-DC-"

-- UI-EJ-BOSS-*.blp are 128x64 banners; Interface\PORTRAITS\Portrait_model_*.blp
-- are 64x64 squares. Anything wider than this ratio is a banner.
local MODEL_WIDE_RATIO = 1.5

-- The banner art is mostly transparent: the creature only occupies the torn
-- medallion at its left, roughly 82x48 of the 128x64. These insets put the model
-- in that medallion instead of stretching it across the whole strip.
local BANNER_INSET = { left = 4, right = 42, top = 8, bottom = 8 }

-- ---------------------------------------------------------------------
--  1. Boss portraits
-- ---------------------------------------------------------------------

-- Black disc behind a creature in a round portrait; the medallion of FALLBACK_ICON carries a red "?".
local DISC = "Interface\\CharacterFrame\\TempPortraitAlphaMask"

local models = setmetatable({}, { __mode = "k" })

-- The client draws a scroll frame's content into a picture of its own, but a
-- model in there lands on the screen instead, at the wrong place and size. So a
-- portrait inside a scroll frame gets its model from the scroll frame itself.
-- Nothing clips it there: it hides while its row is not completely in view.
local scrolled = {}

local function ScrollFrameOf(frame)
    while frame and frame:GetObjectType() ~= "ScrollFrame" do
        frame = frame:GetParent()
    end
    return frame
end

local function InView(model, scroll)
    local top, bottom = model:GetTop(), model:GetBottom()
    local scrollTop, scrollBottom = scroll:GetTop(), scroll:GetBottom()
    if not (top and bottom and scrollTop and scrollBottom) then return false end
    return top <= scrollTop + 1 and bottom >= scrollBottom - 1
end

local function UpdateScrolledModels()
    for model, texture in pairs(scrolled) do
        local show = model.dcDisplayID and texture:IsVisible() and InView(model, model:GetParent())
        if show and not model:IsShown() then
            model:Show()
        elseif not show and model:IsShown() then
            model:Hide()
        end
    end
end

local watcher
local function WatchScrolledModel(model, texture)
    scrolled[model] = texture
    if not watcher then     -- not while this file loads: the journal's frame comes after it
        watcher = CreateFrame("Frame", nil, EncounterJournal)
        watcher:SetScript("OnUpdate", UpdateScrolledModels)
    end
end

local function IsWideBanner(texture)
    local w, h = texture:GetWidth() or 0, texture:GetHeight() or 0
    return w > 0 and h > 0 and (w / h) > MODEL_WIDE_RATIO
end

local function HideModel(texture)
    local model = models[texture]
    if model then
        model.dcDisplayID = nil
        model:Hide()
    end
    texture:SetVertexColor(1, 1, 1)
end

-- For whoever puts a picture on such a texture without SetPortrait.
DCJournal.HidePortraitModel = HideModel

-- The live model is the fallback for a creature nobody has photographed yet, with
-- the client's own camera. Not SetCamera(0), the head close-up: a model without a
-- portrait camera then has none at all and shows nothing. Nor the fitted camera of
-- SetDisplayInfo(id, true): many converted models carry wrong size data. Works on a
-- visible frame only.
local function Draw(model)
    return C_Creature:ShowDisplay(model, model.dcDisplayID)
end

local function ShowModel(texture, displayID)
    local model = models[texture]
    if not model then
        local parent = texture:GetParent()
        if not parent then return end

        local scroll = ScrollFrameOf(parent)
        local ok, created = pcall(CreateFrame, "DressUpModel", nil, scroll or parent)
        if not ok or not created then return end
        model = created
        if scroll then
            WatchScrolledModel(model, texture)
        end

        if IsWideBanner(texture) then
            model:SetPoint("TOPLEFT", texture, "TOPLEFT", BANNER_INSET.left, -BANNER_INSET.top)
            model:SetPoint("BOTTOMRIGHT", texture, "BOTTOMRIGHT", -BANNER_INSET.right, BANNER_INSET.bottom)
        else
            model:SetAllPoints(texture)
        end

        -- A model frame loses its content when it is hidden and shown again
        -- (the boss buttons are hidden wholesale by EncounterJournal_ClearDetails),
        -- so draw on show rather than relying on the next SetPortrait call.
        model:SetScript("OnShow", function(self)
            if self.dcDisplayID and not Draw(self) then
                HideModel(texture)
                texture:SetTexture(FALLBACK_ICON)
            end
        end)

        model:Hide()
        models[texture] = model
    end

    -- Above the medallion art, which stays as the background of the model.
    model:SetFrameLevel(texture:GetParent():GetFrameLevel() + 5)
    if not IsWideBanner(texture) then
        texture:SetTexture(DISC)
    end
    texture:SetVertexColor(0, 0, 0)

    -- Hidden first, so that OnShow draws it now, or when the page is opened. A
    -- client that cannot draw it puts the question mark back there.
    model:Hide()
    model.dcDisplayID = displayID
    model:Show()
    if scrolled[model] then
        UpdateScrolledModels()
    end
end

-- Whether the picture made for this display id actually loaded. SetTexture's return value is
-- checked first, and GetTexture() second: a failed load leaves the previously
-- set path in place, which is exactly the stale-art symptom this file exists
-- for, so the path not having changed is itself the "did not load" signal.
function DCJournal.PictureLoaded(texture, path)
    local returned = texture:SetTexture(path)
    if returned then return true end

    local current = texture:GetTexture()
    if type(current) ~= "string" then return false end
    return string.find(string.lower(current), string.lower(path), 1, true) ~= nil
end

local function DCSetPortrait(texture, displayID)
    displayID = tonumber(displayID) or 0

    -- Reset first: without this a missing portrait keeps the previous boss.
    texture:SetTexture(FALLBACK_ICON)

    if displayID <= 0 then
        HideModel(texture)
        return
    end

    -- A boss button takes a 128x64 banner. Portrait_model_<id>.blp is a 64x64
    -- square: in there it is stretched to twice its width, which is what made Old
    -- Serra'kis render as a smeared green blur.
    if DCJournal.PictureLoaded(texture, (IsWideBanner(texture) and BANNER_PATH or PORTRAIT_PATH) .. displayID) then
        HideModel(texture)
    else
        -- No picture of this display id. Restore the medallion frame and render
        -- the creature itself over it.
        texture:SetTexture(FALLBACK_ICON)
        ShowModel(texture, displayID)
    end
end

if not DCJournal_PortraitHooked then
    -- SetPortrait is installed on the Texture metatable, so replacing it there
    -- covers every call site at once: boss buttons, the Model tab's creature
    -- list, ability header portraits and search results.
    local probe = UIParent:CreateTexture(nil, "ARTWORK")
    local mt = getmetatable(probe)
    if mt and mt.__index and mt.__index.SetPortrait then
        DCJournal_PortraitHooked = true
        mt.__index.SetPortrait = DCSetPortrait
    end
end

-- ---------------------------------------------------------------------
--  2. Loot that arrives late
-- ---------------------------------------------------------------------

-- Custom DC items exist ONLY in the server's item_template: they are absent from
-- the 3.3.5 client's item DB and absent from this addon's ItemsCache.lua
-- fallback. That is exactly why Blackwing Descent's loot lists (its 59xxx items
-- are in ItemsCache) while Timbermaw Hold's 410xxx items produce an empty tab.
--
-- GetItemInfo on its own does not go and fetch them. Asking a tooltip to render
-- the item link does: that is what makes the client send the server an item
-- query, and the answer lands in the client's cache a moment later, at which
-- point GetItemInfo starts working.
-- Built lazily and defensively: if this client cannot give us a working hidden
-- tooltip, priming is simply skipped rather than breaking the rest of the file.
local primer, primerFailed

local function Primer()
    if primer or primerFailed then return primer end
    local ok, frame = pcall(CreateFrame, "GameTooltip", "DCJournalItemPrimer", UIParent, "GameTooltipTemplate")
    if not ok or not frame or type(frame.SetHyperlink) ~= "function" then
        primerFailed = true
        return nil
    end
    primer = frame
    primer:Hide()
    return primer
end

local requested = {}
local function RequestItem(itemID, again)
    if requested[itemID] and not again then return end
    requested[itemID] = true

    -- The protocol batches a whole loot table into one prefetch request.
    local protocol = rawget(_G, "DCAddonProtocol")
    if protocol and type(protocol.PrefetchItems) == "function" then
        protocol:PrefetchItems({ itemID })
        return
    end

    local tip = Primer()
    if not tip then return end
    pcall(tip.SetOwner, tip, UIParent, "ANCHOR_NONE")
    pcall(tip.SetHyperlink, tip, "item:" .. itemID)
    tip:Hide()
end
DCJournal.RequestItem = RequestItem

-- Mirrors the field order EncounterJournal_OnLoad writes onto a loot row.
local function FillLootRow(row)
    if row.name then return true end

    local name, link, quality, iLevel, reqLevel, armorType, subclass, maxStack, equipSlot, icon, vendorPrice
        = EJ_GetItemInfo(row[1])
    if not name then
        RequestItem(row[1])
        return false
    end

    row.name, row.link, row.quality, row.iLevel, row.reqLevel = name, link, quality, iLevel, reqLevel
    row.armorType, row.subclass, row.maxStack = armorType, subclass, maxStack
    row.equipSlot, row.equipLoc, row.icon, row.vendorPrice = equipSlot, equipSlot, icon, vendorPrice
    return true
end

-- Resolve every loot row of the given encounters; returns true while any row is
-- still unresolved (the client is still waiting on the server for it).
local function PrimeLoot(encounterIDs)
    local waiting = false
    for _, encID in ipairs(encounterIDs) do
        local rows = JOURNALENCOUNTERITEM[encID]
        if rows then
            for i = 1, #rows do
                if not FillLootRow(rows[i]) then waiting = true end
            end
        end
    end
    return waiting
end

local function EncountersOf(instanceID)
    local out = {}
    for _, e in ipairs(JOURNALENCOUNTER[instanceID] or {}) do out[#out + 1] = e[1] end
    return out
end

local refreshQueued = false
local function RefreshLoot()
    refreshQueued = false
    if not (EncounterJournal and EncounterJournal:IsShown()) then return end
    EJ_InvalidateLootData()
    if EncounterJournal_LootUpdate then EncounterJournal_LootUpdate() end
end

local function QueueRefresh(delay)
    if refreshQueued then return end
    refreshQueued = true
    if C_Timer and C_Timer.After then
        C_Timer.After(delay or 0.2, RefreshLoot)
    else
        RefreshLoot()
    end
end

-- Prime, then re-check on a short ladder while the server round-trips the item
-- queries (3.3.5 has no event for the answer). Stops as soon as everything has
-- resolved; an item that got no answer may be asked for again on the next visit.
local MAX_ATTEMPTS = 8
local function PrimeAndWatch(encounterIDs, attempt)
    attempt = attempt or 1
    local waiting = PrimeLoot(encounterIDs)
    QueueRefresh(0.1)

    if waiting and attempt < MAX_ATTEMPTS and C_Timer and C_Timer.After then
        C_Timer.After(attempt * 0.5, function() PrimeAndWatch(encounterIDs, attempt + 1) end)
    elseif waiting then
        for _, encID in ipairs(encounterIDs) do
            for _, row in ipairs(JOURNALENCOUNTERITEM[encID] or {}) do
                if not row.name then requested[row[1]] = nil end
            end
        end
    end
end

if EncounterJournal_DisplayInstance and not DCJournal_LootPrimeHooked then
    DCJournal_LootPrimeHooked = true

    local origDisplayInstance = EncounterJournal_DisplayInstance
    function EncounterJournal_DisplayInstance(instanceID, noButton)
        origDisplayInstance(instanceID, noButton)
        if instanceID then PrimeAndWatch(EncountersOf(instanceID)) end
    end

    local origDisplayEncounter = EncounterJournal_DisplayEncounter
    function EncounterJournal_DisplayEncounter(encounterID, noButton)
        origDisplayEncounter(encounterID, noButton)
        if encounterID and encounterID ~= -1 then PrimeAndWatch({ encounterID }) end
    end
end

-- ---------------------------------------------------------------------
--  3. The loot list defaulting to the player's own class
--
--  EJ_GetLootFilter was already patched upstream of here to default to
--  NO_CLASS_FILTER, with a comment noting that filtering by the player's class
--  made dungeons look like they were "missing loot". EJ_ResetLootFilter then
--  set it straight back to the player's class -- and it runs from
--  EncounterJournal_DisplayInstance, so every instance page re-applied the
--  filter and defeated that fix. Reset means reset; the class dropdown still
--  applies a filter on demand.
-- ---------------------------------------------------------------------

if EJ_ResetLootFilter and not DCJournal_LootFilterHooked then
    DCJournal_LootFilterHooked = true
    function EJ_ResetLootFilter()
        EJ_SetLootFilter(0)   -- NO_CLASS_FILTER
        if EncounterJournal_UpdateFilterString then
            EncounterJournal_UpdateFilterString()
        end
    end
end

-- ---------------------------------------------------------------------
--  /dcjournal -- does this file's wiring actually reach the running client?
--
--  Every repair here is a runtime override, so "nothing changed in game" has
--  two very different causes: the addon was not reloaded, or a hook did not
--  install. Guessing between them from a screenshot is not possible, so ask.
-- ---------------------------------------------------------------------

local function Report(fmt, ...)
    DEFAULT_CHAT_FRAME:AddMessage("|cff66bbffDC-Journal|r " .. string.format(fmt, ...))
end

local function YesNo(v)
    return v and "|cff44ff44yes|r" or "|cffff5555NO|r"
end

SLASH_DCJOURNAL1 = "/dcjournal"
SLASH_DCJOURNAL2 = "/dcj"
SlashCmdList["DCJOURNAL"] = function()
    Report("fixups loaded    : %s", YesNo(true))
    Report("  portrait hook  : %s", YesNo(DCJournal_PortraitHooked))
    Report("  loot prime hook: %s", YesNo(DCJournal_LootPrimeHooked))
    Report("  loot filter    : %s", YesNo(DCJournal_LootFilterHooked))
    Report("  current filter : %s (0 = all classes)", tostring(EJ_GetLootFilter()))
    Report("current instance : %s", tostring(DCJournal.GetCurrentInstanceID and DCJournal.GetCurrentInstanceID()))

    local encID = EncounterJournal and EncounterJournal.encounterID
    local rows = encID and JOURNALENCOUNTERITEM[encID]
    if not rows then
        Report("no encounter open -- open a boss's Loot tab and run this again")
        return
    end

    local resolved, waiting = 0, {}
    for i = 1, #rows do
        if rows[i].name then
            resolved = resolved + 1
        else
            waiting[#waiting + 1] = rows[i][1]
        end
    end
    Report("loot rows        : %d resolved / %d total", resolved, #rows)
    if #waiting > 0 then
        Report("  still unresolved (server has not answered the item query): %s",
            table.concat(waiting, ", ", 1, math.min(#waiting, 8)))
    end
end
