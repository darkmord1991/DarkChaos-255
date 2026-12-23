-- Four quests with a click or a drop missing, and spells without an effect number (2026-12-23)
--
-- 26791 Sprout No More (Deepholm) and 24976 Variety is the Spice of Death (map 751; 24977 waits behind it) could not be finished: the click was in the
-- creature's script, but the creature had neither the click flag nor a row in npc_spellclick_spells. The sea cucumber's own spell gives the item in the
-- original; here the script gives it. 27941 Fashionism (Uldum): dead troopers give a uniform again, beside the drop of the living ones.
-- Spells: the client has an effect for them, the server had 0 and sent nothing for a triggered cast (Spell::IsNeedSendToClient).
-- Works after a restart. Undo: 01_quests_and_spell_effects.revert.sql

DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (44049, 47213, 4138933);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(44049, 56685, 1, 0),
(47213, 56685, 1, 0),
(4138933, 56685, 1, 0);

UPDATE `creature_template` SET `npcflag` = `npcflag` | 16777216 WHERE `entry` IN (44049, 47213, 4138933);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 18 AND `SourceGroup` IN (44049, 47213, 4138933);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(18, 44049, 56685, 0, 0, 9, 0, 26791, 0, 0, 0, 0, 0, '', 'Giant Mushroom - click only with quest 26791 Sprout No More'),
(18, 47213, 56685, 0, 0, 9, 0, 27941, 0, 0, 0, 0, 0, '', 'Dead Trooper - click only with quest 27941 Fashionism'),
(18, 4138933, 56685, 0, 0, 9, 0, 24976, 0, 0, 0, 0, 0, '', 'Briny Sea Cucumber - click only with quest 24976 Variety is the Spice of Death');

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND ((`entryorguid` = 47213 AND `id` = 4) OR (`entryorguid` = 4138933 AND `id` = 1));
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`, `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`, `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`, `target_z`, `target_o`, `comment`) VALUES
(47213, 0, 4, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 56, 62789, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Dead Trooper - On Spellclick - Add Item Trooper Uniform'),
(4138933, 0, 1, 0, 73, 0, 100, 0, 0, 0, 0, 0, 0, 0, 56, 52068, 1, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, 'Briny Sea Cucumber - On Spellclick - Add Item Briny Sea Cucumber');

-- 27082 Playing Dirty (map 751): Diseased Organs drop from the rabid worgs and bears, as in the original
DELETE FROM `creature_loot_template` WHERE `Item` = 60793 AND `Entry` IN (4101766, 4101797);
INSERT INTO `creature_loot_template` (`Entry`, `Item`, `Reference`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(4101766, 60793, 0, 40, 1, 1, 0, 1, 1, 'Rabid Worg - Diseased Organ'),
(4101797, 60793, 0, 40, 1, 1, 0, 1, 1, 'Giant Rabid Bear - Diseased Organ');

-- Permanent Feign Death
UPDATE `spell_dbc` SET `SpellVisualID_1` = 149, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (58951);
-- Teleport: Orgrimmar, Teleport: Stormwind
UPDATE `spell_dbc` SET `SpellVisualID_1` = 263, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (89157, 89158);
-- Enrage
UPDATE `spell_dbc` SET `SpellVisualID_1` = 5440, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (63227);
-- Envenom
UPDATE `spell_dbc` SET `SpellVisualID_1` = 8144, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (925111, 925112, 925113, 925114, 925115, 925116, 925117, 925118, 925119, 925611, 925612, 925613, 925614, 925615);
-- Shadowflame State
UPDATE `spell_dbc` SET `SpellVisualID_1` = 11247, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (82880);
-- Frost Strike
UPDATE `spell_dbc` SET `SpellVisualID_1` = 11612, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (927091, 927092, 927093, 927094, 927095, 927096, 927097, 927098, 927099, 927161, 927162, 927163, 927164, 927165, 927166, 927167, 927168, 927169, 927591, 927592, 927593, 927594, 927595, 927661, 927662, 927663, 927664, 927665);
-- Obliterate
UPDATE `spell_dbc` SET `SpellVisualID_1` = 11613, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (927071, 927072, 927073, 927074, 927075, 927076, 927077, 927078, 927079, 927151, 927152, 927153, 927154, 927155, 927156, 927157, 927158, 927159, 927571, 927572, 927573, 927574, 927575, 927651, 927652, 927653, 927654, 927655);
-- Howling Blast
UPDATE `spell_dbc` SET `SpellVisualID_1` = 11617, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (927061, 927062, 927063, 927064, 927065, 927066, 927067, 927068, 927069, 927561, 927562, 927563, 927564, 927565);
-- Cosmetic - Low Poly Fire (with Sound)
UPDATE `spell_dbc` SET `SpellVisualID_1` = 11641, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (52855);
-- Flame Tsunami Visual
UPDATE `spell_dbc` SET `SpellVisualID_1` = 12439, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (57494);
-- Nature Portal State
UPDATE `spell_dbc` SET `SpellVisualID_1` = 13001, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (61722);
-- Slam
UPDATE `spell_dbc` SET `SpellVisualID_1` = 52000, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (79881);
-- Disengage
UPDATE `spell_dbc` SET `SpellVisualID_1` = 52001, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (82707);
-- Cosmetic - Sleep Zzz Breakable
UPDATE `spell_dbc` SET `SpellVisualID_1` = 52002, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (96007);
-- Thermal Jump
UPDATE `spell_dbc` SET `SpellVisualID_1` = 52003, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (96441, 98832);
-- Concussive Shot
UPDATE `spell_dbc` SET `SpellVisualID_1` = 52004, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (97154);
-- Charge
UPDATE `spell_dbc` SET `SpellVisualID_1` = 52005, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (97164);
-- Cinderweb Cocoon Damage
UPDATE `spell_dbc` SET `SpellVisualID_1` = 52006, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (97532);
-- Chain Trap
UPDATE `spell_dbc` SET `SpellVisualID_1` = 52007, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (97565);
-- Entangling Net
UPDATE `spell_dbc` SET `SpellVisualID_1` = 52008, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (97959);
-- Flame Injection
UPDATE `spell_dbc` SET `SpellVisualID_1` = 52009, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (98054);
-- Flamewave
UPDATE `spell_dbc` SET `SpellVisualID_1` = 52010, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (98210);
-- Bubbling
UPDATE `spell_dbc` SET `SpellVisualID_1` = 52011, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (98296);
-- Throw
UPDATE `spell_dbc` SET `SpellVisualID_1` = 52012, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (98393);
-- Rage
UPDATE `spell_dbc` SET `SpellVisualID_1` = 52013, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (98589);
-- Patch Up Druid
UPDATE `spell_dbc` SET `SpellVisualID_1` = 52014, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (98662);
-- Leaping Bite
UPDATE `spell_dbc` SET `SpellVisualID_1` = 52015, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (98701);
-- Call the Flock
UPDATE `spell_dbc` SET `SpellVisualID_1` = 52018, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (97240);
-- Solar Core Explosion
UPDATE `spell_dbc` SET `SpellVisualID_1` = 52019, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (97820);
-- Child of Tortolla
UPDATE `spell_dbc` SET `SpellVisualID_1` = 52020, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (97984);
-- Idle 1.25 sec - Explode
UPDATE `spell_dbc` SET `SpellVisualID_1` = 52021, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (83881);
-- Large Blue Arrow
UPDATE `spell_dbc` SET `SpellVisualID_1` = 52022, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (87864);
-- Statue
UPDATE `spell_dbc` SET `SpellVisualID_1` = 52023, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (88643);
-- Burned
UPDATE `spell_dbc` SET `SpellVisualID_1` = 52024, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (97664);
-- Fiery Explosion
UPDATE `spell_dbc` SET `SpellVisualID_1` = 52025, `SpellVisualID_2` = 0 WHERE `SpellVisualID_1` = 0 AND `SpellVisualID_2` = 0 AND `ID` IN (99977);
