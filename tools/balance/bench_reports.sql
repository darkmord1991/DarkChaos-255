-- Reports over acore_chars.dc_bench_fight, the table the server-side combat meter fills
-- (src/server/scripts/DC/Benchmark/dc_combat_meter.cpp; switch it on with DC.Bench.Meter.Enable = 1).
--
-- These are read-only queries to run by hand; nothing here is applied to the server. Set @run to the
-- DC.Bench.Meter.RunId of the test run to look at. To compare two balance revisions, run a report once per
-- run id and put the results side by side.
--
-- Class ids: 1 warrior, 2 paladin, 3 hunter, 4 rogue, 5 priest, 6 death knight, 7 shaman, 8 mage, 9 warlock,
-- 11 druid. spec is the talent tree with the most points (0, 1 or 2 in the order of the talent window).

SET @run = 0;

-- 1. Pet share of owner damage, per class, spec and level band.
--    The rule to hold: the share at each band stays close to the 71-80 row of the same spec.
SELECT `class`, `spec`,
       CONCAT(FLOOR((`level` - 1) / 10) * 10 + 1, '-', FLOOR((`level` - 1) / 10) * 10 + 10) AS `level_band`,
       COUNT(*) AS `fights`,
       ROUND(100 * SUM(`damage_pet`) / SUM(`damage_player` + `damage_pet` + `damage_minion`), 1) AS `pet_share_pct`,
       ROUND(100 * SUM(`damage_minion`) / SUM(`damage_player` + `damage_pet` + `damage_minion`), 1) AS `minion_share_pct`
FROM `dc_bench_fight`
WHERE `run_id` = @run AND `class` IN (3, 6, 8, 9) AND (`damage_player` + `damage_pet` + `damage_minion`) > 0
GROUP BY `class`, `spec`, FLOOR((`level` - 1) / 10)
ORDER BY `class`, `spec`, FLOOR((`level` - 1) / 10);

-- 2. Solo kills per class and level band: time to kill, damage per second, health lost per kill, deaths.
SELECT `class`,
       CONCAT(FLOOR((`level` - 1) / 10) * 10 + 1, '-', FLOOR((`level` - 1) / 10) * 10 + 10) AS `level_band`,
       COUNT(*) AS `fights`,
       ROUND(AVG(`duration_ms`) / 1000, 1) AS `avg_fight_sec`,
       ROUND(SUM(`damage_player` + `damage_pet` + `damage_minion`) / (SUM(`duration_ms`) / 1000)) AS `dps`,
       ROUND(100 * AVG(`damage_taken` / GREATEST(`max_health`, 1)), 1) AS `health_lost_pct`,
       ROUND(100 * AVG(`died`), 1) AS `death_pct`
FROM `dc_bench_fight`
WHERE `run_id` = @run AND `group_size` = 1 AND `target_rank` = 0 AND `target_entry` > 0
GROUP BY `class`, FLOOR((`level` - 1) / 10)
ORDER BY `class`, FLOOR((`level` - 1) / 10);

-- 3. Zones where solo fights go badly: long kills or frequent deaths (at least 20 fights).
SELECT `map`, `zone`, COUNT(*) AS `fights`,
       ROUND(AVG(`level`)) AS `avg_level`,
       ROUND(AVG(`duration_ms`) / 1000, 1) AS `avg_fight_sec`,
       ROUND(100 * AVG(`damage_taken` / GREATEST(`max_health`, 1)), 1) AS `health_lost_pct`,
       ROUND(100 * AVG(`died`), 1) AS `death_pct`
FROM `dc_bench_fight`
WHERE `run_id` = @run AND `group_size` = 1 AND `target_entry` > 0
GROUP BY `map`, `zone`
HAVING COUNT(*) >= 20
ORDER BY `death_pct` DESC, `avg_fight_sec` DESC
LIMIT 40;

