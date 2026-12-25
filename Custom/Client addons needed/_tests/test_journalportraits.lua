-- DC-Journal's creature portraits (DarkChaos_Fixups.lua): a model inside a scroll frame hangs on the scroll frame
-- itself, because the client draws models of a scroll child at the wrong place; it hides while its row is not
-- completely in view, and no creature stays behind on a boss button that gets a picture of its own.
--
-- Run from this directory:  lua test_journalportraits.lua
local ROOT = os.getenv("DC_JOURNAL_ROOT") or [[K:\Dark-Chaos\DarkChaos-255-Master\Custom\Client addons needed\]]
local JOURNAL = ROOT .. [[DC-Journal\Interface\FrameXML\Custom_EncounterJournal\]]
local pass, fail = 0, 0
local function ok(c, m) if c then pass = pass + 1; print("  PASS " .. m) else fail = fail + 1; print("  FAIL " .. m) end end

-- A client small enough to follow by eye: frames, textures and boxes (left out: everything a portrait does not use).
local baked = {}
local Texture, Frame = {}, {}
Texture.__index, Frame.__index = Texture, Frame
function Texture:SetTexture(path)
	local id = tostring(path):match("Portrait_model_(%d+)") or tostring(path):match("UI%-EJ%-BOSS%-DC%-%d+")
	if id and not baked[tonumber(id) or id] then return nil end
	self.path = path
	return 1
