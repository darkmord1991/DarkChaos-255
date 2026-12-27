-- Naxxramas (map 2921): everything the level 160 fights need from the database.
-- For acore_world. Safe to run twice. Way back: 13_level_160_fights_undo.sql
-- NOT YET: runs together with files 10 to 12, the new spells (Spell.dbc, ids 947001 to 947140) and the build that knows them.

-- 1. New creatures: Anub'Rekhan's spikes, the crystals that steer Razuvious' students, the eight shades Kel'Thuzad may call,
--    and the raid's own Void Zone, Blizzard and Shadow Fissure.
DELETE FROM `creature_template` WHERE `entry` IN (351108, 351109, 351110, 351111, 351112, 351113, 351114, 351115, 351116, 351117, 351118, 351119, 351120);
DELETE FROM `creature_template_model` WHERE `CreatureID` IN (351108, 351109, 351110, 351111, 351112, 351113, 351114, 351115, 351116, 351117, 351118, 351119, 351120);
DELETE FROM `creature_template_movement` WHERE `CreatureId` IN (351108, 351109, 351110, 351111, 351112, 351113, 351114, 351115, 351116, 351117, 351118, 351119, 351120);
DELETE FROM `creature_template_spell` WHERE `CreatureID` IN (351108, 351109, 351110, 351111, 351112, 351113, 351114, 351115, 351116, 351117, 351118, 351119, 351120);
DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (351108, 351109, 351110, 351111, 351112, 351113, 351114, 351115, 351116, 351117, 351118, 351119, 351120);
DELETE FROM `creature_text` WHERE `CreatureID` IN (351108, 351109, 351110, 351111, 351112, 351113, 351114, 351115, 351116, 351117, 351118, 351119, 351120);
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (351108, 351109, 351110, 351111, 351112, 351113, 351114, 351115, 351116, 351117, 351118, 351119, 351120);
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 351118;

INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `detection_range`, `rank`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `unit_class`, `unit_flags`, `unit_flags2`, `type`, `type_flags`, `AIName`, `MovementType`, `HealthModifier`, `ArmorModifier`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(351108, 'Anub''Rekhan''s Spikes', 163, 163, 2, 16, 0, 1, 1.1429, 20, 0, 1, 2000, 2000, 1, 33587200, 2048, 6, 1036, '', 0, 1, 1, 0, 0, 'npc_anubrekhan_spikes_40', 12340),
(351109, 'Obedience Crystal', 160, 160, 2, 35, 16777216, 1, 1, 20, 0, 1, 2000, 2000, 1, 64, 2048, 10, 0, '', 0, 1, 1, 0, 0, '', 12340),
(351110, 'Shade of Anub''Rekhan', 162, 162, 2, 21, 0, 1, 1.4286, 20, 1, 2.43, 2000, 2000, 1, 0, 2048, 6, 72, '', 0, 26.35, 1, 351201, 0, 'npc_kelthuzad_shade_40', 12340),
(351111, 'Shade of Faerlina', 162, 162, 2, 21, 0, 1, 1.4286, 20, 1, 2.43, 2000, 2000, 1, 0, 2048, 6, 72, '', 0, 26.35, 1, 351201, 0, 'npc_kelthuzad_shade_40', 12340),
(351112, 'Shade of Noth', 162, 162, 2, 21, 0, 1, 1.4286, 20, 1, 2.43, 2000, 2000, 1, 0, 2048, 6, 72, '', 0, 26.35, 1, 351201, 0, 'npc_kelthuzad_shade_40', 12340),
(351113, 'Shade of Heigan', 162, 162, 2, 21, 0, 1, 1.4286, 20, 1, 2.43, 2000, 2000, 1, 0, 2048, 6, 72, '', 0, 26.35, 1, 351201, 0, 'npc_kelthuzad_shade_40', 12340),
(351114, 'Shade of Patchwerk', 162, 162, 2, 21, 0, 1, 1.4286, 20, 1, 2.43, 2000, 2000, 1, 0, 2048, 6, 72, '', 0, 26.35, 1, 351201, 0, 'npc_kelthuzad_shade_40', 12340),
(351115, 'Shade of Thaddius', 162, 162, 2, 21, 0, 1, 1.4286, 20, 1, 2.43, 2000, 2000, 1, 0, 2048, 6, 72, '', 0, 26.35, 1, 351201, 0, 'npc_kelthuzad_shade_40', 12340),
(351116, 'Shade of Razuvious', 162, 162, 2, 21, 0, 1, 1.4286, 20, 1, 2.43, 2000, 2000, 1, 0, 2048, 6, 72, '', 0, 26.35, 1, 351201, 0, 'npc_kelthuzad_shade_40', 12340),
(351117, 'Shade of Mograine', 162, 162, 2, 21, 0, 1, 1.4286, 20, 1, 2.43, 2000, 2000, 1, 0, 2048, 6, 72, '', 0, 26.35, 1, 351201, 0, 'npc_kelthuzad_shade_40', 12340),
(351118, 'Void Zone', 160, 160, 2, 370, 0, 2.4, 1.4286, 20, 0, 1, 1000, 2000, 1, 33554432, 2048, 10, 1024, 'SmartAI', 0, 200, 1, 0, 2, '', 12340),
(351119, 'Blizzard', 160, 160, 2, 35, 0, 1.2, 0.4286, 20, 0, 1, 3000, 2000, 1, 0, 2048, 10, 4, '', 0, 1, 1, 0, 128, 'trigger_periodic', 12340),
(351120, 'Shadow Fissure', 160, 160, 2, 35, 0, 1, 0.8571, 20, 0, 1, 5500, 2000, 1, 0, 2048, 10, 0, '', 0, 1, 1, 0, 128, 'trigger_periodic', 12340);

INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(351108, 0, 17612, 1, 1, 12340),
(351109, 0, 26620, 1, 1, 12340),
(351110, 0, 15931, 0.7, 1, 12340),
(351111, 0, 15940, 1, 1, 12340),
(351112, 0, 16590, 1, 1, 12340),
(351113, 0, 16309, 1, 1, 12340),
(351114, 0, 16174, 0.8, 1, 12340),
(351115, 0, 16137, 0.6, 1, 12340),
(351116, 0, 16582, 1, 1, 12340),
(351117, 0, 16139, 1, 1, 12340),
(351118, 0, 15882, 1, 1, 12340),
(351119, 0, 11686, 1, 1, 12340),
(351120, 0, 15294, 1, 1, 12340);

INSERT INTO `creature_template_movement` (`CreatureId`, `Ground`, `Swim`, `Flight`, `Rooted`, `Chase`, `Random`, `InteractionPauseTimer`) VALUES
(351109, 0, 0, 0, 1, 0, 0, 0),
(351119, 1, 0, 0, 0, 0, 0, 0),
(351120, 0, 0, 1, 1, 0, 0, 0);

INSERT INTO `creature_template_spell` (`CreatureID`, `Index`, `Spell`, `VerifiedBuild`) VALUES
(351119, 0, 947073, 12340),
(351120, 0, 947023, 12340);

INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(351111, 1, 23743, 0, 0, 12340),
(351113, 1, 13061, 0, 0, 12340),
(351116, 1, 23328, 0, 0, 12340),
(351117, 1, 22709, 0, 0, 12340);

INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES
(351118, 0, 0, 0, 60, 0, 100, 0, 0, 0, 2500, 2500, 11, 947127, 2, 1, 'Void Zone (map 2921) - On Update - Cast ''Consumption'''),
(351118, 0, 1, 0, 37, 0, 100, 0, 0, 0, 0, 0, 8, 0, 0, 1, 'Void Zone (map 2921) - On Initialize - Set Reactstate Passive');

INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(351109, 947121, 3, 0);

-- A charmed student: Taunt, Blood Strike and Bone Barrier on his bar.
DELETE FROM `creature_template_spell` WHERE `CreatureID` = 351084;
INSERT INTO `creature_template_spell` (`CreatureID`, `Index`, `Spell`, `VerifiedBuild`) VALUES
(351084, 3, 61696, 12340),
(351084, 4, 29060, 12340),
(351084, 5, 29061, 12340);

