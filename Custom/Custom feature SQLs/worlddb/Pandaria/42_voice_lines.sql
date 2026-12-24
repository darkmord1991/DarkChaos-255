-- Pandaria: 98 spoken lines of 22 creatures that were missing or empty (dungeons, raids, city of Orgrimmar)
--
-- The 5.4.8 source keeps the lines of female speakers in a column of their own, which the import did not read. So Liu
-- Flameheart had empty lines and Mar'li, Suen, Lu'lin, Jaina, Sylvanas and others none at all: they stayed silent.
-- Lines with a sound id were compared with the client's own table (BroadcastText): the same words every time.
-- The scripts need no change: they say a line as soon as it exists. No sound: the voices are not in the client.
-- Read at the server start. Can be run twice. Undo: 42_voice_lines_revert.sql

-- Flying Snow (56473)
DELETE FROM `creature_text` WHERE `CreatureID` = 56473 AND (`GroupID`, `ID`) IN ((0, 0));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(56473, 0, 0, '|TInterface\\Icons\\inv_sword_24.blp:20|tFlying Snow uses her |cFFFF0000|Hspell:106706|h[Whirling Steel]|h|r technique!', 41, 0, 100, 0, 0, 0, 0, 0, 'Flying Snow');

-- Liu Flameheart (56732)
DELETE FROM `creature_text` WHERE `CreatureID` = 56732 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0), (2, 0), (3, 0), (4, 0), (4, 1), (5, 0));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(56732, 0, 0, 'The heart of the Great Serpent will not fall into your hands!', 14, 0, 100, 0, 0, 0, 0, 0, 'Liu Flameheart'),
(56732, 1, 0, 'The haze has been lifted from my eyes... forgive me for doubting you...', 14, 0, 100, 0, 0, 0, 0, 0, 'Liu Flameheart'),
(56732, 2, 0, 'Jade Serpent, grant me strength!', 14, 0, 100, 0, 0, 0, 0, 0, 'Liu Flameheart'),
(56732, 3, 0, 'The cycle must continue, the Jade Serpent must be reborn!', 14, 0, 100, 0, 0, 0, 0, 0, 'Liu Flameheart'),
(56732, 4, 0, 'Leave this place.', 14, 0, 100, 0, 0, 0, 0, 0, 'Liu Flameheart'),
(56732, 4, 1, 'The heart is MINE!', 14, 0, 100, 0, 0, 0, 0, 0, 'Liu Flameheart'),
(56732, 5, 0, 'Your forces are weak!', 14, 0, 100, 0, 0, 0, 0, 0, 'Liu Flameheart');

-- Auntie Stormstout (59822)
DELETE FROM `creature_text` WHERE `CreatureID` = 59822 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0), (2, 0), (3, 0), (4, 0), (5, 0));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(59822, 0, 0, 'Oh, hello Zan, it is good of you to visit ol'' Auntie Stormstout.', 12, 0, 100, 0, 0, 0, 0, 0, 'Auntie Stormstout'),
(59822, 1, 0, 'Oh Zan! You remind me so much of your father.', 12, 0, 100, 0, 0, 0, 0, 0, 'Auntie Stormstout'),
(59822, 2, 0, 'It is certainly a nice day outside!', 12, 0, 100, 0, 0, 0, 0, 0, 'Auntie Stormstout'),
(59822, 3, 0, 'Have you seen the size of Esme''s turnips?', 12, 0, 100, 0, 0, 0, 0, 0, 'Auntie Stormstout'),
(59822, 4, 0, 'Abandoned? Oh heavens no! Uncle Gao is in charge while the others are beyond the wall. Isn''t that exciting?', 12, 0, 100, 0, 0, 0, 0, 0, 'Auntie Stormstout'),
(59822, 5, 0, 'I have some cookies for you!', 12, 0, 100, 0, 0, 0, 0, 0, 'Auntie Stormstout');

-- Boss Bazzelflange (67260)
DELETE FROM `creature_text` WHERE `CreatureID` = 67260 AND (`GroupID`, `ID`) IN ((39, 0), (40, 0), (41, 0), (42, 0));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(67260, 39, 0, 'What''s this? Bruce is back! A better, faster, stronger Bruce! It''s MECHA-BRUCE!!!', 14, 0, 100, 22, 0, 0, 0, 0, 'Boss Bazzelflange'),
(67260, 40, 0, 'Dust off that luckydo, because you''re gonna need it. It''s Grandpa Grumplefloot!', 14, 0, 100, 22, 0, 0, 0, 0, 'Boss Bazzelflange'),
(67260, 41, 0, 'Ever wonder what we do with all our obsolete robots? We send them to their deaths in bloody gladiatorial arenas, of course! Here comes Blingtron 3000!', 14, 0, 100, 22, 0, 0, 0, 0, 'Boss Bazzelflange'),
(67260, 42, 0, 'Also entering the arena: the magnanimous Master Boom Boom, the dynamite throwing monkey monk!', 14, 0, 100, 22, 0, 0, 0, 0, 'Boss Bazzelflange');

