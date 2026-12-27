-- DarkChaos: gives the pets back that park_stable.sql parked, for a worldserver build with the 50-slot stable
--
-- Run it on acore_chars while the server is stopped. A slot that got another pet in the meantime is no problem: the
-- server gives the second pet a free slot at login. Running it again changes nothing. The second query must say 0.

UPDATE `character_pet` SET `owner` = `owner` - 2000000000 WHERE `owner` > 2000000000;
SELECT COUNT(*) AS `still_parked` FROM `character_pet` WHERE `owner` > 2000000000;
