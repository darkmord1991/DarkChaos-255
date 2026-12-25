-- DC-Journal's data functions (Custom_EncounterJournal.lua) on the real journal data: lists by index, loot,
-- search, chat links, boss models. The frames are stand-ins; the window itself is not built here.
--
-- Run from this directory:  lua test_journal.lua
dofile("wowsim.lua")
local ROOT = os.getenv("DC_JOURNAL_ROOT") or [[K:\Dark-Chaos\DarkChaos-255-Master\Custom\Client addons needed\]]
local MAIN = os.getenv("DC_JOURNAL_MAIN") -- another version of Custom_EncounterJournal.lua (comparison runs)
local pass, fail = 0, 0
local function ok(c, m) if c then pass = pass + 1; print("  PASS " .. m) else fail = fail + 1; print("  FAIL " .. m) end end

unpack = unpack or table.unpack
math.pow = math.pow or function(a, b) return a ^ b end
table.getn = table.getn or function(t) return #t end
strlen, tinsert, tremove = string.len, table.insert, table.remove
format, strupper, strlower, gsub = string.format, string.upper, string.lower, string.gsub
floor, ceil, mod = math.floor, math.ceil, math.fmod

local now = 100
GetTime = function() return now end
UnitFactionGroup = function() return "Alliance", "Alliance" end
UnitClass = function() return "Warrior", "WARRIOR", 1 end
UnitLevel = function() return 160 end
GetSpellInfo = function(id) return "Spell " .. tostring(id), "", "Interface\\Icons\\Temp" end
GetRealmName = function() return "Test" end
WorldMapFrame = { IsShown = function() return false end }
GetLocale = function() return "enUS" end
GetCurrentMapAreaID, GetCurrentMapDungeonLevel = function() return 0 end, function() return 0 end
wipe = function(t) for k in pairs(t) do t[k] = nil end return t end
UIPanelWindows, StaticPopupDialogs, SlashCmdList = {}, {}, {}
HOURS_MINUTES_SECONDS, MINUTES_SECONDS = "%d:%.2d:%.2d", "%.2d:%.2d" -- GlobalStrings.lua
INVTYPE_HEAD = "Head"
bit = bit or { band = function(a, b) return a & b end, bor = function(a, b, ...) local r = a | (b or 0) for _, v in ipairs({ ... }) do r = r | v end return r end,
	lshift = function(a, b) return a << b end, rshift = function(a, b) return a >> b end, bnot = function(a) return ~a end, bxor = function(a, b) return a ~ b end }
setglobal = function(name, value) _G[name] = value end
getglobal = function(name) return _G[name] end

local function Load(path)
	local file = assert(io.open(path, "rb"))
	local source = file:read("a")
	file:close()
	-- 5.1 accepts "\|" and "\$", 5.4 does not.
	source = source:gsub("^\239\187\191", ""):gsub("\\|", "|"):gsub("\\%$", "$")
	return assert(load(source, "@" .. path))()
end

local SHARED, FRAMEXML = ROOT .. [[DC-Journal\Interface\SharedXML\]], ROOT .. [[DC-Journal\Interface\FrameXML\]]
for _, name in ipairs({
	"AtlasStorage", [[Extensions\math]], [[Extensions\string]], [[Extensions\table]], [[Extensions\enum]],
	"SharedStrings", "EJ_CompatEarly", "MixIn", "Util",
	[[Utils\C_CreatureInfo]], "SharedConstants", "EJ_CompatLate",
}) do
	Load(SHARED .. name .. ".lua")
end
ok(SecondsToClock(3700) == "1:01:40" and SecondsToClock(100) == "01:40", "3,700 seconds read 1:01:40 (" .. SecondsToClock(3700) .. ")")

Load(FRAMEXML .. "EncounterJournal_Strings.lua")
Load(FRAMEXML .. "EncounterJournal_OfflineStubs.lua")

