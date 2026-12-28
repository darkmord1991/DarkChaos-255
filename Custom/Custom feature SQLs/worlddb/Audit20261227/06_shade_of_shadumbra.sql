-- Ashenvale (map 750): the Shade of Shadumbra for "Defend the Tree!" (13935) (2026-12-27).
--
-- The quest says that Halannia summons the shade and that the player fights as the panther. That part was never imported.
-- Now: while the quest is open, Halannia offers it when spoken to. The player then steers the panther with three attacks:
--   1. Wide Swipe: hits every Warsong enemy in front of her.
--   2. Feral Pounce: leaps at an enemy up to 45 yards away and stuns it for 4 seconds.
--   3. Rend Flesh: a strong bleed.
-- "Return to the Spirit Realm" on the eighth button ends the form. It also ends when the quest is done, when the panther dies, after
-- 5 minutes, and more than 250 yards from Halannia. The kills count for the player.
--
-- The clients need nothing new: look and attacks are stock. The two new spells exist on the server only.

-- 61872 summons the panther and hands her to the player (summon type 65, as for the Eye of Kilrogg). 65458 only asks whether the quest is done.
DELETE FROM `spell_dbc` WHERE `ID` IN (61872, 65458);
INSERT INTO `spell_dbc` (`ID`, `Attributes`, `AttributesEx2`, `CastingTimeIndex`, `ProcChance`, `DurationIndex`, `RangeIndex`, `EquippedItemClass`, `Effect_1`, `EffectDieSides_1`, `ImplicitTargetA_1`, `EffectMiscValue_1`, `EffectMiscValueB_1`, `Name_Lang_enUS`, `Name_Lang_Mask`, `SchoolMask`) VALUES
(61872, 0, 0, 1, 101, 5, 1, -1, 28, 1, 18, 3603831, 65, 'Defend the Tree!: Summon Shade of Shadumbra', 16712190, 1),
(65458, 0, 4, 1, 101, 0, 13, -1, 3, 1, 25, 0, 0, 'Defend the Tree!: Is the quest done? (DC)', 16712190, 1);

