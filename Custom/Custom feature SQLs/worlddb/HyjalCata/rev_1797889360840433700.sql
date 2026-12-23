-- Teleport pads copied onto map 750 (Runes of Mazthoril) and map 751 (Acherus) keep players on that map.
-- The script moves the stock spell_target_position destination onto the caster's map (both maps copy the stock coordinates).
DELETE FROM `spell_script_names` WHERE `spell_id` IN (17159, 17160, 54744, 54746) AND `ScriptName` = 'spell_dc_downport_teleport_pad';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(17159, 'spell_dc_downport_teleport_pad'),
(17160, 'spell_dc_downport_teleport_pad'),
(54744, 'spell_dc_downport_teleport_pad'),
(54746, 'spell_dc_downport_teleport_pad');
