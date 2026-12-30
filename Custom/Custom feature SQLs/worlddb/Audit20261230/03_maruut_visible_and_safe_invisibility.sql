-- Findings of the log check on the new server, 2026-12-30. World DB only, safe to run again.
-- Active from the next start of the worldserver. Undo: 03_maruut_visible_and_safe_invisibility_revert.sql
--
-- 1. Deepholm: Maruut Stonebinder 43065 is the only giver of ten quests (Gunship Down, Deathwing's Fall, Diplomacy
--    First ...). He carries a quest invisibility (84957) that no detection on our maps answers: GMs and bots use him,
--    real players do not see him. The phase of his spawn (4100) already says when he is there. Earthmender Narvra
--    44361 and Earthmender Govrum 44362 stand beside him and carry the same spell.
-- 2. Characters that shall stay hidden carry quest invisibilities of type 12 or above. The server has room for the
--    types 0 to 11 only and writes the others into neighbouring values of the creature. They get 60921 instead: type 9,
--    also seen by nobody on these maps. All other auras of the rows stay.
-- 3. Firelands (Blaze of Glory, Torment): SpellPhaseMask has no effect for these proc flags, the server ignores it with
--    five error lines at every start. No change in the fight.

-- 1. Visible
UPDATE `creature_template_addon` SET `auras` = '' WHERE `entry` IN (43065, 44361, 44362) AND `auras` = '84957';

-- 2. Hidden as before, with a type the server knows
-- Deepholm: other stages of characters who have a visible copy
UPDATE `creature_template_addon` SET `auras` = '60921' WHERE `entry` IN (42470, 43405) AND `auras` = '83323'; -- Ma'haat, Mariahn
UPDATE `creature_template_addon` SET `auras` = '60921 81032' WHERE `entry` = 42732 AND `auras` = '80852 81032'; -- Windspeaker Lorvarius
UPDATE `creature_template_addon` SET `auras` = '60921' WHERE `entry` = 43807 AND `auras` = '80852'; -- Diamant the Patient
UPDATE `creature_template_addon` SET `auras` = '78148 78150 42459 60921' WHERE `entry` IN (45035, 45039) AND `auras` = '78148 78150 42459 84667';
-- ^ Yuldris Smolderfury, Tharm Wildfire
UPDATE `creature_template_addon` SET `auras` = '60921 79949' WHERE `entry` IN (45037, 45038) AND `auras` = '84667 79949';
-- ^ Tawn Winterbluff, Stormcaller Jalara
UPDATE `creature_addon` SET `auras` = '60921' WHERE `guid` IN (9549023, 9549024, 9549025, 9715279, 9736431) AND `auras` = '82358'; -- four bunnies, Gorsik

-- Blackrock Caverns (645)
UPDATE `creature_template_addon` SET `auras` = '60921' WHERE `entry` = 49476 AND `auras` = '92292'; -- Finkle Einhorn
UPDATE `creature_template_addon` SET `auras` = '60921' WHERE `entry` = 49531 AND `auras` = '92282 92290'; -- Obsidius Quest Bang

-- Maps 750 and 751
UPDATE `creature_template_addon` SET `auras` = '60921' WHERE `entry` IN (3649444, 3649445) AND `auras` = '92181'; -- Finkle Einhorn, Raz Skullcrusher
UPDATE `creature_template_addon` SET `auras` = '60921' WHERE `entry` = 3646022 AND `auras` = '84020'; -- Beezil Linkspanner
UPDATE `creature_addon` SET `auras` = '60921' WHERE `guid` = 13084069 AND `auras` = '80852';
-- ^ second Rimblat Earthshatter, the first one is visible
UPDATE `creature_addon` SET `auras` = '77064 60921' WHERE `guid` = 13198906 AND `auras` = '77064 82358'; -- Northwatch Tower Stalker

-- 3. Firelands
UPDATE `spell_proc` SET `SpellPhaseMask` = 0 WHERE `SpellId` IN (99252, 99256, 100230, 100231, 100232) AND `SpellPhaseMask` = 2;
