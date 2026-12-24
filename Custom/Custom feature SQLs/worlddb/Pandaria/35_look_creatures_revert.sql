-- Undo of 35_look_creatures.sql

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (53845, 59375, 59657, 65878, 66431, 67073, 70564);
DELETE FROM `creature_template` WHERE `entry` IN (53845, 59375, 59657, 65878, 66431, 67073, 70564);

UPDATE `item_template` SET `spellid_2` = CASE `entry` WHEN 84101 THEN 122708 WHEN 87788 THEN 127216 ELSE 127220 END
WHERE `spellid_1` = 55884
  AND (`entry`, `spellid_2`) IN ((84101, 300791), (87788, 301051), (87789, 301050));

UPDATE `smart_scripts` SET `event_param5` = 0
WHERE `source_type` = 0 AND `event_type` = 10 AND `action_type` = 1 AND `event_param5` = 1
  AND ((`entryorguid` = 63013 AND `id` = 1) OR (`entryorguid` = 64149 AND `id` = 2)
    OR (`entryorguid` = 64164 AND `id` = 1));

UPDATE `gameobject_template` SET `Data2` = 13, `Data3` = 105434
WHERE `entry` = 209833 AND `type` = 6 AND `Data2` = 0 AND `Data3` = 0;