end
function Texture:GetTexture() return self.path end
function Texture:SetVertexColor(r) self.colour = r end
function Texture:GetParent() return self.parent end
function Texture:GetWidth() return self.w end
function Texture:GetHeight() return self.h end
function Texture:IsVisible() return self.parent:IsVisible() end
function Texture:SetPortrait() error("the old one") end
function Frame:GetParent() return self.parent end
function Frame:GetObjectType() return self.kind end
function Frame:GetFrameLevel() return self.level or 1 end
function Frame:SetFrameLevel(level) self.level = level end
function Frame:CreateTexture() return setmetatable({ parent = self, w = 0, h = 0 }, Texture) end
function Frame:SetScript(event, handler) self[event] = handler end
function Frame:IsShown() return not self.hidden end
function Frame:IsVisible() return not self.hidden and (not self.parent or self.parent:IsVisible()) end
function Frame:Show() local was = self.hidden; self.hidden = nil; if was and self:IsVisible() and self.OnShow then self:OnShow() end end
function Frame:Hide() self.hidden = true end
function Frame:SetAllPoints(region) self.on = region end
function Frame:SetPoint(_, region) self.on = region end
function Frame:SetCamera() error("a model without a head camera would show nothing") end
function Frame:GetTop() return self.on and self.on.top or self.top end
function Frame:GetBottom() return self.on and self.on.bottom or self.bottom end
local made = {}
function CreateFrame(kind, _, parent)
	local frame = setmetatable({ kind = kind, parent = parent }, Frame)
	made[#made + 1] = frame
	return frame
end
UIParent = CreateFrame("Frame")
-- A client draws a display on a visible frame only.
local drawn, dll = {}, true
C_Creature = { ShowDisplay = function(_, model, id) if not dll or id == 404 or not model:IsVisible() then return false end drawn[model] = id return true end }

do
	local file = assert(io.open(JOURNAL .. "DarkChaos_Fixups.lua", "rb"))
	local source = file:read("a")
	file:close()
	local cut = assert(source:find("--  2. Loot that arrives late", 1, true))
	assert(load(source:sub(1, cut - 1), "@DarkChaos_Fixups.lua"))()
end

local function Model(texture)
	for _, frame in ipairs(made) do if frame.kind == "DressUpModel" and frame.on == texture then return frame end end
end
local function Watcher()
	for _, frame in ipairs(made) do if frame.OnUpdate and frame.kind == "Frame" then return frame end end
end
ok(not Watcher(), "nothing runs every frame before a portrait needs it")

EncounterJournal = CreateFrame("Frame", nil, UIParent)
local scroll = CreateFrame("ScrollFrame", nil, EncounterJournal)
scroll.top, scroll.bottom = 500, 100
local child = CreateFrame("Frame", nil, scroll)
local function Portrait(parent, w, h, top)
	local button = CreateFrame("Button", nil, parent)
	button.level = 26
	local texture = button:CreateTexture()
	texture.w, texture.h, texture.top, texture.bottom = w, h, top, top - h
	return texture, button
end

print("inside a scroll frame")
local icon, header = Portrait(child, 26, 26, 400)
icon:SetPortrait(77029)
local model = Model(icon)
ok(model and model:GetParent() == scroll, "the model hangs on the scroll frame, not on its content")
ok(model:GetFrameLevel() == 31 and drawn[model] == 77029, "above its header, with the right creature")
ok(model:IsVisible() and icon.colour == 0 and not icon.path:find("BOSS%-Default"), "on a black disc instead of the red question mark")
local tick = Watcher().OnUpdate
ok(Watcher():GetParent() == EncounterJournal, "the watcher sleeps while the journal is closed")
icon.top, icon.bottom = 512, 486
tick()
ok(not model:IsShown(), "a row half out of view hides its creature")
icon.top, icon.bottom = 501, 475
drawn[model] = nil
tick()
ok(model:IsShown() and drawn[model] == 77029, "back in view: shown and drawn again")
icon.top, icon.bottom = 120, 94
tick()
ok(not model:IsShown(), "the lower edge counts too")
icon.top, icon.bottom = 400, 374
header:Hide()
tick()
ok(not model:IsShown(), "a folded header takes its creature along")
header:Show()
tick()
ok(model:IsShown(), "and brings it back")
baked[34023] = true
icon:SetPortrait(34023)
tick()
ok(not model:IsShown() and icon.colour == 1 and icon.path:find("34023"), "a baked picture replaces the creature, in its own colours")
icon:SetPortrait(77168)
ok(Model(icon) == model and model:IsShown() and drawn[model] == 77168, "one model for each portrait, used again")
icon:SetPortrait(404)
tick()
ok(not model:IsShown() and icon.colour == 1 and icon.path:find("BOSS%-Default"), "a display the client does not know: the question mark")
icon:SetPortrait(0)
tick()
ok(not model:IsShown() and icon.colour == 1 and icon.path:find("BOSS%-Default"), "nobody to show: the question mark")

print("boss buttons")
local banner = Portrait(child, 128, 64, 300)
banner:SetPortrait(999)
local boss = Model(banner)
ok(boss and boss:IsShown() and banner.colour == 0 and banner.path:find("BOSS%-Default"), "the creature stands on the black medallion")
baked["UI-EJ-BOSS-DC-998"], baked[997] = true, true
banner:SetPortrait(998)
ok(not boss:IsShown() and banner.colour == 1 and banner.path:find("BOSS%-DC%-998$"), "a photographed boss has a banner instead")
banner:SetPortrait(997)
ok(boss:IsShown() and drawn[boss] == 997, "a small portrait is no banner")
DCJournal.HidePortraitModel(banner)
banner:SetTexture("Interface\\EncounterJournal\\UI-EJ-BOSS-Chogall")
tick()
ok(not boss:IsShown() and banner.colour == 1, "a boss with a picture of its own shows no creature of the last page")
do
	local file = assert(io.open(JOURNAL .. "Custom_EncounterJournal.lua", "rb"))
	local source = file:read("a"):gsub("\r", "")
	file:close()
	local direct, cleared = 0, 0
	for _ in source:gmatch("bossButton%.creature:SetTexture%(") do direct = direct + 1 end
	for _ in source:gmatch("DCJournal%.HidePortraitModel%(bossButton%.creature%)\n%s*bossButton%.creature:SetTexture%(") do cleared = cleared + 1 end
	ok(direct == 2 and cleared == direct, "both boss lists clear the button first (" .. cleared .. " of " .. direct .. ")")
end

print("outside a scroll frame")
local tab, side = Portrait(EncounterJournal, 64, 64, 900)
tab:SetPortrait(5)
ok(Model(tab):GetParent() == side and Model(tab):IsShown(), "the model tab keeps the model on its button")
tick()
ok(Model(tab):IsShown(), "and nothing hides it")
print("models used again")
tab:SetPortrait(7)
tab:SetPortrait(8)
ok(Model(tab):IsShown() and drawn[Model(tab)] == 8, "a portrait used again shows the next creature")
DCJournal.HidePortraitModel(tab)
tab:SetPortrait(9)
ok(Model(tab):IsShown() and drawn[Model(tab)] == 9, "also after a page without one")
EncounterJournal:Hide()
tab:SetPortrait(10)
EncounterJournal:Show()
Model(tab):OnShow()     -- the client tells every frame that becomes visible with its parent
ok(Model(tab):IsShown() and drawn[Model(tab)] == 10 and tab.colour == 0, "a page prepared while the journal is closed is drawn when it opens")
dll = false
tab:SetPortrait(6)
ok(not Model(tab):IsShown() and tab.colour == 1 and tab.path:find("BOSS%-Default"), "a client that cannot draw it shows the question mark")

print(("RESULT: %d passed, %d failed"):format(pass, fail))
os.exit(fail == 0 and 0 or 1)