-- 4. Healing against damage taken in groups, per class and level band (healers show up with a high ratio).
SELECT `class`, `spec`,
       CONCAT(FLOOR((`level` - 1) / 10) * 10 + 1, '-', FLOOR((`level` - 1) / 10) * 10 + 10) AS `level_band`,
       COUNT(*) AS `fights`,
       ROUND(SUM(`healing_done`) / (SUM(`duration_ms`) / 1000)) AS `hps`,
       ROUND(100 * AVG(`healing_done` / GREATEST(`max_health`, 1)), 1) AS `healing_per_fight_pct_of_own_health`
FROM `dc_bench_fight`
WHERE `run_id` = @run AND `group_size` > 1 AND `healing_done` > 0
GROUP BY `class`, `spec`, FLOOR((`level` - 1) / 10)
ORDER BY `class`, `spec`, FLOOR((`level` - 1) / 10);

-- 5. Where a spec's damage comes from (needs the dc_bench_spell table): share of each spell, pet or minion in the
--    spec's total damage, per level band. source 0 = the character, 1 = pet, 2 = minion (caster_entry names it:
--    a totem, a guardian); spell_id 0 = melee swing. Set @class and @spec (spec = tree with the most points, 0-2).
SET @class = 8, @spec = 2;
SELECT CONCAT(FLOOR((`level` - 1) / 10) * 10 + 1, '-', FLOOR((`level` - 1) / 10) * 10 + 10) AS `level_band`,
       `source`, `caster_entry`, `spell_id`,
       SUM(`damage`) AS `damage`, SUM(`hits`) AS `hits`,
       ROUND(SUM(`damage`) / SUM(`hits`)) AS `per_hit`,
       ROUND(100 * SUM(`damage`) / SUM(SUM(`damage`)) OVER (PARTITION BY FLOOR((`level` - 1) / 10)), 1) AS `share_pct`
FROM `dc_bench_spell`
WHERE `run_id` = @run AND `class` = @class AND `spec` = @spec
GROUP BY FLOOR((`level` - 1) / 10), `source`, `caster_entry`, `spell_id`
HAVING `share_pct` >= 2
ORDER BY FLOOR((`level` - 1) / 10), `damage` DESC;

-- ---------------------------------------------------------------------------------------------------------------------
-- Pets (6-14). They need the pet_* columns of dc_bench_fight. Set @from to the first id to look at, for example
--   SELECT MIN(`id`) FROM `dc_bench_fight` WHERE `fight_time` > NOW() - INTERVAL 1 DAY;
-- pet_state_start and pet_state_end: 0 owns no pet, 1 out, 2 dead, 3 owned but not out, 4 put away by a mount, vehicle or
-- teleport, 5 out but passive or told to stay, 6 out but found no way to its target.
-- Solo fights against creatures only, unless the report says otherwise. Only Unholy (class 6, spec 2) and Frost
-- (class 8, spec 2) have a pet of their own, so read death knights and mages per spec.

SET @from = 0;

-- 6. Why the pet dealt nothing, and what such fights cost: share of all fights, deaths and length, next to the fights
--    in which the pet did deal damage (state 'with pet').
SELECT `class`, `spec`, `level_band`, `state`, COUNT(*) AS `fights`,
       ROUND(100 * COUNT(*) / SUM(COUNT(*)) OVER (PARTITION BY `class`, `spec`, `level_band`), 1) AS `fights_pct`,
       ROUND(1000 * AVG(`died`), 1) AS `deaths_per_1000`,
       ROUND(AVG(`duration_ms`) / 1000, 1) AS `avg_fight_sec`
