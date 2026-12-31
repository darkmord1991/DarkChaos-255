-- test_videooptions.lua on a native exe older than the addon: it lacks the contact shadows' CVars (the 5768784c build
-- never registered them, 2026-11-11), so their controls must be left out and nothing may touch them. It has no raid
-- graphics profile either (no GetRaidGraphicsSettings, no raidGraphics CVars), so it gets no Raid Profile page, and
-- predates the volumetric fog and the water, so it gets no Fog & Water page. It has the lamp lights and the per-pixel
-- lamps of 2026-11-03, so it gets the Lights page with those alone: none of the later lights, shadows or the processor
-- box, whose CVars it lacks (the second block below).
MISSING_CVARS = { dcContactShadows = true, dcContactShadowsLength = true, dcContactShadowsStrength = true,
    raidGraphics = true,
    dcVolumetricFog = true, dcVolumetricFogDensity = true, dcVolumetricFogMist = true, dcVolumetricFogSun = true,
    dcVolumetricFogLights = true, dcVolumetricFogShafts = true, dcVolumetricFogTemporal = true,
    dcVolumetricFogDistance = true, dcVolumetricFogForever = true, dcForeverLight = true, dcVolumetricFogForeverBrightness = true,
    dcVolumetricFogForeverDensity = true,
    dcWater = true, dcWaterWaves = true, dcWaterFoam = true, dcWaterReflections = true, dcWaterWakes = true,
    dcWaterPbr = true, dcWaterPbrBrightness = true, dcWaterPbrMirror = true,
    dcWaterPbrShore = true, dcWaterLamps = true, dcLiquidMagma = true,
    dcPixelSun = true, dcStormLightFloor = true, dcGtaoAmbientOnly = true, dcShadowUnitYards = true,
    dcShadowBand160Fine = true, dcSunRockShadows = true, dcWmoLamps = true, dcLightReach = true,
    dcLightSoft = true, dcPixelLightsIndoor = true, dcPixelLightsMax = true, dcPixelLightsModels = true,
    dcLightPick = true, dcLampGlow = true, dcLampGlowSize = true, dcLampShadows = true,
    dcLampShadowsLength = true, dcLampShadowsStrength = true, dcLightFlicker = true, dcLightFlickerStrength = true,
    dcLightSway = true, dcLightFlickerDungeons = true, dcLightFlickerMagic = true, dcWindowLights = true,
    dcWindowLightsFlicker = true, dcSpellLights = true, dcSpellLightsIntensity = true, dcPlacedLights = true,
    dcPlacedLightsIntensity = true, dcPlacedLightsDay = true, dcPlacedLightsFlicker = true, dcPlacedLightsFlickerSteady = true,
    dcZoneLights = true, dcAmbientTones = true, dcAmbientTonesFill = true, dcGradeZones = true, dcLightViewYards = true, dcLampKeepRange = true, dcVolumetricFogSunlit = true,
    dcVolumetricFogHorizon = true, dcWaterPbrSky = true, dcWaterSceneReflections = true, dcWaterShadows = true,
    dcWaterVariety = true, dcWaterZoneColor = true,
    dcEndlessOcean = true, dcCacheCores = true, dcHdr = true, dcHdrHighlights = true, dcHdrPeak = true,
    dcHdrPaperWhite = true, dcInterfaceWidth = true, dcWideFill = true }
dofile("test_videooptions.lua")