-- Items: "known" ones the client has cached; the rest needs DC-JournalData.
local asked, itemKnown = 0, function(id) return id % 7 ~= 0 end
function EJ_GetItemInfo(id)
	asked = asked + 1
	id = tonumber(id)
	if not id or not itemKnown(id) then return nil end
	return "Item " .. id, "|cffffffff|Hitem:" .. id .. "|h[Item " .. id .. "]|h|r", 4, 100, 80, "Armor", "Plate", 1, "INVTYPE_HEAD", "icon", 1
end

Load(FRAMEXML .. [[Utils\C_Creature.lua]])
Load(MAIN or (FRAMEXML .. [[Custom_EncounterJournal\Custom_EncounterJournal.lua]]))
for _, name in ipairs({ "Custom_EncounterJournal_Data", "Custom_EncounterJournal_Loot_Data", "DarkChaos_Content" }) do
	Load(FRAMEXML .. [[Custom_EncounterJournal\]] .. name .. ".lua")
end

EncounterJournal = CreateFrame("Frame", "EncounterJournal")
EncounterJournal.playerFactionGroup = -2
EncounterJournal.encounterList = {}
MountJournal_UpdateScrollPos = function() end
EncounterJournal_UpdateDifficulty = function() end
EncounterJournal.encounter = { info = { lootScroll = {} } }

if MAIN then return end

for _, container in pairs(JOURNALENCOUNTER) do
	for _, data in pairs(container) do JOURNALENCOUNTER_BY_ENCOUNTER[data[1]] = data end
end

