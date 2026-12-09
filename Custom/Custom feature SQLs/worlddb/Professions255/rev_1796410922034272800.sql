-- DarkChaos professions, phase 4: fixed cast times for 187 Cata crafts
--
-- The core's SpellInfo::CalcCastTime takes only the base time of a SpellCastTimes row and ignores its per-level part
-- and minimum. 187 of the Cata crafts (phase 3.4a gem cuts, phase 4.2/4.2b/4.3 gear, bags, spellthreads, jewellery,
-- scopes, vellum books, alchemist stones) kept Cata's scaled indexes, so they took the full base time. Each moves to
-- the fixed index nearest the Cata minimum (what a level 85 crafter got):
--   35 (12.5 s)  ->   6 (5 s)    108 gem cuts
--   37 (25 s)    -> 170 (8 s)     71 gear, bags, spellthreads, rings and necklaces, vellum books, buckle, spikes, chain
--   38 (45 s)    -> 192 (15 s)     4 Engineering scope, kit and toolbox
--   39 (50 s)    ->   8 (20 s)     4 alchemist stones (no fixed 25 s row; 20 and 30 s are equally near)
-- spell_dbc overrides Spell.dbc on the server, so this file is the server-side fix; Spell.dbc (server and WoWDecompDark
-- patch-4) and Spell.csv carry the same change. The forward files rev_...270100/272100/272200/272300/272400 now
-- write the fixed indexes too (tools/professions/gen_recipes.py maps scaled indexes when it copies a spell), but this
-- file alone is the fix: re-running those undoes later files (270100 rebuilds vendor 360002, so 271300 and 272300
-- must follow it; 272100 rebuilds vendor 360004, so 272200 must follow it). Re-running this file gives the same result.
-- Undo: professions_phase4_casttimes_revert_1796410922034277900.sql.
-- Apply to acore_world, then restart the worldserver (spell_dbc is read at startup only).

UPDATE `spell_dbc` SET `CastingTimeIndex` = 6 WHERE `CastingTimeIndex` = 35 AND `ID` IN (
    73222, 73223, 73224, 73225, 73226, 73227, 73228, 73229, 73230, 73231, 73232, 73234, 73240, 73241, 73242, 73243,
    73244, 73245, 73246, 73247, 73248, 73249, 73250, 73258, 73260, 73262, 73263, 73264, 73265, 73266, 73272, 73273,
    73274, 73275, 73276, 73277, 73278, 73335, 73336, 73337, 73338, 73339, 73340, 73341, 73343, 73344, 73345, 73346,
    73347, 73348, 73350, 73351, 73352, 73353, 73354, 73355, 73356, 73357, 73358, 73359, 73360, 73361, 73362, 73364,
    73365, 73366, 73367, 73368, 73369, 73375, 73376, 73377, 73378, 73379, 73380, 73381, 73396, 73397, 73398, 73399,
    73400, 73401, 73402, 73403, 73404, 73405, 73406, 73407, 73408, 73465, 73466, 73467, 73468, 73469, 73470, 73471,
    73472, 73473, 73474, 73475, 73476, 95754, 95755, 95756, 96226, 96255, 96256, 96257);
UPDATE `spell_dbc` SET `CastingTimeIndex` = 170 WHERE `CastingTimeIndex` = 37 AND `ID` IN (
    73494, 73495, 73496, 73497, 73498, 73502, 73503, 73504, 73505, 73506, 73520, 73521, 73620, 73621, 75141, 75142,
    75144, 75145, 75146, 75250, 75255, 75264, 75265, 75268, 75308, 75309, 75310, 76178, 76179, 76180, 76181, 76182,
    76258, 76259, 76260, 76261, 76262, 76263, 76264, 76265, 76266, 76267, 76269, 76270, 76280, 76281, 76283, 76285,
    76286, 76287, 76288, 76289, 76291, 76293, 76433, 76434, 76435, 76436, 76437, 76439, 76440, 76441, 76442, 76474,
    86616, 86640, 86641, 86642, 86643, 92375, 98921);
UPDATE `spell_dbc` SET `CastingTimeIndex` = 192 WHERE `CastingTimeIndex` = 38 AND `ID` IN (
    84408, 84410, 84416, 84428);
UPDATE `spell_dbc` SET `CastingTimeIndex` = 8 WHERE `CastingTimeIndex` = 39 AND `ID` IN (
    80508, 96252, 96253, 96254);
