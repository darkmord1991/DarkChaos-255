-- DarkChaos login screens: painted, animated backdrops and the selector in the login screen's top right corner.
--
-- A screen is either art (Interface\Glues\DCLogin\<art>_L/_R.blp, two halves of one 16:9 painting or what its own
-- BuildArt puts there, with animated layers drawn over it) or one of the game's own login models. AccountLogin.lua calls DCLoginScreens_Init from its
-- OnLoad; everything else lives here. Adding a screen: an entry in SCREENS with an id that was never used before.
--
-- The choice is saved in the CVar "readContest". Login screen Lua has no saved variables, SetCVar refuses names the
-- client did not register, and this one is registered, archived in Config.wtf and otherwise unused: the client tests it
-- only for 1 (contest rules accepted) and below 0. Values are SAVE_BASE + screen id, so both tests stay false, and
-- LOGO_STEP more for every logo after the first.

local ART_PATH = "Interface\\Glues\\DCLogin\\";
local MODEL_PATH = "Interface\\Glues\\Models\\";
local LEGION_MUSIC = "Sound\\music\\legion\\mus_70_kingdomswillburn_maintitle.mp3";

local SAVE_CVAR = "readContest";
local SAVE_BASE = 100;
local LOGO_STEP = 1000;
local RANDOM_ID = 99;
local DEFAULT_ID = 8;

local ART_ASPECT = 16 / 9;
local OVERSCAN = 1.05;			-- the art is this much larger than the screen, room for the parallax shift
local PARALLAX = 0.012;			-- shift of the art, in screen heights, with the cursor at the screen's edge
local PARALLAX_NEAR = 0.03;		-- the same for the particles, which float in front of it
local FADE_TIME = 0.8;
local CAPTION_FONT = "Fonts\\FRIZQT__.TTF";

local floor, max, min, pi = math.floor, math.max, math.min, math.pi;
local sin, cos, random = math.sin, math.cos, math.random;

local backdrop, curtain, near, panel;
local current;					-- the entry of SCREENS on display
local savedId;					-- what the player picked: a screen id or RANDOM_ID
local savedLogo = 1;			-- and which of LOGOS
local clock, fade = 0, 0;
local shiftX, shiftY = 0, 0;
local artWidth, artHeight = 0, 0;
local cells = {};

local function Range(low, high)
	return low + (high - low) * random();
end

local function Smooth(x)
	x = max(0, min(1, x));
	return x * x * (3 - 2 * x);
end

---------------------------------------------------------------------------------------------------------------------
-- Layers: textures placed in fractions of the art, (0, 0) its top left corner
---------------------------------------------------------------------------------------------------------------------

local function PlaceLayer(layer)
	layer:ClearAllPoints();
	layer:SetPoint("TOPLEFT", backdrop, "TOPLEFT", layer.x0 * artWidth, -layer.y0 * artHeight);
	layer:SetWidth((layer.x1 - layer.x0) * artWidth);
	layer:SetHeight((layer.y1 - layer.y0) * artHeight);
end

local function AddLayer(screen, file, drawLayer, x0, y0, x1, y1, additive)
	local layer = screen.frame:CreateTexture(nil, drawLayer);
	layer:SetTexture(ART_PATH .. file);
	if ( additive ) then
		layer:SetBlendMode("ADD");
	end
	layer.x0, layer.y0, layer.x1, layer.y1 = x0, y0, x1, y1;
	PlaceLayer(layer);
	tinsert(screen.layers, layer);
	return layer;
end

-- A soft round light; the radius is in art heights
local function AddLight(screen, x, y, radius, r, g, b)
	local half = radius / ART_ASPECT;
	local light = AddLayer(screen, "fx_glow", "ARTWORK", x - half, y - radius, x + half, y + radius, true);
	light:SetVertexColor(r, g, b);
	return light;
end

-- Turns the image counter-clockwise inside its rectangle
local function RotateLayer(layer, angle)
	local c, s = 0.5 * cos(angle), 0.5 * sin(angle);
	layer:SetTexCoord(0.5 - c + s, 0.5 - s - c, 0.5 - c - s, 0.5 - s + c, 0.5 + c + s, 0.5 + s - c, 0.5 + c - s, 0.5 + s + c);
end

---------------------------------------------------------------------------------------------------------------------
-- Drifting smoke and mist: wide soft textures that cross the screen and start over
---------------------------------------------------------------------------------------------------------------------

local function AddSmoke(screen, count, y0, y1, width, r, g, b, alpha, speed)
	for i = 1, count do
		local smoke = AddLayer(screen, "fx_smoke", "OVERLAY", 0, y0, width, y1);
		smoke:SetVertexColor(r, g, b);
		smoke:SetAlpha(alpha);
		smoke.start = (i - 1) / count;
		smoke.speed = speed * (0.8 + 0.4 * i / count);
		smoke.span = width;
		if ( i % 2 == 0 ) then
			smoke:SetTexCoord(1, 0, 0, 1);
		end
		tinsert(screen.smoke, smoke);
	end
end

local function UpdateSmoke(screen)
	for i = 1, #screen.smoke do
		local smoke = screen.smoke[i];
		local x = (smoke.start + clock * smoke.speed) % 1;
		x = -smoke.span + x * (1 + smoke.span);
		smoke:SetPoint("TOPLEFT", backdrop, "TOPLEFT", x * artWidth, -smoke.y0 * artHeight);
	end
end

---------------------------------------------------------------------------------------------------------------------
-- Particles. Each screen has a spawn and a move function; positions are fractions of the art, sizes are in UI units
---------------------------------------------------------------------------------------------------------------------