-- Dark Summoner (67678)
DELETE FROM `creature_text` WHERE `CreatureID` = 67678 AND (`GroupID`, `ID`) IN ((2, 0));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(67678, 2, 0, 'Use the Guardian''s Light to stop the Dark Summoner''s minions!', 42, 0, 100, 0, 0, 0, 0, 0, 'Dark Summoner');

-- Suen (68904)
DELETE FROM `creature_text` WHERE `CreatureID` = 68904 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0), (2, 0), (3, 0));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(68904, 0, 0, 'More kindling for the flame! Come, Lu''lin... let us burn them to ash!', 14, 0, 100, 0, 0, 0, 0, 0, 'Suen'),
(68904, 1, 0, 'Witness the true meaning of pain!', 14, 0, 100, 0, 0, 0, 0, 0, 'Suen'),
(68904, 2, 0, 'Lu''lin! Lend me your strength!', 14, 0, 100, 0, 0, 0, 0, 0, 'Suen'),
(68904, 3, 0, 'I can see the light.', 14, 0, 100, 0, 0, 0, 0, 0, 'Suen');

-- Lu'lin (68905)
DELETE FROM `creature_text` WHERE `CreatureID` = 68905 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0), (2, 0), (3, 0));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(68905, 0, 0, 'If I must...', 14, 0, 100, 0, 0, 0, 0, 0, 'Lu''lin'),
(68905, 1, 0, 'Please, just go! You are making her angry.', 14, 0, 100, 0, 0, 0, 0, 0, 'Lu''lin'),
(68905, 2, 0, 'Just this once...', 14, 0, 100, 0, 0, 0, 0, 0, 'Lu''lin'),
(68905, 3, 0, 'Are they gone yet?', 14, 0, 100, 0, 0, 0, 0, 0, 'Lu''lin');

-- High Priestess Mar'li (69132)
DELETE FROM `creature_text` WHERE `CreatureID` = 69132 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0), (2, 0), (2, 1), (2, 2), (3, 0), (3, 1), (4, 0));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(69132, 0, 0, 'Death ta all who appose da empire!', 14, 0, 100, 0, 0, 0, 0, 0, 'High Priestess Mar''li'),
(69132, 1, 0, 'Da spiritbinder reveals yer soul ta me!', 14, 0, 100, 0, 0, 0, 0, 0, 'High Priestess Mar''li'),
(69132, 2, 0, 'Succumb ta her venom!', 14, 0, 100, 0, 0, 0, 0, 0, 'High Priestess Mar''li'),
(69132, 2, 1, 'Yer soul belongs ta me!', 14, 0, 100, 0, 0, 0, 0, 0, 'High Priestess Mar''li'),
(69132, 2, 2, 'Embrace yer demise!', 14, 0, 100, 0, 0, 0, 0, 0, 'High Priestess Mar''li'),
(69132, 3, 0, 'Another offering to da loa!', 14, 0, 100, 0, 0, 0, 0, 0, 'High Priestess Mar''li'),
(69132, 3, 1, 'She will feast on yer soul!', 14, 0, 100, 0, 0, 0, 0, 0, 'High Priestess Mar''li'),
(69132, 4, 0, 'Shadra... save... me...', 14, 0, 100, 0, 0, 0, 0, 0, 'High Priestess Mar''li');