print("lists by index")
local instances = {}
for tier = 1, EJ_GetNumTiers() do
	EJ_SelectTier(tier)
	for _, raid in ipairs({ false, true }) do
		local index = 1
		local id = EJ_GetInstanceByIndex(index, raid)
		while id do
			instances[#instances + 1] = id
			index = index + 1
			id = EJ_GetInstanceByIndex(index, raid)
		end
	end
	now = now + 0.02
end
ok(#instances > 50, ("the tiers list %d dungeons and raids"):format(#instances))
do
	local calls, realPairs = 0, pairs
	pairs = function(t) if t == JOURNALINSTANCE then calls = calls + 1 end return realPairs(t) end
	now = now + 1
	for index = 1, 10 do EJ_GetInstanceByIndex(index, false) end
	ok(calls == 1, "a loop over the index builds the list once")
	now = now + 1
	EJ_GetInstanceByIndex(1, false)
	ok(calls == 2, "the next frame builds it again")
	pairs = realPairs
end

print("loot")
local lootEncounter
for id, rows in pairs(JOURNALENCOUNTERITEM) do
	if JOURNALENCOUNTER_BY_ENCOUNTER[id] and JOURNALENCOUNTER_BY_ENCOUNTER[id][10] == -1 then
		local late, plain = 0, 0
		for _, row in ipairs(rows) do
			if row[1] % 7 == 0 then late = late + 1 else plain = plain + 1 end
		end
		if late > 0 and plain > 3 and (not lootEncounter or id < lootEncounter) then lootEncounter = id end
	end
end
EncounterJournal.encounterID = lootEncounter
EncounterJournal.instanceID = JOURNALENCOUNTER_BY_ENCOUNTER[lootEncounter][9]
EJ_SetDifficulty(1)
now = now + 1
local before = EJ_GetNumLoot()
local _, _, name, _, slot = EJ_GetLootInfoByIndex(1)
ok(before > 0 and name and slot == INVTYPE_HEAD, "rows named by the loot list have a slot (" .. tostring(slot) .. ")")
local count = asked
for index = 1, before do EJ_GetLootInfoByIndex(index) end
ok(asked == count, "reading the rows does not build the list again")
itemKnown = function() return true end
now = now + 1
ok(EJ_GetNumLoot() > before, "items that arrive later join the list")
count = asked
now = now + 1
EJ_GetNumLoot()
ok(asked == count, "a complete list is kept")
EJ_InvalidateLootData()
JOURNALENCOUNTERITEM[lootEncounter][1].name = nil
EJ_GetNumLoot()
ok(asked == count + 1, "EJ_InvalidateLootData makes the next reader build it again")
EncounterJournal.encounterID = nil

local STYPE_ENCOUNTER, STYPE_CREATURE = 1, 2 -- file-local constants there
print("search")
count = asked
EJ_SetSearch("rAgNaRoS")
ok(asked > count, "the first search reads the items")
local found = {}
for index = 1, EJ_GetNumSearchResults() do
	local id, stype, _, instanceID, encounterID, link = EJ_GetSearchResult(index)
	found[stype] = (found[stype] or 0) + 1
	if stype == STYPE_ENCOUNTER then
		ok(EJ_GetEncounterInfo(id):upper():find("RAGNAROS", 1, true) and instanceID and link == nil, "a boss is found, without a spell link")
	end
end
ok((found[STYPE_ENCOUNTER] or 0) >= 1 and (found[STYPE_CREATURE] or 0) >= 1, "bosses and creatures are found")
count = asked
EJ_SetSearch("item 1")
ok(EJ_GetNumSearchResults() > 0 and asked == count, "the next search does not read them again")

print("links")
local opened
EncounterJournal_OpenJournal = function(...) opened = { ... } end
local encounterName, _, encounterID, _, link = EJ_GetEncounterInfo(lootEncounter)
ok(link and link:find("|Hdc:journal:1:" .. encounterID .. ":", 1, true), "a boss link uses the dc: link type (" .. tostring(link):gsub("|", "!") .. ")")
local payload = link:match("|H(.-)|h")
ok(EncounterJournal_OpenJournalLink(payload) and opened[2] == JOURNALENCOUNTER_BY_ENCOUNTER[encounterID][9] and opened[3] == encounterID, "clicking it opens the boss")
opened = nil
for _, bad in ipairs({ "dc:journal:0:999999:1", "dc:journal:1:999999:1", "dc:journal:2:99999999:1", "dc:journal:7:1:1", "dc:journal:1", "dc:journal:x:y:z" }) do
	EncounterJournal_OpenJournalLink(bad)
end
ok(opened == nil, "a link to something the journal does not have opens nothing")
ok(EncounterJournal_OpenJournalLink("dc:journal:0:" .. instances[1] .. ":99") and opened[1] == nil, "an unknown difficulty falls back to the default")

print("models")
local calls = {}
local model = { ClearModel = function() end, SetCreature = function(_, id) calls[#calls + 1] = "creature " .. id end }
SetCreatureDisplay = function(_, id) calls[#calls + 1] = "display " .. id return true end
EJ_SetCreatureModel(model, 644, 14403)
ok(calls[1] == "display 14403" and #calls == 1, "a boss model is shown by its display id")
calls = {}
model.SetDisplayInfo = function(_, id) calls[#calls + 1] = "dressed " .. id return id == 14403 or nil end
EJ_SetCreatureModel(model, 644, 14403)
ok(calls[1] == "dressed 14403" and #calls == 1, "a client with SetDisplayInfo uses that: it dresses an NPC of a player race")
calls = {}
EJ_SetCreatureModel(model, 644, 77)
ok(calls[2] == "display 77" and #calls == 2, "and when it does not know the display, the DLL function")
local fitted
model.SetDisplayInfo = function(_, _, fit) fitted = fit return true end
DCJournal_FittedModels = { [34812] = true }
EJ_SetCreatureModel(model, 1, 34812)
ok(fitted == true, "a creature its own camera cuts off is fitted to the page")
EJ_SetCreatureModel(model, 1, 14403)
ok(not fitted, "all others keep their own camera")
DCJournal_FittedModels, model.SetDisplayInfo = nil, nil
SetCreatureDisplay = nil
calls = {}
EJ_SetCreatureModel(model, 644, 14403)
ok(calls[1] == "creature 644", "without the DLL function by its creature entry, never by the display id")
calls = {}
ok(C_Creature:ShowDisplay(model, 14403) == false and #calls == 0, "with neither, nothing is shown")

print(("RESULT: %d passed, %d failed"):format(pass, fail))
os.exit(fail == 0 and 0 or 1)
