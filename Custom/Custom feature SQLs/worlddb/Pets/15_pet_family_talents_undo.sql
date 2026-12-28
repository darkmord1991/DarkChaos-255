-- Takes 15_pet_family_talents.sql out again. Database: acore_world, server stopped, together with the old DBC files.

UPDATE `spell_dbc` SET `SpellClassMask_3` = `SpellClassMask_3` & ~2097152 WHERE `ID` IN (90314, 90315, 90327, 96201, 160049, 160048, 263861, 115804, 263868, 263916, 288962);
UPDATE `spell_dbc` SET `SpellClassSet` = 0 WHERE `ID` = 115804;

UPDATE `creaturefamily_dbc` SET `CategoryEnumID` = 21 WHERE `ID` = 32; -- Warp Stalker
UPDATE `creaturefamily_dbc` SET `CategoryEnumID` = 10 WHERE `ID` = 50; -- Fox
UPDATE `creaturefamily_dbc` SET `CategoryEnumID` = 23 WHERE `ID` = 52; -- Dog
UPDATE `creaturefamily_dbc` SET `CategoryEnumID` = 15 WHERE `ID` = 55; -- Shale Spider
UPDATE `creaturefamily_dbc` SET `CategoryEnumID` = 3 WHERE `ID` = 56; -- Direhorn
UPDATE `creaturefamily_dbc` SET `CategoryEnumID` = 1 WHERE `ID` = 57; -- Feathermane
UPDATE `creaturefamily_dbc` SET `CategoryEnumID` = 17 WHERE `ID` = 58; -- Mechanical
UPDATE `creaturefamily_dbc` SET `CategoryEnumID` = 21 WHERE `ID` = 59; -- Quilen
UPDATE `creaturefamily_dbc` SET `CategoryEnumID` = 7 WHERE `ID` = 60; -- Blood Beast
