-- Takes 12_pet_traits_only_give.sql back: the notes and the text of before. Database: acore_world.

DELETE FROM `dc_pet_natures`;
INSERT INTO `dc_pet_natures` (`id`, `spell`, `comment`) VALUES
(1, 970101, 'Fierce: Deals 4% more damage, but attacks 7% and casts 4% slower.'),
(2, 970102, 'Restless: Attacks 7% and casts 4% faster, but deals 4% less damage.'),
(3, 970103, 'Keen: Critical chance increased by 4%, but deals 4% less damage.'),
(4, 970104, 'Steady: Deals 4% more damage, but critical chance is 4% lower.'),
(5, 970105, 'Eager: Attacks 7% and casts 4% faster, but critical chance is 4% lower.'),
(6, 970106, 'Patient: Critical chance increased by 4%, but attacks 7% and casts 4% slower.'),
(7, 970107, 'Hardy: Has 4% more health, but 10% less armor.'),
(8, 970108, 'Tough: Has 10% more armor, but 4% less health.'),
(9, 970109, 'Stoic: Takes 4% less damage, but has 4% less health.'),
(10, 970110, 'Burly: Has 4% more health, but takes 4% more damage.'),
(11, 970111, 'Wary: Takes 4% less damage, but has 10% less armor.'),
(12, 970112, 'Rugged: Has 10% more armor, but takes 4% more damage.');

DELETE FROM `dc_pet_quirks`;
INSERT INTO `dc_pet_quirks` (`id`, `spell`, `weight`, `comment`) VALUES
(1, 970121, 60, 'Warm-Blooded: Enemies deal 6% less Frost damage to it, but 6% more Fire damage.'),
(2, 970122, 60, 'Cold-Blooded: Enemies deal 6% less Fire damage to it, but 6% more Frost damage.'),
(3, 970123, 60, 'Down-to-Earth: Enemies deal 6% less Nature damage to it, but 6% more Arcane damage.'),
(4, 970124, 60, 'Dreamy: Enemies deal 6% less Arcane damage to it, but 6% more Nature damage.'),
(5, 970125, 60, 'Dusk-Born: Enemies deal 6% less Shadow damage to it, but 6% more Fire damage.'),
(6, 970126, 60, 'Dawn-Born: Enemies deal 6% less Fire damage to it, but 6% more Shadow damage.'),
(7, 970127, 60, 'Soft-Footed: Causes 8% less threat, but has 1% less health.'),
(8, 970128, 60, 'Loud: Causes 8% more threat, but takes 1% more damage.'),
(9, 970129, 60, 'Splasher: Swims 25% faster, but takes 3% more Nature damage.'),
(10, 970130, 60, 'Quick Healer: Regenerates health 25% faster, but healing on it is 4% weaker.'),
(11, 970131, 60, 'Cuddly: Healing on it is 6% stronger, but it regenerates health 25% slower.'),
(12, 970132, 60, 'Stubborn: Stuns on it are 12% shorter, but it has 1% less health.'),
(13, 970133, 60, 'Brave: Fear on it is 12% shorter, but it takes 1% more damage.'),
(14, 970134, 30, 'Pack Rival: Deals 4% more damage to beasts, but 4% less to humanoids.'),
(15, 970135, 30, 'Thug: Deals 4% more damage to humanoids, but 4% less to beasts.'),
(16, 970136, 30, 'Grave Digger: Deals 5% more damage to undead, but 5% less to demons.'),
(17, 970137, 30, 'Demon Hater: Deals 5% more damage to demons, but 5% less to undead.'),
(18, 970138, 30, 'Giant Slayer: Deals 5% more damage to dragonkin and giants, but 5% less to elementals and machines.'),
(19, 970139, 30, 'Stone Biter: Deals 5% more damage to elementals and machines, but 5% less to dragonkin and giants.'),
(20, 970140, 30, 'Nimble: Dodges 2% more attacks, but has 6% less armor.'),
(21, 970141, 30, 'Slippery: Slows and roots on it are 15% shorter, but it has 2% less health.'),
(22, 970142, 10, 'Daredevil: Critical hits deal 10% more damage, but critical chance is 1% lower.'),
(23, 970143, 10, 'Night Hunter: Deals 3% more damage at night, and 3% less by day.'),
(24, 970144, 10, 'Sun Basker: Deals 3% more damage by day, and 3% less at night.'),
(25, 970145, 10, 'Loner: Deals 3% more damage while its owner is alone, and 3% less in a group.'),
(26, 970146, 10, 'Pack Animal: Deals 3% more damage while its owner is in a group, and 3% less alone.');

UPDATE `npc_text` SET `text0_0` = 'Each pet has a temperament from the first day. It is good at one thing and pays for it with another, so there is no best one, only one that suits you.$B$BThen there are quirks. One at first, and a second one when the two of you know each other well.$B$BIf you cannot live with what you got, I have a tonic. It changes the temperament and all quirks at once, and nobody can say into what.' WHERE `ID` = 880001;
