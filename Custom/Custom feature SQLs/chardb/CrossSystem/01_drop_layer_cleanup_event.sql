-- acore_chars. Removes an hourly database job whose table no longer exists. It fails every hour since then
-- ("Table 'acore_chars.dc_character_layer_assignment' doesn't exist" in /var/log/mysql/error.log).
-- No code uses the table. Safe while the server runs; a second run does nothing.
DROP EVENT IF EXISTS `acore_chars`.`dc_layer_assignment_cleanup`;
