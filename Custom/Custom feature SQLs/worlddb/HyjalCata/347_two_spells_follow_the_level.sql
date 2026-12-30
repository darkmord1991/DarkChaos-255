-- Twilight Bolt (78129) and Flame Stomp (80600) follow the level of the caster
--
-- Both carry the flag "scales with the creature's level", but came without the level their amounts belong to (20, as in the later
-- clients), so they did 40 and 23 damage at level 117-172. Now about 2,900 and 1,700 at level 117, 5 % of a player's health.
-- Used by Twilight Dragonkin Armorers, Magma Giants and King Moltron in Hyjal, Twilight Dragonstalkers in Deepholm and Mo'grosh
-- Earthbenders in the Twilight Highlands. Can be run again. Works from the next server start.
-- Undo: 347_two_spells_follow_the_level_revert.sql.

UPDATE `spell_dbc` SET `SpellLevel` = 20 WHERE `ID` IN (78129, 80600);
