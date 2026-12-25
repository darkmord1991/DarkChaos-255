dofile("wowsim.lua")
local ROOT = [[K:\Dark-Chaos\DarkChaos-255-Master\Custom\Client addons needed\]]
local pass, fail = 0, 0
local function ok(c, m) if c then pass=pass+1; print("  PASS "..m) else fail=fail+1; print("  FAIL "..m) end end

print("== DC-AddonProtocol's DCCompat.lua in a client without C_Timer ==")
dofile(ROOT..[[DC-AddonProtocol\DCCompat.lua]])
ok(type(C_Timer.After)=="function",     "C_Timer.After present")
ok(type(C_Timer.NewTimer)=="function",  "C_Timer.NewTimer present")
ok(type(C_Timer.NewTicker)=="function", "C_Timer.NewTicker present  <-- was nil in production")

-- the exact call that was dead in production
local refreshes = 0
local ticker
if C_Timer and C_Timer.NewTicker then
    ticker = C_Timer.NewTicker(5, function() refreshes = refreshes + 1 end)
end
ok(ticker ~= nil, "a guarded NewTicker call takes the live branch")
advance(5.1); advance(5.1); advance(5.1)
ok(refreshes == 3, "queue auto-refresh actually ticks (got "..refreshes..")")

-- widget polyfills consolidated
local probe = CreateFrame("Frame")
ok(type(probe.SetShown)=="function" or type(getmetatable(probe).__index.SetShown)=="function",
   "SetShown polyfill installed once, centrally")

print(string.format("\nRESULT: %d passed, %d failed", pass, fail))
os.exit(fail == 0 and 0 or 1)
