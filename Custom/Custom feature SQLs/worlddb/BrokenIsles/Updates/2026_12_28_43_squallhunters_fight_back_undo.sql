-- Undo of 2026_12_28_43_squallhunters_fight_back.sql (world database).
UPDATE `creature_template` SET `AIName` = '' WHERE `entry` = 107258 AND `AIName` = 'AggressorAI';
