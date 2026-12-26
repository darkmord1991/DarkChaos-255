-- What the addons no longer do at every login (12-26, loading times):
--  * DC-Collection works out the checksum of the client's own lists only when somebody asks for it
--  * the quest map data (DC-QOS) is text until a quest is looked at, and names the quests that start on a map
--  * the WeakAuras options window's data is WeakAurasOptions' own, not DC-QOS'
dofile("wowsim.lua")
local ROOT = [[K:\Dark-Chaos\DarkChaos-255-Master\Custom\Client addons needed\]]
local pass, fail = 0, 0
local function ok(c, m)
    if c then pass = pass + 1; print("  PASS " .. m) else fail = fail + 1; print("  FAIL " .. m) end
end
local function readFile(name)
    local h = assert(io.open(ROOT .. name, "rb"))
    local text = h:read("*a")
    h:close()
    return text
end
_G.loadstring = _G.loadstring or load

-- ------------------------------------------------------------- DC-Collection's checksums
_G.DCCollectionDB = {}
_G.DCCollection = {
    L = {}, definitions = {}, collections = {}, currency = {},
    stats = { mounts = {}, pets = {}, heirlooms = {}, titles = {} },
    CollectionType = { MOUNT = "mount", PET = "pet", HEIRLOOM = "heirloom", TRANSMOG = "transmog", TITLE = "title" },
    Debug = function() end, Print = function() end, LogNetEvent = function() end,
    COLLECTION_STATIC_MANIFEST = { types = { mounts = { requestSkip = true }, pets = { requestSkip = true } } },
}
local asked = 0
_G.GetDCCollectionSources = function()
    asked = asked + 1
    return {
        { collectionType = 1, entryId = 300824, name = "Azure Riding Crane", spellId = 300824, displayId = 500824,
          rarity = 3, icon = "Interface\\Icons\\ability_mount_cranemountblue", sourceType = "text", sourceText = "Shop" },
        { collectionType = 1, entryId = 458, name = "Brown Horse Bridle", spellId = 458, displayId = 2404 },
        { collectionType = 2, entryId = 304229, name = "Bat", itemId = 304229, displayId = 504729, creatureId = 7 },
    }
end
_G.DCAddonProtocol = {
    GetCapabilitySnapshot = function()
        return { serverDataFeatureStates = { collectionSources = { state = "OK_NATIVE_DBC", reason = "test", ir = 1, rr = 2 } } }
    end,
}
dofile(ROOT .. [[DC-Collection\Cache.lua]])
local DC = _G.DCCollection
DC:BootstrapLocalCollectionCDBC()
ok(DC.definitions.mounts[458].name == "Brown Horse Bridle", "the client's own list is there")
ok(asked == 1, "the start reads the rows once")
ok(DCCollectionDB.syncVersions.mounts == "local", "no checksum at the start")

local mounts, pets = DC:GetSyncVersion("mount"), DC:GetSyncVersion("pets")
-- The numbers the addon computed at every login before
ok(mounts == 1041274557, "the mounts' version is the same as before (" .. tostring(mounts) .. ")")
ok(pets == 1983208453, "the pets' version is the same as before (" .. tostring(pets) .. ")")
asked = 0
ok(DC:GetSyncVersion("mounts") == mounts and asked == 0, "worked out once")
DC:SetSyncVersion("mounts", 5)
ok(DC:GetSyncVersion("mounts") == 5, "a version from the server is taken as it is")
ok(DC:GetSyncVersion("toys") == 0, "a list without a version is 0")

local protocol = readFile([[DC-Collection\Protocol.lua]])
local handshake = protocol:match('if type%(data%.syncVersions%) == "table" then(.-)\n    end\n')
ok(handshake and not handshake:find("GetSyncVersion%("), "the handshake does not ask for the versions")

-- ------------------------------------------------------------- the quest map data
_G.DCQOS = {}
dofile(ROOT .. [[DC-QOS\Modules\QuestMapData.lua]])
local data = DCQOS.QuestMapData
local made = 0
for _ in pairs(data.quests) do made = made + 1 end
ok(made == 0, "no quest is made at login")
local quest = data.quests[2]
ok(quest.t == "Sharptalon's Claw" and quest.l == 30 and quest.o[1].i == 4, "a quest is made when it is looked at")
ok(data.quests[2] == quest, "and kept")
ok(data.quests[999999999] == nil, "an unknown quest is nil")
data.quests[999999999] = { s = {} }
ok(data.quests[999999999].s, "a quest from the server can be added")

local wrong, count = 0, 0
for map, ids in pairs(data.startsByMap) do
    for id in ids:gmatch("%d+") do
        local found
        for _, marker in ipairs(data.quests[tonumber(id)].s) do found = found or marker.m == map end
        count = count + 1
        if not found then wrong = wrong + 1 end
    end
end
ok(count > 5000 and wrong == 0, count .. " quest starts by map, " .. wrong .. " wrong")

-- ------------------------------------------------------------- whose saved data it is
local function saved(toc)
    return readFile(toc):match("## SavedVariables: ([^\r\n]*)") or ""
end
ok(not saved([[DC-QOS\DC-QOS.toc]]):find("WeakAurasOptionsSaved"), "DC-QOS does not load the options window's data")
ok(saved([[WeakAurasOptions\WeakAurasOptions.toc]]):find("WeakAurasOptionsSaved"), "WeakAurasOptions does")

-- The move of an older file's data, run from the addon's own lines
local move = readFile([[DC-QOS\WeakAuras\WeakAuras.lua]]):match("(      if type%(WeakAurasOptionsSaved%) == .-WeakAurasOptionsSaved = nil;\n)")
local take = readFile([[WeakAurasOptions\WeakAurasOptions.lua]]):match("(      WeakAurasOptionsSaved = WeakAurasOptionsSaved or .-db%.optionsFromDCQoS = nil;\n)")
ok(move and take, "both halves of the move are there")
local function run(env, code) return assert(load("local db = ...\n" .. code, "=move", "t", env)) end
local env = { type = type, WeakAurasOptionsSaved = { spellCache = { a = 1 }, savedSnippets = { "mine" } } }
local db = {}
run(env, move)(db)
ok(env.WeakAurasOptionsSaved == nil and db.optionsFromDCQoS.savedSnippets[1] == "mine" and not db.optionsFromDCQoS.spellCache,
    "an older file's settings wait without the spell names")
run(env, move)(db)
ok(db.optionsFromDCQoS.savedSnippets[1] == "mine", "a login without the window keeps them")
run(env, take)(db)
ok(env.WeakAurasOptionsSaved.savedSnippets[1] == "mine" and db.optionsFromDCQoS == nil, "the window takes them over")
env.WeakAurasOptionsSaved = { savedSnippets = { "newer" } }
run(env, take)(db)
ok(env.WeakAurasOptionsSaved.savedSnippets[1] == "newer", "the window's own file wins")

print(string.format("RESULT: %d passed, %d failed", pass, fail))
os.exit(fail == 0 and 0 or 1)
