--[[
    DC-Collection UI/MainFrame.lua
    ==============================
    
    Main collection window frame with tabs and content areas.
    
    Author: DarkChaos-255
    Version: 1.0.0
]]

local DC = DCCollection
local L = DC.L

local addonNameGlobal = ...
local ADDON_PATH = "Interface\\AddOns\\" .. (addonNameGlobal or "DC-Collection") .. "\\"
local BG_FELLEATHER = "Interface\\DC\\Shared\\FelLeather_512.tga"
local ICON_COLLECTION = ADDON_PATH .. "Textures\\Icons\\Collection_64.tga"
local BG_TINT_ALPHA = 0.60
local DEFAULT_MAINFRAME_Y_OFFSET = 40
local WARDROBE_CONTENT_BOTTOM_INSET = 8

local function SetWidgetEnabled(widget, enabled)
    if not widget then
        return
    end
    if type(widget.SetEnabled) == "function" then
        widget:SetEnabled(enabled and true or false)
        return
    end
    if enabled then
        if type(widget.Enable) == "function" then
            widget:Enable()
        end
    else
        if type(widget.Disable) == "function" then
            widget:Disable()
        end
    end
end

local function GetRarityColor(self, rarity)
    local r = rarity or 1
    local rarityColors = self.RARITY_COLORS or self.RarityColors

    if not rarityColors or not next(rarityColors) then
        rarityColors = {
            [0] = {0.62, 0.62, 0.62}, -- poor
            [1] = {1.00, 1.00, 1.00}, -- common
            [2] = {0.12, 1.00, 0.00}, -- uncommon
            [3] = {0.00, 0.44, 0.87}, -- rare
            [4] = {0.64, 0.21, 0.93}, -- epic
            [5] = {1.00, 0.50, 0.00}, -- legendary
            [6] = {0.90, 0.80, 0.50}, -- artifact
            [7] = {0.90, 0.80, 0.50}, -- heirloom
        }
        self.RARITY_COLORS = rarityColors
    end

    local c = rarityColors[r] or { 1, 1, 1 }
    -- DC.RarityColors (Core.lua) uses named keys {r=,g=,b=}; the local
    -- fallback table above uses array indices {r,g,b} -- accept either shape.
    return c.r or c[1] or 1, c.g or c[2] or 1, c.b or c[3] or 1
end

local function ApplyStableModelCamera(model, options)
    if not model then
        return
    end

    local refreshCamera = true
    if options and options.refreshCamera == false then
        refreshCamera = false
    end

    local distance = model.cameraDistance or model._dcDefaultCamDist or 1.6
    local baseScale = model.baseCamDistanceScale or 2.5

    if model.SetCamDistanceScale then
        pcall(function()
            model:SetCamDistanceScale(baseScale * distance)
        end)
    end

    if refreshCamera and model.SetCamera then
        local cameraId = model._dcCameraId
        if cameraId == nil then
            cameraId = 0
        end

        -- Warm-reset to camera 0 first to reduce random close-up camera states.
        pcall(function()
            model:SetCamera(0)
        end)

        if cameraId ~= 0 then
            pcall(function()
                model:SetCamera(cameraId)
            end)
        end
    end

    if model._dcUseModelScaleZoom and model.SetModelScale then
        local baseDistance = model._dcBaseDistanceForScale or
            model._dcDefaultCamDist or 1.6
        local scale = baseDistance / math.max(0.01, distance)
        if scale < 0.45 then
            scale = 0.45
        elseif scale > 1.6 then
            scale = 1.6
        end
        pcall(function()
            model:SetModelScale(scale)
        end)
    elseif model.SetModelScale then
        pcall(function()
            model:SetModelScale(1.0)
        end)
    end
end

local function ToPositiveNumber(value)
    local n = nil
    if type(value) == "number" then
        n = value
    elseif type(value) == "string" then
        n = tonumber(value)
    end

    if n and n > 0 then
        return n
    end

    return nil
end

local function ResolveMountSpellId(item)
    if type(item) ~= "table" then
        return nil
    end

    local def = item.definition or {}
    return
        ToPositiveNumber(item.id) or
        ToPositiveNumber(item.spellId) or
        ToPositiveNumber(item.spell_id) or
        ToPositiveNumber(def.spellId) or
        ToPositiveNumber(def.spell_id)
end

local function GetMountCompanionIndexBySpell(spellId)
    local resolvedSpellId = ToPositiveNumber(spellId)
    if not resolvedSpellId then
        return nil
    end

    if type(GetNumCompanions) ~= "function" or
        type(GetCompanionInfo) ~= "function" then
        return nil
    end

    local numMounts = tonumber(GetNumCompanions("MOUNT")) or 0
    for i = 1, numMounts do
        local _, _, companionSpellId = GetCompanionInfo("MOUNT", i)
        if ToPositiveNumber(companionSpellId) == resolvedSpellId then
            return i
        end
    end

    return nil
end

local function CursorHasPayload()
    if type(GetCursorInfo) == "function" then
        return GetCursorInfo() ~= nil
    end

    return nil
end

-- Pets are identified the way PetModule:SummonPet identifies them: by spell id
-- OR creature id, because a pet definition may carry either and the collection
-- key (item.id) is sometimes one and sometimes the other. Offer the key to both
-- matchers rather than guessing which kind it is.
local function ResolvePetIds(item)
    if type(item) ~= "table" then
        return nil, nil
    end

    local def = item.definition or {}

    local spellId =
        ToPositiveNumber(item.spellId) or
        ToPositiveNumber(item.spell_id) or
        ToPositiveNumber(def.spellId) or
        ToPositiveNumber(def.spell_id) or
        ToPositiveNumber(def.spellID)

    local creatureId =
        ToPositiveNumber(item.creatureId) or
        ToPositiveNumber(item.creature_id) or
        ToPositiveNumber(def.creatureId) or
        ToPositiveNumber(def.creature_id) or
        ToPositiveNumber(def.creatureID)

    local key = ToPositiveNumber(item.id)
    return spellId or key, creatureId or key
end

-- Returns the CRITTER companion slot for a pet, plus the summon spell id the
-- client has on file for it. Mirrors the lookup in PetModule:SummonPet.
local function GetCritterCompanionIndex(spellId, creatureId)
    if not spellId and not creatureId then
        return nil
    end

    if type(GetNumCompanions) ~= "function" or
        type(GetCompanionInfo) ~= "function" then
        return nil
    end

    local numCritters = tonumber(GetNumCompanions("CRITTER")) or 0
    for i = 1, numCritters do
        local companionCreatureId, _, companionSpellId = GetCompanionInfo("CRITTER", i)
        if (spellId and ToPositiveNumber(companionSpellId) == spellId) or
            (creatureId and ToPositiveNumber(companionCreatureId) == creatureId) then
            return i, ToPositiveNumber(companionSpellId)
        end
    end

    return nil
end

-- Puts a collected mount or pet on the cursor so it can be dropped onto an
-- action bar. Returns true when something actually ended up on the cursor.
--
-- Mounts and pets need opposite orderings. A mount's summon spell is in the
-- player's spellbook, so PickupSpell works and is tried first. A companion
-- pet's summon spell is not, so PickupSpell usually fails for pets and
-- PickupCompanion("CRITTER", index) is the reliable path -- the same call
-- Blizzard's own companion tab uses.
-- forcedType lets a caller that already knows what it is holding say so. The
-- Pet Journal's rows carry a bare pet record with no .type field, and guessing
-- from the record's shape would be fragile.
local function PickupCollectionItemForActionBar(item, forcedType)
    if type(item) ~= "table" then
        return false
    end

    local collType = forcedType or item.type
    if collType == "shop" then
        collType = item.collectionTypeName
    end

    if item.collected == false then
        return false
    end

    -- Never clobber something the player is already dragging.
    if CursorHasPayload() == true then
        return false
    end

    if collType == "mounts" then
        local spellId = ResolveMountSpellId(item)
        if not spellId then
            return false
        end

        if type(PickupSpell) == "function" then
            local okSpell = pcall(PickupSpell, spellId)
            if okSpell then
                local cursorAfterSpell = CursorHasPayload()
                if cursorAfterSpell ~= false then
                    return true
                end
            end
        end

        local companionIndex = GetMountCompanionIndexBySpell(spellId)
        if companionIndex and type(PickupCompanion) == "function" then
            local okCompanion = pcall(PickupCompanion, "MOUNT", companionIndex)
            if okCompanion then
                local cursorAfterCompanion = CursorHasPayload()
                if cursorAfterCompanion ~= false then
                    return true
                end
            end
        end

        return false
    end

    if collType == "pets" then
        local spellId, creatureId = ResolvePetIds(item)
        local companionIndex, companionSpellId = GetCritterCompanionIndex(spellId, creatureId)

        local companionApiAvailable =
            type(GetNumCompanions) == "function" and
            type(GetCompanionInfo) == "function"

        -- No matching CRITTER slot while the API is working means the player
        -- simply does not have this companion. Refuse, rather than trying to
        -- pick up a summon spell they do not know -- the collection can list
        -- pets the character has not learned.
        if not companionIndex and companionApiAvailable then
            return false
        end

        if companionIndex and type(PickupCompanion) == "function" then
            local okCompanion = pcall(PickupCompanion, "CRITTER", companionIndex)
            if okCompanion then
                local cursorAfterCompanion = CursorHasPayload()
                if cursorAfterCompanion ~= false then
                    return true
                end
            end
        end

        -- Either PickupCompanion is missing, or it declined. The spell id the
        -- client reported for the companion is more trustworthy than the one in
        -- our definition, so prefer it.
        local summonSpellId = companionSpellId or spellId
        if summonSpellId and type(PickupSpell) == "function" then
            local okSpell = pcall(PickupSpell, summonSpellId)
            if okSpell then
                local cursorAfterSpell = CursorHasPayload()
                if cursorAfterSpell ~= false then
                    return true
                end
            end
        end

        return false
    end

    return false
end

-- Shared with UI/PetJournalFrame.lua, which has its own pet rows and needs the
-- same cursor behaviour. Kept as one implementation rather than two.
function DC:PickupCollectionItemForActionBar(item, forcedType)
    return PickupCollectionItemForActionBar(item, forcedType)
end

local function GetMountCompanionDisplayIdBySpell(spellId)
    local resolvedSpellId = ToPositiveNumber(spellId)
    if not resolvedSpellId then
        return nil
    end

    if type(GetNumCompanions) ~= "function" or
        type(GetCompanionInfo) ~= "function" then
        return nil
    end

    local numMounts = tonumber(GetNumCompanions("MOUNT")) or 0
    for i = 1, numMounts do
        local creatureId, _, companionSpellId = GetCompanionInfo("MOUNT", i)
        if ToPositiveNumber(companionSpellId) == resolvedSpellId then
            return ToPositiveNumber(creatureId)
        end
    end

    return nil
end

local function ResolveMountPreviewDisplayId(item)
    if type(item) ~= "table" then
        return nil
    end

    local def = item.definition or {}

    -- Prefer explicit display/model fields from server definitions.
    local displayId =
        ToPositiveNumber(def.previewDisplayId) or
        ToPositiveNumber(def.preview_display_id) or
        ToPositiveNumber(def.displayId) or
        ToPositiveNumber(def.display_id) or
        ToPositiveNumber(def.creatureDisplayId) or
        ToPositiveNumber(def.creature_display_id) or
        ToPositiveNumber(def.modelId) or
        ToPositiveNumber(def.model_id) or
        ToPositiveNumber(item.displayId) or
        ToPositiveNumber(item.display_id)
    if displayId then
        return displayId
    end

    -- Blizzard's companion preview relies on spell -> creature mapping.
    local spellId =
        ToPositiveNumber(item.id) or
        ToPositiveNumber(item.spellId) or
        ToPositiveNumber(item.spell_id) or
        ToPositiveNumber(def.spellId) or
        ToPositiveNumber(def.spell_id)

    local companionDisplayId = GetMountCompanionDisplayIdBySpell(spellId)
    if companionDisplayId then
        return companionDisplayId
    end

    -- Last-resort legacy field used by some custom servers.
    return
        ToPositiveNumber(def.creatureId) or
        ToPositiveNumber(def.creature_id) or
        ToPositiveNumber(def.creatureID)
end

local function ResolveMountPreviewCreatureId(item)
    if type(item) ~= "table" then
        return nil
    end

    local spellId =
        ToPositiveNumber(item.id) or
        ToPositiveNumber(item.spellId) or
        ToPositiveNumber(item.spell_id)

    if item.collected then
        local companionCreatureId = GetMountCompanionDisplayIdBySpell(spellId)
        if companionCreatureId then
            return companionCreatureId
        end
    end

    local def = item.definition or {}
    return
        ToPositiveNumber(def.previewCreatureId) or
        ToPositiveNumber(def.preview_creature_id) or
        ToPositiveNumber(def.creatureId) or
        ToPositiveNumber(def.creature_id) or
        ToPositiveNumber(def.creatureID) or
        ToPositiveNumber(def.entryId) or
        ToPositiveNumber(def.entry_id) or
        ToPositiveNumber(def.entry) or
        ToPositiveNumber(item.creatureId) or
        ToPositiveNumber(item.creature_id) or
        ToPositiveNumber(item.creatureID)
end

local function HasLoadedModel(model)
    if not model or type(model.GetModel) ~= "function" then
        return true
    end

    local currentModel = model:GetModel()
    return currentModel ~= nil and currentModel ~= ""
end

local function TrySetModelById(model, modelId)
    local resolvedId = ToPositiveNumber(modelId)
    if not model or not resolvedId then
        return false
    end

    if type(model.SetDisplayInfo) == "function" then
        local okDisplay = pcall(model.SetDisplayInfo, model, resolvedId)
        if okDisplay then
            return true
        end
    end

    if type(model.SetCreature) == "function" then
        local okCreature = pcall(model.SetCreature, model, resolvedId)
        if okCreature then
            return true
        end
    end

    return false
end

local function ReportMountPreviewIssue(item, reason)
    if not DC or type(item) ~= "table" then
        return
    end

    local spellId =
        ToPositiveNumber(item.id) or
        ToPositiveNumber(item.spellId) or
        ToPositiveNumber(item.spell_id)
    local key = string.format("%s:%s", tostring(spellId or item.id or "?"), tostring(reason or "unknown"))

    DC._mountPreviewIssueSeen = DC._mountPreviewIssueSeen or {}
    if DC._mountPreviewIssueSeen[key] then
        return
    end
    DC._mountPreviewIssueSeen[key] = true

    local message = string.format("Mount preview issue: %s (spellId=%s, name=%s)",
        tostring(reason or "unknown"),
        tostring(spellId or "?"),
        tostring(item.name or "?"))

    if type(DC.Debug) == "function" then
        DC:Debug(message)
    end

    if type(DC.LogNetEvent) == "function" then
        DC:LogNetEvent("warn", "mount", message, {
            spellId = spellId,
            name = item.name,
            reason = reason,
        })
    end

    local now = (type(GetTime) == "function" and GetTime()) or (type(time) == "function" and time()) or 0
    local last = tonumber(DC._lastMountPreviewIssuePrintAt or 0) or 0
    if now <= 0 or (now - last) >= 6 then
        if now > 0 then
            DC._lastMountPreviewIssuePrintAt = now
        end
        if type(DC.Print) == "function" then
            DC:Print("|cffffcc00[Mount Preview]|r Some mounts could not be previewed. Use /dcc netlog 40 for details.")
        end
    end
end

function DC:ResolveDefinitionIcon(collType, id, def)
    -- Stored icons can be bare file names (server-sent pet definitions), and
    -- server mount definitions have none: see "DEFINITION ICONS" in Cache.lua.
    if type(self.NormalizeIconPath) == "function" then
        local icon = self:NormalizeIconPath(def and def.icon)
            or self:GetLocalCollectionIcon(collType, id)
        if icon then
            return icon
        end
    elseif def and def.icon and def.icon ~= "" then
        return def.icon
    end

    local numericId = tonumber(id) or id

    -- Helper to try getting item icon
    local function TryGetItemIcon(itemId)
        if not itemId then return nil end
        -- Try GetItemIcon if available (custom/retail)
        if type(GetItemIcon) == "function" then
            local icon = GetItemIcon(itemId)
            if icon then return icon end
        end
        -- Try GetItemInfo
        if type(GetItemInfo) == "function" then
            local texture = select(10, GetItemInfo(itemId))
            if texture then return texture end
        end
        return nil
    end

    if collType == "mounts" then
        -- Mounts use spell ID - GetSpellTexture is the most reliable in WotLK
        if type(GetSpellTexture) == "function" and numericId then
            local texture = GetSpellTexture(numericId)
            if texture and texture ~= "" then
                return texture
            end
        end
        if type(GetSpellInfo) == "function" and numericId then
            local _, _, icon = GetSpellInfo(numericId)
            if icon and icon ~= "" then
                return icon
            end
        end

        -- Some mount definitions include itemId for the mount item
        if def then
            local itemId = def.itemId or def.item_id or def.itemID
            if itemId then
                itemId = tonumber(itemId) or itemId
                local icon = TryGetItemIcon(itemId)
                if icon then return icon end
            end
        end
    elseif collType == "pets" then
        -- Companion pets: try item info first, then spell
        local itemId = def and (def.itemId or def.item_id or def.itemID)
        local spellId = def and (def.spellId or def.spell_id or def.spellID)
        
        -- If no explicit IDs, assume numericId is Item ID
        if not itemId and not spellId then
             itemId = numericId
        end

        -- Try Item Info
        local icon = TryGetItemIcon(itemId)
        if icon then return icon end

        -- Try Spell Info (fallback or if explicit spellId)
        local sId = spellId or numericId
        if sId then
            if type(GetSpellTexture) == "function" then
                local texture = GetSpellTexture(sId)
                if texture and texture ~= "" then
                    return texture
                end
            end
            if type(GetSpellInfo) == "function" then
                local _, _, icon = GetSpellInfo(sId)
                if icon and icon ~= "" then
                    return icon
                end
            end
        end
        
        -- Fallback default
        return "Interface\\Icons\\INV_Box_PetCarrier_01"
    elseif collType == "heirlooms" then
        -- Heirlooms: item ID -> GetItemInfo (10th return = texture)
        local itemId = numericId
        if def then
            itemId = def.itemId or def.item_id or def.itemID or numericId
        end
        itemId = tonumber(itemId) or itemId

        local icon = TryGetItemIcon(itemId)
        if icon then return icon end

        -- Fallback: default heirloom icon
        return "Interface\\Icons\\INV_Misc_Rune_01"
    elseif collType == "toys" then
        -- Toys: keyed by item ID -> GetItemInfo (10th return = texture)
        local itemId = numericId
        if def then
            itemId = def.itemId or def.item_id or def.itemID or numericId
        end
        itemId = tonumber(itemId) or itemId

        local icon = TryGetItemIcon(itemId)
        if icon then return icon end

        return "Interface\\Icons\\INV_Misc_Toy_10"
    elseif collType == "achievements" then
        -- Achievements: use GetAchievementInfo if available (WotLK 3.3.5+)
        if numericId and type(GetAchievementInfo) == "function" then
            local _, _, _, _, _, _, _, _, _, icon = GetAchievementInfo(numericId)
            if icon and icon ~= "" then
                return icon
            end
        end

        -- Fallback: default achievement icon
        return "Interface\\Icons\\Achievement_General"
    elseif collType == "titles" then
        -- Titles don't have icons in WoW, use a scroll icon
        return "Interface\\Icons\\INV_Scroll_11"
    elseif collType == "transmog" and def then
        local itemId = def.itemId or def.item_id or def.itemID or numericId
        if itemId then
            itemId = tonumber(itemId) or itemId
            -- In WotLK 3.3.5a, use GetItemInfo for texture
            if type(GetItemInfo) == "function" then
                local texture = select(10, GetItemInfo(itemId))
                if texture and texture ~= "" then
                    return texture
                end
            end
        end
    end

    return "Interface\\Icons\\INV_Misc_QuestionMark"
end

-- ============================================================================
-- CONSTANTS
-- ============================================================================

