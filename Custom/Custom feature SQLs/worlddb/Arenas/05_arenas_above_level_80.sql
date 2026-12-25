-- Arenas 5/5, OPTIONAL: opens all arenas for players above level 80 (acore_world).
-- The rows of the stock arenas and of "All Arenas" end at level 80, and Player::GetBGAccessByLevel refuses everybody above that
-- at the arena battlemaster. Without this file the new arenas, too, can only be reached up to level 80.
-- The catch: the level brackets end at 85-89, so everybody from level 85 to 255 can then meet each other.
-- Written by tools/ar_sql.py.

UPDATE `battleground_template` SET `MaxLvl` = 255 WHERE `ID` IN (4, 5, 6, 8, 10, 11);
