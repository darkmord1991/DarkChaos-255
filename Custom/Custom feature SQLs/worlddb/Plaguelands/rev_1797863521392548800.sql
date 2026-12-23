-- Acherus teleport pads on map 751 (copies of the stock pads 5127-5138) sent players to stock map 0.
-- Map 751 keeps the stock coordinates, so only the target map changes. Re-runnable.
UPDATE `areatrigger_teleport` SET `target_map` = 751 WHERE `ID` BETWEEN 6844 AND 6855 AND `target_map` = 0;