FROM (SELECT `class`, `spec`, `died`, `duration_ms`,
             CASE WHEN `level` <= 80 THEN '001-080' WHEN `level` <= 130 THEN '081-130' WHEN `level` <= 160 THEN '131-160'
            WHEN `level` <= 189 THEN '161-189' WHEN `level` <= 229 THEN '190-229' ELSE '230-255' END AS `level_band`,
             IF(`damage_pet` > 0, 'with pet', ELT(`pet_state_end` + 1, 'owns none', 'out', 'dead', 'not out', 'put away',
                'passive or staying', 'no way')) AS `state`
      FROM `dc_bench_fight`
      WHERE `id` >= @from AND `class` IN (3, 6, 8, 9) AND `level` >= 10 AND `is_bot` = 1 AND `group_size` = 1
        AND `target_entry` > 0
        AND `damage_taken_players` = 0) AS `f`
GROUP BY `class`, `spec`, `level_band`, `state`
ORDER BY `class`, `spec`, `level_band`, `fights` DESC;

-- 7. How well the pet does its work: its share of the damage dealt and of the damage taken (that is aggro), its deaths,
--    when it first hits, and how much of its own health it loses per fight. Only fights in which it dealt damage.
SELECT `class`, `spec`,
       CASE WHEN `level` <= 80 THEN '001-080' WHEN `level` <= 130 THEN '081-130' WHEN `level` <= 160 THEN '131-160'
            WHEN `level` <= 189 THEN '161-189' WHEN `level` <= 229 THEN '190-229' ELSE '230-255' END AS `level_band`,
       COUNT(*) AS `fights`,
       ROUND(100 * SUM(`damage_pet`) / SUM(`damage_player` + `damage_pet` + `damage_minion`), 1) AS `dealt_share_pct`,
       ROUND(100 * SUM(`pet_damage_taken`) / SUM(`damage_taken` + `pet_damage_taken`), 1) AS `taken_share_pct`,
       ROUND(1000 * SUM(`pet_deaths`) / COUNT(*), 1) AS `pet_deaths_per_1000`,
       ROUND(AVG(`pet_first_hit_ms`) / 1000, 1) AS `first_hit_sec`,
       ROUND(100 * AVG(`pet_damage_taken` / GREATEST(`pet_max_health`, 1)), 1) AS `pet_health_lost_pct`,
       ROUND(100 * AVG(`pet_healing_taken` / GREATEST(`pet_max_health`, 1)), 1) AS `pet_health_healed_pct`,
       ROUND(AVG(`pet_attack_power`)) AS `pet_attack_power`
FROM `dc_bench_fight`
WHERE `id` >= @from AND `class` IN (3, 6, 8, 9) AND `is_bot` = 1 AND `group_size` = 1 AND `target_entry` > 0
  AND `damage_taken_players` = 0 AND `damage_pet` > 0
GROUP BY `class`, `spec`, `level_band`
ORDER BY `class`, `spec`, `level_band`;

-- 8. Hunter pet families. Compare them only inside one talent tree of the HUNTER (spec): exotic families belong to Beast
--    Mastery alone, so their higher share is the hunter's talents and not the animal. bots says how many hunters a row
--    stands on: three hunters say nothing. Talent trees of the families:
--    Ferocity  1 Wolf, 2 Cat, 7 Carrion Bird, 11 Raptor, 12 Tallstrider, 25 Hyena, 37 Moth, 39 Devilsaur, 44 Wasp,
--              45 Core Hound, 46 Spirit Beast, 50 Fox, 52 Dog
--    Tenacity  4 Bear, 5 Boar, 6 Crocolisk, 8 Crab, 9 Gorilla, 20 Scorpid, 21 Turtle, 32 Warp Stalker, 42 Worm, 43 Rhino,
--              55 Shale Spider, 56 Direhorn, 57 Feathermane, 59 Quilen, 60 Blood Beast
--    Cunning   3 Spider, 24 Bat, 26 Bird of Prey, 27 Wind Serpent, 30 Dragonhawk, 31 Ravager, 33 Sporebat, 34 Nether Ray,
--              35 Serpent, 38 Chimaera, 41 Silithid, 58 Mechanical
SELECT f.`spec`,
       CASE WHEN f.`level` <= 80 THEN '001-080' WHEN f.`level` <= 130 THEN '081-130' WHEN f.`level` <= 160 THEN '131-160'
            WHEN f.`level` <= 189 THEN '161-189' WHEN f.`level` <= 229 THEN '190-229' ELSE '230-255' END AS `level_band`,
       ct.`family`, COUNT(DISTINCT f.`guid`) AS `bots`, COUNT(*) AS `fights`,
       ROUND(100 * SUM(f.`damage_pet`) / SUM(f.`damage_player` + f.`damage_pet` + f.`damage_minion`), 1) AS `dealt_share_pct`,
       ROUND(100 * SUM(f.`pet_damage_taken`) / SUM(f.`damage_taken` + f.`pet_damage_taken`), 1) AS `taken_share_pct`,
       ROUND(1000 * AVG(f.`died`), 1) AS `deaths_per_1000`,
       ROUND(1000 * SUM(f.`pet_deaths`) / COUNT(*), 1) AS `pet_deaths_per_1000`
