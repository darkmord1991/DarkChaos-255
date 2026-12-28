-- Temperaments and quirks of class pets only give, nothing is taken away any more (owner, 2026-12-27).
-- Database: acore_world. The same rows as in 02_pet_identity.sql of today, for a database that had the file before.
-- The amounts are in Spell.dbc; here are the notes to each row and what the Beast Handler says. No id changes, so
-- every pet keeps the temperament and the quirks it has. Can run while the server is up; the text shows after a restart.

DELETE FROM `dc_pet_natures`;
INSERT INTO `dc_pet_natures` (`id`, `spell`, `comment`) VALUES
(1, 970101, 'Fierce: Deals 4% more damage.'),
(2, 970102, 'Restless: Attacks 7% and casts 4% faster.'),
(3, 970103, 'Keen: Critical chance increased by 4%.'),
(4, 970104, 'Steady: Deals 2% more damage, attacks 4% and casts 2% faster.'),
(5, 970105, 'Eager: Critical chance increased by 2%, attacks 4% and casts 2% faster.'),
(6, 970106, 'Patient: Critical chance increased by 2%, and deals 2% more damage.'),
(7, 970107, 'Hardy: Has 4% more health.'),
(8, 970108, 'Tough: Has 10% more armor.'),
(9, 970109, 'Stoic: Takes 4% less damage.'),
(10, 970110, 'Burly: Has 2% more health and 5% more armor.'),
(11, 970111, 'Wary: Takes 2% less damage and has 5% more armor.'),
(12, 970112, 'Rugged: Has 2% more health and takes 2% less damage.');

DELETE FROM `dc_pet_quirks`;
INSERT INTO `dc_pet_quirks` (`id`, `spell`, `weight`, `comment`) VALUES
(1, 970121, 60, 'Warm-Blooded: Takes 6% less Frost damage.'),
(2, 970122, 60, 'Cold-Blooded: Takes 6% less Fire damage.'),
(3, 970123, 60, 'Down-to-Earth: Takes 6% less Nature damage.'),
(4, 970124, 60, 'Dreamy: Takes 6% less Arcane damage.'),
(5, 970125, 60, 'Dusk-Born: Takes 6% less Shadow damage.'),
(6, 970126, 60, 'Dawn-Born: Takes 6% less Holy damage.'),
(7, 970127, 60, 'Soft-Footed: Runs 5% faster.'),
(8, 970128, 60, 'Loud: Causes 8% more threat.'),
(9, 970129, 60, 'Splasher: Swims 25% faster.'),
(10, 970130, 60, 'Quick Healer: Regenerates health 25% faster.'),
(11, 970131, 60, 'Cuddly: Healing on it is 6% stronger.'),
(12, 970132, 60, 'Stubborn: Stuns on it are 12% shorter.'),
(13, 970133, 60, 'Brave: Fear on it is 12% shorter.'),
(14, 970134, 30, 'Pack Rival: Deals 4% more damage to beasts.'),
(15, 970135, 30, 'Thug: Deals 4% more damage to humanoids.'),
(16, 970136, 30, 'Grave Digger: Deals 5% more damage to undead.'),
(17, 970137, 30, 'Demon Hater: Deals 5% more damage to demons.'),
(18, 970138, 30, 'Giant Slayer: Deals 5% more damage to dragonkin and giants.'),
(19, 970139, 30, 'Stone Biter: Deals 5% more damage to elementals and machines.'),
(20, 970140, 30, 'Nimble: Dodges 2% more attacks.'),
(21, 970141, 30, 'Slippery: Slows and roots on it are 15% shorter.'),
(22, 970142, 10, 'Daredevil: Critical hits deal 8% more damage.'),
(23, 970143, 10, 'Night Hunter: Deals 3% more damage at night.'),
(24, 970144, 10, 'Sun Basker: Deals 3% more damage by day.'),
(25, 970145, 10, 'Loner: Deals 3% more damage while its owner is alone.'),
(26, 970146, 10, 'Pack Animal: Deals 3% more damage while its owner is in a group.');

UPDATE `npc_text` SET `text0_0` = 'Each pet has a temperament from the first day. It is what your pet is good at: some bite harder, others are hard to bring down. None of them is a bad one.$B$BThen there are quirks, small gifts of its own. One at first, and a second one when the two of you know each other well.$B$BIf you would like others, I have a tonic. It changes the temperament and all quirks at once, and nobody can say into what.' WHERE `ID` = 880001;
