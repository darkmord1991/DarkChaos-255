-- DarkChaos Beastmaster: right sizes for 25 older pets (2026-12-27).
-- For a hunter pet the client takes model x scale of the family x DisplayScale and ignores the scales in its own
-- display tables, so these pets came out more than twice or less than 0.4 times as big as others of their family.
-- Only creatures that no spawn, summon group or script uses; they exist for the list of the Beastmaster alone.
-- The server reads the new sizes at its next start. Can run again; undo: 19_pet_sizes_undo.sql.

-- Haywire Battle-Chicken: 0.3 yards, now 0.9
UPDATE `creature_template_model` SET `DisplayScale` = 2.5 WHERE `CreatureID` = 990045 AND `Idx` = 0;

-- Lost Spectral Gryphon: 4.3 yards, now 2.5
UPDATE `creature_template_model` SET `DisplayScale` = 0.58 WHERE `CreatureID` = 990050 AND `Idx` = 0;

-- Silver Arachnodrone: 3.3 yards, now 2.0
UPDATE `creature_template_model` SET `DisplayScale` = 0.6 WHERE `CreatureID` = 990065 AND `Idx` = 0;

-- Rockhide: 0.4 yards, now 1.0
UPDATE `creature_template_model` SET `DisplayScale` = 2.5 WHERE `CreatureID` = 990075 AND `Idx` = 0;

-- Bessie: 1.0 yards, now 2.4
UPDATE `creature_template_model` SET `DisplayScale` = 2.5 WHERE `CreatureID` = 3467017 AND `Idx` = 0;

-- Charhound: 0.7 yards, now 1.7
UPDATE `creature_template_model` SET `DisplayScale` = 2.5 WHERE `CreatureID` = 3467021 AND `Idx` = 0;

-- Clarabelle: 1.0 yards, now 2.4
UPDATE `creature_template_model` SET `DisplayScale` = 2.5 WHERE `CreatureID` = 3467023 AND `Idx` = 0;

-- Emerald Drake: 5.8 yards, now 2.5
UPDATE `creature_template_model` SET `DisplayScale` = 0.43 WHERE `CreatureID` = 3467030 AND `Idx` = 0;

-- Felhound: 0.9 yards, now 1.8
UPDATE `creature_template_model` SET `DisplayScale` = 2.01 WHERE `CreatureID` = 3467033 AND `Idx` = 0;

-- Nether Drake: 5.8 yards, now 2.5
UPDATE `creature_template_model` SET `DisplayScale` = 0.43 WHERE `CreatureID` = 3467038 AND `Idx` = 0;

-- Peggi: 0.4 yards, now 1.1
UPDATE `creature_template_model` SET `DisplayScale` = 2.5 WHERE `CreatureID` = 3467039 AND `Idx` = 0;

-- Proto Drake: 5.8 yards, now 2.5
UPDATE `creature_template_model` SET `DisplayScale` = 0.43 WHERE `CreatureID` = 3467043 AND `Idx` = 0;

-- Shinri: 1.3 yards, now 2.6
UPDATE `creature_template_model` SET `DisplayScale` = 2.03 WHERE `CreatureID` = 3467048 AND `Idx` = 0;

-- Deathtalon: 13.8 yards, now 2.2
UPDATE `creature_template_model` SET `DisplayScale` = 0.16 WHERE `CreatureID` = 3467057 AND `Idx` = 0;

-- Cloudfeather Guardian: 3.6 yards, now 2.2
UPDATE `creature_template_model` SET `DisplayScale` = 0.6 WHERE `CreatureID` = 3467102 AND `Idx` = 0;

-- Ha-Li: 3.6 yards, now 2.2
UPDATE `creature_template_model` SET `DisplayScale` = 0.6 WHERE `CreatureID` = 3467103 AND `Idx` = 0;

-- Gristlebeak: 4.9 yards, now 2.8
UPDATE `creature_template_model` SET `DisplayScale` = 0.57 WHERE `CreatureID` = 3467113 AND `Idx` = 0;

-- Adarogg: 0.7 yards, now 1.7
UPDATE `creature_template_model` SET `DisplayScale` = 2.5 WHERE `CreatureID` = 3467118 AND `Idx` = 0;

-- Animated Pointer: 0.7 yards, now 1.7
UPDATE `creature_template_model` SET `DisplayScale` = 2.5 WHERE `CreatureID` = 3467119 AND `Idx` = 0;

-- Blazeseeker: 0.7 yards, now 1.7
UPDATE `creature_template_model` SET `DisplayScale` = 2.5 WHERE `CreatureID` = 3467120 AND `Idx` = 0;

-- Friendly Alpaca: 1.1 yards, now 2.6
UPDATE `creature_template_model` SET `DisplayScale` = 2.5 WHERE `CreatureID` = 3467164 AND `Idx` = 0;

-- Pathrunner: 1.3 yards, now 2.6
UPDATE `creature_template_model` SET `DisplayScale` = 2.03 WHERE `CreatureID` = 3467167 AND `Idx` = 0;

-- Babee: 0.5 yards, now 1.1
UPDATE `creature_template_model` SET `DisplayScale` = 2.5 WHERE `CreatureID` = 3467173 AND `Idx` = 0;

-- Barnabee: 0.5 yards, now 1.1
UPDATE `creature_template_model` SET `DisplayScale` = 2.5 WHERE `CreatureID` = 3467174 AND `Idx` = 0;

-- Buzzbee: 0.5 yards, now 1.1
UPDATE `creature_template_model` SET `DisplayScale` = 2.5 WHERE `CreatureID` = 3467175 AND `Idx` = 0;
