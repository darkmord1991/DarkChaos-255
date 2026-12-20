-- Reverts 17_transform_templates.sql: removes the two look-only templates (neither existed before).

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (40002, 49930);
DELETE FROM `creature_template` WHERE `entry` IN (40002, 49930);