local particles = {};

local function ShowParticles(screen)
	local count = screen and screen.particles or 0;
	for i = 1, count do
		if ( not particles[i] ) then
			particles[i] = near:CreateTexture(nil, "ARTWORK");
			particles[i]:SetTexture(ART_PATH .. "fx_ember");
			particles[i]:SetBlendMode("ADD");
		end
		local p = particles[i];
		screen.Spawn(p);
		p.age = p.life * random();	-- not all born at once
		p:Show();
	end
	for i = count + 1, #particles do
		particles[i]:Hide();
	end
end

local function UpdateParticles(screen, elapsed)
	for i = 1, screen.particles or 0 do
		local p = particles[i];
		p.age = p.age + elapsed;
		if ( p.age >= p.life ) then
			screen.Spawn(p);
			p.age = 0;
		end
		local x, y, size, alpha = screen.Move(p, elapsed);
		p:SetPoint("CENTER", near, "TOPLEFT", x * artWidth, -y * artHeight);
		p:SetWidth(size);
		p:SetHeight(size);
		p:SetAlpha(max(0, min(1, alpha)));
	end
end

-- 0 at birth and death, 1 in between
local function LifeFade(p)
	local t = p.age / p.life;
	return min(1, t * 5) * min(1, (1 - t) * 3);
end

---------------------------------------------------------------------------------------------------------------------
-- The Rift: a turning portal that draws embers in and throws lightning
---------------------------------------------------------------------------------------------------------------------

local RIFT_X, RIFT_Y = 0.5, 0.42627;

local rift = { id = 1, name = "The Rift", art = "rift", music = LEGION_MUSIC, particles = 60 };

function rift.Build(self)
	local halfWidth, halfHeight = 0.10706, 0.18219;
	self.vortex = AddLayer(self, "rift_vortex", "BORDER",
		RIFT_X - halfWidth, RIFT_Y - halfHeight, RIFT_X + halfWidth, RIFT_Y + halfHeight);
	-- The same disc again, smaller and faster: the middle seems to run ahead of the rim
	self.core = AddLayer(self, "rift_vortex", "ARTWORK",
		RIFT_X - halfWidth * 0.7, RIFT_Y - halfHeight * 0.7, RIFT_X + halfWidth * 0.7, RIFT_Y + halfHeight * 0.7, true);
	self.glow = AddLight(self, RIFT_X, RIFT_Y, 0.42, 1, 0.42, 0.2);
	self.flash = AddLight(self, RIFT_X, RIFT_Y, 0.8, 0.75, 0.35, 0.9);
	self.bolts = {
		AddLayer(self, "rift_glow1", "OVERLAY", 0.20727, 0.07596, 0.61044, 0.737, true),
		AddLayer(self, "rift_glow2", "OVERLAY", 0.4255, 0.1417, 0.55679, 0.73607, true),
		AddLayer(self, "rift_glow3", "OVERLAY", 0.40675, 0.02967, 0.69293, 0.75181, true),
		AddLayer(self, "rift_glow4", "OVERLAY", 0.2229, 0.02133, 0.67502, 0.59348, true),
	};
	for i = 1, #self.bolts do
		self.bolts[i]:SetAlpha(0);
	end
	self.strike, self.strikeAge, self.nextStrike = 1, 10, 1.5;
	AddSmoke(self, 3, 0.66, 1.06, 0.8, 0.34, 0.16, 0.42, 0.28, 0.012);
end

