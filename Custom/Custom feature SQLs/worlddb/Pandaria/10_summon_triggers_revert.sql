-- Reverts 10_summon_triggers.sql (none of the seven entries existed before it).

DELETE FROM `creature_template_spell` WHERE `CreatureID` IN (60286, 60782, 60784, 60797, 60798, 64267, 64687);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (60286, 60782, 60784, 60797, 60798, 64267, 64687);
DELETE FROM `creature_template` WHERE `entry` IN (60286, 60782, 60784, 60797, 60798, 64267, 64687);