DELETE FROM `creature_template` WHERE `entry` = 3603831;
INSERT INTO `creature_template` (`entry`, `name`, `minlevel`, `maxlevel`, `exp`, `faction`, `speed_walk`, `speed_run`, `detection_range`, `rank`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `type`, `AIName`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RegenHealth`, `VerifiedBuild`) VALUES
(3603831, 'Shade of Shadumbra', 92, 92, 2, 35, 1, 1.6, 20, 0, 20, 2000, 2000, 1, 1, 1, 0, 2048, 1, 'SmartAI', 15, 1, 1, 1, 1, 0);

DELETE FROM `creature_template_model` WHERE `CreatureID` = 3603831;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(3603831, 0, 28871, 1, 1, 0);

DELETE FROM `creature_template_spell` WHERE `CreatureID` = 3603831;
INSERT INTO `creature_template_spell` (`CreatureID`, `Index`, `Spell`, `VerifiedBuild`) VALUES
(3603831, 0, 52331, 0),
(3603831, 1, 64478, 0),
(3603831, 2, 42397, 0),
(3603831, 7, 44035, 0);

DELETE FROM `creature_text` WHERE `CreatureID` = 3603831;
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(3603831, 0, 0, 'You are one with the Shade of Shadumbra. Drive the Warsong from the retreat!', 42, 0, 100, 0, 0, 0, 0, 0, 'Shade of Shadumbra - the form begins (DC)'),
(3603831, 1, 0, 'The Warsong are broken. The shade returns to the spirit realm.', 42, 0, 100, 0, 0, 0, 0, 0, 'Shade of Shadumbra - the quest is done (DC)'),
(3603831, 2, 0, 'The shade cannot stray so far from the tree and fades.', 42, 0, 100, 0, 0, 0, 0, 0, 'Shade of Shadumbra - too far away (DC)'),
(3603831, 3, 0, 'The Shade of Shadumbra is fading!', 42, 0, 100, 0, 0, 0, 0, 0, 'Shade of Shadumbra - low health (DC)');

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 3603831;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES
(3603831, 0, 0, 0, 54, 0, 100, 0, 0, 0, 0, 0, 1, 0, 0, 7, 'Shade of Shadumbra - On Just Summoned - Say Line 0 (DC)'),
(3603831, 0, 1, 0, 8, 0, 100, 0, 44035, 0, 0, 0, 41, 500, 0, 1, 'Shade of Shadumbra - On ''Return to the Spirit Realm'' - Despawn (DC)'),
(3603831, 0, 2, 0, 60, 0, 100, 0, 3000, 3000, 3000, 3000, 11, 65458, 2, 23, 'Shade of Shadumbra - Every 3 s - Cast ''Is the quest done?'' on the player (DC)'),
(3603831, 0, 3, 4, 31, 0, 100, 0, 65458, 0, 10000, 10000, 1, 1, 0, 23, 'Shade of Shadumbra - The quest is done - Say Line 1 (DC)'),
(3603831, 0, 4, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 2500, 0, 1, 'Shade of Shadumbra - On Link - Despawn (DC)'),
(3603831, 0, 5, 6, 60, 0, 100, 0, 5000, 5000, 5000, 5000, 1, 2, 0, 23, 'Shade of Shadumbra - Every 5 s, too far from Halannia - Say Line 2 (DC)'),
(3603831, 0, 6, 0, 61, 0, 100, 0, 0, 0, 0, 0, 41, 1000, 0, 1, 'Shade of Shadumbra - On Link - Despawn (DC)'),
(3603831, 0, 7, 0, 2, 0, 100, 0, 0, 25, 20000, 20000, 1, 3, 0, 23, 'Shade of Shadumbra - Between 0 and 25 % Health - Say Line 3 (DC)');

-- Halannia offers the form.
DELETE FROM `npc_text` WHERE `ID` = 8470300;
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `Probability0`) VALUES
(8470300, '', 'Shadumbra, the great cat of the forest, prowls nearby, $N. Her shade is ready to answer you.$B$BSay the word, and you will see through its eyes and strike with its claws.', 1);

DELETE FROM `gossip_menu` WHERE `MenuID` = 8470300;
INSERT INTO `gossip_menu` (`MenuID`, `TextID`) VALUES
(8470300, 8470300);

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 8470300;
INSERT INTO `gossip_menu_option` (`MenuID`, `OptionID`, `OptionIcon`, `OptionText`, `OptionBroadcastTextID`, `OptionType`, `OptionNpcFlag`) VALUES
(8470300, 0, 0, 'I am ready to become one with the Shade of Shadumbra.', 0, 1, 1);

UPDATE `creature_template` SET `gossip_menu_id` = 8470300, `AIName` = 'SmartAI' WHERE `entry` = 3634377;

DELETE FROM `smart_scripts` WHERE `source_type` = 0 AND `entryorguid` = 3634377;
INSERT INTO `smart_scripts` (`entryorguid`, `source_type`, `id`, `link`, `event_type`, `event_phase_mask`, `event_chance`, `event_flags`, `event_param1`, `event_param2`, `event_param3`, `event_param4`, `action_type`, `action_param1`, `action_param2`, `target_type`, `comment`) VALUES
(3634377, 0, 0, 1, 62, 0, 100, 0, 8470300, 0, 0, 0, 72, 0, 0, 7, 'Halannia - On Gossip Option 0 Selected - Close Gossip (DC)'),
(3634377, 0, 1, 0, 61, 0, 100, 0, 0, 0, 0, 0, 134, 61872, 2, 7, 'Halannia - On Link - The player casts ''Summon Shade of Shadumbra'' (DC)');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 15 AND `SourceGroup` = 8470300;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(15, 8470300, 0, 0, 0, 9, 0, 13935, 0, 0, 0, 'DC: the shade only while Defend the Tree! is open');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 22 AND `SourceEntry` = 3603831;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(22, 6, 3603831, 0, 0, 29, 1, 3634377, 250, 0, 1, 'DC: the shade is more than 250 yd away from Halannia');

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 17 AND `SourceEntry` = 65458;
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(17, 0, 65458, 0, 0, 28, 1, 13935, 0, 0, 0, 'DC: hits only a player who has done Defend the Tree!');

-- Wide Swipe only works on the enemies of its own quest. Four more.
DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceGroup` = 1 AND `SourceEntry` = 52331 AND `ElseGroup` IN (10, 11, 12, 13);
INSERT INTO `conditions` (`SourceTypeOrReferenceId`, `SourceGroup`, `SourceEntry`, `SourceId`, `ElseGroup`, `ConditionTypeOrReference`, `ConditionTarget`, `ConditionValue1`, `ConditionValue2`, `ConditionValue3`, `NegativeCondition`, `Comment`) VALUES
(13, 1, 52331, 0, 10, 31, 0, 3, 3632856, 0, 0, 'DC: Wide Swipe on a Warsong Invader'),
(13, 1, 52331, 0, 11, 31, 0, 3, 3632850, 0, 0, 'DC: Wide Swipe on a Warsong Demolisher'),
(13, 1, 52331, 0, 12, 31, 0, 3, 3634390, 0, 0, 'DC: Wide Swipe on a Warsong Trampler'),
(13, 1, 52331, 0, 13, 31, 0, 3, 3634366, 0, 0, 'DC: Wide Swipe on a Warsong Vanguard');