FROM `dc_bench_fight` f
JOIN `acore_world`.`creature_template` ct ON ct.`entry` = f.`pet_entry`
WHERE f.`id` >= @from AND f.`class` = 3 AND f.`is_bot` = 1 AND f.`group_size` = 1 AND f.`target_entry` > 0
  AND f.`damage_taken_players` = 0 AND f.`damage_pet` > 0
GROUP BY f.`spec`, `level_band`, ct.`family`
ORDER BY f.`spec`, `level_band`, `dealt_share_pct` DESC;

-- 9. Maps on which hunters and warlocks fight without their pet most often (at least 200 fights).
SELECT `map`, `class`, COUNT(*) AS `fights`,
       ROUND(100 * AVG(`damage_pet` = 0), 1) AS `without_pet_pct`,
       ROUND(100 * AVG(`damage_pet` = 0 AND `pet_state_end` = 6), 1) AS `no_way_pct`,
       ROUND(100 * AVG(`damage_pet` = 0 AND `pet_state_end` IN (2, 3)), 1) AS `dead_or_not_out_pct`
FROM `dc_bench_fight`
WHERE `id` >= @from AND `class` IN (3, 9) AND `level` >= 10 AND `is_bot` = 1 AND `group_size` = 1 AND `target_entry` > 0
GROUP BY `map`, `class`
HAVING COUNT(*) >= 200
ORDER BY `without_pet_pct` DESC
LIMIT 40;

-- 10. Bots that fight mostly without their pet (at least 50 fights). Look at one with .playerbots pet <name>.
SELECT f.`guid`, c.`name`, f.`class`, f.`spec`, MAX(f.`level`) AS `level`, COUNT(*) AS `fights`,
       ROUND(100 * AVG(f.`damage_pet` = 0), 1) AS `without_pet_pct`,
       SUM(f.`damage_pet` = 0 AND f.`pet_state_end` = 0) AS `owns_none`,
       SUM(f.`damage_pet` = 0 AND f.`pet_state_end` = 2) AS `dead`,
       SUM(f.`damage_pet` = 0 AND f.`pet_state_end` = 3) AS `not_out`,
       SUM(f.`damage_pet` = 0 AND f.`pet_state_end` IN (1, 5, 6)) AS `out_without_damage`
FROM `dc_bench_fight` f
JOIN `characters` c ON c.`guid` = f.`guid`
WHERE f.`id` >= @from AND f.`class` IN (3, 9) AND f.`level` >= 10 AND f.`is_bot` = 1 AND f.`target_entry` > 0
GROUP BY f.`guid`, c.`name`, f.`class`, f.`spec`
HAVING COUNT(*) >= 50 AND `without_pet_pct` > 50
ORDER BY `without_pet_pct` DESC, `fights` DESC
LIMIT 60;

