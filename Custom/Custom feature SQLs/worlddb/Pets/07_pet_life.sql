-- What a class pet does by itself, and wild beasts that are something special (class pet expansion, stage 7).
-- Written by tools/pets/gen_pet_life.py.
-- Database: acore_world. Run it while the server is stopped and BEFORE the new worldserver starts: a server that knows
-- this stage ends at startup when the three tables are missing.
-- The spells 970501-970503 must be in the server's Spell.dbc. What is missing there is left out, with a line in the
-- log.

CREATE TABLE IF NOT EXISTS `dc_pet_wild_variants` (
  `id` TINYINT UNSIGNED NOT NULL COMMENT 'dc_pet_identity.variant',
  `weight` TINYINT UNSIGNED NOT NULL COMMENT 'how many of 100 variants',
  `size_pct` TINYINT UNSIGNED NOT NULL COMMENT 'of the usual size, the beast and the pet it becomes',
  `spell` INT UNSIGNED NOT NULL COMMENT 'the aura of the beast',
  `comment` VARCHAR(255) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '',
  PRIMARY KEY (`id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='DarkChaos: special wild beasts';

CREATE TABLE IF NOT EXISTS `dc_pet_rest_poses` (
  `family` INT UNSIGNED NOT NULL COMMENT 'CreatureFamily.dbc; a family that is missing stays on its feet',
  `stand_state` TINYINT UNSIGNED NOT NULL COMMENT '1 sits, 3 lies',
  `comment` VARCHAR(255) COLLATE utf8mb4_unicode_ci NOT NULL DEFAULT '',
  PRIMARY KEY (`family`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='DarkChaos: how class pets rest';

CREATE TABLE IF NOT EXISTS `dc_pet_chatter` (
  `id` SMALLINT UNSIGNED NOT NULL,
  `mood` TINYINT UNSIGNED NOT NULL COMMENT '1 greets, 2 rests, 3 a boss is dead, 4 its owner is badly hurt',
  `creature_type` TINYINT UNSIGNED NOT NULL DEFAULT 0 COMMENT 'creature_template.type, 0 any',
  `nature` TINYINT UNSIGNED NOT NULL DEFAULT 0 COMMENT 'dc_pet_natures.id, 0 any',
  `emote` SMALLINT UNSIGNED NOT NULL DEFAULT 0 COMMENT 'Emotes.dbc, not while it fights',
  `text` VARCHAR(255) COLLATE utf8mb4_unicode_ci NOT NULL COMMENT 'the first word becomes the name of the pet',
  PRIMARY KEY (`id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_ci COMMENT='DarkChaos: what class pets say';

DELETE FROM `dc_pet_wild_variants`;
INSERT INTO `dc_pet_wild_variants` (`id`, `weight`, `size_pct`, `spell`, `comment`) VALUES
(1, 25, 118, 970501, 'Alpha'),
(2, 35, 110, 970502, 'Elder'),
(3, 40, 85, 970503, 'Runt');

DELETE FROM `dc_pet_rest_poses`;
INSERT INTO `dc_pet_rest_poses` (`family`, `stand_state`, `comment`) VALUES
(1, 3, 'Wolf'),
(2, 3, 'Cat'),
(4, 3, 'Bear'),
(21, 3, 'Turtle'),
(25, 3, 'Hyena'),
(26, 1, 'Bird of Prey'),
(45, 3, 'Core Hound'),
(46, 3, 'Spirit Beast'),
(50, 3, 'Fox');

DELETE FROM `dc_pet_chatter`;
INSERT INTO `dc_pet_chatter` (`id`, `mood`, `creature_type`, `nature`, `emote`, `text`) VALUES
(1, 1, 0, 1, 0, '%s looks around for something to fight.'),
(2, 1, 0, 1, 0, '%s is here, and in the mood for trouble.'),
(3, 1, 0, 2, 0, '%s is here and already wants to move on.'),
(4, 1, 0, 2, 0, '%s runs a circle around you, just because.'),
(5, 1, 0, 3, 0, '%s has noticed you long before you called.'),
(6, 1, 0, 3, 0, '%s looks at you, then at the horizon, then at you again.'),
(7, 1, 0, 4, 0, '%s takes the usual place at your side.'),
(8, 1, 0, 4, 0, '%s is here, as always.'),
(9, 1, 0, 5, 0, '%s is so happy to see you that it nearly runs you over.'),
(10, 1, 0, 5, 0, '%s has been waiting for this all day.'),
(11, 1, 0, 6, 0, '%s comes closer without any hurry.'),
(12, 1, 0, 6, 0, '%s has waited for you and did not mind.'),
(13, 1, 0, 7, 0, '%s shakes off the dust of the road and is ready.'),
(14, 1, 0, 7, 0, '%s is ready for anything, and shows it.'),
(15, 1, 0, 8, 0, '%s greets you with a friendly push that nearly knocks you over.'),
(16, 1, 0, 8, 0, '%s has been in trouble again, and looks proud of it.'),
(17, 1, 0, 9, 0, '%s nods at you. That is all.'),
(18, 1, 0, 9, 0, '%s is here and makes nothing of it.'),
(19, 1, 0, 10, 0, '%s arrives, and the ground lets you know.'),
(20, 1, 0, 10, 0, '%s leans on you. It is meant kindly.'),
(21, 1, 0, 11, 0, '%s looks behind you first, then at you.'),
(22, 1, 0, 11, 0, '%s makes sure that you came alone.'),
(23, 1, 0, 12, 0, '%s has clearly slept outside, and liked it.'),
(24, 1, 0, 12, 0, '%s brings the smell of wind and rain.'),
(25, 1, 1, 0, 0, '%s takes in your scent and is content.'),
(26, 1, 3, 0, 0, '%s is here. A contract is a contract.'),
(27, 1, 4, 0, 0, '%s takes shape beside you.'),
(28, 1, 6, 0, 0, '%s has crawled back to you.'),
(29, 2, 0, 1, 0, '%s rests, but would rather be fighting.'),
(30, 2, 0, 1, 0, '%s stares at everything that moves.'),
(31, 2, 0, 2, 0, '%s cannot find a place that is good enough.'),
(32, 2, 0, 2, 0, '%s settles down. Then gets up. Then settles down again.'),
(33, 2, 0, 3, 0, '%s listens to something you cannot hear.'),
(34, 2, 0, 3, 0, '%s rests, and still notices everything.'),
(35, 2, 0, 4, 0, '%s rests, as if nothing could ever happen.'),
(36, 2, 0, 4, 0, '%s settles down beside you and stays there.'),
(37, 2, 0, 5, 0, '%s rests, but only until you say the word.'),
(38, 2, 0, 5, 0, '%s looks at you every few moments. Is it time yet?'),
(39, 2, 0, 6, 0, '%s settles down and lets the world go by.'),
(40, 2, 0, 6, 0, '%s has all the time in the world.'),
(41, 2, 0, 7, 0, '%s needs no blanket and no fire.'),
(42, 2, 0, 7, 0, '%s could rest on bare rock, and does.'),
(43, 2, 0, 8, 0, '%s rests like a boulder.'),
(44, 2, 0, 8, 0, '%s dares anybody to disturb this rest.'),
(45, 2, 0, 9, 0, '%s looks into the distance and shows no feelings at all.'),
(46, 2, 0, 9, 0, '%s rests without a sound.'),
(47, 2, 0, 10, 0, '%s needs a little more room to rest. And a little more.'),
(48, 2, 0, 10, 0, '%s settles down with a thud.'),
(49, 2, 0, 11, 0, '%s chooses the spot with the best view of the way out.'),
(50, 2, 0, 11, 0, '%s rests, but not so deeply as to miss anything.'),
(51, 2, 0, 12, 0, '%s makes a bed out of what is there.'),
(52, 2, 0, 12, 0, '%s settles down wherever it happens to stand.'),
(53, 2, 1, 0, 0, '%s dozes off for a moment.'),
(54, 2, 3, 0, 0, '%s counts the ways out of its contract.'),
(55, 2, 4, 0, 0, '%s holds still, as far as it can.'),
(56, 2, 6, 0, 0, '%s stares into nothing. It is good at that.'),
(57, 3, 0, 1, 0, '%s wants another one. Now.'),
(58, 3, 0, 2, 0, '%s can hardly stand still after this fight.'),
(59, 3, 0, 3, 0, '%s looks the fallen enemy over for anything of interest.'),
(60, 3, 0, 4, 0, '%s looks back at you. That is done.'),
(61, 3, 0, 5, 0, '%s wants you to have seen that. Did you see that?'),
(62, 3, 0, 6, 0, '%s knew that it was only a matter of time.'),
(63, 3, 0, 7, 0, '%s is a little battered and very pleased.'),
(64, 3, 0, 8, 0, '%s has had worse mornings than this fight.'),
(65, 3, 0, 9, 0, '%s takes a short look at the fallen enemy and turns away.'),
(66, 3, 0, 10, 0, '%s stands next to the fallen enemy and still looks bigger.'),
(67, 3, 0, 11, 0, '%s watches the fallen enemy for a while. You never know.'),
(68, 3, 0, 12, 0, '%s has survived one more story worth telling.'),
(69, 3, 1, 0, 53, '%s lets the whole world know who won.'),
(70, 3, 3, 0, 53, '%s enjoyed that a little too much.'),
(71, 3, 4, 0, 0, '%s swells with pride, and with everything else.'),
(72, 3, 6, 0, 0, '%s looks at the fallen enemy and is hungry.'),
(73, 4, 0, 1, 0, '%s sees you bleed and gets very, very angry.'),
(74, 4, 0, 2, 0, '%s does not know where to run first to help you.'),
(75, 4, 0, 3, 0, '%s has counted your wounds and does not like the number.'),
(76, 4, 0, 4, 0, '%s moves between you and the danger.'),
(77, 4, 0, 5, 0, '%s throws everything into the fight to save you.'),
(78, 4, 0, 6, 0, '%s stays calm. One of you has to.'),
(79, 4, 0, 7, 0, '%s would take the next blow for you.'),
(80, 4, 0, 8, 0, '%s has taken harder hits than this, and hopes that you can too.'),
(81, 4, 0, 9, 0, '%s shows no fear, but does not leave your side.'),
(82, 4, 0, 10, 0, '%s makes a wall between you and the enemy.'),
(83, 4, 0, 11, 0, '%s saw this coming and would like to leave.'),
(84, 4, 0, 12, 0, '%s knows worse places to bleed than this, but not many.'),
(85, 4, 1, 0, 0, '%s wants nothing and nobody to come near you.'),
(86, 4, 3, 0, 0, '%s wonders who inherits a contract like yours.'),
(87, 4, 4, 0, 0, '%s surges toward the one who hurt you.'),
(88, 4, 6, 0, 0, '%s could show you what comes after this. Better not.');

DELETE FROM `spell_script_names` WHERE `spell_id` BETWEEN 970501 AND 970503;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(970501, 'spell_dc_pet_wild_variant'),
(970502, 'spell_dc_pet_wild_variant'),
(970503, 'spell_dc_pet_wild_variant');
