-- Run 71401 follow-up: 7 hat displays named one retail race file (helm_x_bef.mdx / helm_x_hum.mdx) as ModelName_1.
-- The 3.3.5 client appends _<Race><Sex> itself, so it opened helm_x_bef_dwf.m2 and drew no hat on any race
-- (smoke item tour 2026-12-10). Point them at the stem; all 26 compact race files (+00.skin) of the four
-- stems are in both clients. Matches Custom/DBCs/ItemDisplayInfo.dbc (md5 e8f83923) and the CSV.
-- Re-runnable: plain UPDATEs keyed on ID.
UPDATE `itemdisplayinfo_dbc` SET `ModelName_1` = 'helm_cloth_gilneashat_a_01.mdx' WHERE `ID` = 657888;
UPDATE `itemdisplayinfo_dbc` SET `ModelName_1` = 'helm_cloth_gilneashat_a_02.mdx' WHERE `ID` IN (657891, 730895);
UPDATE `itemdisplayinfo_dbc` SET `ModelName_1` = 'helm_spectacleshat_a_01green.mdx' WHERE `ID` IN (755956, 755958);
UPDATE `itemdisplayinfo_dbc` SET `ModelName_1` = 'helm_spectacleshat_a_01.mdx' WHERE `ID` IN (755957, 755959);
