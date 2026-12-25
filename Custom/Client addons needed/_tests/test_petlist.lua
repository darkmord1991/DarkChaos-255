-- The companion list of DC-Collection (Modules/PetModule.lua, UI/PetJournalFrame.lua).
--
-- The journal builds its list and its "owned / total" text in one walk over all
-- definitions. This suite compares that walk with the plain answer, one question
-- per pet, over made-up collections with every kind of key the server may send.

local ROOT = [[K:\Dark-Chaos\DarkChaos-255-Master\Custom\Client addons needed\]]
local MODULE = arg and arg[1] or ROOT .. [[DC-Collection\Modules\PetModule.lua]]
local JOURNAL = arg and arg[2] or ROOT .. [[DC-Collection\UI\PetJournalFrame.lua]]

dofile("wowsim.lua")

local pass, fail = 0, 0
local function ok(c, m)
    if c then pass = pass + 1; print("  PASS " .. m)
    else fail = fail + 1; print("  FAIL " .. m) end
end

local companions = {}
_G.GetNumCompanions = function() return #companions end
_G.GetCompanionInfo = function(_, i) local c = companions[i]; return c.creature, c.name, c.spell, "icon" end
_G.GetItemInfo = function(id) if id % 7 ~= 0 then return "Item " .. id end end
_G.GetItemSpell = function(id) if id % 7 ~= 0 and id % 3 == 0 then return "Spell", id + 500000 end end
_G.SlashCmdList = _G.SlashCmdList or {}

local filterText, showOwned, showMissing = "", true, true
local function check(value) return { GetChecked = value } end
_G.DCCollection = {
    L = setmetatable({}, { __index = function(_, k) return k end }),
    Debug = function() end, Print = function() end,
    FormatSource = function(_, s) return s end,
    definitions = {}, collections = {},
    MainFrame = { FilterBar = {
        searchBox = { GetText = function() return filterText end },
        collectedCheck = check(function() return showOwned end),
        notCollectedCheck = check(function() return showMissing end),
    } },
}
local DC = _G.DCCollection
dofile(MODULE)
dofile(JOURNAL)
local PM, PJ = DC.PetModule, DC.PetJournal

local seed = 1
local function rnd(n) seed = (seed * 16807) % 2147483647; return seed % n + 1 end