-- Moira Thaurissan (70279)
DELETE FROM `creature_text` WHERE `CreatureID` = 70279 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0), (2, 0), (3, 0), (4, 0), (5, 0), (6, 0), (7, 0), (8, 0), (9, 0));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(70279, 0, 0, 'Shimmer Ridge. I know it well. The Frostmane trolls breed and plot atop that snow-blown mesa.', 12, 0, 100, 273, 0, 0, 0, 2, 'Moira Thaurissan'),
(70279, 1, 0, 'We''ve lost many mountaineers to this freakish storm, or the trolls slithering about in it.', 12, 0, 100, 1, 0, 0, 0, 2, 'Moira Thaurissan'),
(70279, 2, 0, 'Aye. I am loath to send my men into that. It reeks of ambush and bloody disaster.', 12, 0, 100, 273, 0, 0, 0, 2, 'Moira Thaurissan'),
(70279, 3, 0, 'If they can stop that storm, I''ll lead the Forgeguard to the top myself.', 12, 0, 100, 5, 0, 0, 0, 2, 'Moira Thaurissan'),
(70279, 4, 0, 'Indeed. With the aid of your champions, the Dark Irons will put an end to the Zandalari threat in Dun Morogh.', 12, 0, 100, 1, 0, 0, 0, 2, 'Moira Thaurissan'),
(70279, 5, 0, 'We will prove our loyalty - to the Council, Ironforge, and the Alliance - here, today, and with our own blood.', 12, 0, 100, 5, 0, 0, 0, 2, 'Moira Thaurissan'),
(70279, 6, 0, 'I''ll see you when it''s done, King of Stormwind.', 12, 0, 100, 2, 0, 0, 0, 2, 'Moira Thaurissan'),
(70279, 7, 0, 'The king''s champions have done it: The storm has ended! Forward, Dark Irons! TO BATTLE WE MARCH!', 14, 0, 100, 397, 0, 0, 0, 2, 'Moira Thaurissan'),
(70279, 8, 0, 'That they are, King Varian. And at the service of the Alliance, I might add.', 12, 0, 100, 273, 0, 0, 0, 2, 'Moira Thaurissan'),
(70279, 9, 0, 'Better they''re grateful for the clansmen spared death on this miserable hillock. We sought to protect and impress, not to shame.', 12, 0, 100, 274, 0, 0, 0, 2, 'Moira Thaurissan');

-- Sun Tenderheart (71480)
DELETE FROM `creature_text` WHERE `CreatureID` = 71480 AND (`GroupID`, `ID`) IN ((0, 0), (2, 0), (3, 0), (5, 0), (6, 0));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(71480, 0, 0, 'We know only despair now. A fitting punishment for our failure....', 14, 0, 100, 396, 0, 0, 0, 0, 'Sun Tenderheart'),
(71480, 2, 0, 'Protectors, come to my aid!', 14, 0, 100, 0, 0, 0, 0, 0, 'Sun Tenderheart'),
(71480, 3, 0, 'We have not fulfilled our oath!', 14, 0, 100, 0, 0, 0, 0, 0, 'Sun Tenderheart'),
(71480, 5, 0, 'You will suffer from our failure.', 14, 0, 100, 0, 0, 0, 0, 0, 'Sun Tenderheart'),
(71480, 6, 0, '|TInterface\\Icons\\ability_priest_halo_shadow:20|t%s begins to cast |cFFFF0000|Hspell:143491|h[Calamity]|h|r!', 41, 0, 100, 0, 0, 0, 0, 0, 'Sun Tenderheart');

-- Wavebinder Kardris (71858)
DELETE FROM `creature_text` WHERE `CreatureID` = 71858 AND (`GroupID`, `ID`) IN ((0, 0), (2, 0), (5, 0), (8, 0));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(71858, 0, 0, 'Earth!', 14, 0, 100, 0, 0, 0, 0, 0, 'Wavebinder Kardris'),
(71858, 2, 0, 'Tortured wind, stale and toxic!', 14, 0, 100, 0, 0, 0, 0, 0, 'Wavebinder Kardris'),
(71858, 5, 0, 'Long-dead fire, black and smouldering!', 14, 0, 100, 0, 0, 0, 0, 0, 'Wavebinder Kardris'),
(71858, 8, 0, 'I can hear them no longer...', 12, 0, 100, 0, 0, 0, 0, 0, 'Wavebinder Kardris');

-- Warlord Zaela (72248)
DELETE FROM `creature_text` WHERE `CreatureID` = 72248 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0), (2, 0), (3, 0), (4, 0), (5, 0), (8, 0), (9, 0), (15, 0));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(72248, 0, 0, 'Fools! These docks are under Dragonmaw control! Your ships will burn, and you with them!', 14, 0, 100, 0, 0, 0, 0, 0, 'Warlord Zaela'),
(72248, 1, 0, 'Reinforcements to the docks!  Lok''tar Ogar!', 14, 0, 100, 0, 0, 0, 0, 0, 'Warlord Zaela'),
(72248, 2, 0, 'You think you have won? We are orcs! Pure of blood, commanded by the greatest Warchief who ever lived! Your blood will fill this bay!', 14, 0, 100, 0, 0, 0, 0, 0, 'Warlord Zaela'),
(72248, 3, 0, 'Dragonmaw clan, retake the docks and push them into the sea!  In the name of Hellscream and the True Horde!', 14, 0, 100, 25, 0, 0, 0, 0, 'Warlord Zaela'),
(72248, 4, 0, 'Dragonmaw, advance!', 14, 0, 100, 0, 0, 0, 0, 0, 'Warlord Zaela'),
(72248, 5, 0, 'For Hellscream!', 14, 0, 100, 5, 0, 0, 0, 0, 'Warlord Zaela'),
(72248, 8, 0, 'They''ve breached the tower, bring it down!', 14, 0, 100, 0, 0, 0, 0, 0, 'Warlord Zaela'),
(72248, 9, 0, 'Turn the siege weapons to attack that tower, and bury them alive!', 14, 0, 100, 0, 0, 0, 0, 0, 'Warlord Zaela'),
(72248, 15, 0, 'Ahhhhhhh!', 14, 0, 100, 0, 0, 0, 0, 0, 'Warlord Zaela');

