-- ============================================================
-- DC-QoS: Action Bars Module - second pet bar
-- ============================================================
-- The stock pet bar has four places for spells, and a pet can know more. Six more buttons on the right of the same row
-- take the rest: left click casts, right click switches autocast, spells are dragged in from the pet spellbook or the
-- stock pet bar. They are children of the stock bar, so they show and hide with it, in combat too, and its stone frame
-- grows with them. Where the row has no room, because only the right one of the two upper bars is on, they stand above
-- the pet bar.
--
-- The buttons are protected: what they cast, and whether they show, can only be changed out of combat. A hunter, death
-- knight or mage gets the same pet back in a fight, but a warlock can summon another demon. Warlock buttons therefore
-- hold the spells of every demon seen so far, each behind a [pet:<family>] condition.
--
-- On the left, beside the other orders, stands "Move To": a click on it, a click on the ground, and the pet goes there and stays. It is a spell of
-- the player, which the server teaches with the first pet (DC/Pets/dc_pets.cpp).

local addon = DCQOS

local PetBar = {}
addon.PetBar = PetBar

local NUM_BUTTONS = 6
local BUTTON_SIZE = 30
local CELL = 38                 -- a button and the gap to the next
local STOCK_CELLS = 10
local ROW_HEIGHT = 42           -- from the pet bar to a row above it
local UPDATE_DELAY = 0.1
local TINT_INTERVAL = 0.2
-- How far below its own number the number of a freshly tamed pet can lie, see FindLayout.
local TAMED_NUMBER_GAP = 3
-- A demon's family is unknown until the client has its creature data.
local KEY_RETRIES = 5
local MOVE_TO_SPELL = 970152
local EMPTY_TEXTURE = "Interface\\Buttons\\UI-Quickslot"
local FILLED_TEXTURE = "Interface\\Buttons\\UI-Quickslot2"

local PET_CLASSES = { HUNTER = true, WARLOCK = true, DEATHKNIGHT = true, MAGE = true }

local EVENTS = {
    "PET_BAR_UPDATE", "PET_BAR_UPDATE_COOLDOWN", "PET_BAR_UPDATE_USABLE", "PET_BAR_SHOWGRID", "PET_BAR_HIDEGRID",
    "UNIT_PET", "SPELLS_CHANGED", "PLAYER_REGEN_DISABLED", "PLAYER_REGEN_ENABLED", "PLAYER_ENTERING_WORLD",
}

-- What else can stand in the pet bar's row. Of the gryphons only the lower part is more than air.
local NEIGHBOURS = { "MultiBarBottomLeft", "MultiBarBottomRight", "DCQOS_CustomBar_Main", "DCQOS_CustomBar_BottomLeft",
    "DCQOS_CustomBar_BottomRight", "MainMenuBarLeftEndCap", "MainMenuBarRightEndCap" }
local GRYPHON_HEIGHT = 72

-- The stock frame is one texture with ten cells in two rows. Cut at its cells it can have any length. From and to in
-- pixels, and the row.
local FRAME_TEXTURE = "Interface\\PetActionBar\\UI-PetBar"
local FRAME_HEIGHT = 44
local FRAME_ROWS = { { 0.015625, 0.359375 }, { 0.375, 0.71875 } }
local LEFT_END, FIRST_CELL, MIDDLE_CELL = { 0, 32, 1 }, { 32, 70, 1 }, { 70, 108, 1 }
local LAST_CELL, RIGHT_END = { 117, 155, 2 }, { 155, 184, 2 }

local buttons = {}
local moveTo
local row = {}                  -- the six buttons, and Move To as the last
local bookSlots = {}            -- spell name -> place in the pet spellbook, castable spells of the current pet only
local bookOrder = {}            -- the same names in spellbook order
local stockSpells = {}          -- place on the stock bar -> spell name at the last update
local class, grid, held, pending, queued, lastHunterKey
local placed                    -- where the buttons stand: "left" (Move To on the left), "right" or "above"
local framePieces = {}
local enabled, wanted = false, false
local keyTries = 0

