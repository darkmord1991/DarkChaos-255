-- Creatures that come in swarms: health and damage as weak as the original means them (maps 750, 752, 753, 861)
--
-- Database: acore_world. Active after a restart of the worldserver.
--
-- The balance of these zones gave every normal creature about the same health. Eight kinds are swarm creatures with a
-- hundredth to a third of it in the original. In three days of fight records bots lost 18 to 65 % of the fights with
-- them (Obsidian Hatchling: 163 of 403, up to 21 more stand within 15 yards).
-- Crazed Gnome (46384, Uldum, "Gnomebliteration" 27779): in the original one rolls a ball over a thousand of them, here
-- one has to kill 30. Bots died 1,390 times there, more than at any other creature. Half the health and damage.
-- Way back: 06_swarm_creatures.revert.sql. Safe to run twice.

-- Crazed Gnome
UPDATE `creature_template` SET `HealthModifier` = 0.5, `DamageModifier` = 0.45 WHERE `entry` = 46384;
-- Pygmy Oaf
UPDATE `creature_template` SET `HealthModifier` = 0.3, `DamageModifier` = 0.5 WHERE `entry` = 48040;
-- Pygmy Scout
UPDATE `creature_template` SET `HealthModifier` = 0.3, `DamageModifier` = 0.5 WHERE `entry` = 48041;
-- Pygmy Thief
UPDATE `creature_template` SET `HealthModifier` = 0.3, `DamageModifier` = 0.5 WHERE `entry` = 48043;
-- Obsidian Hatchling
UPDATE `creature_template` SET `HealthModifier` = 0.1, `DamageModifier` = 0.4 WHERE `entry` = 50540;
-- Cinderweb Broodling
UPDATE `creature_template` SET `HealthModifier` = 0.15, `DamageModifier` = 0.45 WHERE `entry` = 3653753;
-- Mana Thirster
UPDATE `creature_template` SET `HealthModifier` = 0.3, `DamageModifier` = 0.9 WHERE `entry` = 3750317;
-- Xorothian Imp
UPDATE `creature_template` SET `HealthModifier` = 0.3, `DamageModifier` = 0.9 WHERE `entry` = 3750321;
-- Sleepy Dark Iron Worker
UPDATE `creature_template` SET `HealthModifier` = 0.2, `DamageModifier` = 0.5 WHERE `entry` = 4314635;