-- 11. The same as 7 for fights against players (battlegrounds, arenas, world PvP) and for groups.
SELECT IF(`damage_taken_players` > 0, 'players', 'group') AS `kind`, `class`, `spec`,
       CASE WHEN `level` <= 80 THEN '001-080' WHEN `level` <= 130 THEN '081-130' WHEN `level` <= 160 THEN '131-160'
            WHEN `level` <= 189 THEN '161-189' WHEN `level` <= 229 THEN '190-229' ELSE '230-255' END AS `level_band`,
       COUNT(*) AS `fights`,
       ROUND(100 * AVG(`damage_pet` = 0), 1) AS `without_pet_pct`,
       ROUND(100 * SUM(`damage_pet`) / SUM(`damage_player` + `damage_pet` + `damage_minion`), 1) AS `dealt_share_pct`,
       ROUND(100 * SUM(`pet_damage_taken`) / SUM(`damage_taken` + `pet_damage_taken`), 1) AS `taken_share_pct`,
       ROUND(1000 * SUM(`pet_deaths`) / COUNT(*), 1) AS `pet_deaths_per_1000`
FROM `dc_bench_fight`
WHERE `id` >= @from AND `class` IN (3, 6, 8, 9) AND `is_bot` = 1
  AND (`damage_taken_players` > 0 OR (`group_size` > 1 AND `target_entry` > 0))
GROUP BY `kind`, `class`, `spec`, `level_band`
ORDER BY `kind`, `class`, `spec`, `level_band`;

-- 12. What hunter pets cast (dc_bench_spell): how often per fight, and for spells without damage (Growl 2649 and its
--     ranks, howls, heals) how many did not land (source 3). dc_bench_spell gets about 8 million rows a day, so set
--     @spell_from close to the newest id, for example
--       SELECT MAX(`id`) - 2000000 FROM `dc_bench_spell`;
--     The daily files ~/perf-data/impact/data/pet-spells-*.tsv keep the same numbers for good.
SET @spell_from = 0;
SELECT `spec`,
       CASE WHEN `level` <= 80 THEN '001-080' WHEN `level` <= 130 THEN '081-130' WHEN `level` <= 160 THEN '131-160'
            WHEN `level` <= 189 THEN '161-189' WHEN `level` <= 229 THEN '190-229' ELSE '230-255' END AS `level_band`,
       `spell_id`, COUNT(DISTINCT `guid`) AS `bots`,
       SUM(`source` = 1) AS `fights`,
       ROUND(SUM(IF(`source` = 1, `hits`, 0)) / GREATEST(SUM(`source` = 1), 1), 1) AS `hits_per_fight`,
       ROUND(100 * SUM(IF(`source` = 3, `hits`, 0)) / SUM(`hits`), 1) AS `not_landed_pct`,
       ROUND(SUM(`damage`) / GREATEST(SUM(IF(`source` = 1, `hits`, 0)), 1)) AS `damage_per_hit`
FROM `dc_bench_spell`
WHERE `id` >= @spell_from AND `class` = 3 AND `is_bot` = 1 AND `source` IN (1, 3)
GROUP BY `spec`, `level_band`, `spell_id`
HAVING `fights` >= 100
ORDER BY `spec`, `level_band`, `fights` DESC;

-- 13. Temperaments (needs 03_combat_meter_pet_traits.sql). dealt_index and length_index compare a fight only with fights of
--     the same class, spec and ten levels: 100 is the average of them. With wide level bands, groups made by chance came out
--     between 87 and 118; with ten levels between 94 and 107 (12-26, 50 bots each). One temperament moves the
--     pair by about 1%, so only a number more than 10 away from 100 with 30 bots or more says something: it is a fault.
--     For smaller differences let DC.Pets.Identity.BotRedrawHours = 24 run for a week.
WITH `f` AS (
  SELECT `guid`, `class`, `spec`, `pet_nature`, `died`, `duration_ms`, `pet_deaths`, `damage_pet`,
         `damage_player` + `damage_pet` + `damage_minion` AS `dealt`,
         `level` DIV 10 AS `ten`
  FROM `dc_bench_fight`
  WHERE `id` >= @from AND `class` IN (3, 9) AND `is_bot` = 1 AND `group_size` = 1 AND `target_entry` > 0
    AND `damage_taken_players` = 0 AND `damage_pet` > 0 AND `duration_ms` > 0 AND `pet_nature` > 0),