-- ============================================================
-- What the current pet can do
-- ============================================================

local function Layouts()
    local db = addon.db
    db.petBars = db.petBars or {}
    local character = addon:GetCharacterKey()
    db.petBars[character] = db.petBars[character] or {}
    return db.petBars[character]
end

-- Under which key the current pet's layout is kept, nil without a pet of the player's own. A pet's GUID is 0xF140, six
-- digits pet number, six digits counter; charmed creatures and enslaved demons start with another high part.
local function PetKey()
    local guid = UnitGUID("pet")
    if not guid or guid:sub(1, 6):upper() ~= "0XF140" then
        return nil
    end
    if class == "HUNTER" then
        return guid:sub(7, 12):upper()
    elseif class == "WARLOCK" then
        return UnitCreatureFamily("pet")
    end
    return "pet"
end

-- A freshly tamed pet's GUID has a number the server drew just before the one the pet keeps (Unit::InitTamedPet). When
-- the pet is called the next time it comes with its own, and the layout made until then is found below it.
local function FindLayout(key)
    local layouts = Layouts()
    local layout = layouts[key]
    if class == "HUNTER" then
        local number = tonumber(key, 16)
        for gap = 1, TAMED_NUMBER_GAP do
            layout = layout or layouts[("%06X"):format(number - gap)]
        end
    end
    return layout
end

local function CurrentLayout()
    local key = PetKey()
    return key and FindLayout(key)
end

-- The layout the buttons are set to. They keep it while the pet is away, so that a pet called or an elemental summoned
-- in a fight finds its spells.
local function ButtonLayout()
    local key = "pet"
    if class == "HUNTER" then
        lastHunterKey = PetKey() or lastHunterKey
        key = lastHunterKey
    end
    return key and FindLayout(key)
end

