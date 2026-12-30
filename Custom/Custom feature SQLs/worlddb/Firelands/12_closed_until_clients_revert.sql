-- Opens map 720 (Firelands). Only when the clients have its files; then `.reload disables`.
DELETE FROM `disables` WHERE `sourceType` = 2 AND `entry` = 720;
