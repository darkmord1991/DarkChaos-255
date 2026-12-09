-- DarkChaos professions, phase 4: skill colours that close two ranges with no skill-up
--
-- With the mapped Cata colours, no learnable recipe was orange or yellow at Blacksmithing and Leatherworking 585-600
-- or at Inscription 548-563. Cata climbs those ranges with recipes this server left out (the Vicious PvP sets) or has
-- not added yet (the Elementium epics of phase 4.4, the Inscription relics). The nearest recipes below each range now
-- stay yellow through it (a recipe is yellow from TrivialSkillLineRankLow to the midpoint of Low and High):
--   Blacksmithing  Hardened Obsidium Breastplate, Redsteel Helm, Redsteel Breastplate, Stormforged Breastplate (563)
--   Leatherworking Cloak of Beasts, Cloak of War (req 555)
--                  yellow 578 -> 585, grey 585 -> 615: orange to 585, yellow 585-600, green 600-615
--   Inscription    Book of Blood, Lord Rottington's Pressed Wisp Book (req 525)
--                  yellow 540 -> 548, grey 548 -> 578: orange to 548, yellow 548-563, green 563-578
-- SkillLineAbility.dbc (server, WoWDecompDark patch-4) and SkillLineAbility.csv carry the same rows. The forward files
-- rev_1796410922034272100.sql and rev_1796410922034272300.sql write these colours too (spec 'skill_colours' in
-- tools/professions/spec/gear.json and crafts.json), but this file alone is the fix: see rev_1796410922034272800.sql
-- for what re-running the older forward files undoes. Checked by tools/professions/check_professions.py ("skill-up
-- ladder"). Re-running this file gives the same result.
-- Undo: professions_phase4_skill_colours_revert_1796410922034278900.sql.
-- Apply to acore_world, then restart the worldserver.

UPDATE `skilllineability_dbc` SET `TrivialSkillLineRankHigh` = 615, `TrivialSkillLineRankLow` = 585
WHERE `ID` IN (60830, 60831, 60832, 60833, 60854, 60855) AND `Spell` IN (76261, 76269, 76270, 76289, 78438, 78439);
UPDATE `skilllineability_dbc` SET `TrivialSkillLineRankHigh` = 578, `TrivialSkillLineRankLow` = 548
WHERE `ID` IN (60930, 60931) AND `Spell` IN (86616, 86640);