-- 2. Frozen Rune: whoever stands in it is safe from Sapphiron's breath.
DELETE FROM `gameobject_template` WHERE `entry` = 361002;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`, `VerifiedBuild`) VALUES
(361002, 5, 6714, 'Frozen Rune', 8, 12340);

-- 3. What the bosses say.
DELETE FROM `creature_text` WHERE `CreatureID` = 351006 AND `GroupID` IN (3);
DELETE FROM `creature_text` WHERE `CreatureID` = 351009 AND `GroupID` IN (4, 5, 6);
DELETE FROM `creature_text` WHERE `CreatureID` = 351018 AND `GroupID` IN (4);
DELETE FROM `creature_text` WHERE `CreatureID` = 351019 AND `GroupID` IN (21);
DELETE FROM `creature_text` WHERE `CreatureID` = 351028 AND `GroupID` IN (5, 6, 7, 8, 9);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(351006, 3, 0, 'The cocoon around $n bursts open and spiderlings crawl out!', 41, 0, 100, 0, 0, 0, 0, 3, 'Maexxna EMOTE_COCOON_HATCHES (Naxxramas 160)'),
(351009, 4, 0, '%s burrows into the ground!', 41, 0, 100, 0, 0, 0, 0, 3, 'Anub''Rekhan EMOTE_BURROW (Naxxramas 160)'),
(351009, 5, 0, '%s emerges from the ground!', 41, 0, 100, 0, 0, 0, 0, 3, 'Anub''Rekhan EMOTE_EMERGE (Naxxramas 160)'),
(351009, 6, 0, 'Anub''Rekhan''s spikes pursue $n!', 41, 0, 100, 0, 0, 0, 0, 3, 'Anub''Rekhan EMOTE_PURSUE (Naxxramas 160)'),
(351018, 4, 0, 'Frozen Runes flare up on the ground. Their power keeps the breath away!', 41, 0, 100, 0, 0, 0, 0, 3, 'Sapphiron EMOTE_RUNES (Naxxramas 160)'),
(351019, 21, 0, 'Rise again, servant! Your death was no release!', 14, 0, 100, 0, 0, 0, 0, 3, 'Kel''Thuzad SAY_CALL_SHADE (Naxxramas 160)'),
(351028, 5, 0, '%s reaches for needle and thread and sews a new part onto himself!', 41, 0, 100, 0, 0, 0, 0, 3, 'Patchwerk EMOTE_SEWING (Naxxramas 160)'),
(351028, 6, 0, '%s has sewn on a meat cleaver! Only his tanks should stand in front of him!', 41, 0, 100, 0, 0, 0, 0, 3, 'Patchwerk EMOTE_CLEAVER (Naxxramas 160)'),
(351028, 7, 0, '%s has sewn on a bile gland! Keep out of the puddles!', 41, 0, 100, 0, 0, 0, 0, 3, 'Patchwerk EMOTE_BILE_GLAND (Naxxramas 160)'),
(351028, 8, 0, '%s has sewn on a flesh hook! After the pull comes the stomp!', 41, 0, 100, 0, 0, 0, 0, 3, 'Patchwerk EMOTE_HOOK (Naxxramas 160)'),
(351028, 9, 0, '%s pulls $n to himself and raises his foot!', 41, 0, 100, 0, 0, 0, 0, 3, 'Patchwerk EMOTE_HOOKED (Naxxramas 160)'),
(351110, 0, 0, '%s rises!', 41, 0, 100, 0, 0, 0, 0, 3, 'Shade EMOTE_SHADE_RISES (Naxxramas 160)'),
(351111, 0, 0, '%s rises!', 41, 0, 100, 0, 0, 0, 0, 3, 'Shade EMOTE_SHADE_RISES (Naxxramas 160)'),
(351112, 0, 0, '%s rises!', 41, 0, 100, 0, 0, 0, 0, 3, 'Shade EMOTE_SHADE_RISES (Naxxramas 160)'),
(351113, 0, 0, '%s rises!', 41, 0, 100, 0, 0, 0, 0, 3, 'Shade EMOTE_SHADE_RISES (Naxxramas 160)'),
(351114, 0, 0, '%s rises!', 41, 0, 100, 0, 0, 0, 0, 3, 'Shade EMOTE_SHADE_RISES (Naxxramas 160)'),
(351115, 0, 0, '%s rises!', 41, 0, 100, 0, 0, 0, 0, 3, 'Shade EMOTE_SHADE_RISES (Naxxramas 160)'),
(351116, 0, 0, '%s rises!', 41, 0, 100, 0, 0, 0, 0, 3, 'Shade EMOTE_SHADE_RISES (Naxxramas 160)'),
(351117, 0, 0, '%s rises!', 41, 0, 100, 0, 0, 0, 0, 3, 'Shade EMOTE_SHADE_RISES (Naxxramas 160)');

-- 4. Whom a spell may hit. The stock rows name the creatures of map 533 only. So on map 2921 Widow's Embrace never reached Faerlina, Decimate
--    left out the zombies, Thaddius' tesla chains found nobody, and Gothik's fallen never came back on the other side.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `ElseGroup` IN (10, 11)
    AND `SourceEntry` IN (27892, 27893, 27928, 27929, 27935, 27936, 28096, 28111, 28159, 28374, 28404, 28732, 68378);
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` = 947121;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`) VALUES
(13, 1, 28096, 0, 10, 31, 0, 3, 351001, 0, 0, 0, 0, '', 'Stalagg Chain - Stalagg (map 2921)'),
(13, 1, 28111, 0, 10, 31, 0, 3, 351002, 0, 0, 0, 0, '', 'Feugen Chain - Feugen (map 2921)'),
(13, 1, 28159, 0, 10, 31, 0, 3, 351000, 0, 0, 0, 0, '', 'Shock - Thaddius (map 2921)'),
(13, 1, 28374, 0, 10, 31, 0, 3, 351069, 0, 0, 0, 0, '', 'Decimate - Zombie Chow (map 2921)'),
(13, 1, 28374, 0, 10, 36, 0, 0, 0, 0, 0, 0, 0, '', 'Decimate - Zombie Chow, alive (map 2921)'),
(13, 1, 28404, 0, 10, 31, 0, 3, 351069, 0, 0, 0, 0, '', 'Zombie Chow Search - Zombie Chow (map 2921)'),
(13, 1, 28404, 0, 10, 36, 0, 0, 0, 0, 0, 0, 0, '', 'Zombie Chow Search - Zombie Chow, alive (map 2921)'),
(13, 1, 28732, 0, 10, 31, 0, 3, 351007, 0, 0, 0, 0, '', 'Widow''s Embrace - Faerlina (map 2921)'),
(13, 1, 28732, 0, 10, 36, 0, 0, 0, 0, 0, 0, 0, '', 'Widow''s Embrace - Faerlina, alive (map 2921)'),
(13, 3, 68378, 0, 10, 31, 0, 3, 351008, 0, 0, 0, 0, '', 'Berserk - Noth (map 2921)'),
(13, 1, 27892, 0, 10, 31, 0, 3, 351047, 362100, 0, 0, 0, '', 'To Anchor 1 - living side, south (map 2921)'),
(13, 1, 27892, 0, 11, 31, 0, 3, 351047, 362101, 0, 0, 0, '', 'To Anchor 1 - living side, north (map 2921)'),
(13, 1, 27928, 0, 10, 31, 0, 3, 351047, 362100, 0, 0, 0, '', 'To Anchor 1 - living side, south (map 2921)'),
(13, 1, 27928, 0, 11, 31, 0, 3, 351047, 362101, 0, 0, 0, '', 'To Anchor 1 - living side, north (map 2921)'),
(13, 1, 27935, 0, 10, 31, 0, 3, 351047, 362100, 0, 0, 0, '', 'To Anchor 1 - living side, south (map 2921)'),
(13, 1, 27935, 0, 11, 31, 0, 3, 351047, 362101, 0, 0, 0, '', 'To Anchor 1 - living side, north (map 2921)'),
(13, 1, 27893, 0, 10, 31, 0, 3, 351047, 362102, 0, 0, 0, '', 'To Anchor 2 - spectral side, south (map 2921)'),
(13, 1, 27893, 0, 11, 31, 0, 3, 351047, 362103, 0, 0, 0, '', 'To Anchor 2 - spectral side, north (map 2921)'),
(13, 1, 27929, 0, 10, 31, 0, 3, 351047, 362102, 0, 0, 0, '', 'To Anchor 2 - spectral side, south (map 2921)'),
(13, 1, 27929, 0, 11, 31, 0, 3, 351047, 362103, 0, 0, 0, '', 'To Anchor 2 - spectral side, north (map 2921)'),
(13, 1, 27936, 0, 10, 31, 0, 3, 351047, 362102, 0, 0, 0, '', 'To Anchor 2 - spectral side, south (map 2921)'),
(13, 1, 27936, 0, 11, 31, 0, 3, 351047, 362103, 0, 0, 0, '', 'To Anchor 2 - spectral side, north (map 2921)'),
(13, 3, 947121, 0, 0, 31, 0, 3, 351084, 0, 0, 0, 0, '', 'Force Obedience - Deathknight Understudy'),
(13, 3, 947121, 0, 0, 36, 0, 0, 0, 0, 0, 0, 0, '', 'Force Obedience - Deathknight Understudy, alive');

--    These 13 triggers of Gothik stood twice in the same places (guids 362100 to 362114 stay): every fallen would have come back twice.
DELETE FROM `creature` WHERE `map` = 2921 AND `id` = 351047 AND `guid` BETWEEN 361526 AND 361538;

-- 5. Scripts of the spells. The rows on stock spells go: map 533 gets the core's own fights back, and 181 healing spells of all players lose the
--    check for Corrupted Mind that every cast went through.
DELETE FROM `spell_script_names` WHERE `spell_id` IN (26046, 28135, 28153, 28241, 28450, 28457, 28479, 28522, 28524, 28531, 28547, 28785, 29201, 29213, 29350, 29371, 60960)
    AND `ScriptName` LIKE '%\_40';
DELETE FROM `spell_script_names` WHERE `ScriptName` = 'isAllowedToCastSpell';
DELETE FROM `spell_script_names` WHERE `spell_id` = 28241;
DELETE FROM `spell_script_names` WHERE `spell_id` BETWEEN 947001 AND 947140;
INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`) VALUES
(28241, 'spell_grobbulus_poison'),
(947024, 'spell_gothik_shadow_bolt_volley'),
(947030, 'spell_naxx40_polarity_charge'),
(947032, 'spell_naxx40_polarity_charge'),
(947034, 'spell_naxx40_static_field'),
(947039, 'spell_grobbulus_poison'),
(947070, 'spell_naxx40_frost_breath'),
(947076, 'spell_naxx40_web_wrap_aura'),
(947121, 'spell_naxx40_force_obedience'),
(947122, 'spell_naxx40_horsemen_mark_aura'),
(947123, 'spell_naxx40_horsemen_mark_aura'),
(947124, 'spell_naxx40_horsemen_mark_aura'),
(947125, 'spell_naxx40_horsemen_mark_aura'),
(947128, 'spell_naxx40_mutating_injection_aura'),
(947131, 'spell_naxx40_polarity_shift');