local FRAME_WIDTH = 1000 -- Increased width
local FRAME_HEIGHT = 650 -- Increased height
local TAB_HEIGHT = 28
-- Keep the header just tall enough for the three stacked stat lines; together
-- with the -16 top offset this pulls the tab row (and everything below it)
-- ~16px up, reclaiming the dead space under the title.
local HEADER_HEIGHT = 48
local FILTER_HEIGHT = 32
local FOOTER_HEIGHT = 40

-- Pagination settings - can be adjusted for "more items per page" effect
local GRID_ITEMS_PER_PAGE = 48  -- 8 columns x 6 rows (increased from 24)
local MOUNT_ITEMS_PER_PAGE = 20 -- Increased from 12

-- ============================================================================
-- EXPANSION FILTER (Mounts / Pets)
-- ============================================================================
-- Mirrors UI/Wardrobe/WardrobeCore.lua's EXPANSION_FILTERS so every collection
-- tab offers the same "stock 3.3.5a vs retail downport" split, plus a third
-- bucket, "Ascension": mounts and pets imported from the Ascension client.
--
-- Boundaries verified against the live world DB:
--   dc_mount_definitions.spell_id -- stock 458..75973, downports 300700..303077,
--                                    Ascension 350000..359999
--   dc_pet_definitions.pet_entry  -- stock 4401..56806, downports 300410..302741,
--                                    Ascension 350000..359999
-- Both tables carry an `expansion` column, but it is not populated reliably
-- (every mount row reports 2), so classification keys on the id ranges - the
-- same convention the Wardrobe and Beastmaster tabs already use.

-- Last stock 3.3.5a item entry. Companion pets are keyed by their teaching
-- item's entry, so this is the pet boundary too (same value the Wardrobe uses).
DC.WOTLK_MAX_ITEM_ID = 56806
-- Stock 3.3.5a Spell.dbc tops out well below this; DC custom mount spells start
-- at 300700. Used for mounts (keyed by spell id).
DC.WOTLK_MAX_SPELL_ID = 100000
-- Custom CreatureDisplayInfo floor (matches UI/BeastmasterFrame.lua). Only ever
-- used as a positive signal: downports may REUSE retail display ids below it.
DC.CUSTOM_DISPLAY_FLOOR = 100000
-- Mounts and pets imported from the Ascension client (retroport_tools/
-- dc_mount_ascension_pipeline.py, dc_pet_ascension_pipeline.py) own the id
-- band 350000-359999: mount spells and pet teaching items alike (mounts
-- 350000-350409, pets 351000-351155). Their definition rows carry expansion
-- 100. The CDBC has no expansion column, so the client classifies by the band.
DC.ASCENSION_ID_MIN = 350000
DC.ASCENSION_ID_MAX = 359999

DC.EXPANSION_FILTERS = {
    { id = "all",       text = "All Expansions" },
    { id = "classic",   text = "Classic - WotLK" },
    { id = "wotlkplus", text = "WotLK+ (Downports)" },
    { id = "ascension", text = "Ascension" },
}

local function InAscensionBand(id)
    id = ToPositiveNumber(id) or 0
    return id >= (DC.ASCENSION_ID_MIN or 350000) and id <= (DC.ASCENSION_ID_MAX or 359999)
end

-- True when a mount (keyed by spell id) was imported from the Ascension client.
function DC:IsMountAscension(spellId)
    return InAscensionBand(spellId)
end