`a` AS (
  SELECT `class`, `spec`, `ten`, SUM(`dealt`) / SUM(`duration_ms`) AS `speed`, AVG(`duration_ms`) AS `length`
  FROM `f` GROUP BY `class`, `spec`, `ten`)
SELECT `f`.`class`, `f`.`pet_nature`, SUBSTRING_INDEX(`n`.`comment`, ':', 1) AS `name`,
       COUNT(DISTINCT `f`.`guid`) AS `bots`, COUNT(*) AS `fights`,
       ROUND(100 * SUM(`f`.`dealt` / `a`.`speed`) / SUM(`f`.`duration_ms`), 1) AS `dealt_index`,
       ROUND(100 * AVG(`f`.`duration_ms` / `a`.`length`), 1) AS `length_index`,
       ROUND(100 * SUM(`f`.`damage_pet`) / SUM(`f`.`dealt`), 1) AS `dealt_share_pct`,
       ROUND(1000 * AVG(`f`.`died`), 1) AS `deaths_per_1000`,
       ROUND(1000 * SUM(`f`.`pet_deaths`) / COUNT(*), 1) AS `pet_deaths_per_1000`
FROM `f`
JOIN `a` ON `a`.`class` = `f`.`class` AND `a`.`spec` = `f`.`spec` AND `a`.`ten` = `f`.`ten`
LEFT JOIN `acore_world`.`dc_pet_natures` `n` ON `n`.`id` = `f`.`pet_nature`
GROUP BY `f`.`class`, `f`.`pet_nature`, `n`.`comment`
ORDER BY `f`.`class`, `dealt_index` DESC;

-- 14. Quirks, read like 13. A pet with two quirks counts for both.
WITH `f` AS (
  SELECT `guid`, `class`, `spec`, `pet_quirk1`, `pet_quirk2`, `died`, `duration_ms`, `pet_deaths`, `damage_pet`,
         `damage_player` + `damage_pet` + `damage_minion` AS `dealt`,
         `level` DIV 10 AS `ten`
  FROM `dc_bench_fight`
  WHERE `id` >= @from AND `class` IN (3, 9) AND `is_bot` = 1 AND `group_size` = 1 AND `target_entry` > 0
    AND `damage_taken_players` = 0 AND `damage_pet` > 0 AND `duration_ms` > 0 AND `pet_nature` > 0),
`a` AS (
  SELECT `class`, `spec`, `ten`, SUM(`dealt`) / SUM(`duration_ms`) AS `speed`
  FROM `f` GROUP BY `class`, `spec`, `ten`)
SELECT `f`.`class`, `q`.`id`, SUBSTRING_INDEX(`q`.`comment`, ':', 1) AS `name`, `q`.`weight`,
       COUNT(DISTINCT `f`.`guid`) AS `bots`, COUNT(*) AS `fights`,
       ROUND(100 * SUM(`f`.`dealt` / `a`.`speed`) / SUM(`f`.`duration_ms`), 1) AS `dealt_index`,
       ROUND(1000 * AVG(`f`.`died`), 1) AS `deaths_per_1000`,
       ROUND(1000 * SUM(`f`.`pet_deaths`) / COUNT(*), 1) AS `pet_deaths_per_1000`
FROM `f`
JOIN `a` ON `a`.`class` = `f`.`class` AND `a`.`spec` = `f`.`spec` AND `a`.`ten` = `f`.`ten`
JOIN `acore_world`.`dc_pet_quirks` `q` ON `q`.`id` IN (`f`.`pet_quirk1`, `f`.`pet_quirk2`)
GROUP BY `f`.`class`, `q`.`id`, `q`.`comment`, `q`.`weight`
ORDER BY `f`.`class`, `dealt_index` DESC;

