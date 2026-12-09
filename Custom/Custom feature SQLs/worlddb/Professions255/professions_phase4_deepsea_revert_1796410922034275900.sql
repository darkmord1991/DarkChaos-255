-- DarkChaos professions, phase 4: removes the Deepsea Scale skinning rows of rev_1796410922034272600.sql.
-- Apply to acore_world, then restart the worldserver (or .reload skinning_loot_template).

DELETE FROM `skinning_loot_template` WHERE `Item` = 52982 AND `Entry` IN (360001, 360002);