local function build(count)
    local defs, coll = {}, {}
    companions = {}
    for i = 1, count do
        local id = 10000 + rnd(count * 4)
        local def = { name = rnd(20) > 1 and ("Pet " .. string.char(96 + rnd(26)) .. rnd(count)) or nil,
                      rarity = rnd(6) - 1, source = "Vendor" }
        local kind = rnd(4)
        if kind == 1 then def.itemId = id
        elseif kind == 2 then def.itemId, def.spellId = id, id + 500000
        elseif kind == 3 then def.creature_id = id + 900000
        else def.item_id, def.creatureId = id, id + 900000 end
        if rnd(40) == 1 then def.name = "NPC Equip " .. i end
        local key = rnd(5) == 1 and tostring(id) or id
        if defs[id] == nil and defs[tostring(id)] == nil then
            defs[key] = def
            local own = rnd(6)
            local entry = { is_favorite = rnd(5) == 1 or nil, times_used = rnd(9) }
            if own == 1 then coll[id] = entry
            elseif own == 2 then coll[tostring(id)] = entry
            elseif own == 3 and kind == 3 then coll[id + 900000] = entry
            elseif own == 4 then companions[#companions + 1] = { creature = id + 900000, spell = id + 500000, name = "x" } end
        end
    end
    if rnd(3) == 1 then defs[13342] = { name = "suppressed", itemId = 13342 } end
    DC.definitions.pets, DC.collections.pets = defs, coll
    PM:RefreshKnownPetsCache()
end

-- One question per pet, nothing shared between them.
local function plain()
    local list, owned, total, rarity = {}, 0, 0, {}
    for key, def in pairs(DC.definitions.pets) do
        if tonumber(key) ~= 13342 and not (def.name or ""):find("^NPC Equip ") then
            local id = tonumber(key)
            local have, entry = PM:IsPetCollected(id), PM:GetCollectionEntryForPet(id, def)
            local r = rarity[def.rarity] or { owned = 0, total = 0 }
            rarity[def.rarity] = r
            total, r.total = total + 1, r.total + 1
            if have then owned, r.owned = owned + 1, r.owned + 1 end
            local named = filterText == "" or (def.name or ""):lower():find(filterText:lower(), 1, true)
            if named and ((have and showOwned) or (not have and showMissing) or showOwned == showMissing) then
                list[#list + 1] = { id = id, name = def.name or "", collected = have, definition = def,
                                    is_favorite = entry and entry.is_favorite, times_used = entry and entry.times_used or 0 }
            end
        end
    end
    return list, owned, total, rarity
end

local function rank(p) return (p.is_favorite and 0 or 2) + (p.collected and 0 or 1) end

local statsText
local wrongList, wrongOrder, wrongText, wrongStats, pets = 0, 0, 0, 0, 0
local texts, checks = { "", "", "pet a", "PET", "nothing like it" }, { { true, true }, { true, false }, { false, true }, { false, false } }
PJ.frame = { IsShown = function() return false end, listFrame = { statsText = { SetText = function(_, t) statsText = t end } } }
for round = 1, 400 do
    build(rnd(120))
    filterText = texts[rnd(#texts)]
    local c = checks[rnd(#checks)]
    showOwned, showMissing = c[1], c[2]
    local list, owned, total, rarity = plain()
    PJ:UpdatePetList()
    local got, byId = PJ.filteredPets, {}
    for _, p in ipairs(got) do byId[p.id] = p end
    local same = #got == #list
    for _, want in ipairs(list) do
        local p = byId[want.id]
        same = same and p ~= nil and (p.name or "") == want.name and p.collected == want.collected
            and p.is_favorite == want.is_favorite and p.times_used == want.times_used and p.definition == want.definition
    end
    if not same then wrongList = wrongList + 1 end
    pets = pets + #got
    for i = 2, #got do
        local a, b = got[i - 1], got[i]
        if rank(a) > rank(b) or (rank(a) == rank(b) and (a.name or "") > (b.name or "")) then wrongOrder = wrongOrder + 1 end
    end
    if statsText ~= owned .. " / " .. total then wrongText = wrongText + 1 end
    local s = PM:GetStats()
    local good = s.owned == owned and s.total == total
    for k, r in pairs(rarity) do good = good and s.byRarity[k].owned == r.owned and s.byRarity[k].total == r.total end
    if not good then wrongStats = wrongStats + 1 end
end
ok(pets > 5000, "the made-up collections are big enough to mean something (" .. pets .. " pets listed)")
ok(wrongList == 0, "the list holds the same pets with the same answers (" .. wrongList .. " of 400 differ)")
ok(wrongOrder == 0, "favorites, then collected, then by name (" .. wrongOrder .. " out of place)")
ok(wrongText == 0, "the count under the list is the plain count (" .. wrongText .. " of 400 differ)")
ok(wrongStats == 0, "GetStats gives the plain count, per rarity too (" .. wrongStats .. " of 400 differ)")

-- Before the definitions arrive, the collection alone makes the list and the count.
filterText, showOwned, showMissing = "", true, true
DC.definitions.pets, DC.collections.pets = {}, { [5] = { is_favorite = true }, [6] = {}, [8] = {} }
PJ:UpdatePetList()
ok(#PJ.filteredPets == 3 and PJ.filteredPets[1].id == 5 and statsText == "3 / 3", "without definitions the owned pets are listed")
DC.collections.pets = {}
PJ:UpdatePetList()
ok(#PJ.filteredPets == 0 and statsText == "0 / 0", "with nothing at all the list is empty")

print(string.format("RESULT: %d passed, %d failed", pass, fail))
if fail > 0 then os.exit(1) end
