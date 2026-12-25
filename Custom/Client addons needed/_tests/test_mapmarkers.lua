--[[
	Markers of DC-Mapupgrades on the minimap (rares, bosses, deaths) and the work they cost, on the strict 3.3.5a
	client (talents_sim.lua + talents_client.lua), with stand-ins for DC-QOS's map helper and the DLL's map boxes.

	The list holds every rare of every continent, so the addon only looks at the ones around the player, and a name
	that belongs to no marker must not cost a walk over the list. Covers what shows after walking, riding, a new
	map, server messages and settings (against the plain rule over the whole list), one pass for many changes, the
	boss check that runs every two seconds, and the lookup by name.

	Run from this directory:  lua test_mapmarkers.lua        (-v prints every check)
]]

dofile("talents_sim.lua")
dofile("talents_client.lua")
local T = dofile("talents_testlib.lua")
local ok, section, noNewErrors = T.ok, T.section, T.noNewErrors
math.randomseed(255)
local random = math.random

-- uiMapId = { game map, left, right, top, bottom, zone }. The boxes of 1220 overlap, zone 7503 has two pages and
-- the server uses the higher one, 2006 is a continent page.
local BOXES = {
	[2001] = { 1220, 6000, 2000, 4000, 1300, 7334 }, [2002] = { 1220, 5000, 3000, 3200, 1800, 7637 },
	[2003] = { 1220, 2500, -2500, 4500, 1200, 7541 }, [2004] = { 1220, 3000, -1000, 6000, 3000, 7503 },
	[2005] = { 1220, 2800, -900, 5900, 3100, 7503 }, [2006] = { 1220, 9000, -9000, 9000, -3000, 0 },
	[1217] = { 750, -929, -5175, 6195, 3364, 4923 }, [1220] = { 750, -316, -7416, 8533, 3800, 618 },
}
local PAGES = { 2001, 2002, 2003, 2004, 2005, 1217, 1220 }
function GetWorldMapAreaBounds(uiMapId)
	local box = BOXES[uiMapId]
	if box then return unpack(box) end