-- 15. Food of hunter pets (needs 04_combat_meter_pet_food.sql), read like 13. food 0 is a pet that was not fed. Bots always
--     feed the favourite, so without DC.Perf.HalfTest = 1024 nearly every pet above level 10 is fed and row 0 has only the
--     first seconds of a pet. With it, row 0 is the other half of the same bots: compare dealt_index with it. Expect 1 to 4
--     index points for meat, fish and fruit and none for the others; both halves have the aura of the pet's family.
WITH `f` AS (
  SELECT `guid`, `spec`, `pet_food`, `died`, `duration_ms`, `pet_deaths`, `damage_pet`,
         `damage_player` + `damage_pet` + `damage_minion` AS `dealt`,
         `level` DIV 10 AS `ten`
  FROM `dc_bench_fight`
  WHERE `id` >= @from AND `class` = 3 AND `is_bot` = 1 AND `group_size` = 1 AND `target_entry` > 0
    AND `damage_taken_players` = 0 AND `damage_pet` > 0 AND `duration_ms` > 0),
`a` AS (
  SELECT `spec`, `ten`, SUM(`dealt`) / SUM(`duration_ms`) AS `speed`
  FROM `f` GROUP BY `spec`, `ten`)
SELECT `f`.`pet_food`, IFNULL(SUBSTRING_INDEX(`b`.`comment`, ':', 1), 'not fed') AS `name`,
       IF(`f`.`pet_food` > 10, 'favourite', '') AS `kind`,
       COUNT(DISTINCT `f`.`guid`) AS `bots`, COUNT(*) AS `fights`,
       ROUND(100 * SUM(`f`.`dealt` / `a`.`speed`) / SUM(`f`.`duration_ms`), 1) AS `dealt_index`,
       ROUND(100 * SUM(`f`.`damage_pet`) / SUM(`f`.`dealt`), 1) AS `dealt_share_pct`,
       ROUND(1000 * AVG(`f`.`died`), 1) AS `deaths_per_1000`,
       ROUND(1000 * SUM(`f`.`pet_deaths`) / COUNT(*), 1) AS `pet_deaths_per_1000`
FROM `f`
JOIN `a` ON `a`.`spec` = `f`.`spec` AND `a`.`ten` = `f`.`ten`
LEFT JOIN `acore_world`.`dc_pet_food_buffs` `b` ON `b`.`food_type` = `f`.`pet_food` MOD 10
GROUP BY `f`.`pet_food`, `b`.`comment`
ORDER BY `f`.`pet_food`;

-- 16. Bond level of class pets (needs 05_combat_meter_pet_bond.sql). For bots it is their own level in steps of 25, so the
--     levels cannot be compared with each other. What to look at: from bond level 9 to 10 (character level 250) a hunter pet
--     gets one more talent point, and its share of the damage must not jump there by more than about one point.
SELECT `class`, `spec`, `pet_bond`, MIN(`level`) AS `from_level`, MAX(`level`) AS `to_level`,
       COUNT(DISTINCT `guid`) AS `bots`, COUNT(*) AS `fights`,
       ROUND(100 * SUM(`damage_pet`) / SUM(`damage_player` + `damage_pet` + `damage_minion`), 1) AS `dealt_share_pct`,
       ROUND(1000 * AVG(`died`), 1) AS `deaths_per_1000`
FROM `dc_bench_fight`
WHERE `id` >= @from AND `class` IN (3, 6, 8, 9) AND `is_bot` = 1 AND `group_size` = 1 AND `target_entry` > 0
  AND `damage_taken_players` = 0 AND `damage_pet` > 0 AND `duration_ms` > 0
GROUP BY `class`, `spec`, `pet_bond`
ORDER BY `class`, `spec`, `pet_bond`;
