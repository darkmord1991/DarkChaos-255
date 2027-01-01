-- Felwood (map 750): Feronas Sindweller's three visions of Illidan
--
-- 28218 "A Destiny of Flame and Sorrow", 28256 "The Skull of Gul'dan" and 28257 "The Fall of Tichondrius" were all
-- three offered at once and counted as done the moment they were taken; nobody saw the story they tell.
-- Now they follow each other, and each one shows its vision beside Feronas (script npc_vision_of_illidan in
-- zone_felwood_cata.cpp): Illidan against Arthas, against the demons at the skull, and against Tichondrius.
-- Bots get the credit at once, as before.
--
-- RUN THIS SHORTLY BEFORE THE STOP for the build that contains the script. With the older program the three quests
-- could not be finished.
--
-- The looks are ones that both clients have; those of the Cataclysm game are missing there.

DELETE FROM `creature_template` WHERE `entry` IN (3747733, 3747735, 3747795, 3747800, 3747802, 3747819, 3747917, 3748134, 3748135);
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `speed_swim`, `speed_flight`, `detection_range`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `CreatureImmunitiesId`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(3747733,0,0,0,0,0,'Arthas',NULL,NULL,0,100,100,2,974,0,1,1.14286,1,1,20,1,0,1,2000,2000,1,1,2,768,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,8,1,1,1,0,0,1,0,64,'npc_vision_of_illidan_foe',0),
(3747735,0,0,0,0,0,'Illidan Stormrage','The Betrayer',NULL,0,106,106,2,2036,0,1,1.14286,1,1,20,1,0,1.5,2000,2000,1,1,2,768,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,10,1,1,1,0,0,1,0,64,'npc_vision_of_illidan',0),
(3747795,0,0,0,0,0,'Doomguard',NULL,NULL,0,97,97,2,954,0,1,1.14286,1,1,20,0,0,0.6698,2000,2000,1,1,1,768,2048,0,0,3,0,0,0,0,0,0,0,0,'',0,1,1.5,1,1,1,0,0,1,0,64,'npc_vision_of_illidan_foe',0),
(3747800,0,0,0,0,0,'Felhound',NULL,NULL,0,95,95,2,974,0,1,1.14286,1,1,20,0,0,0.6698,2000,2000,1,1,1,768,2048,0,0,3,0,0,0,0,0,0,0,0,'',0,1,1,1,1,1,0,0,1,0,64,'npc_vision_of_illidan_foe',0),
(3747802,0,0,0,0,0,'Infernal',NULL,NULL,0,96,96,2,954,0,1,1.14286,1,1,20,0,0,0.6698,2000,2000,1,1,1,768,2048,0,0,3,0,0,0,0,0,0,0,0,'',0,1,1.5,1,1,1,0,0,1,0,64,'npc_vision_of_illidan_foe',0),
(3747819,0,0,0,0,0,'Illidan Stormrage','The Betrayer',NULL,0,106,106,2,2140,0,1,1.14286,1,1,20,1,0,1.5,2000,2000,1,1,2,768,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,10,1,1,1,0,0,1,0,64,'npc_vision_of_illidan',0),
(3747917,0,0,0,0,0,'Tichondrius',NULL,NULL,0,100,100,2,974,0,1,1.14286,1,1,20,1,0,1,2000,2000,1,1,2,768,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,8,1,1,1,0,0,1,0,64,'npc_vision_of_illidan_foe',0),
(3748134,0,0,0,0,0,'Malfurion Stormrage',NULL,NULL,0,106,106,2,35,0,1,1.14286,1,1,20,1,0,1,2000,2000,1,1,2,768,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,5,1,1,1,0,0,1,0,64,'',0),
(3748135,0,0,0,0,0,'Tyrande Whisperwind',NULL,NULL,0,106,106,2,35,0,1,1.14286,1,1,20,1,0,1,2000,2000,1,1,2,768,2048,0,0,7,0,0,0,0,0,0,0,0,'',0,1,5,1,1,1,0,0,1,0,64,'',0);

DELETE FROM `creature_template_model` WHERE `CreatureID` IN (3747733, 3747735, 3747795, 3747800, 3747802, 3747819, 3747917, 3748134, 3748135);
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(3747733,0,23683,1,1,0),
(3747735,0,17771,1.35,1,0),
(3747795,0,1912,1,1,0),
(3747800,0,1913,1,1,0),
(3747802,0,169,1,1,0),
(3747819,0,21135,1,1,0),
(3747917,0,10691,1,1,0),
(3748134,0,35095,1,1,0),
(3748135,0,39620,0.8,1,0);

