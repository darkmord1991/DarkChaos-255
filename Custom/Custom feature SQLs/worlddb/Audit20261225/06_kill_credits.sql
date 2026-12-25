-- Kill quests on the copied classic zones (maps 750 and 751) counted only one of their enemies (2026-12-25)
-- For the database acore_world. Can be run again. Takes effect at the next restart. Undo: 06_kill_credits_revert.sql
--
-- The copies of the creatures lost the credit they give together with another kind of enemy. Example: Forces of Jaedenar asks for
-- 12 of the Jaedenar, and only the five hounds counted. The source databases all have these credits. 32 creatures, 23 quests:
--
--   13801   Dead Elves Walking                     now also Severed Druid
--   13867   Culling the Furbolg Threat             now also Thistlefur Pathfinder, Thistlefur Shaman
--   14471   First Degree Mortar                    now also Spitelash Screamer
--   14480   Extermination                          now also High Priestess Silthera, Spitelash Enchantress
--   25223   Trial By Fire                          now also Fiery Instructor
--   25311   Twilight Territory                     now also Horrorguard
--   26444   Destroy the Legion                     now also Roaming Felguard, Searing Infernal
--   26448   Destroy the Legion                     now also Roaming Felguard, Searing Infernal
--   26457   Agents of Destruction                  now also Warsong Shaman, Warsong Shredder
--   27382   Rough Roads                            now also Monstrous Plaguebat, Noxious Plaguebat
--   27487   Ix'lar the Underlord                   now also Gangled Golem, Scourge Guard
--   27521   Wretched Hive of Scum and Villainy     now also Pathstrider, Ranger
--   27997   The Corruption of the Jadefire         now also Jadefire Felsworn
--   28102   Fight the Power                        now also Jadefire Shadowstalker
--   28121   Forces of Jaedenar                     now also Jaedenar Adept, Jaedenar Cultist, Jaedenar Guardian
--   28128   The Inner Circle                       now also Jaedenar Darkweaver, Jaedenar Enforcer, Jaedenar Hunter, Jaedenar Legionnaire
--   28338   Deadwood of the North                  now also Deadwood Avenger, Deadwood Shaman
--   28641   Pride of the Dinner Table              now also Frostsaber Huntress
--   28829   Razor Beak and Antlers Pointy          now also Berserk Owlbeast, Moontouched Owlbeast
--   104421  The Corruption of the Jadefire         now also Jadefire Shadowstalker
--   105155  Forces of Jaedenar                     now also Jaedenar Adept, Jaedenar Cultist, Jaedenar Guardian
--   108461  Deadwood of the North                  now also Deadwood Avenger, Deadwood Shaman
--   751265  Horrors of the Gorge                   now also Horrorguard
--
-- The last line makes the game clients read the creatures again.