end
function GetWorldMapAreaIDsForMap(gameMap)
	local list = {}
	for id, box in pairs(BOXES) do if box[1] == gameMap then list[#list + 1] = id end end
	return list
end
function GetCurrentMapAreaID() return 2001 end
function GetCurrentMapDungeonLevel() return 0 end
function GetCurrentMapZone() return 1 end
function GetCurrentMapContinent() return 1 end
function SetMapToCurrentZone() end
function UnitXPMax() return 1000 end
function IsXPUserDisabled() return nil end
function IsInInstance() return nil, "none" end

if not WorldMapFrame then CreateFrame("Frame", "WorldMapFrame", UIParent) end
if not WorldMapButton then CreateFrame("Button", "WorldMapButton", WorldMapFrame) end
WorldMapButton:SetWidth(1000); WorldMapButton:SetHeight(600)
WorldMapFrame:Hide()
if not Minimap then CreateFrame("Minimap", "Minimap", UIParent) end
Minimap:SetWidth(140); Minimap:SetHeight(140)

-- The player, and DC-QOS's helper as far as the addon uses it: north is world X, west is world Y.
local player = { map = 1220, x = 2500, y = 3500 }
local RADIUS, HALF, EDGE = 70, 200, 10
local function PlayerPage()
	local page, size
	for _, id in ipairs(PAGES) do
		local box = BOXES[id]
		if box[1] == player.map and player.y <= box[2] and player.y >= box[3] and player.x <= box[4] and player.x >= box[5] then
			local area = (box[2] - box[3]) * (box[4] - box[5])
			if not size or area < size then page, size = id, area end
		end
	end
	return page
end
local function Project(right, up)
	local distance = math.sqrt(right * right + up * up)
	if distance > HALF then return right / distance * RADIUS, up / distance * RADIUS, distance, true end
	return right * RADIUS / HALF, up * RADIUS / HALF, distance, false
end
local mapUtils = {}
function mapUtils.GetMinimapDiameterYards() return HALF * 2 end
function mapUtils.GetPlayerPosition()
	local page = PlayerPage()
	local box = BOXES[page]
	if not box then return nil, nil, nil, player.x, player.y, player.map end
	return (box[2] - player.y) / (box[2] - box[3]), (box[4] - player.x) / (box[4] - box[5]), page,
		player.x, player.y, player.map
end
function mapUtils.ProjectWorldToMinimap(x, y, targetX, targetY) return Project(y - targetY, targetX - x) end
function mapUtils.ProjectToMinimap(uiMapId, nx, ny, targetNx, targetNy)
	local box = BOXES[uiMapId]
	if not box or not nx then return nil end
	return Project((targetNx - nx) * (box[2] - box[3]), (ny - targetNy) * (box[4] - box[5]))
end
DCQOS = { GetMapUtils = function() return mapUtils end }
DCInfoBar = { serverData = { worldBosses = {} } }

DCMapupgradesDB = {}
local addon = {}
for _, file in ipairs({ "Libs/DC_DebugUtils", "FloorMarkers", "Pins", "Core" }) do
	SIM.LoadFile(SIM.ADDONS_DIR .. "DC-Mapupgrades/" .. file .. ".lua", "DC-Mapupgrades", addon)
end
local Core, Pins = addon.Core, addon.Pins
Core:ADDON_LOADED("DC-Mapupgrades")
local db = DCMapupgradesDB
db.showMinimapBossPins = true
noNewErrors("loading the addon")

local passes = 0
local fullPass = Pins.UpdateMinimapPins
function Pins:UpdateMinimapPins() passes = passes + 1 return fullPass(self) end

-- What has to show: every marker of the list, one by one.
local function Expected()
	local want = {}
	local page = PlayerPage()
	local box = BOXES[page]
	for _, ent in ipairs(db.entities.list) do
		local on = (ent.kind == "boss" and db.showMinimapBossPins and db.showWorldBossPins)
			or (ent.kind == "rare" and db.showRarePins) or ent.kind == "death"
		if on and ent.mapId and ent.nx and ent.ny then
			local x, y, distance
			local own
			for _, id in ipairs(PAGES) do
				if BOXES[id][1] == player.map and BOXES[id][6] == ent.mapId then own = BOXES[id] end
			end
			if ent.kind ~= "boss" and (ent.serverSourced or ent.kind == "death") and own then
				x, y, distance = Project(player.y - (own[2] - ent.nx * (own[2] - own[3])),
					own[4] - ent.ny * (own[4] - own[5]) - player.x)
			elseif box and ((ent.serverSourced or ent.kind ~= "rare") and ent.mapId == box[6] or ent.mapId == page)
				and not (ent.kind == "boss" and db.bossBlacklistMaps[ent.mapId]) then
				x, y, distance = mapUtils.ProjectToMinimap(page, (box[2] - player.y) / (box[2] - box[3]),
					(box[4] - player.x) / (box[4] - box[5]), ent.nx, ent.ny)
			end
			if x and distance <= HALF * (RADIUS - EDGE) / RADIUS then want[ent.id] = { x, y, ent } end
		end
	end
	return want
end

local function IsActive(id)
	local state = db.entityStatus[id]
	if not state then return false end
	if state.serverActive ~= nil then return state.serverActive end
	return (state.activeUntil or 0) > time()
end

-- nil when the minimap shows just that, else what is wrong
local function Wrong()
	local want = Expected()
	for id, spot in pairs(want) do
		local pin = Pins.entityMinimapPins[id]
		if not pin or not pin:IsShown() then return spot[3].name .. " is missing" end
		local _, _, _, x, y = pin:GetPoint(1)
		if math.abs(x - spot[1]) > 0.01 or math.abs(y - spot[2]) > 0.01 then return spot[3].name .. " is misplaced" end
		local _, _, _, alpha = pin.texture:GetVertexColor()
		if (alpha == 1) ~= IsActive(id) then return spot[3].name .. " has the wrong colour" end
	end
	for id, pin in pairs(Pins.entityMinimapPins) do
		if pin:IsShown() and not want[id] then return "marker " .. id .. " should be gone" end
	end
end
local function Count(t) local n = 0 for _ in pairs(t) do n = n + 1 end return n end
local function Pass() SIM.Tick(0.21) end

-- A record of the server for a zone page and a place in yards from the player
local function At(page, north, west)
	local box = BOXES[page]
	return box[6], (box[2] - player.y - west) / (box[2] - box[3]), (box[4] - player.x - north) / (box[4] - box[5])
end
local function Rare(entry, name, page, north, west, active)
	local zone, nx, ny = At(page, north, west)
	return { entry = entry, name = name, zoneId = zone, nx = nx, ny = ny, active = active }
end

section("Around the player")
Core:HandleWorldContent({ rares = { Rare(1, "Near", 2002, 50, 20, true), Rare(2, "Across the border", 2001, -60, 40, false),
	Rare(3, "Farther on", 2001, 420, 0, true), Rare(4, "Far away", 2001, 1300, 0, true),
	{ entry = 5, name = "Other continent", zoneId = 618, nx = 0.5, ny = 0.5, active = true } } })
Pass()
ok(Wrong() == nil and Count(Expected()) == 2, "the two in sight show, whatever their zone (" .. tostring(Wrong()) .. ")")
ok(Pins.nearby.count == 3, "only those within a ride are looked at (got " .. Pins.nearby.count .. ")")
player.x = player.x + 230
Pass()
ok(Wrong() == nil and Count(Expected()) == 0, "230 yards on: both are gone (" .. tostring(Wrong()) .. ")")
player.x = player.x - 20
SIM.Tick(0.016)
ok(Wrong() == nil and Count(Expected()) == 1, "a step back: one returns with the next picture (" .. tostring(Wrong()) .. ")")
player.x = player.x + 170
Pass()
ok(Wrong() == nil and Count(Expected()) == 1, "380 yards on: the next one shows (" .. tostring(Wrong()) .. ")")
player.x = player.x + 900
Pass()
ok(Wrong() == nil and Count(Expected()) == 1, "the far one after a ride (" .. tostring(Wrong()) .. ")")
player.map, player.x, player.y = 750, 6166, -3866
Pass()
ok(Wrong() == nil and Count(Expected()) == 1, "and the one of the other continent there (" .. tostring(Wrong()) .. ")")
player.map, player.x, player.y = 1220, 2500, 3500
Pass()
ok(Wrong() == nil and Count(Expected()) == 2, "back again (" .. tostring(Wrong()) .. ")")
-- (2500, 3500) of 1220 is no place of 750's pages: whatever shows must go although nobody moved a yard.
player.map = 750
Pass()
ok(Wrong() == nil and Count(Expected()) == 0, "the same coordinates on another map (" .. tostring(Wrong()) .. ")")
-- A rare put down by hand belongs to one page; twenty yards change the page here.
player.map, player.x, player.y = 1220, 5000, 2790
table.insert(db.entities.list, { id = 77, kind = "rare", name = "Mine", mapId = 2004, nx = 200 / 4000, ny = 1000 / 3000 })
Pins:Refresh()
Pass()
ok(PlayerPage() == 2005 and Wrong() == nil and not Expected()[77], "one put down by hand on the next page (" .. tostring(Wrong()) .. ")")
player.y = 2810
Pass()
ok(PlayerPage() == 2004 and Wrong() == nil and Expected()[77], "shows across the page border (" .. tostring(Wrong()) .. ")")
Core:RemoveEntity(77)
player.x, player.y = 2500, 3500
Pass()
noNewErrors("walking")

section("Between two passes")
player.x = player.x + 6
SIM.Tick(0.016)
ok(Wrong() == nil, "the pins follow each picture (" .. tostring(Wrong()) .. ")")
player.x, player.y = 2500, 5900
Pass()
local reads, position = 0, mapUtils.GetPlayerPosition
function mapUtils.GetPlayerPosition() reads = reads + 1 return position() end
for _ = 1, 10 do SIM.Tick(0.016) end
ok(Pins.minimapTracked == 0 and reads == 0, "without a pin nothing is read (" .. reads .. " reads)")
mapUtils.GetPlayerPosition = position
player.x, player.y = 2500, 3500
Pass()
noNewErrors("the pictures")

section("Changes")
passes = 0
local many = {}
for i = 1, 40 do many[i] = Rare(100 + i, "Rare " .. i, 2002, random(-900, 900), random(-900, 900), i % 2 == 0) end
for i = 1, 40 do Core:HandleWorldUpdate({ rares = { many[i] } }) end
ok(passes == 0, "forty messages cost no pass of their own (got " .. passes .. ")")
SIM.Tick(0.016)
ok(passes == 1 and Wrong() == nil, "the next picture shows them all (" .. passes .. ", " .. tostring(Wrong()) .. ")")
Core:HandleWorldUpdate({ rares = { Rare(1, "Near", 2001, -30, -30, false) } })
SIM.Tick(0.016)
ok(Wrong() == nil, "a rare that moved and died (" .. tostring(Wrong()) .. ")")
Core:HandleWorldContent({ deaths = { { markerId = 9, mapId = 7334, nx = 0.62, ny = 0.55, victimName = "Somebody",
	expiresAt = time() + 60 } } })
SIM.Tick(0.016)
ok(Wrong() == nil, "a death marker (" .. tostring(Wrong()) .. ")")
db.showRarePins = false
Pins:Refresh()
SIM.Tick(0.016)
ok(Wrong() == nil and Count(Expected()) <= 1, "rares switched off (" .. tostring(Wrong()) .. ")")
db.showRarePins = true
Pins:Refresh()
SIM.Tick(0.016)
ok(Wrong() == nil and Count(Expected()) > 1, "and on (" .. tostring(Wrong()) .. ")")
passes = 0
local before = Pins.entityRevision
local near = Core:FindEntityByName("Near")
Core:SetEntityActive(near.id, true, "test")
ok(passes == 0 and Pins.entityRevision == before, "a rare that is only seen again makes no new list")
Pass()
ok(Wrong() == nil, "and has its colour with the next pass (" .. tostring(Wrong()) .. ")")
noNewErrors("the changes")

section("Boss check")
local bosses = {}
for i = 1, 21 do bosses[i] = { entry = 900 + i, name = "Boss " .. i, zoneId = 7334, mapId = 1220, nx = i / 25, ny = 0.5, status = "inactive" } end
bosses[1].nx, bosses[1].ny = select(2, At(2001, 60, -60))
DCInfoBar.serverData.worldBosses = bosses
Core:ImportWorldBossesFromInfoBar()
Core:SyncWorldBossStatusFromInfoBar()
local first = Core:FindEntityByName("Boss 1")
ok(first and first.kind == "boss", "the bosses are taken over")
Pass()
ok(Wrong() == nil, "and show (" .. tostring(Wrong()) .. ")")
passes = 0
local revision = Pins.entityRevision
for _ = 1, 10 do Core:SyncWorldBossStatusFromInfoBar() end
SIM.Tick(0.016)
ok(passes == 0 and Pins.entityRevision == revision, "a check without news draws nothing (got " .. passes .. ")")
ok(db.entityStatus[first.id] == nil, "a boss that never was up is not written down as killed")
bosses[1].status = "active"
Core:SyncWorldBossStatusFromInfoBar()
Pass()
ok(IsActive(first.id) and Wrong() == nil, "a boss comes up (" .. tostring(Wrong()) .. ")")
local ends = db.entityStatus[first.id].activeUntil
SIM.now = SIM.now + 30
Core:SyncWorldBossStatusFromInfoBar()
ok(db.entityStatus[first.id].activeUntil == ends + 30, "it stays up while it is reported")
bosses[1].status = "inactive"
Core:SyncWorldBossStatusFromInfoBar()
Pass()
local killed = db.entityStatus[first.id].lastKilled
ok(not IsActive(first.id) and killed == time() and Wrong() == nil, "it dies (" .. tostring(Wrong()) .. ")")
SIM.now = SIM.now + 30
Core:SyncWorldBossStatusFromInfoBar()
ok(db.entityStatus[first.id].lastKilled == killed, "the time of its death stays")
noNewErrors("the boss check")

section("Names")
local function Plain(name)
	for _, ent in ipairs(db.entities.list) do
		if ent.name and ent.name:lower() == name:lower() then return ent end
	end
end
ok(Core:FindEntityByName(" rare 7 ") == Plain("Rare 7"), "without case and blanks")
ok(Core:FindEntityByName("Boar") == nil, "a name of no marker")
Core:HandleWorldUpdate({ rares = { { entry = 107, name = "Renamed", zoneId = 7637, nx = 0.5, ny = 0.5 } } })
ok(Core:FindEntityByName("Rare 7") == nil and Core:FindEntityByName("Renamed") == Plain("Renamed"), "a new name")
Core:RemoveEntity(Plain("Renamed").id)
ok(Core:FindEntityByName("Renamed") == nil, "a removed marker")
Core:HandleWorldContent({ deaths = { { markerId = 10, mapId = 7334, nx = 0.5, ny = 0.5, victimName = "Another",
	expiresAt = time() + 60 } } })
ok(Core:FindEntityByName("Death: Somebody") == nil and Core:FindEntityByName("Death: Another") == Plain("Death: Another"),
	"a death marker in the place of another")
noNewErrors("the names")

section("Random")
local function RandomSpot()
	local box = BOXES[PAGES[random(#PAGES)]]
	if random() < 0.6 then
		local page = PlayerPage()
		if page then
			local zone, nx, ny = At(page == 2004 and 2005 or page, random(-500, 500), random(-500, 500))
			if nx > 0 and nx < 1 and ny > 0 and ny < 1 then return zone, nx, ny end
		end
	end
	return box[6], random(), random()
end
local wrong, shown = {}, 0
for step = 1, 1500 do
	local what = random(10)
	if what <= 4 then
		player.x, player.y = player.x + random(-120, 120), player.y + random(-120, 120)
	elseif what == 5 then
		local box = BOXES[PAGES[random(#PAGES)]]
		player.map, player.x, player.y = box[1], box[5] + random() * (box[4] - box[5]), box[3] + random() * (box[2] - box[3])
	elseif what == 6 then
		local list = {}
		for i = 1, random(20) do
			local zone, nx, ny = RandomSpot()
			list[i] = { entry = 1000 + random(300), name = "Beast " .. random(200), zoneId = zone, nx = nx, ny = ny, active = random() < 0.5 }
		end
		Core:HandleWorldContent({ rares = list })
	elseif what == 7 then
		local zone, nx, ny = RandomSpot()
		Core:HandleWorldUpdate({ deaths = { { markerId = random(12), mapId = zone, nx = nx, ny = ny, victimName = "N" .. random(9),
			expiresAt = time() + random(90) } } })
	elseif what == 8 then
		local list = db.entities.list
		Core:RemoveEntity(list[random(#list)].id)
	elseif what == 9 then
		bosses[random(21)].status = random() < 0.5 and "active" or "inactive"
		SIM.now = SIM.now + 2
	else
		local list = db.entities.list
		Core:SetEntityActive(list[random(#list)].id, random() < 0.5, "test")
	end
	SIM.Tick(0.016)
	Pass()
	local bad = Wrong()
	if bad then wrong[#wrong + 1] = "step " .. step .. ": " .. bad end
	shown = shown + Count(Expected())
	local name = random() < 0.5 and "Beast " .. random(200) or "Death: N" .. random(9)
	if Core:FindEntityByName(name) ~= Plain(name) then wrong[#wrong + 1] = "step " .. step .. ": the name " .. name end
end
ok(#wrong == 0, ("1500 random steps, %d markers seen among %d (%d wrong, first: %s)"):format(shown, #db.entities.list, #wrong,
	tostring(wrong[1])))
ok(shown > 500, "markers were in sight (" .. shown .. ")")
noNewErrors("the random steps")

T.Finish()
