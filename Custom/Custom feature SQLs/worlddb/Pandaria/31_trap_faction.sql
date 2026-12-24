-- Pandaria, release 17: trap 214541 has a faction that does not exist in this client (2557). It has no spawn; this only ends an error line at the start.
-- Undo: 31_trap_faction_revert.sql
UPDATE `gameobject_template_addon` SET `faction` = 0 WHERE `entry` = 214541 AND `faction` = 2557;