local function ReadSpellbook()
    wipe(bookSlots)
    wipe(bookOrder)
    for i = 1, HasPetSpells() or 0 do
        local name = GetSpellName(i, BOOKTYPE_PET)
        if name and not IsPassiveSpell(i, BOOKTYPE_PET) then
            if not bookSlots[name] then
                bookOrder[#bookOrder + 1] = name
            end
            bookSlots[name] = i
        end
    end
end

local function StockSpell(slot)
    local name, _, _, isToken = GetPetActionInfo(slot)
    return not isToken and name or nil
end

local function RememberStockBar()
    for slot = 1, NUM_PET_ACTION_SLOTS do
        stockSpells[slot] = StockSpell(slot)
    end
end

local function FindSpell(layout, name)
    for i = 1, NUM_BUTTONS do
        if layout.slots[i] == name then
            return i
        end
    end
end

-- Brings the current pet's layout in line with its spellbook. A spell met for the first time goes to the first free
-- place unless the stock bar has it. One the player took off the bar stays off.
local function UpdateLayout()
    local key = PetKey()
    if not key or not bookOrder[1] or not PetHasActionBar() then
        return key ~= nil
    end

    local layouts = Layouts()
    local layout = layouts[key] or addon:DeepCopy(FindLayout(key) or { slots = {}, known = {} })
    layouts[key] = layout

    for i = 1, NUM_BUTTONS do
        if layout.slots[i] and not bookSlots[layout.slots[i]] then
            layout.slots[i] = nil
        end
    end
    for name in pairs(layout.known) do
        if not bookSlots[name] then
            layout.known[name] = nil
        end
    end

    local onStockBar = {}
    for _, name in pairs(stockSpells) do
        onStockBar[name] = true
    end
    for _, name in ipairs(bookOrder) do
        if not layout.known[name] then
            layout.known[name] = true
            if not onStockBar[name] and not FindSpell(layout, name) then
                for i = 1, NUM_BUTTONS do
                    if not layout.slots[i] then
                        layout.slots[i] = name
                        break
                    end
                end
            end
        end
    end
    return true
end

-- ============================================================
-- Where the buttons stand, and the frame around them
-- ============================================================

-- The left edge of a place, from that of the pet bar. 1 to 10 are the stock buttons, whose seventh is a pixel closer.
local function CellX(cell)
    return 36 + (cell - 1) * CELL - (cell > 6 and placed ~= "above" and 1 or 0)
end

local function IsRowFree(from, to)
    local stock = PetActionBarFrame
    local scale, x, y = stock:GetEffectiveScale(), stock:GetLeft(), stock:GetBottom()
    local left, right = (x + CellX(from)) * scale, (x + CellX(to) + BUTTON_SIZE) * scale
    local bottom, top = y * scale, (y + BUTTON_SIZE) * scale
    if left < 0 or right > UIParent:GetRight() * UIParent:GetEffectiveScale() then
        return false
    end

    for _, name in ipairs(NEIGHBOURS) do
        local frame = _G[name]
        local first = _G[name .. "Button1"]
        -- The module's own layout takes the buttons out of the stock bars and leaves those where they were
        if frame and frame:IsVisible() and frame:GetLeft() and (not first or first:GetParent() == frame) then
            local other = (frame.GetEffectiveScale and frame or frame:GetParent()):GetEffectiveScale()
            local height = name:find("EndCap") and GRYPHON_HEIGHT or frame:GetHeight()
            if frame:GetLeft() * other < right and frame:GetRight() * other > left
                and frame:GetBottom() * other < top and (frame:GetBottom() + height) * other > bottom then
                return false
            end
        end
    end
    return true
end

local function FindPlacement()
    -- Further right than usual the stock bar has stances or totems on its left
    if PETACTIONBAR_XPOS == 36 and IsRowFree(0, 0) and IsRowFree(STOCK_CELLS + 1, STOCK_CELLS + NUM_BUTTONS) then
        return "left"
    end
    return IsRowFree(STOCK_CELLS + 1, STOCK_CELLS + NUM_BUTTONS + 1) and "right" or "above"
end

local function CellOf(index)
    if placed == "above" then
        return index
    end
    return placed == "left" and index > NUM_BUTTONS and 0 or STOCK_CELLS + index
end

-- Out of combat only. While the stock bar slides in or out it is not where it will be.
local function PlaceButtons()
    local mode = PetActionBarFrame.mode
    if mode == "show" or mode == "hide" or not PetActionBarFrame:GetLeft() then
        return
    end
    PetBar.seenX, PetBar.seenY = PetActionBarFrame:GetLeft(), PetActionBarFrame:GetBottom()
    PetBar.seenRight = MultiBarBottomRight:IsVisible()
    local now = FindPlacement()
    if now == placed then
        return
    end
    placed = now
    for index, button in ipairs(row) do
        button:ClearAllPoints()
        button:SetPoint("BOTTOMLEFT", PetBar.bar, "BOTTOMLEFT", CellX(CellOf(index)),
            placed == "above" and ROW_HEIGHT + 2 or 2)
    end
end

local function CutTexture(texture, piece)
    local row = FRAME_ROWS[piece[3]]
    texture:SetWidth(piece[2] - piece[1])
    texture:SetTexCoord(piece[1] / 256, piece[2] / 256, row[1], row[2])
end

-- The stock halves of the frame, without the ends that other cells follow
local function CutStockFrame(cutLeft, cutRight)
    CutTexture(SlidingActionBarTexture0, { cutLeft and 70 or 0, 256, 1 })
    SlidingActionBarTexture0:SetPoint("TOPLEFT", PetActionBarFrame, "TOPLEFT", cutLeft and 70 or 0, 0)
    CutTexture(SlidingActionBarTexture1, { 0, cutRight and 117 or 184, 2 })
end

-- From the first to the last place in use. Stock hides its frame while the left one of the two upper bars is on, and
-- this follows it.
local function DrawFrame()
    local from, to
    if placed and SlidingActionBarTexture0:IsShown() then
        for index, button in ipairs(row) do
            if button:IsShown() then
                local cell = CellOf(index)
                from, to = math.min(from or cell, cell), math.max(to or cell, cell)
            end
        end
    end
    local key = from and placed .. from .. ":" .. to or ""
    if PetBar.frameKey == key then
        return
    end
    PetBar.frameKey = key

    local used = 0
    local function Put(piece, x)
        used = used + 1
        local texture = framePieces[used]
        if not texture then
            texture = PetBar.bar:CreateTexture(nil, "BACKGROUND")
            texture:SetTexture(FRAME_TEXTURE)
            texture:SetHeight(FRAME_HEIGHT)
            framePieces[used] = texture
        end
        CutTexture(texture, piece)
        texture:SetPoint("TOPLEFT", PetBar.bar, "TOPLEFT", x, placed == "above" and ROW_HEIGHT or 0)
        texture:Show()
    end
    -- The cells first..last, with the ends of the frame where these are its ends
    local function PutCells(first, last, atStart, atEnd)
        for cell = first, last do
            local piece = MIDDLE_CELL
            if cell == first and atStart then
                piece = FIRST_CELL
                Put(LEFT_END, CellX(cell) - 36)
            elseif cell == last and atEnd then
                piece = LAST_CELL
            end
            Put(piece, CellX(cell) - 4)
        end
        if atEnd then
            Put(RIGHT_END, CellX(last) + 34)
        end
    end

    local cutLeft = from and placed ~= "above" and from < 1
    local cutRight = from and placed ~= "above" and to > STOCK_CELLS
    CutStockFrame(cutLeft, cutRight)
    if from and placed == "above" then
        PutCells(1, to, true, true)
    end
    if cutLeft then
        PutCells(from, 1, true, false)
    end
    if cutRight then
        PutCells(STOCK_CELLS, to, false, true)
    end
    for i = used + 1, #framePieces do
        framePieces[i]:Hide()
    end
end

-- Asked every fifth of a second, so it looks at little: the stock code moves the pet bar when another bar comes or goes.
local function FollowStockBar()
    if not InCombatLockdown() and (PetActionBarFrame:GetLeft() ~= PetBar.seenX
        or PetActionBarFrame:GetBottom() ~= PetBar.seenY or MultiBarBottomRight:IsVisible() ~= PetBar.seenRight) then
        PlaceButtons()
    end
    DrawFrame()
end

-- ============================================================
-- Buttons
-- ============================================================

-- Stock rechecks a visibility driver five times a second, in combat too, which an addon may not do itself.
local function SetVisibility(button, conditions)
    if button.conditions ~= conditions then
        button.conditions = conditions
        if conditions then
            RegisterStateDriver(button, "visibility", conditions)
        else
            UnregisterStateDriver(button, "visibility")
        end
    end
end

-- Protected part, out of combat only: what a click does and whether the button shows.
local function ApplyButton(button)
    local index = button:GetID()
    local showEmpty = grid and CurrentLayout()
    local cast, toggle, conditions

    if class == "WARLOCK" then
        local spells, shows = {}, {}
        for family, layout in pairs(Layouts()) do
            if layout.slots[index] then
                spells[#spells + 1] = ("[pet:%s] %s"):format(family, layout.slots[index])
                shows[#shows + 1] = ("[pet:%s] show"):format(family)
            end
        end
        if spells[1] then
            local list = table.concat(spells, "; ")
            cast = SLASH_CAST1 .. " " .. list
            toggle = SLASH_PET_AUTOCASTTOGGLE1 .. " " .. list
            conditions = table.concat(shows, "; ") .. "; hide"
        end
        button:SetAttribute("type1", cast and "macro")
        button:SetAttribute("macrotext1", cast)
    else
        local layout = ButtonLayout()
        cast = layout and layout.slots[index]
        toggle = cast and SLASH_PET_AUTOCASTTOGGLE1 .. " " .. cast
        button:SetAttribute("type1", cast and "spell")
        button:SetAttribute("spell1", cast)
    end
    button:SetAttribute("type2", toggle and "macro")
    button:SetAttribute("macrotext2", toggle)

    SetVisibility(button, not showEmpty and conditions or nil)
    if showEmpty then
        button:Show()
    elseif not conditions then
        if cast then button:Show() else button:Hide() end
    end
end

local function UpdateCooldown(button)
    local slot = button.bookSlot
    if slot then
        CooldownFrame_SetTimer(button.cooldown, GetSpellCooldown(slot, BOOKTYPE_PET))
    else
        button.cooldown:Hide()
    end
end

-- Red: the pet is too far from the target. Blue: it lacks the focus, mana or energy.
local function UpdateTint(button)
    local slot = button.bookSlot
    if not slot then
        return
    end
    local _, noPower = IsUsableSpell(slot, BOOKTYPE_PET)
    if IsSpellInRange(slot, BOOKTYPE_PET, "target") == 0 then
        button.icon:SetVertexColor(0.8, 0.1, 0.1)
    elseif noPower then
        button.icon:SetVertexColor(0.5, 0.5, 1)
    else
        button.icon:SetVertexColor(1, 1, 1)
    end
end

-- Out of combat only, like the others. What it casts never changes.
local function ApplyMoveTo()
    if IsSpellKnown(MOVE_TO_SPELL) then
        moveTo.icon:SetTexture(select(3, GetSpellInfo(MOVE_TO_SPELL)))
        moveTo:Show()
    else
        moveTo:Hide()
    end
end

-- Unprotected part, at any time: icon, autocast marks, cooldown and tint.
local function DrawButton(button)
    local layout = CurrentLayout()
    local name = layout and layout.slots[button:GetID()]
    local slot = name and bookSlots[name]
    local allowed, active

    button.bookSlot = slot
    if slot then
        button.icon:SetTexture(GetSpellTexture(slot, BOOKTYPE_PET))
        -- The server switches the pet bar off in some places, arenas for example
        SetDesaturation(button.icon, not GetPetActionsUsable() and 1 or nil)
        button.icon:Show()
        button:SetNormalTexture(FILLED_TEXTURE)
        allowed, active = GetSpellAutocast(slot, BOOKTYPE_PET)
    else
        button.icon:Hide()
        button:SetNormalTexture(EMPTY_TEXTURE)
    end

    if allowed then button.autoCastable:Show() else button.autoCastable:Hide() end
    if active then AutoCastShine_AutoCastStart(button.shine) else AutoCastShine_AutoCastStop(button.shine) end
    UpdateCooldown(button)
    UpdateTint(button)
end

local function Update()
    if not enabled then
        return
    end
    ReadSpellbook()
    RememberStockBar()
    if InCombatLockdown() then
        pending = true
    else
        pending = nil
        if UpdateLayout() then
            keyTries = 0
        elseif class == "WARLOCK" and UnitExists("pet") and keyTries < KEY_RETRIES then
            keyTries = keyTries + 1
            addon:DelayedCall(1, Update)
        end
        for _, button in ipairs(buttons) do
            ApplyButton(button)
        end
        ApplyMoveTo()
        PlaceButtons()
    end
    for _, button in ipairs(buttons) do
        DrawButton(button)
    end
    SetDesaturation(moveTo.icon, not GetPetActionsUsable() and 1 or nil)
    DrawFrame()
end

-- One summon sends a handful of events, and the spellbook and the stock bar arrive one after the other.
local function QueueUpdate()
    if queued then
        return
    end
    queued = true
    addon:DelayedCall(UPDATE_DELAY, function()
        queued = nil
        Update()
    end)
end

-- ============================================================
-- Dragging
-- ============================================================
-- GetCursorInfo() returns nothing for a pet spell on the cursor, so what is held is noted when it is picked up. The
-- grid events say whether a pet spell is on the cursor at all.

local function OnPickupSpell(slot, bookType)
    if grid and bookType == BOOKTYPE_PET and type(slot) == "number" then
        held = GetSpellName(slot, BOOKTYPE_PET)
    end
end

-- The client has emptied or refilled the place by now, but the last update still knows what was there. An order such as
-- Attack has no spell name and is not taken.
local function OnPickupPetAction(slot)
    held = grid and stockSpells[tonumber(slot)] or nil
end

local function PlaceHeldSpell(button)
    local layout = CurrentLayout()
    local name, index = held, button:GetID()
    if InCombatLockdown() or not layout or not name or not bookSlots[name] then
        return
    end

    local previous, from = layout.slots[index], FindSpell(layout, name)
    if from then
        layout.slots[from] = previous
        previous = nil
    end
    layout.slots[index] = name
    ClearCursor()
    if previous and previous ~= name then
        PickupSpell(bookSlots[previous], BOOKTYPE_PET)
    end
    Update()
end

local function OnDragStart(self)
    if InCombatLockdown() or (LOCK_ACTIONBAR == "1" and not IsModifiedClick("PICKUPACTION")) then
        return
    end
    local layout, index = CurrentLayout(), self:GetID()
    local name = layout and layout.slots[index]
    if not name or not bookSlots[name] then
        return
    end
    PickupSpell(bookSlots[name], BOOKTYPE_PET)
    if held == name then
        layout.slots[index] = nil
        Update()
    end
end

-- A click with a spell on the cursor puts it down instead of casting.
local function OnPreClick(self)
    if held and not InCombatLockdown() then
        self.placing = true
        self:SetAttribute("type1", nil)
        self:SetAttribute("type2", nil)
    end
end

local function OnPostClick(self)
    self:SetChecked(nil)
    if self.placing then
        self.placing = nil
        PlaceHeldSpell(self)
        Update()
    end
end

local function OnEnter(self)
    if self.bookSlot then
        GameTooltip_SetDefaultAnchor(GameTooltip, self)
        GameTooltip:SetSpell(self.bookSlot, BOOKTYPE_PET)
        GameTooltip:Show()
    end
end

local function OnLeave()
    GameTooltip:Hide()
end

-- ============================================================
-- Creation and events
-- ============================================================

local function CreatePlainButton(name, index, bar)
    local button = CreateFrame("CheckButton", name, bar, "SecureActionButtonTemplate, ActionButtonTemplate")
    button:SetID(index)
    button:SetFrameStrata("MEDIUM")
    button:SetWidth(BUTTON_SIZE)
    button:SetHeight(BUTTON_SIZE)
    button:RegisterForClicks("AnyUp")
    button.icon = _G[name .. "Icon"]
    -- The size of the stock pet buttons
    local border = _G[name .. "NormalTexture"]
    border:SetWidth(54)
    border:SetHeight(54)
    button:SetScript("OnLeave", OnLeave)
    button:Hide()
    return button
end

local function CreateMoveTo(bar)
    local button = CreatePlainButton("DCQOSPetMoveTo", NUM_BUTTONS + 1, bar)
    button:SetAttribute("type1", "spell")
    button:SetAttribute("spell1", MOVE_TO_SPELL)
    button:SetScript("PostClick", function(self)
        self:SetChecked(nil)
    end)
    button:SetScript("OnEnter", function(self)
        GameTooltip_SetDefaultAnchor(GameTooltip, self)
        GameTooltip:SetHyperlink("spell:" .. MOVE_TO_SPELL)
        GameTooltip:Show()
    end)
    return button
end

local function CreateButton(index, bar)
    local name = "DCQOSPetButton" .. index
    local button = CreatePlainButton(name, index, bar)
    button:RegisterForDrag("LeftButton", "RightButton")

    button.cooldown = _G[name .. "Cooldown"]
    button.cooldown:ClearAllPoints()
    button.cooldown:SetWidth(33)
    button.cooldown:SetHeight(33)
    button.cooldown:SetPoint("CENTER", button, "CENTER", -2, -1)
    button.autoCastable = button:CreateTexture(nil, "OVERLAY")
    button.autoCastable:SetTexture("Interface\\Buttons\\UI-AutoCastableOverlay")
    button.autoCastable:SetWidth(58)
    button.autoCastable:SetHeight(58)
    button.autoCastable:SetPoint("CENTER", button, "CENTER", 0, 0)
    button.autoCastable:Hide()
    button.shine = CreateFrame("Frame", name .. "Shine", button, "AutoCastShineTemplate")
    button.shine:SetPoint("CENTER", button, "CENTER", 0, 0)

    button:SetScript("PreClick", OnPreClick)
    button:SetScript("PostClick", OnPostClick)
    button:SetScript("OnDragStart", OnDragStart)
    button:SetScript("OnReceiveDrag", PlaceHeldSpell)
    button:SetScript("OnEnter", OnEnter)
    return button
end

local function CreateBar()
    local bar = CreateFrame("Frame", "DCQOSPetBar", PetActionBarFrame)
    bar:SetAllPoints(PetActionBarFrame)
    for i = 1, NUM_BUTTONS do
        buttons[i] = CreateButton(i, bar)
    end
    moveTo = CreateMoveTo(bar)
    for i, button in ipairs(buttons) do
        row[i] = button
    end
    row[NUM_BUTTONS + 1] = moveTo

    local elapsed = 0
    bar:SetScript("OnUpdate", function(_, passed)
        elapsed = elapsed + passed
        if elapsed >= TINT_INTERVAL then
            elapsed = 0
            FollowStockBar()
            for _, button in ipairs(buttons) do
                UpdateTint(button)
            end
        end
    end)

    hooksecurefunc("PickupSpell", OnPickupSpell)
    hooksecurefunc("PickupPetAction", OnPickupPetAction)
    PetBar.bar = bar
end

local function SetGrid(shown)
    grid = shown
    if not shown then
        held = nil
    end
    if InCombatLockdown() then
        pending = true
    elseif enabled then
        for _, button in ipairs(buttons) do
            ApplyButton(button)
            DrawButton(button)
        end
        DrawFrame()
    end
end

local function OnEvent(_, event, unit)
    if event == "PLAYER_REGEN_ENABLED" then
        if wanted ~= enabled then
            PetBar.SetEnabled(wanted)
        elseif pending then
            Update()
        end
    elseif event == "PET_BAR_SHOWGRID" then
        SetGrid(true)
    elseif event == "PET_BAR_HIDEGRID" then
        SetGrid(nil)
    elseif event == "PLAYER_REGEN_DISABLED" then
        -- The last moment to hide the empty places
        if grid then
            SetGrid(nil)
        end
    elseif event == "PET_BAR_UPDATE_COOLDOWN" then
        for _, button in ipairs(buttons) do
            UpdateCooldown(button)
        end
    elseif event ~= "UNIT_PET" then
        QueueUpdate()
    elseif unit == "player" then
        keyTries = 0
        QueueUpdate()
    end
end

-- In combat the client refuses both, and PLAYER_REGEN_ENABLED makes up for it.
function PetBar.SetEnabled(on)
    class = select(2, UnitClass("player"))
    if not PET_CLASSES[class] then
        return
    end

    wanted = on and true or false
    if not PetBar.events then
        PetBar.events = CreateFrame("Frame")
        PetBar.events:SetScript("OnEvent", OnEvent)
    end
    PetBar.events:RegisterEvent("PLAYER_REGEN_ENABLED")
    if InCombatLockdown() or wanted == enabled then
        return
    end

    enabled = wanted
    if enabled then
        for _, event in ipairs(EVENTS) do
            PetBar.events:RegisterEvent(event)
        end
        if not PetBar.bar then
            CreateBar()
        end
        PetBar.bar:Show()
        Update()
    else
        PetBar.events:UnregisterAllEvents()
        PetBar.bar:Hide()
        PetBar.frameKey = nil
        CutStockFrame(false, false)
    end
end
