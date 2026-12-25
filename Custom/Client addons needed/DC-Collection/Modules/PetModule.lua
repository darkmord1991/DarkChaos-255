--[[
    DC-Collection Modules/PetModule.lua
    ====================================
    
    Companion pet collection handling - filtering, display, summoning.
    
    Author: DarkChaos-255
    Version: 1.0.0
]]

local DC = DCCollection
local L = DC.L

-- ============================================================================
-- PET MODULE
-- ============================================================================

local PetModule = {}
DC.PetModule = PetModule

-- ============================================================================
-- INITIALIZATION
-- ============================================================================

function PetModule:Init()
    DC:Debug("PetModule initialized")

    self._initialized = true

    -- Ensure tables exist.
    DC.definitions = DC.definitions or {}
    DC.collections = DC.collections or {}
    DC.definitions.pets = DC.definitions.pets or {}
    DC.collections.pets = DC.collections.pets or {}

    -- Cache the player's known companions so collected/not-collected works even
    -- when the server doesn't provide (or hasn't yet synced) collection data.
    self:RefreshKnownPetsCache()

    -- If server definitions are missing/empty, seed from client so the Pets UI
    -- isn't empty and owned pets are correctly marked.
    if not next(DC.definitions.pets) then
        -- 1) Try seeding a broad list of companion items (if configured)
        -- 2) Always seed from the player's actually-known companions
        self:SeedFromCompanionItemSeeds()
        self:SeedFromClientKnownPets()
    else
        -- Even with server definitions, make sure client-owned pets are marked owned.
        self:SeedFromClientKnownPets()
    end
end

function PetModule:RefreshKnownPetsCache()
    self._knownPets = self:ScanKnownPets() or {}
end

-- ============================================================================
-- PET COLLECTION ACCESS
-- ============================================================================

function PetModule:GetPets()
    return DC.collections.pets or {}
end

function PetModule:GetPetDefinitions()
    return DC.definitions.pets or {}
end

function PetModule:GetPet(petId)
    if not (DC.collections and DC.collections.pets) then
        return nil
    end

    local coll = DC.collections.pets
    if coll[petId] ~= nil then
        return coll[petId]
    end

    local n = tonumber(petId)
    if n ~= nil and coll[n] ~= nil then
        return coll[n]
    end

    local s = tostring(petId)
    if s ~= nil and coll[s] ~= nil then
        return coll[s]
    end

    return nil
end

function PetModule:GetPetDefinition(petId)
    if not (DC.definitions and DC.definitions.pets) then
        return nil
    end

    local defs = DC.definitions.pets
    if defs[petId] ~= nil then
        return defs[petId]
    end

    local n = tonumber(petId)
    if n ~= nil and defs[n] ~= nil then
        return defs[n]
    end

    local s = tostring(petId)
    if s ~= nil and defs[s] ~= nil then
        return defs[s]
    end

    return nil
end

local function _num(x)
    if x == nil then return nil end
    if type(x) == "number" then return x end
    if type(x) == "string" then
        local n = tonumber(x)
        return n
    end
    return nil
end

local SUPPRESSED_PET_ENTRY_IDS = {
    [13342] = true,
    [13343] = true,
    [22200] = true,
    [28326] = true,
    [33817] = true,
    [34495] = true,
    [35227] = true,
    [37460] = true,
    [38234] = true,
    [38299] = true,
    [38612] = true,
    [40355] = true,
    [44820] = true,
    [44823] = true,
    [44824] = true,
    [44825] = true,
    [44826] = true,
    [44827] = true,
    [44828] = true,
    [44829] = true,
    [46890] = true,
    [46891] = true,
    [46894] = true,
    [49659] = true,
    [49660] = true,
    [49664] = true,
    [49911] = true,
    [50151] = true,
}

local function ShouldSuppressPetDefinition(petId, def)
    local numericPetId = _num(petId)
    if numericPetId and SUPPRESSED_PET_ENTRY_IDS[numericPetId] then
        return true
    end

    local petName = def and def.name
    if type(petName) == "string" and string.find(petName, "^NPC Equip ") then
        return true
    end

    return false
end

