-- DC-Collection used to apply the last loaded outfit again at every login, over looks changed since then. The
-- server stores each slot's look itself, so a login must not change any: these checks fail if one is sent.
-- Setup copied from test_collectionwave1.lua.
dofile("wowsim.lua")
local ROOT = [[K:\Dark-Chaos\DarkChaos-255-Master\Custom\Client addons needed\]]
local pass, fail = 0, 0
local function ok(c, m)
    if c then pass = pass + 1; print("  PASS " .. m) else fail = fail + 1; print("  FAIL " .. m) end
end

-- Lua 5.1 globals the addons use that a newer interpreter lacks.
_G.unpack = _G.unpack or table.unpack
math.pow = math.pow or function(a, b) return a ^ b end

_G.UIParent = CreateFrame("Frame")
_G.SlashCmdList = {}
_G.time = os.time
_G.date = os.date
_G.GetLocale = function() return "enUS" end
_G.UnitName = function() return "Tester" end
_G.UnitGUID = function() return "0x123" end
_G.GetRealmName = function() return "DC" end
_G.GetBuildInfo = function() return "3.3.5", "12340", "date", 30300 end
_G.GetAddOnMetadata = function() return "2.0.0" end
_G.IsAddOnLoaded = function() return false end
_G.LoadAddOn = function() return false, 2 end
_G.RegisterAddonMessagePrefix = function() end
_G.InterfaceOptions_AddCategory = function() end
_G.GameTooltip = CreateFrame("Frame")
_G.tinsert, _G.tremove = table.insert, table.remove
_G.strtrim = function(s) return (s:gsub("^%s+", ""):gsub("%s+$", "")) end
_G.strlower = string.lower
_G.hooksecurefunc = function() end
_G.SendAddonMessage = function() end
_G.GetItemInfo = function() return nil end
_G.InCombatLockdown = function() return false end
_G.UnitAffectingCombat = function() return false end
_G.UnitClass = function() return "Mage", "MAGE" end
_G.UnitRace = function() return "Human", "Human" end
_G.UnitLevel = function() return 80 end
_G.UnitFactionGroup = function() return "Alliance" end
_G.GetNumCompanions = function() return 0 end