-- Lady Jaina Proudmoore (72302)
DELETE FROM `creature_text` WHERE `CreatureID` = 72302 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0), (2, 0), (3, 0), (4, 0), (5, 0), (6, 0), (7, 0));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(72302, 0, 0, 'The Dragonmaw are supporting the Warchief.', 12, 0, 100, 1, 0, 0, 0, 0, 'Lady Jaina Proudmoore'),
(72302, 1, 0, 'We''re going to need some serious firepower.', 12, 0, 100, 1, 0, 0, 0, 0, 'Lady Jaina Proudmoore'),
(72302, 2, 0, 'Here they come!', 14, 0, 100, 1, 0, 0, 0, 0, 'Lady Jaina Proudmoore'),
(72302, 3, 0, 'I''ve conjured a Blizzard, lead them into it!', 14, 0, 100, 0, 0, 0, 0, 0, 'Lady Jaina Proudmoore'),
(72302, 4, 0, 'She''s turning her siege weapons on her own towers!', 14, 0, 100, 0, 0, 0, 0, 0, 'Lady Jaina Proudmoore'),
(72302, 5, 0, 'One down, one to go!', 14, 0, 100, 0, 0, 0, 0, 0, 'Lady Jaina Proudmoore'),
(72302, 6, 0, 'We''ve done it!', 12, 0, 100, 0, 0, 0, 0, 0, 'Lady Jaina Proudmoore'),
(72302, 7, 0, 'We''ll hold the docks for the remaining landing parties. Follow the path to the gates of Orgrimmar, and make contact with Vol''jin and his revolutionaries.', 12, 0, 100, 0, 0, 0, 0, 0, 'Lady Jaina Proudmoore');

-- Master Cannoneer Dagryn (72356)
DELETE FROM `creature_text` WHERE `CreatureID` = 72356 AND (`GroupID`, `ID`) IN ((0, 0));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(72356, 0, 0, 'Light the fuses! They will not leave this tower alive!', 14, 0, 100, 5, 0, 0, 0, 0, 'Master Cannoneer Dagryn');

-- Aysa Cloudsinger (72438)
DELETE FROM `creature_text` WHERE `CreatureID` = 72438 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0), (2, 0), (3, 0), (4, 0));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(72438, 0, 0, 'Now is my chance!', 12, 0, 100, 0, 0, 0, 0, 0, 'Aysa Cloudsinger'),
(72438, 1, 0, 'Oh no, Ji! They are going to execute him!', 12, 0, 100, 0, 0, 0, 0, 0, 'Aysa Cloudsinger'),
(72438, 2, 0, 'They have practically beaten him unconscious! I have to do something!', 12, 0, 100, 0, 0, 0, 0, 0, 'Aysa Cloudsinger'),
(72438, 3, 0, 'Ji, I am so sorry, we can be together now, please, let us just go back to the turtle, please do not die.', 12, 0, 100, 0, 0, 0, 0, 0, 'Aysa Cloudsinger'),
(72438, 4, 0, 'I am getting him out of here.', 12, 0, 100, 0, 0, 0, 0, 0, 'Aysa Cloudsinger');

-- Shimra (72492)
DELETE FROM `creature_text` WHERE `CreatureID` = 72492 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(72492, 0, 0, 'We didn''t want to do this!', 12, 0, 100, 5, 0, 0, 0, 0, 'Shimra'),
(72492, 1, 0, 'I owe you my life!', 12, 0, 100, 1, 0, 0, 0, 0, 'Shimra');

-- Theramore Citizen (72498)
DELETE FROM `creature_text` WHERE `CreatureID` = 72498 AND (`GroupID`, `ID`) IN ((0, 0));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(72498, 0, 0, 'I''m so sorry!', 12, 0, 100, 18, 0, 0, 0, 0, 'Theramore Citizen');

