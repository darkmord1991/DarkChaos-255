-- The Stonecore (map 725): texts, trash SmartAI, spell script bindings, conditions, teleports, quest turn-in
--
-- Needs rev ...009 (templates; the conditions check creature entries) and rev ...008 (spells 92381 / 80344).
--
--   * creature_text: 16 lines (Ozruk 5, Azil 3, Millhouse 7, Earthshaper 1). Sound is 0: none of the 13 Cata voice
--     ids (21628-21922) is in this server's SoundEntries.dbc, and CreatureTextMgr would log and clear each one anyway.
--   * smart_scripts: cata_world's rows for the ten trash / add entries (28 rows + Bruiser action list 4269200, 3 rows).
--     Fixed on the way in:
--       - Flayer 42808 id 1 (AGGRO) and Earthshaper 43537 id 7 (LINK) carried event params those events do not read;
--         SmartAIMgr::CheckUnusedEventParams rejects such rows, so they are cleared.
--       - Earthshaper 43537 id 7 morphed to creature entry 26693, which is Skadi the Ruthless. The intended form is
--         display 26693 (RevenantEarthQuartz, an earth revenant), so the value moves to the model param.
--   * spell_script_names: every binding cata_world has for the 26 spell scripts of src/server/scripts/DC/Stonecore
--     (33 rows, heroic twins included). 92631 spell_sc_quake (rev ...004) is not touched.
--   * conditions: implicit targets of 86862 / 86863 (Seismic Shard), 93167 (Twilight Documents), 95284 / 95285
--     (teleporters), 79021 / 92665 (Azil). Rows whose target creature does not exist here are skipped (the
--     teleporters' other-side targets 51391 / 51395); their ElseGroup alternatives remain.
--   * spell_target_position: the 6 Azil summon / Seismic Shard / Corborus positions.
--   * npc_spellclick_spells: the two teleporters.
--   * creature_questender: Earthwarden Yrsa (50048, spawned inside) takes "Into the Stonecore" (28866), which had a
--     giver (44010) but no ender here.

-- ---------------------------------------------------------------------------
-- creature_text
-- ---------------------------------------------------------------------------
DELETE FROM `creature_text` WHERE `CreatureID` IN (42188,42333,43391,43537);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`,
    `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`)
SELECT t.`CreatureID`, t.`GroupID`, t.`ID`, t.`Text`, t.`Type`, t.`Language`, t.`Probability`, t.`Emote`, t.`Duration`,
    0, t.`BroadcastTextId`, t.`TextRange`, COALESCE(t.`comment`, '')
FROM `cata_world`.`creature_text` t
WHERE t.`CreatureID` IN (42188,42333,43391,43537);

-- ---------------------------------------------------------------------------
-- smart_scripts
-- ---------------------------------------------------------------------------
DELETE FROM `smart_scripts` WHERE (`source_type` = 0 AND `entryorguid` IN (42691,42692,42696,42789,42808,42810,43014,
43430,43537,49576)) OR (`source_type` = 9 AND `entryorguid` = 4269200);

INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`,
    `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`,
    `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`,
    `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`,
    `target_z`, `target_o`, `comment`)
SELECT s.`entryorguid`, s.`source_type`, s.`id`, s.`link`, s.`event_type`, s.`event_phase_mask`, s.`event_chance`,
    s.`event_flags`,
    IF(s.`event_type` IN (4, 61), 0, s.`event_param1`), IF(s.`event_type` IN (4, 61), 0, s.`event_param2`),
    IF(s.`event_type` IN (4, 61), 0, s.`event_param3`), IF(s.`event_type` IN (4, 61), 0, s.`event_param4`),
    IF(s.`event_type` IN (4, 61), 0, s.`event_param5`), 0,
    s.`action_type`,
    IF(s.`entryorguid` = 43537 AND s.`id` = 7 AND s.`action_type` = 3, 0, s.`action_param1`),
    IF(s.`entryorguid` = 43537 AND s.`id` = 7 AND s.`action_type` = 3, 26693, s.`action_param2`),
    s.`action_param3`, s.`action_param4`, s.`action_param5`, s.`action_param6`,
    s.`target_type`, s.`target_param1`, s.`target_param2`, s.`target_param3`, 0, s.`target_x`, s.`target_y`,
    s.`target_z`, s.`target_o`, COALESCE(s.`comment`, '')
FROM `cata_world`.`smart_scripts` s
WHERE (s.`source_type` = 0 AND s.`entryorguid` IN (42691,42692,42696,42789,42808,42810,43014,43430,43537,49576))
   OR (s.`source_type` = 9 AND s.`entryorguid` = 4269200);

