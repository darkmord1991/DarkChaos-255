-- Zul'Gurub (map 859): names of the C++ scripts and SmartAI of the trash
--
-- Run it again after 03_templates.sql. The core reads name and SmartAI of the normal entry in all modes, so the heroic and Mythic
-- templates have neither.
--   * SmartAI: Cataclysm's spells, two or three for each kind. The amounts stand in the spell rows (01_spells.sql): the core takes the
--     heroic row by itself. Only the sigils of the Zandalari Archon, which Zul'Aman has with the amounts of level 148, get theirs here
--     (action 218, flags 2 = normal, 12 = heroic and Mythic).
--   * Event types 9, 67, 105 and 106 read: first delay, repeat, distance (two numbers each).
--   * No conditions here: those of the spells are in 01_spells.sql.
-- Written by tools/zg_world_make_sql.py: change the tools, not this file.

UPDATE `creature_template` SET `AIName` = '', `ScriptName` = '' WHERE `entry` IN (52053, 52054, 52055, 52059, 52061, 52062, 52076, 52077, 52079, 52081, 52082, 52085, 52086, 52087, 52088, 52089, 52137, 52147, 52148, 52151, 52154, 52155, 52156, 52157, 52160, 52167, 52191, 52197, 52222, 52258, 52269, 52271, 52284, 52286, 52288, 52302, 52305, 52306, 52311, 52320, 52322, 52323, 52324, 52325, 52327, 52331, 52332, 52339, 52340, 52345, 52347, 52348, 52351, 52353, 52354, 52362, 52364, 52373, 52375, 52376, 52377, 52379, 52380, 52381, 52387, 52392, 52400, 52402, 52405, 52407, 52413, 52414, 52417, 52418, 52419, 52422, 52429, 52430, 52434, 52435, 52436, 52437, 52438, 52439, 52440, 52441, 52442, 52443, 52446, 52449, 52450, 52451, 52452, 52453, 52454, 52455, 52525, 52529, 52532, 52598, 52602, 52606, 52622, 52624, 52650, 52730, 52820, 52956, 52958, 52962, 53007, 53022, 53023, 53024, 53025, 53040, 53043, 53044, 53088, 53151, 859000, 859001, 859002, 7652053, 7652054, 7652055, 7652059, 7652061, 7652062, 7652076, 7652077, 7652079, 7652081, 7652082, 7652085, 7652086, 7652087, 7652088, 7652089, 7652137, 7652148, 7652151, 7652155, 7652157, 7652160, 7652167, 7652197, 7652258, 7652269, 7652271, 7652284, 7652286, 7652288, 7652302, 7652305, 7652306, 7652311, 7652320, 7652322, 7652323, 7652325, 7652327, 7652331, 7652332, 7652339, 7652340, 7652345, 7652348, 7652351, 7652353, 7652354, 7652362, 7652364, 7652373, 7652375, 7652376, 7652377, 7652379, 7652380, 7652381, 7652387, 7652392, 7652405, 7652413, 7652414, 7652417, 7652418, 7652419, 7652422, 7652430, 7652434, 7652435, 7652436, 7652437, 7652438, 7652440, 7652442, 7652525, 7652532, 7652598, 7652606, 7652624, 7652730, 7652956, 7652958, 7652962, 7752053, 7752054, 7752055, 7752059, 7752061, 7752062, 7752076, 7752077, 7752079, 7752081, 7752082, 7752085, 7752086, 7752087, 7752088, 7752089, 7752137, 7752148, 7752151, 7752155, 7752157, 7752160, 7752167, 7752197, 7752258, 7752269, 7752271, 7752284, 7752286, 7752288, 7752302, 7752305, 7752306, 7752311, 7752320, 7752322, 7752323, 7752325, 7752327, 7752331, 7752332, 7752339, 7752340, 7752345, 7752348, 7752351, 7752353, 7752354, 7752362, 7752364, 7752373, 7752375, 7752376, 7752377, 7752379, 7752380, 7752381, 7752387, 7752392, 7752405, 7752413, 7752414, 7752417, 7752418, 7752419, 7752422, 7752430, 7752434, 7752435, 7752436, 7752437, 7752438, 7752440, 7752442, 7752525, 7752532, 7752598, 7752606, 7752624, 7752730, 7752956, 7752958, 7752962);
UPDATE `creature_template` SET `AIName` = 'SmartAI' WHERE `entry` IN (52076, 52079, 52081, 52082, 52085, 52086, 52087, 52088, 52305, 52322, 52323, 52325, 52327, 52339, 52345, 52364, 52373, 52375, 52376, 52377, 52379, 52380, 52392, 52405, 52413, 52414, 52417, 52418, 52419, 52422, 52434, 52435, 52436, 52437, 52438, 52440, 52442, 52598, 52606, 52956, 52958, 52962);
UPDATE `creature_template` SET `ScriptName` = 'boss_grilek_zg859' WHERE `entry` IN (52258);
UPDATE `creature_template` SET `ScriptName` = 'boss_hazzarah_zg859' WHERE `entry` IN (52271);
UPDATE `creature_template` SET `ScriptName` = 'boss_jindo_zg859' WHERE `entry` IN (52148);
UPDATE `creature_template` SET `ScriptName` = 'boss_kilnara_zg859' WHERE `entry` IN (52059);
UPDATE `creature_template` SET `ScriptName` = 'boss_mandokir_zg859' WHERE `entry` IN (52151);
UPDATE `creature_template` SET `ScriptName` = 'boss_renataki_zg859' WHERE `entry` IN (52269);
UPDATE `creature_template` SET `ScriptName` = 'boss_venoxis_zg859' WHERE `entry` IN (52155);
UPDATE `creature_template` SET `ScriptName` = 'boss_wushoolay_zg859' WHERE `entry` IN (52286);
UPDATE `creature_template` SET `ScriptName` = 'boss_zanzil_zg859' WHERE `entry` IN (52053);
UPDATE `creature_template` SET `ScriptName` = 'npc_acrid_pool_zg859' WHERE `entry` IN (52197, 52320);
UPDATE `creature_template` SET `ScriptName` = 'npc_boulder_roller_zg859' WHERE `entry` IN (52348);
UPDATE `creature_template` SET `ScriptName` = 'npc_cache_artifact_zg859' WHERE `entry` IN (52449, 52451, 52453, 52455);
UPDATE `creature_template` SET `ScriptName` = 'npc_hazzarah_nightmare_zg859' WHERE `entry` IN (52284);
UPDATE `creature_template` SET `ScriptName` = 'npc_jindo_chain_zg859' WHERE `entry` IN (52430);
UPDATE `creature_template` SET `ScriptName` = 'npc_jindo_spirit_warrior_zg859' WHERE `entry` IN (52167, 52730);
UPDATE `creature_template` SET `ScriptName` = 'npc_jindo_twisted_spirit_zg859' WHERE `entry` IN (52624);
UPDATE `creature_template` SET `ScriptName` = 'npc_kilnara_pride_zg859' WHERE `entry` IN (52061);
UPDATE `creature_template` SET `ScriptName` = 'npc_mandokir_chained_spirit_zg859' WHERE `entry` IN (52156);
UPDATE `creature_template` SET `ScriptName` = 'npc_mandokir_ohgan_zg859' WHERE `entry` IN (52157);
UPDATE `creature_template` SET `ScriptName` = 'npc_poison_plant_zg859' WHERE `entry` IN (52331, 52332);
UPDATE `creature_template` SET `ScriptName` = 'npc_rolling_boulder_zg859' WHERE `entry` IN (52351, 52353, 52354);
UPDATE `creature_template` SET `ScriptName` = 'npc_tiki_lord_mu_loa_zg859' WHERE `entry` IN (52340);
UPDATE `creature_template` SET `ScriptName` = 'npc_tiki_lord_zim_wae_zg859' WHERE `entry` IN (52362);
UPDATE `creature_template` SET `ScriptName` = 'npc_toxic_cauldron_zg859' WHERE `entry` IN (52529);
UPDATE `creature_template` SET `ScriptName` = 'npc_venomancer_tkulu_zg859' WHERE `entry` IN (52381);
UPDATE `creature_template` SET `ScriptName` = 'npc_venomguard_destroyer_zg859' WHERE `entry` IN (52311);
UPDATE `creature_template` SET `ScriptName` = 'npc_venoxis_bloodvenom_zg859' WHERE `entry` IN (52525);
UPDATE `creature_template` SET `ScriptName` = 'npc_venoxis_walker_zg859' WHERE `entry` IN (52302);
UPDATE `creature_template` SET `ScriptName` = 'npc_zanzil_berserker_zg859' WHERE `entry` IN (52054);
UPDATE `creature_template` SET `ScriptName` = 'npc_zanzil_zombie_zg859' WHERE `entry` IN (52055);
UPDATE `creature_template` SET `ScriptName` = 'npc_zg_berserker_zg859' WHERE `entry` IN (52077);
UPDATE `creature_template` SET `ScriptName` = 'npc_zg_hazard_zg859' WHERE `entry` IN (52062, 52160, 52222, 52288, 52387, 52446, 52450, 52452, 52454, 52532, 859000);
UPDATE `gameobject_template` SET `ScriptName` = '' WHERE `entry` IN (208313, 208314, 208315, 208550, 208837, 208838, 208843, 208844, 208845, 208846, 208847, 208848, 208849, 208850, 859000, 859001);
UPDATE `gameobject_template` SET `ScriptName` = 'go_zanzil_cauldron_zg859' WHERE `entry` IN (208313, 208314, 208315);

