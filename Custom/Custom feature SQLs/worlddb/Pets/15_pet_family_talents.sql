-- One talent for every hunter pet family. Written by tools/pets/gen_pet_family_talents.py.
-- Database: acore_world. Run it while the server is stopped, together with the new Spell.dbc, Talent.dbc and
-- CreatureFamily.dbc: some of the spells and families are rows of the world database, and those win over the files.
-- The bit 2097152 marks the ability a family is known for, the talents change spells with this bit.

UPDATE `spell_dbc` SET `SpellClassMask_3` = `SpellClassMask_3` | 2097152 WHERE `ID` IN (90314, 90315, 90327, 96201, 160049, 160048, 263861, 115804, 263868, 263916, 288962);
UPDATE `spell_dbc` SET `SpellClassSet` = 9 WHERE `ID` = 115804; -- Mortal Wounds, only cast by the direhorn's Gore

-- A number of its own for each family that shared one (only the client reads it)
UPDATE `creaturefamily_dbc` SET `CategoryEnumID` = 20 WHERE `ID` = 32; -- Warp Stalker
UPDATE `creaturefamily_dbc` SET `CategoryEnumID` = 27 WHERE `ID` = 50; -- Fox
UPDATE `creaturefamily_dbc` SET `CategoryEnumID` = 28 WHERE `ID` = 52; -- Dog
UPDATE `creaturefamily_dbc` SET `CategoryEnumID` = 29 WHERE `ID` = 55; -- Shale Spider
UPDATE `creaturefamily_dbc` SET `CategoryEnumID` = 30 WHERE `ID` = 56; -- Direhorn
UPDATE `creaturefamily_dbc` SET `CategoryEnumID` = 32 WHERE `ID` = 57; -- Feathermane
UPDATE `creaturefamily_dbc` SET `CategoryEnumID` = 35 WHERE `ID` = 58; -- Mechanical
UPDATE `creaturefamily_dbc` SET `CategoryEnumID` = 33 WHERE `ID` = 59; -- Quilen
UPDATE `creaturefamily_dbc` SET `CategoryEnumID` = 34 WHERE `ID` = 60; -- Blood Beast