-- True when a companion pet (keyed by its teaching item's entry) was imported
-- from the Ascension client.
function DC:IsPetAscension(petId)
    return InAscensionBand(petId)
end

-- True when a mount (keyed by spell id) is a downport / custom addition.
function DC:IsMountDownported(spellId, def)
    if (ToPositiveNumber(spellId) or 0) >= (self.WOTLK_MAX_SPELL_ID or 100000) then
        return true
    end
    local displayId = def and ToPositiveNumber(def.displayId or def.display_id) or 0
    return displayId >= (self.CUSTOM_DISPLAY_FLOOR or 100000)
end

-- True when a companion pet (keyed by its teaching item's entry) is a downport
-- / custom addition.
function DC:IsPetDownported(petId, def)
    if (ToPositiveNumber(petId) or 0) > (self.WOTLK_MAX_ITEM_ID or 56806) then
        return true
    end
    local spellId = def and ToPositiveNumber(def.spellId or def.spell_id) or 0
    if spellId >= (self.WOTLK_MAX_SPELL_ID or 100000) then
        return true
    end
    local displayId = def and ToPositiveNumber(def.displayId or def.display_id) or 0
    return displayId >= (self.CUSTOM_DISPLAY_FLOOR or 100000)
end

-- True when `id` passes the active expansion filter for `collType`
-- ("mounts"/"pets"). Every other collection type is unfiltered, and an
-- unresolvable id only passes "All Expansions".
function DC:EntryPassesExpansionFilter(collType, id, def)
    local mode = self.selectedExpansionFilter
    if not mode or mode == "all" then
        return true
    end
    if collType ~= "mounts" and collType ~= "pets" then
        return true
    end

    local numericId = ToPositiveNumber(id)
    if not numericId then
        return false
    end

    local isAscension
    if collType == "mounts" then
        isAscension = self:IsMountAscension(numericId)
    else
        isAscension = self:IsPetAscension(numericId)
    end
    if mode == "ascension" then
        return isAscension
    end

    local isDownport
    if collType == "mounts" then
        isDownport = self:IsMountDownported(numericId, def)
    else
        isDownport = self:IsPetDownported(numericId, def)
    end

    if mode == "wotlkplus" then
        -- retail downports only; Ascension imports have their own filter
        return isDownport and not isAscension
    end
    return not isDownport
end

-- ============================================================================
-- MAIN FRAME CREATION
-- ============================================================================

function DC:CreateMainFrame()
    if self.MainFrame then
        return self.MainFrame
    end
    
    -- Create main frame
    local frame = CreateFrame("Frame", "DCCollectionFrame", UIParent)
    frame:SetFrameStrata("HIGH")
    frame:SetSize(FRAME_WIDTH, FRAME_HEIGHT)
    frame:SetPoint("CENTER", UIParent, "CENTER", 0,
        DEFAULT_MAINFRAME_Y_OFFSET)
    frame:SetMovable(true)
    frame:SetClampedToScreen(true)
    frame:EnableMouse(true)
    frame:RegisterForDrag("LeftButton")
    frame:SetScript("OnDragStart", frame.StartMoving)
    frame:SetScript("OnDragStop", frame.StopMovingOrSizing)
    frame:Hide()

    -- Background (match DC-Leaderboards: full-frame texture + tint)
    frame.bg = frame:CreateTexture(nil, "BACKGROUND", nil, 0)
    frame.bg:SetAllPoints()
    frame.bg:SetTexture(BG_FELLEATHER)
    if frame.bg.SetHorizTile then frame.bg:SetHorizTile(false) end
    if frame.bg.SetVertTile then frame.bg:SetVertTile(false) end

    frame.bgTint = frame:CreateTexture(nil, "BACKGROUND", nil, 1)
    frame.bgTint:SetAllPoints()
    frame.bgTint:SetTexture(0, 0, 0, BG_TINT_ALPHA)

    -- Border (match DC-Leaderboards)
    frame.border = CreateFrame("Frame", nil, frame)
    frame.border:SetAllPoints()
    frame.border:SetBackdrop({
        edgeFile = "Interface\\DialogFrame\\UI-DialogBox-Border",
        edgeSize = 32,
        insets = { left = 11, right = 12, top = 12, bottom = 11 }
    })

    -- Portrait (crop tracking border to its ring area so icon fits correctly)
    local portraitFrame = frame:CreateTexture(nil, "OVERLAY")
    portraitFrame:SetSize(52, 52)
    portraitFrame:SetPoint("TOPLEFT", frame, "TOPLEFT", 10, -10)
    portraitFrame:SetTexture("Interface\\Minimap\\MiniMap-TrackingBorder")
    portraitFrame:SetTexCoord(0, 0.50, 0, 0.50)

    local portrait = frame:CreateTexture(nil, "ARTWORK")
    portrait:SetSize(34, 34)
    portrait:SetPoint("CENTER", portraitFrame, "CENTER", 0, -1)
    portrait:SetTexture(ICON_COLLECTION)
    portrait:SetTexCoord(0.08, 0.92, 0.08, 0.92)
    
    frame.portrait = portrait

    -- Event handling for item info
    frame:RegisterEvent("GET_ITEM_INFO_RECEIVED")
    frame:SetScript("OnEvent", function(self, event, ...)
        if event == "GET_ITEM_INFO_RECEIVED" then
            -- Fires once per resolved item; a burst of streaming item data
            -- must coalesce into one rebuild, not one rebuild per item.
            if DC.MainFrame and DC.MainFrame:IsShown() then
                DC:RequestRefreshCurrentTab(0.25)
            end
        end
    end)
    
    -- Title
    frame.title = frame:CreateFontString(nil, "OVERLAY", "GameFontHighlightLarge")
    frame.title:SetPoint("TOP", frame, "TOP", 0, -12)
    frame.title:SetText(L["ADDON_NAME"] or "DC Collection")

    -- Top-bar loading/progress bar (used by Wardrobe transmog paging)
    frame.topLoadBar = CreateFrame("StatusBar", nil, frame)
    frame.topLoadBar:SetHeight(10)
    frame.topLoadBar:SetPoint("TOPLEFT", frame, "TOPLEFT", 90, -32)  -- avoid portrait
    frame.topLoadBar:SetPoint("TOPRIGHT", frame, "TOPRIGHT", -35, -32) -- avoid close button
    frame.topLoadBar:SetStatusBarTexture("Interface\\TargetingFrame\\UI-StatusBar")
    frame.topLoadBar:SetMinMaxValues(0, 1)
    frame.topLoadBar:SetValue(0)
    frame.topLoadBar:Hide()

    frame.topLoadBar.bg = frame.topLoadBar:CreateTexture(nil, "BACKGROUND")
    frame.topLoadBar.bg:SetAllPoints(frame.topLoadBar)
    frame.topLoadBar.bg:SetTexture(0, 0, 0, 0.45)

    frame.topLoadText = frame.topLoadBar:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    frame.topLoadText:SetPoint("CENTER", frame.topLoadBar, "CENTER", 0, 0)
    frame.topLoadText:SetTextColor(1, 0.82, 0)
    frame.topLoadText:SetText("")
    
    -- Close button
    frame.Close = CreateFrame("Button", nil, frame, "UIPanelCloseButton")
    frame.Close:SetPoint("TOPRIGHT", -5, -5)
    frame.Close:SetScript("OnClick", function() DC:HideMainFrame() end)
    
    -- Create header section
    self:CreateHeader(frame)
    
    -- Create tab bar
    self:CreateTabBar(frame)
    
    -- Create filter bar
    self:CreateFilterBar(frame)
    
    -- Create content area
    self:CreateContentArea(frame)
    
    -- Create footer
    self:CreateFooter(frame)
    
    -- Store reference
    self.MainFrame = frame
    
    -- ESC to close
    tinsert(UISpecialFrames, frame:GetName())
    
    return frame
end

-- ============================================================================
-- HEADER
-- ============================================================================

function DC:CreateHeader(parent)
    local header = CreateFrame("Frame", nil, parent)
    header:SetPoint("TOPLEFT", parent, "TOPLEFT", 10, -16)
    header:SetPoint("TOPRIGHT", parent, "TOPRIGHT", -10, -16)
    header:SetHeight(HEADER_HEIGHT)
    
    -- Stats display
    header.statsText = header:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    header.statsText:SetPoint("TOPLEFT", header, "TOPLEFT", 64, -2)
    header.statsText:SetJustifyH("LEFT")

    header.totalStatsText = header:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    header.totalStatsText:SetPoint("TOPLEFT", header.statsText, "BOTTOMLEFT", 0, -2)
    header.totalStatsText:SetJustifyH("LEFT")

    header.transportText = header:CreateFontString(nil, "OVERLAY", "GameFontDisableSmall")
    header.transportText:SetPoint("TOPLEFT", header.totalStatsText, "BOTTOMLEFT", 0, -2)
    header.transportText:SetJustifyH("LEFT")
    
    -- Currency display
    header.emblemsText = header:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    header.emblemsText:SetPoint("TOPRIGHT", header, "TOPRIGHT", -10, -5)
    header.emblemsText:SetJustifyH("RIGHT")
    
    header.tokensText = header:CreateFontString(nil, "OVERLAY", "GameFontHighlightSmall")
    header.tokensText:SetPoint("TOPRIGHT", header.emblemsText, "TOPLEFT", -10, 0)
    header.tokensText:SetJustifyH("RIGHT")

    -- Mount speed bonus display
    header.speedBonus = header:CreateFontString(nil, "OVERLAY", "GameFontGreen")
    header.speedBonus:SetPoint("TOP", header, "TOP", 0, -5)
    
    parent.Header = header
end

-- ============================================================================
-- TAB BAR
-- ============================================================================

function DC:CreateTabBar(parent)
    local tabBar = CreateFrame("Frame", nil, parent)
    tabBar:SetPoint("TOPLEFT", parent.Header, "BOTTOMLEFT", 0, 0)
    tabBar:SetPoint("TOPRIGHT", parent.Header, "BOTTOMRIGHT", 0, 0)
    tabBar:SetHeight(TAB_HEIGHT)
    
    -- Tab background
    local tabBg = tabBar:CreateTexture(nil, "BACKGROUND")
    tabBg:SetAllPoints()
    tabBg:SetTexture(0, 0, 0, 0.3)
    
    -- Create tabs (ordered: My Collection, Wardrobe, Mounts, Pets, Toys, then rest)
    local tabs = {
        { key = "overview",     text = "My Collection",       icon = "Interface\\Icons\\INV_Misc_Book_09" },
        { key = "wardrobe",     text = "Wardrobe",            icon = "Interface\\Icons\\INV_Chest_Cloth_17" },
        { key = "mounts",       text = L["TAB_MOUNTS"] or "Mounts",       icon = "Interface\\Icons\\Ability_Mount_RidingHorse" },
        { key = "pets",         text = L["TAB_PETS"] or "Pets",   icon = "Interface\\Icons\\INV_Box_PetCarrier_01" },
        { key = "toys",         text = L["TAB_TOYS"] or "Toys",         icon = "Interface\\Icons\\INV_Misc_Toy_10" },
        { key = "heirlooms",    text = L["TAB_HEIRLOOMS"] or "Heirlooms",    icon = "Interface\\Icons\\INV_Sword_43" },
        { key = "titles",       text = L["TAB_TITLES"] or "Titles",       icon = "Interface\\Icons\\INV_Scroll_11" },
        { key = "achievements", text = L["TAB_ACHIEVEMENTS"] or "Achievements", icon = "Interface\\Icons\\Achievement_General" },
        { key = "shop",         text = L["TAB_SHOP"] or "Shop",         icon = "Interface\\Icons\\INV_Misc_Bag_10_Green" },
    }

    -- Forms tab only for classes that have customizable shapeshift forms.
    -- Place it next to Wardrobe (both are appearance customization) and keep
    -- Shop as the right-most tab.
    if DC.FormModule and type(DC.FormModule.PlayerHasForms) == "function"
        and DC.FormModule:PlayerHasForms() then
        local pos = #tabs + 1
        for i, t in ipairs(tabs) do
            if t.key == "wardrobe" then
                pos = i + 1
                break
            end
        end
        table.insert(tabs, pos, { key = "forms",
            text = L["TAB_FORMS"] or "Forms",
            icon = "Interface\\Icons\\Ability_Druid_CatForm" })
    end

    -- Beastmaster tab: hunter-only (combat pets). Place it right after Pets.
    if select(2, UnitClass("player")) == "HUNTER" then
        local pos = #tabs + 1
        for i, t in ipairs(tabs) do
            if t.key == "pets" then
                pos = i + 1
                break
            end
        end
        table.insert(tabs, pos, { key = "beast",
            text = L["TAB_BEASTMASTER"] or "Beastmaster",
            icon = "Interface\\Icons\\Ability_Hunter_BeastCall" })
    end

    tabBar.tabs = {}
    local tabWidth = (FRAME_WIDTH - 20) / #tabs
    
    for i, tabInfo in ipairs(tabs) do
        local tab = self:CreateTabButton(tabBar, tabInfo, tabWidth, i)
        tabBar.tabs[tabInfo.key] = tab
        
        if i == 1 then
            self.activeTab = tabInfo.key
            tab:SetChecked(true)
        end
    end
    
    parent.TabBar = tabBar
end

function DC:CreateTabButton(parent, tabInfo, width, index)
    local tab = CreateFrame("CheckButton", nil, parent)
    tab:SetSize(width - 2, TAB_HEIGHT - 4)
    tab:SetPoint("LEFT", parent, "LEFT", (index - 1) * width + 2, 0)
    tab.key = tabInfo.key
    
    -- Background
    tab.bg = tab:CreateTexture(nil, "BACKGROUND")
    tab.bg:SetAllPoints()
    tab.bg:SetTexture(0.08, 0.10, 0.13, 0.92)
    
    -- Highlight
    tab.highlight = tab:CreateTexture(nil, "HIGHLIGHT")
    tab.highlight:SetAllPoints()
    tab.highlight:SetTexture(0.16, 0.22, 0.30, 0.45)
    
    -- Checked texture
    tab.checked = tab:CreateTexture(nil, "BACKGROUND")
    tab.checked:SetAllPoints()
    tab.checked:SetTexture(0.20, 0.33, 0.48, 0.88)
    tab:SetCheckedTexture(tab.checked)
    
    -- Icon
    tab.icon = tab:CreateTexture(nil, "ARTWORK")
    tab.icon:SetSize(16, 16)
    tab.icon:SetPoint("LEFT", tab, "LEFT", 5, 0)
    tab.icon:SetTexture(tabInfo.icon)
    
    -- Text
    tab.text = tab:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    tab.text:SetPoint("LEFT", tab.icon, "RIGHT", 5, 0)
    tab.text:SetText(tabInfo.text)
    
    -- Click handler
    tab:SetScript("OnClick", function()
        DC:SelectTab(tabInfo.key)
    end)
    
    return tab
end

-- ============================================================================
-- FILTER BAR
-- ============================================================================

function DC:CreateFilterBar(parent)
    local filterBar = CreateFrame("Frame", nil, parent)
    filterBar:SetPoint("TOPLEFT", parent.TabBar, "BOTTOMLEFT", 0, 0)
    filterBar:SetPoint("TOPRIGHT", parent.TabBar, "BOTTOMRIGHT", 0, 0)
    filterBar:SetHeight(FILTER_HEIGHT)
    
    -- Background
    local filterBg = filterBar:CreateTexture(nil, "BACKGROUND")
    filterBg:SetAllPoints()
    filterBg:SetTexture(0.03, 0.04, 0.06, 0.45)
    
    -- Search box
    local searchBox = CreateFrame("EditBox", "DCCollectionSearchBox", filterBar, "InputBoxTemplate")
    searchBox:SetSize(150, 20)
    searchBox:SetPoint("LEFT", filterBar, "LEFT", 10, 0)
    searchBox:SetAutoFocus(false)
    searchBox:SetMaxLetters(50)
    
    local searchLabel = filterBar:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    searchLabel:SetPoint("RIGHT", searchBox, "LEFT", -5, 0)
    searchLabel:SetText(L["FILTER_SEARCH"])
    
    searchBox:SetScript("OnTextChanged", function(self)
        DC:OnSearchChanged(self:GetText())
    end)
    searchBox:SetScript("OnEnterPressed", function(self)
        self:ClearFocus()
    end)
    searchBox:SetScript("OnEscapePressed", function(self)
        self:SetText("")
        self:ClearFocus()
    end)
    
    filterBar.searchBox = searchBox
    
    -- Filter: Show collected
    local collectedCheck = CreateFrame("CheckButton", nil, filterBar, "UICheckButtonTemplate")
    collectedCheck:SetSize(24, 24)
    collectedCheck:SetPoint("LEFT", searchBox, "RIGHT", 20, 0)
    collectedCheck:SetChecked(true)
    collectedCheck:SetScript("OnClick", function(self)
        DC:OnFilterChanged()
    end)
    
    local collectedLabel = filterBar:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    collectedLabel:SetPoint("LEFT", collectedCheck, "RIGHT", 2, 0)
    collectedLabel:SetText(L["FILTER_COLLECTED"])
    
    filterBar.collectedCheck = collectedCheck
    
    -- Filter: Show not collected
    local notCollectedCheck = CreateFrame("CheckButton", nil, filterBar, "UICheckButtonTemplate")
    notCollectedCheck:SetSize(24, 24)
    notCollectedCheck:SetPoint("LEFT", collectedLabel, "RIGHT", 15, 0)
    notCollectedCheck:SetChecked(true)
    notCollectedCheck:SetScript("OnClick", function(self)
        DC:OnFilterChanged()
    end)
    
    local notCollectedLabel = filterBar:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    notCollectedLabel:SetPoint("LEFT", notCollectedCheck, "RIGHT", 2, 0)
    notCollectedLabel:SetText(L["FILTER_NOT_COLLECTED"])
    
    filterBar.notCollectedCheck = notCollectedCheck

    -- Transmog-specific controls (slot picker + quick actions)
    -- Shown only when the Transmog tab is active.
    local transmogSlotDropdown = CreateFrame("Frame", "DCCollectionTransmogSlotDropdown", filterBar, "UIDropDownMenuTemplate")
    transmogSlotDropdown:SetPoint("RIGHT", filterBar, "RIGHT", -120, 0)
    UIDropDownMenu_SetWidth(transmogSlotDropdown, 110)
    UIDropDownMenu_SetText(transmogSlotDropdown, "Slot: All")

    UIDropDownMenu_Initialize(transmogSlotDropdown, function(self, level)
        local info = UIDropDownMenu_CreateInfo()

        local options = {
            { text = "All", slotName = nil },
            { text = "Head", slotName = "HeadSlot" },
            { text = "Shoulder", slotName = "ShoulderSlot" },
            { text = "Back", slotName = "BackSlot" },
            { text = "Chest", slotName = "ChestSlot" },
            { text = "Wrist", slotName = "WristSlot" },
            { text = "Hands", slotName = "HandsSlot" },
            { text = "Waist", slotName = "WaistSlot" },
            { text = "Legs", slotName = "LegsSlot" },
            { text = "Feet", slotName = "FeetSlot" },
            { text = "Main Hand", slotName = "MainHandSlot" },
            { text = "Off Hand", slotName = "SecondaryHandSlot" },
            { text = "Ranged", slotName = "RangedSlot" },
        }

        for _, opt in ipairs(options) do
            info.text = opt.text
            info.notCheckable = true
            info.func = function()
                DC.transmogSelectedSlotName = opt.slotName
                DC.transmogSelectedInvSlotId = opt.slotName and GetInventorySlotInfo(opt.slotName) or nil
                UIDropDownMenu_SetText(transmogSlotDropdown, "Slot: " .. opt.text)
                DC:OnFilterChanged()
            end
            UIDropDownMenu_AddButton(info)
        end
    end)

    filterBar.transmogSlotDropdown = transmogSlotDropdown

    local transmogClearBtn = CreateFrame("Button", nil, filterBar, "UIPanelButtonTemplate")
    transmogClearBtn:SetSize(70, 20)
    transmogClearBtn:SetPoint("RIGHT", transmogSlotDropdown, "LEFT", -10, 0)
    transmogClearBtn:SetText("Clear")
    transmogClearBtn:SetScript("OnClick", function()
        local invSlotId = DC.transmogSelectedInvSlotId
        if not invSlotId then
            if DC.Print then DC:Print("Select a slot first.") end
            return
        end
        -- Texture fallback covers upgrade-clone items whose entry the client
        -- cannot resolve via GetInventoryItemID.
        if not GetInventoryItemID("player", invSlotId) and not GetInventoryItemTexture("player", invSlotId) then
            if DC.Print then DC:Print("No item equipped in that slot.") end
            return
        end
        DC:RequestClearTransmog(invSlotId)
    end)
    filterBar.transmogClearBtn = transmogClearBtn

    local transmogOutfitsBtn = CreateFrame("Button", nil, filterBar, "UIPanelButtonTemplate")
    transmogOutfitsBtn:SetSize(70, 20)
    transmogOutfitsBtn:SetPoint("RIGHT", transmogClearBtn, "LEFT", -8, 0)
    transmogOutfitsBtn:SetText("Outfits")
    transmogOutfitsBtn:SetScript("OnClick", function()
        if not DC.ShowOutfitMenu then
            return
        end
        local menu = {}
        DC:ShowOutfitMenu(menu)
        table.insert(menu, { text = L["CANCEL"] or "Cancel", notCheckable = true })
        local dropdown = DCCollectionOutfitsMenu or CreateFrame("Frame", "DCCollectionOutfitsMenu", UIParent, "UIDropDownMenuTemplate")
        EasyMenu(menu, dropdown, "cursor", 0, 0, "MENU")
    end)
    filterBar.transmogOutfitsBtn = transmogOutfitsBtn
    
    -- Sort dropdown
    local sortDropdown = CreateFrame("Frame", "DCCollectionSortDropdown", filterBar, "UIDropDownMenuTemplate")
    sortDropdown:SetPoint("RIGHT", filterBar, "RIGHT", 0, 0)
    UIDropDownMenu_SetWidth(sortDropdown, 100)
    UIDropDownMenu_SetText(sortDropdown, L["SORT_NAME"])
    
    UIDropDownMenu_Initialize(sortDropdown, function(self, level)
        local info = UIDropDownMenu_CreateInfo()
        
        local sortOptions = {
            { text = L["SORT_NAME"],   value = "name" },
            { text = L["SORT_RARITY"], value = "rarity" },
            { text = L["SORT_TYPE"],   value = "type" },
            { text = L["SORT_SOURCE"], value = "source" },
        }
        
        for _, option in ipairs(sortOptions) do
            info.text = option.text
            info.value = option.value
            info.func = function(self)
                UIDropDownMenu_SetText(sortDropdown, option.text)
                DC.currentSort = option.value
                DC:OnFilterChanged()
            end
            info.checked = (DC.currentSort == option.value)
            UIDropDownMenu_AddButton(info)
        end
    end)
    
    filterBar.sortDropdown = sortDropdown

    -- Expansion dropdown (stock WotLK entries vs retail downports).
    -- Shown only on the Mounts and Pets tabs; the Wardrobe and Beastmaster tabs
    -- carry their own copies of the same filter.
    local expansionDropdown = CreateFrame("Frame", "DCCollectionExpansionDropdown", filterBar, "UIDropDownMenuTemplate")
    expansionDropdown:SetPoint("RIGHT", sortDropdown, "LEFT", 0, 0)
    UIDropDownMenu_SetWidth(expansionDropdown, 130)
    UIDropDownMenu_SetText(expansionDropdown, DC.EXPANSION_FILTERS[1].text)

    local function AddExpansionOption(expInfo, level)
        local info = UIDropDownMenu_CreateInfo()
        info.text = expInfo.text
        info.value = expInfo.id
        info.func = function(btn)
            DC.selectedExpansionFilter = btn.value
            UIDropDownMenu_SetText(expansionDropdown, btn:GetText())
            CloseDropDownMenus()
            DC:OnFilterChanged()
        end
        info.checked = ((DC.selectedExpansionFilter or "all") == expInfo.id)
        UIDropDownMenu_AddButton(info, level)
    end

    UIDropDownMenu_Initialize(expansionDropdown, function(self, level)
        for _, expInfo in ipairs(DC.EXPANSION_FILTERS or {}) do
            AddExpansionOption(expInfo, level)
        end
    end)

    filterBar.expansionDropdown = expansionDropdown
    DC.selectedExpansionFilter = DC.selectedExpansionFilter or "all"

    -- Start hidden until Transmog tab is opened.
    transmogSlotDropdown:Hide()
    transmogClearBtn:Hide()
    transmogOutfitsBtn:Hide()
    expansionDropdown:Hide()
    
    parent.FilterBar = filterBar
end

function DC:UpdateFilterBarForTab(tabKey)
    if not self.MainFrame or not self.MainFrame.FilterBar then
        return
    end

    local fb = self.MainFrame.FilterBar
    local isTransmog = (tabKey == "transmog")
    local isOverview = (tabKey == "overview")
    local isAchievements = (tabKey == "achievements")
    local isWardrobe = (tabKey == "wardrobe")
    local isForms = (tabKey == "forms")

    -- Hide filter bar for overview/achievements/wardrobe/forms (these embed their own UI)
    if isOverview or isAchievements or isWardrobe or isForms then
        fb:Hide()
    else
        fb:Show()
    end

    if fb.transmogSlotDropdown then
        if isTransmog then fb.transmogSlotDropdown:Show() else fb.transmogSlotDropdown:Hide() end
    end
    if fb.transmogClearBtn then
        if isTransmog then fb.transmogClearBtn:Show() else fb.transmogClearBtn:Hide() end
    end
    if fb.transmogOutfitsBtn then
        if isTransmog then fb.transmogOutfitsBtn:Show() else fb.transmogOutfitsBtn:Hide() end
    end

    -- Expansion filter only applies to mounts and pets (see
    -- DC:EntryPassesExpansionFilter); other tabs have no stock/downport split.
    if fb.expansionDropdown then
        if tabKey == "mounts" or tabKey == "pets" then
            fb.expansionDropdown:Show()
        else
            fb.expansionDropdown:Hide()
        end
    end
end

-- ============================================================================
-- CONTENT AREA
-- ============================================================================

function DC:CreateContentArea(parent)
    local content = CreateFrame("Frame", nil, parent)
    content:SetPoint("TOPLEFT", parent.FilterBar, "BOTTOMLEFT", 0, -5)
    content:SetPoint("BOTTOMRIGHT", parent, "BOTTOMRIGHT", -10, FOOTER_HEIGHT + 5)
    
    -- Background
    local contentBg = content:CreateTexture(nil, "BACKGROUND")
    contentBg:SetAllPoints()
    contentBg:SetTexture(0, 0, 0, 0.3)

    -- Details bar: left info + right visuals (shared across tabs)
    local details = CreateFrame("Frame", nil, content)
    details:SetPoint("TOPLEFT", content, "TOPLEFT", 5, -5)
    details:SetPoint("TOPRIGHT", content, "TOPRIGHT", -5, -5)
    details:SetHeight(80)

    details.bg = details:CreateTexture(nil, "BACKGROUND")
    details.bg:SetAllPoints()
    details.bg:SetTexture(0, 0, 0, 0.25)

    details.iconBorder = details:CreateTexture(nil, "BORDER")
    details.iconBorder:SetSize(70, 70)
    details.iconBorder:SetPoint("RIGHT", details, "RIGHT", -8, 0)
    details.iconBorder:SetTexture(0.25, 0.25, 0.25, 0.8)

    details.icon = details:CreateTexture(nil, "ARTWORK")
    details.icon:SetSize(64, 64)
    details.icon:SetPoint("CENTER", details.iconBorder, "CENTER", 0, 0)
    details.icon:SetTexture("Interface\\Icons\\INV_Misc_QuestionMark")

    details.name = details:CreateFontString(nil, "OVERLAY", "GameFontHighlight")
    details.name:SetPoint("TOPLEFT", details, "TOPLEFT", 10, -10)
    details.name:SetPoint("TOPRIGHT", details.iconBorder, "TOPLEFT", -10, -10)
    details.name:SetJustifyH("LEFT")
    details.name:SetText(L["HOVER_FOR_DETAILS"] or "Hover an item to see details")

    details.line1 = details:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    details.line1:SetPoint("TOPLEFT", details.name, "BOTTOMLEFT", 0, -6)
    details.line1:SetPoint("TOPRIGHT", details.iconBorder, "TOPLEFT", -10, -6)
    details.line1:SetJustifyH("LEFT")

    details.line2 = details:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    details.line2:SetPoint("TOPLEFT", details.line1, "BOTTOMLEFT", 0, -4)
    details.line2:SetPoint("TOPRIGHT", details.iconBorder, "TOPLEFT", -10, -4)
    details.line2:SetJustifyH("LEFT")

    -- Use/Summon button for mounts/pets/titles
    details.useBtn = CreateFrame("Button", nil, details, "UIPanelButtonTemplate")
    details.useBtn:SetSize(80, 22)
    details.useBtn:SetPoint("BOTTOMLEFT", details, "BOTTOMLEFT", 10, 8)
    details.useBtn:SetText(L["SUMMON"] or "Summon")
    details.useBtn:SetScript("OnClick", function()
        local item = DC.selectedItem
        if not item then
            return
        end

        -- Heirlooms: the UX button says "Add to bags". Use the same request
        -- as the context-menu action (RequestSummonHeirloom).
        local collType = item.type
        if collType == "shop" then
            collType = item.collectionTypeName
        end

        if collType == "heirlooms" and item.collected then
            DC:RequestSummonHeirloom(item.id)
            return
        end

        if collType == "toys" and item.collected then
            DC:UseCollectionToy(item.id)
            return
        end

        DC:OnItemLeftClick(item)
    end)
    details.useBtn:Hide()

    content.details = details

    -- ========================================================================
    -- RETAIL STYLE MOUNT FRAMES
    -- ========================================================================
    
    -- Mount List (Left Side)
    local mountList = CreateFrame("ScrollFrame", "DCCollectionMountList", content, "UIPanelScrollFrameTemplate")
    mountList:SetPoint("TOPLEFT", content, "TOPLEFT", 5, -5)
    mountList:SetPoint("BOTTOMLEFT", content, "BOTTOMLEFT", 5, 5)
    mountList:SetWidth(260) -- Retail width
    mountList:Hide()
    
    -- List Background (Inset style)
    mountList.bg = mountList:CreateTexture(nil, "BACKGROUND")
    mountList.bg:SetAllPoints()
    mountList.bg:SetTexture(0, 0, 0, 0.4)
    
    local mountListChild = CreateFrame("Frame", nil, mountList)
    mountListChild:SetSize(mountList:GetWidth(), 1)
    mountList:SetScrollChild(mountListChild)
    
    content.mountList = mountList
    content.mountListChild = mountListChild
    
    -- Mount Model Preview (Right Side)
    local mountPreview = CreateFrame("Frame", nil, content)
    mountPreview:SetPoint("TOPLEFT", mountList, "TOPRIGHT", 5, 0)
    mountPreview:SetPoint("BOTTOMRIGHT", content, "BOTTOMRIGHT", -5, 5)
    mountPreview:Hide()
    
    mountPreview.bg = mountPreview:CreateTexture(nil, "BACKGROUND")
    mountPreview.bg:SetAllPoints()
    mountPreview.bg:SetTexture(0, 0, 0, 0.3)
    
    -- Model
    mountPreview.model = CreateFrame("DressUpModel", "DCCollectionMountModel", mountPreview)
    mountPreview.model:SetAllPoints() -- Fill the preview area
    mountPreview.model:EnableMouse(true)
    mountPreview.model:EnableMouseWheel(true)
    mountPreview.model.rotation = 0
    -- Camera controls: keep these in a range known to behave well on 3.3.5a DressUpModel.
    mountPreview.model.cameraDistance = 1.6
    -- Base camera distance multiplier; adjusted in UpdateMountPreview for mount vs player.
    mountPreview.model.baseCamDistanceScale = 2.5
    -- Camera id to use; player models often look better with camera 1 (avoids head close-up).
    mountPreview.model._dcCameraId = 0
    
    -- Info Overlay (Retail style: Icon, Name, Source inside the model frame)
    local infoFrame = CreateFrame("Frame", nil, mountPreview)
    infoFrame:SetPoint("TOPLEFT", mountPreview, "TOPLEFT", 10, -10)
    infoFrame:SetSize(300, 60)
    
    infoFrame.icon = infoFrame:CreateTexture(nil, "ARTWORK")
    infoFrame.icon:SetSize(46, 46)
    infoFrame.icon:SetPoint("LEFT", infoFrame, "LEFT", 0, 0)
    infoFrame.icon:SetTexture("Interface\\Icons\\INV_Misc_QuestionMark")

    infoFrame.iconDragBtn = CreateFrame("Button", nil, infoFrame)
    infoFrame.iconDragBtn:SetSize(46, 46)
    infoFrame.iconDragBtn:SetPoint("CENTER", infoFrame.icon, "CENTER", 0, 0)
    infoFrame.iconDragBtn:RegisterForDrag("LeftButton")
    infoFrame.iconDragBtn:SetScript("OnDragStart", function()
        PickupCollectionItemForActionBar(DC.selectedItem)
    end)
    
    infoFrame.name = infoFrame:CreateFontString(nil, "OVERLAY", "GameFontHighlightLarge")
    infoFrame.name:SetPoint("TOPLEFT", infoFrame.icon, "TOPRIGHT", 10, 0)
    infoFrame.name:SetJustifyH("LEFT")
    infoFrame.name:SetText("")
    
    infoFrame.source = infoFrame:CreateFontString(nil, "OVERLAY", "GameFontNormal")
    infoFrame.source:SetPoint("TOPLEFT", infoFrame.name, "BOTTOMLEFT", 0, -5)
    infoFrame.source:SetJustifyH("LEFT")
    infoFrame.source:SetText("")
    
    mountPreview.info = infoFrame
    -- Make sure overlay UI is above the model (the model is mouse-enabled and can eat clicks).
    infoFrame:SetFrameLevel((mountPreview.model:GetFrameLevel() or (mountPreview:GetFrameLevel() + 1)) + 5)

    -- Idle / Walk / Run / Fly / Swim / Jump / Special along the bottom of the preview.
    -- Stays nil on a WotLKExtensions DLL without the model animation natives.
    if type(DC.CreateModelAnimationBar) == "function" then
        mountPreview.animBar = DC:CreateModelAnimationBar(mountPreview, mountPreview.model, "mount")
    end

    mountPreview.model:SetScript("OnMouseDown", function(self, button)
        if button == "LeftButton" then
            self.rotating = true
            self.prevX = GetCursorPosition()
            self._dcPendingCameraApply = 0
        elseif button == "RightButton" then
            -- Manual recovery: reset camera/rotation if a model loads into a bad state.
            self.rotating = false
            self.rotation = 0
            self.cameraDistance = self._dcDefaultCamDist or
                self.cameraDistance or 1.6
            if self.SetPosition then
                self:SetPosition(0, 0, 0)
            end
            if self.SetFacing then
                self:SetFacing(0)
            end

            if self._dcUseSimpleCreatureZoom then
                self._dcModelScale = self._dcDefaultModelScale or 1.0
                if self.SetModelScale then
                    pcall(function()
                        self:SetModelScale(self._dcModelScale)
                    end)
                end
                self._dcPendingCameraApply = 0
            else
                ApplyStableModelCamera(self)
                self._dcPendingCameraApply = 1
            end
        end
    end)
    mountPreview.model:SetScript("OnMouseUp", function(self, button)
        if button == "LeftButton" then
            self.rotating = false
        end
    end)
    mountPreview.model:SetScript("OnUpdate", function(self)
        if not self._dcUseSimpleCreatureZoom and
            (self._dcPendingCameraApply or 0) > 0 then
            ApplyStableModelCamera(self)
            self._dcPendingCameraApply = (self._dcPendingCameraApply or 1) - 1
        end

        if self.rotating then
            local x = GetCursorPosition()
            local delta = (x - (self.prevX or x)) * 0.01
            self.rotation = (self.rotation or 0) + delta
            if self.SetFacing then
                self:SetFacing(self.rotation)
            elseif self.SetRotation then
                self:SetRotation(self.rotation)
            end
            self.prevX = x
        end
    end)
    mountPreview.model:SetScript("OnMouseWheel", function(self, delta)
        if self._dcUseSimpleCreatureZoom then
            local step = self._dcModelScaleStep or 0.08
            local minScale = self._dcMinModelScale or 0.55
            local maxScale = self._dcMaxModelScale or 1.85
            local scale = (self._dcModelScale or self._dcDefaultModelScale or 1.0) +
                delta * step

            if scale < minScale then
                scale = minScale
            elseif scale > maxScale then
                scale = maxScale
            end

            self._dcModelScale = scale
            if self.SetModelScale then
                pcall(function()
                    self:SetModelScale(scale)
                end)
            end
            return
        end

        -- Prefer camera distance scaling over moving the model around.
        -- Moving the model (SetPosition) often results in extreme head close-ups on player models.
        local minDist = self._dcMinCamDist or 0.8
        local maxDist = self._dcMaxCamDist or 4.0
        local step = self._dcCamStep or 0.15
        self.cameraDistance = (self.cameraDistance or 1.6) - delta * step
        if self.cameraDistance < minDist then
            self.cameraDistance = minDist
        elseif self.cameraDistance > maxDist then
            self.cameraDistance = maxDist
        end

        -- Do not reset camera ID on each wheel tick; that can force head close-ups.
        ApplyStableModelCamera(self, { refreshCamera = false })

        if not self.SetCamDistanceScale and self.SetPosition then
            -- Fallback: keep old behavior but bias toward Z to reduce "head zoom".
            local z = (self.cameraDistance or 1.0) -
                (self._dcDefaultCamDist or 1.0)
            self:SetPosition(0, 0, z)
        end
    end)
    
    -- Summon Button
    mountPreview.summonBtn = CreateFrame("Button", nil, mountPreview, "UIPanelButtonTemplate")
    mountPreview.summonBtn:SetSize(140, 22)
    mountPreview.summonBtn:SetText(L["SUMMON"] or "Summon")
    mountPreview.summonBtn:SetScript("OnClick", function()
        if DC.selectedItem then
            DC:OnItemLeftClick(DC.selectedItem)
        end
    end)

    -- Random Mount Button
    mountPreview.randomBtn = CreateFrame("Button", nil, mountPreview, "UIPanelButtonTemplate")
    mountPreview.randomBtn:SetSize(140, 22)
    mountPreview.randomBtn:SetText(L["RANDOM_MOUNT"] or "Random Mount")
    mountPreview.randomBtn:SetScript("OnClick", function()
        if DC and DC.MountModule and type(DC.MountModule.SummonRandomMount) == "function" then
            DC.MountModule:SummonRandomMount()
        end
    end)
    
    -- Favorite Button
    mountPreview.favBtn = CreateFrame("Button", nil, mountPreview)
    mountPreview.favBtn:SetSize(30, 30)
    mountPreview.favBtn:SetNormalTexture("Interface\\Icons\\Achievement_GuildPerk_HappyHour")
    mountPreview.favBtn:SetHighlightTexture("Interface\\Buttons\\ButtonHilight-Square", "ADD")
    mountPreview.favBtn:SetScript("OnClick", function()
        if DC.selectedItem then
            DC:OnItemRightClick(DC.selectedItem)
            -- Refresh UI
            DC:UpdateMountPreview(DC.selectedItem)
        end
    end)
    
    -- Mount action buttons are positioned in the footer (CreateFooter) so they align with Sync.
    -- Hide them here to avoid overlapping the model hit-rect before footer anchors them.
    mountPreview.favBtn:Hide()
    mountPreview.summonBtn:Hide()
    mountPreview.randomBtn:Hide()
    
    content.mountPreview = mountPreview

    -- 3D Model Preview Panel (for mounts/pets)
    local modelPanel = CreateFrame("Frame", nil, content)
    modelPanel:SetPoint("TOPRIGHT", content, "TOPRIGHT", -5, -90)
    modelPanel:SetSize(200, 200)
    modelPanel:Hide()

    modelPanel.bg = modelPanel:CreateTexture(nil, "BACKGROUND")
    modelPanel.bg:SetAllPoints()
    modelPanel.bg:SetTexture(0.05, 0.05, 0.1, 0.9)

    modelPanel.border = modelPanel:CreateTexture(nil, "BORDER")
    modelPanel.border:SetPoint("TOPLEFT", -2, 2)
    modelPanel.border:SetPoint("BOTTOMRIGHT", 2, -2)
    modelPanel.border:SetTexture(0.3, 0.3, 0.3, 1)

    -- 3D Model
    modelPanel.model = CreateFrame("DressUpModel", "DCCollectionModelPreview", modelPanel)
    modelPanel.model:SetPoint("TOPLEFT", 5, -5)
    modelPanel.model:SetPoint("BOTTOMRIGHT", -5, 5)
    modelPanel.model:EnableMouse(true)
    modelPanel.model:EnableMouseWheel(true)
    modelPanel.model.rotation = 0
    modelPanel.model.zoom = 0

    modelPanel.model:SetScript("OnMouseDown", function(self, button)
        if button == "LeftButton" then
            self.rotating = true
            self.prevX, self.prevY = GetCursorPosition()
        end
    end)

    modelPanel.model:SetScript("OnMouseUp", function(self, button)
        if button == "LeftButton" then
            self.rotating = false
        end
    end)

    modelPanel.model:SetScript("OnUpdate", function(self)
        if self.rotating then
            local x, y = GetCursorPosition()
            local delta = (x - (self.prevX or x)) * 0.01
            self.rotation = (self.rotation or 0) + delta
            -- No pitch API on 3.3.5 models; vertical drag pans view height.
            self.panZ = math.max(-1.5, math.min(1.5,
                (self.panZ or 0) + (y - (self.prevY or y)) * 0.004))
            -- Position first, facing LAST — position/camera calls can stomp
            -- the facing, which made rotation appear dead while panning.
            self:SetPosition(self.zoom or 0, 0, self.panZ)
            self:SetFacing(self.rotation)
            self.prevX, self.prevY = x, y
        end
    end)

    modelPanel.model:SetScript("OnMouseWheel", function(self, delta)
        local zoom = self.zoom or 0
        zoom = zoom + delta * 0.1
        zoom = math.max(-1, math.min(1, zoom))
        self.zoom = zoom
        self:SetCamera(0)
        self:SetPosition(zoom, 0, self.panZ or 0)
        self:SetFacing(self.rotation or 0)
    end)

    content.modelPanel = modelPanel

    -- Stats panel shown under the model preview (used by Heirlooms)
    local statsPanel = CreateFrame("Frame", nil, content)
    statsPanel:SetPoint("TOPLEFT", modelPanel, "BOTTOMLEFT", 0, -5)
    statsPanel:SetPoint("TOPRIGHT", modelPanel, "BOTTOMRIGHT", 0, -5)
    statsPanel:SetHeight(110)
    statsPanel:Hide()

    statsPanel.bg = statsPanel:CreateTexture(nil, "BACKGROUND")
    statsPanel.bg:SetAllPoints()
    statsPanel.bg:SetTexture(0, 0, 0, 0.25)

    statsPanel.text = statsPanel:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    statsPanel.text:SetPoint("TOPLEFT", statsPanel, "TOPLEFT", 6, -6)
    statsPanel.text:SetPoint("BOTTOMRIGHT", statsPanel, "BOTTOMRIGHT", -6, 6)
    statsPanel.text:SetJustifyH("LEFT")
    statsPanel.text:SetJustifyV("TOP")
    statsPanel.text:SetText("")

    content.modelStatsPanel = statsPanel
    
    -- Scroll frame (adjusted width when model panel is shown)
    local scrollFrame = CreateFrame("ScrollFrame", "DCCollectionScrollFrame", content, "UIPanelScrollFrameTemplate")
    scrollFrame:SetPoint("TOPLEFT", details, "BOTTOMLEFT", 0, -5)
    scrollFrame:SetPoint("BOTTOMRIGHT", content, "BOTTOMRIGHT", -25, 5)
    
    -- Scroll child (content container)
    local scrollChild = CreateFrame("Frame", nil, scrollFrame)
    scrollChild:SetSize(scrollFrame:GetWidth(), 1)  -- Height will be set dynamically
    scrollFrame:SetScrollChild(scrollChild)
    
    content.scrollFrame = scrollFrame
    content.scrollChild = scrollChild
    
    parent.Content = content
end

function DC:ClearDetailsPanel()
    if not self.MainFrame or not self.MainFrame.Content or not self.MainFrame.Content.details then
        return
    end

    local d = self.MainFrame.Content.details
    d.name:SetText(L["HOVER_FOR_DETAILS"] or "Hover an item to see details")
    d.name:SetTextColor(1, 1, 1)
    d.line1:SetText("")
    d.line2:SetText("")
    d.icon:SetTexture("Interface\\Icons\\INV_Misc_QuestionMark")
    d.icon:SetDesaturated(false)
    d.icon:SetAlpha(1)
    if d.useBtn then d.useBtn:Hide() end

    -- Hide model panel
    local modelPanel = self.MainFrame.Content.modelPanel
    if modelPanel then
        modelPanel:Hide()
        modelPanel.model:ClearModel()
    end

    local statsPanel = self.MainFrame.Content.modelStatsPanel
    if statsPanel then
        statsPanel:Hide()
        if statsPanel.text then
            statsPanel.text:SetText("")
        end
    end

    self.selectedItem = nil
end

function DC:UpdateMountPreview(item)
    if not self.MainFrame or not self.MainFrame.Content or
        not self.MainFrame.Content.mountPreview then
        return
    end

    local p = self.MainFrame.Content.mountPreview
    p._modelVerifyToken = (p._modelVerifyToken or 0) + 1

    if not item then
        p.info.name:SetText("Select a Mount")
        p.info.source:SetText("")
        p.info.icon:SetTexture("Interface\\Icons\\INV_Misc_QuestionMark")
        p.model:ClearModel()
        if p.animBar then
            p.animBar:ModelChanged(false)
        end
        p.summonBtn:Disable()
        p.favBtn:Hide()
        self:UpdateSuggestionStrip(p.info, p.info.source, nil)
        return
    end

    local r, g, b = GetRarityColor(self, item.rarity or 1)
    p.info.name:SetText(item.name or "Unknown")
    p.info.name:SetTextColor(r, g, b)

    local sourceText = item.sourceText or self:FormatSource(item.source)
    local previewDisplayId = ResolveMountPreviewDisplayId(item)
    local previewIdSuffix = previewDisplayId and
        string.format(" |cff808080[Display %d]|r", previewDisplayId) or ""
    p.info.source:SetText((sourceText or "") .. previewIdSuffix)

    p.info.icon:SetTexture(item.icon or "Interface\\Icons\\INV_Misc_QuestionMark")

    self:UpdateSuggestionStrip(p.info, p.info.source, item)

    p.model:ClearModel()
    p.model.zoom = 0
    p.model.rotation = 0
    p.model.cameraDistance = 1.6
    p.model._dcDefaultCamDist = 1.6
    p.model._dcPendingCameraApply = 0
    p.model._dcUseSimpleCreatureZoom = false
    p.model._dcDefaultModelScale = 1.0
    p.model._dcModelScale = 1.0
    p.model._dcMinModelScale = 0.55
    p.model._dcMaxModelScale = 1.85
    p.model._dcModelScaleStep = 0.08
    p.model._dcUseModelScaleZoom = false
    p.model._dcBaseDistanceForScale = 1.6

    if p.model.SetPosition then
        p.model:SetPosition(0, 0, 0)
    end
    if p.model.SetModelScale then
        pcall(function() p.model:SetModelScale(1.0) end)
    end

    local function ResetModelPose()
        p.model.zoom = 0
        p.model.rotation = 0
        if p.model.SetPosition then
            p.model:SetPosition(0, 0, 0)
        end
        if p.model.SetFacing then
            p.model:SetFacing(0)
        end
    end

    local function ConfigureCreatureZoom()
        p.model._dcUseSimpleCreatureZoom = true
        p.model._dcDefaultModelScale = 0.85
        p.model._dcModelScale = p.model._dcDefaultModelScale
        p.model._dcMinModelScale = 0.45
        p.model._dcMaxModelScale = 1.75
        p.model.baseCamDistanceScale = 1.0
        p.model._dcDefaultCamDist = 1.0
        p.model.cameraDistance = p.model._dcDefaultCamDist
        p.model._dcCameraId = 0
        p.model._dcMinCamDist = 0.8
        p.model._dcMaxCamDist = 4.8
        p.model._dcCamStep = 0.15
        p.model._dcUseModelScaleZoom = false
        p.model._dcBaseDistanceForScale = p.model._dcDefaultCamDist

        if p.model.SetModelScale then
            pcall(function()
                p.model:SetModelScale(p.model._dcModelScale or 1.0)
            end)
        end
        p.model._dcPendingCameraApply = 0
    end

    local function TrySetCreature(modelId)
        local resolvedId = ToPositiveNumber(modelId)
        if not resolvedId or type(p.model.SetCreature) ~= "function" then
            return false
        end

        local ok = pcall(p.model.SetCreature, p.model, resolvedId)
        if ok then
            ResetModelPose()
            return true
        end

        return false
    end

    local function TrySetDisplay(displayInfoId)
        local resolvedId = ToPositiveNumber(displayInfoId)
        if not resolvedId or type(p.model.SetDisplayInfo) ~= "function" then
            return false
        end

        local ok = pcall(p.model.SetDisplayInfo, p.model, resolvedId)
        if ok then
            ResetModelPose()
            return true
        end

        return false
    end

    local function ApplyMountModel(displayId, creatureId, modelPath)
        local modelShown = false
        local appliedVia = "none"

        -- modelPath is set only for CUSTOM mounts (DC.MountModelPaths). SetModel(<m2 path>)
        -- is the ONLY reliable renderer for them on this client: the preview DressUpModel
        -- has NO SetDisplayInfo, and custom creature entries (3461xxx) are not shipped to
        -- the client (SetCreature renders nothing). A raw SetModel'd M2 draws BLACK without
        -- a light, so SetLight afterwards (same values pets/housing use).
        if modelPath and modelPath ~= "" and type(p.model.SetModel) == "function" then
            -- Log BEFORE loading: SetModel on a malformed/unconverted .m2 hard-crashes the
            -- client (ERROR #132, not catchable). If the client dies right after this line,
            -- THIS path is the broken model that needs re-converting.
            if DC and type(DC.Debug) == "function" then
                DC:Debug("[MountPreview] SetModel -> " .. modelPath)
            end
            local ok = pcall(p.model.SetModel, p.model, modelPath)
            if ok then
                if type(p.model.SetLight) == "function" then
                    pcall(p.model.SetLight, p.model, 1, 0, 0, -0.707, -0.707,
                        0.7, 1.0, 1.0, 1.0, 0.8, 1.0, 1.0, 0.8)
                end
                if type(p.model.SetAlpha) == "function" then
                    pcall(p.model.SetAlpha, p.model, 1)
                end
                ResetModelPose()
                modelShown = true
                appliedVia = "SetModel(" .. modelPath .. ")"
            end
        end

        -- Whether "creatureId" is a client-renderable value depends on how it
        -- was resolved:
        --   * COLLECTED mounts: ResolveMountPreviewCreatureId returns the
        --     companion id from GetCompanionInfo, which IS a CreatureDisplayInfo
        --     id -> SetCreature renders it. This is the long-working path.
        --   * UNCOLLECTED mounts: it returns the server-sent creatureId, i.e.
        --     the mounted-aura MiscValue = a creature ENTRY. SetCreature(entry)
        --     renders nothing on this client, yet pcall still "succeeds", so
        --     trying it first silently blanked uncollected mounts.
        -- So only try creatureId FIRST for collected mounts; for uncollected,
        -- go straight to the authoritative displayId and only fall back to the
        -- raw creatureId as a last resort (covers rows where it happens to be a
        -- display id and displayId was missing).
        if not modelShown and item and item.collected and creatureId then
            modelShown = TrySetCreature(creatureId)
            if modelShown then appliedVia = "SetCreature(creatureId=" .. creatureId .. ")" end
        end

        if not modelShown and displayId then
            modelShown = TrySetDisplay(displayId)
            if modelShown then appliedVia = "SetDisplayInfo(displayId=" .. displayId .. ")" end
            if not modelShown then
                modelShown = TrySetCreature(displayId)
                if modelShown then appliedVia = "SetCreature(displayId=" .. displayId .. ")" end
            end
        end

        if not modelShown and creatureId then
            modelShown = TrySetCreature(creatureId)
            if modelShown then appliedVia = "SetCreature(creatureId=" .. creatureId .. ")" end
        end

        p._dcLastAppliedVia = appliedVia
        return modelShown
    end

    local displayId = ResolveMountPreviewDisplayId(item)
    local creatureId = ResolveMountPreviewCreatureId(item)
    local modelPath = (item.definition and (item.definition.modelPath or item.definition.model_path
        or item.definition.modelFile or item.definition.modelfile)) or nil
    -- Custom mounts: per-display .m2 path (SetModel renderer). GATED behind a setting,
    -- because SetModel HARD-CRASHES the client (ERROR #132, uncatchable by pcall) on a
    -- malformed/unconverted .m2. Enable with "/dcc mountmodels on" only after every custom
    -- mount model is converted + packed into the client. Default off keeps the client safe.
    if (not modelPath) and DCCollectionDB and DCCollectionDB.mountModelPreview == true then
        if DC.MountModelPaths and displayId then
            modelPath = DC.MountModelPaths[displayId]
        end
        -- STOCK (blizzlike) mounts: dc_mount_definitions.display_id holds a RETAIL-era
        -- CreatureDisplayInfo id for every one of them (Flying Broom = 56954, Brewfest Kodo =
        -- 29447), which is not a 3.3.5 display at all, and several mounts share one such id
        -- (all five horse bridles = 13108) -- so a display-keyed lookup can neither resolve nor
        -- tell the colours apart. Data/MountModelPathsStock.lua is keyed by the mount SPELL
        -- instead, which is unique per mount and is exactly what the server sends as item.id.
        if (not modelPath) and DC.MountModelPathsBySpell then
            local spellId = ToPositiveNumber(item.id) or ToPositiveNumber(item.spellId)
                or ToPositiveNumber(item.spell_id)
            if spellId then
                modelPath = DC.MountModelPathsBySpell[spellId]
            end
        end
    end

    local modelShown = ApplyMountModel(displayId, creatureId, modelPath)

    -- Diagnostic (debug channel): what resolved + which renderer applied.
    if DC and type(DC.Debug) == "function" then
        local gm = (type(p.model.GetModel) == "function") and p.model:GetModel() or nil
        DC:Debug(string.format(
            "[MountPreview] %s id=%s displayId=%s creatureId=%s path=%s collected=%s -> %s via %s | GetModel(now)=%s",
            tostring(item.name or "?"), tostring(item.id or "?"),
            tostring(displayId or "nil"), tostring(creatureId or "nil"), tostring(modelPath or "nil"),
            tostring(item.collected and "Y" or "N"),
            modelShown and "applied" or "BLANK", tostring(p._dcLastAppliedVia or "none"),
            (type(gm) == "string" and gm ~= "" and gm) or "<none/loading>"))
    end

    if modelShown then
        ConfigureCreatureZoom()
    else
        p.model:ClearModel()
        if displayId or creatureId then
            ReportMountPreviewIssue(item, "model_apply_failed")
        else
            ReportMountPreviewIssue(item, "missing_model_data")
        end
    end
    if p.animBar then
        p.animBar:ModelChanged(modelShown)
    end

    local verifyToken = p._modelVerifyToken
    local function VerifyModelLoaded()
        if p._modelVerifyToken ~= verifyToken then
            return
        end

        local selected = self.selectedItem
        if not selected or tostring(selected.id or "") ~= tostring(item.id or "") then
            return
        end

        -- Diagnostic (debug channel): the settled model path (what actually rendered).
        if DC and type(DC.Debug) == "function" then
            local gm = (type(p.model.GetModel) == "function") and p.model:GetModel() or nil
            DC:Debug(string.format("[MountPreview] %s settled: loaded=%s GetModel=%s",
                tostring(item.name or "?"), HasLoadedModel(p.model) and "YES" or "NO",
                (type(gm) == "string" and gm ~= "" and gm) or "<none>"))
        end

        if HasLoadedModel(p.model) then
            return
        end

        local recovered = ApplyMountModel(displayId, creatureId, modelPath)
        if recovered then
            ConfigureCreatureZoom()
            if p.animBar then
                p.animBar:ModelChanged(true)
            end
            return
        end

        p.model:ClearModel()
        if p.animBar then
            p.animBar:ModelChanged(false)
        end
        if displayId or creatureId then
            ReportMountPreviewIssue(item, "model_async_load_failed")
        else
            ReportMountPreviewIssue(item, "missing_model_data")
        end
    end

    if type(self.After) == "function" then
        self.After(0.12, VerifyModelLoaded)
    else
        VerifyModelLoaded()
    end

    if item.collected then
        p.summonBtn:Enable()
        p.summonBtn:SetText(L["SUMMON"] or "Summon")
    else
        p.summonBtn:Disable()
        p.summonBtn:SetText(L["NOT_COLLECTED"] or "Not Collected")
    end

    p.favBtn:Show()
    if item.is_favorite then
        p.favBtn:SetNormalTexture("Interface\\Icons\\Achievement_GuildPerk_HappyHour")
        if p.favBtn:GetNormalTexture() then
            p.favBtn:GetNormalTexture():SetDesaturated(false)
        end
    else
        p.favBtn:SetNormalTexture("Interface\\Icons\\Achievement_GuildPerk_HappyHour")
        if p.favBtn:GetNormalTexture() then
            p.favBtn:GetNormalTexture():SetDesaturated(true)
        end
    end
end

-- ============================================================
-- "Also collected" suggestion strip (Ascension-style co-pick data)
-- ============================================================
-- Renders a compact icon row of entries associated with the hovered/selected
-- one, from the offline-generated DC.SUGGESTION_DATA (Data\SuggestionData.lua,
-- tools/generate_dc_collection_suggestions.py). Icons resolve through the
-- existing definition cache; grey = not collected yet (a nudge to go get it).
function DC:UpdateSuggestionStrip(host, anchorTo, item)
    if not host then
        return
    end

    local strip = host.dcSuggestionStrip
    if not item then
        if strip then
            strip:Hide()
        end
        return
    end

    local typeName = item.type
    if typeName == "shop" then
        typeName = item.collectionTypeName
    end
    local typeId = (type(self.GetTypeIdFromName) == "function") and self:GetTypeIdFromName(typeName) or nil
    local entryId = tonumber(item.id)
    local rows = typeId and entryId
        and self.SUGGESTION_DATA and self.SUGGESTION_DATA[typeId]
        and self.SUGGESTION_DATA[typeId][entryId] or nil

    if not rows or #rows == 0 then
        if strip then
            strip:Hide()
        end
        return
    end

    if not strip then
        strip = CreateFrame("Frame", nil, host)
        strip:SetHeight(22)
        strip.label = strip:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
        strip.label:SetPoint("LEFT", strip, "LEFT", 0, 0)
        strip.label:SetText("Also collected:")
        strip.label:SetTextColor(0.75, 0.68, 0.5)
        strip.icons = {}
        host.dcSuggestionStrip = strip
    end

    strip:ClearAllPoints()
    if anchorTo then
        strip:SetPoint("TOPLEFT", anchorTo, "BOTTOMLEFT", 0, -3)
    else
        strip:SetPoint("BOTTOMLEFT", host, "BOTTOMLEFT", 8, 4)
    end
    strip:SetWidth(90 + #rows * 22)

    local labelWidth = (strip.label.GetStringWidth and strip.label:GetStringWidth()) or 80
    for i = 1, 6 do
        local btn = strip.icons[i]
        local row = rows[i]
        if row then
            if not btn then
                btn = CreateFrame("Button", nil, strip)
                btn:SetSize(18, 18)
                btn.icon = btn:CreateTexture(nil, "ARTWORK")
                btn.icon:SetAllPoints(btn)
                btn.icon:SetTexCoord(0.07, 0.93, 0.07, 0.93)
                btn:SetScript("OnEnter", function(selfBtn)
                    if not GameTooltip then
                        return
                    end
                    GameTooltip:SetOwner(selfBtn, "ANCHOR_RIGHT")
                    GameTooltip:ClearLines()
                    GameTooltip:AddLine(selfBtn.dcName or "Unknown", 1, 0.82, 0.2)
                    if selfBtn.dcCollected then
                        GameTooltip:AddLine("Collected", 0.4, 0.9, 0.4)
                    else
                        GameTooltip:AddLine("Not collected yet", 0.9, 0.4, 0.4)
                    end
                    GameTooltip:Show()
                end)
                btn:SetScript("OnLeave", function()
                    if GameTooltip then
                        GameTooltip:Hide()
                    end
                end)
                strip.icons[i] = btn
            end

            local def = (type(self.GetDefinition) == "function") and self:GetDefinition(typeName, row.e) or nil
            local icon = (type(self.ResolveDefinitionIcon) == "function")
                and self:ResolveDefinitionIcon(typeName, row.e, def)
                or (def and def.icon)
                or "Interface\\Icons\\INV_Misc_QuestionMark"
            local collected = (type(self.GetCollectionItem) == "function")
                and (self:GetCollectionItem(typeName, row.e) ~= nil) or false

            btn.dcName = (def and def.name) or ("Entry " .. tostring(row.e))
            btn.dcCollected = collected
            btn.icon:SetTexture(icon)
            btn.icon:SetDesaturated(not collected)
            btn.icon:SetAlpha(collected and 1 or 0.55)
            btn:ClearAllPoints()
            btn:SetPoint("LEFT", strip, "LEFT", labelWidth + 6 + (i - 1) * 22, 0)
            btn:Show()
        elseif btn then
            btn:Hide()
        end
    end

    strip:Show()
end

-- One retry chain per selected item while its data is missing. It ends after 10 tries, with another selection, or
-- when the window closes.
local function RetryDetailsPanel(self, item)
    local retry = self._detailsRetry
    if not retry or retry.id ~= item.id then
        retry = { id = item.id, tries = 0 }
        self._detailsRetry = retry
    end
    if retry.waiting or retry.tries >= 10 or type(DC.After) ~= "function" then
        return
    end

    retry.waiting = true
    retry.tries = retry.tries + 1
    DC.After(0.3, function()
        retry.waiting = nil
        if self._detailsRetry == retry and self.selectedItem and self.selectedItem.id == item.id and
            self.MainFrame and self.MainFrame:IsShown() then
            self:UpdateDetailsPanel(item)
        end
    end)
end

function DC:UpdateDetailsPanel(item)
    -- If we are in mount mode, update the mount preview instead
    if self.activeTab == "mounts" then
        self:UpdateMountPreview(item)
        return
    end

    if not item or not self.MainFrame or not self.MainFrame.Content or not self.MainFrame.Content.details then
        return
    end

    local d = self.MainFrame.Content.details
    local r, g, b = GetRarityColor(self, item.rarity or 1)

    d.name:SetText(item.name or "Unknown")
    d.name:SetTextColor(r, g, b)

    local sourceText = item.sourceText
    if not sourceText then
        sourceText = self:FormatSource(item.source)
    end

    if sourceText and sourceText ~= "" then
        d.line1:SetText((L["SOURCE"] or "Source") .. ": " .. tostring(sourceText))
    else
        d.line1:SetText("")
    end

    if item.type == "shop" then
        local priceTokens = item.priceTokens or 0
        local priceEmblems = item.priceEmblems or 0
        local tokensName = (L and L.CURRENCY_TOKENS) or "tokens"
        local essenceName = (L and L.CURRENCY_EMBLEMS) or "essence"
        d.line2:SetText(string.format("Price: %d %s, %d %s", priceTokens, tokensName, priceEmblems, essenceName))
    else
        d.line2:SetText(item.collected and (L["COLLECTED"] or "Collected") or (L["NOT_COLLECTED"] or "Not collected"))
    end

    d.icon:SetTexture(item.icon or "Interface\\Icons\\INV_Misc_QuestionMark")
    if item.collected == false then
        d.icon:SetDesaturated(true)
        d.icon:SetAlpha(0.5)
    else
        d.icon:SetDesaturated(false)
        d.icon:SetAlpha(1)
    end

    -- Store selected item for use button
    self.selectedItem = item

    -- Show use button for collected mounts/pets/titles
    local collType = item.type
    if collType == "shop" then
        collType = item.collectionTypeName
    end

    if (collType == "mounts" or collType == "pets" or collType == "titles" or collType == "heirlooms" or
        collType == "toys") and item.collected then
        if collType == "mounts" then
            d.useBtn:SetText(L["SUMMON"] or "Summon")
        elseif collType == "pets" then
            d.useBtn:SetText(L["SUMMON"] or "Summon")
        elseif collType == "heirlooms" then
            d.useBtn:SetText("Add to bags")
        elseif collType == "toys" then
            d.useBtn:SetText(L["ACTION_USE_TOY"] or "Use")
        elseif collType == "titles" then
            d.useBtn:SetText(L["SET_TITLE"] or "Set Title")
        end
        d.useBtn:Show()
    else
        d.useBtn:Hide()
    end

    self:UpdateSuggestionStrip(d, d.line2, item)

    -- Heirlooms: show tooltip summary in line2.
    if collType == "heirlooms" then
        local itemId = (item.definition and (item.definition.itemId or item.definition.item_id or item.definition.itemID)) or item.id
        itemId = tonumber(itemId) or itemId
        local link = (type(itemId) == "number" and itemId > 0) and ("item:" .. itemId) or nil
        if link then
            self._scanTooltip = self._scanTooltip or CreateFrame("GameTooltip", "DCCollectionScanTooltip", UIParent, "GameTooltipTemplate")
            local tip = self._scanTooltip
            tip:SetOwner(UIParent, "ANCHOR_NONE")
            tip:ClearLines()
            pcall(function() tip:SetHyperlink(link) end)

            local picked, firstLines = {}, {}
            for i = 2, 10 do
                local fs = _G["DCCollectionScanTooltipTextLeft" .. i]
                local txt = fs and fs.GetText and fs:GetText() or nil
                if txt and txt ~= "" then
                    if #firstLines < 2 then
                        firstLines[#firstLines + 1] = txt
                    end
                    if string.find(txt, "Item Level", 1, true)
                        or string.find(txt, "Requires Level", 1, true)
                        or string.find(txt, "Level", 1, true)
                        or string.find(txt, "Armor", 1, true)
                        or string.find(txt, "Damage", 1, true)
                        or string.find(txt, "+", 1, true) then
                        picked[#picked + 1] = txt
                    end
                end
                if #picked >= 2 then
                    break
                end
            end

            -- The data is there but holds none of the words above (a trinket with only "Equip:" lines).
            if #picked == 0 then
                picked = firstLines
            end

            if #picked > 0 then
                d.line2:SetText(table.concat(picked, "  "))
            else
                d.line2:SetText("Loading item data...")
                RetryDetailsPanel(self, item)
            end
        else
            d.line2:SetText("Loading item data...")
        end
    end

    -- Show 3D model for mounts/pets/transmog/heirlooms
    local modelPanel = self.MainFrame.Content.modelPanel
    local statsPanel = self.MainFrame.Content.modelStatsPanel
    if modelPanel and (collType == "mounts" or collType == "pets" or collType == "transmog" or collType == "heirlooms") then
        local displayId = item.definition and (item.definition.displayId or item.definition.display_id or item.definition.creatureId)

        -- Heirlooms: use the framed Wardrobe-style preview panel and hide the standard modelPanel.
        if collType == "heirlooms" then
            modelPanel:Hide()
            if modelPanel.model then
                modelPanel.model:ClearModel()
            end

            local itemId = item.definition and (item.definition.itemId or item.definition.item_id or item.definition.itemID) or item.id
            itemId = tonumber(itemId) or itemId

            -- Avoid spamming "cannot be equipped" for non-equippable heirloom tokens.
            local canTryOn = true
            if type(GetItemInfo) == "function" and type(itemId) == "number" then
                local equipLoc = select(9, GetItemInfo(itemId))
                if equipLoc == nil or equipLoc == "" or equipLoc == "INVTYPE_NON_EQUIP" then
                    canTryOn = false
                end
            end

            self:ShowHeirloomPreview(itemId, { canTryOn = canTryOn, undress = canTryOn })
        else
            -- Any non-heirloom type: ensure heirloom preview is hidden.
            self:HideHeirloomPreview()

            modelPanel:Show()
            local model = modelPanel.model
            model:ClearModel()
            model.rotation = 0
            model.zoom = 0
            model.panZ = 0

            if collType == "transmog" then
                -- Transmog: Show player and try on item.
                -- Do NOT re-bind the drag/zoom scripts here: the creation-time
                -- handlers (SetFacing/SetPosition-based) already provide rotate,
                -- vertical pan and wheel zoom. The old re-bind replaced them
                -- with SetRotation/SetCamDistanceScale versions — both retail
                -- APIs that don't exist on 3.3.5 — silently killing rotation
                -- and zoom on this panel after the first transmog selection.
                model:SetUnit("player")
                if model.Undress then
                    model:Undress()
                end

                local itemId = item.definition and (item.definition.itemId or item.definition.item_id or item.definition.itemID) or item.id
                itemId = tonumber(itemId) or itemId
                if itemId and model.TryOn then
                    model:TryOn(itemId)
                end
                model:SetCamera(0)
            elseif (collType == "mounts" or collType == "pets") and displayId and displayId > 0 then
                local appliedModel = TrySetModelById(model, displayId)
                if appliedModel then
                    model:SetCamera(0)
                else
                    modelPanel:Hide()
                    return
                end
            elseif displayId and displayId > 0 then
                local appliedModel = TrySetModelById(model, displayId)
                if appliedModel then
                    model:SetCamera(0)
                else
                    modelPanel:Hide()
                    return
                end
            elseif collType == "mounts" then
                -- If we don't have a display ID, we can't show the mount.
                modelPanel:Hide()
                return
            elseif collType == "pets" then
                -- For pets, if displayId missing, hide model
                modelPanel:Hide()
                return
            end

            model:SetFacing(0)
            model:SetPosition(0, 0, 0)
        end

        -- Heirlooms: show tooltip stats under the preview panel
        if statsPanel then
            if collType == "heirlooms" then
                local itemId = (item.definition and (item.definition.itemId or item.definition.item_id or item.definition.itemID)) or item.id
            itemId = tonumber(itemId) or itemId
            local link = (type(itemId) == "number" and itemId > 0) and ("item:" .. itemId) or nil

                statsPanel:Show()
                if link then
                    self._scanTooltip = self._scanTooltip or CreateFrame("GameTooltip", "DCCollectionScanTooltip", UIParent, "GameTooltipTemplate")
                    local tip = self._scanTooltip
                    tip:SetOwner(UIParent, "ANCHOR_NONE")
                    tip:ClearLines()
                    pcall(function() tip:SetHyperlink(link) end)

                    local lines = {}
                    for i = 2, 20 do
                        local fs = _G["DCCollectionScanTooltipTextLeft" .. i]
                        local txt = fs and fs.GetText and fs:GetText() or nil
                        if txt and txt ~= "" then
                            -- Skip common noise lines.
                            if not string.find(txt, "Binds", 1, true)
                                and not string.find(txt, "Unique", 1, true)
                                and not string.find(txt, "Sell Price", 1, true) then
                                lines[#lines + 1] = txt
                            end
                        end
                        if #lines >= 10 then
                            break
                        end
                    end

                    if #lines > 0 then
                        statsPanel.text:SetText(table.concat(lines, "\n"))
                    else
                        statsPanel.text:SetText("Loading item data...")
                        RetryDetailsPanel(self, item)
                    end
                else
                    statsPanel.text:SetText("Loading item data...")
                end
            else
                statsPanel:Hide()
                if statsPanel.text then
                    statsPanel.text:SetText("")
                end
            end
        end
    elseif modelPanel then
        modelPanel:Hide()
        self:HideHeirloomPreview()
        if statsPanel then
            statsPanel:Hide()
            if statsPanel.text then
                statsPanel.text:SetText("")
            end
        end
    end
end

-- ============================================================================
-- FOOTER
-- ============================================================================

function DC:CreateFooter(parent)
    local footer = self:CreateCenteredPagerFrame(parent, {
        leftInset = 10,
        rightInset = 10,
        bottomInset = 5,
        height = FOOTER_HEIGHT,
        leftGroupWidth = 170,
        rightGroupWidth = 290,
        pagerWidth = 220,
        pagerHeight = 22,
        buttonTemplate = "UIPanelButtonTemplate",
        buttonWidth = 60,
        buttonHeight = 22,
        buttonLayout = "adjacent",
        buttonGap = 10,
        pageText = "Page 1 of 1",
        onPrev = function()
            DC:PrevPage()
        end,
        onNext = function()
            DC:NextPage()
        end,
    })
    footer.pageInfo = footer.pageText
    
    -- Sync button
    local syncBtn = CreateFrame("Button", nil, footer, "UIPanelButtonTemplate")
    syncBtn:SetSize(80, 22)
    syncBtn:SetPoint("LEFT", footer.leftGroup, "LEFT", 0, 0)
    syncBtn:SetText(L["SYNC"] or "Sync")
    syncBtn:SetScript("OnClick", function()
        DC:DeltaSync()
    end)
    
    -- Wishlist button
    local wishlistBtn = CreateFrame("Button", nil, footer, "UIPanelButtonTemplate")
    wishlistBtn:SetSize(80, 22)
    wishlistBtn:SetPoint("LEFT", syncBtn, "RIGHT", 5, 0)
    wishlistBtn:SetText(L["WISHLIST"] or "Wishlist")
    wishlistBtn:SetScript("OnClick", function()
        DC:ShowWishlist()
    end)
    
    -- Mounts: action buttons live in the footer row (aligned with Sync).
    local mp = parent.Content and parent.Content.mountPreview
    if mp and mp.summonBtn and mp.randomBtn and mp.favBtn then
        mp.summonBtn:SetParent(footer)
        mp.randomBtn:SetParent(footer)
        mp.favBtn:SetParent(footer)

        -- Match footer row height.
        mp.summonBtn:SetSize(120, 22)
        mp.randomBtn:SetSize(120, 22)
        mp.favBtn:SetSize(22, 22)

        mp.favBtn:ClearAllPoints()
        mp.summonBtn:ClearAllPoints()
        mp.randomBtn:ClearAllPoints()

        mp.favBtn:SetPoint("RIGHT", footer.rightGroup, "RIGHT", 0, 0)
        mp.summonBtn:SetPoint("RIGHT", mp.favBtn, "LEFT", -8, 0)
        mp.randomBtn:SetPoint("RIGHT", mp.summonBtn, "LEFT", -8, 0)

        local level = (footer:GetFrameLevel() or 1) + 10
        mp.favBtn:SetFrameLevel(level)
        mp.summonBtn:SetFrameLevel(level)
        mp.randomBtn:SetFrameLevel(level)

        footer.mountFavBtn = mp.favBtn
        footer.mountSummonBtn = mp.summonBtn
        footer.mountRandomBtn = mp.randomBtn
    end
    
    parent.Footer = footer
end

-- ============================================================================
-- FRAME MANAGEMENT
-- ============================================================================

function DC:ShowMainFrame()
    if not self.MainFrame then
        self:CreateMainFrame()
    end
    
    -- Sync position with Wardrobe if it's open
    if DC.Wardrobe and DC.Wardrobe.frame and DC.Wardrobe.frame:IsShown() then
        -- Avoid anchoring MainFrame relative to Wardrobe directly.
        -- Wardrobe can be embedded/parented to MainFrame, which would make Wardrobe
        -- "dependent" on MainFrame and cause SetPoint() to error.
        local cx, cy = DC.Wardrobe.frame:GetCenter()
        if cx and cy then
            self.MainFrame:ClearAllPoints()
            self.MainFrame:SetPoint("CENTER", UIParent, "BOTTOMLEFT", cx, cy)
        else
            local point, relativeTo, relativePoint, xOfs, yOfs = DC.Wardrobe.frame:GetPoint()
            if point and (relativeTo ~= self.MainFrame) then
                self.MainFrame:ClearAllPoints()
                self.MainFrame:SetPoint(point, relativeTo, relativePoint, xOfs, yOfs)
            end
        end
        DC.Wardrobe:Hide()
    end
    
    self.MainFrame:Show()

    if type(self.RefreshSyncProgressUI) == "function" then
        self:RefreshSyncProgressUI(false)
    end

    -- If we open very early on login, the protocol may not be ready yet.
    -- Kick a short retry loop so data appears without requiring re-open.
    local requestedInitialLoad = false
    local shouldRequestInitialLoad =
        not self.isDataReady and
        not self._initialDataRetryInProgress and
        not self._initialDataLastRequestAt

    if shouldRequestInitialLoad then
        if type(self.RequestInitialDataWithRetry) == "function" then
            self:RequestInitialDataWithRetry(8, 1)
            requestedInitialLoad = true
        elseif type(self.RequestInitialData) == "function" then
            self:RequestInitialData(false)
            requestedInitialLoad = true
        end
    end

    if not requestedInitialLoad then
        -- Fallback for stripped-down protocol states where the unified
        -- initial-data entrypoint is unavailable.
        self:RequestStats()
        self:RequestCurrencies()

        local collTypes = {"mounts", "pets", "toys", "heirlooms", "transmog", "titles"}
        for _, collType in ipairs(collTypes) do
            if not self.definitions[collType] or not next(self.definitions[collType]) then
                self:RequestDefinitions(collType)
            end
            if not self.collections[collType] or not next(self.collections[collType]) then
                self:RequestCollection(collType)
            end
        end

        if not self.shopItems or #self.shopItems == 0 then
            self:RequestShopItems()
        end
    end
    
    -- Select the active tab to ensure correct layout (List vs Grid)
    -- First open should default to the Overview (My Collection) tab.
    self:SelectTab(self.activeTab or "overview")
    self:UpdateHeader()
end

function DC:HideMainFrame()
    if self.MainFrame then
        self.MainFrame:Hide()
    end
end

function DC:ToggleMainFrame()
    if self.MainFrame and self.MainFrame:IsShown() then
        self:HideMainFrame()
    else
        self:ShowMainFrame()
    end
end

-- Compatibility aliases (some UI entry points call these names)
DC.ShowMainUI = DC.ShowMainUI or DC.ShowMainFrame
DC.ToggleMainUI = DC.ToggleMainUI or DC.ToggleMainFrame

-- ============================================================================
-- TAB SELECTION
-- ============================================================================

function DC:SelectTab(tabKey)
    self.activeTab = tabKey

    self:UpdateFilterBarForTab(tabKey)
    
    -- Update tab visuals
    for key, tab in pairs(self.MainFrame.TabBar.tabs) do
        tab:SetChecked(key == tabKey)
    end
    
    -- Toggle Frames based on tab
    local content = self.MainFrame.Content

    -- Adjust content height when the footer is hidden.
    -- Wardrobe embeds and uses the extra space; shop and pets have their own bottom controls.
    local footer = self.MainFrame.Footer
    if tabKey == "wardrobe" or tabKey == "forms" then
        if footer then footer:Hide() end
        content:ClearAllPoints()
        content:SetPoint("TOPLEFT", self.MainFrame.TabBar, "BOTTOMLEFT", 0, -2)
        content:SetPoint("BOTTOMRIGHT", self.MainFrame, "BOTTOMRIGHT", -10,
            WARDROBE_CONTENT_BOTTOM_INSET)
    elseif tabKey == "shop" or tabKey == "pets" or tabKey == "beast" then
        if footer then footer:Hide() end
        content:ClearAllPoints()
        content:SetPoint("TOPLEFT", self.MainFrame.FilterBar, "BOTTOMLEFT", 0, 0)
        content:SetPoint("BOTTOMRIGHT", self.MainFrame, "BOTTOMRIGHT", -10, 10)
    else
        if footer then footer:Show() end
        content:ClearAllPoints()
        content:SetPoint("TOPLEFT", self.MainFrame.FilterBar, "BOTTOMLEFT", 0, -5)
        content:SetPoint("BOTTOMRIGHT", self.MainFrame, "BOTTOMRIGHT", -10, FOOTER_HEIGHT + 5)
    end
    
    -- Hide everything first
    content.details:Hide()
    content.scrollFrame:Hide()
    if content.modelPanel then content.modelPanel:Hide() end
    content.mountList:Hide()
    content.mountPreview:Hide()
    if content.wardrobeHost then content.wardrobeHost:Hide() end
    if content.formsHost then content.formsHost:Hide() end
    self:HideHeirloomPreview()
    
    if DC.AchievementsUI then DC.AchievementsUI:Hide() end
    if DC.MyCollection then DC.MyCollection:Hide() end
    if DC.PetJournal and DC.PetJournal.frame then DC.PetJournal.frame:Hide() end
    if DC.Beastmaster and DC.Beastmaster.frame then DC.Beastmaster.frame:Hide() end
    if self.ShopUI then self.ShopUI:Hide() end

    if tabKey == "overview" then
        -- Show My Collection overview
        if DC.MyCollection then
            if not DC.MyCollection.frame then
                DC.MyCollection:Create(content)
            end
            DC.MyCollection:Show()
        end
    elseif tabKey == "mounts" then
        content.mountList:Show()
        content.mountPreview:Show()

        -- Cached sessions can skip heavy initial sync, which may leave stale mount
        -- definitions after server-side fixes. Refresh mounts periodically on tab open.
        do
            local now = (type(GetTime) == "function" and GetTime()) or (type(time) == "function" and time()) or 0
            local last = tonumber(self._lastMountDefsRefreshAt or 0) or 0
            if now <= 0 or (now - last) >= 20 then
                self._lastMountDefsRefreshAt = now
                if type(self.RequestDefinitions) == "function" then
                    self:RequestDefinitions("mounts", 0)
                end
                if type(self.RequestCollection) == "function" then
                    self:RequestCollection("mounts")
                end
            end
        end

        if footer then
            if footer.mountFavBtn then footer.mountFavBtn:Show() end
            if footer.mountSummonBtn then footer.mountSummonBtn:Show() end
            if footer.mountRandomBtn then footer.mountRandomBtn:Show() end
        end
    elseif tabKey == "shop" then
        -- Shop uses its own UI; avoid stacking with the generic details + scroll grid.
        content.details:Hide()
        content.scrollFrame:Hide()
        if content.modelPanel then content.modelPanel:Hide() end
        if content.modelStatsPanel then content.modelStatsPanel:Hide() end

        self:ShowShopContent()
    elseif tabKey == "pets" then
        -- Show Pet Journal
        if DC.PetJournal then
            if not DC.PetJournal.frame then
                DC.PetJournal:Create(content)
            end
            -- Use the PetJournal's Show() so it can request data, seed fallbacks,
            -- and auto-select the first pet for preview.
            DC.PetJournal:Show()
        end
    elseif tabKey == "beast" then
        -- Show Beastmaster hunter-pet catalog
        if DC.Beastmaster then
            if not DC.Beastmaster.frame then
                DC.Beastmaster:Create(content)
            end
            DC.Beastmaster:Show()
        end
    elseif tabKey == "achievements" then
        -- Show Achievements UI
        if DC.AchievementsUI then
            if not DC.AchievementsUI.frame then
                DC.AchievementsUI:Create(content)
            end
            DC.AchievementsUI:Show()
        end
    else
        content.details:Show()
        content.scrollFrame:Show()
    end

    if tabKey ~= "mounts" and footer then
        if footer.mountFavBtn then footer.mountFavBtn:Hide() end
        if footer.mountSummonBtn then footer.mountSummonBtn:Hide() end
        if footer.mountRandomBtn then footer.mountRandomBtn:Hide() end
    end

    if tabKey == "wardrobe" then
        content.details:Hide()
        content.scrollFrame:Hide()
        if content.modelPanel then content.modelPanel:Hide() end
        if content.modelStatsPanel then content.modelStatsPanel:Hide() end

        if not content.wardrobeHost then
            local host = CreateFrame("Frame", nil, content)
            host:SetAllPoints(content)
            host:Hide()
            content.wardrobeHost = host
        end
        content.wardrobeHost:Show()

        if DC.Wardrobe and type(DC.Wardrobe.ShowEmbedded) == "function" then
            DC.Wardrobe:ShowEmbedded(content.wardrobeHost)
        elseif DC.Wardrobe and type(DC.Wardrobe.Show) == "function" then
            -- Fallback to existing behavior if embedded support is unavailable.
            DC.Wardrobe:Show()
        end
    else
        if DC.Wardrobe and DC.Wardrobe.frame then
            DC.Wardrobe:Hide()
        end
    end

    if tabKey == "forms" then
        content.details:Hide()
        content.scrollFrame:Hide()
        if content.modelPanel then content.modelPanel:Hide() end
        if content.modelStatsPanel then content.modelStatsPanel:Hide() end

        if not content.formsHost then
            local host = CreateFrame("Frame", nil, content)
            host:SetAllPoints(content)
            host:Hide()
            content.formsHost = host
        end
        content.formsHost:Show()

        if DC.Forms and type(DC.Forms.ShowEmbedded) == "function" then
            DC.Forms:ShowEmbedded(content.formsHost)
        end
    else
        if DC.Forms and type(DC.Forms.Hide) == "function" then
            DC.Forms:Hide()
        end
    end

    -- Clear current page
    self.currentPage = 1

    self:ClearDetailsPanel()
    
    -- Show appropriate content
    if tabKey == "overview" then
        -- My Collection handles its own update
        self:UpdateHeader()
    elseif tabKey == "achievements" then
        self:UpdateHeader()
    elseif tabKey == "wardrobe" then
        self:UpdateHeader()
    elseif tabKey == "forms" then
        self:UpdateHeader()
    else
        if tabKey == "titles" and type(self.RequestCollection) == "function" then
            self:RequestCollection("title")
        end
        -- Toys are outside the handshake hash; refresh ownership on open
        -- (RequestCollection skips it when a reply just arrived).
        if tabKey == "toys" and type(self.RequestCollection) == "function" then
            self:RequestCollection("toy")
        end
        self:RefreshCurrentTab()
    end
end

function DC:RefreshCurrentTab()
    if not self.MainFrame or not self.MainFrame:IsShown() then
        return
    end
    
    self:UpdateHeader()

    if self.activeTab == "overview" then
        -- Overview is driven by MyCollectionFrame stats/recent widgets,
        -- not by collection definitions/collections requests.
        if DC.MyCollection and type(DC.MyCollection.Update) == "function" then
            DC.MyCollection:Update()
        end
    elseif self.activeTab == "mounts" then
        self:PopulateMountList()
    elseif self.activeTab == "pets" then
        if DC.PetJournal then
            DC.PetJournal:UpdatePetList(true)
        end
    elseif self.activeTab == "beast" then
        if DC.Beastmaster and DC.Beastmaster.frame and DC.Beastmaster.frame:IsShown() then
            DC.Beastmaster:UpdateList()
        end
    elseif self.activeTab == "shop" then
        if type(self.UpdateShopUI) == "function" then
            self:UpdateShopUI()
        end
    else
        self:PopulateGrid()
    end
end

function DC:RequestRefreshCurrentTab(delay)
    if not self.MainFrame or not self.MainFrame:IsShown() then
        return
    end

    delay = delay or 0.10

    -- Avoid relying on After() for UI refresh scheduling; use a dedicated OnUpdate timer.
    self._refreshCurrentTabDelayFrame = self._refreshCurrentTabDelayFrame or CreateFrame("Frame")
    local f = self._refreshCurrentTabDelayFrame

    -- If a refresh is already pending, just mark dirty and push the debounce window.
    if self._refreshCurrentTabPending then
        self._refreshCurrentTabDirty = true
        self._refreshCurrentTabDelayRemaining = delay
        return
    end

    self._refreshCurrentTabPending = true
    self._refreshCurrentTabDirty = false
    self._refreshCurrentTabDelayRemaining = delay
    -- The timer frame runs only while a refresh is pending; it hides itself
    -- once none is (it used to tick on every frame after the first open).
    f:Show()

    if f._dcRefreshHooked then
        return
    end

    f._dcRefreshHooked = true
    f:SetScript("OnUpdate", function(timer, elapsed)
        if not DC.MainFrame or not DC.MainFrame:IsShown() then
            DC._refreshCurrentTabPending = nil
            DC._refreshCurrentTabDirty = nil
            DC._refreshCurrentTabDelayRemaining = nil
            timer:Hide()
            return
        end

        if not DC._refreshCurrentTabPending then
            timer:Hide()
            return
        end

        DC._refreshCurrentTabDelayRemaining = (DC._refreshCurrentTabDelayRemaining or 0) - (elapsed or 0)
        if DC._refreshCurrentTabDelayRemaining > 0 then
            return
        end

        local runAgain = DC._refreshCurrentTabDirty
        DC._refreshCurrentTabPending = nil
        DC._refreshCurrentTabDirty = nil
        DC._refreshCurrentTabDelayRemaining = nil

        DC:RefreshCurrentTab()

        if runAgain then
            DC:RequestRefreshCurrentTab(delay)
        end
        if not DC._refreshCurrentTabPending then
            timer:Hide()
        end
    end)
end

-- ============================================================================
-- HEADER UPDATE
-- ============================================================================

function DC:UpdateHeader()
    if not self.MainFrame then return end
    
    local header = self.MainFrame.Header

    -- Currency is displayed inside the Shop tab UI. Hide the header currency to avoid duplicates.
    if header.tokensText then header.tokensText:Hide() end
    if header.emblemsText then header.emblemsText:Hide() end
    
    -- Update stats for current tab
    local stats = self.stats[self.activeTab]
    if stats then
        local owned = stats.owned or 0
        local total = stats.total or 0
        local pct = (total > 0) and math.floor((owned / total) * 1000 + 0.5) / 10 or 0
        header.statsText:SetText(string.format("%s  Collected: %d / %d (%.1f%%)",
            L["TAB_" .. string.upper(self.activeTab)] or self.activeTab,
            owned,
            total,
            pct))
    else
        header.statsText:SetText("")
    end

    -- Overall totals across all categories
    if type(self.GetTotalCount) == "function" then
        local o, t = self:GetTotalCount()
        local pct = (t > 0) and math.floor((o / t) * 1000 + 0.5) / 10 or 0
        header.totalStatsText:SetText(string.format("Total  Collected: %d / %d (%.1f%%)", o or 0, t or 0, pct))
    else
        header.totalStatsText:SetText("")
    end

    if header.transportText then
        header.transportText:SetText("")
    end
    
    -- Update mount speed bonus
    if self.mountSpeedBonus and self.mountSpeedBonus > 0 then
        header.speedBonus:SetText(string.format("+%d%% Mount Speed", self.mountSpeedBonus))
        header.speedBonus:Show()
    else
        header.speedBonus:Hide()
    end
end

-- ============================================================================
-- MOUNT LIST POPULATION (RETAIL STYLE)
-- ============================================================================

function DC:PopulateMountList()
    if not self.MainFrame then return end
    
    local scrollChild = self.MainFrame.Content.mountListChild

    -- Hide pooled rows; frames are never garbage-collected, so rows are
    -- created once and reused instead of being recreated each refresh.
    scrollChild.rowPool = scrollChild.rowPool or {}
    for _, row in ipairs(scrollChild.rowPool) do
        row:Hide()
    end

    -- Hide loading text if it exists
    if scrollChild.loadingText then
        scrollChild.loadingText:Hide()
    end
    
    local items = self:GetFilteredItems()
    
    -- Check if we're still loading data
    if #items == 0 then
        local defs = self.definitions["mounts"] or {}
        local defCount = 0
        for _ in pairs(defs) do defCount = defCount + 1 end
        
        -- If definitions are empty, show loading message
        if defCount == 0 then
            if not scrollChild.loadingText then
                scrollChild.loadingText = scrollChild:CreateFontString(nil, "OVERLAY", "GameFontNormalLarge")
                scrollChild.loadingText:SetPoint("CENTER", scrollChild, "CENTER", 0, 50)
            end
            
            scrollChild.loadingText:SetText("Loading mounts data...")
            scrollChild.loadingText:Show()
            
            -- Request definitions again if needed
            if not self.definitions["mounts"] or not next(self.definitions["mounts"]) then
                self:RequestDefinitions("mounts")
            end
            
            self.MainFrame.Footer.pageInfo:SetText("Loading...")
            return
        end
    end
    
    -- Pagination - use configurable items per page for better browsing
    local itemsPerPage = MOUNT_ITEMS_PER_PAGE
    local totalPages = math.max(1, math.ceil(#items / itemsPerPage))
    self.currentPage = math.min(self.currentPage or 1, totalPages)
    
    if self.MainFrame and self.MainFrame.Footer and self.MainFrame.Footer.pageInfo then
        self.MainFrame.Footer.pageInfo:SetText(string.format("Page %d of %d", self.currentPage, totalPages))
    end
    
    local startIdx = (self.currentPage - 1) * itemsPerPage + 1
    local endIdx = math.min(startIdx + itemsPerPage - 1, #items)
    
    local btnHeight = 46
    local btnWidth = scrollChild:GetWidth() - 5
    
    local btnIndex = 0
    for i = startIdx, endIdx do
        local item = items[i]
        local btn = scrollChild.rowPool[btnIndex + 1]
        if not btn then
            btn = CreateFrame("Button", nil, scrollChild)
            -- Row position depends only on the pool index, so anchoring once
            -- at creation is safe.
            btn:SetPoint("TOPLEFT", scrollChild, "TOPLEFT", 0, -btnIndex * (btnHeight + 2))

            -- Background
            btn.bg = btn:CreateTexture(nil, "BACKGROUND")
            btn.bg:SetAllPoints()

            -- Icon
            btn.icon = btn:CreateTexture(nil, "ARTWORK")
            btn.icon:SetSize(40, 40)
            btn.icon:SetPoint("LEFT", btn, "LEFT", 5, 0)

            -- Name
            btn.name = btn:CreateFontString(nil, "OVERLAY", "GameFontNormal")
            btn.name:SetPoint("TOPLEFT", btn.icon, "TOPRIGHT", 10, -5)

            -- Source
            btn.source = btn:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
            btn.source:SetPoint("TOPLEFT", btn.name, "BOTTOMLEFT", 0, -2)
            btn.source:SetTextColor(0.6, 0.6, 0.6)

            -- Favorite
            btn.fav = btn:CreateTexture(nil, "OVERLAY")
            btn.fav:SetSize(16, 16)
            btn.fav:SetPoint("TOPRIGHT", btn, "TOPRIGHT", -5, -5)
            btn.fav:SetTexture("Interface\\Icons\\Achievement_GuildPerk_HappyHour")

            -- Selected
            btn.selected = btn:CreateTexture(nil, "BORDER")
            btn.selected:SetAllPoints()
            btn.selected:SetTexture(0.4, 0.4, 0.8, 0.5)

            -- Highlight
            btn.highlight = btn:CreateTexture(nil, "HIGHLIGHT")
            btn.highlight:SetAllPoints()
            btn.highlight:SetTexture(0.3, 0.3, 0.5, 0.3)

            -- Handlers are bound once; per-refresh data lives in btn.itemData.
            btn:SetScript("OnClick", function(selfBtn, button)
                local data = selfBtn.itemData
                if not data then return end
                -- Shift-click links the entry into chat, the same way an item
                -- link does; fall through to the normal click if it cannot.
                if button == "LeftButton" and IsModifiedClick("CHATLINK") and
                    type(DC.LinkCollectionEntryToChat) == "function" and
                    DC:LinkCollectionEntryToChat(data.type, data.id, data.definition) then
                    return
                end
                if button == "LeftButton" then
                    DC.selectedItem = data
                    DC:UpdateMountPreview(data)
                    DC:PopulateMountList() -- Refresh to show selection
                elseif button == "RightButton" then
                    DC:OnItemRightClick(data)
                    DC:UpdateMountPreview(data)
                    DC:PopulateMountList()
                end
            end)
            btn:SetScript("OnDragStart", function(selfBtn)
                if selfBtn.itemData then
                    PickupCollectionItemForActionBar(selfBtn.itemData)
                end
            end)
            btn:RegisterForClicks("LeftButtonUp", "RightButtonUp")
            btn:RegisterForDrag("LeftButton")

            scrollChild.rowPool[btnIndex + 1] = btn
        end

        btn.itemData = item
        btn:SetSize(btnWidth, btnHeight)

        if item.collected then
            btn.bg:SetTexture(0.15, 0.25, 0.15, 0.8)
        else
            btn.bg:SetTexture(0.1, 0.1, 0.1, 0.8)
        end

        btn.icon:SetTexture(item.icon or "Interface\\Icons\\INV_Misc_QuestionMark")
        if not item.collected then
            btn.icon:SetDesaturated(true)
            btn.icon:SetAlpha(0.5)
        else
            btn.icon:SetDesaturated(false)
            btn.icon:SetAlpha(1)
        end

        btn.name:SetText(item.name or "Unknown")
        local r, g, b = GetRarityColor(self, item.rarity or 1)
        btn.name:SetTextColor(r, g, b)

        local rowSourceText = item.sourceText or self:FormatSource(item.source)
        local rowDisplayId = ResolveMountPreviewDisplayId(item)
        local rowIdSuffix = rowDisplayId and
            string.format(" |cff808080[Display %d]|r", rowDisplayId) or ""
        btn.source:SetText((rowSourceText or "") .. rowIdSuffix)

        if item.is_favorite then
            btn.fav:Show()
        else
            btn.fav:Hide()
        end

        if self.selectedItem and self.selectedItem.id == item.id then
            btn.selected:Show()
        else
            btn.selected:Hide()
        end

        btn:Show()
        btnIndex = btnIndex + 1
    end
    
    scrollChild:SetHeight(btnIndex * (btnHeight + 2))
    
    -- Update page info
    self.MainFrame.Footer.pageInfo:SetText(string.format("Page %d of %d", self.currentPage, totalPages))
    SetWidgetEnabled(self.MainFrame.Footer.prevBtn, self.currentPage > 1)
    SetWidgetEnabled(self.MainFrame.Footer.nextBtn, self.currentPage < totalPages)

    if self.selectedItem and self.selectedItem.type ~= "mounts" then
        self.selectedItem = nil
    end

    if self.selectedItem then
        local selectedId = tostring(self.selectedItem.id or "")
        local matched = nil
        for _, listed in ipairs(items) do
            if tostring(listed.id or "") == selectedId then
                matched = listed
                break
            end
        end

        self.selectedItem = matched
    end
    
    -- Update preview if nothing selected
    if not self.selectedItem and items[1] then
        self.selectedItem = items[1]
        DC:UpdateMountPreview(items[1])
    elseif self.selectedItem then
        DC:UpdateMountPreview(self.selectedItem)
    end
end

-- ============================================================================
-- GRID POPULATION
-- ============================================================================

function DC:PopulateGrid()
    if not self.MainFrame then return end

    -- Overview/achievements/wardrobe do not use the generic grid data model.
    -- Guard against accidental calls from generic refresh hooks.
    local collType = self.activeTab
    if collType == "overview" or collType == "achievements" or collType == "wardrobe" then
        return
    end
    
    local scrollChild = self.MainFrame.Content.scrollChild

    -- Hide pooled cards; frames are never garbage-collected, so cards are
    -- created once and reused instead of being recreated each refresh.
    scrollChild.cardPool = scrollChild.cardPool or {}
    for _, card in ipairs(scrollChild.cardPool) do
        card:Hide()
    end

    -- Hide loading text if it exists
    if scrollChild.loadingText then
        scrollChild.loadingText:Hide()
    end
    
    -- Get filtered items
    local items = self:GetFilteredItems()
    
    -- Check if we're still loading data
    if collType ~= "shop" and #items == 0 then
        local defs = self.definitions[collType] or {}
        local defCount = 0
        for _ in pairs(defs) do defCount = defCount + 1 end
        
        -- If definitions are empty, show loading message
        if defCount == 0 then
            if not scrollChild.loadingText then
                scrollChild.loadingText = scrollChild:CreateFontString(nil, "OVERLAY", "GameFontNormalLarge")
                scrollChild.loadingText:SetPoint("CENTER", scrollChild, "CENTER", 0, 50)
            end
            
            -- Toys: the server answered with an empty catalog. Say so instead of
            -- re-requesting on every refresh (each reply refreshes the tab).
            if collType == "toys" and type(self._definitionsAnsweredAt) == "table" and
               self._definitionsAnsweredAt.toys then
                scrollChild.loadingText:SetText(L["TOY_NONE_AVAILABLE"] or "No toys available yet.")
                scrollChild.loadingText:Show()
                self.MainFrame.Footer.pageInfo:SetText("Page 1 of 1")
                SetWidgetEnabled(self.MainFrame.Footer.prevBtn, false)
                SetWidgetEnabled(self.MainFrame.Footer.nextBtn, false)
                return
            end

            if self._transmogDefLoading and collType == "transmog" then
                scrollChild.loadingText:SetText("Loading wardrobe appearances...")
            else
                scrollChild.loadingText:SetText("Loading " .. collType .. " data...")
            end
            scrollChild.loadingText:Show()

            -- Request definitions again if needed
            if not self.definitions[collType] or not next(self.definitions[collType]) then
                self:RequestDefinitions(collType)
            end
            
            self.MainFrame.Footer.pageInfo:SetText("Loading...")
            return
        end
    end
    
    -- Paginate - use configurable items per page for better browsing
    local itemsPerPage = GRID_ITEMS_PER_PAGE
    local totalPages = math.max(1, math.ceil(#items / itemsPerPage))
    self.currentPage = math.min(self.currentPage or 1, totalPages)
    
    local startIdx = (self.currentPage - 1) * itemsPerPage + 1
    local endIdx = math.min(startIdx + itemsPerPage - 1, #items)
    
    -- Create item cards with responsive columns
    local cols = 8  -- Increased from 6 for more items
    local cardSize = 75  -- Slightly smaller to fit more
    local spacing = 5
    local row = 0
    local col = 0
    
    local usedCards = 0
    for i = startIdx, endIdx do
        local item = items[i]
        usedCards = usedCards + 1
        local card = scrollChild.cardPool[usedCards]
        if not card then
            card = self:CreateItemCard(scrollChild)
            scrollChild.cardPool[usedCards] = card
        end
        self:ConfigureItemCard(card, item, col, row, cardSize, spacing)

        col = col + 1
        if col >= cols then
            col = 0
            row = row + 1
        end
    end
    
    -- Update scroll child height
    local rows = math.ceil((endIdx - startIdx + 1) / cols)
    scrollChild:SetHeight(rows * (cardSize + spacing))
    
    -- Update page info
    self.MainFrame.Footer.pageInfo:SetText(string.format("Page %d of %d", self.currentPage, totalPages))
    SetWidgetEnabled(self.MainFrame.Footer.prevBtn, self.currentPage > 1)
    SetWidgetEnabled(self.MainFrame.Footer.nextBtn, self.currentPage < totalPages)
end

-- Creates the static parts of a pooled grid card once. Per-refresh state is
-- applied by ConfigureItemCard; handlers are bound here a single time and
-- read the current data from card.itemData.
function DC:CreateItemCard(parent)
    local card = CreateFrame("Button", nil, parent)

    -- Background based on collected state
    card.bg = card:CreateTexture(nil, "BACKGROUND")
    card.bg:SetAllPoints()

    -- Rarity border
    card.border = card:CreateTexture(nil, "BORDER")
    card.border:SetPoint("TOPLEFT", -2, 2)
    card.border:SetPoint("BOTTOMRIGHT", 2, -2)

    -- Icon
    card.icon = card:CreateTexture(nil, "ARTWORK")
    card.icon:SetPoint("TOP", card, "TOP", 0, -5)

    -- Name
    card.name = card:CreateFontString(nil, "OVERLAY", "GameFontNormalSmall")
    card.name:SetPoint("BOTTOM", card, "BOTTOM", 0, 3)
    card.name:SetWordWrap(false)

    -- Favorite indicator
    card.favIcon = card:CreateTexture(nil, "OVERLAY")
    card.favIcon:SetSize(16, 16)
    card.favIcon:SetPoint("TOPRIGHT", card, "TOPRIGHT", -2, -2)
    card.favIcon:SetTexture("Interface\\Icons\\Achievement_GuildPerk_HappyHour")

    -- Highlight
    card.highlight = card:CreateTexture(nil, "HIGHLIGHT")
    card.highlight:SetAllPoints()
    card.highlight:SetTexture(1, 1, 1, 0.2)

    -- Click handlers
    card:SetScript("OnClick", function(selfCard, button)
        local item = selfCard.itemData
        if not item then return end
        if button == "LeftButton" then
            DC:OnItemLeftClick(item)
        elseif button == "RightButton" then
            DC:OnItemRightClick(item)
        end
    end)
    card:RegisterForClicks("LeftButtonUp", "RightButtonUp")

    -- Tooltip
    card:SetScript("OnEnter", function(selfCard)
        local item = selfCard.itemData
        -- For heirlooms we preview on click (not hover) to match the requested UX.
        if not (item and item.type == "heirlooms") then
            DC:UpdateDetailsPanel(item)
        end
        DC:ShowItemTooltip(selfCard, item)
    end)
    card:SetScript("OnLeave", function()
        GameTooltip:Hide()
    end)

    return card
end

function DC:ConfigureItemCard(card, item, col, row, size, spacing)
    card.itemData = item
    card:SetSize(size, size)
    card:ClearAllPoints()
    card:SetPoint("TOPLEFT", card:GetParent(), "TOPLEFT", col * (size + spacing), -row * (size + spacing))

    if item.collected then
        card.bg:SetTexture(0.2, 0.4, 0.2, 0.8)
    else
        card.bg:SetTexture(0.3, 0.3, 0.3, 0.5)
    end

    local r, g, b = GetRarityColor(self, item.rarity or 1)
    card.border:SetTexture(r, g, b, 0.8)

    card.icon:SetSize(size - 20, size - 20)
    card.icon:SetTexture(item.icon or "Interface\\Icons\\INV_Misc_QuestionMark")
    if not item.collected then
        card.icon:SetDesaturated(true)
        card.icon:SetAlpha(0.5)
    else
        card.icon:SetDesaturated(false)
        card.icon:SetAlpha(1)
    end

    card.name:SetWidth(size - 4)
    card.name:SetText(item.name or "Unknown")

    if item.is_favorite then
        card.favIcon:Show()
    else
        card.favIcon:Hide()
    end

    card:Show()
end

-- ============================================================================
-- FILTERING
-- ============================================================================

function DC:GetFilteredItems()
    local items = {}
    local collType = self.activeTab
    
    if collType == "shop" then
        return self.shopItems or {}
    end

    -- Cache filtered/sorted results to avoid re-scanning & sorting on every UI refresh.
    -- Keyed by filter inputs + current sort + cache revisions.
    local defsRev = (type(self.GetDefinitionsRevision) == "function") and (self:GetDefinitionsRevision(collType) or 0) or 0
    local collRev = (type(self.GetCollectionsRevision) == "function") and (self:GetCollectionsRevision(collType) or 0) or 0

    local searchText = string.lower(self.MainFrame.FilterBar.searchBox:GetText() or "")
    local showCollected = self.MainFrame.FilterBar.collectedCheck:GetChecked()
    local showNotCollected = self.MainFrame.FilterBar.notCollectedCheck:GetChecked()
    local sortKey = self.currentSort or "name"
    local slotName = (collType == "transmog") and (DC.transmogSelectedSlotName or "") or ""
    local expansionMode = self.selectedExpansionFilter or "all"

    local cacheKey = table.concat({
        tostring(defsRev),
        tostring(collRev),
        tostring(sortKey),
        tostring(showCollected and 1 or 0),
        tostring(showNotCollected and 1 or 0),
        tostring(slotName),
        tostring(expansionMode),
        searchText,
    }, "|")

    self._filteredItemsCache = self._filteredItemsCache or {}
    local cacheEntry = self._filteredItemsCache[collType]
    if cacheEntry and cacheEntry.key == cacheKey and type(cacheEntry.items) == "table" then
        return cacheEntry.items
    end
    
    local definitions = self.definitions[collType] or {}
    local collection = self.collections[collType] or {}
    
    -- Deduplication for appearance-based collections.
    -- Heirlooms can have multiple item IDs for the same appearance.
    local seenAppearances = {}
    local shouldDedupe = (collType == "transmog" or collType == "heirlooms")
    
    local function InvTypeMatchesSelectedTransmogSlot(invType)
        local slotName = DC.transmogSelectedSlotName
        if collType ~= "transmog" or not slotName then
            return true
        end

        local allowed = {
            HeadSlot = { [1] = true },
            ShoulderSlot = { [3] = true },
            BackSlot = { [16] = true },
            ChestSlot = { [5] = true, [20] = true },
            WristSlot = { [9] = true },
            HandsSlot = { [10] = true },
            WaistSlot = { [6] = true },
            LegsSlot = { [7] = true },
            FeetSlot = { [8] = true },
            MainHandSlot = { [13] = true, [17] = true, [21] = true },
            SecondaryHandSlot = { [13] = true, [17] = true, [22] = true, [14] = true, [23] = true },
            RangedSlot = { [14] = true, [15] = true, [25] = true, [28] = true },
        }

        local set = allowed[slotName]
        if not set then
            -- Safety: if slotName is unknown, treat as "All".
            return true
        end
        return set[invType] or false
    end

    for id, def in pairs(definitions) do
        local collData = collection[id]
        if not collData then
            local numericId = tonumber(id)
            if numericId then
                collData = collection[numericId]
            end
        end
        if not collData then
            collData = collection[tostring(id)]
        end

        if collType == "titles" and not collData and self.TitleModule and
            type(self.TitleModule.IsTitleCollected) == "function" then
            local ok, collected = pcall(self.TitleModule.IsTitleCollected,
                self.TitleModule, id, def)
            if ok and collected then
                collData = { owned = true }
            end
        end

        local isCollected = collData ~= nil

        -- Transmog: filter by selected slot (retail-like slot browsing)
        if collType == "transmog" and not InvTypeMatchesSelectedTransmogSlot(def.inventoryType or 0) then
            -- skip
        -- Mounts/pets: filter by expansion (stock WotLK vs retail downports)
        elseif not self:EntryPassesExpansionFilter(collType, id, def) then
            -- skip
        else
        
        -- Filter by collected state
        if (isCollected and showCollected) or (not isCollected and showNotCollected) then
            -- Filter by search
            local name = string.lower(def.name or "")
            if searchText == "" or string.find(name, searchText, 1, true) then
                -- Deduplication check for appearance-based collections.
                local displayId = def.displayId or def.display_id or def.itemDisplayId
                local dedupeKey = nil
                if shouldDedupe then
                    if collType == "heirlooms" then
                        -- Heirlooms dedupe strictly by displayId.
                        dedupeKey = displayId
                    else
                        -- Transmog keeps name fallback if displayId is missing.
                        dedupeKey = displayId or def.name
                    end
                end

                local itemData = {
                    id = id,
                    name = def.name,
                    icon = self:ResolveDefinitionIcon(collType, id, def),
                    rarity = def.rarity,
                    source = def.source,
                    sourceText = self:FormatSource(def.source),
                    sourceSort = self:GetSourceSortKey(def.source),
                    type = collType,
                    collected = isCollected,
                    is_favorite = collData and collData.is_favorite,
                    collectionData = collData,
                    definition = def,
                    dedupeKey = dedupeKey,
                }

                local shouldAdd = true
                if dedupeKey and seenAppearances[dedupeKey] then
                    local existing = seenAppearances[dedupeKey]
                    local existingItem = items[existing.index]

                    if collType == "heirlooms" then
                        -- Keep the canonical heirloom entry on the lowest item ID.
                        local existingNum = tonumber(existingItem and existingItem.id or existing.id)
                        local currentNum = tonumber(id)
                        local shouldReplaceExisting = false

                        if currentNum and existingNum then
                            shouldReplaceExisting = currentNum < existingNum
                        elseif currentNum and not existingNum then
                            shouldReplaceExisting = true
                        elseif not currentNum and not existingNum then
                            shouldReplaceExisting = tostring(id) < tostring(existing.id or "")
                        end

                        if shouldReplaceExisting then
                            if existingItem and existingItem.collected and not itemData.collected then
                                itemData.collected = true
                                itemData.collectionData = existingItem.collectionData or itemData.collectionData
                            end
                            if existingItem and existingItem.is_favorite and not itemData.is_favorite then
                                itemData.is_favorite = true
                            end
                            items[existing.index] = itemData
                            seenAppearances[dedupeKey] = {
                                index = existing.index,
                                id = id,
                                collected = itemData.collected,
                            }
                        else
                            -- Preserve the lowest-ID entry but merge state from duplicates.
                            if existingItem then
                                if itemData.collected and not existingItem.collected then
                                    existingItem.collected = true
                                    existingItem.collectionData = itemData.collectionData or existingItem.collectionData
                                end
                                if itemData.is_favorite and not existingItem.is_favorite then
                                    existingItem.is_favorite = true
                                end
                            end
                            seenAppearances[dedupeKey].collected = (existingItem and existingItem.collected) or existing.collected
                        end
                    elseif itemData.collected and not existing.collected then
                        -- Transmog: prefer a collected variant when available.
                        items[existing.index] = itemData
                        seenAppearances[dedupeKey] = {
                            index = existing.index,
                            id = id,
                            collected = itemData.collected,
                        }
                    end

                    shouldAdd = false
                end

                if shouldAdd then
                    table.insert(items, itemData)
                    if dedupeKey then
                        seenAppearances[dedupeKey] = {
                            index = #items,
                            id = id,
                            collected = itemData.collected,
                        }
                    end
                end
            end
        end

        end
    end
    
    -- Sort
    self:SortItems(items)

    self._filteredItemsCache[collType] = { key = cacheKey, items = items }
    return items
end

function DC:SortItems(items)
    local sortKey = self.currentSort or "name"
    
    table.sort(items, function(a, b)
        -- Favorites first
        if a.is_favorite and not b.is_favorite then return true end
        if b.is_favorite and not a.is_favorite then return false end
        
        -- Collected first
        if a.collected and not b.collected then return true end
        if b.collected and not a.collected then return false end
        
        -- Then by sort key
        if sortKey == "name" then
            return (a.name or "") < (b.name or "")
        elseif sortKey == "rarity" then
            return (a.rarity or 0) > (b.rarity or 0)
        elseif sortKey == "type" then
            return (a.definition and a.definition.mountType or 0) < (b.definition and b.definition.mountType or 0)
        elseif sortKey == "source" then
            return (a.sourceSort or "") < (b.sourceSort or "")
        end
        return false
    end)
end

function DC:OnSearchChanged(text)
    self.currentPage = 1

    -- Debounce: OnTextChanged fires per keystroke and each repopulate is a
    -- full list rebuild. Wait for a short typing pause, then rebuild once.
    -- (The populate functions read the search box text directly, so nothing
    -- is lost by deferring.)
    self._searchDebounceFrame = self._searchDebounceFrame or CreateFrame("Frame")
    local f = self._searchDebounceFrame
    f._remaining = 0.30
    if f._active then
        return
    end
    f._active = true
    f:SetScript("OnUpdate", function(frame, elapsed)
        frame._remaining = (frame._remaining or 0) - (elapsed or 0.016)
        if frame._remaining > 0 then
            return
        end
        frame._active = false
        frame:SetScript("OnUpdate", nil)

        if DC.activeTab == "mounts" then
            DC:PopulateMountList()
        elseif DC.activeTab == "pets" then
            if DC.PetJournal and DC.PetJournal.frame and DC.PetJournal.frame:IsShown() then
                DC.PetJournal:UpdatePetList()
            else
                DC:PopulateGrid()
            end
        elseif DC.activeTab == "beast" then
            if DC.Beastmaster and DC.Beastmaster.frame and DC.Beastmaster.frame:IsShown() then
                DC.Beastmaster:UpdateList()
            else
                DC:PopulateGrid()
            end
        else
            DC:PopulateGrid()
        end
    end)
end

function DC:OnFilterChanged()
    self.currentPage = 1

    if self.activeTab == "mounts" then
        self:PopulateMountList()
    elseif self.activeTab == "pets" then
        if DC.PetJournal and DC.PetJournal.frame and DC.PetJournal.frame:IsShown() then
            DC.PetJournal:UpdatePetList()
        else
            self:PopulateGrid()
        end
    elseif self.activeTab == "beast" then
        if DC.Beastmaster and DC.Beastmaster.frame and DC.Beastmaster.frame:IsShown() then
            DC.Beastmaster:UpdateList()
        end
    else
        self:PopulateGrid()
    end
end

-- ============================================================================
-- PAGINATION
-- ============================================================================

function DC:NextPage()
    self.currentPage = (self.currentPage or 1) + 1
    if self.activeTab == "mounts" then
        self:PopulateMountList()
    else
        self:PopulateGrid()
    end
end

function DC:PrevPage()
    self.currentPage = math.max(1, (self.currentPage or 1) - 1)
    if self.activeTab == "mounts" then
        self:PopulateMountList()
    else
        self:PopulateGrid()
    end
end

-- ============================================================================
-- ITEM INTERACTION
-- ============================================================================

-- Toys: use through the ToyModule (its ownership / cooldown messages), else
-- send CMSG_USE_ITEM directly. The server casts the toy's spell.
function DC:UseCollectionToy(itemId)
    if self.ToyModule and type(self.ToyModule.UseToy) == "function" then
        return self.ToyModule:UseToy(itemId)
    end
    if type(self.RequestUseToy) == "function" then
        return self:RequestUseToy(itemId)
    end
end

function DC:OnItemLeftClick(item)
    -- Shift-click links the entry into chat, the same way an item link does.
    if (item.type == "mounts" or item.type == "pets") and IsModifiedClick("CHATLINK") and
        type(self.LinkCollectionEntryToChat) == "function" then
        if self:LinkCollectionEntryToChat(item.type, item.id, item.definition) then
            return
        end
    end

    if item.type == "shop" then
        -- Default action in shop: preview if supported
        if item.collectionTypeName == "transmog" then
            self:PreviewShopTransmogItem(item)
        end
        return
    end

    -- Heirlooms: click-to-preview even if not collected.
    if item.type == "heirlooms" then
        self:UpdateDetailsPanel(item)
        return
    end

    if not item.collected then
        -- Not collected - show where to get it
        return
    end
    
    if item.type == "mounts" then
        self:RequestSummonMount(item.id)
    elseif item.type == "pets" then
        self:RequestSummonPet(item.id)
    elseif item.type == "titles" then
        if self.TitleModule and type(self.TitleModule.SetTitle) == "function" then
            self.TitleModule:SetTitle(item.id)
        else
            self:RequestSetTitle(item.id)
        end
    elseif item.type == "toys" then
        self:UseCollectionToy(item.id)
    elseif item.type == "transmog" then
        -- Retail-ish workflow: click to apply to selected slot; fallback to preview.
        local invSlotId = self.transmogSelectedInvSlotId
        if invSlotId and GetInventoryItemID("player", invSlotId) then
            self:RequestSetTransmog(invSlotId, item.id)
        else
            self:PreviewTransmogAppearance(item.id)
        end
    end
end

function DC:OnItemRightClick(item)
    -- Show context menu
    local menu = {
        { text = item.name, isTitle = true, notCheckable = true },
    }

    -- Shop: Preview + Buy
    if item.type == "shop" then
        if item.collectionTypeName == "transmog" then
            table.insert(menu, {
                text = "Preview",
                notCheckable = true,
                func = function() DC:PreviewShopTransmogItem(item) end,
            })
        end

        if not item.owned then
            table.insert(menu, {
                text = "Buy",
                notCheckable = true,
                func = function() if item.shopId then DC:RequestBuyItem(item.shopId) end end,
            })
        end

        table.insert(menu, { text = L["CANCEL"], notCheckable = true })
        local dropdown = DCCollectionContextMenu or CreateFrame("Frame", "DCCollectionContextMenu", UIParent, "UIDropDownMenuTemplate")
        EasyMenu(menu, dropdown, "cursor", 0, 0, "MENU")
        return
    end

    -- Transmog: add apply/clear actions (retail-like)
    if item.type == "transmog" then
        -- Preview (dressing room)
        table.insert(menu, {
            text = "Preview",
            notCheckable = true,
            func = function() DC:PreviewTransmogAppearance(item.id) end,
        })

        local invType = item.definition and item.definition.inventoryType
        local appearanceId = item.id

        local slotLabels = {
            ["HeadSlot"] = "Head",
            ["ShoulderSlot"] = "Shoulder",
            ["BackSlot"] = "Back",
            ["ChestSlot"] = "Chest",
            ["WristSlot"] = "Wrist",
            ["HandsSlot"] = "Hands",
            ["WaistSlot"] = "Waist",
            ["LegsSlot"] = "Legs",
            ["FeetSlot"] = "Feet",
            ["MainHandSlot"] = "Main Hand",
            ["SecondaryHandSlot"] = "Off Hand",
            ["RangedSlot"] = "Ranged",
        }

        local invTypeToSlots = {
            [1] = { "HeadSlot" },
            [3] = { "ShoulderSlot" },
            [16] = { "BackSlot" },
            [5] = { "ChestSlot" },
            [20] = { "ChestSlot" }, -- robe
            [9] = { "WristSlot" },
            [10] = { "HandsSlot" },
            [6] = { "WaistSlot" },
            [7] = { "LegsSlot" },
            [8] = { "FeetSlot" },

            -- weapons
            [13] = { "MainHandSlot" },
            [21] = { "MainHandSlot" },
            [17] = { "SecondaryHandSlot" },
            [22] = { "SecondaryHandSlot" },
            [14] = { "RangedSlot" },
            [15] = { "RangedSlot" },
            [25] = { "RangedSlot" },
            [28] = { "RangedSlot" },
        }

        local slots = invType and invTypeToSlots[invType] or nil
        if slots and item.collected then
            table.insert(menu, { text = "Apply", isTitle = true, notCheckable = true })

            for _, slotName in ipairs(slots) do
                local invSlotId = GetInventorySlotInfo(slotName)
                local equippedItemId = GetInventoryItemID("player", invSlotId)
                if equippedItemId then
                    table.insert(menu, {
                        text = "Apply to " .. (slotLabels[slotName] or slotName),
                        notCheckable = true,
                        func = function() DC:RequestSetTransmog(invSlotId, appearanceId) end,
                    })
                end
            end
        end

        -- Clear options for slots that currently have transmog
        local state = DC.transmogState or {}
        local anyClear = false
        if slots and next(state) ~= nil then
            for _, slotName in ipairs(slots) do
                local invSlotId = GetInventorySlotInfo(slotName)
                local equipmentSlot = (invSlotId == 1 and 0) or (invSlotId and (invSlotId - 1))
                if state[tostring(equipmentSlot)] and tonumber(state[tostring(equipmentSlot)]) and tonumber(state[tostring(equipmentSlot)]) ~= 0 then
                    anyClear = true
                end
            end
        end

        if anyClear then
            table.insert(menu, { text = "Clear", isTitle = true, notCheckable = true })
            for _, slotName in ipairs(slots) do
                local invSlotId = GetInventorySlotInfo(slotName)
                local equipmentSlot = (invSlotId == 1 and 0) or (invSlotId and (invSlotId - 1))
                local v = state[tostring(equipmentSlot)]
                if v and tonumber(v) and tonumber(v) ~= 0 then
                    table.insert(menu, {
                        text = "Clear " .. (slotLabels[slotName] or slotName),
                        notCheckable = true,
                        func = function() DC:RequestClearTransmog(invSlotId) end,
                    })
                end
            end
        end

        -- Outfits (sets)
        if DC.ShowOutfitMenu then
            table.insert(menu, { text = " ", isTitle = true, notCheckable = true })
            DC:ShowOutfitMenu(menu)
        end
    end

    -- Heirlooms: allow adding the collected heirloom to bags via context menu.
    if item.type == "heirlooms" and item.collected then
        table.insert(menu, {
            text = (L and (L["ADD_TO_BAGS"] or L["ADD_TO_BAG"])) or "Add to bags",
            notCheckable = true,
            func = function() DC:RequestSummonHeirloom(item.id) end,
        })
        table.insert(menu, { text = " ", isTitle = true, notCheckable = true })
    end

    -- Toys: use the collected toy (the server casts its spell).
    if item.type == "toys" and item.collected then
        table.insert(menu, {
            text = L["ACTION_USE_TOY"] or "Use",
            notCheckable = true,
            func = function() DC:UseCollectionToy(item.id) end,
        })
        table.insert(menu, { text = " ", isTitle = true, notCheckable = true })
    end

    if (item.type == "mounts" or item.type == "pets") and type(DC.LinkCollectionEntryToChat) == "function" then
        table.insert(menu, {
            text = (L and L["LINK_TO_CHAT"]) or "Link to Chat",
            notCheckable = true,
            func = function() DC:LinkCollectionEntryToChat(item.type, item.id, item.definition) end,
        })
    end

    if item.collected then
        if item.is_favorite then
            table.insert(menu, {
                text = L["UNFAVORITE"],
                notCheckable = true,
                func = function() DC:RequestToggleFavorite(item.type, item.id) end,
            })
        else
            table.insert(menu, {
                text = L["FAVORITE"],
                notCheckable = true,
                func = function() DC:RequestToggleFavorite(item.type, item.id) end,
            })
        end
    else
        table.insert(menu, {
            text = L["ADD_TO_WISHLIST"],
            notCheckable = true,
            func = function() DC:RequestAddWishlist(item.type, item.id) end,
        })
    end
    
    table.insert(menu, {
        text = L["CANCEL"],
        notCheckable = true,
    })
    
    -- Create and show dropdown
    local dropdown = DCCollectionContextMenu or CreateFrame("Frame", "DCCollectionContextMenu", UIParent, "UIDropDownMenuTemplate")
    EasyMenu(menu, dropdown, "cursor", 0, 0, "MENU")
end

-- ============================================================================
-- TOOLTIP
-- ============================================================================

function DC:ShowItemTooltip(anchor, item)
    if type(self.GetSetting) == "function" and not self:GetSetting("showTooltips") then
        return
    end

    local function LT(key, fallback)
        local v = nil
        if L then
            v = L[key] or L[string.upper(key)]
        end
        if type(v) ~= "string" or v == "" then
            v = fallback
        end
        return v
    end

    GameTooltip:SetOwner(anchor, "ANCHOR_RIGHT")

    -- Toys: the item's own tooltip (its "Use:" line says what the toy does)
    -- with the collection lines under it. Until the client has the item cached
    -- the hyperlink shows nothing, and the generic tooltip below is used.
    if item.type == "toys" then
        local itemId
        local def = item.definition
        if type(def) == "table" then
            itemId = tonumber(def.itemId or def.item_id or def.itemID)
        end
        if not itemId then
            itemId = tonumber(item.id)
        end

        if itemId and itemId > 0 then
            pcall(function() GameTooltip:SetHyperlink("item:" .. itemId) end)
        end

        local lines = 0
        if type(GameTooltip.NumLines) == "function" then
            lines = GameTooltip:NumLines() or 0
        end

        if lines > 0 then
            local toySource = item.sourceText
            if not toySource then
                toySource = self:FormatSource(item.source)
            end
            if toySource and toySource ~= "" then
                GameTooltip:AddLine(" ")
                GameTooltip:AddLine(LT("SOURCE", "Source") .. ": " .. tostring(toySource), 0.7, 0.7, 0.7)
            end

            GameTooltip:AddLine(" ")
            if item.collected then
                GameTooltip:AddLine(LT("COLLECTED", "Collected"), 0, 1, 0)
                GameTooltip:AddLine(LT("TOY_CLICK_TO_USE", "Click to use"), 0.5, 0.5, 0.5)
            else
                GameTooltip:AddLine(LT("NOT_COLLECTED", "Not collected"), 1, 0, 0)
            end

            if item.is_favorite then
                GameTooltip:AddLine("★ " .. LT("FAVORITE", "Favorite"), 1, 0.82, 0)
            end

            GameTooltip:AddLine(" ")
            GameTooltip:AddLine(LT("RIGHT_CLICK_MENU", "Right-click for options"), 0.5, 0.5, 0.5)
            GameTooltip:Show()
            return
        end

        if type(GameTooltip.ClearLines) == "function" then
            GameTooltip:ClearLines()
        end
    end

    -- Name with rarity color
    local r, g, b = GetRarityColor(self, item.rarity or 1)
    GameTooltip:AddLine(item.name or "Unknown", r, g, b)
    
    -- Type
    if item.definition and item.definition.mountType then
        GameTooltip:AddLine(self:GetMountTypeName(item.definition.mountType) or "Mount", 1, 1, 1)
    end
    
    -- Source
    local sourceText = item.sourceText
    if not sourceText then
        sourceText = self:FormatSource(item.source)
    end

    if sourceText and sourceText ~= "" then
        GameTooltip:AddLine(" ")
        GameTooltip:AddLine(LT("SOURCE", "Source") .. ": " .. tostring(sourceText), 0.7, 0.7, 0.7)
    end
    
    -- Collection status
    GameTooltip:AddLine(" ")
    if item.collected then
        GameTooltip:AddLine(LT("COLLECTED", "Collected"), 0, 1, 0)
        
        -- Usage instructions
        if item.type == "mounts" then
            GameTooltip:AddLine(LT("CLICK_SUMMON", "Click to summon"), 0.5, 0.5, 0.5)
        elseif item.type == "pets" then
            GameTooltip:AddLine(LT("CLICK_SUMMON", "Click to summon"), 0.5, 0.5, 0.5)
        elseif item.type == "heirlooms" then
            GameTooltip:AddLine("Click to preview", 0.5, 0.5, 0.5)
        elseif item.type == "toys" then
            GameTooltip:AddLine(LT("TOY_CLICK_TO_USE", "Click to use"), 0.5, 0.5, 0.5)
        elseif item.type == "titles" then
            GameTooltip:AddLine("Click to set as active title", 0.5, 0.5, 0.5)
        elseif item.type == "transmog" then
            if self.transmogSelectedInvSlotId then
                GameTooltip:AddLine("Click to apply to selected slot", 0.5, 0.5, 0.5)
            else
                GameTooltip:AddLine("Select a slot to apply (or right-click)", 0.5, 0.5, 0.5)
            end
        end
    else
        GameTooltip:AddLine(LT("NOT_COLLECTED", "Not collected"), 1, 0, 0)
    end
    
    -- Favorite status
    if item.is_favorite then
        GameTooltip:AddLine(" ")
        GameTooltip:AddLine("★ " .. LT("FAVORITE", "Favorite"), 1, 0.82, 0)
    end
    
    GameTooltip:AddLine(" ")
    GameTooltip:AddLine(LT("RIGHT_CLICK_MENU", "Right-click for options"), 0.5, 0.5, 0.5)
    
    GameTooltip:Show()
end

-- ============================================================================
-- HEIRLOOM GRID HOVER PREVIEW (Wardrobe-style)
-- ============================================================================

function DC:ShowHeirloomPreview(itemId, options)
    if not itemId then return end

    options = options or {}
    local parent = self.MainFrame and self.MainFrame.Content
    if not parent then
        return
    end

    -- Create the preview frame if it doesn't exist.
    -- This is intentionally styled like the Wardrobe grid preview.
    if not parent.heirloomPreviewFrame then
        local frame = CreateFrame("Frame", "DCHeirloomPreview", parent)
        -- Larger, taller box so the whole character (and the heirloom on it) is
        -- visible; the extra width grows to the left into free space.
        frame:SetSize(260, 340)
        -- Keep the preview away from the scroll bar so it doesn't look like the bar controls the model.
        frame:SetPoint("TOPRIGHT", parent, "TOPRIGHT", -40, -90)
        frame:SetFrameStrata("DIALOG")
        frame:SetFrameLevel((parent:GetFrameLevel() or 0) + 20)
        frame:EnableMouse(true)
        frame:EnableMouseWheel(true)
        frame:Hide()

        frame:SetBackdrop({
            bgFile = "Interface\\Buttons\\WHITE8X8",
            edgeFile = "Interface\\DialogFrame\\UI-DialogBox-Border",
            tile = true, tileSize = 32, edgeSize = 32,
            insets = { left = 11, right = 12, top = 12, bottom = 11 }
        })
        frame:SetBackdropColor(0, 0, 0, 0)

        frame.bg = frame:CreateTexture(nil, "BACKGROUND", nil, -8)
        frame.bg:SetAllPoints()
        frame.bg:SetTexture(BG_FELLEATHER)

        frame.bgTint = frame:CreateTexture(nil, "BACKGROUND", nil, -7)
        frame.bgTint:SetAllPoints(frame.bg)
        frame.bgTint:SetTexture(0, 0, 0, BG_TINT_ALPHA)

        local model = CreateFrame("DressUpModel", nil, frame)
        model:SetPoint("TOPLEFT", 18, -20)
        model:SetPoint("BOTTOMRIGHT", -18, 18)
        model:SetUnit("player")
        model:SetLight(1, 0, 0, 0, -1, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0, 1.0)

        model:EnableMouse(true)
        model:EnableMouseWheel(true)
        model.rotation = 0
        -- For DressUpModel (player/unit), SetCamDistanceScale is the most reliable zoom control.
        -- Default a bit zoomed-out so the item is visible.
        model.cameraDistance = 1.6

        model:SetScript("OnMouseDown", function(selfModel, button)
            if button == "LeftButton" then
                selfModel.isRotating = true
                selfModel.lastCursorX = GetCursorPosition()
            end
        end)

        model:SetScript("OnMouseUp", function(selfModel, button)
            if button == "LeftButton" then
                selfModel.isRotating = false
            end
        end)

        model:SetScript("OnUpdate", function(selfModel)
            if selfModel.isRotating then
                local cursorX = GetCursorPosition()
                local dx = cursorX - (selfModel.lastCursorX or cursorX)
                selfModel.lastCursorX = cursorX
                selfModel.rotation = (selfModel.rotation or 0) + dx * 0.01
                if selfModel.SetRotation then
                    selfModel:SetRotation(selfModel.rotation)
                elseif selfModel.SetFacing then
                    selfModel:SetFacing(selfModel.rotation)
                end
            end
        end)

        model:SetScript("OnMouseWheel", function(selfModel, delta)
            -- Reversible scale-based zoom (SetCamDistanceScale is unreliable on 3.3.5).
            local s = (selfModel.modelZoom or 1.0) + delta * 0.1
            s = math.max(0.5, math.min(2.5, s))
            selfModel.modelZoom = s
            if selfModel.SetModelScale then
                selfModel:SetModelScale(s)
            end
        end)

        -- Some UI layers (the list scrollframe) can eat wheel events; forward wheel events from the frame to the model.
        frame:SetScript("OnMouseWheel", function(_, delta)
            local handler = model:GetScript("OnMouseWheel")
            if handler then
                handler(model, delta)
            end
        end)

        frame.model = model
        parent.heirloomPreviewFrame = frame
    end

    local frame = parent.heirloomPreviewFrame
    frame:Show()

    -- Render
    local model = frame.model
    model:ClearModel()
    model:SetUnit("player")
    if (options.undress ~= false) and model.Undress then
        model:Undress()
    end

    model.rotation = 0
    model.modelZoom = 1.0
    -- Full-body framing. SetPosition is reliable on 3.3.5 player models; the old
    -- SetCamDistanceScale path zoomed onto the face (and is often unsupported).
    if model.SetModelScale then
        model:SetModelScale(1.0)
    end
    if model.SetPosition then
        model:SetPosition(0, 0, 0)
    end

    if options.canTryOn and model.TryOn then
        -- TryOn requires an item link, not just itemId
        local itemLink = nil
        if type(itemId) == "number" then
            -- Build item link: |Hitem:itemId:0:0:0:0:0:0:0|h[Name]|h
            local name = GetItemInfo(itemId)
            if name then
                itemLink = string.format("|Hitem:%d:0:0:0:0:0:0:0|h[%s]|h", itemId, name)
            else
                -- Queue item info and retry
                itemLink = "item:" .. itemId
            end
        elseif type(itemId) == "string" then
            if itemId:find("item:") then
                itemLink = itemId
            else
                itemLink = "item:" .. itemId
            end
        end
        
        if itemLink then
            model:TryOn(itemLink)
        end
    end

    -- Re-assert full-body framing after TryOn so the equipped heirloom is visible.
    if model.SetPosition then
        model:SetPosition(0, 0, 0)
    end
    if model.SetFacing then
        model:SetFacing(0)
    end
end

function DC:HideHeirloomPreview()
    if self.MainFrame and self.MainFrame.Content and self.MainFrame.Content.heirloomPreviewFrame then
        self.MainFrame.Content.heirloomPreviewFrame:Hide()
    end
end

-- ============================================================================
-- SHOP CONTENT
-- ============================================================================

-- NOTE: DC:ShowShopContent lives in Shop\ShopUI.lua. A second copy here loaded
-- earlier and silently lost; its currency + mount-definition refreshes were
-- merged into the ShopUI version.
