--[[
	DC-Talents headless test: the window is built ahead in small pieces (DC/Frame.lua,
	UI.StartBuildingAhead), and frames of one kind share the methods the port adds (Core/Engine.lua).

	Run from this directory:  lua test_talents_ahead.lua        (-v prints errors as they happen)
]]

dofile("talents_sim.lua")
dofile("talents_client.lua")
local T = dofile("talents_testlib.lua")
local CLIENT = SIM.client
local ok, section, noNewErrors = T.ok, T.section, T.noNewErrors

CLIENT.player.class = "WARRIOR"
CLIENT.player.level = 80

-- The stub always answers "not fighting"; the test decides.
local fighting = false
function InCombatLockdown()
	return fighting
end

local function Buttons(frame)
	local active, spare = frame.TalentsFrame.talentButtonCollection:GetNumActive(), 0
	for _, pool in pairs(frame.TalentsFrame.talentButtonCollection.pools) do
		spare = spare + #pool.inactiveObjects
	end
	return active, spare
end

section("ahead")

local ns = T.Boot()
noNewErrors("log in")
local talentCount = #ns.env.C_Traits.GetTreeNodes(ns.Traits.GetPlayerTreeID())
ok(talentCount > 60, "the warrior has talents to build buttons for")

fighting = true
SIM.Run(14)
ok(rawget(_G, "PlayerSpellsFrame") == nil, "nothing is built during a fight")
fighting = false
SIM.Run(6)
local frame = rawget(_G, "PlayerSpellsFrame")
ok(frame ~= nil and not frame:IsShown(), "after the fight the window is built, hidden")
SIM.Run(20)
noNewErrors("building ahead")
local active, spare = Buttons(frame)
ok(active == 0 and spare == talentCount, ("one spare button per talent (%d of %d)"):format(spare, talentCount))

section("open")

ToggleTalentFrame()
SIM.Run(0.5)
noNewErrors("opening the window built ahead")
active, spare = Buttons(frame)
ok(frame:IsVisible() and active == talentCount and spare == 0, "every talent took one of the spare buttons")
local hidden, unplaced = 0, 0
for button in frame.TalentsFrame:EnumerateAllTalentButtons() do
	if not button:IsVisible() then
		hidden = hidden + 1
	end
	if button:GetNumPoints() == 0 then
		unplaced = unplaced + 1
	end
end
ok(hidden == 0 and unplaced == 0, "all of them are visible and placed")
ToggleTalentFrame()
ToggleTalentFrame()
SIM.Run(0.5)
noNewErrors("closing and opening again")
active, spare = Buttons(frame)
ok(active == talentCount and spare == 0, "no button is lost or added")

section("shared methods")

local env = ns.env
local one, two = env.CreateFrame("Button", nil, UIParent), env.CreateFrame("Button", nil, UIParent)
ok(getmetatable(one) == getmetatable(two), "two buttons share the added methods")
ok(rawget(one, "SetShown") == nil and type(one.SetShown) == "function", "the methods are not copied into the button")
ok(getmetatable(CreateFrame("Button")) ~= getmetatable(one), "buttons of the stock UI keep the native methods")
one.SetPoint = function(self)
	self.moved = true
end
one:SetPoint("CENTER")
two:SetPoint("CENTER", 5, 6)
ok(one.moved and not two.moved, "a method written into one button is its own")
ok(select(4, two:GetPoint(1)) == 5, "the short form of SetPoint works on the other")

-- A frame that brings a method of its own keeps it as the native one, as before.
local stock = CreateFrame("Frame", nil, UIParent)
local calls = 0
local native = stock.SetPoint
stock.SetPoint = function(...)
	calls = calls + 1
	return native(...)
end
ns.Engine.PrepareFrame(stock, "Frame")
stock:SetPoint("CENTER", 1, 2)
ok(calls == 1 and select(4, stock:GetPoint(1)) == 1, "a frame with its own SetPoint is still asked")
noNewErrors("shared methods")

T.Finish()
