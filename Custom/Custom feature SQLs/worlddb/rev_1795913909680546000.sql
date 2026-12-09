-- DarkChaos: exact rotation for the two Darrowshire portal objects from the EPL port (2026-11-29).
-- Startup logged "gameobject (GUID: 9032002 Entry: 3805877) with invalid rotation quaternion (non-unit)": the port
-- wrote the yaw quaternion rounded to four decimals. The core falls back to the same facing, so nothing visible
-- changes; this only silences the line. rotation2/3 = sin/cos(orientation / 2). Re-runnable.
UPDATE `gameobject` SET `rotation2` = 0.891207, `rotation3` = 0.453596 WHERE `guid` = 9032001 AND `id` = 3805876;
UPDATE `gameobject` SET `rotation2` = 0.973848, `rotation3` = -0.227202 WHERE `guid` = 9032002 AND `id` = 3805877;
