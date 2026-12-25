-- DarkChaos professions: take Recipe: Bloodtotem Saddle Blanket (137681) out of creature loot.
-- It teaches spell 220511, which makes item 139503: a Legion mount-equipment piece. This server has no
-- mount equipment, so phase 8.4e left the recipe out (spec/phase8_utility.json) and 139503 does not exist.
-- The Broken Isles port (BrokenIsles/Zones/Highmountain/06_loot.sql, 12-24) added the drop on 15 creatures;
-- check_professions.py: "recipe items above 450 a player can get teach a recipe of their profession".
-- The item stays in item_template (nothing hands it out). GroupId 0 rows: no other drop changes.
-- Re-running gives the same result. professions_phase8_recipe_137681_revert_1796410922034319960.sql undoes it.

DELETE FROM `creature_loot_template` WHERE `Entry` = 95290 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 96307 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 96410 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 96423 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 97093 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 101700 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 101793 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 101794 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 101808 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 101832 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 101833 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 102729 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 102736 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 104323 AND `Item` = 137681;
DELETE FROM `creature_loot_template` WHERE `Entry` = 104328 AND `Item` = 137681;
