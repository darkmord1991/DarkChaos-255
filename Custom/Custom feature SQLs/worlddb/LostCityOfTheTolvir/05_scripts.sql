-- Lost City of the Tol'vir (map 755): creature texts, SmartAI, spell conditions, spell script bindings
--
-- Needs 01_ (spell_dbc / spelldifficulty_dbc), 03_ (templates) and 04_ (spawns). From cata_world:
--   * creature_text: Husam, Barim, Siamat, Augh, the Harbinger and Oathsworn Captain lines (6 creatures). Sound 0:
--     their Cata voice kits (19733-19738, 20226-20232) are not in this SoundEntries.dbc yet (open item, see 00_).
--     BroadcastTextId only where broadcast_text has the row.
--   * smart_scripts: 49 rows (17 trash entries + the two Enslaved Bandit spawns -339628 / -339639). Events 0 / 25 /
--     54 / 59 / 60 / 61 / 63 and actions 8 / 11 / 12 / 18 / 28 / 41 / 67 mean the same here; event_param6 and
--     target_param4 are 0, link rows (61) carry no event params.
--   * conditions: spell implicit targets (source type 13) of the boss spells, as in Cata.
--   * spell_script_names: every binding of the 22 spell scripts in src/server/scripts/DC/LostCityOfTheTolvir, plus the
--     heroic twin of each bound spell (spelldifficulty_dbc from 01_) where Cata does not list it: this core swaps
--     the spell for its heroic version before the script binds. spell_siamat_lightning_charge (91872) is not ported
--     (it only grants the achievement aura 93957, which does not exist here); the DELETE still clears it.

-- ---------------------------------------------------------------------------
-- creature_text
-- ---------------------------------------------------------------------------
DELETE FROM `creature_text` WHERE `CreatureID` IN (43612,43934,44577,44819,45377,49045);

INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`,
    `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`)
SELECT t.`CreatureID`, t.`GroupID`, t.`ID`, t.`Text`, t.`Type`, t.`Language`, t.`Probability`, t.`Emote`, t.`Duration`,
    0, IF(EXISTS (SELECT 1 FROM `broadcast_text` b WHERE b.`ID` = t.`BroadcastTextId`), t.`BroadcastTextId`, 0),
    t.`TextRange`, COALESCE(t.`comment`, '')
FROM `cata_world`.`creature_text` t
WHERE t.`CreatureID` IN (43612,43934,44577,44819,45377,49045);

-- ---------------------------------------------------------------------------
-- smart_scripts
-- ---------------------------------------------------------------------------
DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` IN (44541,44896,44897,44898,44922,44924,44926,
44932,44976,44977,44980,44981,44982,45007,45062,45065,45122,-339628,-339639);

INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`,
    `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `event_param5`, `event_param6`,
    `action_type`, `action_param1`, `action_param2`, `action_param3`, `action_param4`, `action_param5`, `action_param6`,
    `target_type`, `target_param1`, `target_param2`, `target_param3`, `target_param4`, `target_x`, `target_y`,
    `target_z`, `target_o`, `comment`)
SELECT s.`entryorguid`, s.`source_type`, s.`id`, s.`link`, s.`event_type`, s.`event_phase_mask`, s.`event_chance`,
    s.`event_flags`,
    IF(s.`event_type` = 61, 0, s.`event_param1`), IF(s.`event_type` = 61, 0, s.`event_param2`),
    IF(s.`event_type` = 61, 0, s.`event_param3`), IF(s.`event_type` = 61, 0, s.`event_param4`),
    IF(s.`event_type` = 61, 0, s.`event_param5`), 0,
    s.`action_type`, s.`action_param1`, s.`action_param2`, s.`action_param3`, s.`action_param4`, s.`action_param5`,
    s.`action_param6`,
    s.`target_type`, IF(s.`target_type` = 2, 0, s.`target_param1`), IF(s.`target_type` = 2, 0, s.`target_param2`),
    IF(s.`target_type` = 2, 0, s.`target_param3`), 0, s.`target_x`, s.`target_y`, s.`target_z`, s.`target_o`,
    COALESCE(s.`comment`, '')
FROM `cata_world`.`smart_scripts` s
WHERE s.`source_type` = 0 AND s.`entryorguid` IN (44541,44896,44897,44898,44922,44924,44926,44932,44976,44977,44980,
44981,44982,45007,45062,45065,45122,-339628,-339639);

-- ---------------------------------------------------------------------------
-- conditions (spell implicit targets)
-- ---------------------------------------------------------------------------
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (82224,82263,83151,83445,83466,85017,
91196,91257,91263,91277);

INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`,
    `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`,
    `NegativeCondition`, `ErrorType`, `ErrorTextId`, `ScriptName`, `Comment`)
SELECT c.`SourceTypeOrReferenceId`, c.`SourceGroup`, c.`SourceEntry`, c.`SourceId`, c.`ElseGroup`,
    c.`ConditionTypeOrReference`, c.`ConditionTarget`, c.`ConditionValue1`, c.`ConditionValue2`, c.`ConditionValue3`,
    c.`NegativeCondition`, c.`ErrorType`, c.`ErrorTextId`, '', COALESCE(c.`Comment`, '')
FROM `cata_world`.`conditions` c
WHERE c.`SourceTypeOrReferenceId` = 13 AND c.`SourceEntry` IN (82224,82263,83151,83445,83466,85017,91196,91257,91263,91277)
  AND (c.`ConditionTypeOrReference` <> 31 OR c.`ConditionValue1` <> 3 OR c.`ConditionValue2` = 0
       OR EXISTS (SELECT 1 FROM `creature_template` t WHERE t.`entry` = c.`ConditionValue2`));

-- ---------------------------------------------------------------------------
-- spell_script_names
-- ---------------------------------------------------------------------------
DELETE FROM `spell_script_names` WHERE `ScriptName` IN ('spell_husam_hammer_fist','spell_husam_shockwave',
'spell_husam_shockwave_summon_search','spell_husam_mystic_trap','spell_husam_detonate_traps','spell_husam_bad_intentions',
'spell_husam_hurl','spell_husam_land_mine_player_search_effect','spell_barim_plague_of_ages_first',
'spell_barim_plague_of_ages_second','spell_barim_repentance_script','spell_barim_repentance_pull',
'spell_barim_repentance_stun','spell_lockmaw_scent_of_blood','spell_lockmaw_paralytic_blow_dart',
'spell_lockmaw_random_aggro_taunt','spell_siamat_thunder_crash','spell_siamat_wailing_winds',
'spell_siamat_wailing_winds_player','spell_siamat_wailing_winds_knockback','spell_siamat_gathered_storms',
'spell_siamat_absorb_storms','spell_siamat_lightning_charge');

INSERT INTO `spell_script_names` (`spell_id`, `ScriptName`)
SELECT x.`spell_id`, x.`ScriptName`
FROM (
    SELECT c.`spell_id`, c.`ScriptName` FROM `cata_world`.`spell_script_names` c
    WHERE c.`ScriptName` IN ('spell_husam_hammer_fist','spell_husam_shockwave','spell_husam_shockwave_summon_search',
        'spell_husam_mystic_trap','spell_husam_detonate_traps','spell_husam_bad_intentions','spell_husam_hurl',
        'spell_husam_land_mine_player_search_effect','spell_barim_plague_of_ages_first','spell_barim_plague_of_ages_second',
        'spell_barim_repentance_script','spell_barim_repentance_pull','spell_barim_repentance_stun',
        'spell_lockmaw_scent_of_blood','spell_lockmaw_paralytic_blow_dart','spell_lockmaw_random_aggro_taunt',
        'spell_siamat_thunder_crash','spell_siamat_wailing_winds','spell_siamat_wailing_winds_player',
        'spell_siamat_wailing_winds_knockback','spell_siamat_gathered_storms','spell_siamat_absorb_storms')
    UNION
    SELECT d.`DifficultySpellID_2`, c.`ScriptName` FROM `cata_world`.`spell_script_names` c
    JOIN `spelldifficulty_dbc` d ON d.`DifficultySpellID_1` = c.`spell_id` AND d.`DifficultySpellID_2` <> 0
    WHERE c.`ScriptName` IN ('spell_husam_hammer_fist','spell_husam_shockwave','spell_husam_shockwave_summon_search',
        'spell_husam_mystic_trap','spell_husam_detonate_traps','spell_husam_bad_intentions','spell_husam_hurl',
        'spell_husam_land_mine_player_search_effect','spell_barim_plague_of_ages_first','spell_barim_plague_of_ages_second',
        'spell_barim_repentance_script','spell_barim_repentance_pull','spell_barim_repentance_stun',
        'spell_lockmaw_scent_of_blood','spell_lockmaw_paralytic_blow_dart','spell_lockmaw_random_aggro_taunt',
        'spell_siamat_thunder_crash','spell_siamat_wailing_winds','spell_siamat_wailing_winds_player',
        'spell_siamat_wailing_winds_knockback','spell_siamat_gathered_storms','spell_siamat_absorb_storms')
) x;