-- The client shows a frame CreateFrame makes, so its OnUpdate runs; the simulator does not.
local FrameMethods = getmetatable(CreateFrame("Frame")).__index
function FrameMethods:RegisterEvent(e) self._events = self._events or {}; self._events[e] = true end
local created = {}
local simCreateFrame = _G.CreateFrame
_G.CreateFrame = function(...)
    local f = simCreateFrame(...)
    f._shown = true
    created[#created + 1] = f
    return f
end

-- The native client's bridge.
local client = { sent = {}, queue = {}, revision = 0, saved = { revision = 0 } }
_G.GetDCClientCapabilities = function() return 0x1FFFFF00 end
_G.RequestNativeDcMessage = function(module, op)
    client.sent[#client.sent + 1] = "addon " .. tostring(module) .. " " .. tostring(op)
    return true
end
_G.GetNativeDcMessage = function() return nil end
_G.RequestNativeCollectionWave1 = function(op)
    client.sent[#client.sent + 1] = "wave1 " .. tostring(op)
    return true
end
_G.GetNativeCollectionWave1Snapshot = function()
    local reply = table.remove(client.queue, 1)
    if not reply then return nil end
    return reply.revision, reply.op, reply.payload
end
_G.RequestNativeCollectionSavedOutfits = function(offset, limit)
    client.sent[#client.sent + 1] = "outfits " .. tostring(offset) .. " " .. tostring(limit)
end
_G.GetNativeCollectionSavedOutfitsSnapshot = function(lastRevision)
    if not client.saved.payload then return nil end
    if tonumber(lastRevision) == client.saved.revision then return client.saved.revision end
    return client.saved.revision, client.saved.payload
end
_G.RequestNativeCollectionCommunity = function() return true end
_G.GetNativeCollectionCommunitySnapshot = function() return nil end

-- SMSG_COLLECTION_WAVE1 as the client keeps it.
local function Reply(op, payload)
    client.revision = client.revision + 1
    client.queue[#client.queue + 1] = { revision = client.revision, op = op, payload = payload }
    if op == 0x4C then
        client.saved.revision = client.saved.revision + 1
        client.saved.payload = payload
    end
end

dofile(ROOT .. [[DC-AddonProtocol\DCCompat.lua]])
local before = #created
dofile(ROOT .. [[DC-AddonProtocol\DCAddonProtocol.lua]])
dofile(ROOT .. [[DC-AddonProtocol\DCOpcodes.lua]])
local main
for i = before + 1, #created do
    if created[i]._events and created[i]._events.PLAYER_LEAVING_WORLD then main = created[i] end
end
local P = _G.DCAddonProtocol

local function Signal(channel)
    _G.event, _G.arg1 = "DC_NATIVE_DATA", channel
    main._scripts.OnEvent(main, "DC_NATIVE_DATA", channel)
end

_G.UnitPopupButtons, _G.UnitPopupMenus = {}, {}
local firstCollectionFrame = #created + 1
for _, file in ipairs({ "Localization.lua", "Core.lua", "Cache.lua", "Protocol.lua" }) do
    dofile(ROOT .. [[DC-Collection\]] .. file)
end
local DC = _G.DCCollection

local clock = 100
_G.GetTime = function() return clock end
_G.GetInventoryItemID = function() return 12345 end
_G.GetInventoryItemTexture = function() return "texture" end

local printed = {}
DC.Print = function(_, msg) printed[#printed + 1] = tostring(msg) end
DC.IsProtocolReady = function() return true end
DC.Wardrobe = nil

-- Every request DC-Collection sends, by opcode.
local sent = {}
DC.SendMessage = function(_, opcode, data) sent[#sent + 1] = { opcode = opcode, data = data }; return true end
local function LookChanges()
    local n = 0
    for _, m in ipairs(sent) do
        if m.opcode == DC.Opcodes.CMSG_SET_TRANSMOG or m.opcode == DC.Opcodes.CMSG_APPLY_TRANSMOG_PREVIEW then
            n = n + 1
        end
    end
    return n
end

local function Login()
    local handlers = 0
    for i = firstCollectionFrame, #created do
        local frame = created[i]
        if frame._events and frame._events.PLAYER_LOGIN and frame._scripts.OnEvent then
            handlers = handlers + 1
            frame._scripts.OnEvent(frame, "PLAYER_LOGIN")
        end
    end
    return handlers
end

print("== a login leaves the look alone ==")
DCCollectionCharDB = {
    lastAppliedOutfit = { name = "old", source = "wardrobe", slots = { ["0"] = 64429, ["16"] = 64480 } },
}
DC.transmogState = {}
ok(Login() > 0, "DC-Collection handles PLAYER_LOGIN")
ok(DCCollectionCharDB.lastAppliedOutfit == nil, "the outfit an older version remembered is removed")
DC:HandleTransmogState({ state = { ["0"] = 111, ["16"] = 222 } })
clock = clock + 5
DC:HandleTransmogState({ state = { ["0"] = 111, ["16"] = 222 } })
ok(LookChanges() == 0, "the state reply after a login sends no look (" .. LookChanges() .. ")")
ok(tonumber(DC.transmogState["0"]) == 111, "the look is the one the server sent")

print("== the player's own change still goes out, and is not remembered for the next login ==")
sent = {}
DC:ApplyTransmogBatchByEquipmentSlot({ { slot = 0, appearanceId = 5, clear = false } })
for _, fn in ipairs({ "RequestSetTransmog", "RequestClearTransmog", "RequestSetTransmogByEquipmentSlot",
    "RequestClearTransmogByEquipmentSlot" }) do
    DC[fn](DC, 5, 6)
end
ok(LookChanges() == 5, "five requests, five messages (" .. LookChanges() .. ")")
ok(DCCollectionCharDB.lastAppliedOutfit == nil, "nothing is stored for the next login")

print("== a refused batch prints the normal error ==")
printed = {}
DC:HandleError({ error = "Transmog apply partial 0/1", code = 1002, perSlot = { ["0"] = "no_compatible_variant" } })
ok(#printed == 1 and printed[1]:find("Error", 1, true) ~= nil, "one error line (" .. tostring(printed[1]) .. ")")

print(string.format("RESULT: %d passed, %d failed", pass, fail))
if fail > 0 then os.exit(1) end
