-- Deepholm (map 646): three phase-layer spawns with MovementType 2 and no waypoint path
--
-- rev ...001 (Neltharion phase layer) copied MovementType 2 for Windspeaker Lorvarius 43836, Tawn Winterbluff 44674
-- and Stormcaller Jalara 45038, but Neltharion has no path for them either. At every start the core logged
-- "WaypointMovementGenerator::DoInitialize: ... doesn't have waypoint path id: 0" (minipc 2026-12-06 09:02 UTC) and
-- the three stood still anyway. MovementType 0 gives the same result without the error. rev ...001 and
-- tools/gen_neltharion_phase_layer.py now write 0 for such spawns too.

UPDATE `creature` SET `MovementType` = 0 WHERE `guid` IN (9712931,9716778,9718153) AND `map` = 646 AND `MovementType` = 2;
