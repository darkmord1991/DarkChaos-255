-- Takes 03_thessera_ride.sql back.

UPDATE `creature_template` SET `flags_extra` = 8192 WHERE `entry` = 3734316;
DELETE FROM `creature` WHERE `id` IN (3734282, 3734401) AND `guid` BETWEEN 15862500 AND 15862508;
UPDATE `creature` SET `spawntimesecs` = 300, `wander_distance` = 0, `MovementType` = 0 WHERE `id` = 3734282 AND `guid` IN (15861651, 15861652, 15861653, 15861654, 15861655, 15861656, 15861657);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceGroup` = 0 AND `SourceEntry` IN (49161, 49243) AND `ElseGroup` IN (10, 11);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 3734243;
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` = 3734401;
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (3734243, 3734401);
DELETE FROM `creature_text` WHERE `CreatureID` = 3734243;
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` = 3734401;
DELETE FROM `creature_template_spell` WHERE `CreatureID` = 3734243;
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (3734243, 3734282, 3734316);
DELETE FROM `creature_template_addon` WHERE `entry` IN (3734243, 3734316);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (3734243, 3734401);
DELETE FROM `creature_template` WHERE `entry` IN (3734243, 3734401);