DELETE FROM `creature_equip_template` WHERE `CreatureID` IN (3747733, 3747735, 3747819);
INSERT INTO `creature_equip_template` (`CreatureID`, `ID`, `ItemID1`, `ItemID2`, `ItemID3`, `VerifiedBuild`) VALUES
(3747733,1,33475,0,0,0),
(3747735,1,32632,32633,0,0),
(3747819,1,32632,32633,0,0);

DELETE FROM `creature_text` WHERE `CreatureID` IN (3747733, 3747735, 3747819, 3747917, 3748134, 3748135);
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(3747733,0,0,'Are you certain of that, demon hunter? Are you certain your will is your own?',12,0,100,0,0,0,0,0,'Arthas - vision of Illidan'),
(3747733,1,0,'Come then. You''ll find that we''re evenly matched.',12,0,100,0,0,0,0,0,'Arthas - vision of Illidan'),
(3747733,2,0,'The dreadlord who commands this undead army is called Tichondrius. He controls a powerful warlock artifact called the Skull of Gul''dan. It is responsible for corrupting these forests.',12,0,100,0,0,0,0,0,'Arthas - vision of Illidan'),
(3747733,3,0,'Let''s just say that I have no love for Tichondrius, and the lord I serve would... benefit from the Legion''s downfall.',12,0,100,0,0,0,0,0,'Arthas - vision of Illidan'),
(3747735,0,0,'I am free after ten thousand years, yet still my own brother thinks I am a villain! I''ll show him my true power! I''ll show him that the demons have no hold over me!',12,0,100,0,0,0,0,0,'Illidan Stormrage - vision of Illidan'),
(3747735,1,0,'You reek of death, human. You''ll regret approaching me.',12,0,100,0,0,0,0,0,'Illidan Stormrage - vision of Illidan'),
(3747735,2,0,'We could go on fighting like this forever. What is it you truly want?',12,0,100,0,0,0,0,0,'Illidan Stormrage - vision of Illidan'),
(3747735,3,0,'And you wish for me to steal it. Why?',12,0,100,0,0,0,0,0,'Illidan Stormrage - vision of Illidan'),
(3747735,4,0,'That is where the skull of Gul''dan is being kept! These paltry demons will not prevent me from claiming it!',12,0,100,0,0,0,0,0,'Illidan Stormrage - vision of Illidan'),
(3747735,5,0,'Now at least the demons will no longer corrupt the forests. But, if I claim this power as my own, I will become stronger than any of Archimonde''s lieutenants.',12,0,100,0,0,0,0,0,'Illidan Stormrage - vision of Illidan'),
(3747735,6,0,'Yes... the power should be mine!',12,0,100,0,0,0,0,0,'Illidan Stormrage - vision of Illidan'),
(3747735,7,0,'Now I am complete!',14,0,100,0,0,0,0,0,'Illidan Stormrage - vision of Illidan'),
(3747819,0,0,'Let''s see how confident you are against one of your own kind, dreadlord.',12,0,100,0,0,0,0,0,'Illidan Stormrage - vision of Illidan'),
(3747819,1,0,'It is I, Malfurion. This is what I''ve become.',12,0,100,0,0,0,0,0,'Illidan Stormrage - vision of Illidan'),
(3747819,2,0,'The leader of the undead has been destroyed, and the forests will heal in time.',12,0,100,0,0,0,0,0,'Illidan Stormrage - vision of Illidan'),
(3747819,3,0,'So be it... brother.',12,0,100,0,0,0,0,0,'Illidan Stormrage - vision of Illidan'),
(3747917,0,0,'What? Who are... you?',12,0,100,0,0,0,0,0,'Tichondrius - vision of Illidan'),
(3748134,0,0,'Foul demon! What have you done with my brother?',12,0,100,0,0,0,0,0,'Malfurion Stormrage - vision of Illidan'),
(3748134,1,0,'At the cost of your soul? You are no brother of mine! Begone from this place, and never set foot in our lands again!',12,0,100,0,0,0,0,0,'Malfurion Stormrage - vision of Illidan'),
(3748135,0,0,'No! Illidan, how could you?',12,0,100,0,0,0,0,0,'Tyrande Whisperwind - vision of Illidan');

DELETE FROM `gameobject_template` WHERE `entry` = 3947812;
INSERT INTO `gameobject_template` (`entry`, `type`, `displayId`, `name`, `size`) VALUES
(3947812,5,448,'Skull of Gul''dan',2);

UPDATE `creature_template` SET `ScriptName` = 'npc_feronas_sindweller_visions' WHERE `entry` = 3747923;

UPDATE `quest_template_addon` SET `SpecialFlags` = 2 WHERE `ID` = 28218;
UPDATE `quest_template_addon` SET `SpecialFlags` = 2, `PrevQuestID` = 28218 WHERE `ID` = 28256;
UPDATE `quest_template_addon` SET `SpecialFlags` = 2, `PrevQuestID` = 28256 WHERE `ID` = 28257;