DELETE FROM `spell_script_names` WHERE `ScriptName` LIKE 'spell\_%\_zg859';
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(96325, 'spell_zanzil_frostburn_zg859'),
(96326, 'spell_zanzil_burning_blood_zg859'),
(96776, 'spell_mandokir_bloodletting_zg859'),
(1044052, 'spell_mandokir_bloodletting_zg859'),
(1044064, 'spell_sigil_shatter_zg859');

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (52053, 52054, 52055, 52059, 52061, 52062, 52076, 52077, 52079, 52081, 52082, 52085, 52086, 52087, 52088, 52089, 52137, 52147, 52148, 52151, 52154, 52155, 52156, 52157, 52160, 52167, 52191, 52197, 52222, 52258, 52269, 52271, 52284, 52286, 52288, 52302, 52305, 52306, 52311, 52320, 52322, 52323, 52324, 52325, 52327, 52331, 52332, 52339, 52340, 52345, 52347, 52348, 52351, 52353, 52354, 52362, 52364, 52373, 52375, 52376, 52377, 52379, 52380, 52381, 52387, 52392, 52400, 52402, 52405, 52407, 52413, 52414, 52417, 52418, 52419, 52422, 52429, 52430, 52434, 52435, 52436, 52437, 52438, 52439, 52440, 52441, 52442, 52443, 52446, 52449, 52450, 52451, 52452, 52453, 52454, 52455, 52525, 52529, 52532, 52598, 52602, 52606, 52622, 52624, 52650, 52730, 52820, 52956, 52958, 52962, 53007, 53022, 53023, 53024, 53025, 53040, 53043, 53044, 53088, 53151, 859000);
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `target_type`, `target_param1`, `comment`) VALUES
(52076, 0, 0, 0, 0, 0, 100, 0, 0, 1000, 3400, 4700, 0, 0, 11, 96804, 64, 0, 2, 0, 'Gurubashi Cauldron-Mixer - Bubbling Mixture'),
(52076, 0, 1, 0, 0, 0, 100, 0, 6000, 9000, 22000, 27000, 0, 0, 11, 96449, 0, 0, 6, 60, 'Gurubashi Cauldron-Mixer - Frostburn Formula'),
(52076, 0, 2, 0, 2, 0, 100, 0, 0, 50, 16000, 20000, 0, 0, 11, 97386, 0, 0, 1, 0, 'Gurubashi Cauldron-Mixer - Crush Herbs'),
(52079, 0, 0, 0, 9, 0, 100, 0, 0, 500, 15000, 20000, 8, 25, 11, 35570, 0, 0, 2, 0, 'Gurubashi Bloodrager - Charge'),
(52079, 0, 1, 0, 0, 0, 100, 0, 4000, 5000, 12000, 15000, 0, 0, 11, 77558, 0, 0, 2, 0, 'Gurubashi Bloodrager - Bloody Strike'),
(52081, 0, 0, 0, 0, 0, 100, 0, 0, 1000, 3400, 4700, 0, 0, 11, 96804, 64, 0, 2, 0, 'Gurubashi Cauldron-Mixer - Bubbling Mixture'),
(52081, 0, 1, 0, 9, 0, 100, 0, 6000, 8000, 18000, 21000, 0, 8, 11, 96447, 0, 0, 2, 0, 'Gurubashi Cauldron-Mixer - Dragon''s Breath'),
(52081, 0, 2, 0, 0, 0, 100, 0, 10000, 12000, 16000, 20000, 0, 0, 11, 96413, 0, 0, 5, 60, 'Gurubashi Cauldron-Mixer - Gout of Flame'),
(52082, 0, 0, 0, 0, 0, 100, 0, 0, 1000, 3400, 4700, 0, 0, 11, 96804, 64, 0, 2, 0, 'Gurubashi Cauldron-Mixer - Bubbling Mixture'),
(52082, 0, 1, 0, 0, 0, 100, 0, 8000, 10000, 16000, 20000, 0, 0, 11, 96413, 0, 0, 5, 60, 'Gurubashi Cauldron-Mixer - Gout of Flame'),
(52082, 0, 2, 0, 2, 0, 100, 0, 0, 50, 16000, 20000, 0, 0, 11, 97386, 0, 0, 1, 0, 'Gurubashi Cauldron-Mixer - Crush Herbs'),
(52085, 0, 0, 0, 0, 0, 50, 0, 3000, 7000, 11000, 14000, 0, 0, 11, 96415, 0, 0, 5, 60, 'Razzashi Adder - Venom Spit'),
(52085, 0, 1, 0, 0, 0, 50, 0, 9000, 15000, 10000, 15000, 0, 0, 11, 3391, 0, 0, 1, 0, 'Razzashi Adder - Thrash'),
(52086, 0, 0, 0, 0, 0, 100, 0, 0, 1000, 3400, 4700, 0, 0, 11, 96416, 64, 0, 2, 0, 'Hakkari Witch Doctor - Shadow Bolt'),
(52086, 0, 1, 0, 0, 0, 100, 0, 7000, 10000, 25000, 30000, 0, 0, 11, 97397, 0, 0, 5, 60, 'Hakkari Witch Doctor - Shrink'),
(52087, 0, 0, 0, 0, 0, 100, 0, 2000, 4500, 12000, 13500, 0, 0, 11, 1044006, 0, 0, 2, 0, 'Zanzil Mindslave - Disease Touch'),
(52088, 0, 0, 0, 0, 0, 100, 0, 0, 1000, 3400, 4700, 0, 0, 11, 96804, 64, 0, 2, 0, 'Gurubashi Cauldron-Mixer - Bubbling Mixture'),
(52088, 0, 1, 0, 0, 0, 100, 0, 6000, 9000, 22000, 27000, 0, 0, 11, 96449, 0, 0, 6, 60, 'Gurubashi Cauldron-Mixer - Frostburn Formula'),
(52088, 0, 2, 0, 2, 0, 100, 0, 0, 50, 16000, 20000, 0, 0, 11, 97386, 0, 0, 1, 0, 'Gurubashi Cauldron-Mixer - Crush Herbs'),
(52305, 0, 0, 0, 0, 0, 100, 0, 2000, 4500, 16000, 17000, 0, 0, 11, 96415, 0, 0, 2, 0, 'Toxic Husk - Venom Spit'),
(52322, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 'Witch Doctor Qu''in - Say Line 0'),
(52322, 0, 1, 0, 0, 0, 100, 0, 0, 1000, 3400, 4700, 0, 0, 11, 97017, 64, 0, 2, 0, 'Witch Doctor Qu''in - Poison Bolt'),
(52322, 0, 2, 0, 0, 0, 100, 0, 8000, 10000, 16000, 20000, 0, 0, 11, 97018, 0, 0, 1, 0, 'Witch Doctor Qu''in - Poison Bolt Volley'),
(52323, 0, 0, 0, 0, 0, 50, 0, 1000, 6000, 9000, 14000, 0, 0, 11, 97017, 0, 0, 2, 0, 'Chosen of Hethiss - Poison Bolt'),
(52325, 0, 0, 0, 9, 0, 100, 0, 3000, 6000, 12000, 14500, 0, 5, 11, 13737, 0, 0, 2, 0, 'Gurubashi Blood Drinker - Mortal Strike'),
(52325, 0, 1, 0, 0, 0, 100, 0, 9000, 12000, 28000, 33000, 0, 0, 11, 96764, 0, 0, 1, 0, 'Gurubashi Blood Drinker - Blood Leech'),
(52325, 0, 2, 0, 2, 0, 100, 1, 0, 30, 0, 0, 0, 0, 11, 75998, 0, 0, 1, 0, 'Gurubashi Blood Drinker - Enrage'),
(52327, 0, 0, 0, 0, 0, 100, 0, 0, 500, 2300, 3900, 0, 0, 11, 97239, 64, 0, 2, 0, 'Gurubashi Shadow Hunter - Shoot'),
(52327, 0, 1, 0, 0, 0, 100, 0, 5000, 7000, 14000, 17500, 0, 0, 11, 96767, 0, 0, 5, 60, 'Gurubashi Shadow Hunter - Shadowed Shot'),
(52339, 0, 0, 0, 0, 0, 100, 0, 10000, 12000, 32000, 33000, 0, 0, 11, 96790, 0, 0, 1, 0, 'Lesser Priest of Bethekk - Beseech Blessing'),
(52339, 0, 1, 0, 9, 0, 100, 0, 4000, 6000, 18000, 22000, 0, 8, 11, 96849, 0, 0, 1, 0, 'Lesser Priest of Bethekk - Shadowflame'),
(52345, 0, 0, 0, 0, 0, 100, 0, 3000, 6000, 12000, 16000, 0, 0, 11, 97357, 0, 0, 2, 0, 'Pride of Bethekk - Gaping Wound'),
(52364, 0, 0, 0, 0, 0, 100, 0, 3000, 9000, 12000, 16000, 0, 0, 11, 96859, 0, 0, 1, 0, 'Ritual Tiki Mask - Tiki Burn'),
(52373, 0, 0, 0, 0, 0, 100, 0, 2000, 4500, 15000, 16000, 0, 0, 11, 1044004, 0, 0, 2, 0, 'Florawing Needler - Venom Sting'),
(52375, 0, 0, 0, 0, 0, 100, 0, 2000, 4500, 15000, 16000, 0, 0, 11, 1044004, 0, 0, 2, 0, 'Florawing Needler - Venom Sting'),
(52376, 0, 0, 0, 0, 0, 100, 0, 2000, 4500, 15000, 16000, 0, 0, 11, 1044004, 0, 0, 2, 0, 'Florawing Needler - Venom Sting'),
(52377, 0, 0, 0, 0, 0, 100, 0, 2000, 4500, 15000, 16000, 0, 0, 11, 1044004, 0, 0, 2, 0, 'Florawing Needler - Venom Sting'),
(52379, 0, 0, 0, 0, 0, 100, 0, 2000, 4500, 15000, 16000, 0, 0, 11, 1044004, 0, 0, 2, 0, 'Venomtip Needler - Venom Sting'),
(52380, 0, 0, 0, 0, 0, 100, 0, 0, 1000, 3400, 4700, 0, 0, 11, 96918, 64, 0, 2, 0, 'Venomancer Mauri - Poison Bolt'),
(52380, 0, 1, 0, 0, 0, 100, 0, 6000, 9000, 22000, 25000, 0, 0, 11, 96466, 0, 0, 5, 60, 'Venomancer Mauri - Whispers of Hethiss'),
(52392, 0, 0, 0, 0, 0, 100, 0, 2000, 4500, 11000, 12000, 0, 0, 11, 79554, 0, 0, 2, 0, 'Gurubashi Master Chef - Fish Slap'),
(52392, 0, 1, 0, 0, 0, 100, 0, 6000, 9000, 18000, 22000, 0, 0, 11, 81252, 0, 0, 2, 0, 'Gurubashi Master Chef - Full of Meat'),
(52392, 0, 2, 0, 0, 0, 100, 0, 8000, 14000, 16000, 25000, 0, 0, 11, 79175, 0, 0, 2, 0, 'Gurubashi Master Chef - Slap & Chop'),
(52405, 0, 0, 0, 2, 0, 100, 1, 0, 30, 0, 0, 0, 0, 11, 81173, 0, 0, 1, 0, 'Mor''Lek the Dismantler - Frenzy'),
(52413, 0, 0, 0, 9, 0, 100, 0, 1000, 3000, 12000, 14000, 0, 5, 11, 1044007, 0, 0, 2, 0, 'Zulian Gnasher - Rend'),
(52413, 0, 1, 0, 0, 0, 100, 0, 5000, 8000, 16000, 18000, 0, 0, 11, 3604, 0, 0, 2, 0, 'Zulian Gnasher - Tendon Rip'),
(52414, 0, 0, 0, 2, 0, 100, 1, 0, 45, 0, 0, 0, 0, 11, 79840, 0, 0, 1, 0, 'Tor-Tun - Harden'),
(52417, 0, 0, 0, 0, 0, 100, 0, 2000, 4500, 12000, 15000, 0, 0, 11, 12097, 0, 0, 2, 0, 'Shredtooth Frenzy - Pierce Armor'),
(52418, 0, 0, 0, 0, 0, 100, 0, 5000, 8000, 18000, 22000, 0, 0, 11, 97226, 0, 0, 2, 0, 'Lost Offspring of Gahz''ranka - Frost Breath'),
(52418, 0, 1, 0, 0, 0, 100, 0, 3000, 4000, 10000, 10500, 0, 0, 11, 3391, 0, 0, 1, 0, 'Lost Offspring of Gahz''ranka - Thrash'),
(52419, 0, 0, 0, 60, 0, 100, 0, 0, 7000, 7000, 7000, 0, 0, 11, 97000, 0, 0, 1, 0, 'Tiki Torch - Yoga Flame'),
(52422, 0, 0, 0, 9, 0, 100, 0, 2000, 5000, 12000, 13000, 0, 5, 11, 17547, 0, 0, 2, 0, 'Kaulema the Mover - Mortal Strike'),
(52434, 0, 0, 0, 0, 0, 100, 0, 2000, 4500, 12000, 14000, 0, 0, 11, 6253, 0, 0, 2, 0, 'Gurubashi Villager - Backhand'),
(52435, 0, 0, 0, 0, 0, 100, 0, 4000, 8000, 12000, 19000, 0, 0, 11, 80382, 0, 0, 2, 0, 'Gurubashi Villager - Dirt Toss'),
(52436, 0, 0, 0, 0, 0, 100, 0, 2000, 4500, 12000, 14000, 0, 0, 11, 6253, 0, 0, 2, 0, 'Gurubashi Refugee - Backhand'),
(52437, 0, 0, 0, 0, 0, 100, 0, 4000, 8000, 12000, 19000, 0, 0, 11, 80382, 0, 0, 2, 0, 'Gurubashi Refugee - Dirt Toss'),
(52438, 0, 0, 0, 4, 0, 100, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 'Mortaxx - Say Line 0'),
(52438, 0, 1, 0, 0, 0, 100, 0, 4000, 4500, 12000, 14000, 0, 0, 11, 1044005, 0, 0, 1, 0, 'Mortaxx - Shadow Bolt Volley'),
(52438, 0, 2, 0, 0, 0, 100, 0, 9000, 10000, 28000, 35000, 0, 0, 11, 34322, 0, 0, 1, 0, 'Mortaxx - Psychic Scream'),
(52440, 0, 0, 0, 2, 0, 100, 1, 0, 30, 0, 0, 0, 0, 11, 81173, 0, 0, 1, 0, 'Gub - Frenzy'),
(52442, 0, 0, 0, 0, 0, 100, 0, 2000, 4500, 12000, 14000, 0, 0, 11, 1044004, 0, 0, 2, 0, 'Florawing Hive Queen - Venom Sting'),
(52442, 0, 1, 0, 2, 0, 100, 0, 0, 40, 14000, 14500, 0, 0, 11, 1044009, 0, 0, 1, 0, 'Florawing Hive Queen - Stinger Rage'),
(52598, 0, 0, 0, 0, 0, 100, 0, 6000, 6000, 15000, 16000, 0, 0, 11, 97248, 0, 0, 5, 60, 'Gurubashi Soul-Eater - Consume Soul'),
(52598, 0, 1, 0, 0, 0, 100, 0, 2000, 3000, 25000, 30000, 0, 0, 11, 97250, 0, 0, 1, 0, 'Gurubashi Soul-Eater - Soul Shield'),
(52606, 0, 0, 0, 2, 0, 100, 1, 0, 30, 0, 0, 0, 0, 11, 59697, 0, 0, 1, 0, 'Gurubashi Warmonger - Enrage'),
(52956, 0, 0, 0, 25, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 97987, 2, 0, 1, 0, 'Zandalari Juggernaut - Tectonic Plating'),
(52956, 0, 1, 2, 2, 0, 100, 1, 0, 50, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 'Zandalari Juggernaut - Say Line 0'),
(52956, 0, 2, 3, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 97977, 2, 0, 1, 0, 'Zandalari Juggernaut - Blessing of Zandalar'),
(52956, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 97970, 2, 0, 1, 0, 'Zandalari Juggernaut - Glory of the Zandalari'),
(52956, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 2, 0, 0, 1, 0, 'Zandalari Juggernaut - Set Event Phase 2'),
(52956, 0, 5, 0, 0, 2, 100, 0, 3500, 3500, 6000, 6000, 0, 0, 11, 98000, 0, 0, 1, 0, 'Zandalari Juggernaut - Ancestral Call'),
(52958, 0, 0, 0, 0, 0, 100, 0, 3000, 4000, 5000, 6000, 0, 0, 11, 1044002, 0, 0, 5, 60, 'Zandalari Hierophant - Ancient Power'),
(52958, 0, 1, 0, 0, 0, 100, 0, 12000, 13000, 22000, 23000, 0, 0, 11, 97973, 0, 0, 26, 20, 'Zandalari Hierophant - Sanctify'),
(52958, 0, 2, 3, 2, 0, 100, 1, 0, 50, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 'Zandalari Hierophant - Say Line 0'),
(52958, 0, 3, 4, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 97977, 2, 0, 1, 0, 'Zandalari Hierophant - Blessing of Zandalar'),
(52958, 0, 4, 5, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 97969, 2, 0, 1, 0, 'Zandalari Hierophant - Glory of the Zandalari'),
(52958, 0, 5, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 2, 0, 0, 1, 0, 'Zandalari Hierophant - Set Event Phase 2'),
(52958, 0, 6, 0, 0, 2, 100, 0, 3500, 3500, 30000, 31000, 0, 0, 11, 97978, 0, 0, 26, 20, 'Zandalari Hierophant - Ancient Guardian'),
(52962, 0, 0, 0, 0, 0, 100, 2, 3000, 3000, 8000, 8000, 0, 0, 218, 98006, 0, 5000, 5, 60, 'Zandalari Archon - Sigil of Flame (normal)'),
(52962, 0, 1, 0, 0, 0, 100, 12, 3000, 3000, 8000, 8000, 0, 0, 218, 98006, 0, 8000, 5, 60, 'Zandalari Archon - Sigil of Flame (heroic)'),
(52962, 0, 2, 0, 0, 0, 100, 2, 6000, 7000, 8000, 8000, 0, 0, 218, 98015, 0, 5000, 5, 60, 'Zandalari Archon - Sigil of Frost (normal)'),
(52962, 0, 3, 0, 0, 0, 100, 12, 6000, 7000, 8000, 8000, 0, 0, 218, 98015, 0, 8000, 5, 60, 'Zandalari Archon - Sigil of Frost (heroic)'),
(52962, 0, 4, 0, 0, 0, 100, 0, 15000, 15000, 16000, 16000, 0, 0, 11, 1044064, 0, 0, 1, 0, 'Zandalari Archon - Sigil Shatter'),
(52962, 0, 5, 6, 2, 0, 100, 1, 0, 50, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 'Zandalari Archon - Say Line 0'),
(52962, 0, 6, 7, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 97977, 2, 0, 1, 0, 'Zandalari Archon - Blessing of Zandalar'),
(52962, 0, 7, 8, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 11, 97972, 2, 0, 1, 0, 'Zandalari Archon - Glory of the Zandalari'),
(52962, 0, 8, 0, 61, 0, 100, 0, 0, 0, 0, 0, 0, 0, 22, 2, 0, 0, 1, 0, 'Zandalari Archon - Set Event Phase 2'),
(52962, 0, 9, 0, 0, 2, 100, 2, 3500, 3500, 30000, 30000, 0, 0, 218, 98018, 0, 5000, 1, 0, 'Zandalari Archon - Sigil of Death (normal)'),
(52962, 0, 10, 0, 0, 2, 100, 12, 3500, 3500, 30000, 30000, 0, 0, 218, 98018, 0, 8000, 1, 0, 'Zandalari Archon - Sigil of Death (heroic)');
