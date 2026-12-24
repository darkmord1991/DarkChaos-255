-- Pandaria, file 45: three traps that hit the wrong side or go off alone, and two quests whose goals bots cannot see.
-- Works from the next server start.
-- A trap without an owner reacts to players only in this core, whatever its faction says.

-- 1. Shado-pan Spike Trap (211687, 25 in Townlong Steppes) and He's Poison Trap (213303, 19 in the Vale) belong to the
--    players' side (faction 1665, friendly to every player). The first dealt 462,499 damage to each player who came
--    near (they have about 200,000 health there), the second stunned them. Without a radius they react to nobody.
UPDATE `gameobject_template` SET `Data2` = 0 WHERE `entry` = 211687 AND `type` = 6 AND `Data2` = 5 AND `Data3` = 119421;
UPDATE `gameobject_template` SET `Data2` = 0 WHERE `entry` = 213303 AND `type` = 6 AND `Data2` = 5 AND `Data3` = 124308;

-- 2. Riverblade Spike Trap (211428, 16 in Krasarang Wilds, quest 30694 Tread Lightly): two charges mean "bomb" here, so
--    each trap went off alone after 10 seconds and was gone for five minutes. One charge: it waits for somebody.
UPDATE `gameobject_template` SET `Data4` = 1 WHERE `entry` = 211428 AND `type` = 6 AND `Data3` = 116474 AND `Data4` = 2;

-- 3. The quest item "Scrutiny" (spell 116500) used an action this core does not know (35). 5 = set the trap off.
UPDATE `spell_dbc` SET `EffectMiscValue_2` = 5 WHERE `ID` = 116500 AND `Effect_2` = 86 AND `EffectMiscValue_2` = 35;

-- 4. The trap's own spell asked every object near it for another unknown action (36); this only filled the log.
UPDATE `spell_dbc` SET `Effect_2` = 0 WHERE `ID` = 116474 AND `Effect_2` = 86 AND `EffectMiscValue_2` = 36;

-- 5. The goals of The Cost of War (31737) and The Arcanic Oubliette (30274) stand in a phase that a player gets from an
--    aura on arrival. A bot looks for its goal from far away, does not see it and never goes there (30274: open for 124
--    bots, finished by none). These rules give the phase as soon as the quest is open. On the spot the aura still
--    decides, so a player sees the same as before.
DELETE FROM `dc_quest_phase` WHERE `map` = 870 AND `team` = 1 AND (`phase_mask`, `quest`, `quest_status_mask`, `quest2`, `quest2_status_mask`) IN ((2, 31737, 8, 0, 0), (4, 30274, 8, 0, 0));
INSERT INTO `dc_quest_phase` (`map`, `phase_mask`, `quest`, `quest_status_mask`, `quest2`, `quest2_status_mask`, `team`, `comment`) VALUES
(870, 2, 31737, 8, 0, 0, 1, 'Jade Forest: the Sha of The Cost of War while it is open (Alliance)'),
(870, 4, 30274, 8, 0, 0, 1, 'Krasarang Wilds: the shackles of The Arcanic Oubliette while it is open (Alliance)');