function PetModule:_ResolveSpellIdForDef(def)
    if type(def) ~= "table" then
        return nil
    end

    local existing = _num(def.spellId or def.spell_id)
    if existing then
        return existing
    end

    local itemId = _num(def.itemId or def.item_id)
    if not itemId or type(GetItemSpell) ~= "function" then
        return nil
    end

    -- Cache the result on the definition to avoid repeated lookups during filtering.
    if def._dcResolvedSpellId then
        return _num(def._dcResolvedSpellId)
    end

    local _, spellId = GetItemSpell(itemId)
    spellId = _num(spellId)
    -- nil also means "item not cached yet": remember only an answer about a cached item.
    if spellId or (type(GetItemInfo) == "function" and GetItemInfo(itemId)) then
        def._dcResolvedSpellId = spellId or false
    end

    if spellId then
        def.spellId = def.spellId or spellId
    end

    return spellId
end

function PetModule:_GetCollectionEntryByKey(key)
    if key == nil or not (DC.collections and DC.collections.pets) then
        return nil
    end

    local coll = DC.collections.pets
    if coll[key] ~= nil then
        return coll[key]
    end

    local n = _num(key)
    if n ~= nil and coll[n] ~= nil then
        return coll[n]
    end

    local s = tostring(key)
    if s ~= nil and coll[s] ~= nil then
        return coll[s]
    end

    return nil
end

function PetModule:GetCollectionEntryForPet(petId, def)
    -- Collections may be keyed by itemId, spellId, or creatureId depending on server schema.
    -- Try the common identifiers (and normalize string/number keys).
    local entry = self:_GetCollectionEntryByKey(petId)
    if entry ~= nil then
        return entry
    end

    def = def or self:GetPetDefinition(petId)
    if def then
        entry = self:_GetCollectionEntryByKey(def.itemId or def.item_id)
        if entry ~= nil then return entry end

        -- Prefer explicit spellId; if missing, resolve from itemId if possible.
        entry = self:_GetCollectionEntryByKey(def.spellId or def.spell_id)
        if entry ~= nil then return entry end

        local resolvedSpellId = self:_ResolveSpellIdForDef(def)
        if resolvedSpellId then
            entry = self:_GetCollectionEntryByKey(resolvedSpellId)
            if entry ~= nil then return entry end
        end

        entry = self:_GetCollectionEntryByKey(def.creatureId or def.creature_id)
        if entry ~= nil then return entry end
    end

    return nil
end

function PetModule:IsPetCollected(petId)
    -- 1) If server collection is present, match by any supported key.
    local def = self:GetPetDefinition(petId)
    if self:GetCollectionEntryForPet(petId, def) ~= nil then
        return true
    end

    -- 2) Fallback: detect via client companion list (covers missing/unsynced server collection).
    return self:_IsPetKnownToClient(petId, def)
end

-- Whether the client's own companion list holds this pet.
function PetModule:_IsPetKnownToClient(petId, def)
    if def then
        local creatureId = def.creatureId or def.creature_id
        local spellId = def.spellId or def.spell_id

        local creatureN = _num(creatureId)
        local spellN = _num(spellId)
        if not spellN then
            spellN = self:_ResolveSpellIdForDef(def)
        end

        if creatureN and self._knownPetsByCreatureId and self._knownPetsByCreatureId[creatureN] then
            return true
        end
        if spellN and self._knownPetsBySpellId and self._knownPetsBySpellId[spellN] then
            return true
        end
    end

    local petN = _num(petId)
    if petN and self._knownPetsByCreatureId and self._knownPetsByCreatureId[petN] then
        return true
    end
    if petN and self._knownPetsBySpellId and self._knownPetsBySpellId[petN] then
        return true
    end

    return false
end

function PetModule:UsesItemIdKeys()
    local defs = self:GetPetDefinitions()
    for k, def in pairs(defs) do
        local itemId = def and (def.itemId or def.item_id)
        if itemId and tostring(k) == tostring(itemId) then
            return true
        end
    end
    return false
end

-- ============================================================================
-- FILTERING
-- ============================================================================

