-- Is the player on the Hinterland battleground? Presence tracking across loading
-- screens (DC-MythicPlus/HinterlandBG.lua).
--
-- The server adds a player to the battleground on the worldport ack, so the first
-- status packet reaches the client while the loading screen is still up and the
-- zone text still names the zone being left. Capturing that stale zone made the
-- first zone event after arrival read as "left the battleground", which hid the
-- HUD until the next server broadcast a few seconds later.
dofile("wowsim.lua")
local ROOT = os.getenv("DC_ADDON_ROOT") or [[K:\Dark-Chaos\DarkChaos-255-Master\Custom\Client addons needed\]]
local pass, fail = 0, 0
local function ok(c, m) if c then pass=pass+1; print("  PASS "..m) else fail=fail+1; print("  FAIL "..m) end end

local zone = "Dalaran"
_G.GetRealZoneText = function() return zone end
_G.IsInInstance = function() return false, "none" end

local handlers = {}
_G.DCAddonProtocol = {
    RegisterHandler = function(_, module, opcode, fn) if module == "HLBG" then handlers[opcode] = fn end end,
    Send = function() end,
}

local eventFrame
local realCreateFrame = CreateFrame
_G.CreateFrame = function(...)
    eventFrame = realCreateFrame(...)
    return eventFrame
end
dofile(ROOT .. [[DC-MythicPlus\HinterlandBG.lua]])
local HL = _G.DCMythicPlusHUD.Hinterland

local function fire(event) eventFrame._scripts.OnEvent(eventFrame, event) end
-- The server's messages carry text.
local function status(code, mapId) handlers[0x10](tostring(code), tostring(mapId), "600") end

print("== Scenario A: status lands during the loading screen (the reported bug) ==")
fire("PLAYER_LEAVING_WORLD")
ok(HL:IsInTransit(), "PLAYER_LEAVING_WORLD marks the client in transit")
status(2, 1411)
ok(HL:IsInMatch(), "presence holds while still loading")
zone = "Hinterland Battleground"
fire("PLAYER_ENTERING_WORLD")
ok(not HL:IsInTransit(), "PLAYER_ENTERING_WORLD clears the transit flag")
ok(HL:IsInMatch(), "presence holds after arriving  <-- was false: HUD hid until next broadcast")
advance(2)
ok(HL:IsInMatch(), "presence still holds on the arrival zone")

print("== Scenario B: zone text still stale when the loading screen ends ==")
zone = "Dalaran"
status(0, 0)
fire("PLAYER_LEAVING_WORLD")
status(2, 1412)
fire("PLAYER_ENTERING_WORLD")
ok(HL:IsInMatch(), "presence holds at PLAYER_ENTERING_WORLD with the old zone text")
advance(1)
zone = "Hinterland Battleground"
ok(HL:IsInMatch(), "ZONE_CHANGED_NEW_AREA right after arrival adopts the new zone")
advance(10)
ok(HL:IsInMatch(), "adopted zone keeps presence afterwards")

print("== Scenario C: a real departure is still detected ==")
advance(10)
status(3, 1412)
zone = "Stormwind City"
ok(not HL:IsInMatch(), "leaving the zone with no STATUS_NONE (dropped packet) drops presence")

print("== Scenario D: STATUS_NONE clears presence ==")
zone = "Hinterland Battleground"
status(3, 1411)
ok(HL:IsInMatch(), "in-match status gives presence")
status(0, 0)
ok(not HL:IsInMatch(), "STATUS_NONE with map 0 removes presence")

print("== Scenario E: what is not a match ==")
status(1, 1411)
ok(not HL:IsInMatch(), "queued is not in the match, whatever the map")
status(3, 571)
ok(not HL:IsInMatch(), "another map is not the battleground")
status(3, 1411)
advance(61)
ok(not HL:IsInMatch(), "presence ends when the server falls silent for a minute")

print(string.format("\nRESULT: %d passed, %d failed", pass, fail))
os.exit(fail == 0 and 0 or 1)