-- Lady Sylvanas Windrunner (72561)
DELETE FROM `creature_text` WHERE `CreatureID` = 72561 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0), (2, 0), (3, 0), (4, 0), (5, 0), (6, 0));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(72561, 0, 0, 'I see the Dragonmaw have thrown in their lot with Garrosh.', 12, 0, 100, 1, 0, 0, 0, 0, 'Lady Sylvanas Windrunner'),
(72561, 1, 0, 'My arrows alone cannot bring that monstrosity down.', 12, 0, 100, 1, 0, 0, 0, 0, 'Lady Sylvanas Windrunner'),
(72561, 2, 0, 'Bring her down quick so I can wrap my fingers around her neck.', 14, 0, 100, 1, 0, 0, 0, 0, 'Lady Sylvanas Windrunner'),
(72561, 3, 0, 'And there goes the other one.', 14, 0, 100, 0, 0, 0, 0, 0, 'Lady Sylvanas Windrunner'),
(72561, 4, 0, 'You do realize we are directly below it, right?', 14, 0, 100, 0, 0, 0, 0, 0, 'Lady Sylvanas Windrunner'),
(72561, 5, 0, 'Oh, you''re still here?  I had kind of hoped that you had perished.  You would make a very attractive corpse.', 14, 0, 100, 0, 0, 0, 0, 0, 'Lady Sylvanas Windrunner'),
(72561, 6, 0, 'If he''s not dead.', 14, 0, 100, 0, 0, 0, 0, 0, 'Lady Sylvanas Windrunner');

-- Demolitions Expert (73550)
DELETE FROM `creature_text` WHERE `CreatureID` = 73550 AND (`GroupID`, `ID`) IN ((0, 0));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(73550, 0, 0, 'Not the red wire, the blue one!', 12, 0, 100, 0, 0, 0, 0, 0, 'Demolitions Expert');

-- Demolitions Assistant (73551)
DELETE FROM `creature_text` WHERE `CreatureID` = 73551 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(73551, 0, 0, 'Wait for me!', 12, 0, 100, 4, 0, 0, 0, 0, 'Demolitions Assistant'),
(73551, 1, 0, 'Hurry up!', 12, 0, 100, 0, 0, 0, 0, 0, 'Demolitions Assistant');

-- Lady Jaina Proudmoore (73598)
DELETE FROM `creature_text` WHERE `CreatureID` = 73598 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0), (2, 0), (3, 0), (4, 0));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(73598, 0, 0, 'So Hellscream''s arrogance unleashed the last of the sha. I am not surprised.', 12, 0, 100, 0, 0, 0, 0, 0, 'Lady Jaina Proudmoore'),
(73598, 1, 0, 'Gorehowl.', 12, 0, 100, 0, 0, 0, 0, 0, 'Lady Jaina Proudmoore'),
(73598, 2, 0, 'News to no one, Regent Lord. King Wrynn''s fleet is converging on Orgrimmar as we speak.', 12, 0, 100, 0, 0, 0, 0, 0, 'Lady Jaina Proudmoore'),
(73598, 3, 0, 'I''m warning you, Lor''themar. The Alliance is besieging the city and we will destroy Hellscream. Your people had best stay out of our way.', 12, 0, 100, 0, 0, 0, 0, 0, 'Lady Jaina Proudmoore'),
(73598, 4, 0, 'Come heroes, through the portal! The siege of Orgrimmar begins!', 12, 0, 100, 0, 0, 0, 0, 0, 'Lady Jaina Proudmoore');

-- Tyrande Whisperwind (73962)
DELETE FROM `creature_text` WHERE `CreatureID` = 73962 AND (`GroupID`, `ID`) IN ((0, 0), (1, 0), (2, 0));
INSERT INTO `creature_text` (`CreatureID`, `GroupID`, `ID`, `Text`, `Type`, `Language`, `Probability`, `Emote`, `Duration`, `Sound`, `BroadcastTextId`, `TextRange`, `comment`) VALUES
(73962, 0, 0, 'Anu''dora!', 14, 0, 100, 5, 0, 0, 0, 0, 'Tyrande Whisperwind'),
(73962, 1, 0, 'At them, my sisters! For Kalimdor!', 14, 0, 100, 5, 0, 0, 0, 0, 'Tyrande Whisperwind'),
(73962, 2, 0, 'Don''t think we''re here to save you, troll. We''re here for Kalimdor.  Get forces inside the gates while we distract the enemy!', 14, 0, 100, 1, 0, 0, 0, 0, 'Tyrande Whisperwind');