-- ---------------------------------------------------------------------------
-- spell_script_names
-- ---------------------------------------------------------------------------
DELETE s FROM `spell_script_names` s
JOIN `cata_world`.`spell_script_names` c ON c.`spell_id` = s.`spell_id` AND c.`ScriptName` = s.`ScriptName`
WHERE c.`ScriptName` IN ('spell_azil_force_grip','spell_azil_force_grip_change_seat','spell_azil_gravity_well_damage',
'spell_azil_gravity_well_damage_nearby','spell_azil_gravity_well_pull','spell_azil_seismic_shard',
'spell_azil_seismic_shard_change_seat','spell_azil_summon_follower','spell_azil_summon_wave_south',
'spell_azil_summon_wave_west','spell_corborus_crystal_barrage','spell_corborus_crystal_barrage_targeting',
'spell_force_of_earth','spell_ozruk_elementium_spike_shield','spell_ozruk_paralyze','spell_ozruk_paralyze_stun',
'spell_ozruk_rupture','spell_ozuruk_rupture_summon','spell_sc_anchor_here','spell_sc_quake',
'spell_sc_ring_wyrm_knockback','spell_sc_twilight_documents','spell_slabhide_crystal_storm_periodic',
'spell_slabhide_stalactite','spell_slabhide_stalactite_dest_relocation','spell_slabhide_stalactite_summon');

INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
SELECT c.`spell_id`, c.`ScriptName`
FROM `cata_world`.`spell_script_names` c
WHERE c.`ScriptName` IN ('spell_azil_force_grip','spell_azil_force_grip_change_seat','spell_azil_gravity_well_damage',
'spell_azil_gravity_well_damage_nearby','spell_azil_gravity_well_pull','spell_azil_seismic_shard',
'spell_azil_seismic_shard_change_seat','spell_azil_summon_follower','spell_azil_summon_wave_south',
'spell_azil_summon_wave_west','spell_corborus_crystal_barrage','spell_corborus_crystal_barrage_targeting',
'spell_force_of_earth','spell_ozruk_elementium_spike_shield','spell_ozruk_paralyze','spell_ozruk_paralyze_stun',
'spell_ozruk_rupture','spell_ozuruk_rupture_summon','spell_sc_anchor_here','spell_sc_quake',
'spell_sc_ring_wyrm_knockback','spell_sc_twilight_documents','spell_slabhide_crystal_storm_periodic',
'spell_slabhide_stalactite','spell_slabhide_stalactite_dest_relocation','spell_slabhide_stalactite_summon');

-- ---------------------------------------------------------------------------
-- conditions (spell implicit targets)
-- ---------------------------------------------------------------------------
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (79021,86862,86863,92665,93167,95284,95285);

INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
SELECT c.`SourceTypeOrReferenceId`, c.`SourceGroup`, c.`SourceEntry`, c.`SourceId`, c.`ElseGroup`,
    c.`ConditionTypeOrReference`, c.`ConditionTarget`, c.`ConditionValue1`, c.`ConditionValue2`, c.`ConditionValue3`,
    c.`NegativeCondition`, c.`ErrorType`, c.`ErrorTextId`, COALESCE(c.`ScriptName`, ''), c.`Comment`
FROM `cata_world`.`conditions` c
WHERE c.`SourceTypeOrReferenceId` = 13 AND c.`SourceEntry` IN (79021,86862,86863,92665,93167,95284,95285)
  AND (c.`ConditionTypeOrReference` <> 31 OR c.`ConditionValue1` <> 3 OR c.`ConditionValue2` = 0
       OR EXISTS (SELECT 1 FROM `creature_template` x WHERE x.`entry` = c.`ConditionValue2`));

-- ---------------------------------------------------------------------------
-- spell_target_position
-- ---------------------------------------------------------------------------
DELETE FROM `spell_target_position` WHERE `ID` IN (79193,79199,81237,86856,86858,86860);
INSERT INTO `spell_target_position` (`ID`, `EffectIndex`, `MapID`, `PositionX`, `PositionY`, `PositionZ`, `Orientation`, `VerifiedBuild`)
SELECT p.`ID`, p.`EffectIndex`, p.`MapID`, p.`PositionX`, p.`PositionY`, p.`PositionZ`, p.`Orientation`, 15595
FROM `cata_world`.`spell_target_position` p
WHERE p.`ID` IN (79193,79199,81237,86856,86858,86860);

-- ---------------------------------------------------------------------------
-- npc_spellclick_spells (Stonecore Teleporters)
-- ---------------------------------------------------------------------------
DELETE FROM `npc_spellclick_spells` WHERE `npc_entry` IN (51396,51397);
INSERT INTO `npc_spellclick_spells` (`npc_entry`, `spell_id`, `cast_flags`, `user_type`) VALUES
(51396,95284,1,0),
(51397,95285,1,0);

-- ---------------------------------------------------------------------------
-- creature_questender: Earthwarden Yrsa ends "Into the Stonecore"
-- ---------------------------------------------------------------------------
DELETE FROM `creature_questender` WHERE `id` = 50048 AND `quest` = 28866;
INSERT INTO `creature_questender` (`id`, `quest`) VALUES
(50048,28866);