UPDATE `creature_template` SET `KillCredit1` = 3603803, `KillCredit2` = 0 WHERE `entry` = 3603799; -- Severed Druid
UPDATE `creature_template` SET `KillCredit1` = 3924, `KillCredit2` = 3603925 WHERE `entry` = 3603924; -- Thistlefur Shaman
UPDATE `creature_template` SET `KillCredit1` = 3603925, `KillCredit2` = 0 WHERE `entry` = 3603926; -- Thistlefur Pathfinder
UPDATE `creature_template` SET `KillCredit1` = 6073, `KillCredit2` = 3611697 WHERE `entry` = 3606073; -- Searing Infernal
UPDATE `creature_template` SET `KillCredit1` = 6115, `KillCredit2` = 3611697 WHERE `entry` = 3606115; -- Roaming Felguard
UPDATE `creature_template` SET `KillCredit1` = 3606196, `KillCredit2` = 0 WHERE `entry` = 3606193; -- Spitelash Screamer
UPDATE `creature_template` SET `KillCredit1` = 3607885, `KillCredit2` = 0 WHERE `entry` = 3607886; -- Spitelash Enchantress
UPDATE `creature_template` SET `KillCredit1` = 3645743, `KillCredit2` = 0 WHERE `entry` = 3608527; -- Scourge Guard
UPDATE `creature_template` SET `KillCredit1` = 3645743, `KillCredit2` = 0 WHERE `entry` = 3608544; -- Gangled Golem
UPDATE `creature_template` SET `KillCredit1` = 8564, `KillCredit2` = 3608563 WHERE `entry` = 3608564; -- Ranger
UPDATE `creature_template` SET `KillCredit1` = 8565, `KillCredit2` = 3608563 WHERE `entry` = 3608565; -- Pathstrider
UPDATE `creature_template` SET `KillCredit1` = 8601, `KillCredit2` = 3608600 WHERE `entry` = 3608601; -- Noxious Plaguebat
UPDATE `creature_template` SET `KillCredit1` = 8602, `KillCredit2` = 3608600 WHERE `entry` = 3608602; -- Monstrous Plaguebat
UPDATE `creature_template` SET `KillCredit1` = 3611682, `KillCredit2` = 0 WHERE `entry` = 3611683; -- Warsong Shaman
UPDATE `creature_template` SET `KillCredit1` = 11684, `KillCredit2` = 3611682 WHERE `entry` = 3611684; -- Warsong Shredder
UPDATE `creature_template` SET `KillCredit1` = 7885, `KillCredit2` = 3607885 WHERE `entry` = 3636873; -- High Priestess Silthera
UPDATE `creature_template` SET `KillCredit1` = 40947, `KillCredit2` = 3639344 WHERE `entry` = 3640564; -- Fiery Instructor
UPDATE `creature_template` SET `KillCredit1` = 3639724, `KillCredit2` = 0 WHERE `entry` = 3648725; -- Horrorguard
UPDATE `creature_template` SET `KillCredit1` = 3707105, `KillCredit2` = 0 WHERE `entry` = 3707109; -- Jadefire Felsworn
UPDATE `creature_template` SET `KillCredit1` = 3707106, `KillCredit2` = 0 WHERE `entry` = 3707110; -- Jadefire Shadowstalker
UPDATE `creature_template` SET `KillCredit1` = 3707125, `KillCredit2` = 0 WHERE `entry` = 3707112; -- Jaedenar Cultist
UPDATE `creature_template` SET `KillCredit1` = 3707125, `KillCredit2` = 0 WHERE `entry` = 3707113; -- Jaedenar Guardian
UPDATE `creature_template` SET `KillCredit1` = 3707120, `KillCredit2` = 0 WHERE `entry` = 3707114; -- Jaedenar Enforcer
UPDATE `creature_template` SET `KillCredit1` = 3707125, `KillCredit2` = 0 WHERE `entry` = 3707115; -- Jaedenar Adept
UPDATE `creature_template` SET `KillCredit1` = 3707120, `KillCredit2` = 0 WHERE `entry` = 3707118; -- Jaedenar Darkweaver
UPDATE `creature_template` SET `KillCredit1` = 3707120, `KillCredit2` = 0 WHERE `entry` = 3707126; -- Jaedenar Hunter
UPDATE `creature_template` SET `KillCredit1` = 3707156, `KillCredit2` = 0 WHERE `entry` = 3707157; -- Deadwood Avenger
UPDATE `creature_template` SET `KillCredit1` = 3707156, `KillCredit2` = 0 WHERE `entry` = 3707158; -- Deadwood Shaman
UPDATE `creature_template` SET `KillCredit1` = 3707434, `KillCredit2` = 0 WHERE `entry` = 3707433; -- Frostsaber Huntress
UPDATE `creature_template` SET `KillCredit1` = 3707452, `KillCredit2` = 0 WHERE `entry` = 3707453; -- Moontouched Owlbeast
UPDATE `creature_template` SET `KillCredit1` = 3707452, `KillCredit2` = 0 WHERE `entry` = 3707454; -- Berserk Owlbeast
UPDATE `creature_template` SET `KillCredit1` = 3707120, `KillCredit2` = 0 WHERE `entry` = 3709862; -- Jaedenar Legionnaire

UPDATE `version` SET `cache_id` = `cache_id` + 1;
