-- Undo of 53_stomp_and_spawn.sql

UPDATE `smart_scripts` SET `event_param1` = 0, `event_param2` = 0, `event_param3` = 3400, `event_param4` = 4700,
    `comment` = 'Cast Shell Shield'
    WHERE `entryorguid` = 65432 AND `source_type` = 0 AND `id` = 0 AND `action_param1` = 129375;
UPDATE `smart_scripts` SET `event_param1` = 0, `event_param2` = 0, `event_param3` = 3400, `event_param4` = 4700
    WHERE `entryorguid` IN (64725, 64726) AND `source_type` = 0 AND `id` = 0 AND `action_param1` = 125350;
UPDATE `spell_dbc` SET `EffectBasePoints_2` = 400 WHERE `ID` = 129375;
UPDATE `creature_template` SET `DamageModifier` = 0.5595 WHERE `entry` = 62228;