function rift.Update(self, elapsed)
	RotateLayer(self.vortex, clock * 0.2);
	RotateLayer(self.core, clock * 0.42);
	self.core:SetAlpha(0.1 + 0.05 * sin(clock * 1.7));

	self.strikeAge = self.strikeAge + elapsed;
	self.nextStrike = self.nextStrike - elapsed;
	if ( self.nextStrike <= 0 ) then
		self.bolts[self.strike]:SetAlpha(0);
		self.strike = self.strike % #self.bolts + random(1, #self.bolts - 1);
		if ( self.strike > #self.bolts ) then
			self.strike = self.strike - #self.bolts;
		end
		self.strikeAge = 0;
		-- Now and then a second strike follows at once
		self.nextStrike = random() < 0.3 and Range(0.35, 0.6) or Range(2, 5.5);
	end
	local power = max(0, 1 - self.strikeAge / 0.55);
	self.bolts[self.strike]:SetAlpha(power > 0 and min(1, power * Range(0.75, 1.5)) or 0);
	self.flash:SetAlpha(0.3 * power * power);
	self.glow:SetAlpha(0.07 + 0.04 * sin(clock * 0.9) + 0.02 * sin(clock * 2.3) + 0.15 * power);
end

function rift.Spawn(p)
	p.angle = Range(0, 2 * pi);
	p.radius = Range(0.35, 0.95);
	p.life = p.radius * Range(9, 13);
	p.reach = p.radius;
	p.size = Range(5, 13);
	p:SetVertexColor(1, Range(0.35, 0.7), Range(0.15, 0.4));
end

function rift.Move(p, elapsed)
	-- Slow far out, faster and tighter towards the middle
	local left = 1 - p.age / p.life;
	p.radius = 0.03 + (p.reach - 0.03) * left ^ 0.7;
	p.angle = p.angle - elapsed * 0.16 / (p.radius + 0.08);
	local x = RIFT_X + cos(p.angle) * p.radius / ART_ASPECT;
	local y = RIFT_Y + sin(p.angle) * p.radius;
	return x, y, p.size * (0.35 + 0.65 * left), LifeFade(p) * 0.85;
end

---------------------------------------------------------------------------------------------------------------------
-- Ashen Citadel: running lava, rising embers, smoke
---------------------------------------------------------------------------------------------------------------------

local citadel = { id = 2, name = "Ashen Citadel", art = "citadel", music = "GS_BurningCrusade", particles = 70 };

function citadel.Build(self)
	self.lava1 = AddLayer(self, "citadel_lava1", "BORDER", 0.36583, 0.39593, 0.74667, 1);
	self.lava2 = AddLayer(self, "citadel_lava2", "ARTWORK", 0.36635, 0.40056, 0.74719, 1);
	self.fall = AddLight(self, 0.485, 0.66, 0.3, 1, 0.4, 0.08);
	self.pool = AddLight(self, 0.53, 0.98, 0.4, 1, 0.35, 0.05);
	self.keep = AddLight(self, 0.5, 0.36, 0.34, 1, 0.45, 0.12);
	AddSmoke(self, 3, 0.36, 0.7, 0.7, 0.24, 0.09, 0.05, 0.34, 0.014);
	AddSmoke(self, 2, 0.74, 1.08, 0.9, 0.2, 0.07, 0.04, 0.36, 0.02);
end

function citadel.Update(self)
	-- The painting holds three states of the lava: base, lava1 over it, lava2 over both
	local phase = (clock / 1.5) % 3;
	self.lava1:SetAlpha(phase < 2 and Smooth(phase) or 0);
	self.lava2:SetAlpha(phase < 1 and 0 or phase < 2 and Smooth(phase - 1) or Smooth(3 - phase));
	self.fall:SetAlpha(0.2 + 0.05 * sin(clock * 2.1) + 0.03 * sin(clock * 5.3));
	self.pool:SetAlpha(0.22 + 0.06 * sin(clock * 1.3 + 1) + 0.03 * sin(clock * 4.1));
	self.keep:SetAlpha(0.1 + 0.05 * sin(clock * 0.7));
end

function citadel.Spawn(p)
	-- Half of them leave the lava, the rest drift in from everywhere
	if ( random() < 0.5 ) then
		p.x, p.y = Range(0.4, 0.68), Range(0.7, 1.02);
	else
		p.x, p.y = Range(-0.02, 1.02), Range(0.55, 1.05);
	end
	p.life = Range(4, 9);
	p.rise = Range(0.05, 0.13);
	p.wind = Range(0.005, 0.03);
	p.sway = Range(0, 2 * pi);
	p.size = Range(4, 12);
	p:SetVertexColor(1, Range(0.35, 0.65), Range(0.05, 0.2));
end

function citadel.Move(p, elapsed)
	p.y = p.y - p.rise * elapsed;
	p.x = p.x + (p.wind + 0.02 * sin(p.sway + p.age * 1.6)) * elapsed;
	return p.x, p.y, p.size, LifeFade(p) * (0.75 + 0.25 * sin(p.sway + p.age * 9));
end

---------------------------------------------------------------------------------------------------------------------
-- The Black Sun: northern lights over the ice, a pulsing crack in the sun, drifting motes
---------------------------------------------------------------------------------------------------------------------

local SUN_X, SUN_Y = 0.5, 0.367;

local blacksun = { id = 3, name = "The Black Sun", art = "blacksun", music = "GS_LichKing", particles = 55 };

function blacksun.Build(self)
	self.aurora = {};
	for i = 1, 4 do
		self.aurora[i] = AddLayer(self, "blacksun_glow" .. i, "BORDER", 0, 0, 1, 0.5, true);
	end
	self.corona = AddLight(self, SUN_X, SUN_Y, 0.62, 0.15, 0.6, 0.62);
	self.crack = AddLight(self, SUN_X, SUN_Y, 0.17, 1, 0.1, 0.05);
	AddSmoke(self, 3, 0.62, 1, 0.85, 0.3, 0.62, 0.66, 0.16, 0.012);
	AddSmoke(self, 2, 0.8, 1.1, 1, 0.24, 0.52, 0.58, 0.2, 0.019);
end

function blacksun.Update(self)
	local phase = (clock / 5) % 4;
	for i = 1, 4 do
		local distance = math.abs(phase - (i - 1));
		distance = min(distance, 4 - distance);
		self.aurora[i]:SetAlpha(Smooth(1 - distance) * (0.85 + 0.15 * sin(clock * 0.8 + i)));
	end
	self.corona:SetAlpha(0.14 + 0.05 * sin(clock * 0.6));
	-- A heartbeat: two quick beats, then a rest
	local beat = clock % 3.2;
	local pulse = max(0, 1 - math.abs(beat - 0.25) / 0.3) + 0.7 * max(0, 1 - math.abs(beat - 0.8) / 0.45);
	self.crack:SetAlpha(0.2 + 0.4 * min(1, pulse));
end

function blacksun.Spawn(p)
	p.x, p.y = Range(-0.02, 1.02), Range(0.15, 1.02);
	p.life = Range(6, 12);
	p.rise = Range(0.004, 0.025);
	p.wind = Range(-0.012, 0.012);
	p.sway = Range(0, 2 * pi);
	p.size = Range(4, 10);
	p:SetVertexColor(Range(0.45, 0.8), 1, 1);
end

function blacksun.Move(p, elapsed)
	p.y = p.y - p.rise * elapsed;
	p.x = p.x + (p.wind + 0.008 * sin(p.sway + p.age * 0.9)) * elapsed;
	return p.x, p.y, p.size, LifeFade(p) * (0.5 + 0.4 * sin(p.sway + p.age * 2.4));
end

---------------------------------------------------------------------------------------------------------------------
-- The level areas, in the order they are played. The two screens below show all of them
---------------------------------------------------------------------------------------------------------------------

local AREAS = {
	{ name = "Azshara Crater", levels = "Level 1 - 80", r = 1, g = 0.62, b = 0.3 },
	{ name = "The Sundered Wilds", levels = "Level 80 - 130", r = 0.55, g = 0.45, b = 1 },
	{ name = "The Fallen Kingdom", levels = "Level 130 - 160", r = 0.35, g = 0.9, b = 0.7 },
	{ name = "Uldum", levels = "Level 160 - 170", r = 1, g = 0.8, b = 0.45 },
	{ name = "Twilight Highlands", levels = "Level 170 - 190", r = 0.85, g = 0.4, b = 1 },
	{ name = "Pandaria", levels = "Level 190 - 230", r = 0.4, g = 0.9, b = 0.85 },
	{ name = "The Broken Isles", levels = "Level 230 - 255", r = 0.4, g = 1, b = 0.25 },
};

-- 4:3 and the like: the logo and the login box take up much more of the width there
local function IsNarrow()
	return backdrop.screenWidth < 1.5 * backdrop.screenHeight;
end

local function CreateCaption(parent, nameSize, levelSize)
	local caption = CreateFrame("Frame", nil, parent);
	caption:SetWidth(10);
	caption:SetHeight(10);
	caption.name = caption:CreateFontString(nil, "OVERLAY", "GlueFontNormalLarge");
	caption.name:SetFont(CAPTION_FONT, nameSize, "OUTLINE");
	caption.name:SetShadowOffset(2, -2);
	caption.name:SetTextColor(1, 0.86, 0.5);
	caption.name:SetPoint("BOTTOM", caption, "CENTER", 0, 1);
	caption.levels = caption:CreateFontString(nil, "OVERLAY", "GlueFontNormal");
	caption.levels:SetFont(CAPTION_FONT, levelSize, "OUTLINE");
	caption.levels:SetShadowOffset(2, -2);
	caption.levels:SetPoint("TOP", caption, "CENTER", 0, -2);
	return caption;
end

local function SetCaption(caption, area)
	if ( caption.area ~= area ) then
		caption.area = area;
		caption.name:SetText(area.name);
		caption.levels:SetText(area.levels);
		caption.levels:SetTextColor(0.5 + 0.5 * area.r, 0.5 + 0.5 * area.g, 0.5 + 0.5 * area.b);
	end
end

---------------------------------------------------------------------------------------------------------------------
-- Seven Realms: every level area in a shard of its own with its name on it, black cracks with fel light between them.
-- The shards light up in turn
---------------------------------------------------------------------------------------------------------------------

local REALM_TIME = 4.5;
local REALM_CAPTION_Y = 0.455;	-- one line for all names, right above the login box
-- The landmark (x, y) and the caption (x) of each shard
local REALMS = {
	{ 0.085, 0.47, 0.087 }, { 0.225, 0.42, 0.222 }, { 0.37, 0.4, 0.366 }, { 0.517, 0.36, 0.5 },
	{ 0.655, 0.42, 0.652 }, { 0.8, 0.42, 0.798 }, { 0.935, 0.42, 0.909 },
};

-- fitWidth: on screens narrower than 16:9 the art is squeezed, not cut, or the first and the last realm would be gone
local realms = { id = 8, name = "Seven Realms", art = "realms", music = LEGION_MUSIC, particles = 60, fitWidth = true };

function realms.Build(self)
	self.rift = AddLayer(self, "realms_glow", "BORDER", 0, 0, 1, 1, true);
	self.lights = {};
	for i = 1, #REALMS do
		local area, place = AREAS[i], REALMS[i];
		self.lights[i] = AddLight(self, place[1], place[2], 0.36, area.r, area.g, area.b);
		self.lights[i]:SetAlpha(0);
	end
	AddSmoke(self, 3, 0.74, 1.1, 0.85, 0.1, 0.3, 0.12, 0.24, 0.012);
	self.captions = {};
	for i = 1, #REALMS do
		self.captions[i] = CreateCaption(self.frame, 17, 13);
		SetCaption(self.captions[i], AREAS[i]);
	end
	self.turn, self.turnAge, self.surge = (time() + random(1, #REALMS)) % #REALMS + 1, 0, 0;
end

function realms.Update(self, elapsed)
	self.turnAge = self.turnAge + elapsed;
	if ( self.turnAge >= REALM_TIME ) then
		self.lights[self.turn]:SetAlpha(0);
		self.turn = self.turn % #REALMS + 1;
		self.turnAge = 0;
		self.surge = 1;
	end
	local power = Smooth(self.turnAge / 0.9) * Smooth((REALM_TIME - self.turnAge) / 0.9);
	self.lights[self.turn]:SetAlpha(0.34 * power);

	-- All names stay up, the one of the lit shard a little brighter; smaller on 4:3, where the shards are narrow
	local narrow = IsNarrow();
	for i = 1, #REALMS do
		local caption = self.captions[i];
		if ( caption.narrow ~= narrow ) then
			caption.narrow = narrow;
			caption.name:SetFont(CAPTION_FONT, narrow and 13 or 17, "OUTLINE");
			caption.levels:SetFont(CAPTION_FONT, narrow and 11 or 13, "OUTLINE");
		end
		caption:SetPoint("CENTER", backdrop, "TOPLEFT", REALMS[i][3] * artWidth, -REALM_CAPTION_Y * artHeight);
		caption:SetAlpha(i == self.turn and 0.9 + 0.1 * power or 0.9);
	end

	-- The rift breathes, and flares up when the light moves on
	self.surge = max(0, self.surge - elapsed / 0.8);
	self.rift:SetAlpha(0.32 + 0.14 * sin(clock * 1.1) + 0.06 * sin(clock * 3.7) + 0.45 * self.surge * self.surge);
end

function realms.Spawn(p)
	p.x, p.y = Range(-0.02, 1.02), Range(0.35, 1.04);
	p.life = Range(5, 10);
	p.rise = Range(0.02, 0.07);
	p.wind = Range(0.002, 0.012);
	p.sway = Range(0, 2 * pi);
	p.size = Range(4, 10);
	p:SetVertexColor(Range(0.35, 0.75), 1, Range(0.1, 0.35));
end

realms.Move = citadel.Move;

---------------------------------------------------------------------------------------------------------------------
-- The Road to 255: one long picture that leads through the level areas, longer than the screen by far
---------------------------------------------------------------------------------------------------------------------

local ROAD_TILES = 9;			-- road_1 .. road_9, each as wide as the art is high
local ROAD_SPEED = 0.045;		-- art heights a second
local ROAD_EASE = 0.5;			-- it slows down this close to either end, then turns back
-- Where each area's landmark stands, in art heights from the left, and which of AREAS it is
local ROAD_STOPS = {
	{ 0.9, 1 }, { 1.72, 2 }, { 2.6, 3 }, { 3.53, 4 }, { 4.82, 5 }, { 5.8, 6 }, { 6.93, 6 }, { 8.1, 7 },
};

local road = { id = 9, name = "The Road to 255", art = "road", music = LEGION_MUSIC, particles = 45 };

function road.BuildArt(self)
	self.tiles = {};
	for i = 1, ROAD_TILES do
		self.tiles[i] = AddLayer(self, "road_" .. i, "BACKGROUND", 0, 0, 1 / ART_ASPECT, 1);
	end
end

function road.Build(self)
	AddSmoke(self, 3, 0.7, 1.08, 0.9, 0.62, 0.6, 0.72, 0.16, 0.014);
	-- Quiet ground for the logo, the login box and the bottom row, whatever passes behind them
	self.veil = AddLayer(self, "fx_veil", "ARTWORK", 0, 0, 1, 1);
	self.caption = CreateCaption(self.frame, 27, 17);
	-- Every start sets out from another area; see RandomScreen for the clock in it
	self.position = ROAD_STOPS[(time() + random(1, #ROAD_STOPS)) % #ROAD_STOPS + 1][1] - ART_ASPECT / 2;
	self.direction = 1;
	self:Update(0);
end

function road.Update(self, elapsed)
	local length = ROAD_TILES - ART_ASPECT;
	self.position = max(0, min(length, self.position));
	local left = self.direction > 0 and length - self.position or self.position;
	local start = self.direction > 0 and self.position or length - self.position;
	if ( left < 0.002 ) then
		self.direction = -self.direction;
	else
		local ease = min(1, left / ROAD_EASE) * min(1, (start + 0.02) / ROAD_EASE);
		self.position = self.position + self.direction * ROAD_SPEED * max(0.06, ease) * elapsed;
	end
	for i = 1, ROAD_TILES do
		local tile, x = self.tiles[i], i - 1 - self.position;
		tile:SetPoint("TOPLEFT", backdrop, "TOPLEFT", x * artHeight, 0);
		if ( x > -1 and x < ART_ASPECT ) then
			tile:Show();
		else
			tile:Hide();
		end
	end

	-- The landmark next to the middle of the screen names the area; two of them in one area keep the caption up
	local middle = self.position + ART_ASPECT / 2;
	local near1, near2, area1, area2 = 99, 99;
	for i = 1, #ROAD_STOPS do
		local distance = math.abs(ROAD_STOPS[i][1] - middle);
		if ( distance < near1 ) then
			near2, area2 = near1, area1;
			near1, area1 = distance, ROAD_STOPS[i][2];
		elseif ( distance < near2 ) then
			near2, area2 = distance, ROAD_STOPS[i][2];
		end
	end
	local clear = 1;
	if ( area1 ~= area2 ) then
		clear = Smooth((near2 - near1) / 0.22);
	end
	SetCaption(self.caption, AREAS[area1]);
	self.caption:SetAlpha(clear);
	-- Below the logo where the screen is too narrow for both side by side
	self.caption:SetPoint("CENTER", AccountLogin, "TOP", 0, (IsNarrow() and -0.26 or -0.085) * backdrop.screenHeight);
end

function road.Spawn(p)
	local area = road.caption.area or AREAS[1];
	p.x, p.y = Range(-0.02, 1.05), Range(0.2, 1.02);
	p.life = Range(6, 12);
	p.rise = Range(0.004, 0.025);
	p.wind = Range(-0.05, -0.02);
	p.sway = Range(0, 2 * pi);
	p.size = Range(4, 9);
	p:SetVertexColor(area.r, area.g, area.b);
end

function road.Move(p, elapsed)
	p.y = p.y - p.rise * elapsed;
	p.x = p.x + (p.wind * road.direction + 0.008 * sin(p.sway + p.age * 0.9)) * elapsed;
	return p.x, p.y, p.size, LifeFade(p) * (0.5 + 0.35 * sin(p.sway + p.age * 2.1));
end

---------------------------------------------------------------------------------------------------------------------

local SCREENS = {
	realms,
	road,
	rift,
	citadel,
	blacksun,
	{ id = 4, name = "Legion", thumb = "thumb_legion", music = LEGION_MUSIC,
		model = MODEL_PATH .. "UI_MainMenu_Legion\\UI_MainMenu_Legion.m2" },
	{ id = 5, name = "Wrath of the Lich King", thumb = "thumb_wrath", music = "GS_LichKing",
		model = MODEL_PATH .. "UI_MainMenu_Northrend\\UI_MainMenu_Northrend.m2" },
	{ id = 6, name = "The Burning Crusade", thumb = "thumb_crusade", music = "GS_BurningCrusade",
		model = MODEL_PATH .. "UI_MainMenu_BurningCrusade\\UI_MainMenu_BurningCrusade.m2" },
	{ id = 7, name = "Classic", thumb = "thumb_classic", music = "GS_Retail",
		model = MODEL_PATH .. "UI_MainMenu\\UI_MainMenu.m2" },
};

local function FindScreen(id)
	for i = 1, #SCREENS do
		if ( SCREENS[i].id == id ) then
			return SCREENS[i];
		end
	end
end

-- Any screen but the one on display. The clock is in it because random() alone returns the same numbers after every
-- start: nothing seeds it before the login screen
local function RandomScreen()
	local index = (time() + random(1, #SCREENS)) % #SCREENS + 1;
	if ( SCREENS[index] == current ) then
		index = index % #SCREENS + 1;
	end
	return SCREENS[index];
end

---------------------------------------------------------------------------------------------------------------------
-- The logo. The loading screens have the first one painted in, whichever is picked here
---------------------------------------------------------------------------------------------------------------------

local LOGOS = {
	{ name = "World of Warcraft", file = "Interface\\Glues\\Common\\Glues-WoW-WotLKLogo", width = 380, height = 190, y = -2 },
	{ name = "Dark Chaos", file = ART_PATH .. "logo_chaos", width = 390, height = 195, y = 2 },
};

local function ShowLogo()
	local logo = LOGOS[savedLogo];
	AccountLoginLogo:SetTexture(logo.file);
	AccountLoginLogo:SetWidth(logo.width);
	AccountLoginLogo:SetHeight(logo.height);
	AccountLoginLogo:ClearAllPoints();
	AccountLoginLogo:SetPoint("TOPLEFT", AccountLoginUI, "TOPLEFT", 0, logo.y);
	-- Those two are not loaded yet when the login screen sets itself up
	if ( CharacterSelectLogo ) then
		CharacterSelectLogo:SetTexture(logo.file);
	end
	if ( CharacterCreateLogo ) then
		CharacterCreateLogo:SetTexture(logo.file);
	end
	if ( DCLoginLogoButton ) then
		DCLoginLogoButton:SetText("Logo: " .. logo.name);
	end
end

---------------------------------------------------------------------------------------------------------------------

local function LoadChoice()
	local ok, value = pcall(GetCVar, SAVE_CVAR);
	value = ok and tonumber(value) or 0;
	local id = value % LOGO_STEP - SAVE_BASE;
	if ( id ~= RANDOM_ID and not FindScreen(id) ) then
		savedId, savedLogo = DEFAULT_ID, 1;
		return;
	end
	savedId, savedLogo = id, floor(value / LOGO_STEP) + 1;
	if ( not LOGOS[savedLogo] ) then
		savedLogo = 1;
	end
end

local function SaveChoice()
	pcall(SetCVar, SAVE_CVAR, SAVE_BASE + savedId + LOGO_STEP * (savedLogo - 1));
end

local function BuildScreen(screen)
	screen.layers, screen.smoke = {}, {};
	screen.frame = CreateFrame("Frame", nil, backdrop);
	screen.frame:SetAllPoints(backdrop);
	screen.frame:SetFrameLevel(backdrop:GetFrameLevel() + 1);
	if ( screen.BuildArt ) then
		screen:BuildArt();
	else
		AddLayer(screen, screen.art .. "_L", "BACKGROUND", 0, 0, 0.5, 1);
		AddLayer(screen, screen.art .. "_R", "BACKGROUND", 0.5, 0, 1, 1);
	end
	screen:Build();
end

-- One frame per model, not AccountLogin's own: a hidden frame neither draws its model nor plays its sounds, and a
-- ModelFFX that shall show nothing again cannot have its model removed (ClearModel on one crashes the client)
local function BuildModel(screen)
	local frame = CreateFrame("ModelFFX", nil, AccountLogin);
	frame:SetFrameLevel(backdrop:GetFrameLevel());
	frame:SetAllPoints(AccountLogin);
	frame:SetFogColor(0.25, 0.06, 0.015);
	frame:SetFogNear(0);
	frame:SetFogFar(1200);
	frame:SetGlow(0.08);
	frame:SetModel(screen.model);
	frame:SetCamera(0);
	frame:SetSequence(0);
	screen.frame = frame;
end

-- The art covers the whole screen, past the 16:9 area GlueParent keeps to on wider ones
local function FitBackdrop()
	local width, height = GetScreenWidth(), GetScreenHeight();
	local fitWidth = current and current.fitWidth;
	if ( backdrop.screenWidth == width and backdrop.screenHeight == height and backdrop.fitWidth == fitWidth ) then
		return;
	end
	backdrop.screenWidth, backdrop.screenHeight, backdrop.fitWidth = width, height, fitWidth;
	artHeight = max(height, width / ART_ASPECT) * OVERSCAN;
	artWidth = fitWidth and width * OVERSCAN or artHeight * ART_ASPECT;
	backdrop:SetWidth(artWidth);
	backdrop:SetHeight(artHeight);
	near:SetWidth(artWidth);
	near:SetHeight(artHeight);
	curtain:SetWidth(artWidth);
	curtain:SetHeight(artHeight);
	for i = 1, #SCREENS do
		local layers = SCREENS[i].layers;
		for j = 1, layers and #layers or 0 do
			PlaceLayer(layers[j]);
		end
	end
end

local function ShowScreen(screen, playMusic)
	if ( current and current.frame ) then
		current.frame:Hide();
	end
	current = screen;
	FitBackdrop();
	if ( not screen.frame ) then
		if ( screen.art ) then
			BuildScreen(screen);
		else
			BuildModel(screen);
		end
	end
	screen.frame:Show();
	ShowParticles(screen);
	fade = 0;
	curtain:SetAlpha(1);

	if ( CurrentGlueMusic ~= screen.music ) then
		CurrentGlueMusic = screen.music;
		if ( playMusic ) then
			StopGlueMusic();
			PlayGlueMusic(CurrentGlueMusic);
		end
	end
end

local function Backdrop_OnUpdate(self, elapsed)
	elapsed = min(elapsed, 0.1);	-- a loading hitch must not make everything jump
	clock = clock + elapsed;
	FitBackdrop();

	if ( fade < 1 ) then
		fade = min(1, fade + elapsed / FADE_TIME);
		curtain:SetAlpha(1 - Smooth(fade));
	end
	if ( not current.art ) then
		return;
	end

	-- The art leans away from the cursor, the particles in front of it a little more
	local x, y = GetCursorPosition();
	x = max(-1, min(1, 2 * x / self.screenWidth - 1));
	y = max(-1, min(1, 2 * y / self.screenHeight - 1));
	local ease = min(1, elapsed * 3);
	shiftX = shiftX + (x - shiftX) * ease;
	shiftY = shiftY + (y - shiftY) * ease;
	local far, close = -PARALLAX * self.screenHeight, -PARALLAX_NEAR * self.screenHeight;
	self:SetPoint("CENTER", shiftX * far, shiftY * far);
	near:SetPoint("CENTER", AccountLogin, "CENTER", shiftX * close, shiftY * close);

	current:Update(elapsed);
	UpdateSmoke(current);
	UpdateParticles(current, elapsed);
end

---------------------------------------------------------------------------------------------------------------------
-- The selector
---------------------------------------------------------------------------------------------------------------------

local BUTTON_WIDTH, BUTTON_HEIGHT = 200, 28;	-- wide enough for the longest logo name
local CELL_WIDTH, CELL_HEIGHT, CELL_GAP, PANEL_EDGE, PANEL_HEAD = 152, 86, 6, 14, 38;

local PANEL_BACKDROP = {
	bgFile = "Interface\\Tooltips\\UI-Tooltip-Background",
	edgeFile = "Interface\\Tooltips\\UI-Tooltip-Border",
	tile = true, tileSize = 16, edgeSize = 16,
	insets = { left = 4, right = 4, top = 4, bottom = 4 },
};
local CELL_BACKDROP = {
	edgeFile = "Interface\\Tooltips\\UI-Tooltip-Border",
	edgeSize = 12,
};

local function UpdateCells()
	for i = 1, #cells do
		local cell = cells[i];
		local chosen = cell.id == savedId;
		if ( chosen ) then
			cell.border:SetBackdropBorderColor(1, 0.75, 0.2);
			cell.label:SetTextColor(1, 0.82, 0);
		elseif ( cell.hover ) then
			cell.border:SetBackdropBorderColor(0.95, 0.4, 0.2);
			cell.label:SetTextColor(1, 1, 1);
		else
			cell.border:SetBackdropBorderColor(0.4, 0.34, 0.3);
			cell.label:SetTextColor(0.85, 0.8, 0.72);
		end
		-- With "Random" picked, the screen it landed on is marked too, only fainter
		if ( not chosen and cell.id == current.id ) then
			cell.border:SetBackdropBorderColor(0.75, 0.6, 0.3);
		end
	end
end

local function Cell_OnClick(self)
	PlaySound("igMainMenuOptionCheckBoxOn");
	local screen = self.id == RANDOM_ID and RandomScreen() or FindScreen(self.id);
	savedId = self.id;
	SaveChoice();
	if ( screen ~= current ) then
		ShowScreen(screen, true);
	end
	UpdateCells();
end

local function AddCell(index, id, name, file)
	local cell = CreateFrame("Button", "DCLoginScreenCell" .. index, panel);
	cell.id = id;
	cell:SetWidth(CELL_WIDTH);
	cell:SetHeight(CELL_HEIGHT);
	cell:SetPoint("TOPLEFT", PANEL_EDGE + (index - 1) % 2 * (CELL_WIDTH + CELL_GAP),
		-PANEL_HEAD - floor((index - 1) / 2) * (CELL_HEIGHT + CELL_GAP));

	local picture = cell:CreateTexture(nil, "BACKGROUND");
	picture:SetTexture(ART_PATH .. file);
	picture:SetPoint("TOPLEFT", 3, -3);
	picture:SetPoint("BOTTOMRIGHT", -3, 3);

	local strip = cell:CreateTexture(nil, "BORDER");
	strip:SetTexture(0, 0, 0, 0.65);
	strip:SetPoint("BOTTOMLEFT", 3, 3);
	strip:SetPoint("BOTTOMRIGHT", -3, 3);
	strip:SetHeight(18);

	cell.label = cell:CreateFontString(nil, "ARTWORK", "GlueFontNormalSmall");
	cell.label:SetPoint("CENTER", strip, "CENTER", 0, 0);
	cell.label:SetText(name);

	cell.border = CreateFrame("Frame", nil, cell);
	cell.border:SetAllPoints(cell);
	cell.border:SetBackdrop(CELL_BACKDROP);

	cell:SetScript("OnEnter", function(self) self.hover = true; UpdateCells(); end);
	cell:SetScript("OnLeave", function(self) self.hover = nil; UpdateCells(); end);
	cell:SetScript("OnClick", Cell_OnClick);
	tinsert(cells, cell);
end

local function CreatePanel()
	panel = CreateFrame("Frame", "DCLoginScreenPanel", AccountLoginUI);
	panel:SetFrameStrata("HIGH");
	panel:EnableMouse(true);		-- clicks between the pictures stay in the panel
	panel:SetPoint("TOPRIGHT", DCLoginLogoButton, "BOTTOMRIGHT", 0, -6);
	panel:SetBackdrop(PANEL_BACKDROP);
	panel:SetBackdropColor(0.05, 0.02, 0.02, 0.92);
	panel:SetBackdropBorderColor(0.55, 0.42, 0.28);
	panel:SetScript("OnHide", panel.Hide);	-- closed, not only out of sight, once another screen takes over
	panel:Hide();

	local title = panel:CreateFontString(nil, "ARTWORK", "GlueFontNormal");
	title:SetPoint("TOP", 0, -13);
	title:SetText("Choose your login screen");

	for i = 1, #SCREENS do
		local screen = SCREENS[i];
		AddCell(i, screen.id, screen.name, screen.thumb or "thumb_" .. screen.art);
	end
	AddCell(#SCREENS + 1, RANDOM_ID, "Random at every start", "thumb_random");

	local rows = floor((#cells + 1) / 2);
	panel:SetWidth(2 * PANEL_EDGE + 2 * CELL_WIDTH + CELL_GAP);
	panel:SetHeight(PANEL_HEAD + rows * CELL_HEIGHT + (rows - 1) * CELL_GAP + PANEL_EDGE);
end

-- Fel green for the one button that leads on, like Login; the others have the black steel of the glue templates
local function SkinMainButton(button)
	if ( not button ) then
		return;
	end
	local file = ART_PATH .. "button_main_";
	button:SetNormalTexture(file .. "up");
	button:SetPushedTexture(file .. "down");
	button:SetDisabledTexture(file .. "disabled");
	button:SetHighlightTexture(file .. "highlight", "ADD");
	-- All it does is put the template's art back when a Death Knight is picked (*_DeathKnightSwap)
	button:SetScript("OnUpdate", nil);
end

local function CreateButton(name)
	local button = CreateFrame("Button", name, AccountLoginUI, "GlueButtonSmallTemplateBlue");
	button:SetWidth(BUTTON_WIDTH);
	button:SetHeight(BUTTON_HEIGHT);
	return button;
end

local function CreateSelector()
	local logoButton = CreateButton("DCLoginLogoButton");
	logoButton:SetPoint("TOPRIGHT", -24, -16 - BUTTON_HEIGHT - 4);
	logoButton:SetScript("OnClick", function()
		PlaySound("igMainMenuOptionCheckBoxOn");
		savedLogo = savedLogo % #LOGOS + 1;
		SaveChoice();
		ShowLogo();
	end);

	local button = CreateButton("DCLoginScreenButton");
	button:SetPoint("TOPRIGHT", -24, -16);
	button:SetText("Login Screen");
	button:SetScript("OnClick", function()
		if ( panel:IsShown() ) then
			DCLoginScreens_ClosePanel();
		else
			PlaySound("igMainMenuOptionCheckBoxOn");
			UpdateCells();
			panel:Show();
		end
	end);
	CreatePanel();
end

-- True when there was an open panel to close: the Escape key then does nothing else
function DCLoginScreens_ClosePanel()
	if ( not panel or not panel:IsShown() ) then
		return false;
	end
	PlaySound("igMainMenuOptionCheckBoxOff");
	panel:Hide();
	return true;
end

---------------------------------------------------------------------------------------------------------------------

function DCLoginScreens_Init()
	-- From back to front: AccountLogin's model, the art, the particles, the curtain, the login controls
	local level = AccountLogin:GetFrameLevel();
	AccountLoginUI:SetFrameLevel(level + 6);

	backdrop = CreateFrame("Frame", "DCLoginBackdrop", AccountLogin);
	backdrop:SetFrameLevel(level + 1);
	backdrop:SetPoint("CENTER");

	near = CreateFrame("Frame", nil, backdrop);
	near:SetFrameLevel(level + 3);
	near:SetPoint("CENTER", AccountLogin, "CENTER");

	curtain = CreateFrame("Frame", nil, AccountLogin);
	curtain:SetFrameLevel(level + 4);
	curtain:SetPoint("CENTER");
	local black = curtain:CreateTexture(nil, "BACKGROUND");
	black:SetTexture(0, 0, 0, 1);
	black:SetAllPoints(curtain);

	FitBackdrop();
	LoadChoice();
	ShowScreen(savedId == RANDOM_ID and RandomScreen() or FindScreen(savedId));
	backdrop:SetScript("OnUpdate", Backdrop_OnUpdate);
	CreateSelector();
	ShowLogo();

	-- Once more as soon as the character screens are there; back from the game, the login screen is not even shown
	local later = CreateFrame("Frame");
	later:SetScript("OnUpdate", function(self)
		self:Hide();
		ShowLogo();
		SkinMainButton(CharSelectEnterWorldButton);
		SkinMainButton(CharCreateOkayButton);
	end);
end
