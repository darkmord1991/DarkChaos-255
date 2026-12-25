-- DC-Journal's levelling brackets (DarkChaos_Brackets.lua) and generated pages (DarkChaos_Instances.lua) on the
-- real journal data: which bracket a level opens, what each one lists and in which order, that every page hangs
-- together (bosses, ability tree, loot, art), the difficulty texts and "where am I" for equal names.
--
-- Run from this directory:  lua test_journalbrackets.lua
dofile("wowsim.lua")
local ROOT = os.getenv("DC_JOURNAL_ROOT") or [[K:\Dark-Chaos\DarkChaos-255-Master\Custom\Client addons needed\]]
local ART = os.getenv("DC_JOURNAL_ART") or [[K:\Dark-Chaos\DarkChaos-255-Master\Custom\Client patches needed\]]
local pass, fail = 0, 0
local function ok(c, m) if c then pass = pass + 1; print("  PASS " .. m) else fail = fail + 1; print("  FAIL " .. m) end end
local function none(list, m) ok(#list == 0, #list == 0 and m or (m .. " -- NOT: " .. table.concat(list, "; ", 1, math.min(#list, 6)) .. " (" .. #list .. ")")) end

unpack = unpack or table.unpack
math.pow = math.pow or function(a, b) return a ^ b end
table.getn = table.getn or function(t) return #t end
strlen, tinsert, tremove = string.len, table.insert, table.remove
format, strupper, strlower, gsub = string.format, string.upper, string.lower, string.gsub
floor, ceil, mod = math.floor, math.ceil, math.fmod

local now, playerLevel = 100, 200
GetTime = function() return now end
UnitFactionGroup = function() return "Alliance", "Alliance" end
UnitClass = function() return "Warrior", "WARRIOR", 1 end
UnitLevel = function() return playerLevel end
GetSpellInfo = function(id) return "Spell " .. tostring(id), "", "Interface\\Icons\\Temp" end
GetRealmName = function() return "Test" end
WorldMapFrame = { IsShown = function() return false end }
GetLocale = function() return "enUS" end
local mapArea = 0
GetCurrentMapAreaID, GetCurrentMapDungeonLevel = function() return mapArea end, function() return 0 end
wipe = function(t) for k in pairs(t) do t[k] = nil end return t end
strsplit = function(sep, text)
	local parts = {}
	for part in (text .. sep):gmatch("(.-)" .. sep) do parts[#parts + 1] = part end
	return unpack(parts)
end
UIPanelWindows, StaticPopupDialogs, SlashCmdList = {}, {}, {}
HOURS_MINUTES_SECONDS, MINUTES_SECONDS = "%d:%.2d:%.2d", "%.2d:%.2d"
INVTYPE_HEAD = "Head"
bit = bit or { band = function(a, b) return a & b end, bor = function(a, b, ...) local r = a | (b or 0) for _, v in ipairs({ ... }) do r = r | v end return r end,
	lshift = function(a, b) return a << b end, rshift = function(a, b) return a >> b end, bnot = function(a) return ~a end, bxor = function(a, b) return a ~ b end }
setglobal = function(name, value) _G[name] = value end
getglobal = function(name) return _G[name] end

local function Load(path)
	local file = assert(io.open(path, "rb"))
	local source = file:read("a")
	file:close()
	source = source:gsub("^\239\187\191", ""):gsub("\\|", "|"):gsub("\\%$", "$") -- 5.1 accepts "\|" and "\$", 5.4 does not
	return assert(load(source, "@" .. path))()
end

local SHARED, FRAMEXML = ROOT .. [[DC-Journal\Interface\SharedXML\]], ROOT .. [[DC-Journal\Interface\FrameXML\]]
local JOURNAL = FRAMEXML .. [[Custom_EncounterJournal\]]
for _, name in ipairs({
	"AtlasStorage", [[Extensions\math]], [[Extensions\string]], [[Extensions\table]], [[Extensions\enum]],
	"SharedStrings", "EJ_CompatEarly", "MixIn", "Util",
	[[Utils\C_CreatureInfo]], "SharedConstants", "EJ_CompatLate",
}) do
	Load(SHARED .. name .. ".lua")
end
Load(FRAMEXML .. "EncounterJournal_Strings.lua")
Load(FRAMEXML .. "EncounterJournal_OfflineStubs.lua")
function EJ_GetItemInfo(id) return "Item " .. id, "link", 4, 100, 80, "Armor", "Plate", 1, "INVTYPE_HEAD", "icon", 1 end
Load(FRAMEXML .. [[Utils\C_Creature.lua]])

-- The files in the order of the XML, up to the frames.
local order, files = {}, {}
do
	local file = assert(io.open(JOURNAL .. "Custom_EncounterJournal.xml", "rb"))
	local xml = file:read("a")
	file:close()
	for name in xml:gmatch('<Script file="([^"]+)"') do order[name] = #files + 1; files[#files + 1] = name end
end
ok(order["DarkChaos_Content.lua"] < order["DarkChaos_Instances.lua"] and order["DarkChaos_Instances.lua"] < order["DarkChaos_Brackets.lua"]
	and order["DarkChaos_Brackets.lua"] < order["DarkChaos_MythicPlus.lua"], "the XML loads content, generated pages, brackets, then the wrappers")

EncounterJournal = CreateFrame("Frame", "EncounterJournal")
EncounterJournal.playerFactionGroup, EncounterJournal.encounterList = -2, {}
EncounterJournal.encounter = { info = { lootScroll = {} } }
Load(JOURNAL .. "Custom_EncounterJournal.lua")
Load(JOURNAL .. "Custom_EncounterJournal_Data.lua")
Load(JOURNAL .. "Custom_EncounterJournal_Loot_Data.lua")
Load(JOURNAL .. "DarkChaos_Content.lua")
local before = {}
for id in pairs(JOURNALINSTANCE) do before[id] = true end
Load(JOURNAL .. "DarkChaos_Instances.lua")
Load(JOURNAL .. "DarkChaos_Brackets.lua")
MountJournal_UpdateScrollPos, EncounterJournal_UpdateDifficulty = function() end, function() end

print("brackets")
local LEVELS = { 1, 60, 70, 80, 130, 160, 170, 190, 230 }
ok(EJ_GetNumTiers() == #LEVELS, "the drop-down has nine brackets")
do
	local wrong = {}
	for index, first in ipairs(LEVELS) do
		playerLevel = first
		if EJ_GetCurrentTier() ~= index then wrong[#wrong + 1] = "level " .. first end
		playerLevel = (LEVELS[index + 1] or 256) - 1
		if EJ_GetCurrentTier() ~= index then wrong[#wrong + 1] = "level " .. playerLevel end
		if not (EJ_GetTierInfo(index)):find("(" .. first .. "-", 1, true) then wrong[#wrong + 1] = EJ_GetTierInfo(index) end
	end
	none(wrong, "the journal opens on the bracket of the player's level")
	EJ_SelectTier(2)
	ok(EJ_GetCurrentTier() == 2, "the player's own choice stays")
	EJ_SelectTier(nil)
end

print("names")
do
	local wrong = {}
	for id, name in pairs({ [233] = "Razorfen Downs", [234] = "Razorfen Kraul", [260] = "The Slave Pens", [262] = "The Underbog", [757] = "Trial of the Crusader" }) do
		if JOURNALINSTANCE[id][1] ~= name then wrong[#wrong + 1] = JOURNALINSTANCE[id][1] .. " is " .. name end
	end
	none(wrong, "the five old dungeons that bore a neighbour's name have their own")
	-- The base data had shifted the names of some sixty old bosses by a few rows; their pictures are named rightly.
	local function plain(text) return (text:lower():gsub("^.*\\", ""):gsub("ui%-ej%-boss%-", ""):gsub("%.blp$", ""):gsub("[^a-z0-9]", "")) end
	-- Three have no art of their own and borrow a neighbour's; retail calls the Blind Hunter Groyat.
	local borrowed = { [11578] = true, [11581] = true, [1146] = true, [900] = true }
	for _, inst in ipairs({ 229, 230, 231, 232, 233, 234 }) do
		for _, boss in ipairs(JOURNALENCOUNTER[inst]) do
			for _, creature in pairs(JOURNALENCOUNTERCREATURE[boss[1]]) do
				local shown, picture = plain(creature[1]), plain(creature[4])
				if creature[6] == 0 and boss[2] ~= creature[1] then wrong[#wrong + 1] = boss[2] .. " / " .. creature[1] end
				if creature[6] == 0 and shown ~= picture and not borrowed[boss[1]] then wrong[#wrong + 1] = creature[1] .. " has the picture " .. picture end
			end
		end
	end
	none(wrong, "in the dungeons from Lower Blackrock Spire to Razorfen name and picture of a boss agree")
end

print("lists")
local listed, total, unranked, unsorted, outside = {}, 0, {}, {}, {}
local names = {}
local BY_DOOR = { [754] = true } -- Throne of the Four Winds: level 190, its door is in Uldum (160-170)
for tier = 1, EJ_GetNumTiers() do
	EJ_SelectTier(tier)
	names[tier] = {}
	for _, raid in ipairs({ false, true }) do
		local index, last = 1, 0
		local id, name, _, _, button, _, map = EJ_GetInstanceByIndex(index, raid)
		if not id then outside[#outside + 1] = ("%s has no %s"):format((EJ_GetTierInfo(tier)), raid and "raid" or "dungeon") end
		while id do
			listed[id], total = true, total + 1
			names[tier][#names[tier] + 1] = name
			local level = DCJournal.GetEntryLevel(id)
			if not level then unranked[#unranked + 1] = name .. " (" .. map .. ")" end
			if not raid then
				if (level or 0) < last then unsorted[#unsorted + 1] = name end
				last = level or 0
			end
			-- A raid closes its bracket, at the level where the next one starts.
			local first, after = LEVELS[tier], (LEVELS[tier + 1] or 256) + (raid and 1 or 0)
			if not before[id] and tier >= 4 and level and (level < first or level >= after) and not BY_DOOR[map] then
				outside[#outside + 1] = name .. " level " .. level
			end
			index = index + 1
			id, name, _, _, button, _, map = EJ_GetInstanceByIndex(index, raid)
		end
		now = now + 1
	end
end
EJ_SelectTier(nil)
ok(total > 110, ("the brackets list %d dungeons and raids"):format(total))
none(unranked, "each has an entry level from the server")
none(unsorted, "dungeons stand in the order of their entry level")
none(outside, "generated pages from level 80 on lie inside their bracket, and each bracket has dungeons and raids")
do
	local openWorld, lost = {}, {}
	for _, id in ipairs(DCJournal.openWorldInstances) do openWorld[id] = true end
	for id, data in pairs(JOURNALINSTANCE) do
		if not listed[id] and not openWorld[id] then lost[#lost + 1] = data[1] .. " " .. id end
	end
	none(lost, "no page is outside every list")
	local twice = {}
	for tier = 1, #names do
		local seen = {}
		for _, name in ipairs(names[tier]) do
			if seen[name] then twice[#twice + 1] = name end
			seen[name] = true
		end
	end
	none(twice, "no name twice in one bracket")
end
ok(names[8][#names[8]] == "Siege of Orgrimmar" and names[9][#names[9]] == "Antorus, the Burning Throne", "raids stand in the order they are played")
ok(JOURNALINSTANCE[757][1] == "Trial of the Crusader", "map 649 bears the raid's name")

print("pages")
local ids, broken, art, bosses = {}, {}, {}, 0
for id in pairs(JOURNALINSTANCE) do if not before[id] then ids[#ids + 1] = id end end
table.sort(ids)
ok(#ids == 50, #ids .. " generated pages")
local TEXTLESS = { [534] = true, [564] = true, [580] = true } -- retail has no text for these raids, and abilities for 564 only
local checked = {}
local function Art(path, where)
	if path == "" then return end
	if checked[path] == nil then
		local file = io.open(ART .. path .. ".blp", "rb")
		checked[path] = file ~= nil
		if file then file:close() end
	end
	if not checked[path] then art[#art + 1] = where .. ": " .. path end
end
local owned = {}
for id, section in pairs(JOURNALENCOUNTERSECTION) do
	if id >= 1000000 then owned[section[7]] = (owned[section[7]] or 0) + 1 end
end
for _, id in ipairs(ids) do
	local data = JOURNALINSTANCE[id]
	local function bad(what) broken[#broken + 1] = data[1] .. ": " .. what end
	if data[2] == "" and not TEXTLESS[data[7]] then bad("no text") end
	if data[3] == "" or data[5] == "" or data[6] == "" then bad("no picture") end
	Art(data[3], data[1]); Art(data[5], data[1]); Art(data[6], data[1])
	if #JOURNALENCOUNTER[id] == 0 then bad("no boss") end
	for place, boss in ipairs(JOURNALENCOUNTER[id]) do
		bosses = bosses + 1
		local bid, bname = boss[1], boss[2]
		if boss[9] ~= id or boss[12] ~= place then bad(bname .. " order") end
		if bit.band(boss[11], 12) ~= boss[11] then bad(bname .. " hidden by its flags") end
		if not JOURNALENCOUNTERITEM[bid] or #JOURNALENCOUNTERITEM[bid] == 0 then bad(bname .. " no loot") end
		for _, item in ipairs(JOURNALENCOUNTERITEM[bid] or {}) do
			if item[1] <= 0 or item[2] ~= bid then bad(bname .. " loot row") end
		end
		local models = JOURNALENCOUNTERCREATURE[bid]
		if not models then bad(bname .. " no model") end
		for _, model in ipairs(models or {}) do
			if model[3] == 0 then bad(bname .. " model of " .. model[1]) end
			Art(model[4], bname)
		end
		-- every section is reached exactly once from the first one
		local seen, count = {}, 0
		local function walk(section, parent)
			while section ~= 0 do
				local row = JOURNALENCOUNTERSECTION[section]
				if not row then bad(bname .. " leads to missing section " .. section) return end
				if seen[section] then bad(bname .. " section twice " .. section) return end
				seen[section], count = true, count + 1
				if row[7] ~= bid or row[10] ~= parent then bad(bname .. " section " .. section .. " belongs elsewhere") end
				if row[2] == "" then bad(bname .. " section without a name") end
				if row[9] ~= 0 then walk(row[9], section) end
				section = row[8]
			end
		end
		walk(boss[8], 0)
		if count ~= (owned[bid] or 0) then bad(bname .. " has sections nobody reaches") end
		if count == 0 and data[7] ~= 534 and data[7] ~= 580 then bad(bname .. " no abilities") end
	end
end
none(broken, bosses .. " bosses with order, models, loot and a whole ability tree")
none(art, "every picture they name is in the client patch folder")

print("difficulty texts")
local P = EncounterJournal_ParseDifficultyMacros
EJ_SetDifficulty(1)
ok(P("Deals $[1 100$]$[2 200$]$[4 40%$] damage") == "Deals 100 damage", "only the text of the chosen difficulty stays")
ok(P("Plain 5% text.") == "Plain 5% text.", "a text without macros is untouched")
ok(P("Hits.$[!3,4 \nOn Heroic, it (also) burns for 10%.$]") == "Hits.", "a heroic text is gone on normal, with its line")
EJ_SetDifficulty(4)
local heroic = P("Hits.$[!3,4 \nOn Heroic, it (also) burns for 10%.$]")
ok(heroic:find("^Hits%.\n|T.-|t|cffb70e0eOn Heroic, it %(also%) burns for 10%%%.|r$"), "on heroic it is a red line of its own")
ok(P("Deals $[1 100$]$[2 200$]$[4 40%$] damage") == "Deals 40% damage", "signs like % and ( do not stop it")
do
	local left = {}
	for id, section in pairs(JOURNALENCOUNTERSECTION) do
		if id >= 1000000 then
			for difficulty = 1, 4 do
				EJ_SetDifficulty(difficulty)
				local text = P(section[3])
				if text:gsub("%$bullet;", ""):find("$", 1, true) or text:find("\n\n\n") then left[#left + 1] = section[2] .. " " .. id end
			end
		end
	end
	none(left, "no page shows a macro on any difficulty")
	local coloured, open = 0, {}
	for id, section in pairs(JOURNALENCOUNTERSECTION) do
		if id >= 1000000 then
			local _, starts = section[3]:gsub("|cff", "")
			local _, ends = section[3]:gsub("|r", "")
			coloured = coloured + starts
			if starts ~= ends then open[#open + 1] = section[2] .. " " .. id end
		end
	end
	ok(coloured > 1000, coloured .. " names of spells stand out in the texts")
	none(open, "every colour ends")
end

print("text heights")
do
	local function Text() return { SetText = function(self, t) self.text = t end } end
	local parent = { Bullets = {}, BulletCache = {} }
	local made = {}
	local realCreateFrame = CreateFrame
	CreateFrame = function(kind, name, owner, template)
		if template ~= "EncounterOverviewBulletTemplate" then return realCreateFrame(kind, name, owner, template) end
		local bullet = realCreateFrame(kind, name, owner)
		bullet.Text = { SetText = function(self, t) self.text = t end, SetWidth = function() end }
		bullet.ClearAllPoints = function() end
		bullet.SetHeight = function(self, h) self.height = h end
		owner.Bullets[#owner.Bullets + 1] = bullet
		made[#made + 1] = bullet
		return bullet
	end
	-- a font string that is 12 high per line of 50 characters
	EncounterJournal.CreateFontString = function()
		local fs = { text = "" }
		fs.SetJustifyH, fs.SetAlpha, fs.SetPoint = function() end, function() end, function() end
		fs.SetWidth = function(self, w) self.width = w end
		fs.SetText = function(self, t) self.text = t end
		fs.GetStringHeight = function(self)
			local lines = 0
			for line in (self.text .. "\n"):gmatch("(.-)\n") do lines = lines + math.max(1, math.ceil(#line / 50)) end
			return self.text == "" and 0 or lines * 12
		end
		return fs
	end
	parent.GetObjectType = function() return "Frame" end
	local object = { Text = Text(), GetParent = function() return parent end, GetWidth = function() return 300 end, SetHeight = function(self, h) self.height = h end, GetHeight = function(self) return self.height end }
	local realClean = EncounterJournal_CleanBullets
	EncounterJournal_CleanBullets = function() end
	EncounterJournal_SetBullets(object, "one\n\ntwo\n\nthree", false)
	ok(object.height == 5 * 12 + 2, "a text with blank lines gets the height of its lines (" .. tostring(object.height) .. ")")
	EncounterJournal_SetBullets(object, "Head.\n$bullet;First.\n$bullet;Second.\n", false)
	ok(object.Text.text == "Head." and #made == 2 and made[1].Text.text == "First." and made[2].Text.text == "Second." and made[2].height == 14,
		"bullets carry no loose line ends")
	EncounterJournal_CleanBullets, CreateFrame = realClean, realCreateFrame
end

print("tiles")
do
	local shown = {}
	local range = { SetText = function(_, t) shown.text = t end, SetTextColor = function(_, r, g) shown.g = g end, Show = function() shown.visible = true end, Hide = function() shown.visible = false end }
	local function Tile(id) shown.text = nil; DCJournal.UpdateTile({ instanceID = id, range = range }) return shown.text end
	local function ByMap(map) for id, data in pairs(JOURNALINSTANCE) do if data[7] == map then return id end end end
	playerLevel = 200
	ok(Tile(ByMap(1712)) == "Level " .. DCJournal.entryLevels[1712][1] and shown.visible and shown.g < 0.5, "a raid above the player: " .. tostring(shown.text) .. ", in red")
	playerLevel = 255
	Tile(ByMap(1712))
	ok(shown.g > 0.5, "reached: in gold")
	local open = DCJournal.openWorldInstances[1]
	Tile(open)
	ok(shown.visible == false, "world bosses carry no entry level")
	EncounterJournal.dcActiveTab = 6
	ok(Tile(64) == "Level 80", "the Mythic+ tab names the Mythic entry level (" .. tostring(shown.text) .. ")")
	EncounterJournal.dcActiveTab = nil
	local rows = DCJournal.GetEntryRows(64)
	ok(#rows == 3 and rows[1][1] == "Normal" and rows[1][2] == 14 and rows[3][1] == "Mythic", "the tooltip lists the modes of a dungeon")
	rows = DCJournal.GetEntryRows(758)
	ok(#rows == 1 and rows[1][1] == nil and rows[1][2] == 80, "one line when all modes ask the same level")
	rows = DCJournal.GetEntryRows(908000)
	ok(#rows == 1 and rows[1][2] == 60, "an instance with a single mode (Naxxramas 40)")
end

do
	local wrong, single = {}, 0
	for id, data in pairs(JOURNALINSTANCE) do
		local levels = DCJournal.entryLevels[data[7]]
		if EJ_IsRaid(id) and levels then
			local modes = 0
			for _ in pairs(levels) do modes = modes + 1 end
			if modes == 1 then single = single + 1 end
			if (modes == 1) ~= (bit.band(data[10], 64) == 64) then wrong[#wrong + 1] = data[1] end
		end
	end
	none(wrong, single .. " raids with one mode offer no difficulty, the others do")
end

do
	-- The page picks its first tab for the whole instance: a boss without an overview among others opens empty.
	local wrong, pages = {}, 0
	for id, list in pairs(JOURNALENCOUNTER) do
		local with, without = 0, {}
		for _, boss in ipairs(list) do
			local first = JOURNALENCOUNTERSECTION[boss[8]]
			if first and first[14] == 3 then with = with + 1 else without[#without + 1] = boss[2] end
		end
		if with > 0 then
			pages = pages + 1
			for _, name in ipairs(without) do wrong[#wrong + 1] = name end
		end
	end
	none(wrong, pages .. " instances have an overview for every boss")
end

print("where am I")
do
	IsInInstance = function() return true, "party" end
	local mapName = ""
	GetInstanceInfo = function() return mapName, "party", 1, "", 5, 0, false end
	GetRealZoneText, GetZoneText = function() return "" end, function() return "" end
	EncounterJournal_TierDropDown_Select = function(_, index) EJ_SelectTier(index) end
	Load(JOURNAL .. "DarkChaos_CurrentInstance.lua")
	for _, case in ipairs({
		{ "Scholomance", 0, 246, "Scholomance without a known map area: the base page" },
		{ "Stratholme", 0, 236, "Stratholme likewise" },
		{ "Shadowfang Keep", 0, 64, "Shadowfang Keep likewise" },
	}) do
		mapName, mapArea = case[1], case[2]
		DCJournal.RebuildInstanceIndex()
		local id = DCJournal.GetCurrentInstanceID()
		ok(id and id < 900000 and JOURNALINSTANCE[id][1] == case[1], case[4] .. " (" .. tostring(id) .. ")")
	end
	local wrong, areas = {}, 0
	for area, id in pairs(DCJournal.instanceByUiMapArea) do
		mapName, mapArea = "Somewhere", area
		areas = areas + 1
		if DCJournal.GetCurrentInstanceID() ~= id then wrong[#wrong + 1] = area .. " -> " .. id end
	end
	none(wrong, areas .. " world map areas lead to their page")
end

print(("RESULT: %d passed, %d failed"):format(pass, fail))
if os.getenv("DC_JOURNAL_LIST") then
	for tier = 1, #names do print(tier, (EJ_GetTierInfo(tier)), table.concat(names[tier], ", ")) end
end
os.exit(fail == 0 and 0 or 1)
