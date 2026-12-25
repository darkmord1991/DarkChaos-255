-- Takes 69_props_keep_out.sql back.
UPDATE `creature_template` SET `AIName` = '', `unit_flags` = `unit_flags` & ~256 WHERE `entry` IN (56799, 63739, 64247, 64693, 68398, 68459, 68696, 68697, 68698, 69381, 69920, 69921, 73198, 73199) AND `ScriptName` = '';