-- Returns the matching pets and, once definitions are here, how many pets are
-- owned and how many there are before any filter: the walk works that out anyway.
function PetModule:GetFilteredPets(filters)
    filters = filters or {}
    local results = {}
    
    local definitions = self:GetPetDefinitions()
    local collection = self:GetPets()

    -- If the server hasn't provided pet definitions yet, but we do have a collection,
    -- build a minimal list from collected entries so the UI isn't empty and counters work.
    if (not definitions or next(definitions) == nil) and collection and next(collection) ~= nil then
        for entryId, collData in pairs(collection) do
            local id = _num(entryId) or entryId
            local def = { itemId = id }

            if type(GetItemInfo) == "function" and _num(id) then
                local name, _, _, _, _, _, _, _, _, icon = GetItemInfo(id)
                if name and name ~= "" then
                    def.name = name
                end
                if icon and icon ~= "" then
                    def.icon = icon
                end
            end

            table.insert(results, {
                id = id,
                name = def.name,
                icon = def.icon,
                rarity = def.rarity,
                source = def.source,
                collected = true,
                is_favorite = type(collData) == "table" and collData.is_favorite,
                times_used = (type(collData) == "table" and collData.times_used) or 0,
                definition = def,
            })
        end

        -- Apply filters to the collected-only fallback list.
        if filters.search and filters.search ~= "" then
            local filtered = {}
            local searchLower = string.lower(filters.search)
            for _, p in ipairs(results) do
                local nameLower = string.lower(p.name or "")
                if string.find(nameLower, searchLower, 1, true) then
                    table.insert(filtered, p)
                end
            end
            results = filtered
        end

        if filters.favoritesOnly then
            local filtered = {}
            for _, p in ipairs(results) do
                if p.is_favorite then
                    table.insert(filtered, p)
                end
            end
            results = filtered
        end

        return results
    end
    
    local searchLower = filters.search and filters.search ~= "" and string.lower(filters.search)
    local owned, total = 0, 0

    for petId, def in pairs(definitions) do
        if not ShouldSuppressPetDefinition(petId, def) then
            local normalizedPetId = _num(petId) or _num(def and (def.itemId or def.item_id)) or petId
            local collData = self:GetCollectionEntryForPet(normalizedPetId, def)
            local collected
            if self:GetPetDefinition(normalizedPetId) == def then
                collected = collData ~= nil or self:_IsPetKnownToClient(normalizedPetId, def)
            else
                collected = self:IsPetCollected(normalizedPetId)
            end

            total = total + 1
            if collected then
                owned = owned + 1
            end

            local include = true
            
            -- Collected filter
            if filters.collected ~= nil then
                if filters.collected and not collected then include = false end
                if not filters.collected and collected then include = false end
            end
            
            -- Rarity filter
            if filters.rarity and def.rarity ~= filters.rarity then
                include = false
            end
            
            -- Favorites only
            if filters.favoritesOnly and (not collData or not collData.is_favorite) then
                include = false
            end
            
            -- Search filter
            if searchLower then
                local nameLower = string.lower(def.name or "")
                if not string.find(nameLower, searchLower, 1, true) then
                    include = false
                end
            end
            
            -- Source filter
            if filters.source and filters.source ~= "" then
                local sourceText = DC:FormatSource(def.source)
                if sourceText ~= filters.source then
                    include = false
                end
            end
            
            if include then
                table.insert(results, {
                    id = normalizedPetId,
                    name = def.name,
                    icon = def.icon,
                    rarity = def.rarity,
                    source = def.source,
                    collected = collected,
                    is_favorite = collData and collData.is_favorite,
                    times_used = collData and collData.times_used or 0,
                    definition = def,
                })
            end
        end
    end
    
    -- DC:Debug("GetFilteredPets: results count = " .. #results)
    if total == 0 then
        return results
    end
    return results, owned, total
end

-- ============================================================================
-- PET ACTIONS
-- ============================================================================

function PetModule:SummonPet(petId)
    if not petId then
        DC:Print(L["ERR_NO_PET"] or "No pet specified")
        return
    end
    
    if not self:IsPetCollected(petId) then
        DC:Print(L["ERR_NOT_OWNED"])
        return
    end

    -- Prefer client-side summoning on 3.3.5a: the server handler may not support PET use.
    local def = self:GetPetDefinition(petId) or {}
    local spellId = def.spellId or def.spell_id
    local creatureId = def.creatureId or def.creature_id

    if spellId or creatureId then
        local num = GetNumCompanions("CRITTER")
        for i = 1, num do
            local cID, _, sID = GetCompanionInfo("CRITTER", i)
            if (spellId and sID == spellId) or (creatureId and cID == creatureId) then
                CallCompanion("CRITTER", i)
                return
            end
        end
    end

    -- Fallback: try the server request path.
    if DC and DC.RequestSummonPet then
        DC:RequestSummonPet(petId, false)
    end
end

function PetModule:SummonRandomPet()
    local num = GetNumCompanions and GetNumCompanions("CRITTER") or 0
    if num and num > 0 and CallCompanion then
        local idx = (DC and type(DC.Rand) == "function") and DC:Rand(num) or 1
        CallCompanion("CRITTER", idx)
        return
    end

    if DC and DC.RequestSummonPet then
        DC:RequestSummonPet(nil, true)
    end
end

function PetModule:SummonRandomFavoritePet()
    local favorites = self:GetFilteredPets({ favoritesOnly = true })
    
    if #favorites == 0 then
        DC:Print(L["ERR_NO_FAVORITES"])
        return
    end
    
    local idx = (DC and type(DC.Rand) == "function") and DC:Rand(#favorites) or 1
    local pet = favorites[idx]
    self:SummonPet(pet.id)
end

function PetModule:DismissPet()
    -- Dismiss current companion
    DismissCompanion("CRITTER")
end

-- ============================================================================
-- FAVORITES
-- ============================================================================

-- petId is the collection key (the teaching item): the server looks favourites up by it, not by the spell.
function PetModule:ToggleFavorite(petId)
    DC:RequestToggleFavorite("pets", _num(petId) or petId)
end

function PetModule:GetFavorites()
    return self:GetFilteredPets({ favoritesOnly = true })
end

-- ============================================================================
-- STATISTICS
-- ============================================================================

function PetModule:GetStats()
    local owned = 0
    local total = 0
    local byRarity = {}
    
    local definitions = self:GetPetDefinitions()
    local collection = self:GetPets()
    
    for petId, def in pairs(definitions) do
        if not ShouldSuppressPetDefinition(petId, def) then
            local rarity = def.rarity or 1
            local perRarity = byRarity[rarity]
            if not perRarity then
                perRarity = { owned = 0, total = 0 }
                byRarity[rarity] = perRarity
            end

            total = total + 1
            perRarity.total = perRarity.total + 1
            if self:IsPetCollected(petId) then
                owned = owned + 1
                perRarity.owned = perRarity.owned + 1
            end
        end
    end

    -- If we have no definitions yet, fall back to the size of the collection so
    -- UI counters don't misleadingly show 0/0 even though pets are collected.
    if total == 0 and collection then
        for _ in pairs(collection) do
            owned = owned + 1
        end
        total = owned
    end
    
    return {
        owned = owned,
        total = total,
        percentage = total > 0 and math.floor((owned / total) * 100) or 0,
        byRarity = byRarity,
    }
end

-- ============================================================================
-- CLIENT PET DETECTION
-- ============================================================================

function PetModule:ScanKnownPets()
    local knownPets = {}
    local knownByCreature = {}
    local knownBySpell = {}
    
    local numPets = GetNumCompanions("CRITTER")
    for i = 1, numPets do
        local creatureID, creatureName, spellID, icon, active = GetCompanionInfo("CRITTER", i)
        if creatureID then
            knownPets[creatureID] = {
                name = creatureName,
                icon = icon,
                spellId = spellID,
                creatureId = creatureID,
            }
            knownByCreature[creatureID] = true
            if spellID then
                knownBySpell[spellID] = true
            end
        end
    end

    self._knownPetsByCreatureId = knownByCreature
    self._knownPetsBySpellId = knownBySpell
    
    return knownPets
end

-- When the server has no pet definitions table (or returns an empty set),
-- fall back to the client spellbook companion list so the Pets tab isn't empty.
function PetModule:SeedFromClientKnownPets()
    local pets = self:ScanKnownPets()
    if not pets or next(pets) == nil then
        return false
    end

    DC.definitions.pets = DC.definitions.pets or {}
    DC.collections.pets = DC.collections.pets or {}

    local changed = false

    -- If server definitions are keyed by teaching itemId, prefer marking collected using that key.
    if self:UsesItemIdKeys() then
        for petId, def in pairs(DC.definitions.pets) do
            local creatureId = def and (def.creatureId or def.creature_id)
            local spellId = def and (def.spellId or def.spell_id)
            local known = false

            if creatureId and self._knownPetsByCreatureId and self._knownPetsByCreatureId[creatureId] then
                known = true
            elseif spellId and self._knownPetsBySpellId and self._knownPetsBySpellId[spellId] then
                known = true
            else
                -- Many servers only provide itemId/name/icon; resolve spellId from the teaching item.
                local resolvedSpellId = self:_ResolveSpellIdForDef(def)
                if resolvedSpellId and self._knownPetsBySpellId and self._knownPetsBySpellId[resolvedSpellId] then
                    known = true
                end
            end

            if known and not DC.collections.pets[petId] then
                DC.collections.pets[petId] = { owned = true }
                changed = true
            end
        end
    else
        -- Legacy fallback: seed by creatureId.
        for creatureId, data in pairs(pets) do
            if creatureId then
                if not DC.definitions.pets[creatureId] then
                    DC.definitions.pets[creatureId] = {
                        name = data.name,
                        icon = data.icon,
                        creatureId = data.creatureId,
                        spellId = data.spellId,
                    }
                    changed = true
                end
                if not DC.collections.pets[creatureId] then
                    DC.collections.pets[creatureId] = { owned = true }
                    changed = true
                end
            end
        end
    end

    if changed then
        if DC.stats and DC.stats.pets then
            if type(DC.CountDefinitions) == "function" then
                DC.stats.pets.total = DC:CountDefinitions("pets")
            end
            if type(DC.CountCollection) == "function" then
                DC.stats.pets.owned = DC:CountCollection("pets")
            end
        end
        if type(DC.SaveCache) == "function" then
            DC:SaveCache()
        end
    end

    return changed
end

-- Optional broad fallback: seed companion definitions from a configured list of
-- companion *item IDs* (WotLK Misc -> Companions). This is useful when:
-- - server pet definitions are missing
-- - the character has 0 learned companions
--
-- This does NOT attempt to guess creature display IDs; instead it resolves the
-- teaching spell via GetItemSpell(itemId) when possible.
function PetModule:SeedFromCompanionItemSeeds()
    local seedList = (DCCollectionDB and DCCollectionDB.companionItemSeeds) or DC.COMPANION_ITEM_SEEDS
    if type(seedList) ~= "table" or #seedList == 0 then
        return false
    end

    DC.definitions.pets = DC.definitions.pets or {}
    DC.collections.pets = DC.collections.pets or {}

    local changed = false

    for _, itemId in ipairs(seedList) do
        itemId = tonumber(itemId)
        if itemId then
            if not DC.definitions.pets[itemId] then
                local name, _, quality, _, reqLevel, class, subclass, _, _, texture = GetItemInfo(itemId)
                local spellName, spellId = nil, nil
                if type(GetItemSpell) == "function" then
                    spellName, spellId = GetItemSpell(itemId)
                end

                DC.definitions.pets[itemId] = {
                    itemId = itemId,
                    name = name or spellName or ("Item " .. tostring(itemId)),
                    icon = texture or "Interface\\Icons\\INV_Box_PetCarrier_01",
                    rarity = quality,
                    spellId = spellId,
                    source = "seed",
                }
                changed = true
            end

            -- If the player already knows the companion (by spellId), mark it owned.
            local def = DC.definitions.pets[itemId]
            local spellId = def and (def.spellId or def.spell_id)
            if spellId and self._knownPetsBySpellId and self._knownPetsBySpellId[spellId] and not DC.collections.pets[itemId] then
                DC.collections.pets[itemId] = { owned = true }
                changed = true
            end
        end
    end

    if changed then
        if DC.stats and DC.stats.pets then
            if type(DC.CountDefinitions) == "function" then
                DC.stats.pets.total = DC:CountDefinitions("pets")
            end
            if type(DC.CountCollection) == "function" then
                DC.stats.pets.owned = DC:CountCollection("pets")
            end
        end
        if type(DC.SaveCache) == "function" then
            DC:SaveCache()
        end
    end

    return changed
end

-- ============================================================================
-- INTEGRATION
-- ============================================================================

function PetModule:OnPetLearned(spellId)
    -- In the current schema, pets are keyed by teaching itemId on the server.
    -- Avoid inserting creatureId-keyed entries client-side; just request a resync.
    if self:UsesItemIdKeys() then
        if DC and DC.RequestDefinitions then
            DC:RequestDefinitions("pets")
        end
        if DC and DC.RequestCollection then
            DC:RequestCollection("pets")
        end
        return
    end

    -- Legacy fallback: keep old behavior when definitions are keyed by creatureId.
    local creatureId = nil
    if spellId then
        for i = 1, GetNumCompanions("CRITTER") do
            local cID, _, sID = GetCompanionInfo("CRITTER", i)
            if sID == spellId then
                creatureId = cID
                break
            end
        end
    end
    creatureId = creatureId or spellId

    if creatureId and not DC.collections.pets[creatureId] then
        DC.collections.pets[creatureId] = { obtained_date = time(), is_favorite = false, times_used = 0 }
        DC:Debug("Pet learned (legacy): " .. tostring(creatureId))
        if not DC.definitions.pets[creatureId] and DC and DC.RequestDefinitions then
            DC:RequestDefinitions("pets")
        end
    end
end

local eventFrame = CreateFrame("Frame")
eventFrame:RegisterEvent("COMPANION_LEARNED")
eventFrame:SetScript("OnEvent", function(self, event, ...)
    if event == "COMPANION_LEARNED" then
        PetModule:RefreshKnownPetsCache()
        local spellId = ...
        PetModule:OnPetLearned(spellId)
    end
end)