-- 6. What the core knows about the stock spells and must know about the copies: a meteor is shared, one charge replaces the other.
DELETE FROM `spell_custom_attr` WHERE `spell_id` BETWEEN 947001 AND 947140;
INSERT INTO `spell_custom_attr` (`spell_id`, `attributes`) VALUES
(947084, 8),
(947089, 12288),
(947114, 524288),
(947119, 32768);

DELETE FROM `spell_linked_spell` WHERE `spell_trigger` IN (947029, 947031, -947029, -947031);
INSERT INTO `spell_linked_spell` (`spell_trigger`, `spell_effect`, `type`, `comment`) VALUES
(947029, -947031, 1, 'Positive Charge - Negative Charge (map 2921)'),
(947031, -947029, 1, 'Negative Charge - Positive Charge (map 2921)'),
(-947029, -29659, 0, 'Positive Charge (map 2921)'),
(-947031, -29660, 0, 'Negative Charge (map 2921)');

-- 7. Thaddius greets the raid on map 2921 himself.
DELETE FROM `areatrigger_scripts` WHERE `entry` = 6936;
INSERT INTO `areatrigger_scripts` (`entry`, `ScriptName`) VALUES
(6936, 'at_naxx40_thaddius_entrance');

-- 8. Arrival: on the floor of the hub, outside the portals that lead out again (before: 10 yards up in the air).
UPDATE `areatrigger_teleport` SET `target_position_x` = 3019.34, `target_position_y` = -3434.36, `target_position_z` = 293.99, `target_orientation` = 6.27 WHERE `ID` = 72921;
UPDATE `game_tele` SET `position_x` = 3019.34, `position_y` = -3434.36, `position_z` = 293.99, `orientation` = 6.27 WHERE `id` = 10650 AND `map` = 2921;
UPDATE `dc_teleporter` SET `name` = 'Naxxramas (160+)', `x` = 3019.34, `y` = -3434.36, `z` = 293.99, `o` = 6.27 WHERE `id` = 807 AND `map` = 2921;
