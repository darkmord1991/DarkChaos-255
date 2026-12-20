-- DarkChaos audit 2026-12-19 (round 2): quest texts and map POIs for quests given on the custom maps.
-- 1. quest_offer_reward: 1094 quests had NO row, so the turn-in window showed no text. These are Cata-imported
--    quests (VerifiedBuild 15595); cata_world (TDB 434) has no turn-in text for them. Text and emotes come from
--    TC_Cata_world (1089) or nelt_world (5), only where the source quest has the same title.
-- 2. quest_request_items: 326 quests that need items showed no text on hand-in (6 had a row with empty text,
--    the rest none). Same sources and title check.
-- 3. quest_poi + quest_poi_points: 23 quests without a map marker, from cata_world. MapID/WorldMapAreaId are
--    translated with the pairs our existing custom-map POIs already use (e.g. Kalimdor/Ashenvale 1/43 ->
--    750/1261). Left out (27): a blob has no translation, mostly dungeon quests whose POI points at the
--    retail dungeon entrance or zones whose area has no custom-map POI yet:
--    25729, 26020, 26048, 26293, 26798, 27398, 27399, 28247, 28532, 28539, 28654, 28735
--    28737, 28738, 28740, 28741, 28746, 28753, 28760, 28779, 28781, 28783, 28814, 28815
--    28853, 28854, 29234
-- Long texts are split into adjacent string literals (MySQL joins them). Line breaks are WoW's $B.
-- Generated 2026-12-19 from the live DB; none of these quests had offer/POI rows then. Re-runnable.
-- Revert: 01_quest_texts.revert.sql (restores the 6 empty request rows, deletes the rest).

-- 1. Turn-in text
DELETE FROM `quest_offer_reward` WHERE `ID` IN (13521, 13528, 13618, 13628, 13635, 13636, 13640, 13644, 13651, 13657, 13658, 13659, 13660, 13661, 13683, 13730, 13751, 13766, 13792, 13796, 13797, 13801, 13803, 13848, 13849, 13867, 13869, 13872, 13873, 13874, 13875, 13877, 13880, 13883, 13884, 13886, 13890, 13901, 13913, 13920);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(13521, 0, 0, 0, 0, 0, 0, 0, 0,
    '<The machine crackles loudly, and then Wizbang''s static-ridden voice becomes audible.>$B$B'
    'Lovely! I hope you didn''t kill too many of them. We''re not trying to wipe out the populati'
    'on, we just need to get to the source of this corruption quickly! I''m proceeding with the '
    'analysis now.', 0),
(13528, 0, 0, 0, 0, 0, 0, 0, 0,
    '<Static precedes Wizbang''s distorted voice.>$B$BThe results are coming in now. We should h'
    'ave some information on how the bears contracted this in just a moment.', 0),
(13618, 0, 0, 0, 0, 0, 0, 0, 0,
    'Listen carefully, $r....', 0),
(13628, 0, 0, 0, 0, 0, 0, 0, 0,
    'Welcome, $c. It is good to see that the road to Mor''shan Ramparts remains clear.', 0),
(13635, 0, 0, 0, 0, 0, 0, 0, 0,
    'The South Gate status report? Excellent. I''ve been awaiting news from them for a while.$B$'
    'BWith the increasing number of troggs in the hills on all sides, I fear the outposts will '
    'be the first to feel any aggressive action.', 0),
(13636, 5, 0, 0, 0, 0, 0, 0, 0,
    'Orders! Let''s see what we have here... hah! He wants me to deal with the infestation of ra'
    't men. We''re already in the middle of that, so no real deviation there.$B$BCare to lend a '
    'hand?', 0),
(13640, 1, 0, 0, 0, 0, 0, 0, 0,
    'It seems you''ve solved one problem only to face another, $c.', 0),
(13644, 33, 0, 0, 0, 0, 0, 0, 0,
    'With the death of the harbinger, I can begin to cleanse the lake.$B$BYou have my deepest t'
    'hanks, $n. I mourn the loss of your friend, but know that his remains will fuel the reclam'
    'ation of the forest hereabouts.', 0),
(13651, 4, 0, 0, 0, 0, 0, 0, 0,
    'Thank you for the oil, $c. Now prepare yourself!$B$BMy runner has returned with some despe'
    'rate news....$B$BSplintertree is surrounded!', 0),
(13657, 5, 0, 0, 0, 0, 0, 0, 0,
    'Our historical records! The thought of Dark Iron vermin delving into our past just made me'
    ' sick to my stomach.$B$BWe appreciate you bringing this back to us. We''d like to offer you'
    ' some coin as a reward.', 0),
(13658, 5, 0, 0, 0, 0, 0, 0, 0,
    'Ug, I can''t believe they got their hands on our transport routes - that was just asking fo'
    'r trouble!!$B$BThank you for getting this back to us before they were able to do much with'
    ' it! You probably saved us a lot of heartache. Please accept some coin as a reward for you'
    'r efforts.', 0),
(13659, 5, 0, 0, 0, 0, 0, 0, 0,
    'Hah! Think they got a kick out of seeing how low they were on our list of threat assessmen'
    'ts? This document was admittedly a bit out of date, but none the less amusing.$B$BOf cours'
    'e, we''ll offer you some money as a reward for returning this anyway - your efforts are app'
    'reciated!', 0),
(13660, 5, 0, 0, 0, 0, 0, 0, 0,
    'Our artifact records! I was pretty well worried what the Dark Irons might try to steal wit'
    'h this information at their disposal.$B$BThank you for bringing this back to us. We''ll gla'
    'dly part with some coin to express our gratitude.', 0),
(13661, 1, 0, 0, 0, 0, 0, 0, 0,
    'You located all of our documents! We can''t thank you enough for the help... we''d all but g'
    'iven up hope. It seemed sure that the Dark Irons would be able to act upon all of this inf'
    'ormation soon. It''s good to know that they''ll be left blind in their attacks for quite a w'
    'hile yet.$B$BTo thank you for all of your efforts on our behalf, we would like to offer yo'
    'u a gift. An artifact really... something we recovered from one of our digs. You have the '
    'appreciation of all of the Explorers'' League.', 0),
(13683, 2, 0, 0, 0, 0, 0, 0, 0,
    'We are in your debt, $c.$B$BUnable to complete their nefarious rituals, the satyr are now '
    'fighting a losing battle where they are unable to replenish their numbers.', 0),
(13730, 0, 0, 0, 0, 0, 0, 0, 0,
    'Oh, yes!$b$bThis will teach those elves, just you watch!', 0),
(13751, 0, 0, 0, 0, 0, 0, 0, 0,
    'What''s this? Who are you!?$b$b<Durak reads Draaka''s note.>$b$bHrmphh...$b$bDraaka should k'
    'now better than to be so brazen, but it looks like you''re up to your eyes in this with as '
    'much to lose as anyone.$b$bVery well.', 0),
(13766, 51, 0, 0, 0, 0, 0, 0, 0,
    'With their gates closed and no further reinforcements coming, it is only a matter of time '
    'now before the demons are no more.$B$BYou are a $g hero : heroine; of the forest, $n. I gi'
    've you thanks on behalf of all of Ashenvale''s creatures!', 0),
(13792, 0, 0, 0, 0, 0, 0, 0, 0,
    'You are brave to come here, $c, but you may be too late. All of the druids are either dead'
    ' or have been driven insane.$B$BStill, your tale is intriguing, and if what you say is tru'
    'e, then Gnarl must have the Forest Heart and soon, or Ashenvale will begin to wither!', 0),
(13796, 51, 0, 0, 0, 0, 0, 0, 0,
    'The Forest Heart! It''s corrupted!$B$B<The great ancient creaks as its immense limbs begin '
    'to perform a ritual.>$B$BStand back, $n, I will try to cleanse the heart before all is los'
    't!', 0),
(13797, 1, 0, 0, 0, 0, 0, 0, 0,
    'Well done! These should hold a curse long enough for our purposes....', 0),
(13801, 5, 5, 0, 0, 0, 0, 0, 0,
    'Woohooo!!$b$bYou''ve silenced the voices! Thank you, thank you!', 0),
(13803, 6, 5, 0, 0, 0, 1500, 0, 0,
    'Tainting the Forest''s Heart?$b$bHow ruthless - an utterly vicious blow....$b$bI adore the '
    'idea!', 0),
(13848, 5, 396, 0, 0, 0, 500, 0, 0,
    '<Commander Grimfang''s brow wrinkles as he reads the report.>$b$bThis is grim news, indeed.'
    '$b$bMay the spirits preserve them until we can fight our way to Splintertree....', 0),
(13849, 273, 0, 0, 0, 0, 0, 0, 0,
    'Thank you!$B$BNow it''s time to deal with the Horde!', 0),
(13867, 2, 0, 0, 0, 0, 0, 0, 0,
    'Well done, $n.$B$BWe are under constant threat from the furbolg. Hopefully this will keep '
    'them at bay for a bit longer.', 0),
(13869, 51, 0, 0, 0, 0, 0, 0, 0,
    'I have lived a very long time in peace with the forest, but what these orc-things are doin'
    'g makes me want to feed them back to the ground!$B$BI will put this wood to rest now. Than'
    'k you for this kindness, $n. I will never forget.', 0),
(13872, 25, 0, 0, 0, 0, 0, 0, 0,
    '<Looking down at the wooden carving in your extended hand, the worgen reaches out to take '
    'it.>', 0),
(13873, 0, 0, 0, 0, 0, 0, 0, 0,
    '<Gurtar listens as you inform him of Sheelah''s passing.>$b$bI''ll deliver this to Hellscrea'
    'm personally, $r.$b$bIn the meantime, there''s something I need you to do for me....', 0),
(13874, 1, 1, 0, 0, 0, 0, 0, 0,
    '<Hephaestus nods slowly as he looks you straight in the eye.>$B$BYou''ve likely saved the T'
    'histlefur from themselves, at least in the short run.  If they can keep from stealing obje'
    'cts of power that don''t belong to them, that is.$B$BI understand that the night elves are '
    'having problems with the other furbolg tribe to the south. That''s something that Raene is '
    'going to want to speak to you about.$B$BHowever, there are more immediate concerns that I '
    'would ask for your help with.', 0),
(13875, 0, 0, 0, 0, 0, 0, 0, 0,
    '<Recognizing at once the nature of the gift, Draaka begins to weep.>$b$bOh, $n. Thank you '
    'for this gift! It means more than you could know.$b$bHe hasn''t forgotten...', 0),
(13877, 1, 1, 0, 0, 0, 0, 0, 0,
    'My brother must have sent you. He wouldn''t have done so unless you are capable of doing wh'
    'at must be done.$B$BFor all of our sakes I hope that he''s right.$B$BThe elementals here ar'
    'e now my allies. You must do as they ask if we are to prevent the destruction of the rest '
    'of Ashenvale.', 0),
(13880, 34, 0, 0, 0, 0, 0, 0, 0,
    'Well done, $r. Lord Magmathar''s fire is now trapped, restrained within the earth once more'
    '.', 0),
(13883, 396, 0, 0, 0, 0, 0, 0, 0,
    'Good work, $r.$b$bI''ll show them how an armored ship should be built!', 0),
(13884, 34, 0, 0, 0, 0, 0, 0, 0,
    'You acquitted yourself well in battle on the field. However, I''m afraid that Lord Magmatha'
    'r has taken notice of you and the destruction that you''ve wreaked upon his minions.$B$BYou'
    ' will have to deal with him or he is sure to burn you alive, $N.', 0),
(13886, 1, 2, 0, 0, 0, 0, 0, 0,
    'It is done. The power of fire is subdued and the four elements are returned to harmony.$B$'
    'BYou have saved the rest of Ashenvale through your brave and selfless actions, $n. You hav'
    'e our eternal thanks.', 0),
(13890, 396, 0, 0, 0, 0, 0, 0, 0,
    'Nice work, $r!$b$bNo more ships will run aground, thanks to you.', 0),
(13901, 396, 0, 0, 0, 0, 0, 0, 0,
    'Excellent!$b$bLet the naga retreat back into the seas where they belong!', 0),
(13913, 1, 1, 0, 0, 0, 0, 0, 0,
    'Thank you, $n. Grim news you bring of the rest of the gnome team, but at least you managed'
    ' to save a few. For that I am grateful.', 0),
(13920, 396, 0, 0, 0, 0, 0, 0, 0,
    'These venison should make our soldiers'' spirits rise for the coming battles. Here''s someth'
    'ing for your troubles.', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (13921, 13922, 13923, 13928, 13935, 13936, 13942, 13943, 13944, 13947, 13958, 13962, 13964, 13965, 13974, 13976, 13977, 13979, 13980, 13981, 13983, 14117, 14118, 14129, 14130, 14131, 14132, 14155, 14161, 14162, 14165, 14190, 14192, 14197, 14201, 14226, 14230, 14249, 14250, 14258);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(13921, 1, 0, 0, 0, 1000, 0, 0, 0,
    '<The satyr sneers, but when he realizes you are not here to chastise him, he changes his e'
    'xpression.>$B$BFinally, my redemption is at hand. I have waited long for this day and I th'
    'ink I know how to help you in turn.', 0),
(13922, 1, 0, 0, 0, 0, 0, 0, 0,
    'You have all of the moonstones that are needed. And yet, it is said that a sacrifice of li'
    'fe is the only way to ensure the saving of another.$B$BI will ensure that no matter what, '
    'the moonstones will cure Relara.', 0),
(13923, 396, 0, 0, 0, 0, 0, 0, 0,
    'You come here as a child, $r.$b$bYou shall leave here a battle-hardened $c of the Horde!$b'
    '$bThat, or a corpse....', 0),
(13928, 1, 0, 0, 0, 0, 0, 0, 0,
    'Thank you, $c. We have our hands full defending the retreat, but when I can catch my breat'
    'h, I''ll see to it that these sisters are returned to life, the Goddess willing.$B$BYou''ve '
    'demonstrated your prowess... we can use your help.', 0),
(13935, 66, 15, 0, 0, 0, 0, 0, 0,
    'A brutal display, but one fitting for the enemies of Ashenvale. The Horde dares to think t'
    'hat they can take our beloved forest away from us.$B$BThey are fatally mistaken!$B$BYou ha'
    've saved Raynewood from destruction, $n. Surely we can find a reward suitable for our cham'
    'pion?', 0),
(13936, 396, 0, 0, 0, 0, 0, 0, 0,
    'Let me tell ya somethin'' $c!$b$bThe bossman simply doesn''t appreciate the art and craftsma'
    'nship that goes into making fine explosives.', 0),
(13942, 5, 0, 0, 0, 0, 0, 0, 0,
    'This is PERFECT!$b$bOh, just wait ''til you see what I can do with this....', 0),
(13943, 0, 0, 0, 0, 0, 0, 0, 0,
    'Well done, $r. But there is much that remains to be done here.', 0),
(13944, 4, 0, 0, 0, 0, 0, 0, 0,
    'So, Tweedle found a way to get those explosives working, eh?$B$BIt''s about time...', 0),
(13947, 5, 0, 0, 0, 0, 0, 0, 0,
    'Your deeds today shall live long in the Horde''s glorious history.$b$bYour efforts have dea'
    'lt a devastating blow to the enemy!', 0),
(13958, 4, 0, 0, 0, 0, 0, 0, 0,
    '<Thagg listens intently as you recount your assault on Astranaar.>$b$bThis is good news in'
    'deed, $r. But right now, we need more than just good news here.$b$bThese triage kits will '
    'be put to good use!', 0),
(13962, 2, 0, 0, 0, 0, 0, 0, 0,
    'Very well, $n.$b$bYou have succeeded where I could not. You have earned my respect.', 0),
(13964, 1, 0, 0, 0, 0, 0, 0, 0,
    'Good to finally meet you, $n. I''ve heard all about what you''ve been up to and let me just '
    'say that I''m impressed!$B$BThink you can lend us your expertise?', 0),
(13965, 6, 0, 0, 0, 0, 0, 0, 0,
    'You say that Faldreas sent you?  Good man.$B$BAs it happens, we could use your help.', 0),
(13974, 4, 0, 0, 0, 0, 0, 0, 0,
    'Well, look at this! Little Tweedle has really come through this time. This stuff blew up A'
    'stranaar, you say?$B$BAs you can see, we don''t need any help taking over Silverwind Refuge'
    ', but Tweedle''s ideas are as small as his hands.$B$BIf this stuff''s really as good as you '
    'say, there''s no limit to what we might do....', 0),
(13976, 6, 0, 0, 0, 0, 0, 0, 0,
    '$C, you must be wary! Kaliva, the foul demoness who has chained us is nearby!', 0),
(13977, 396, 0, 0, 0, 0, 0, 0, 0,
    '<Jinx examines the powder carefully for a moment.>$b$bHmmm.$b$bIt''ll take a little time. B'
    'ut yes, we can put this into a bomb....', 0),
(13979, 273, 0, 0, 0, 0, 0, 0, 0,
    'That''s better. Without him, their technicians are sure to fall back to their normal lazine'
    'ss, which should result in fewer bombs and more accidents.', 0),
(13980, 396, 5, 0, 0, 0, 1000, 0, 0,
    'Nice work, friend.$b$bYour skills have bought us the time we needed to prepare the bomb. I'
    't''s almost complete!', 0),
(13981, 5, 274, 0, 0, 0, 0, 0, 0,
    'They what? IT''S HOW BIG?!!!$B$BI have a very bad feeling about this, $n.', 0),
(13983, 396, 0, 0, 0, 0, 0, 0, 0,
    'This looks right, $c.$b$bI should have your shredder put together in no time.', 0),
(14117, 273, 1, 0, 0, 0, 0, 0, 0,
    'Excellent. As their scouts fail to report in, Talrendis will feel the terror they''ve tried'
    ' in vain to inflict on us.', 0),
(14118, 21, 1, 0, 0, 0, 0, 0, 0,
    'Meat - and lots of it! Well done. This will keep bellies full as we build our arsenal.', 0),
(14129, 0, 0, 0, 0, 0, 0, 0, 0,
    '<Labor Captain Grabbit''s voice crackles over the radio.>$B$BHey $N! Are you reading this?$'
    'B$BPiloting that sucker is easy. Push the pedals for your pedal controls and, ah, move the'
    ' levers for your lever controls. Got it?', 0),
(14130, 5, 0, 0, 0, 0, 0, 0, 0,
    'Hello there! A new friend! So glad to meet you. My name is Ergll. The g is silent.', 0),
(14131, 1, 0, 0, 0, 0, 0, 0, 0,
    'Beautiful beans! They smell absolutely delicious, don''t they?', 0),
(14132, 6, 0, 0, 0, 0, 0, 0, 0,
    'Too mean? Naw, not too mean. They deserved it.$B$BI don''t gum up their plants. Not ever.', 0),
(14155, 4, 1, 0, 0, 0, 0, 0, 0,
    'You did it, $N! The invaders have pulled back. And they told me I was crazy for installing'
    ' a grenade launcher on a woodchipper...$B$BGreat work with the shredder. With an impressiv'
    'e showing like that right here on the Warchief''s doorstep, the Horde can''t doubt what gobl'
    'in technology can do for them. I owe you a big thanks!', 0),
(14161, 21, 0, 0, 0, 0, 0, 0, 0,
    'Good, good. One less nuisance to worry about.', 0),
(14162, 5, 0, 0, 0, 0, 0, 0, 0,
    'You''re here to help? Excellent! Here, sign this indemnity waiver. And here, this noncompet'
    'e clause. Let''s get you started!', 0),
(14165, 1, 432, 5, 0, 0, 0, 0, 0,
    'Well well, let''s take a look at what we got here...$B$B<Horzak examines the shattered rema'
    'ins of the poor petrified miner.>$B$BBah! Crumbly! Useless. Wouldn''t even make a good coun'
    'tertop. My miners may be mediocre workers, but they make lousy bricks.$B$B<Sigh>. Well, I '
    'suppose we should re-fleshify these guys so I can get some return on my investment.', 0),
(14190, 0, 0, 0, 0, 0, 0, 0, 0,
    '<Zignibble''s voice squawks over the speakers.>$B$BIs that you, $N? Still alive? You aren''t'
    ' trashing my explosive stockpiles are you?$B$BHmmm... you say you found a clear crystal pe'
    'ndant. That makes sense. A perfect prism would refract the gaze of the basilisk. Maybe we '
    'can use this to our advantage. Time to drop some science!', 0),
(14192, 0, 0, 0, 0, 0, 0, 0, 0,
    '<You pop out the lens assembly and slide the crystal into place. The weapon hums ominously'
    '.>', 0),
(14197, 4, 1, 0, 0, 0, 0, 0, 0,
    'Well done! When it comes to iron, always pick quantity over quality.', 0),
(14201, 273, 0, 0, 0, 0, 0, 0, 0,
    '<Malynea furrows her brow and begins sifting through the artifacts you brought her.>$B$BSo'
    ' the spirits of the dead still haunt those old stones, hm? Well $n, as it happens, I''m cou'
    'nting on their help. Let''s see what the dead have to say...', 0),
(14226, 1, 0, 0, 0, 0, 0, 0, 0,
    '<Archmage Xylem appears to be doing some kind of dance as he turns to you.>$B$BDo not fret'
    ', and better yet, do not forget, to do not let the bug juice set or you will regret... wel'
    'l, you''ll regret the smell of your boots really! It won''t smell good today and it won''t sm'
    'ell good even more tomorrow!', 0),
(14230, 1, 0, 0, 0, 0, 0, 0, 0,
    'Peachy. Back to work then.$B$BThanks, snookums.', 0),
(14249, 5, 0, 0, 0, 0, 0, 0, 0,
    'Ha ha! Perfect! Let me toss this together really fast. The Archmage is sure to be taken in'
    ' by my style!', 0),
(14250, 1, 0, 0, 0, 0, 0, 0, 0,
    'Good work. This should keep us for another few hours before we have to go back for more.$B'
    '$BHe doesn''t seem to be the brightest of giants. I expect we''ll be able to keep doing this'
    ' for a while before he catches on.', 0),
(14258, 4, 1, 0, 0, 0, 0, 0, 0,
    'Sweet! Beautiful! Brilliant! Who loves you?$B$BWith my mortars re-supplied, I can help you'
    ' as you assault the Naga east of here. Use these markers to call in an artillery strike an'
    'ywhere on the cliffs, and I''ll splatter the whole area with fiery hurt. Oh delicious, merc'
    'iless, random destruction! I hope you''re well-armored...', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (14261, 14262, 14263, 14267, 14270, 14271, 14295, 14297, 14299, 14308, 14310, 14322, 14323, 14324, 14340, 14345, 14370, 14371, 14377, 14383, 14385, 14388, 14391, 14392, 14407, 14424, 14428, 14429, 14430, 14431, 14432, 14433, 14462, 14464, 14468, 14469, 14470, 14471, 14472, 14477);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(14261, 1, 0, 0, 0, 0, 0, 0, 0,
    'What? So you didn''t bring any of the drake pieces back? Disappointing.$B$BI knew I should '
    'have made you sign a contract before I sent you out...', 0),
(14262, 274, 1, 0, 0, 0, 0, 0, 0,
    '<Torg scans the horizon.> And still they come! They are like a plague, $n. But with streng'
    'th like yours, we will crush them. Someday.', 0),
(14263, 5, 0, 0, 0, 0, 0, 0, 0,
    'Perfect. It''s quite interesting how useful the most random things end up being to incantat'
    'ions of this sort.$B$BSo much more to learn!', 0),
(14267, 0, 0, 0, 0, 0, 0, 0, 0,
    'The stone in the center of this shrine emits a faint glow and roars with the power of the '
    'angry sea.', 0),
(14270, 0, 0, 0, 0, 0, 0, 0, 0,
    'The keystone shard slides into place and previously invisible runes suddenly erupt onto th'
    'e surface of the stone, shimmering in blue and violet hues. Your knees buckle as powerful '
    'arcane currents suddenly race into your body...', 0),
(14271, 6, 5, 0, 0, 0, 0, 0, 0,
    'An energy barrier, you say? This explains a great deal! I''ve seen firsthand how Naga leade'
    'rs have been able to turn aside the blades of some of my best warriors.$B$BNow we know the'
    ' source of their power, $n. Let''s finish this!', 0),
(14295, 4, 1, 0, 0, 0, 0, 0, 0,
    'Now THAT is how we used to handle serpents back in Durotar - we crushed them under our boo'
    'ts! You have done the Horde proud, $n. As soon as my reinforcements arrive we''ll mop up th'
    'e rest of those vermin and claim this peninsula once and for all.', 0),
(14297, 1, 0, 0, 0, 0, 0, 0, 0,
    'Thanks there, pal. Here''s your commission.$B$BIf you''ll excuse me, I''ve gotta get these sl'
    'ackers back to work.', 0),
(14299, 1, 0, 0, 0, 0, 0, 0, 0,
    'Welcome! You seem to have survived the trials relatively unscathed. Good for you, love.$B$'
    'BYou look to have come with a purpose in mind as well. A question. Your thoughts are very '
    'loud, it''s hard for me to not hear them.$B$BGo ahead then, hon. Ask away.', 0),
(14308, 0, 0, 0, 0, 0, 0, 0, 0,
    'Nice work, $n! Now, we need to decouple the reaction core matrix from the fuel sumps, or t'
    'hat whole place is gonna blow itself to Outland...', 0),
(14310, 21, 1, 0, 0, 0, 0, 0, 0,
    'Whew, the sample is secure. And it''s still steaming! Thank you, $n.$B$BAzsharite is a comp'
    'lex mystery wrapped in a velvety enigma of danger. Grapplehammer insists that we learn mor'
    'e about this strange substance.', 0),
(14322, 4, 1, 0, 0, 0, 0, 0, 0,
    'So the world is safe for science again? Excellent! Next time I''ll try heated needles or so'
    'mething.', 0),
(14323, 0, 0, 0, 0, 0, 0, 0, 0,
    'You''ve collected all of the simmering water droplets that Ergll requested. Now it''s just a'
    ' matter of summoning the "jumbo" elemental.', 0),
(14324, 1, 0, 0, 0, 0, 0, 0, 0,
    'Convenient, no? Who needs hot springs anyway. This is perfect.', 0),
(14340, 5, 0, 0, 0, 0, 0, 0, 0,
    'Well look at you, aren''t you just a marvel of modern Magery! Quite a fancy hat, I must say'
    '.$B$BApprentices. Apprentici? I do think that I might have quite a few already, but I supp'
    'ose one can never have too many appren..tici.', 0),
(14345, 1, 0, 0, 0, 0, 0, 0, 0,
    'Look buddy, I was in your shoes not a week ago. Big powerful Archmage actually takes on ap'
    'prentices! Who could pass up an opportunity like that?!$B$BSometimes, things really are ju'
    'st too good to be true.', 0),
(14370, 1, 0, 0, 0, 0, 0, 0, 0,
    'Ah, excellent. Some of these samples look fresh. I''m going to be up to my neck in this stu'
    'ff trying to solve this mystery!', 0),
(14371, 4, 0, 0, 0, 0, 0, 0, 0,
    'Phew! The stench! Well, hopefully that massive heap of carcasses smells more appetizing to'
    ' a giant.', 0),
(14377, 5, 274, 0, 0, 0, 0, 0, 0,
    'Speak slower - what are you saying? Am I hearing you right? Those formations of azsharite '
    'are actually where the giants have - oh my. Groady!! Let''s not tell Dr. Grapplehammer, he'''
    's made this stuff his life''s work.$B$BWell, at least now we know where azsharite comes fro'
    'm, and why it''s so rare. We''ve got to figure out a way to speed up, uh, "production!" ', 0),
(14383, 1, 11, 0, 0, 0, 0, 0, 0,
    'Oh - marvelous. Tell me more. And that precocious young Gadgetspring? Dead as well? Ah, wo'
    'nderful. My work here is important but at times I do miss the carnage of demolishing my en'
    'emies on a more personal level. Here, perhaps you can make use of some of my discarded equ'
    'ipment.', 0),
(14385, 1, 274, 0, 0, 0, 0, 0, 0,
    'So it was a no-go? Literally? Well, Grapplehammer won''t take no for an answer. We''ll have '
    'to try something else.$B$BMaybe I''ll have my interns smuggle this laxative into the night '
    'elf encampment. That''ll be good for a laugh, at least.', 0),
(14388, 274, 1, 0, 0, 0, 0, 0, 0,
    'So scaring him didn''t work, either? Double-nertz! I''ll have to break the news to Grappleha'
    'mmer: Azsharite''s going to remain the rarest substance on the planet. We''ll have to use it'
    ' sparingly.', 0),
(14391, 1, 0, 0, 0, 0, 0, 0, 0,
    'Great to see you again! Thank you for finding Azuregos and sending him to me.$B$BI do feel'
    ' I owe you an apology - I may have undersold how difficult it would be to accomplish the t'
    'ask I gave you. You performed quite admirably, $n.', 0),
(14392, 1, 0, 0, 0, 0, 0, 0, 0,
    'Hey there... again.$B$BLook, I gave you my hat. It was a gift. I thought you''d make some u'
    'se of it. More specifically though, I thought you''d get it the heck away from me.$B$BCan y'
    'ou imagine my surprise when Xylem comes by himself to give it back to me? "Want to be more'
    ' like my other apprentices, Sorata? Give your hat another try."  Not one of my proudest mo'
    'ments.$B$BSo what... you just tossed it aside for him to find? No. I don''t think so. You''r'
    'e going to take this hat and you''re going to like it. Really.', 0),
(14407, 1, 0, 0, 0, 0, 0, 0, 0,
    'Thank you for coming. I apologize for the discretion, but it''s extremely important that I '
    'not be seen by certain individuals.$B$BI''m in quite a bind and I''ve taken notice of some o'
    'f your recent deeds. Hear me out, help me, and I''ll see to it that you''re rewarded in kind'
    '.', 0),
(14424, 5, 0, 0, 0, 0, 0, 0, 0,
    'What is Clubnik talking about? Haunted construction equipment? Does it look like I have ti'
    'me for ghost stories?$B$BI''ve got a laboratory in the middle of a meltdown, fires burning,'
    ' animals mutated, and worst of all - projects falling behind schedule. Help!', 0),
(14428, 0, 0, 0, 0, 0, 0, 0, 0,
    'Amberwind was making use of an Arcane Construct? Hah! How delightfully inexperienced. It''s'
    ' like watching children play with firearms.$B$BLet''s take a look at that journal, $n. Hold'
    ' it up to the scrying stone... keep it still ...$B$B<A green beam of light scans across th'
    'e text of the book as you hold it against the orb.>', 0),
(14429, 0, 0, 0, 0, 0, 0, 0, 0,
    'Good work getting those runestones. To be honest, I only needed one, but the thought of so'
    ' many night elves slain for such useless baubles fills me with a dark, giddy joy.$B$BPleas'
    'e hold one of those runes up to the scrying stone to let me see. Hmmm. As I suspected, an '
    'amateur effort at best.', 0),
(14430, 11, 1, 0, 0, 0, 0, 0, 0,
    'Haha! Hah - HA! Night elf "mages" fleeing their own arcane creation. Your actions have mad'
    'e my month, $n. That''s why we blood elves don''t use arcane constructs anymore - they''ve be'
    'en outlawed for, oh, 1500 years. It''s amusing to me to watch our foes repeat the mistakes '
    'of the past. "Mages." Indeed. ', 0),
(14431, 6, 274, 0, 0, 0, 0, 0, 0,
    'I see... This definitely looks like a working draft of some sort of treaty. That''s a worst'
    '-case scenario for us, $n: Night elves coordinating attacks with entrenched furbolg allies'
    '.$B$BMy initial instinct - a full-out frontal assault - would only drive them into the arm'
    's of the Alliance. We will have to take a different approach...', 0),
(14432, 432, 1, 0, 0, 0, 0, 0, 0,
    'Ah good, that''s plenty. We''ll boil this stuff up and you can bask in the fumes for a while'
    ' - you''ll be speaking like a furbolg in no time. Our plan is beginning to take shape...', 0),
(14433, 66, 1, 0, 0, 0, 0, 0, 0,
    'Excellent work! Let me see those documents. Hmm. Now we know exactly when and where the fi'
    'nal negotiations will happen. Don''t worry if those robes don''t fit you - I''ve got it all w'
    'orked out.', 0),
(14462, 1, 0, 0, 0, 0, 0, 0, 0,
    'You''re just in time, $c. I''m about to launch a lightning-strike precision assassination. L'
    'et''s see...$B$BExplosives? Check.$BPneumatic grapplestabber? Check.$BPortable parachute? C'
    'heck.$BCrippling nerve toxin?$B$B<Sharpshiv licks one of her blades.>$B$BCheck. Let''s do t'
    'his thing.', 0),
(14464, 4, 1, 0, 0, 0, 0, 0, 0,
    'I''m impressed by the cleverness of our new goblin allies, but I''m even more impressed by y'
    'ou, $n. Look at the gaze of terror frozen onto the Captain''s face! He never saw your attac'
    'k coming. Imagine the fear this will cause in Northwatch when they see what happened to on'
    'e of their precious officers in night elf lands.$B$BWell done, $c. Our assault proceeds...'
    ' ', 0),
(14468, 6, 0, 0, 0, 0, 0, 0, 0,
    'Latest recruit, eh?$B$BI''ll make this short and sweet. We''re under contract to keep the na'
    'ga in the ruins from reaching Gallywix or his property. You handle whatever we ask of you,'
    ' and I''ll see to it that you get paid when all of your rounds are complete.$B$BWelcome to '
    'the Bilgewater Battalion.', 0),
(14469, 1, 0, 0, 0, 0, 0, 0, 0,
    'You''re a light-footed bugger, aren''t ya? Good work.$B$BHere are a few of the supplies to k'
    'eep you lively.', 0),
(14470, 1, 0, 0, 0, 0, 0, 0, 0,
    'Quick work there, recruit.$B$BShe''s a beaut, isn''t she? Assembled her myself. I''ve got spe'
    'cial plans for this baby.', 0),
(14471, 5, 0, 0, 0, 0, 0, 0, 0,
    'Can you believe they PAY us to do this?', 0),
(14472, 0, 0, 0, 0, 0, 0, 0, 0,
    'BAM! In the face! Nice shot, kid.', 0),
(14477, 4, 1, 0, 0, 0, 0, 0, 0,
    'Yes, let them burn! Let them burn through the night, so that their flaming tower will ligh'
    't the battlefield beneath us as we rain terror upon their heads.$B$BThank you, $n. Stay cl'
    'ose: the invasion is about to begin...', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (14478, 14479, 14480, 14484, 14485, 14486, 24433, 24434, 24435, 24449, 24452, 24453, 24455, 24458, 24467, 24497, 24686, 24687, 24689, 24690, 24691, 24692, 24693, 24694, 24695, 24697, 24698, 24699, 24700, 24701, 24703, 24704, 24705, 24706, 24707, 24708, 24709, 24714, 24715, 24717);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(14478, 1, 0, 0, 0, 0, 0, 0, 0,
    'Welcome back to duty soldier. Good to have you back.', 0),
(14479, 6, 0, 0, 0, 0, 0, 0, 0,
    'Bumpy ride?', 0),
(14480, 1, 0, 0, 0, 0, 0, 0, 0,
    'Your name''s getting around... nearly Gob Squad status some would say. You''re a vicious one'
    '.', 0),
(14484, 1, 0, 0, 0, 0, 0, 0, 0,
    'Glad you''re on our side, soldier.', 0),
(14485, 1, 0, 0, 0, 0, 0, 0, 0,
    'The hope is that that cuts off a major source of their magic. The truth is, we don''t reall'
    'y have a clue. Who can pass up an opportunity to blow some stuff up though.', 0),
(14486, 1, 0, 0, 0, 0, 0, 0, 0,
    'Excellent. Here''s your cut.$B$BGood doing business with you.', 0),
(24433, 15, 66, 0, 0, 0, 0, 0, 0,
    'Lok''tar ogar, $n! As they discover the bodies of their comrades they will learn that no pl'
    'ace is safe from the fury of the horde, and their will to fight will crumble.', 0),
(24434, 0, 0, 0, 0, 0, 0, 0, 0,
    'Images of a great and distant tree flood your mind. Your stomach lurches as you reorient t'
    'he stone, briefly filling your senses with visions of a fiery portal, a towering mountain,'
    ' a frigid wasteland, and a terrible scar across the earth.$B$BAfter a moment, the magical '
    'energies of the stone calm, and you feel you are but a step away from Valormok. Andorel''s '
    'invasion can begin...', 0),
(24435, 1, 0, 0, 0, 0, 0, 0, 0,
    'Good clean fun.', 0),
(24449, 5, 1, 1, 0, 0, 60, 60, 0,
    'And you come with the artifact! The operation was a success then. Mergers and Acquisitions'
    ' can definitely handle themselves. This thing will fetch quite a pretty penny.$B$BAnd you '
    '- I heard you did some impressive work down there. You may well have cut-down expenses by '
    '10% single-handedly. That''s the kind of smarty businessman I want in my army!$B$BHere are '
    'your wages, as promised. And a little something extra too - I hope you like it.', 0),
(24452, 5, 0, 0, 0, 0, 0, 0, 0,
    'Hahah! Sweet deal. I''ll get the ball rolling on this. All I need now is to find a buyer an'
    'd get the go-ahead from Uncle Bedlam.$B$BHere are your wages for your work here. Excellent'
    ' work, soldier.', 0),
(24453, 5, 0, 0, 0, 0, 0, 0, 0,
    'What?! I got left out of the action completely? Are you serious?$B$BAlright, alright... no'
    ' shooting the messenger. Thanks for the news, bud. Maybe I''ll see you back at town.', 0),
(24455, 1, 0, 0, 0, 0, 0, 0, 0,
    'Nice to meet you soldier. Commander Molotov speaks highly of you.', 0),
(24458, 71, 5, 0, 0, 0, 0, 0, 0,
    'Oh! This is it! It''s the big one!$B$B<Fizzlefuse calls out to his workers.>$B$BWe''re in bu'
    'siness boys!', 0),
(24467, 1, 0, 0, 0, 0, 0, 0, 0,
    'You truly amaze me, mortal. It''s rare to meet someone so dedicated and resourceful.$B$BAzu'
    'regos and I are likely to depart Azshara and remain discrete for a while. I do hope that w'
    'e meet again someday though. Perhaps to put an end to Deathwing himself.$B$BFarewell, $n. '
    'Stay safe.', 0),
(24497, 1, 0, 0, 0, 0, 0, 0, 0,
    'It''s past time that these night elf scum be purged from Azshara. Glad to have an able body'
    ' like you to sink the point home.$B$BReady to get to work?', 0),
(24686, 2, 0, 0, 0, 0, 0, 0, 0,
    'Hmm... yes, these seeds will do nicely.  You have the gratitude of the Cenarion Circle, $N'
    '.', 0),
(24687, 1, 0, 0, 0, 0, 0, 0, 0,
    'You return victorious.  Good, good... perhaps the crater will now be a bit safer to those '
    'who travel through it.', 0),
(24689, 2, 1, 0, 0, 0, 0, 0, 0,
    'Ahh... did Garl send you?  How are his studies coming?  I find that he can be a bit slow a'
    't times, but he''s truly a force to be reckoned with when he takes the form of the bear.$b$'
    'bNow, we have more pressing matters to attend to.', 0),
(24690, 1, 0, 0, 0, 0, 0, 0, 0,
    'At last, Blazerunner is dispatched.  Thanks, $N... he was driving me batty.', 0),
(24691, 1, 1, 0, 0, 0, 0, 0, 0,
    'Brilliant!  We''re on the cusp of something big here, $N.  Here''s your share of the inevita'
    'bly huge profits.$b$bNow, on to other matters...', 0),
(24692, 0, 0, 0, 0, 0, 0, 0, 0,
    'You''ve completed a remarkable task, $N.  You are truly worthy of commendation.  Thank you,'
    ' and congratulations!', 0),
(24693, 1, 0, 0, 0, 0, 0, 0, 0,
    'Very well, if Quixxil recommended you, then I suppose you''re alright.  In all our years wo'
    'rking together, Quixxil''s never steered me wrong.', 0),
(24694, 0, 0, 0, 0, 0, 0, 0, 0,
    'I have been watching you, $N.  Your arrival was not unforeseen.$b$bIn fact, your arrival h'
    'ere has been predetermined for some time now.', 0),
(24695, 0, 0, 0, 0, 0, 0, 0, 0,
    'You have proven to be both wise and agile, young $n.  You have my blessing to take your ne'
    'wfound knowledge and spread it as you continue on your journey.', 0),
(24697, 1, 0, 0, 0, 0, 0, 0, 0,
    'Excellent work, $N.  Now we''re a bit safer from dinosaur attacks... plus I''ve got all this'
    ' fresh meat to serve to my men.', 0),
(24698, 1, 0, 0, 0, 0, 0, 0, 0,
    'Good ol'' Nolen.  How is he doing?  Hopefully better than I am...', 0),
(24699, 21, 1, 0, 0, 0, 0, 0, 0,
    'Yes, this tar is just the stuff...$B$BHey, wait a minute, my hands... I can''t seem to get '
    'them apart...$B$BMaybe this wasn''t such a good idea. Oh, but wait! Super sticky tar remove'
    'r! That''s where the real money is!', 0),
(24700, 0, 0, 0, 0, 0, 0, 0, 0,
    'Oh, there they are.  Great work, $g handsome: sweetheart;!  Here''s some gold.  You''ve earn'
    'ed it.', 0),
(24701, 275, 0, 0, 0, 0, 0, 0, 0,
    'It''s a bunch of junk, but it''s a bunch of FREE junk, and that''s all that matters to me.$b$'
    'bWell, mostly free.  Here''s your share.  Thanks!', 0),
(24703, 0, 0, 0, 0, 0, 0, 0, 0,
    'You please me, $n.  From this day forward, you are no longer a simple beggar, but a squire'
    ' loyal to Maximillian of Northshire.  Prepare yourself for our first sally, good squire, f'
    'or together we shall plunge our fists elbow-deep into what they call adventure!', 0),
(24704, 0, 0, 0, 0, 0, 0, 0, 0,
    '...and that makes 15 of them.$b$bJustice had a name today... and that name was Maximillian'
    ' of Northshire.  For Doloria!', 0),
(24705, 4, 0, 0, 0, 0, 0, 0, 0,
    'Our duty is fulfilled.  Even so, it troubles me that today''s damsels were less than gracio'
    'us... only the fair-haired one by the lake managed to show us any gratitude for our chival'
    'ry.  Perhaps tomorrow''s damsels will have thankfulness to match their beauty.$B$BNow we mu'
    'st ride.  More adventures await!', 0),
(24706, 0, 0, 0, 0, 0, 0, 0, 0,
    'Might I ask you a question?  What act have you committed to make the spirits so angry at y'
    'ou?  I''m impressed that you had the patience to sit so still while they pummeled you so vi'
    'olently.$b$bNow we may proceed.  The teeth and scales of Un''Goro''s greatest dragon await u'
    's.', 0),
(24707, 0, 0, 0, 0, 0, 0, 0, 0,
    'The day is saved!  Huzzah!  Today we learned that while armor can be replaced, valor has n'
    'o price.$b$bBecause of your key involvement in this task, I hereby graduate you from squir'
    'e to fledgling knight.  No longer do the chains of servitude bind you to me; you are free '
    'to serve other masters.$b$bGo with honor, young hero!  For chivalry, the Light, and the be'
    'auty of Doloria!', 0),
(24708, 0, 0, 0, 0, 0, 0, 0, 0,
    'What an interesting femur you''ve brought here, but why''s it all sharp and curvy?$b$b...$b$'
    'bWait a minute, that thing''s a TALON?  A dinosaur with a talon that size would''ve been... '
    'well, really big, that''s for sure.  Is this the only fossil that you found there?', 0),
(24709, 0, 0, 0, 0, 0, 0, 0, 0,
    'I knew it!  Durrin HAS been digging around here.  And he''s been excavating what could be t'
    'he archaeological find of the century!  Now I just have to find out where he''s stashing th'
    'e bones...$b$bThanks $N.  You''ve been a great help.', 0),
(24714, 0, 0, 0, 0, 0, 0, 0, 0,
    'A-Me lies motionless before you.  No power seems to be running through her components.', 0),
(24715, 0, 0, 0, 0, 0, 0, 0, 0,
    'You pour the coconut milk into what appears to be A-Me 01''s oil reservoir.  You hear the s'
    'ound of gears whirring and actuators firing.', 0),
(24717, 0, 0, 0, 0, 0, 0, 0, 0,
    'Wow, 2 of each color!  You''re certainly an overachiever, $N.  My companions and I could us'
    'e a $r like you around here.  Ever consider a career in profiteering?', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (24718, 24719, 24720, 24721, 24722, 24723, 24730, 24731, 24732, 24733, 24734, 24735, 24736, 24737, 24740, 24742, 24794, 24855, 24865, 24866, 24905, 24906, 24907, 24910, 24911, 24926, 24927, 24928, 24947, 24949, 24950, 24955, 24957, 24959, 24960, 24961, 24962, 24963, 24964, 24965);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(24718, 4, 1, 1, 0, 0, 0, 0, 0,
    'Wow, look at this one!  Not just the color, but the size of it... you could cover a tauren'
    ' with this.$b$bHere you go, $n.  You''ve earned this.  Stick around, I''m sure we can find s'
    'omething else for you to do.', 0),
(24719, 1, 0, 0, 0, 0, 0, 0, 0,
    'My mentor says that sometimes you have to take away from nature before you can give back. '
    ' These raptors... I feel that they died for good cause.$b$bThank you, $N.', 0),
(24720, 4, 0, 0, 0, 0, 0, 0, 0,
    'Now I will continue my experiments! Thank you, $N.', 0),
(24721, 1, 0, 0, 0, 0, 0, 0, 0,
    'You were right to bring this pylon to my attention, $N.  This is just the sort of thing I'''
    've been studying.', 0),
(24722, 1, 0, 0, 0, 0, 0, 0, 0,
    'You think this may be related to the attacks on Marshal''s Refuge, $N?', 0),
(24723, 1, 0, 0, 0, 0, 0, 0, 0,
    'A pylon in the west?  And a relationship between titans and dinosaurs?  This is a lot to t'
    'ake in, $N.', 0),
(24730, 1, 0, 0, 0, 0, 0, 0, 0,
    'Excellent, these should do the trick.  And now, if you''ll permit me, in case anyone''s list'
    'ening...$B$BTHANKS FOR DIGGING ALL OF THESE BONES OUT OF THE GROUND FOR US AND NOT HURTING'
    ' THE NATIVE BEASTS IN ANY WAY.$B$BWhether you really did or didn''t, I don''t want to know. '
    ' Let''s keep it that way, shall we?  Here - maybe this will keep your lips shut on the whol'
    'e thing.  Anything to get out of here alive, I say!', 0),
(24731, 0, 0, 0, 0, 0, 0, 0, 0,
    'This will do nicely, $N. It seems Lar''korwi eats well these days. Although, I wonder where'
    ' he found a threshadon in this area. Odd.$B$BRegardless, I will hold onto this until you a'
    're ready for your confrontation with the beast. Do not worry for my safety--I am sure you'''
    've angered Lar''korwi enough that he will not kill me until after he''s tasted your flesh.', 0),
(24732, 0, 0, 0, 0, 0, 0, 0, 0,
    'Ah, fine specimens, $N. The two pieces you''ve found should be perfect for baiting Lar''korw'
    'i into the open. I cannot wait to see the outcome of your fight with the monster. He is a '
    'massive thing with claws as sharp as the finest blades. You will look into his eyes and yo'
    'u will know death.', 0),
(24733, 0, 0, 0, 0, 0, 0, 0, 0,
    'The Earth Mother be praised! You''ve done it! Fair play to you, $N. You have proven to be a'
    ' great hunter in your own right. Your spirit is strong. Your bravery unmatched. And your s'
    'trength has been fortified. I bow down to your skills.$B$BOnly the greatest of my ancestor'
    's could have accomplished something so incredible. Congratulations.', 0),
(24734, 0, 0, 0, 0, 0, 0, 0, 0,
    'You find what appears to be Ringo''s belongings.  If he left these here, he can''t have gone'
    ' far away.  Maybe you should look for him.', 0),
(24735, 1, 4, 0, 0, 0, 0, 0, 0,
    'Ringo''s not in the best shape, $N, but I am glad to have him back in one piece!$B$BThank y'
    'ou for finding him.', 0),
(24736, 1, 0, 0, 0, 0, 0, 0, 0,
    'Yes, these scales are perfect. I should be able to get this flyer off the ground with thes'
    'e scales for sure!$B$BThanks!', 0),
(24737, 1, 0, 0, 0, 0, 0, 0, 0,
    'Yeah, this tar is pretty sticky, I guess.  I mean, it''s sticky, but it''s not "make fistful'
    's of money" sticky.  I guess I''ll have to keep thinking.', 0),
(24740, 4, 1, 0, 0, 0, 0, 0, 0,
    'I hope that did the trick.  I''ll take the ash... this may come in handy sometime down the '
    'line.', 0),
(24742, 4, 0, 0, 0, 0, 0, 0, 0,
    'These results are astounding!  My boss will be pleased.  Thank you, kind $r!', 0),
(24794, 1, 0, 0, 0, 0, 0, 0, 0,
    'What?  Krakle sent you?', 0),
(24855, 0, 0, 0, 0, 0, 0, 0, 0,
    'The scent of bloodpetal pollen hangs about your head, $c.  This is good.$b$bYou''ve earned '
    'your reward.', 0),
(24865, 14, 22, 1, 0, 0, 0, 0, 0,
    'Oh... wow... it''s some really old food.  Hey Hol''anyee, take a look at this!  This $r brou'
    'ght us those old rations that we abandoned!$b$bNo, not from Marshal''s Refuge... from the o'
    'ld base camp!$b$b<Williden turns back toward you.>$b$bI''m not sure I want to peek inside. '
    ' I''ll just give it to Nolen, I guess... he''ll know what to do with it.', 0),
(24866, 4, 1, 1, 0, 0, 0, 0, 0,
    'Well I''ll be... that''s Shizzle''s old portable dinomometer!  Where did you find this?$b$bI'''
    'm surprised it''s still functional, even after all these years.  I''ll have it delivered to '
    'Shizzle promptly.', 0),
(24905, 0, 0, 0, 0, 0, 0, 0, 0,
    'I''ve got a great one for you this time, $n. We''re gonna initiate these ogres into the Hord'
    'e...working directly under us.', 0),
(24906, 1, 0, 0, 0, 0, 0, 0, 0,
    'Hmm, mostly usable. This is good stuff. I''ve already got buyers lined up, of course.$B$BHe'
    're''s your advance for the rest of the work you''re gonna do for me and the Bilgewater Carte'
    'l...partner.', 0),
(24907, 0, 0, 0, 0, 0, 0, 0, 0,
    'Property values have already gone up since you left. People like seafront views that don''t'
    ' include briny, gnarled giants stomping around.$B$BHere''s your cut, $n.', 0),
(24910, 4, 0, 0, 0, 0, 0, 0, 0,
    'Isn''t it nice when you can do a good deed, and see enormous future financial gains from it'
    '? It warms my little goblin heart. And my big goblin wallet.$B$BYou did great, kid. Gadget'
    'zan''s gonna be ours soon. Here''s a little token of my appreciation.', 0),
(24911, 1, 1, 0, 0, 0, 500, 0, 0,
    'Hey Hol''anyee, look at the getup on this one!$b$b<Williden turns to face you.>$b$bAhem.  O'
    'ur recruiter sent you?  Good.  Let''s start out with a bit of honesty: Un''Goro isn''t the pe'
    'rfect nirvana that you may have been promised.  You''ve probably figured that out on the wa'
    'y over here, though.$b$bShall we get to work?', 0),
(24926, 1, 0, 0, 0, 0, 0, 0, 0,
    'She decided to stay?  Fascinating... I''ll have to look over this data and find out why.$B$'
    'BThank you again, $N. I really appreciate it.', 0),
(24927, 0, 0, 0, 0, 0, 0, 0, 0,
    'I''m pleased to report that our brand recognition in this area has skyrocketed now that you'
    '''ve killed most of the people who didn''t want us here.', 0),
(24928, 21, 0, 0, 0, 0, 0, 0, 0,
    'Wonderful job. Have you ever thought about becoming a full-time arsonist? I know a few peo'
    'ple, it''s a nice gig.$B$BWell, we''ll chit-chat about that one later. More to do here!', 0),
(24947, 0, 0, 0, 0, 0, 0, 0, 0,
    'Good thing you''re here! I''m gonna need a lot of help if we want to beat these gnomes to th'
    'e punch.', 0),
(24949, 1, 0, 0, 0, 0, 0, 0, 0,
    'Beautiful! And to think these idiots were just sitting on it.$B$BHere''s a bit up front, we'
    '''ll talk about profit-sharing bonuses later.', 0),
(24950, 0, 0, 0, 0, 0, 0, 0, 0,
    'Sea giants? You think he was training them towards Gadgetzan on purpose?$B$BWhatever, he''s'
    ' splitsville now. And Gadgetzan owes us big time! I can''t wait to see the look on Marin''s '
    'face.$B$BHere''s your cut, babe. You''re moving up in the world.', 0),
(24955, 1, 0, 0, 0, 0, 0, 0, 0,
    'Wow, nice work! I''m amazed you even got them to hold a pen without eating it.$B$BYou can u'
    'h, just throw the suit over there. Away from me. In the fire.', 0),
(24957, 21, 0, 0, 0, 0, 0, 0, 0,
    'Ugh! This entire camp is like a sampler course of awful smells.$B$BLet''s not handle these '
    'things any longer than we have to.', 0),
(24959, 0, 0, 0, 0, 0, 0, 0, 0,
    'Hello there.  You must be... $N?', 0),
(24960, 396, 0, 0, 0, 0, 0, 0, 0,
    'You''ve done well, $c.  As you can see, not all of us have resigned to our fates.  I''m glad'
    ' to see that you''re at least willing to work.$b$bValdred will be a valuable asset to the F'
    'orsaken.  As for the other two... there is not much we can do.  We cannot force them to jo'
    'in us.', 0),
(24961, 6, 0, 0, 0, 0, 0, 0, 0,
    'You say she ran away?  What a shame.$b$bVery well.  As long as she''s maintained her free w'
    'ill, there''s still hope.', 0),
(24962, 1, 1, 0, 0, 0, 0, 0, 0,
    'I will be here to train you as you grow in experience... find me as often as you like. I c'
    'harge a minimal fee, but you''ll find everything I can teach you to be worthwhile.$B$BGo no'
    'w and test your skill. Many more things will become known to you as you gain experience, s'
    'ome of which I am unable to discuss with you here. Just know that Sylvanas will need hunte'
    'rs with your type of cunning in the future.$b$bYou will be the backbone of our salvation. '
    'Do not forget it.', 0),
(24963, 0, 0, 0, 0, 0, 0, 0, 0,
    'Good job, you''ve taught half the ogres here to fear and respect anything vaguely $r-shaped'
    '.$B$BIt''s amazing what a little reward will do to keep people under your thumb, isn''t it? '
    'Here''s your payment, by the way.$B$B...what''s with that look?', 0),
(24964, 1, 1, 0, 0, 0, 0, 0, 0,
    'You seem to be somewhat of a natural, $n.  This is good.  I can''t teach you everything mys'
    'elf.$b$bGo, practice what we''ve discussed today.  Return when you''re stronger, and we''ll c'
    'over some more tricks and abilities.', 0),
(24965, 1, 1, 0, 0, 0, 0, 0, 0,
    'I''ve got to admit, the spell I just taught you probably won''t increase your intellect seve'
    'ralfold.  That was a lie to get you to buy my services.  But it will still be a helpful sp'
    'ell for you and your allies.$b$bNo hard feelings!', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (24966, 24967, 24968, 24969, 24970, 24971, 24972, 24973, 24974, 24975, 24976, 24977, 24978, 24979, 24980, 24981, 24982, 24983, 24988, 24989, 24990, 24991, 24992, 24994, 24995, 24996, 24997, 24998, 24999, 25001, 25003, 25004, 25005, 25006, 25007, 25009, 25011, 25012, 25013, 25014);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(24966, 1, 1, 0, 0, 0, 0, 0, 0,
    'You''re a good student, $n.  You''ll go far.  If you ever need any further training, return '
    'to me and I''ll happily oblige.', 0),
(24967, 1, 1, 0, 0, 0, 0, 0, 0,
    'Trust me, this''ll be worth the money.  And hey - if you need any more training, stop by an'
    'y time.', 0),
(24968, 1, 1, 0, 0, 0, 0, 0, 0,
    'Congratulations... you''re one step closer to being a master of the dark arts.  Go practice'
    ' a bit, and return when you''re stronger.  I''ll have more to teach you then.', 0),
(24969, 1, 1, 0, 0, 0, 0, 0, 0,
    'You have the makings of a great warrior, $n.  Go, practice what we''ve discussed, and retur'
    'n when you are stronger.  Then I may have more to teach you.', 0),
(24970, 66, 1, 0, 0, 0, 0, 0, 0,
    '$N.  You made it.$b$bYou see those tents up there?  That''s where we''re headed.  The battle'
    '''s probably already started.', 0),
(24971, 0, 0, 0, 0, 0, 0, 0, 0,
    'Being born again under the power of a val''kyr is a strenuous process.  Many don''t survive '
    'the shock, turning into zombies or ghouls.$b$bOthers retain just enough humanity to seem n'
    'ormal on the outside... but they''re sick inside.  We should have slain those rotbrains the'
    ' day they were raised.$b$bAs for you... you''re a strong $c, $n.  I knew you''d do well.  Yo'
    'u''ll be headed out of Deathknell soon.', 0),
(24972, 0, 0, 0, 0, 0, 0, 0, 0,
    'Yes, this is very good. You''ve done well in obtaining this information, $n. Hmm... names o'
    'f the Scarlet Crusade officers in the Tirisfal Glades...$b$bImagine the blow we could deal'
    ' to the morale of those bloody zealots if we were to kill their leaders in one swift strik'
    'e.  I will pass this information forward.', 0),
(24973, 1, 1, 0, 0, 0, 0, 0, 0,
    'Well, it''s a start.  It''ll take a few weeks or months to fully clean out the infestation. '
    ' After that, we''ll have to get down there with some torches to burn away the webbing.$b$bY'
    'ou''ve done your duty well, $n.', 0),
(24974, 4, 0, 0, 0, 0, 0, 0, 0,
    'Oh, look at him!  Isn''t he the most adorable thing you''ve ever seen?  Thank you, $n.  I fe'
    'el more energetic already.', 0),
(24975, 1, 0, 0, 0, 0, 0, 0, 0,
    'You have performed your bidding well, young $c.  You are proving yourself to be quite an a'
    'sset to the Dark Lady''s army.', 0),
(24976, 1, 0, 0, 0, 0, 0, 0, 0,
    'Excellent work, $N.  Now comes the fun part.', 0),
(24977, 0, 0, 0, 0, 0, 0, 0, 0,
    'By the Light!  Finally some food!  Sweet, sweet pumpkin....', 0),
(24978, 396, 0, 0, 0, 0, 0, 0, 0,
    'You''ve the makings of a mighty $c, $r.  I heard the cries of those humans from all the way'
    ' over here.  Perhaps soon we will be rid of this human blight.', 0),
(24979, 1, 0, 0, 0, 0, 0, 0, 0,
    'The Scarlet Crusade takes no prisoners.  That they would do so with this young woman... cu'
    'rious.$b$bThe powers that you describe are even more curious.  She passed through the bars'
    ' of her prison and killed her captor?  Why hadn''t she done that in the first place?', 0),
(24980, 1, 0, 0, 0, 0, 0, 0, 0,
    'Most excellent, $c.  Your skill in the art of combat is undeniable.', 0),
(24981, 1, 0, 0, 0, 0, 0, 0, 0,
    'It sounds like we''ll have to keep our eyes out for this Voss character.  I don''t expect an'
    'y Forsaken to receive a reward if we capture her... I''m just worried she''ll eventually tur'
    'n against us.', 0),
(24982, 0, 0, 0, 0, 0, 0, 0, 0,
    'Yes, I''m Brill''s local magistrate, reporting directly to the Dark Lady.  Impress me, and y'
    'ou may end up meeting the Banshee Queen herself.  Now, onto your first task...', 0),
(24983, 1, 0, 0, 0, 0, 0, 0, 0,
    'Magistrate Sevren wants a report?  Very well: the defenders at The Bulwark are holding the'
    ' majority of the Scourge at bay, but some do slip through on occasion.$B$BWe have seen spo'
    'radic Scourge activity east of this station, with a concentration around the Balnir Farmst'
    'ead.', 0),
(24988, 1, 0, 0, 0, 0, 0, 0, 0,
    'I appreciate your efforts, $N.  May Sylvanas recognize your bravery one day. . . .', 0),
(24989, 0, 0, 0, 0, 0, 0, 0, 0,
    'It is troubling to hear of the Scourge slipping past the Bulwark.  Even now, they are ceas'
    'eless in their assaults.$B$BBut we will not give in.  The Lich King is dead; we will not b'
    'e taken again!', 0),
(24990, 1, 0, 0, 0, 0, 0, 0, 0,
    'You have done well, $N and I thank you for your efforts.', 0),
(24991, 1, 0, 0, 0, 0, 0, 0, 0,
    'Holland?  He''s an amateur.  You don''t need a fancy two-story apothecarium to make plague..'
    '. you need love.  And maybe some good assistants.$b$bLet me show you how plague is REALLY '
    'made.', 0),
(24992, 0, 0, 0, 0, 0, 0, 0, 0,
    'Hmm... yes, that makes sense.  Since the worgen have come streaming out of Gilneas, I knew'
    ' it would only be a matter of time before they arrived here in Tirisfal.', 0),
(24994, 1, 2, 0, 0, 0, 0, 0, 0,
    'Ah, my doom weed. Excellent!$B$B<Apothecary Jerrod rubs his hands together greedily.>$B$BT'
    'hese will come in quite handy. You''ve done me, uh, the Lady, a fine service today, $N. As '
    'promised, here is the reward that you deserve.', 0),
(24995, 21, 0, 0, 0, 0, 0, 0, 0,
    'The scales are perfect, $N. Exactly what I needed for this concoction.', 0),
(24996, 1, 0, 0, 0, 0, 0, 0, 0,
    'Ah, a drink at last.  What matter of ale is this?  I''m sure it''s no Rhapsody Malt but I''ll'
    ' take anything to wet the old whistle at this point.', 0),
(24997, 1, 0, 0, 0, 0, 0, 0, 0,
    'Expertly done, $N.  The Scourge are mistaken if they think they can use those corpses agai'
    'nst us, and the fluid you gathered from the Rot Hide slaves will be studied by my master. '
    ' It may have secrets we can use against them.', 0),
(24998, 66, 0, 0, 0, 0, 0, 0, 0,
    'Excellent work!  Now if only I can convince Jerrod to let us move our operation into that '
    'shack...', 0),
(24999, 0, 0, 0, 0, 0, 0, 0, 0,
    'Did they run from you, $N?  Good.  This is better than killing them... if they live to tel'
    'l the tale, then future generations of murlocs will learn to fear us.', 0),
(25001, 0, 0, 0, 0, 0, 0, 0, 0,
    'And that''s a wrap! Nothing left here for us but sand. Good job, babe.$B$BWell, maybe I sho'
    'uldn''t be so hasty. Did you find anything in that ogre den?', 0),
(25003, 0, 0, 0, 0, 0, 0, 0, 0,
    'Your actions struck a telling blow against the Scourge.  And your victory will not go unno'
    'ticed - not by the Forsaken, nor by our enemies.$B$BContinue the struggle as we all do, $N'
    ', and one day the Forsaken will have the dominion over Azeroth that they are owed!', 0),
(25004, 0, 0, 0, 0, 0, 0, 0, 0,
    'Your efforts are appreciated, $N.  I will not thank you for doing what is necessary, but I'
    ' will remember your name.', 0),
(25005, 396, 0, 0, 0, 0, 0, 0, 0,
    'Devlin Agamand?  Is that him you carry in your sack there?  Ha!$b$bYes, I know what Colema'
    'n wants to try, and I want to try it too.  I hope you''re prepared, $N.', 0),
(25006, 1, 1, 0, 0, 0, 0, 0, 0,
    'Ah, how unfortunate.  Perhaps the Scourge''s dominion over Devlin''s mind remained too stron'
    'g.  Or perhaps our methods are simply not strong enough.  It''s also possible that Devlin w'
    'as too simple-minded to comprehend what we were asking him.', 0),
(25007, 274, 0, 0, 0, 0, 0, 0, 0,
    '<The High Executor sizes you up.>$b$bNot much of a $c, are you?  Well, you will be when I'''
    'm done with you.', 0),
(25009, 1, 0, 0, 0, 0, 0, 0, 0,
    'Your actions will slow down the Scarlet Crusade''s advancement in Tirisfal quite a bit... h'
    'opefully for good.  But other threats loom.', 0),
(25011, 1, 0, 0, 0, 0, 0, 0, 0,
    'Sure, I''ll give you a ride.  If High Executor Derrington asks for it, then technically I h'
    'ave to.', 0),
(25012, 1, 1, 0, 0, 0, 0, 0, 0,
    'Welcome back, $N.  I''ve heard stories from the east.  Who would have thought that a young '
    '$r $c like you would have been the one to wipe out the last whimpering remnants of the Sca'
    'rlet Crusade?', 0),
(25013, 21, 0, 0, 0, 0, 0, 0, 0,
    'Ah, this venom will do perfectly, $N.  Everything else has been added to my concoction and'
    ' boiled down.  Thank you, $c!', 0),
(25014, 0, 0, 0, 0, 0, 0, 0, 0,
    'You found that in the ogre den? That''s...$B$B...nothing to get excited about, I''m sure! I'''
    'm sure it''s just...a perfectly benign trinket...that I''m going to give you precisely detai'
    'led instructions on exactly how to handle.$B$B<Megs drops her voice to a whisper.>$B$BKeep'
    ' your voice down and don''t wave that thing around.', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (25017, 25018, 25019, 25020, 25029, 25031, 25038, 25046, 25056, 25060, 25062, 25063, 25065, 25067, 25068, 25069, 25070, 25089, 25090, 25094, 25095, 25103, 25107, 25223, 25224, 25233, 25234, 25255, 25268, 25269, 25270, 25271, 25272, 25273, 25274, 25276, 25277, 25278, 25279, 25280);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(25017, 0, 0, 0, 0, 0, 0, 0, 0,
    'Thank you, $c. We would be hard pressed to face such enemies without your assistance.', 0),
(25018, 0, 0, 0, 0, 0, 0, 0, 0,
    'Of all the...you found this in an ogre den? Unthinkable. I''m amazed they didn''t try to sma'
    'sh it to pieces.$B$BWith any luck, $c, we''ll be able to obtain even more fascinating antiq'
    'uities here...if you''re willing to help.', 0),
(25019, 0, 0, 0, 0, 0, 0, 0, 0,
    'Excellent. The less interference from the Alliance, the better.', 0),
(25020, 0, 0, 0, 0, 0, 0, 0, 0,
    'Thank you, $n. With that dealt with, we can focus our attentions fully on exploring the ga'
    'teway.', 0),
(25029, 396, 396, 0, 0, 0, 0, 0, 0,
    'Revenge has a sweet taste, don''t you think?  When you destroyed the Agamands, did you catc'
    'h any hint of free will within them?  I hope so.  I hope they knew fear before they were s'
    'mashed into oblivion.$B$BIt is a foolish hope, I know.  But it is a hope I foster nonethel'
    'ess.', 0),
(25031, 396, 0, 0, 0, 0, 0, 0, 0,
    'Argh!  Get back!  Oh, you''re not Scourge, are you?$b$bThank the Banshee Queen that you''re '
    'here.  I''ve greatly underestimated how bad it''s gotten up here.', 0),
(25038, 6, 5, 1, 0, 0, 0, 0, 0,
    'What''s this? Gloom weed?! I''ve no need for gloom weed! That mindless mass of flesh is out '
    'there picking daisies and convincing the Lady knows how many dupes like you into doing the'
    ' same. No offense.$b$bWe''ll deal with the gloom weed later.  For now, we''ve got other matt'
    'ers to discuss.', 0),
(25046, 1, 0, 0, 0, 0, 0, 0, 0,
    'From birth to grave to undeath, we all have our own path to follow.  Some are easier than '
    'others.  It sounds like this Voss girl has had a rough path so far.$b$bHopefully she ultim'
    'ately chooses to join us and follow the Dark Lady.  With power like hers, we could do incr'
    'edible things.$b$bBy the way, $N... excellent work out there.  If you''re ever ready and wi'
    'lling, I may have some more work for you in the Plaguelands.', 0),
(25056, 21, 0, 0, 0, 0, 0, 0, 0,
    'Dithers, you''ve done it again!  These are perfect.', 0),
(25060, 0, 0, 0, 0, 0, 0, 0, 0,
    'Your reports of their behavior are truly disturbing...but also slightly amusing.$B$BIf onl'
    'y that Dreadshredder wench had escaped on these vessels instead...', 0),
(25062, 1, 0, 0, 0, 0, 0, 0, 0,
    '<Kelsey takes the journal and gingerly flips through it.>$B$BI''m trying not to laugh. This'
    ' is classic. They have no idea they''re even on Kalimdor!$B$BThese later pages though...som'
    'ething more significant may be occuring here.', 0),
(25063, 0, 0, 0, 0, 0, 0, 0, 0,
    'Well, gosh, this day just keeps getting better and better! I may actually smile.$B$BWhen y'
    'ou''re not looking. You''ve seen enough of that already.', 0),
(25065, 66, 0, 0, 0, 0, 0, 0, 0,
    'Well done, $n. The contents of this chest are sure to advance Gnomeregan''s knowledge base '
    'significantly. I believe you''ve earned a reward.', 0),
(25067, 0, 0, 0, 0, 0, 0, 0, 0,
    'An impressive start. Be prepared for more.', 0),
(25068, 1, 0, 0, 0, 0, 0, 0, 0,
    'Marvelous. To think the shapers of our world crafted these...', 0),
(25069, 1, 0, 0, 0, 0, 0, 0, 0,
    'This chest lies undisturbed, sealed for thousands of years.', 0),
(25070, 1, 0, 0, 0, 0, 0, 0, 0,
    'The chest now grinds open again, the rest of the antechamber fallen silent.', 0),
(25089, 1, 0, 0, 0, 0, 0, 0, 0,
    'Those val''kyr have been really busy resurrecting you newbies lately.  I''ve already seen a '
    'couple dozen new bodies run down that hill since this morning.$b$bYou, however, are the mo'
    'st promising $c I''ve seen today.', 0),
(25090, 0, 0, 0, 0, 0, 0, 0, 0,
    'Well done.  I enjoyed watching you smash those undead into rotting pulp!', 0),
(25094, 0, 0, 0, 0, 0, 0, 0, 0,
    'Not bad. You''ve got a ways to go, however.', 0),
(25095, 0, 0, 0, 0, 0, 0, 0, 0,
    'Rather impressive. Few can bear to see a silithid reaver face to face, let alone defeat it'
    '.', 0),
(25103, 0, 0, 0, 0, 0, 0, 0, 0,
    'You''re with Megs, huh? Word is she''s been pretty hell-bent on making nice with Noggenfogge'
    'r.$B$BNot like I care. Are you ready to kill some bugs?', 0),
(25107, 0, 0, 0, 0, 0, 0, 0, 0,
    'This is truly incredible. The hieroglyphs are undoubtedly titan, but the markings below it'
    '...$B$BSome of these characters resemble ancient Kaldorei writings. And you say the antech'
    'amber was covered in hieroglyphs?$B$BYou''ve made a find more monumental than any riches, $'
    'n. Please, take whatever reward you prefer.', 0),
(25223, 0, 0, 0, 0, 0, 0, 0, 0,
    'I suppose your abilities are... suitable.  Color me impressed.', 0),
(25224, 1, 0, 0, 0, 0, 0, 0, 0,
    'So you managed to pass this part of the test without getting yourself eaten by Smolderos o'
    'r being incinerated by the fire elementals?$B$BI suppose I should congratulate you on asce'
    'nding the lowest rung of our ladder.$B$BWell... congratulations, recruit!', 0),
(25233, 273, 1, 0, 0, 0, 0, 0, 0,
    'Well done! The chaos we sow back here will be felt up and down the chain of command.', 0),
(25234, 1, 273, 1, 0, 0, 0, 0, 0,
    '<Jadi kicks open one of the crates and picks up a curved dagger within. She immediately wi'
    'nces in pain.>$B$BAugh! Cursed - this metal is cursed - it bites!$B$B<When the dagger fall'
    's to the ground, it shatters, as if made of brittle glass.>$B$BWhat demented workmanship i'
    's this? $N, I''ve never fought any foe like this before.', 0),
(25255, 273, 1, 0, 0, 0, 0, 0, 0,
    'Thank you, $N. I worry that our actions here may be too little, too late, but nature alway'
    's has a way of rebuilding itself that never ceases to amaze.', 0),
(25268, 4, 1, 0, 0, 0, 0, 0, 0,
    'You''re here to rescue me, $c? Thank you!$B$BNo, no, don''t worry about the cage for now. My'
    ' life isn''t important. We''ve got to save the shrine, first.', 0),
(25269, 15, 1, 0, 0, 0, 0, 0, 0,
    'Lok''tar, $c! Don''t worry about this cage - these animals will come to fear me before long.'
    '$B$BMy first priority is to clear this filth away from my beloved shrine.', 0),
(25270, 1, 273, 0, 0, 0, 0, 0, 0,
    '<Takrik examines the incense.>$B$BDisgusting. This is like the incense we burn when we wis'
    'h to commune with the spirits... but it''s... befouled.', 0),
(25271, 1, 274, 0, 0, 0, 0, 0, 0,
    '<Ian examines the incense.>$B$BAs I suspected. These reagents bear the marks of the Twilig'
    'ht''s Hammer. And here, the name "Lycanthoth." I believe these are used in a summoning ritu'
    'al...', 0),
(25272, 0, 0, 0, 0, 0, 0, 0, 0,
    'You were brave to face down Lycanthoth, $N. Like myself, he was a primal force of nature..'
    '. but his origins were from a darker place.$B$BThose who birthed that beast reached deep i'
    'nto the blackness, channeling powers never intended for this world.$B$BCome, $c. Climb ont'
    'o my back, and let us show these beasts the true face of ferocity!', 0),
(25273, 0, 0, 0, 0, 0, 0, 0, 0,
    'You were brave to face down Lycanthoth, $N. Like myself, he was a primal force of nature..'
    '. but his origins were from a darker place.$B$BThose who birthed that beast reached deep i'
    'nto the blackness, channeling powers never intended for this world.$B$BCome, $c. Climb ont'
    'o my back, and let us show these beasts the true face of ferocity!', 0),
(25274, 0, 0, 0, 0, 0, 0, 0, 0,
    'Excellent.  I''ll do my best to alter these documents.', 0),
(25276, 0, 0, 0, 0, 0, 0, 0, 0,
    '$Ndamus?  Let us hope your parents brought you into this world with more than just a ridic'
    'ulous name.', 0),
(25277, 4, 1, 0, 0, 0, 0, 0, 0,
    'Hah! So you really sent some heads rolling, did you?$B$BIt was said during the War of the '
    'Ancients that Lo''Gosh fought demons for ten days solid. Hopefully you weren''t fighting tha'
    't long...', 0),
(25278, 1, 4, 273, 0, 0, 0, 0, 0,
    'You really cleared that place out, didn''t you? Well done!$B$BThe night elves once told me '
    'a story about how Goldrinn fought and killed a dreadlord, even as three others clung to hi'
    's flanks, burning his flesh. I wonder if you or I will ever have the strength to do the sa'
    'me?', 0),
(25279, 4, 1, 5, 0, 0, 0, 0, 0,
    '$N, it was incredible! For a fleeting moment I saw Lo''Gosh through the trees - a creature '
    'of both fury and light. My cage collapsed and the vandals melted like wax under the kiss o'
    'f his claws, their screams and howls echoing through the valley... Was that your work?', 0),
(25280, 4, 5, 0, 0, 0, 0, 0, 0,
    '$N, it was astounding! Goldrinn himself appeared to free us, his white fur bright like the'
    ' summer moon. Our cages collapsed and the vandals melted like wax under the kiss of his cl'
    'aws. He was beautiful, $N. Beautiful!', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (25291, 25294, 25297, 25298, 25299, 25300, 25301, 25303, 25309, 25310, 25311, 25312, 25315, 25316, 25317, 25319, 25320, 25321, 25323, 25324, 25325, 25330, 25332, 25352, 25353, 25354, 25355, 25370, 25372, 25381, 25382, 25385, 25392, 25404, 25408, 25411, 25412, 25420, 25421, 25424);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(25291, 0, 0, 0, 0, 0, 0, 0, 0,
    'You think you''re ready for the next step then, $Ndamus?$B$BLet''s see what you''re capable o'
    'f.', 0),
(25294, 0, 0, 0, 0, 0, 0, 0, 0,
    'Excellent.  This little pup will grow to be strong and merciless like his father.', 0),
(25297, 0, 0, 0, 0, 0, 0, 0, 0,
    '<You dump out the current contents of the cauldron, instantly killing the surrounding plan'
    't life.>$B$B<The draught you brew in its place boils chunky and reeks of rotted cabbage. Y'
    'ou turn your head aside and bottle it up.>', 0),
(25298, 0, 0, 0, 0, 0, 0, 0, 0,
    'Excellent! Let''s hope the damage wasn''t permanent.$B$BJudging by the poor victims still in'
    ' camp here, the Twilight''s Hammer really messed with their heads.', 0),
(25299, 0, 0, 0, 0, 0, 0, 0, 0,
    'You''ve succeeded, $Ndamus.  You''re ready for the next step.', 0),
(25300, 0, 0, 0, 0, 0, 0, 0, 0,
    '<You approach the Eye of Twilight. As your fingertips graze its luminescent surface, you a'
    're aware of a malignant presence peering back at you, searching your soul.>$B$B<Instinctiv'
    'ely, you draw back.>', 0),
(25301, 0, 0, 0, 0, 0, 0, 0, 0,
    '<A heavy tome, bound in flesh, lies open on the table.>$B$B<The language - pictographic an'
    'd scrawled in rust-colored ink - is undecipherable, but notes and translations are tucked '
    'within several pages. This must be what you''re looking for.>', 0),
(25303, 0, 0, 0, 0, 0, 0, 0, 0,
    '<Flush with the energies of the captured elementals, you stand before the Twilight Apocryp'
    'ha. The pages turn of their own accord.>$B$B<Suddenly, you see what the Eye sees. It is yo'
    'urs to command!>', 0),
(25309, 1, 0, 0, 0, 0, 0, 0, 0,
    'You''re on the fast-track to success.  Let us hope you don''t ruin your track record with su'
    'ch silly notions as compassion and humaneness.$B$BCome, then.  Let us discuss your future.', 0),
(25310, 0, 0, 0, 0, 0, 0, 0, 0,
    'Excellent work, $Ndamus.  We must show all would-be competitors that we are not ones to gi'
    've up easily.', 0),
(25311, 0, 0, 0, 0, 0, 0, 0, 0,
    'Sharp as always.  You do not disappoint me.', 0),
(25312, 0, 0, 0, 0, 0, 0, 0, 0,
    'Hello, yes? What? You? Oh, you''re one of the ones I sent after the Eye of Twilight, aren''t'
    ' you?$B$BGood work, very good. I suppose that''s a valuable lesson:$B$BNever to take orders'
    ' from a big purple ball.', 0),
(25315, 0, 0, 0, 0, 0, 0, 0, 0,
    'You.  You''re clearly not with them.$B$BAn ally then?', 0),
(25316, 0, 0, 0, 0, 0, 0, 0, 0,
    '<Ysera appears to be in some sort of trance.>', 0),
(25317, 0, 0, 0, 0, 0, 0, 0, 0,
    'You''ve arrived just in time, $N.', 0),
(25319, 0, 0, 0, 0, 0, 0, 0, 0,
    'You''ve done well, $N.  But I fear the battle is far from over.', 0),
(25320, 0, 0, 0, 0, 0, 0, 0, 0,
    'Help has arrived at last!', 0),
(25321, 0, 0, 0, 0, 0, 0, 0, 0,
    'I am thankful, $N.  I will deliver my findings to our people.', 0),
(25323, 0, 0, 0, 0, 0, 0, 0, 0,
    'Well done, $N.  This will help us turn the tide against the enemy.', 0),
(25324, 1, 0, 0, 0, 0, 0, 0, 0,
    'The dragon might be right.  The Twilight''s Hammer has breached our security and this is ou'
    'r most dangerous prisoner.', 0),
(25325, 0, 0, 0, 0, 0, 0, 0, 0,
    'You did well, $N.  I will take Fandral to Moonglade myself.$B$BHis prison will be far enou'
    'gh from the battlefront there.', 0),
(25330, 0, 0, 0, 0, 0, 0, 0, 0,
    'Excellent work, $Ndamus.  I''m having the servants you chose for me briefed on their new du'
    'ties.', 0),
(25332, 6, 374, 273, 0, 0, 0, 0, 0,
    'Kristoff, Kristoff... Oh yes, I remember now. I recall sending him on what amounted to a s'
    'uicide mission.$B$BHe survived? I suppose that means he failed.$B$BStill, you deserve at l'
    'east some coin for the trouble.', 0),
(25352, 4, 1, 0, 0, 0, 0, 0, 0,
    'You should''ve seen the battle from here! Bodies were falling off of the cliff! Spectacular'
    '!', 0),
(25353, 0, 0, 0, 0, 0, 0, 0, 0,
    'So, it is true! You indeed carry lightning in your hands.$B$BYou are the chosen one, $N. Y'
    'ou will be my champion, and carry my vengeance to realms where I cannot tread...', 0),
(25354, 1, 66, 0, 0, 0, 0, 0, 0,
    'Impressive, $N. Very impressive.$B$BYou embody all of the strength of the wolf ancient, an'
    'd possess the wisdom to use your powers well. I salute you.', 0),
(25355, 0, 0, 0, 0, 0, 0, 0, 0,
    'So, it is true! You indeed carry lightning in your hands.$B$BYou are the chosen one, $N. Y'
    'ou will be my champion, and carry my vengeance to realms where I cannot tread...', 0),
(25370, 0, 0, 0, 0, 0, 0, 0, 0,
    'You''ve done well, $N.  We cannot allow the Twilight''s Hammer spies this close to the world'
    ' tree!', 0),
(25372, 5, 0, 0, 0, 0, 0, 0, 0,
    'This is the key, $N! With the seedlings you collected for me earlier, the animals you''ve s'
    'aved from around Hyjal, and the Heart of the Forest you''ve just discovered, we can rejuven'
    'ate this land right from under the feet of Twilight''s Hammer. Imagine their astonishment t'
    'o see their work undone, as life triumphs over chaos...$B$BI will begin the ceremony at on'
    'ce!', 0),
(25381, 66, 1, 0, 0, 0, 0, 0, 0,
    'Thank you, $N. You''ve given us the opportunity to try to reclaim the upper hand.', 0),
(25382, 0, 0, 0, 0, 0, 0, 0, 0,
    'Dead? Good!$B$BBut it seems there''s still so much to be done... fires to quench... and the'
    ' soil to heal...$B$BI hope you''ll stay close and help us reclaim Hyjal!', 0),
(25385, 4, 1, 0, 0, 0, 0, 0, 0,
    'Squueeeee!$B$BDid the nice $gMr.:Mrs.; $c pull you from the flames, little friend? You''re '
    'safe now!$B$BHooray!', 0),
(25392, 1, 4, 0, 0, 0, 0, 0, 0,
    'Oh yay! Happy little deer!$B$BNow they can grow up and have ADVENTURES.$B$BYou''re swell.', 0),
(25404, 1, 0, 0, 0, 0, 0, 0, 0,
    'Very well, $r. I will help you mortals, even from within my bonds.$B$BBut don''t sicken me '
    'by claiming it''s my redemption. I do this for my own ends.$B$B<Blackhorn''s sudden grin is '
    'unsettling.>', 0),
(25408, 1, 11, 0, 0, 0, 0, 0, 0,
    'Very good. Please crush the berries into a pulpy liquid. That''s quite an aroma isn''t it?$B'
    '$BNow now, don''t gag. It''s beneath you.', 0),
(25411, 2, 6, 0, 0, 0, 0, 0, 0,
    '<The wretched creature before you speaks in a wavering voice, its body broken but briefly '
    'animated by Blackhorn''s vile potion.>$B$BYes, master?', 0),
(25412, 1, 0, 0, 0, 0, 0, 0, 0,
    'Yes, yes! Show me the runes you discovered.$B$B"Vol''talo Thol''embaar." That''s the name of '
    'your real enemy.$B$BPresumably you''re dealing with one of Ragnaros''s generals, sent here t'
    'o scorch the mountainside and pave the way for his conquest.$B$BI will show you how to cru'
    'sh him.', 0),
(25420, 1, 0, 0, 0, 0, 0, 0, 0,
    'Good work, $c. We''re that much closer to the secrets of Uldum.', 0),
(25421, 5, 0, 0, 0, 0, 0, 0, 0,
    'This is amazing. These hieroglyphs are undoubtedly titan, but the markings below it...$B$B'
    'If I had to hope, this is the same passage written over and over again in an entire assort'
    'ment of ancient languages. We might be able to use this to decipher the hieroglyphs! If th'
    'e antechamber was covered in them as you say, who knows what else we''ll learn.$B$BI''d like'
    ' to grant you a fine reward, $n. We''ve made the find of the century!', 0),
(25424, 0, 0, 0, 0, 0, 0, 0, 0,
    'This development is troubling, $N.  We must act swiftly.', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (25428, 25430, 25460, 25462, 25464, 25472, 25490, 25491, 25492, 25493, 25494, 25496, 25499, 25502, 25507, 25509, 25510, 25513, 25514, 25519, 25520, 25523, 25525, 25531, 25534, 25541, 25544, 25548, 25549, 25550, 25551, 25552, 25553, 25554, 25555, 25559, 25560, 25565, 25566, 25574);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(25428, 5, 1, 0, 0, 0, 0, 0, 0,
    'There it is! Such a trophy! Born in the fires of another plane...$B$BGo ahead, $r. Crush i'
    't. Crush his charcoal heart in your hands and let the winds scatter the ashes... yes, yes.', 0),
(25430, 0, 0, 0, 0, 0, 0, 0, 0,
    'My duties are here, viewing the enemy''s movement from above, commanding our armies where t'
    'hey''re needed.$B$BYour aid would be most welcome.', 0),
(25460, 0, 0, 0, 0, 0, 0, 0, 0,
    'I thank you, $N.  Your fighting prowess is admirable.  You will be crucial to putting a ha'
    'lt to the elemental onslaught.', 0),
(25462, 1, 0, 0, 0, 0, 0, 0, 0,
    'I thank you, $N. Those little bears are shaken up but they''ll survive.$B$BAt least the one'
    's that hit the mat.', 0),
(25464, 0, 0, 0, 0, 0, 0, 0, 0,
    'Well done, $N.  We cannot afford to lose any further ground in Hyjal.$B$BBy stopping Baron'
    ' Geddon we will have dealt a huge blow to the enemy.', 0),
(25472, 0, 0, 0, 0, 0, 0, 0, 0,
    'Excellent, $N.  This will be a great weapon against the enemy forces.', 0),
(25490, 273, 1, 0, 0, 0, 0, 0, 0,
    'Very good. The Twilight''s Hammer must be sent the message that we will never give up.', 0),
(25491, 273, 1, 0, 0, 0, 0, 0, 0,
    '<The Arch Druid inspects the seedlings.>$B$BThese seedlings have survived an apocalypse. E'
    'ven a handful hold great power. Life always replenishes itself, often stronger than before'
    '.$B$BOnce the way is clear, we will use these to perform a miracle on this mountain, $N. Y'
    'ou will see.', 0),
(25492, 273, 1, 0, 0, 0, 0, 0, 0,
    'Good work, $N. There''s a chance the forest will recover from this yet.$B$BNow, there''s som'
    'ething else I need you to take care of for me...', 0),
(25493, 1, 273, 0, 0, 0, 0, 0, 0,
    'Very good. We will need these to act as bait while they are still warm.$B$BHere is my plan'
    '...', 0),
(25494, 0, 0, 0, 0, 0, 0, 0, 0,
    'Excellent!  Our pup is ready for a fight.', 0),
(25496, 4, 0, 0, 0, 0, 0, 0, 0,
    'That''s how it''s done!', 0),
(25499, 1, 0, 0, 0, 0, 0, 0, 0,
    'Oh.  You''re still alive.$B$BNot bad.', 0),
(25502, 4, 1, 0, 0, 0, 0, 0, 0,
    'That''s good! Between your work and the work of a few others, that valley is secure from a '
    'counter-attack.$B$BI''ve done all I can. It''s all up to you and the Arch Druid now.', 0),
(25507, 1, 273, 0, 0, 0, 0, 0, 0,
    '<The Arch Druid takes the shell from you with surprising reverence.>$B$BNemesis is an inst'
    'rument of evil, but he was forged from a shell fragment of the true ancient.$B$BWe will ex'
    'ploit this connection.', 0),
(25509, 1, 0, 0, 0, 0, 0, 0, 0,
    'Very well.  You''re at least competent enough to figure out which way the pointy end of the'
    ' pick goes.', 0),
(25510, 0, 0, 0, 0, 0, 0, 0, 0,
    '$R.$B$BThis tongue. Is not yours.$B$BWhat do you want ... tormentor?', 0),
(25513, 0, 0, 0, 0, 0, 0, 0, 0,
    'Fantastic. I might challenge you to a duel myself someday.', 0),
(25514, 0, 0, 0, 0, 0, 0, 0, 0,
    '<Tortolla quivers and shakes debris free from his great back.>$B$BYou...$BAre not like the'
    ' others.$B$BI am free once again.$B$BThe others...$BWill pay.', 0),
(25519, 0, 0, 0, 0, 0, 0, 0, 0,
    '$R.$BYou are not like the others.$B$BBraver. Stronger.$BA part of this world...$B    and n'
    'ot the shadow that came before.$B$BThank you.', 0),
(25520, 1, 273, 0, 0, 0, 0, 0, 0,
    '$N!$B$BYou were able to earn the ancient''s trust?$B$BWonderful! We are one step closer to '
    'taking back this mountain...', 0),
(25523, 4, 1, 0, 0, 0, 0, 0, 0,
    'Well done! How does it feel?$B$BIt is challenging to master flight in this burning wastela'
    'nd, but it is the only way.$B$BI hope you''re ready for battle, $N...', 0),
(25525, 66, 5, 0, 0, 0, 0, 0, 0,
    'Spectacular flying, $N! Their screeches of anguish echoed about this light-forsaken cavern'
    '.$B$BBut our work is not yet finished...', 0),
(25531, 0, 0, 0, 0, 0, 0, 0, 0,
    'You have my thanks, $N.', 0),
(25534, 21, 0, 0, 0, 0, 0, 0, 0,
    'Nice work, kid. Any close calls? Did you get grazed?$B$BNo? Good, because we''ve got more f'
    'ish to fry here.', 0),
(25541, 1, 0, 0, 0, 0, 0, 0, 0,
    'Nice!  Remember, gold is gold, no matter who''s mouth, nose, or otherwise it''s been in.$B$B'
    'It''s all perfectly sanitary after being melted down anyway. Or at least wiped off.', 0),
(25544, 1, 4, 0, 0, 0, 0, 0, 0,
    'By the wings of Aviana - you were born to fly, $N!$B$BQuickly, let''s get back out there an'
    'd hit them again...', 0),
(25548, 66, 0, 0, 0, 0, 0, 0, 0,
    'You did well, $N.  I''ve a new target for you.', 0),
(25549, 1, 6, 66, 0, 0, 0, 0, 0,
    'You continue to prove your prowess, $N.  At this rate Hyjal might survive this ordeal afte'
    'r all.', 0),
(25550, 0, 0, 0, 0, 0, 0, 0, 0,
    'Excellent work, $N.  We shall soon claim victory in Hyjal.$B$BIt has been an honor to figh'
    't along your side.', 0),
(25551, 0, 0, 0, 0, 0, 0, 0, 0,
    'Hyjal has been saved, $N.  And it''s all thanks to you.', 0),
(25552, 0, 0, 0, 0, 0, 0, 0, 0,
    'You''ve done well, $N.  We will use this to draw out the Twilight matriarch.', 0),
(25553, 0, 0, 0, 0, 0, 0, 0, 0,
    'That went... better than expected.', 0),
(25554, 0, 0, 0, 0, 0, 0, 0, 0,
    'These foul books should not be allowed to exist.  Yet the information inside them is of vi'
    'tal importance.', 0),
(25555, 0, 0, 0, 0, 0, 0, 0, 0,
    'It is done.  Only the final step in your mission remains.', 0),
(25559, 4, 0, 0, 0, 0, 0, 0, 0,
    'That''ll teach the Horde twofold! Don''t mess with dwarven history, and don''t send a bunch o'
    'f frail couch-dwellers to do your fighting!', 0),
(25560, 1, 4, 0, 0, 0, 0, 0, 0,
    'A decisive blow! ', 0),
(25565, 1, 0, 0, 0, 0, 0, 0, 0,
    'Would you take a look at these...not troll, not qiraji, just pure mystery waiting to be un'
    'locked.$B$BThese aren''t going anywhere now that they''re safely in our hands. It''s time to '
    'make our way into the ruins!', 0),
(25566, 0, 0, 0, 0, 0, 0, 0, 0,
    'This chest lies undisturbed, sealed for thousands of years.', 0),
(25574, 0, 0, 0, 0, 0, 0, 0, 0,
    'Excellent, $N.  That should put a stop to the attacks once we finish these elementals off.', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (25575, 25576, 25577, 25578, 25584, 25591, 25597, 25599, 25600, 25601, 25607, 25608, 25611, 25612, 25615, 25617, 25618, 25621, 25622, 25630, 25644, 25653, 25655, 25656, 25663, 25664, 25665, 25729, 25731, 25740, 25746, 25758, 25761, 25763, 25764, 25776, 25795, 25807, 25810, 25830);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(25575, 1, 273, 0, 0, 0, 0, 0, 0,
    'Good, good. I like nothing more than to see the works of our enemy destroyed.', 0),
(25576, 11, 274, 0, 0, 0, 0, 0, 0,
    'Dead? Good. They sealed their fate when they threw their lot in with Ragnaros and his king'
    'dom of flame.$B$BLeave their bodies down here to crumble into ash.', 0),
(25577, 1, 274, 0, 0, 0, 0, 0, 0,
    'Great work!$B$BThere was a time when adventurers would collect these cores in order to cra'
    'ft mediocre fire-resistant equipment. But for now, I''m glad just to destroy these fiends o'
    'nce and for all.', 0),
(25578, 0, 0, 0, 0, 0, 0, 0, 0,
    'Alysra''s decision might not have been the wisest, $N.  Yet there is little time to worry a'
    'bout that now.$B$BI bring important discoveries from the Emerald Dream.', 0),
(25584, 6, 1, 0, 0, 0, 0, 0, 0,
    'Ysera sent you? Good! We need all the help we can get.$B$BWe''ll never be able to recover t'
    'he shrines to the ancients so long as Twilight''s Hammer controls the roads. Somehow we''ve '
    'got to stem the flood.', 0),
(25591, 4, 0, 0, 0, 0, 0, 0, 0,
    'Fantastic. I might challenge you to a duel myself someday.', 0),
(25597, 0, 0, 0, 0, 0, 0, 0, 0,
    'Hey there.  I''m glad to see they sent someone of your caliber for this operation.$B$BThis '
    'here''s going to call for some subtlety.  We can''t risk Commander Shadowsong getting killed'
    '.', 0),
(25599, 6, 5, 1, 0, 0, 0, 0, 0,
    'This is the tome we''ve heard about?$B$B<Jordan hefts the stone slab into his arms and look'
    's it over.>$B$BI see... I guess it''s good that I can read some of the elemental script. I'''
    'll work on translating this. Meanwhile, there''s one final problem to take care of.', 0),
(25600, 4, 5, 273, 0, 0, 0, 0, 0,
    'It is done! We''ll seal this fiery hole up behind us and let the minions of the Twilight''s '
    'Hammer discover the corpses we left behind. We couldn''t have done it without you, $N!', 0),
(25601, 0, 0, 0, 0, 0, 0, 0, 0,
    'There you are, $Ndamus.  I''ve been meaning to talk to you about something.$B$BI heard abou'
    't the unfortunate incident that befell our poor friend, Okrog.$B$B<Mylva looks to her left'
    ', then her right.  She finally nods and shoots a sly wink in your direction.>$B$BYou might'
    ' be a better pupil than I had thought.', 0),
(25607, 1, 4, 0, 0, 0, 1000, 0, 0,
    'Ah, ze junk haz arrived! Zit is ze last piece of ze puzzle! Now to zet it up! Standby, $n!', 0),
(25608, 0, 0, 0, 0, 0, 0, 0, 0,
    'Excellent work, $N.  We might win this one yet.', 0),
(25611, 5, 1, 0, 0, 0, 0, 0, 0,
    'They''re moving supplies to Hyjal straight from the elemental planes? That explains so much'
    '.$B$BYou''ve made Goldrinn proud by sealing that flamegate, $N, but there may be more porta'
    'ls to seal. You should check with the other shrines!', 0),
(25612, 1, 5, 0, 0, 0, 0, 0, 0,
    'They''re moving supplies to Hyjal straight from the elemental planes? Devious.$B$BYou''ve ma'
    'de Lo''Gosh proud by sealing that flamegate, $N, but there may be more portals to seal. You'
    ' should check with the other shrines!', 0),
(25615, 0, 0, 0, 0, 0, 0, 0, 0,
    'With the airways clear our hippogryphs will be able to move into Stonetalon freely. Well d'
    'one, $n!$B$BNow on to more pressing matters. $B$BWhat you witnessed at Trueshot Point was '
    'a small sampling of the decimation left in the wake of Hellscream''s legacy. As Warchief of'
    ' the Horde, Hellscream has declared Kalimdor as the Horde''s sovereign territory. All that '
    'would oppose the Horde are destroyed.$B$BWe are Kalimdor''s last line of defense. Should we'
    ' fall, Kalimdor will also fall. The Horde must be stopped!', 0),
(25617, 2, 1, 274, 0, 0, 0, 0, 0,
    'Ah, you are the champion Lo''Gosh promised! Your eyes don''t deceive you: you have entered t'
    'he Firelands, an elemental plane of molten stone and fire. We''ve got our work cut out for '
    'us here.$B$BPut aside your differences with the Alliance, there''s plenty of danger to go a'
    'round.$B$BAnd take this: the Fang of Lo''Gosh will allow you to channel the ancient''s power'
    ' here within the Firelands. Use it well!', 0),
(25618, 0, 0, 0, 0, 0, 0, 0, 0,
    'Ah, you are the champion Goldrinn promised! Your eyes don''t deceive you: you have entered '
    'the Firelands, an elemental plane of molten stone and fire. We''ve got our work cut out for'
    ' us here.$B$BPut aside your differences with the Horde, there''s plenty of danger to go aro'
    'und.$B$BAnd take this: the Fang of Goldrinn will allow you to channel the ancient''s power '
    'here within the Firelands. Use it well!', 0),
(25621, 0, 0, 0, 0, 0, 0, 0, 0,
    '<The Gnomecorder crackles and pops with static electricity.>$B$BCome in, $n. Can you hear '
    'me? Zis iz Professor Xakxak!$B$B*POP*$B$B*CRACKLE*$B$BPERFECT! Viz ze Gnomecorder I vill b'
    'e able to direct you about Stonetalon vile staying out of harmz vay!$B$BNow, onto our next'
    ' order of buziness!', 0),
(25622, 0, 0, 0, 0, 0, 0, 0, 0,
    '<The Gnomecorder buzzes loudly.>$B$BVonderful! As promised, VOILA, your reward!$B$BNow, I '
    'have a bit of news that you might find interesting.', 0),
(25630, 274, 1, 0, 0, 0, 0, 0, 0,
    'Can this wait, $c? The battle is not going well.$B$BOh, you''re here to help. I hope you do'
    'n''t mind a little heat...', 0),
(25644, 0, 0, 0, 0, 0, 0, 0, 0,
    'You were right to come to me with this, $N.  This represents a great threat to us if we do'
    ' not act swiftly and boldly.', 0),
(25653, 0, 0, 0, 0, 0, 0, 0, 0,
    'By relieving Tortolla of his final burdens you have acquired for us a formidable ally... a'
    'nd the final piece of the puzzle.$B$BSteel yourself, $N. The most difficult part of our jo'
    'urney is to begin.$B$BWe will bring the fight to their stronghold.', 0),
(25655, 273, 1, 0, 0, 0, 0, 0, 0,
    '<Thisalee nods, contentedly, her eyes sparkling.>$B$BFeels great to be off the leash, does'
    'n''t it?', 0),
(25656, 1, 274, 0, 0, 0, 0, 0, 0,
    'Good, that''s a start.$B$BThe birds who laid these eggs will never accept them again, so we'
    '''ll have to raise these birds as orphans in the shrine here. Were Aviana here, she never w'
    'ould''ve let this travesty happen.$B$BBut, on to business...', 0),
(25663, 0, 0, 0, 0, 0, 0, 0, 0,
    '<A whispered plea rings within your head.>$B$BTo be born again, but in darkness...$B$BI ha'
    've been stolen away.$B$B<The spirit appears frantic, but falls silent as her image fades.>', 0),
(25664, 273, 2, 1, 0, 0, 0, 0, 0,
    'That was nasty work, $N, but it had to be done.$B$BAnd if Aviana is truly to be resurrecte'
    'd, then perhaps your actions have enabled Blaithe to someday come back as well?$B$BNow let'
    '''s see if we can contact our long lost guardian...', 0),
(25665, 1, 274, 0, 0, 0, 0, 0, 0,
    'Slow down, $c! You look as though you''ve seen a ghost...', 0),
(25729, 0, 0, 0, 0, 0, 0, 0, 0,
    '<The Gnomecorder buzzes loudly.>$B$BVonderful! That''s von more name I can scratch off of m'
    'y list!$B$BI vill be in touch.$B$BXakxak, out!', 0),
(25731, 1, 6, 0, 0, 0, 0, 0, 0,
    'So the harpies are tools of some sort of dragon - "Sethria."$B$BBut what are the dragons d'
    'oing to those eggs? And what''s this ''special'' egg that Sethria wanted so badly?$B$BThis is'
    ' beyond me, $N. I''ve given a report to Skylord Omnuron - he''ll know what to do next.', 0),
(25740, 6, 5, 0, 0, 0, 0, 0, 0,
    'Ah, $N! I was hoping to see you out here.$B$BWhat, Omnuron calls this a ''fact-finding miss'
    'ion?'' Bah! Facts are best found on corpses.$B$BLet''s do some damage.', 0),
(25746, 1, 5, 0, 0, 0, 0, 0, 0,
    'You''re good at this.$B$BI like you.', 0),
(25758, 1, 5, 274, 0, 0, 0, 0, 0,
    'Look at these things. Ugh, the runes make my eyes hurt. This one here is meant to sear fle'
    'sh? Seriously? Ouch! Wait a minute...$B$BThese plates are designed to be riveted directly '
    'into flesh. The pain must be unbearable!', 0),
(25761, 6, 1, 0, 0, 0, 0, 0, 0,
    'That was some fancy bladework, $N!$B$BThere''s one less threat for us to worry about in Hyj'
    'al.', 0),
(25763, 6, 5, 0, 0, 0, 0, 0, 0,
    'They''re doing what?$B$BThey''re cloaking something? Of course - so our aerial scouts can''t '
    'see anything with our eagle-eyes!', 0),
(25764, 4, 1, 0, 0, 0, 0, 0, 0,
    'We did it, $N! Aviana''s Egg should soon be tucked safely in the boughs of her shrine.$B$BD'
    'o you think this means she''ll really return to us?', 0),
(25776, 4, 5, 1, 0, 0, 0, 0, 0,
    'Sethria is slain! I knew it was worth the risk.$B$BI''ll stay here to look for survivors, b'
    'ut I imagine they''ll want to see you back at the shrine.', 0),
(25795, 6, 0, 0, 0, 0, 0, 0, 0,
    '$N! Is it true you led an assault against a twilight dragon?$B$BYou are truly a herald of '
    'the ancients!', 0),
(25807, 1, 0, 0, 0, 0, 0, 0, 0,
    'I ... live.$B$BThose that tried to corrupt me and kidnap my children will soon feel the ra'
    'ke of my talons, $c. Believe it.$B$BContinue to push forward across Hyjal. I will collect '
    'myself and assemble with the other ancients.', 0),
(25810, 5, 0, 0, 0, 0, 0, 0, 0,
    'So it''s true - Aviana has returned, with you as her herald.$B$BThere''s much to be done her'
    'e. We are deep in the heart of the Firelands. Sethria smuggled stolen eggs from Mount Hyja'
    'l here to hatch her own hideous creations - birds of prey, trained for war.$B$BI hope you'''
    're ready to fight back!', 0),
(25830, 0, 0, 0, 0, 0, 0, 0, 0,
    'I ... have not yet ... perished.', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (25832, 25842, 25843, 25881, 25886, 25899, 25901, 25904, 25906, 25910, 25915, 25923, 25928, 25940, 25945, 25985, 26020, 26022, 26023, 26024, 26025, 26027, 26029, 26030, 26031, 26032, 26033, 26035, 26036, 26037, 26038, 26039, 26041, 26042, 26048, 26049, 26050, 26051, 26052, 26053);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(25832, 0, 0, 0, 0, 0, 0, 0, 0,
    '<Aviana''s face is immobile as you tell her about what happened within the hatchery.>$B$BTh'
    'ey stole my eggs, $c. They took them to that foul place. Corrupted them.$B$BMy children st'
    'olen, tormented, killed in a vat of flame... Yes, we will make Twilight''s Hammer pay.$B$BB'
    'ut I confess, part of me wants to fly up and simply watch this whole... world... burn.', 0),
(25842, 0, 0, 0, 0, 0, 0, 0, 0,
    'Thank you, $r.$B$BI am ready now.$B$BAll that I am, and all that this forest once was... i'
    't is now yours.', 0),
(25843, 0, 0, 0, 0, 0, 0, 0, 0,
    '$R.$B$BI remember you. Savior of my children.$B$BThe time has come. For vengeance.', 0),
(25881, 1, 11, 0, 0, 0, 0, 0, 0,
    'You''ve assembled the survivors? Good, good. And the rest of the mountain - healed?$B$BHaha'
    ', strike me down! We''re on the front lines again!', 0),
(25886, 1, 273, 0, 0, 0, 0, 0, 0,
    'Terrific! Twilight''s Hammer will no doubt try to re-take the mountain, but they''ll have to'
    ' do so without the leadership of those fat-for-brains thugs.', 0),
(25899, 6, 1, 273, 0, 0, 0, 0, 0,
    'You killed how many? Well, well. Quite a show. I guess my men don''t have any more excuses.', 0),
(25901, 1, 2, 0, 0, 0, 0, 0, 0,
    'Wonderful! Still sharp. A little blood on the fletching, but they''ll fly true.$B$BThank yo'
    'u, $N. Our defense of Hyjal can continue.', 0),
(25904, 0, 0, 0, 0, 0, 0, 0, 0,
    'This power is ancient.$BPrimitive.$BEasy.$B$BWe will use it against them.', 0),
(25906, 6, 5, 0, 0, 0, 0, 0, 0,
    'You were sent by the turtle god? Bless his almighty shell! I thought I was trapped down he'
    're forever.', 0),
(25910, 273, 1, 0, 0, 0, 0, 0, 0,
    'So it is done.$B$BKnowing that Twilight''s Hammer is in league with creatures of malice suc'
    'h as these... it really curdles the blood.', 0),
(25915, 1, 273, 0, 0, 0, 0, 0, 0,
    'Ah yes, yes... the secret strength of Nemesis, unearthed here in these caverns.$B$BWe know'
    ' all that we need to know, $N. It is time to finish this.', 0),
(25923, 1, 5, 4, 0, 0, 0, 0, 0,
    'The usurper has perished!$B$BTwilight''s Hammer dreamed of creating their own pantheon of t'
    'wisted ancients to rule over the land, sea, and air. With your help, they''ve all been exec'
    'uted.$B$BWe must tell Tortolla at once!', 0),
(25928, 0, 0, 0, 0, 0, 0, 0, 0,
    'You''ve been to the firelands?$B$BNemesis is dead?$B$BSo it is finished.$B$BThank you.', 0),
(25940, 1, 0, 0, 0, 0, 0, 0, 0,
    'The forest is being devoured!', 0),
(25945, 1, 25, 5, 0, 0, 0, 0, 0,
    'While you remain in Stonetalon and fight as a Krom''gar soldier you will remain suited up! '
    'Am I clear? DO you hear me, grunt? If I see you without Hellscream''s beloved tabard I will'
    ' put my foot so far up your backside that you''ll be spitting up laces.', 0),
(25985, 1, 2, 0, 0, 0, 0, 0, 0,
    'Oh, you were sent here by Tiala? A wonderful student, she''ll do many great things.$B$BAlth'
    'ough I sense even greater potential from you.$B$BPlease, stay a while in our shrine. There'
    '''s much to do, but you can''t accomplish anything with a troubled mind.', 0),
(26020, 6, 5, 0, 0, 0, 0, 0, 0,
    'Properly motivated? Wha... what does that mean? Listen, Sergeant, I have a built in mechan'
    'ism for survival called self-interest. That is, it''s in my best interest to NOT DIE. With '
    'that said, there''s no fixing these guns without the right materials.', 0),
(26022, 0, 0, 0, 0, 0, 0, 0, 0,
    'This is but a prelude to the slaughter we will visit upon these lands. All will know our n'
    'ame.$B$BYou have done well, $n. Victory for Sylvanas!', 0),
(26023, 1, 0, 0, 0, 0, 0, 0, 0,
    'Yes... I was once Prince of the fallen kingdom of Stromgarde. I was cut down by the one se'
    'eking Trol''kalar.$B$BI rue my foolish life now. I serve...only Sylvanas.', 0),
(26024, 0, 0, 0, 0, 0, 0, 0, 0,
    'You took down Marez Cowl?  Well done, $n.  Well done indeed!$B$BMarez menaced our Stromgar'
    'de defenders, and it is rumored she was an emissary between the Syndicate and some other, '
    'darker power.  We are glad to see that she''ll no longer ply her powers against us.', 0),
(26025, 1, 0, 0, 0, 0, 0, 0, 0,
    'My restless nights will turn to peaceful slumber when I have destroyed this orb. Thank you'
    ', $n. It is a chilling reminder of the terrible power the demons held over the orcs before'
    ' Hellscream released them from their curse.', 0),
(26027, 66, 1, 1, 0, 0, 0, 0, 0,
    'Cleared out properly? Good. I doubt we''ll even bother to lurk in Stromgarde. That ramshack'
    'le hole needs to be razed into dust.$B$BThe land would make a decent spot for a new Underc'
    'ity in its place.', 0),
(26029, 2, 1, 0, 0, 0, 0, 0, 0,
    'This is the fate of all who would stand in our way.', 0),
(26030, 1, 0, 0, 0, 0, 0, 0, 0,
    'I hated the Syndicate in life as much as I do in death. To see the sigil again is a small '
    'comfort.$B$BBut we have much more work to do... for Sylvanas.', 0),
(26031, 1, 432, 432, 0, 0, 0, 0, 0,
    'Thoradin was the founder of Arathor. Just as I join these fragments together, he joined th'
    'e scattered tribes of humans into their first great nation.$B$BBut I''m sure you''re not int'
    'erested in such drivel. Forgive me. Old memories are often hard to bury.', 0),
(26032, 1, 0, 0, 0, 0, 0, 0, 0,
    'Valorcall was loyal to me in life. His death will not be something I bear lightly.$B$BBut '
    'bear it I must. I am Forsaken. My old existence means nothing.$B$BThe sigils are ours; Tro'
    'l''kalar awaits.', 0),
(26033, 1, 0, 0, 0, 0, 0, 0, 0,
    'Trol''kalar, my father''s blade... it seems like it''s been an eternity since I saw it.', 0),
(26035, 5, 1, 1, 0, 0, 0, 0, 0,
    'Not bad. Since it''s clear you''ve got your head on straight, I was hoping you could help us'
    ' with a more pressing job.', 0),
(26036, 5, 1, 1, 0, 0, 0, 0, 0,
    'Brilliant, $n. One item down an'' three more to go, based on my list. The other three items'
    ' are all in Stromgarde.$B$BTake a rest an'' get your strength back--the next phase of my pl'
    'an''ll require a little more time an'' effort. Come back to me after you''ve gotten a warm me'
    'al an'' some rest.', 0),
(26037, 0, 0, 0, 0, 0, 0, 0, 0,
    'You amaze me, $n. Well done again.$B$BGive me a moment to cast the proper spell an'' you''ll'
    ' be ready.', 0),
(26038, 1, 1, 0, 0, 0, 0, 0, 0,
    'Malin couldn''t''ve asked a worthier person to come here an'' aid us, $n. You''ve done a grand'
    ' job!$B$BHe''ll be pleased to see what an overwhelming success our mission''s been.', 0),
(26039, 0, 0, 0, 0, 0, 0, 0, 0,
    'Ah!  You activated these shards.  Already I feel more myself!$B$BBut alas, I am still far '
    'from free...', 0),
(26041, 0, 0, 0, 0, 0, 0, 0, 0,
    '<Myzrael speaks through the stone.>$B$BYou have done it!  You opened the Stones of Binding'
    '!  I can feel the shackles about me loosen, and freedom draws ever closer.$B$BYou are a no'
    'ble $c, $N.  My rescuer!', 0),
(26042, 0, 0, 0, 0, 0, 0, 0, 0,
    'You place the rod in the keystone.  And a shudder is felt beneath you...', 0),
(26048, 5, 0, 0, 0, 0, 0, 0, 0,
    'Just in time! The flying machines are starting to mass. Attack is imminent!', 0),
(26049, 0, 0, 0, 0, 0, 0, 0, 0,
    'As the eldritch shackles are placed around the Shards, an unhuman wail is heard from far b'
    'elow.  The scream is followed by a roar.$B$BThe Shards of Myzrael no longer invoke feeling'
    's of warmth and security as they once did.  Now they pulse with an open menace... as if th'
    'e thing beneath them holds ill will toward the surface.', 0),
(26050, 0, 0, 0, 0, 0, 0, 0, 0,
    'The goggles work perfectly now! Well done, $n.', 0),
(26051, 0, 0, 0, 0, 0, 0, 0, 0,
    'Most superb, $n! The Captain will be very pleased! And just wait until word gets back to F'
    'leetmaster Seahorn!', 0),
(26052, 11, 0, 0, 0, 0, 0, 0, 0,
    'So the little gnomes proved their worth after all? I knew we kept those ankle biters aroun'
    'd for a reason!', 0),
(26053, 66, 0, 0, 0, 0, 0, 0, 0,
    'Excellent. The march of the Forsaken continues.', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (26055, 26079, 26081, 26083, 26084, 26093, 26095, 26107, 26108, 26110, 26113, 26114, 26116, 26117, 26145, 26146, 26147, 26148, 26176, 26210, 26211, 26212, 26223, 26224, 26225, 26238, 26240, 26263, 26267, 26268, 26283, 26293, 26294, 26306, 26307, 26308, 26309, 26310, 26324, 26335);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(26055, 1, 0, 0, 0, 0, 0, 0, 0,
    'Nice work out there, $n.$b$bThose scum deserved what they got. While nothin'' will ever bri'
    'ng me ship or me crew back, the death of those naga gives me some solace.', 0),
(26079, 0, 0, 0, 0, 0, 0, 0, 0,
    'Falconcrest and Otto?  Wonderful!$B$BHere is your reward, $n.  I am happy to pay it.', 0),
(26081, 113, 0, 0, 0, 0, 0, 0, 0,
    'The news of your victory satisfies me, $c... a rare sensation. The Dark Lady herself has m'
    'used that our conquest of Lordaeron may be the only way the Forsaken can find true satisfa'
    'ction, and pehaps even relief.$B$BBut it matters not. Our victory is inevitable. For your '
    'loyal service to the Forsaken, I award you in the name of Sylvanas.', 0),
(26083, 0, 0, 0, 0, 0, 0, 0, 0,
    'You friends with Goutgut! Him weird ogre. Smell funny.', 0),
(26084, 1, 0, 0, 0, 0, 0, 0, 0,
    'Throm''ka, $c. If your deeds for the undead are as great as you claim, I am honored to help'
    ' you serve the Horde.', 0),
(26093, 0, 0, 0, 0, 0, 0, 0, 0,
    'Very good, $n.  The last thing we need with the undead looming is a gang of common thieves'
    ' distracting us.', 0),
(26095, 0, 0, 0, 0, 0, 0, 0, 0,
    'Thank you, $n.  We will inform the families of these fallen soldiers that they were killed'
    ' in battle.$B$BIt will be grim news to bear, but it is better than the uncertainty of a mi'
    'ssing loved one.', 0),
(26107, 1, 432, 432, 0, 0, 0, 0, 0,
    'The lethargy that overcame me even after the camps fell was so strong, I refused this gift'
    ' when it was first given to me.$B$BNow, I am proud to do my part in the name of the Horde.', 0),
(26108, 1, 0, 0, 0, 0, 0, 0, 0,
    'As Tor''gan taught me, I transfer the power and the spirit of the raptors into this orb. It'
    ' will imbue our warriors with the fiery strength and intelligence of the raptor.$B$BThe gu'
    'ile of the raptor is yours now as well, $c. Take it with pride, for the Horde!', 0),
(26110, 1, 1, 0, 0, 0, 0, 0, 0,
    'Apothecaries yet again. You think they''d get the message. Let''s see what it is this time..'
    '.', 0),
(26113, 66, 1, 0, 0, 0, 0, 0, 0,
    'Refuge Pointe sent you? Good to know they''re still there.$B$BWe''ve got some interesting th'
    'ings to check into here, $c.', 0),
(26114, 1, 1, 0, 0, 0, 0, 0, 0,
    'The plague took our friends and family, but it was the Forsaken that took Phin. They''re ju'
    'st as bad as the Scourge. I''ll destroy every one of them with my own hands if I have to.$B'
    '$BWhen you''re prepared, come let me know. We''ll get started right away.', 0),
(26116, 2, 1, 1, 0, 0, 0, 0, 0,
    'You''ve done a great service for us, $n. Thank you.$B$BI hope Kin wasn''t too much of a hand'
    'ful down there. She''s very friendly, but can be just as deadly when you''re her enemy.', 0),
(26117, 66, 1, 0, 0, 0, 0, 0, 0,
    'I admit I''m impressed, $c. It''s a small comfort amidst all that''s happened here.$B$BYou ha'
    've fought the undead, struck back against the Horde, and honored the memory of the victims'
    ' of Southshore. On behalf of the kingdom of Stromgarde, I present you with an official com'
    'mendation, and this reward.', 0),
(26145, 66, 0, 0, 0, 0, 0, 0, 0,
    'I am quite impressed, $n.  You have done the Dwarven race a great favor by defending our l'
    'ands.  King Magni Bronzebeard himself would be proud!', 0),
(26146, 66, 0, 0, 0, 0, 0, 0, 0,
    'Well done, $n!  You demonstrated uncanny courage on the battlefield.  Our war against the '
    'Troggs will be won with efforts such as yours.  You have served King Magni well.', 0),
(26147, 66, 0, 0, 0, 0, 0, 0, 0,
    'I knew the second I laid eyes on you, $n, that you would make Ironforge proud.  You have s'
    'erved our people well. I salute you, $n.', 0),
(26148, 66, 0, 0, 0, 0, 0, 0, 0,
    'Most excellent, $n! You have brought hope to Loch Modan. With Grawmug dead, we stand a bet'
    'ter chance of seeing the Troggs eliminated from the land.', 0),
(26176, 1, 0, 0, 0, 0, 0, 0, 0,
    'Glad to hear you''ve been clearing out the troggs. Let''s have a look at this report, and...'
    '$B$B...Is that a beer stain?', 0),
(26210, 5, 1, 0, 0, 0, 0, 0, 0,
    'MON! This is fantastic! With my best lure and the snapjaw population down, the fish will p'
    'ile up.', 0),
(26211, 1, 1, 0, 0, 0, 0, 0, 0,
    'Oh, mon! I can''t thank you enough! Hopefully this here fishing pole will be reward enough '
    'for the job.', 0),
(26212, 1, 1, 0, 0, 0, 0, 0, 0,
    '<Lard takes the huge haunch of meat from you and stuffs it in his face.>$B$BDis hit da spo'
    't! Tanks little one.$B$BLard make you special picnic basket for help Lard.', 0),
(26223, 66, 0, 0, 0, 0, 0, 0, 0,
    'A job well done, $r. The Revantusk thank you for your contribution.', 0),
(26224, 1, 0, 0, 0, 0, 0, 0, 0,
    'You have proven a worthy ally to the Revantusk, $N. Well done.', 0),
(26225, 0, 0, 0, 0, 0, 0, 0, 0,
    'Perfect! I don''t know where I''d get this stuff if it wasn''t for drunk humans repeatedly cr'
    'ashing their ships.$B$BNormally I''d settle down and get ready to haggle with you for an ho'
    'ur, but you''re in luck; I''m too eager to crack these open. Cheers!', 0),
(26238, 0, 0, 0, 0, 0, 0, 0, 0,
    'That will show the Wildhammer to stay away from our lands!$B$BCrazy dwarves should''ve stay'
    'ed in the mountains...', 0),
(26240, 4, 0, 0, 0, 0, 0, 0, 0,
    'Makes all the difference, doesn''t it? That''ll teach those dwarves a lesson.', 0),
(26263, 0, 0, 0, 0, 0, 0, 0, 0,
    'Well done, mon. A fine hero of the Horde you are.', 0),
(26267, 1, 0, 0, 0, 0, 0, 0, 0,
    'It''s good to see you back... and not missing any limbs, either.', 0),
(26268, 1, 0, 0, 0, 0, 0, 0, 0,
    'They''re still intact! There''s a lot of memories in these crate. Let''s see what we''ve got i'
    'n the first one...$B$BHey, banana bread! And it''s still fresh!$B$BHere, mon, I''ll take thi'
    's and you can pick something else.', 0),
(26283, 0, 0, 0, 0, 0, 0, 0, 0,
    'Fascinating... How large did you say it was? I wonder if others could be found intact...$B'
    '$BThis sample is excellent. I''ll be sharing it with my fellow researchers.', 0),
(26293, 1, 6, 0, 0, 0, 0, 0, 0,
    'Busy now. Go away.$B$BWait, what? Hellscream sent you? What - uh - what can I do for you? '
    'Him? Us?', 0),
(26294, 11, 1, 0, 0, 0, 0, 0, 0,
    '<Garrosh laughs.>$B$BInstilled a little discipline in them, did you? Good, good!$B$BEveryo'
    'ne pulls their weight in my Horde, from the smallest peon to the proudest warrior. I toler'
    'ate nothing less.$B$BOur preparations for the invasion are almost complete.', 0),
(26306, 1, 0, 0, 0, 0, 0, 0, 0,
    'Well done, $n! Let the Vilebranch flee in terror from the sight of you!', 0),
(26307, 11, 0, 0, 0, 0, 0, 0, 0,
    'It won''t be long until we''re the only trolls left breathing on these walls.', 0),
(26308, 0, 0, 0, 0, 0, 0, 0, 0,
    'There are none left to oppose the Revantusk! Any stragglers will be quickly taken care of.'
    '$B$BYou''ve done my people a great honor, $n.', 0),
(26309, 1, 1, 0, 0, 0, 0, 0, 0,
    'First the spiders and now this. I can smell the venom in this blood... it''s the same as th'
    'e skitterlings, but stronger.$B$BThe Vilebranch and spiders... there''s some potential here'
    '.', 0),
(26310, 432, 0, 0, 0, 0, 0, 0, 0,
    'Oh yes... I was wise to ask you to get these. How fascinating.$B$BCome here, my pretties. '
    'Into the bag you go.', 0),
(26324, 1, 5, 0, 0, 0, 0, 0, 0,
    'What, another message from Hellscream? His patience is thinner than calf''s hide.$B$BHave y'
    'ou ever worked with goblins before? Everywhere is another hidden cost! Our ships lie half-'
    'assembled and the air fleet is scattered to the winds.$B$BIf this invasion is going to hap'
    'pen, I''m going to need your help.', 0),
(26335, 0, 0, 0, 0, 0, 0, 0, 0,
    '<Here, in excruciating detail, are the blueprints for the Foebreaker.>$B$B<You twist the d'
    'ocuments every which way, trying to make sense of the incomprehensible scribbles, notes, a'
    'nd corrections.>', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (26336, 26337, 26341, 26346, 26357, 26358, 26361, 26363, 26366, 26367, 26368, 26369, 26372, 26374, 26381, 26382, 26384, 26387, 26388, 26406, 26418, 26419, 26428, 26429, 26430, 26432, 26444, 26446, 26448, 26453, 26454, 26455, 26456, 26457, 26462, 26467, 26468, 26469, 26470, 26472);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(26336, 0, 0, 0, 0, 0, 0, 0, 0,
    'Ahoy, $c. Any friend of Skuerto is a friend of mine.$B$BYou''ll find plenty of work needs d'
    'oin'' around here. We''re not sittin'' in this cove twiddlin'' our thumbs by choice.', 0),
(26337, 5, 1, 273, 0, 0, 0, 0, 0,
    'So they were trying to skimp on production costs? Unacceptable!$B$BI''m glad you knocked so'
    'me sense into them. If that foreman makes good on his word, our fleet will be ship-shape i'
    'n time for the invasion.', 0),
(26341, 0, 0, 0, 0, 0, 0, 0, 0,
    '<The shards pulse softly, and a whisper slowly echoes through your head.>$B$BHelp...', 0),
(26346, 274, 0, 0, 0, 0, 0, 0, 0,
    'Say no more, $n. I followed up with an... "old friend" while you were gone. I should''ve kn'
    'own better than to send you to those shards.$B$BWe''ve both made a grave mistake in involvi'
    'ng ourselves in this. Luckily, I "persuaded" my boy Gerrig to tell me what to do if this h'
    'appened.', 0),
(26357, 11, 0, 0, 0, 0, 0, 0, 0,
    'Such a pretty site ta see the enemy''s hopes burnin''...', 0),
(26358, 5, 15, 0, 0, 0, 0, 0, 0,
    '<Fleep wipes her face, plastering an enormous grease smear across her cheek.>$B$BWhat? The'
    ' Captain said WHAT?$B$B<She shakes her pipe wrench threateningly.>$B$BIt''s HIS fault this '
    'big beast of an engine is delayed.', 0),
(26361, 4, 0, 0, 0, 0, 0, 0, 0,
    'Excellent! I should have this here engine samophlanginated within the hour.', 0),
(26363, 0, 0, 0, 0, 0, 0, 0, 0,
    'Dead? All of them, around the altar? And you found these spider idols on them...$B$BA mass'
    ' sacrifice. They threw their lives to Shadra.', 0),
(26366, 1, 0, 0, 0, 0, 0, 0, 0,
    'The look of fear and confusion on his face... this is what he deserved! Let''s make sure al'
    'l the Vilebranch wear the same look.', 0),
(26367, 4, 0, 0, 0, 0, 0, 0, 0,
    'I wish I could have been there to see it, $n! I''ll have to hear the story from Ongo''longo '
    'himself when this is over.', 0),
(26368, 0, 0, 0, 0, 0, 0, 0, 0,
    'Mmm, yes... that old nostalgic smell.$B$BYou''ve done well for the Forsaken, and the Horde.', 0),
(26369, 0, 0, 0, 0, 0, 0, 0, 0,
    'The parts scattered, the keepers separated... I see.$B$BThis is a ritual to summon Shadra.'
    ' They must not have gotten far. It should be destroyed...', 0),
(26372, 5, 0, 0, 0, 0, 0, 0, 0,
    'My airship has engines? At last!$B$BNow we can rip the heavens a new one!$B$BOnce the grou'
    'nd and naval forces are ready, we''re going to light up the skies over the Twilight Highlan'
    'ds.', 0),
(26374, 273, 1, 66, 0, 0, 0, 0, 0,
    'Thank you, $N! Most of my soldiers have already reported for duty, some a little worse for'
    ' the wear.$B$BOne night in Bilgewater makes a hard orc humble.$B$BStill, fresh fighting in'
    ' the Twilight Highlands should restore discipline.', 0),
(26381, 1, 0, 0, 0, 0, 0, 0, 0,
    'I''m pleased, $n. That was quicker than I expected.', 0),
(26382, 0, 0, 0, 0, 0, 0, 0, 0,
    'Good, good. Just put them over there, I''ve got my hands full.', 0),
(26384, 0, 0, 0, 0, 0, 0, 0, 0,
    'Ah, what have we here...$B$BFascinating. Quite fascinating.', 0),
(26387, 0, 0, 0, 0, 0, 0, 0, 0,
    'Now we''ve got a win-win situation. The spiders are going to either starve off, or find som'
    'e dwarves and elves to replenish their larder, since my colleagues and I would make a poor'
    ' meal.', 0),
(26388, 5, 6, 274, 0, 0, 0, 0, 0,
    'This is a disaster, $N!$B$BOur air fleet was decimated. And reports are coming in that our'
    ' navy was attacked - unprovoked - by the Alliance in open water.$B$BAnd what of Hellscream'
    '? Is the Warchief dead?', 0),
(26406, 1, 0, 0, 0, 0, 0, 0, 0,
    'There it is... only one left.', 0),
(26418, 432, 11, 273, 0, 0, 0, 0, 0,
    'Yes... it''s finally time. Shadra will be ours!', 0),
(26419, 0, 0, 0, 0, 0, 0, 0, 0,
    'Excellently done. You have served the Dark Lady well today, $n.$B$BThis virulent blood wil'
    'l supply our armies with all manner of powerful weapons against the disgusting Alliance. W'
    'e will wipe them from these lands.$B$BFor the Horde, of course... and all thanks to you.', 0),
(26428, 1, 2, 1, 0, 0, 0, 0, 0,
    'You stand before me as a figure of vengeance, and I bow down before you in thanks.$B$BWith'
    ' that cow''s death, and knowing that their seed will no longer spread over the face of Azer'
    'oth, I can put my energy into something more lucrative. I hope you looted their farmstead '
    'after you finished them off.', 0),
(26429, 1, 11, 0, 0, 0, 0, 0, 0,
    'The signs of war are upon your garments, and sweat drips from your brow. Good, very good i'
    'ndeed.', 0),
(26430, 0, 0, 0, 0, 0, 0, 0, 0,
    'Welcome to Revantusk, $c. I hope fighting the Witherbark hasn''t exhausted you; the Vilebra'
    'nch are even worse.', 0),
(26432, 3, 0, 0, 0, 0, 0, 0, 0,
    'Welcome, $c. We''re gonna make the Vilebranch regret ever crossin'' us.', 0),
(26444, 2, 1, 0, 0, 0, 0, 0, 0,
    'You have my respect and thanks, $c. Perhaps we''ll be able to create a new home here withou'
    't having to worry about the Burning Legion yet again.', 0),
(26446, 51, 0, 0, 0, 0, 0, 0, 0,
    'Good. Though it may take a great deal of your years for the seedlings to grow into ancient'
    's, in the fullness of time they will aid us in our fight against all of the enemies of Ash'
    'envale.', 0),
(26448, 4, 1, 0, 0, 0, 1000, 0, 0,
    'That''s better!  There''s nothing quite like ridding our world of a demon.  And they make fo'
    'r worthy opponents as well, unlike the weak races of the Alliance.', 0),
(26453, 2, 0, 0, 0, 0, 0, 0, 0,
    'It''s good to see another new arrival here at Forest Song.$B$BVindicator Palanaar is sendin'
    'g as much help as she can muster and each set of hands is appreciated.$B$BTake a look arou'
    'nd, $c. It may not be much now, but with time and help from our night elf allies, we''ll bu'
    'ild a settlement worthy of calling home. There is much to be done here and any help you ca'
    'n provide would be welcome.', 0),
(26454, 1, 0, 0, 0, 0, 0, 0, 0,
    'Wood warped by foul demonic magic is of no use to the draenei at Forest Song. Nothing soun'
    'd can be built with it, but I shall purify it and return it in good time to Architect Nemo'
    's and his people for their use.$B$BSome good will come from this tragedy, after all.', 0),
(26455, 1, 0, 0, 0, 0, 0, 0, 0,
    'Excellent work, $n. There is certainly a latent power here, one that not even constant exp'
    'osure to the corruption of the satyr can dim.$B$BDo you see how it still shines, after all'
    ' these years?', 0),
(26456, 6, 0, 0, 0, 0, 0, 0, 0,
    'Thank you for delivering this report, $c. From what Sentinel Melyria writes, it seems our '
    'worst fears have come to pass. With each advance we make, the Horde appears more determine'
    'd to do as much damage as possible.$B$BWe can''t afford to back down; the fate of our ances'
    'tral lands hangs in the balance. With more people like you on the frontlines, I''m certain '
    'we could triumph.$B$BWill you join our fight? A new front has just opened in Warsong Gulch'
    ' to the south.', 0),
(26457, 11, 5, 6, 0, 0, 0, 0, 0,
    'At last we have sent a message that the orcs won''t dare ignore. Any overseer or foreman wh'
    'o sets foot within the camp to replace Gorthak will feel my wrath!$B$BWe must press our ad'
    'vantage, $n, and never rest until the Warsong Lumber Camp is a distant memory and a glade '
    'of trees stands upon that ground.$B$BNow what was this about explosives...?', 0),
(26462, 4, 0, 0, 0, 0, 0, 0, 0,
    'Not bad for a city-dwellin'' $r. Good show, aye!', 0),
(26467, 0, 0, 0, 0, 0, 0, 0, 0,
    'Judging by the gaping wound in her side, Anilia is on the verge of death.', 0),
(26468, 18, 0, 0, 0, 0, 0, 0, 0,
    'Anilia died? No... that can''t be! It was just yesterday that we were running and playing t'
    'ogether in the woods.$b$bI guess those days are over...', 0),
(26469, 4, 0, 0, 0, 0, 0, 0, 0,
    'Thank you, kind $r. My sister''s spirit is gladdened by your efforts.', 0),
(26470, 2, 0, 0, 0, 0, 0, 0, 0,
    'Well done, $n! With the befouled elemental numbers thinned and Tideress put back into the '
    'lake, we should be able to launch a counter-offensive on Silverwind Refuge.$B$B<The sentin'
    'el frowns a bit, concern washing over her face.>$B$BJust as soon as we''re done with defend'
    'ing the spire....', 0),
(26472, 0, 0, 0, 0, 0, 0, 0, 0,
    'Rest in peace, my friends.$B$B<You can see the sorrow in the druid cat''s eyes.>$B$BI felt '
    'the anguish of the Dor''danil Barrows lessen, and knew that you had completed your task.$B$'
    'BIt was grim work that you did, $n, for the spirits you destroyed were merely victims of t'
    'he Horde''s evil. But with their destruction, let us hope the maddened spirits will finally'
    ' find peace.', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (26475, 26476, 26477, 26478, 26479, 26480, 26483, 26485, 26486, 26490, 26491, 26492, 26496, 26497, 26498, 26515, 26516, 26517, 26518, 26521, 26523, 26524, 26525, 26526, 26528, 26529, 26530, 26531, 26532, 26542, 26546, 26547, 26548, 26558, 26628, 26641, 26643, 26799, 26800, 26801);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(26475, 5, 2, 0, 0, 0, 0, 0, 0,
    'Oh, you found it! Odd... it looks tarnished somehow. I will place the tear in a stew, and '
    'pray that it will cure her.$B$BThank you! Thank you, $n!', 0),
(26476, 6, 0, 0, 0, 0, 0, 0, 0,
    'Oh, Raene sent you? It must be serious indeed.$B$BWhat can I help you with?', 0),
(26477, 1, 0, 0, 0, 0, 0, 0, 0,
    'I''m pleased to see you''re back, $n.', 0),
(26478, 6, 21, 6, 0, 0, 0, 0, 0,
    'You got it? Wonderful for you... and for Raene!$B$BI guess we''ll have to see about reassem'
    'bling it, won''t we?', 0),
(26479, 6, 1, 1, 0, 0, 0, 0, 0,
    'You''ve recreated the rod Teronis had set out to find? That''s wonderful to hear.$B$BShael''d'
    'ryn has been indispensible in her assistance. Teronis would be proud to see his quest is c'
    'ontinuing even after his tragic passing.$B$B<Raene looks over the reconstructed rod with a'
    ' look of approval and thoughts racing behind her eyes.>$B$BNow it is time for us to make u'
    'se of its power to eliminate the enemies of Ashenvale!', 0),
(26480, 0, 0, 0, 0, 0, 0, 0, 0,
    'Yes, yes... you appear as one of my kind, but I care not what you truly are if you can hel'
    'p the furbolg.$B$BThe night elves and now the orcs have visited many atrocities upon my pe'
    'ople.$B$BCorruption runs through our veins, corruption brought down upon us by the pridefu'
    'l night elves and the warlike orcs. They are the ones who did this to our people... They a'
    're the ones I blame for being cast out of my tribe.$B$BAt night I can still see the campfi'
    'res burning in the darkness.', 0),
(26483, 0, 0, 0, 0, 0, 0, 0, 0,
    'Now that''s what I like to hear! Good on ya.', 0),
(26485, 1, 1, 0, 0, 0, 0, 0, 0,
    'Ah, nice an'' fresh. I''ll get those going while you fetch me some more goods then...', 0),
(26486, 0, 0, 0, 0, 0, 0, 0, 0,
    'That''s the stuff! Wouldn''t want any trolls or goblins gettin'' pleasure out of these, now w'
    'ould we!$B$BMaybe I can work a bit of this into my next brew...', 0),
(26490, 0, 0, 0, 0, 0, 0, 0, 0,
    'Look at it! That''ll put some oomph into the mix!', 0),
(26491, 1, 0, 0, 0, 0, 0, 0, 0,
    'It''s good to see you back... and not missing any limbs, either.', 0),
(26492, 1, 0, 0, 0, 0, 0, 0, 0,
    'Looks like it''s still good inside! Huh... is that banana bread? Still fresh!$B$BHere, $gla'
    'd:lass;, take your share of goods.', 0),
(26496, 0, 0, 0, 0, 0, 0, 0, 0,
    'Well met, $N! We''ve got a lot of trolls to kill and only so many hands to do it with!', 0),
(26497, 1, 0, 0, 0, 0, 0, 0, 0,
    'Aye, we''ll have these trolls cleared out yet.', 0),
(26498, 11, 0, 0, 0, 0, 0, 0, 0,
    'It won''t be long until we''re the only dwarves left breathing on these walls.', 0),
(26515, 4, 0, 0, 0, 0, 0, 0, 0,
    'Ain''t that a hoot! Wish I could''ve seen it myself.', 0),
(26516, 0, 0, 0, 0, 0, 0, 0, 0,
    'We''ve cleared straight through ''em! Jintha''Alor is as good as wiped out!', 0),
(26517, 0, 0, 0, 0, 0, 0, 0, 0,
    'Dead? All of them, around the altar? And you found these spider idols on them...$B$BIt''s S'
    'hadra. The Spider Loa! They''re trying to tap her power!', 0),
(26518, 1, 0, 0, 0, 0, 0, 0, 0,
    'That''s one ugly mug. Maybe he was takin'' other heads tryin'' to find a prettier one!', 0),
(26521, 11, 0, 0, 0, 0, 0, 0, 0,
    'The elements dance, and fire consumes. Let the flame show ''em the cost of their wickedness'
    '!', 0),
(26523, 432, 0, 0, 0, 0, 0, 0, 0,
    'By Kurdan''s beard... these don''t look like any spiders I''ve seen before. Dark magic''s at w'
    'ork here.', 0),
(26524, 1, 1, 0, 0, 0, 0, 0, 0,
    'This isn''t just blood... it''s venom!$B$BSpiders... venom... I hope I''m wrong about my hunc'
    'hes here, $n.', 0),
(26525, 1, 0, 0, 0, 0, 0, 0, 0,
    'Good riddance. May those horrid things never walk these lands again.', 0),
(26526, 0, 0, 0, 0, 0, 0, 0, 0,
    'A tablet! If I can read this... this is a ritual to summon Shadra herself into this world,'
    ' and a list of the idols needed.$B$BYou''ve done a good job slaying the keeper and getting '
    'ahold of this, $n.', 0),
(26528, 1, 0, 0, 0, 0, 0, 0, 0,
    'Well done, $n. We''ll be knockin'' on this bug''s door in no time.', 0),
(26529, 1, 0, 0, 0, 0, 0, 0, 0,
    'There it is... only one left, $glad:lass;.', 0),
(26530, 432, 0, 0, 0, 0, 0, 0, 0,
    'This is it, $glad:lass;! We''re ready!', 0),
(26531, 0, 0, 0, 0, 0, 0, 0, 0,
    'Talonaxe and the boys are right behind. Let''s do this!', 0),
(26532, 0, 0, 0, 0, 0, 0, 0, 0,
    'You''ve done a great thing for the Wildhammer today, $n. I wish Falstad could''ve been here '
    'for that.$B$BOn behalf of the whole clan, I''d like to repay you for keeping these lands fr'
    'ee from that foul shadow. You''ve earned this reward.', 0),
(26542, 1, 0, 0, 0, 0, 0, 0, 0,
    'Welcome to Aerie Peak, $n. On behalf of High Thane Falstad, I thank ye for comin'' to help '
    'us.', 0),
(26546, 1, 11, 0, 0, 0, 0, 0, 0,
    'Treat them with respect, and they''ll treat you with it as well.$B$BGive ''em guff and you''l'
    'l be out an eye!', 0),
(26547, 1, 0, 0, 0, 0, 0, 0, 0,
    'Much appreciated, $n.', 0),
(26548, 0, 0, 0, 0, 0, 0, 0, 0,
    'Good to see you out here! Let''s get to it.', 0),
(26558, 0, 0, 0, 0, 0, 0, 0, 0,
    'Marnal draws close... and Shadra even closer. Prepare for bloodshed.', 0),
(26628, 4, 0, 0, 0, 0, 0, 0, 0,
    'We survived the attack!$b$bWe could not have done it without you, $n.$b$bWe''ll be heading '
    'out as soon as the tide rises. If you weren''t such a promising hero I''d offer you a place '
    'on my crew. But I can tell you have bigger fish to fry.$b$bEven if you are a puny $r....', 0),
(26641, 0, 0, 0, 0, 0, 0, 0, 0,
    'I''ll see these are burnt to ash right away, and scattered to the winds for good measure.', 0),
(26643, 0, 0, 0, 0, 0, 0, 0, 0,
    'A grim task for sure, $n, but it''ll keep the spiders left alive from recovering. I thank y'
    'ou.', 0),
(26799, 0, 0, 0, 0, 0, 0, 0, 0,
    'Not even the power of the val''kyr was enough to save these creatures.  They were doomed fr'
    'om the beginning.$b$bI have obtained some equipment for you, $N.  It''s not much, but it wi'
    'll help.  Please, take your pick.', 0),
(26800, 0, 0, 0, 0, 0, 0, 0, 0,
    'Great work $N.  I knew you weren''t useless.$b$bHere, take one of these.  We deathguards ha'
    've piles of these things just sitting around.', 0),
(26801, 1, 0, 0, 0, 0, 0, 0, 0,
    'You''re growing in strength, $n.  I''ve seen your type before.  You will be moving out of De'
    'athknell and on to greater things before long.  Just make sure you don''t lose sight of whe'
    're you started.$b$bYou have much to accomplish, $c.', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (26802, 26890, 26894, 26909, 26911, 26912, 26920, 26921, 26922, 26923, 26924, 26925, 26926, 26930, 26931, 26933, 26934, 26935, 26936, 26937, 26938, 26952, 26953, 26954, 26955, 26956, 26957, 26964, 26965, 26978, 26979, 26989, 26999, 27002, 27011, 27012, 27013, 27017, 27026, 27028);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(26802, 1, 0, 0, 0, 0, 0, 0, 0,
    'Thank you, $n. This armor should help you out.$b$bHopefully, it should do you more good th'
    'an the last one to wear it...', 0),
(26890, 1, 1, 0, 0, 0, 0, 0, 0,
    'Excellent! These will do nicely. Here''s a reward for your hard work.', 0),
(26894, 1, 0, 0, 0, 0, 0, 0, 0,
    'Did Commander Grimfang send you? I''ve asked him to find suitable recruits to aid me here.', 0),
(26909, 0, 0, 0, 0, 0, 0, 0, 0,
    '<The shards pulse softly, and a whisper slowly echoes through your head.>$B$BHelp...', 0),
(26911, 274, 0, 0, 0, 0, 0, 0, 0,
    'I know, $n. I should not have sent you.$B$BForgive me... the whispers of the past are some'
    'times too strong.', 0),
(26912, 0, 0, 0, 0, 0, 0, 0, 0,
    'As the eldritch shackles are placed around the Shards, an unhuman wail is heard from far b'
    'elow.  The scream is followed by a roar.$B$BThe Shards of Myzrael no longer invoke feeling'
    's of warmth and security as they once did.  Now they pulse with an open menace... as if th'
    'e thing beneath them holds ill will toward the surface.', 0),
(26920, 396, 0, 0, 0, 0, 0, 0, 0,
    'It''s about time you arrived, $c.', 0),
(26921, 1, 0, 0, 0, 0, 0, 0, 0,
    'You may not act quickly, but at least you do not fail me.$b$bVery well.  I will have a mor'
    'e important task for you, $N, when the time is right.', 0),
(26922, 1, 1, 0, 0, 0, 0, 0, 0,
    'These grenades are all explosives, nothing more.  Even as a member of the Royal Apothecary'
    ' Society, I recognize that some problems are not solved by throwing more plague at them.', 0),
(26923, 396, 0, 0, 0, 0, 0, 0, 0,
    'With the behemoths out of the way, our victory against the Scourge is inevitable.$b$bOur c'
    'urrent chances against the Alliance aren''t quite as favorable... but that''s no concern of '
    'yours.  Not yet, anyhow.', 0),
(26924, 396, 0, 0, 0, 0, 0, 0, 0,
    'Excellently done, $N.  And now, with the leader of the Scourge forces eliminated from Ando'
    'rhal, we bide our time.', 0),
(26925, 0, 0, 0, 0, 0, 0, 0, 0,
    'Araj dead... this is good.  The Royal Apothecary Society has done its part.  As have you, '
    '$N.', 0),
(26926, 0, 0, 0, 0, 0, 0, 0, 0,
    'Word arrived shortly before you did, $N.  With the Scourge ejected from Andorhal, the Fors'
    'aken has cemented its foothold in Lordaeron.', 0),
(26930, 6, 1, 0, 0, 0, 0, 0, 0,
    'Burning bodies?  No survivors?  I guessed correctly.$b$bAll the better!  We''re better off '
    'without the Scarlet taint upon Lordaeron.  They epitomized all the worst things about huma'
    'ns.', 0),
(26931, 1, 0, 0, 0, 0, 0, 0, 0,
    'It''s a relief to have those hunters out of the way.  We''re not done killing Alliance, howe'
    'ver...', 0),
(26933, 4, 0, 0, 0, 0, 0, 0, 0,
    'Ha ha!  I hope that they come back as zombies.', 0),
(26934, 1, 0, 0, 0, 0, 0, 0, 0,
    'Glorious!  This is the last bit I need.$b$bActually, stick around, $n.  Let me tell you a '
    'little bit more about our plan.', 0),
(26935, 2, 0, 0, 0, 0, 0, 0, 0,
    'Welcome to Northridge, $c.', 0),
(26936, 1, 22, 22, 0, 0, 0, 0, 0,
    'Felstone is cleared and the bombs are set.  I hope you''re ready.  I recommend covering you'
    'r ears.$b$b<Derrington looks down and places his finger on an ignition switch.>$b$bEVERYBO'
    'DY, PREPARE FOR IGNITION!  IN 3...$b$b2....$b$b1...', 0),
(26937, 1, 0, 0, 0, 0, 0, 0, 0,
    'I am able to communicate with you through the Val''kyr, $N.  You have done well.$b$bRemain '
    'on Felstone Field.  We must now teach these newly-converted Forsaken how to fight.', 0),
(26938, 1, 1, 0, 0, 0, 0, 0, 0,
    'When Koltira gives his word, I will bring these val''kyr into Andorhal.  We will win.  And '
    'yet another piece of Lordaeron will fall to the might of the Forsaken.', 0),
(26952, 1, 0, 0, 0, 0, 0, 0, 0,
    'Welcome, $c.  As you can see, our camp is a joint expedition between Argent Crusade member'
    's and Cenarion Circle druids, but we welcome all who wish to help heal the land.', 0),
(26953, 0, 0, 0, 0, 0, 0, 0, 0,
    'It looks like Zen''Kiki is still having a little bit of trouble with his shapeshifting.', 0),
(26954, 1, 6, 1, 0, 0, 0, 0, 0,
    'Now we''re getting somewhere.  How many birds did Zen''Kiki end up killing?$b$bNone?  You ki'
    'lled them all yourself?$b$bAlright, I suppose we''ll have to find another use for him then.'
    '  I will let you know when the time is right.', 0),
(26955, 1, 1, 2, 0, 0, 0, 0, 0,
    'By the grace of the Earthmother, he''s done it!  Thank you, $N!$b$bI admit, I had nearly gi'
    'ven up hope on Zen''Kiki.  It is only due to your patience and diligence that he has come i'
    'nto his own as a druid and member of the Cenarion Circle.  And that''s without even mention'
    'ing the good you''ve done for nature.$b$bYou have my admiration and respect.', 0),
(26956, 2, 0, 0, 0, 0, 0, 0, 0,
    'Thank you for your help, $N.  I know that picking vegetables isn''t the most heroic task im'
    'aginable, but even the humblest tasks have their rewards.', 0),
(26957, 1, 274, 0, 0, 0, 0, 0, 0,
    'It would appear that I arrived before you, $N.$b$bField Agent Kaartish gave me the details'
    ' about my old home.  It seems my battles with the Scourge aren''t quite over yet.', 0),
(26964, 5, 21, 0, 0, 0, 0, 0, 0,
    'Most excellent! A new recruit has arrived. There is much to do... much to do I say.', 0),
(26965, 274, 1, 273, 0, 0, 0, 0, 0,
    'Well that was unexpected. I am not one to doubt our Warchief, but...$B$BNevermind! We have'
    ' work to do. I''m sure the Dark Lady and the Warchief will get this all worked out.', 0),
(26978, 4, 6, 22, 22, 0, 0, 0, 0,
    '<Dithers practically glimmers with excitement.>$b$bThe drums are placed?  In their positio'
    'ns?$b$bVery well then, I will give the word to the High Executor.  When the time is ready,'
    ' he will be the one to press the ignition switch.', 0),
(26979, 2, 0, 0, 0, 0, 0, 0, 0,
    '$N.  The Dark Lady watches over you.', 0),
(26989, 1, 5, 21, 21, 0, 0, 0, 0,
    '$Nnub has returned! And in one piece!$B$BDefender of Silverpine! Redeemer of the Horde! $N'
    'nub, your bravery must be rewarded!', 0),
(26999, 2, 1, 0, 0, 0, 0, 0, 0,
    'This will be more than enough, $N.  Now, I will need some time to perform my studies.', 0),
(27002, 0, 0, 0, 0, 0, 0, 0, 0,
    '$N.  It is truly a pleasure.$b$bI know you are young, and still training, but I''ve had my '
    'eye on you.  We among the Argent Crusade are always looking for promising new recruits, an'
    'd you have indeed shown great promise.  I have no immediate tasks for you, but merely wish'
    'ed to meet you in person, and see for myself what type of $r you really were.$b$bFor the t'
    'ime being, the amenities of Hearthglen are yours to enjoy.  I look forward to our next mee'
    'ting, $N.  You are dismissed.', 0),
(27011, 396, 6, 0, 0, 0, 0, 0, 0,
    'I''ll just put this back over in the lumber stores outside.  Nathaniel probably won''t even '
    'notice it was missing.', 0),
(27012, 1, 1, 0, 0, 0, 0, 0, 0,
    'Thank you, $N.  I''ll be throwing these in the fire.  We don''t want those gnolls just sneak'
    'ing in and stealing them back.', 0),
(27013, 2, 0, 0, 0, 0, 0, 0, 0,
    'I feel a bit more relieved, $N.  Thank you.', 0),
(27017, 0, 0, 0, 0, 0, 0, 0, 0,
    'This... Gloria used to read from this prayer book every night!  How had I forgotten?  She '
    'was so devout, $N.$b$b<Del''s eyes turn to the finger painting.>$b$bOh...$b$bThis painting.'
    '.. my daughter, Andrea... she loved to... to paint...', 0),
(27026, 1, 273, 0, 0, 0, 0, 0, 0,
    'Okay, yes, I have already been informed that bobcats are much smaller than I was assuming.'
    ' But that''s still pretty dangerous for gnomes!$B$BYou''ve done a good thing for the safety '
    'of this lodge, $n!', 0),
(27028, 1, 0, 0, 0, 0, 0, 0, 0,
    'Lovely specimens you''ve got there! Here''s my wager, $glad:lass;.', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (27032, 27033, 27034, 27035, 27036, 27037, 27039, 27053, 27054, 27055, 27057, 27065, 27069, 27073, 27074, 27075, 27077, 27078, 27082, 27083, 27084, 27085, 27086, 27087, 27088, 27089, 27090, 27093, 27094, 27095, 27096, 27115, 27116, 27117, 27144, 27151, 27152, 27153, 27154, 27155);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(27032, 0, 0, 0, 0, 0, 0, 0, 0,
    '<The Skystrider sits silent, its chance to fly gone. An obvious hatch on the front is mark'
    'ed "SRW".>', 0),
(27033, 0, 0, 0, 0, 0, 0, 0, 0,
    'Perfect! Now that I''ve perfected the wing balance and have all the parts I need, all we ne'
    'ed is a pilot.', 0),
(27034, 0, 0, 0, 0, 0, 0, 0, 0,
    'I don''t care about my father and his silly inventions! It''s all just nonsense!', 0),
(27035, 0, 0, 0, 0, 0, 0, 0, 0,
    'You did it? You did! You fought them and won!$B$BThere''s hope after all...', 0),
(27036, 0, 0, 0, 0, 0, 0, 0, 0,
    'Er... what''s this? A bear''s head, by the looks of it.$b$b<He runs a finger along his scar '
    'unconsciously.>$b$bWell, that''s quite an interesting kill you have yourself there. Couldn'''
    't be that bear from back then...$b$b<He trails off then starts to visibly shake.>$b$bOh, t'
    'ake that away take it away! Get that grisly thing out of here!', 0),
(27037, 11, 1, 0, 0, 0, 0, 0, 0,
    'Thanks for helping me out with my little plan, $n. I''ve been itching for months to get bac'
    'k at that snooty, stuck-up boy, and I''d say we did a pretty good job! Here, have this, you'
    '''ve earned it.', 0),
(27039, 0, 0, 0, 0, 0, 0, 0, 0,
    'Belmont gets a little nervous and sends some newbie to look for me? Listen, I''ve been stak'
    'ing out the old Ivar cottage from inside this outhouse for three days. Your presence threa'
    'tens the whole damn operation!$B$BThere''s no time to explain. We have to act now or this m'
    'ission will be compromised.', 0),
(27053, 0, 0, 0, 0, 0, 0, 0, 0,
    'Cauldron Lord Soulwrath''s key disintegrates as it touches the lock on the access panel at '
    'the base of the cauldron''s platform.  A slight clanking noise is heard within, and the acc'
    'ess panel swings open to reveal more viscous toxins within the cauldron''s framework.$B$BTh'
    'ere is a small spigot that the bottle fits well enough under, allowing you to draw a sampl'
    'e for Field Agent Kaartish back at the Menders'' Stead.', 0),
(27054, 1, 0, 0, 0, 0, 0, 0, 0,
    'The orders in Malicia''s possession incriminate Darkmaster Gandling of the Scholomance, but'
    ' they also conceal another important bit of information.', 0),
(27055, 2, 1, 4, 0, 0, 0, 0, 0,
    'You have gone above and beyond, $N.  Not only have we set back the Cult of the Damned in t'
    'heir crusade to re-plague the plaguelands, but you have uncovered another set of dire plan'
    's: they continue to re-animate the dead!$b$bYour name will definitely be mentioned when th'
    'is information is presented to Highlord Fordring, $N.  You have my thanks, and the blessin'
    'g of the Argent Crusade.', 0),
(27057, 1, 1, 0, 0, 0, 0, 0, 0,
    'Good work.  One moment please...$b$b<The draenei takes a moment to compare your sample wit'
    'h a sample he presumably had distilled earlier.>$b$bYes, this appears to be the same corru'
    'ption that is affecting the wildlife.  With this knowledge, and with your combat expertise'
    ', we may have the power to stop this.', 0),
(27065, 0, 0, 0, 0, 0, 0, 0, 0,
    'This fiasco may go down as one of the biggest embarrassments in the history of naval warfa'
    're. How did this happen? Drunk happened. That''s how.', 0),
(27069, 0, 0, 0, 0, 0, 0, 0, 0,
    'Within these crates are held STEEL THUNDER! With our weaponry returned we might have a cha'
    'nce to redeem ourselves.', 0),
(27073, 25, 1, 11, 0, 0, 0, 0, 0,
    'Looks as if you really gave those worgen a beating and, in the process, lifted the "shame '
    'haze" they cast over us. Perhaps the sea dogs will quit drinkin'' now.$B$BWho am I kidding?'
    '$B$BHah!', 0),
(27074, 1, 0, 0, 0, 0, 0, 0, 0,
    'You hit the twilight camp at the center of the lake? Not bad, $glad:lass;!$B$BIf you''re re'
    'ady to take the fight right to their doorstep, I''ve got your chance.', 0),
(27075, 25, 0, 0, 0, 0, 0, 0, 0,
    'It may look grim, but we''ll win with your help, $n. They won''t keep the dwarves down.', 0),
(27077, 0, 0, 0, 0, 0, 0, 0, 0,
    'Shame that these half-formed things are too brittle and warped to be used for some weapons'
    ' of our own. But it''s thanks to you that we had the chance to get them out before they set'
    '. I''m not about to complain.', 0),
(27078, 0, 0, 0, 0, 0, 0, 0, 0,
    'You''ve done it! We may not have stopped the cult dead, but we''ve shown them we''re not easy'
    ' pickings and given them a welt to prove it.$B$BTake this with my gratitude, and try not t'
    'o blush if anyone in Thelsamar calls you "hero"!', 0),
(27082, 5, 1, 0, 0, 0, 0, 0, 0,
    'Excellent! Now to prepare the "meal."', 0),
(27083, 396, 0, 0, 0, 0, 0, 0, 0,
    'Thassarian and the humans made their move.  I thought I had an agreement with Thassarian..'
    '. but I suppose this will do.', 0),
(27084, 396, 396, 0, 0, 0, 0, 0, 0,
    'Merely a dent in their numbers... but the sight of their fellow men falling from the skies'
    ' surely weakened their resolve.', 0),
(27085, 1, 0, 0, 0, 0, 0, 0, 0,
    'You fight well, $N.  I wish I had your ability... and your bravery.', 0),
(27086, 1, 0, 0, 0, 0, 0, 0, 0,
    'Well done.  With them out of the way, I have no more excuses.$b$bSoon, I must battle Thass'
    'arian, for honor and for Andorhal.', 0),
(27087, 274, 1, 0, 0, 0, 0, 0, 0,
    'You won''t be taking me anywhere, $N.$b$bWhile Koltira prances about with his playmate, Tha'
    'ssarian, I plan to win this battle.  Then I''ll make Koltira suffer for his weakness.$b$bDo'
    'n''t believe me?  Fine, I''ll let you in on a little secret...', 0),
(27088, 11, 25, 0, 0, 0, 0, 0, 0,
    '<Apothecary Wormcrud laughs maniacally.>$B$BWas there ever any doubt? An ettin is no match'
    ' for science!', 0),
(27089, 0, 0, 0, 0, 0, 0, 0, 0,
    'This is the body of Lurid, Thassarian''s trusted knight.  With Thassarian nowhere to be fou'
    'nd, it would seem that the Alliance forces have withdrawn.$b$bThe Forsaken have won the ba'
    'ttle for Andorhal.', 0),
(27090, 1, 0, 0, 0, 0, 0, 0, 0,
    'See?  All it took was a little help from the val''kyr.  These creatures are turning to be m'
    'uch more helpful than I had first thought.$b$bNow, on to other matters.', 0),
(27093, 0, 0, 0, 0, 0, 0, 0, 0,
    'Lok''tar, $N! Once the ale wears off my orcs will be ready!', 0),
(27094, 5, 1, 66, 0, 0, 0, 0, 0,
    'You rescued our orcs and killed the Skitterweb matriarch? We owe you a great debt of grati'
    'tude. You''ve saved us all from certain execution, $N. I''m sure we can rouse these drunken '
    'idiots now.', 0),
(27095, 0, 0, 0, 0, 0, 0, 0, 0,
    'The root of this evil must be found and destroyed! The Skitterweb matriarch must be nearby'
    '. No doubt hiding in the nearby cave!', 0),
(27096, 0, 0, 0, 0, 0, 0, 0, 0,
    '<Sylvanas raises an eyebrow.>$B$BSo the orcs are in order?$B$B<Sylvanas reads the commenda'
    'tion letter.>$B$BRecovered their supplies? Killed a dozen worgen? Toppled an ettin? Freed '
    'their soldiers and destroyed the Skitterweb matriarch?$B$BI say this rarely, $N, but I am '
    'impressed. Perhaps your ability matches your aspirations. We shall see, for now you will b'
    'e tested!', 0),
(27115, 0, 0, 0, 0, 0, 0, 0, 0,
    'It''s working! My father brought it!', 0),
(27116, 0, 0, 0, 0, 0, 0, 0, 0,
    'What in blazes WAS that? A flying mechanostrider?$B$BYou know what, I don''t want to know. '
    'I''m just going to pretend that didn''t happen, and we''ll be all nice and businesslike.', 0),
(27117, 396, 0, 0, 0, 0, 0, 0, 0,
    'Excellently done, $N.', 0),
(27144, 274, 1, 1, 0, 0, 0, 0, 0,
    'I have nothing against the Knights of the Ebon Blade, but Koltira needs to be reminded who'
    ' he works for now.  His loyalty must lie with the Horde.$b$bOr, more specifically, the For'
    'saken.$b$bI wouldn''t plan on seeing Koltira anytime soon.  Now that I have him... you can '
    'rest assured that any bonds he may have had with that Alliance scum will be thoroughly bro'
    'ken.', 0),
(27151, 1, 0, 0, 0, 0, 0, 0, 0,
    'I must admit, $N... I have been using my mind vision spell to keep tabs on you.  And I mus'
    't say... the number of gnolls you found on the trail is truly staggering!', 0),
(27152, 1, 0, 0, 0, 0, 0, 0, 0,
    'Gnolls and necromancy... what a surprise!  And I thought that, here in the Western Plaguel'
    'ands, we had put these dark days behind us.$b$b<You sense Daria''s eyes focusing on somethi'
    'ng on the ground.>$b$bWait... what is THAT?', 0),
(27153, 1, 0, 0, 0, 0, 0, 0, 0,
    'Did you notice, $N?  Many names were mentioned, but one name was mentioned far more than t'
    'he others.$b$bBisp.', 0),
(27154, 0, 0, 0, 0, 0, 0, 0, 0,
    'I suppose that we can take his aggression as an admission of guilt.  You alright, $N?', 0),
(27155, 0, 0, 0, 0, 0, 0, 0, 0,
    'I''m already aware of your actions, $N.  I welcome you into my town, give you my blessing, '
    'and what do you do?$b$bYou slay the traitor that we''ve been hunting down for weeks.  Well '
    'done.  Your heroism is budding much earlier than even I had anticipated.', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (27156, 27157, 27158, 27159, 27160, 27161, 27162, 27163, 27164, 27165, 27166, 27167, 27168, 27170, 27172, 27173, 27174, 27175, 27181, 27197, 27198, 27199, 27201, 27202, 27204, 27205, 27206, 27226, 27231, 27232, 27290, 27322, 27333, 27342, 27349, 27364, 27367, 27370, 27371, 27373);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(27156, 1, 24, 1, 0, 0, 0, 0, 0,
    'I''m just looking over my paperwork here, and it says that we were expecting a $g FEMALE: M'
    'ALE; $r $c.  You''re not, umm...$b$b<Lieutenant Myner looks at you awkwardly.>$b$bNever min'
    'd.  It would appear that you are not the person that I originally hired, but you did a goo'
    'd job.  So I''m going to pay you anyhow.', 0),
(27157, 4, 0, 0, 0, 0, 0, 0, 0,
    'Nice work!  In retrospect, I''m glad that other $r $c never showed up... you''ve proven to b'
    'e all the help I need.', 0),
(27158, 4, 0, 0, 0, 0, 0, 0, 0,
    'It''s about time you arrived, $c.', 0),
(27159, 1, 0, 0, 0, 0, 0, 0, 0,
    'You may not act quickly, but at least you do not fail me.$b$bVery well.  I will have a mor'
    'e important task for you, $N, when the time is right.', 0),
(27160, 396, 0, 0, 0, 0, 0, 0, 0,
    'Abominations... strong.$b$b$N... stronger.', 0),
(27161, 1, 1, 0, 0, 0, 0, 0, 0,
    'These grenades are all explosives, nothing more.  I may not be a goblin engineer... but I '
    'still understand the value of being able to just explode things every once in a while.', 0),
(27162, 396, 0, 0, 0, 0, 0, 0, 0,
    'Excellently done, $N.  And now, with the leader of the Scourge forces eliminated from Ando'
    'rhal, we bide our time.', 0),
(27163, 396, 0, 0, 0, 0, 0, 0, 0,
    'Excellently done, $N.', 0),
(27164, 396, 0, 0, 0, 0, 0, 0, 0,
    'Araj dead... this is good.  That gnome has done his part in winning this war.  As have you'
    ', $N.', 0),
(27165, 0, 0, 0, 0, 0, 0, 0, 0,
    'Word arrived shortly before you did, $N.  With the Scourge ejected from Andorhal, we are o'
    'ne step closer to retaking Lordaeron.', 0),
(27166, 0, 0, 0, 0, 0, 0, 0, 0,
    'I will have my fletchers get to work on these.$b$bI''m glad to see you being so useful righ'
    't away, $N.  Perhaps later I will have some more exciting tasks for you.', 0),
(27167, 0, 0, 0, 0, 0, 0, 0, 0,
    'You hunt like a true $c.  Even if we can''t set up our homesteads... at least we can still '
    'eat.', 0),
(27168, 2, 0, 0, 0, 0, 0, 0, 0,
    'Hopefully most of them passed on peacefully.  I thank you, $N.', 0),
(27170, 0, 0, 0, 0, 0, 0, 0, 0,
    'Scattered all over the bottom level of the crypt, you find shattered crates that once held'
    ' weapons and armor.$b$bIt appears that somebody got here before you did.', 0),
(27172, 1, 0, 0, 0, 0, 0, 0, 0,
    'Well, now that you''re here, we''ll gladly take that armor off your hands.$b$bYou can keep t'
    'he weapons, though.  These men wouldn''t know which end to hold.', 0),
(27173, 1, 273, 0, 0, 0, 0, 0, 0,
    'You fight well, $r.  My men could stand to learn a few moves from an experienced $c like y'
    'ou.', 0),
(27174, 1, 1, 0, 0, 0, 0, 0, 0,
    'We can handle things from here.  I thank you for your help, $N.$b$bI assume that when we n'
    'ext meet, it will be in battle.  Take care of yourself until then.  We''ll need all the hel'
    'p we can get.', 0),
(27175, 1, 0, 0, 0, 0, 0, 0, 0,
    'Welcome, $c.  As you can see, our camp is a joint expedition between Argent Crusade member'
    's and Cenarion Circle druids, but we welcome all who wish to help heal the land.', 0),
(27181, 1, 25, 0, 0, 0, 0, 0, 0,
    '<The Banshee Queen''s voice invades your thoughts.>$B$BYou have avenged the fallen, $N, but'
    ' there is more to be done.', 0),
(27197, 396, 0, 0, 0, 0, 0, 0, 0,
    'Word has it that you helped those farmers arm themselves.  Well, now they''ve initiated the'
    ' attack without my order!  They''ve forced my hand.$b$bThe battle has resumed.  This time, '
    'we fight the Forsaken... and I fight Koltira, my old brother of the Ebon Blade.', 0),
(27198, 1, 0, 0, 0, 0, 0, 0, 0,
    'You fight well, $n.  I wish I had your ability... and your bravery.', 0),
(27199, 1, 0, 0, 0, 0, 0, 0, 0,
    'Well done.  With them out of the way, I have no more excuses.$b$bSoon, I must battle Kolti'
    'ra, for honor and for Andorhal.', 0),
(27201, 1, 0, 0, 0, 0, 0, 0, 0,
    'For every val''kyr you slay, you save dozens of our men... and prevent the Forsaken forces '
    'from growing.$b$bStill, they press on.  We may not win this battle after all.', 0),
(27202, 1, 1, 0, 0, 0, 0, 0, 0,
    'You fought valiantly, but we''re getting nowhere.  Every body that falls just fuels their f'
    'orces.', 0),
(27204, 1, 0, 0, 0, 0, 0, 0, 0,
    'I watched your victory from below.  Well-fought, but ultimately, it was for naught.$b$bThe'
    ' val''kyr and the Forsaken press on; soon, they will overtake us.  We have lost Andorhal.', 0),
(27205, 5, 274, 0, 0, 0, 0, 0, 0,
    'Val''kyr?  Koltira brought val''kyr to this fight?  Has he gone mad?$b$bNo, this is not Kolt'
    'ira''s work.  This was Sylvanas.', 0),
(27206, 1, 1, 0, 0, 0, 0, 0, 0,
    'Lost?  No... next, they''ll be coming for Chillwind, I suppose.  This was a major strategic'
    ' blow to the Alliance''s plans for Lordaeron.$b$bVery well.  I will report the results of t'
    'his battle to King Wrynn.  I don''t expect him to be happy.', 0),
(27226, 5, 1, 1, 0, 0, 0, 0, 0,
    'A-HA! I knew it! Lesson learned, I suppose. We will not fail again. I will be sure to have'
    ' some ale on hand at the front lines.', 0),
(27231, 0, 0, 0, 0, 0, 0, 0, 0,
    '<Hatchet''s communication device crackles.>$B$BHatchet here, are they all dead?', 0),
(27232, 0, 0, 0, 0, 0, 0, 0, 0,
    'Though you killed a large number of the newly turned worgen, many more are sure to appear.'
    ' Still, their assault will have softened. Well done, $N!', 0),
(27290, 5, 1, 274, 0, 0, 0, 0, 0,
    'Well if it isn''t $Nnub!$B$BI hope you''re ready for battle, because that''s all you''ll find '
    'in this hellhole. We''re at the heart of contested territory and these worgen mongrels won'''
    't give an inch!', 0),
(27322, 1, 273, 0, 0, 0, 0, 0, 0,
    'That towering behemoth has killed hundreds of Forsaken soldiers. You''ve done a great thing'
    ', $N.', 0),
(27333, 0, 0, 0, 0, 0, 0, 0, 0,
    'If I could still breathe I''d let out a sigh of relief.$B$BDon''t get too comfortable, thoug'
    'h, $N, your mission here has just begun.', 0),
(27342, 1, 1, 1, 0, 0, 0, 0, 0,
    '<Belmont takes the wolfsbane from you.>$B$BGood. Now just do as Forward Commander Onslaugh'
    't commands. Try your best to fit in with the rest of the soldiers. We don''t want the Gilne'
    'as Liberation Front to get suspicious.$B$BOh, you didn''t know they were watching us? Right'
    ' now there are five different worgen spies looking down on our position. Just be calm and '
    'follow orders. I''ll let you know when we are ready to proceed.', 0),
(27349, 0, 0, 0, 0, 0, 0, 0, 0,
    '<The F.C.D. crackles with static.>$B$BDreadwatch is lost? This is bad, $N. Real bad.$B$BIf'
    ' Dreadwatch is compromised it means we''ve lost Gilneas City.', 0),
(27364, 0, 0, 0, 0, 0, 0, 0, 0,
    '<The F.C.D. crackles with electricity.>$B$BAn Alliance armada is en route? How could this '
    'have happened?$B$B<Forward Commander Onslaught cuts out for a moment. You hear worgen howl'
    'ing in the background.>$B$BYou''ve got to hurry, $N. We''re being overrun up here at Forward'
    ' Command.', 0),
(27367, 0, 0, 0, 0, 0, 0, 0, 0,
    '$g Tarenar?: Fiona?;  Is that you?$b$bWhoever you are, would you mind helping me out of th'
    'is thing?', 0),
(27370, 1, 0, 0, 0, 0, 0, 0, 0,
    'I''ve found them, $r.  The Scourge.  How I''ve longed for this day.', 0),
(27371, 0, 0, 0, 0, 0, 0, 0, 0,
    'Five should be good enough.$b$bYikes, look at the time!  I need to head back to camp.', 0),
(27373, 1, 0, 0, 0, 0, 0, 0, 0,
    'Hope the ride wasn''t too bumpy for you.$b$bHave a look around the tower while the horses r'
    'est.  It''s no Light''s Hope Chapel, but I''m sure you can find some way to keep yourself bus'
    'y.', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (27381, 27382, 27383, 27385, 27386, 27387, 27389, 27390, 27391, 27392, 27398, 27399, 27401, 27405, 27420, 27421, 27432, 27438, 27448, 27450, 27455, 27456, 27457, 27458, 27459, 27460, 27461, 27462, 27463, 27464, 27465, 27466, 27467, 27476, 27477, 27478, 27479, 27480, 27483, 27484);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(27381, 6, 1, 0, 0, 0, 0, 0, 0,
    'Argus Highbeacon... that old guy on the top of the tower?  Great!$b$bA man his age must ha'
    've been in the Argent Crusade for a long time.  Maybe he can put in the good word for us a'
    't Light''s Hope.', 0),
(27382, 2, 1, 0, 0, 0, 0, 0, 0,
    'Of course a young $r like you would have no trouble taking care of a few wild animals.  Wi'
    'th the roads clear, my journey to the next tower will be much easier.', 0),
(27383, 1, 0, 0, 0, 0, 0, 0, 0,
    'Hello.  I''m Pamela, what''s your name?', 0),
(27385, 18, 1, 1, 0, 0, 0, 0, 0,
    'You''ve seen Pamela?  She''s alive?$B$BShe''s dead?  No!  Oh, Pamela!  Why does your spirit s'
    'till suffer in this world?  Why are you perished, while fortune keeps me alive?  In an ins'
    'tant I would switch places with you and wander dead Darrowshire, a ghost and alone!$B$BAh,'
    ' but this news cannot change fate.  Thank you, $N.  Now my duty, my duty to revenge, burns'
    ' hot as ever.$b$bSay, what is that sword you have there?', 0),
(27386, 1, 0, 0, 0, 0, 0, 0, 0,
    'What is this?  A warsword?  A butter knife?  I''m useless when it comes to blades.  Let me '
    'see...$B$BAh!  This sword was once in the hand of a great man, but there is much tragedy i'
    'n that man''s past.$B$BAre you here to help him?  It''s far too late for him now... but perh'
    'aps we can help him in the past!', 0),
(27387, 1, 0, 0, 0, 0, 0, 0, 0,
    'You found them!  Well done, $N!  These relics hold within them the memories of the Scourge'
    ' forces at Darrowshire.  We will need these if we are to save your Joseph Redpath.', 0),
(27389, 1, 0, 0, 0, 0, 0, 0, 0,
    'Excellent work, $N.  Are you certain you haven''t done this before?', 0),
(27390, 0, 0, 0, 0, 0, 0, 0, 0,
    'The fighting is over!  I heard my daddy whisper to me.  He scared away all the ghosts and '
    'he says he''s coming home!  I''m so happy!$B$BHe also said I should welcome you if you came '
    'to our house, so I made some tea!$B$BI hope you like lots of sugar!', 0),
(27391, 0, 0, 0, 0, 0, 0, 0, 0,
    'The key fits the lock, and the chest opens...', 0),
(27392, 1, 0, 0, 0, 0, 0, 0, 0,
    'That''s my daddy''s sword!  How did you find it?  Did you find the bad hunter?', 0),
(27398, 0, 0, 0, 0, 0, 0, 0, 0,
    'Your aid is most timely, $n.', 0),
(27399, 0, 0, 0, 0, 0, 0, 0, 0,
    'Your aid is most timely, $N.', 0),
(27401, 0, 0, 0, 0, 0, 0, 0, 0,
    '<The F.C.D. crackles with electricity.>$B$BTORPEDOED! We had everything at the water line '
    'covered, but nothing below the line. They must have snuck in beneath our defenses and then'
    ' blown our warships to smithereens.$B$BAnd now the rest of the Alliance fleet is nearly he'
    're...', 0),
(27405, 1, 1, 0, 0, 0, 0, 0, 0,
    'Forward Commander Onslaught fought until the bitter end, $N. It took a pack of bloodthirst'
    'y worgen to finally bring him down. We must not let his death, or the death of all of our '
    'soldiers in Gilneas, go in vain. Our mission MUST succeed.$B$BNow I will reveal to you why'
    ' we are here.', 0),
(27420, 0, 0, 0, 0, 0, 0, 0, 0,
    'The sooner those Scourge are pushed out of the Fungal Vale, the sooner we can heal it.$b$b'
    'Thank you, $N.', 0),
(27421, 0, 0, 0, 0, 0, 0, 0, 0,
    'Even if the flowers died out shortly after they bloomed, they proved our point to the Scou'
    'rge: they are losing, and we are winning.$b$bThank you for your assistance.', 0),
(27432, 4, 0, 0, 0, 0, 0, 0, 0,
    'Great, you got him!  And I hope you taught his gang a lesson too!', 0),
(27438, 1, 1, 1, 0, 0, 0, 0, 0,
    'I had no doubt that you would succeed, $N. I hope you can understand why I kept the true p'
    'urpose of your mission a secret. Should Crowley and Bloodfang have found out about our pla'
    'n, they would have surely gotten to Godfrey first and disposed of the body.$B$BStand by, $'
    'N. The time of their rebirth is at hand.', 0),
(27448, 2, 0, 0, 0, 0, 0, 0, 0,
    'We''ve enjoyed having you ride with us, $N.  Hopefully, once Gidwin and Tarenar join the Ar'
    'gent Crusade, we can continue to travel together.', 0),
(27450, 1, 1, 0, 0, 0, 0, 0, 0,
    'Hmm... they didn''t survive the trip out of the water as well as I had hoped.$b$bOh well!  '
    'Seafood salad for Frederick tonight!', 0),
(27455, 4, 1, 0, 0, 0, 0, 0, 0,
    'I can''t believe it.  We''re literally FEET away from becoming sworn members of the Argent C'
    'rusade.$b$bWe''d be in there already if it weren''t for Tarenar''s dallying.  If he doesn''t q'
    'uit chatting with the locals soon, I''m going to head in there myself.', 0),
(27456, 2, 0, 0, 0, 0, 0, 0, 0,
    'May the Earthmother watch over you! Bless you, young one.', 0),
(27457, 0, 0, 0, 0, 0, 0, 0, 0,
    'You brought us a shaman!  From the Earthen Ring, no less!$b$bI have no idea how we''ll fit '
    'him in the caravan, but we''ll find a way.  Welcome aboard, Rimblat Earthshatter!', 0),
(27458, 1, 0, 0, 0, 0, 0, 0, 0,
    'Well well well!  Someone who goes and gets things done!  Here''s your cut, $g chief: sweeti'
    'e;.  I''ll be seein'' you around.', 0),
(27459, 0, 0, 0, 0, 0, 0, 0, 0,
    'A $c!  Just what we needed.  Your arrival couldn''t have been more timely.', 0),
(27460, 0, 0, 0, 0, 0, 0, 0, 0,
    'The flare is fully assembled, and the matches lie unused next to the fuse.$b$bThe fallen A'
    'rgent centurion got much closer to setting off this flare than you had guessed.', 0),
(27461, 0, 0, 0, 0, 0, 0, 0, 0,
    'Well met, $n.  Can I trust you to assist me in taking this abbey away from these abominati'
    'ons?', 0),
(27462, 1, 0, 0, 0, 0, 0, 0, 0,
    'I''ll be handling things from here, $c.$b$bFine, you want an assignment?  I suppose I can a'
    'fford to send you in on a mission or two.', 0),
(27463, 1, 0, 0, 0, 0, 0, 0, 0,
    'Welcome to Light''s Hope Chapel.$b$bYou wish to join the Crusade?  Very well.  We have plen'
    'ty of tasks for new recruits.$b$bBut first, a test.', 0),
(27464, 66, 0, 0, 0, 0, 0, 0, 0,
    'Remember that your ancestors always watch over you.  As a $g brother: sister; of the Argen'
    't Crusade, you will join a family that has a long line of such fallen ancestors.  Their vi'
    'gil and protection will be your strength as you press forward against the Scourge.$b$bCong'
    'ratulations Tarenar, Gidwin, and $N.  Welcome to the Argent Crusade.', 0),
(27465, 0, 0, 0, 0, 0, 0, 0, 0,
    'You''ve returned sooner than I expected.  Excellent.$b$bWe will continue our path into the '
    'north.  Next, you will be completing a similar task - this time, in Northdale.', 0),
(27466, 3, 6, 0, 0, 0, 0, 0, 0,
    'Hello, $n!  Glad to see you''ve rejoined the caravan!$b$bTarenar and Gidwin arrived here be'
    'fore you.  Tarenar''s just right there, and Gidwin''s... well... he''s in a little bit of a m'
    'ood right now.  I think he''s in the tower.', 0),
(27467, 1, 0, 0, 0, 0, 0, 0, 0,
    'Our duty for the day is done.$b$bIt is only a matter of time before we defeat the Scourge.'
    '  Today, we made progress.', 0),
(27476, 0, 0, 0, 0, 0, 0, 0, 0,
    'The Dark Lady requires my expertise? Well of course! Give it here, $g boy:girl;.', 0),
(27477, 1, 1, 0, 0, 0, 0, 0, 0,
    'Keep this up and I may have to keep you here at Eastwall, $r.$B', 0),
(27478, 21, 1, 1, 0, 0, 0, 0, 0,
    'Perfect. I hope this wasn''t too much trouble to come by, $N. Relios was a pupil of mine ba'
    'ck when I was a mortal man thereby making him a competent and formidable adversary. I supp'
    'ose I could have warned you ahead of time.$B$BNow, let us see the ring.$B$B<Dalar trails t'
    'he ring across the spine of the codex.>$B$BThere we are...', 0),
(27479, 1, 0, 0, 0, 0, 0, 0, 0,
    'Oh, hallelujah, and praise, praise be to the Light, my $g brother: sister;!', 0),
(27480, 1, 1, 0, 0, 0, 0, 0, 0,
    'Smart $g boy:girl;! I can most definitely use these arcane remnants in my studies. Indeed,'
    ' Dalaran was built upon a massive ley line. It''s no wonder, then, that such things exist a'
    't the crater.', 0),
(27483, 1, 6, 1, 0, 0, 0, 0, 0,
    'I thought for sure that with the death of a dozen of my most hated enemies I would feel a '
    'great burden lifted from my shoulders. Sadly, I do not feel a thing. Perhaps I am a psycho'
    'path.', 0),
(27484, 6, 25, 0, 0, 0, 0, 0, 0,
    'Only one may enter? I know just the person for this mission.$B$B<Sylvanas nods at you.>$B$'
    'BI will prepare our forces and have them at the ready.', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (27487, 27488, 27489, 27512, 27513, 27521, 27522, 27523, 27524, 27525, 27526, 27527, 27528, 27529, 27530, 27531, 27532, 27533, 27534, 27535, 27539, 27544, 27551, 27612, 27613, 27614, 27615, 27616, 27617, 27618, 27619, 27620, 27625, 27626, 27627, 27683, 27703, 27712, 27713, 27714);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(27487, 22, 5, 18, 0, 0, 0, 0, 0,
    'I couldn''t stop him.  While you and Tarenar were out, Giddy ran north all alone!$b$bTarena'
    'r, you should have known better!  Gidwin gets so impatient sometimes, and you only egg him'
    ' on.  If Giddy gets into any trouble, I''m blaming you for this.', 0),
(27488, 6, 20, 0, 0, 0, 0, 0, 0,
    'You didn''t see him?  Where could he have gone then?$b$bHis... his prayer book?  Why would '
    'he leave that behind?$b$bOh...$b$bBy the Light, what have I done?', 0),
(27489, 1, 1, 0, 0, 0, 0, 0, 0,
    'Time is wasting, $n.  Every minute we waste gives the Scourge another chance to kill Gidwi'
    'n.  If he isn''t dead already.$b$bNot that I think he is.  Giddy may be a stick-in-the-mud,'
    ' but when it comes down to it, he can swing the Light like a champion.', 0),
(27512, 0, 0, 0, 0, 0, 0, 0, 0,
    '<The Banshee Queen''s voice invades your thoughts.>$B$BYes, this is it. Now run the ring al'
    'ong the runes of the portal and you should become attuned for transdimensional travel.', 0),
(27513, 0, 0, 0, 0, 0, 0, 0, 0,
    '<The Banshee Queen''s voice invades your thoughts.>$B$BExcellent work, $N. Now to eject the'
    'm into our waiting hands!', 0),
(27521, 0, 0, 0, 0, 0, 0, 0, 0,
    'Do not feel sorry for me.  Those were my friends that you saw at Quel''lithien Lodge, but t'
    'hey were already as good as dead.', 0),
(27522, 1, 0, 0, 0, 0, 0, 0, 0,
    'It sounds like you were successful.  Hopefully this is enough information to find Gidwin.', 0),
(27523, 1, 1, 0, 0, 0, 0, 0, 0,
    'Excellent work.  I can now continue my work without the distractions of that great white b'
    'east.$b$bI shall fashion this fur into something you can use.$B', 0),
(27524, 1, 0, 0, 0, 0, 0, 0, 0,
    'I haven''t found anything but brainless undead, and plenty of them.  I was just about to ki'
    'll my way into Stratholme when you arrived.$b$bDid you have any more success?', 0),
(27525, 5, 0, 0, 0, 0, 0, 0, 0,
    'We''ve got to keep moving!  We''re getting so very close!', 0),
(27526, 5, 24, 0, 0, 0, 0, 0, 0,
    'You have no idea how happy I am to see you two!  You''re a sight for sore eyes... sore eyes'
    ' that have been starin'' through a banshee for far too long now.$b$bI''m sorry for causing s'
    'o much trouble.  Will you take me back to the caravan?', 0),
(27527, 2, 1, 4, 0, 0, 0, 0, 0,
    'You''ve been more help than anyone expected of you, $n.  The doors of my caravan are always'
    ' open to you.$b$bThe boys and I have even put together a little something special for you.'
    '  Here, take your pick!', 0),
(27528, 397, 0, 0, 0, 0, 0, 0, 0,
    'A blessed fire cleanses even the most corrupt of flesh.$b$bThey stood no chance in the fac'
    'e of the Light.', 0),
(27529, 1, 0, 0, 0, 0, 0, 0, 0,
    'It is good to hear you found the tortured souls of my brethren and freed them.  I find my '
    'strength renewed, knowing at least some of the defenders of Darrowshire no longer wallow i'
    'n the vile subservience of the Scourge.', 0),
(27530, 113, 0, 0, 0, 0, 0, 0, 0,
    'You are a true Champion of the Light, $n.  I wish you luck in your future endeavors, where'
    'ver they might take you.$b$bIf you need anything in the future, you can always find me her'
    'e - knee-deep in the corpses of the slain.', 0),
(27531, 1, 0, 0, 0, 0, 0, 0, 0,
    'I love the smell of fresh foot scrapings, don''t you?$b$bIf we''re going to find a cure to t'
    'he plague, we need to get creative with our ingredients.  Now, if you don''t mind, I''m goin'
    'g to get back to work.', 0),
(27532, 396, 396, 0, 0, 0, 0, 0, 0,
    'Whew.  Every time Argus comes plodding through that Plaguewood, I fear it to be his last. '
    ' It''s good to see that he''s wise enough to send a youngblood like you in his stead.', 0),
(27533, 70, 0, 0, 0, 0, 0, 0, 0,
    'I see them!  Can you?  The little pig spirits, on their way to the great sty in the sky...', 0),
(27534, 4, 2, 0, 0, 0, 1000, 0, 0,
    'There it is!  And oh my!  I forgot how full it was!$B$BThis is a glorious day, $n!  Stupen'
    'dous!  Insanely good, I say!', 0),
(27535, 0, 0, 0, 0, 0, 0, 0, 0,
    'You''ve come to the right place, $g mister: lady;!  No place better than Terrordale, yes si'
    'ree, that''s right!  The jewel of Lordaeron!', 0),
(27539, 66, 0, 0, 0, 0, 0, 0, 0,
    'May my pile never stop growing.', 0),
(27544, 0, 0, 0, 0, 0, 0, 0, 0,
    'I suppose I had better work on my stealth, if you were able to find me.$b$bAre you interes'
    'ted in helping me heal the Plaguelands?', 0),
(27551, 5, 0, 0, 0, 0, 0, 0, 0,
    'This is it!  If this missive is to be believed, then he''s literally right over this hill!$'
    'b$bWhat are we waiting for, $n?', 0),
(27612, 0, 0, 0, 0, 0, 0, 0, 0,
    'The abbey will fall shortly.  We can soon move on, deeper into Tyr''s Hand.', 0),
(27613, 1, 1, 0, 0, 0, 0, 0, 0,
    'The death of Rohan eases my spirits a bit.$b$bI once fought beside him, you know.  He was '
    'an emissary of the Scarlet Crusade; one of the few that deigned to join us in our battle a'
    'gainst Kel''thuzad, so many years ago.  How quickly things change.', 0),
(27614, 273, 0, 0, 0, 0, 0, 0, 0,
    'Well done, $N.  I will deliver these to Tyrosus when we return.', 0),
(27615, 66, 0, 0, 0, 0, 0, 0, 0,
    'You are well on your way to becoming a true champion of the Light, $N.  Well done.', 0),
(27616, 1, 0, 0, 0, 0, 0, 0, 0,
    'One less thing to worry about.  Nice work up there.', 0),
(27617, 1, 0, 0, 0, 0, 0, 0, 0,
    'Good, the abbey is ours.  I never doubted Eligor''s ability for a moment.', 0),
(27618, 11, 0, 0, 0, 0, 0, 0, 0,
    'It sounds like Korfax really cleaned house over at the barracks.  It''s very much like him '
    'to show off like that.', 0),
(27619, 1, 0, 0, 0, 0, 0, 0, 0,
    'Good, good.  These barracks are as good as fallen.', 0),
(27620, 1, 1, 0, 0, 0, 0, 0, 0,
    'While I can''t agree with their methods, I can''t argue with their results.  In many ways, t'
    'he Scarlet Crusade were well-intentioned, but their zeal grew too strong, and their hate b'
    'linded them to reason.$b$bI only hope that the same doesn''t happen to our Brotherhood of L'
    'ight.', 0),
(27625, 0, 0, 0, 0, 0, 0, 0, 0,
    'Such aberrations in the face of the light... You are brave to face them, $n.', 0),
(27626, 1, 0, 0, 0, 0, 0, 0, 0,
    'Thank the Light. We will not let the Forsaken have anything that can be turned against us,'
    ' no matter how small.', 0),
(27627, 0, 0, 0, 0, 0, 0, 0, 0,
    'As you obliterated the final scarab, you noticed an ancient piece of ornamental jewelry on'
    ' the ground...', 0),
(27683, 1, 0, 0, 0, 0, 0, 0, 0,
    'Yes?', 0),
(27703, 396, 0, 0, 0, 0, 0, 0, 0,
    'Good thing that you and Warlord Krogg made friends with the red dragons.', 0),
(27712, 4, 0, 0, 0, 0, 0, 0, 0,
    '$N, glad you''re back! Have I got something fun for us to do!', 0),
(27713, 6, 0, 0, 0, 0, 0, 0, 0,
    'Some story, huh?  Now you know why Deathwing hasn''t come back here since.', 0),
(27714, 5, 0, 0, 0, 0, 0, 0, 0,
    'The end!  No moral.', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (27715, 27725, 27746, 27783, 27786, 27788, 27798, 27831, 27832, 27858, 27859, 27864, 27874, 27877, 27878, 27879, 27880, 27881, 27882, 27883, 27884, 27885, 27886, 27887, 27888, 27889, 27890, 27894, 27895, 27896, 27897, 27898, 27913, 27927, 27930, 28089, 28096, 28102, 28111, 28113);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(27715, 274, 2, 0, 0, 0, 0, 0, 0,
    'I can''t believe those guys would interrupt me like that.  My story was going so well, too.'
    '..$b$bAnyhow, thanks for sticking around so long.  It''s nice to have someone new to share '
    'tall tales with.  I''m sure Lucien and Theldurin feel the same way.$b$bYou have any you''d l'
    'ike to share with us?', 0),
(27725, 1, 5, 0, 0, 0, 0, 0, 0,
    'Yoro sends warning of the Horde? The Highvale have been cautious of an attack for some tim'
    'e now. In fact, we have been--$B$B<Screams and the clash of metal break out to the south.>'
    '$B$BBy the light... they are here!', 0),
(27746, 66, 1, 0, 0, 0, 0, 0, 0,
    'News of your conquest in Silverpine emboldens us, $N. We are prepared to fight at your com'
    'mand and beat back the last remaining vestiges of humanity in Hillsbrad.', 0),
(27783, 1, 0, 0, 0, 0, 0, 0, 0,
    'Good, you''re back. It''s about time. We know where Cho''gall''s ultimate weapon is located!', 0),
(27786, 0, 0, 0, 0, 0, 0, 0, 0,
    'The Hammer of Twilight floats in the middle of the altar, unprotected....', 0),
(27788, 0, 0, 0, 0, 0, 0, 0, 0,
    'You did it, $N! You beat that damned gronn and sent Cho''gall packing into the Twilight Bas'
    'tion.$B$BDon''t you worry. With your help and that of your friends, we''ll get in there and '
    'we''ll kill Cho''gall once and for all!', 0),
(27798, 6, 0, 0, 0, 0, 0, 0, 0,
    'The Hammer of Twilight? And you say you got this information out of a drowned Wildhammer d'
    'warf?$B$BYou''re kidding, right?', 0),
(27831, 1, 0, 0, 0, 0, 0, 0, 0,
    'Just think... Nyxondra may end up being the mother of the new black dragonflight.  In deat'
    'h, she has given a gift to the future generations of Azeroth.', 0),
(27832, 1, 0, 0, 0, 0, 0, 0, 0,
    'The egg must always be moving.  We are not safe anywhere.$b$bDeathwing, even in his madnes'
    's, knows all the hidden places in this world.  The egg must not rest.', 0),
(27858, 0, 0, 0, 0, 0, 0, 0, 0,
    'Thankfully, you have avoided Deathwing''s notice.  Rhea and the black dragon egg, however, '
    'may not have been so lucky...', 0),
(27859, 25, 1, 1, 0, 0, 0, 0, 0,
    'You were not the only mortal that Rheastrasza confided in.  I too earned the dragon''s trus'
    't.$b$bI have already moved the real purified egg on to a safer location, away from the Bad'
    'lands.  It will continue to grow, out of Deathwing''s sight.$b$bThe red dragonflight is as '
    'benevolent as it is powerful.  It was Rheastrasza''s final wish that I give this to you.', 0),
(27864, 1, 0, 0, 0, 0, 0, 0, 0,
    'No love in your heart for orcs I see. You really made a mess of that guy.', 0),
(27874, 2, 1, 0, 0, 0, 0, 0, 0,
    'Ysera herself sent you to me? Oh! It''s an honor to speak with a representative of the aspe'
    'cts.$B$BIt''s true that our shrine is in jeopardy. The harpies we once sheltered in our bou'
    'ghs have suddenly turned against us.$B$BBut please, don''t rejoin the fight until you are r'
    'eady. Our shrine is no mere battleground. Use its peace and power to center yourself.', 0),
(27877, 1, 5, 0, 0, 0, 0, 0, 0,
    'Excellent!  We''ll bury these immediately.  Those Explorers'' League dimwits will never susp'
    'ect us!', 0),
(27878, 0, 0, 0, 0, 0, 0, 0, 0,
    'I knew it!  The High Examiner will be pleased to see this.$b$bNice work, $r.', 0),
(27879, 1, 0, 0, 0, 0, 0, 0, 0,
    'I imagine those ogres weren''t too much trouble for you.  Here - some coin for your trouble'
    's.', 0),
(27880, 1, 0, 0, 0, 0, 0, 0, 0,
    'You''ve got the hint of a hero in you, $r.$b$bNow get out of my battlefield.', 0),
(27881, 1, 0, 0, 0, 0, 0, 0, 0,
    'Titans?  You come to me, asking about titans?$b$bYou''ve come to the right place, as we''re '
    'on the brink of discovering something big.  You will, however, need to earn your keep firs'
    't.', 0),
(27882, 1, 1, 0, 0, 0, 0, 0, 0,
    'Chalice... worthless.$b$bVase... counterfeit.$b$bHieroglyph... interesting, but rather com'
    'mon.$b$bWhat''s this?  I''ve never seen trogg craftsmanship of this caliber!  You''ve stumble'
    'd upon something rare indeed, $n.$b$bWe must not be so hasty as to overlook the troggs.  T'
    'hey may be simple, but they know things about the deep, hidden places of this world.$b$bYo'
    'u''ve performed well enough.  Let''s talk titans, shall we?', 0),
(27883, 0, 0, 0, 0, 0, 0, 0, 0,
    '<The statue clicks into place on the large stone slab.>', 0),
(27884, 0, 0, 0, 0, 0, 0, 0, 0,
    '<The statue slides into place on the cold marble slab.>', 0),
(27885, 0, 0, 0, 0, 0, 0, 0, 0,
    'The jade statue becomes one again, and you place it in your pocket.  You hear a shifting n'
    'oise in the tomb''s central chamber.', 0),
(27886, 0, 0, 0, 0, 0, 0, 0, 0,
    '<The red statue falls over, and you place it back in your bags.  You hear a rumbling noise'
    ' in the tomb''s central chamber.>', 0),
(27887, 0, 0, 0, 0, 0, 0, 0, 0,
    'With your inspection complete, the statues return to their original positions.  Something '
    'seems different in the room, however...', 0),
(27888, 6, 1, 0, 0, 0, 0, 0, 0,
    'Just one tiny little device?$b$bI never did understand those titans.$b$bVery well!  Let''s '
    'see what this peeper can do.', 0),
(27889, 0, 0, 0, 0, 0, 0, 0, 0,
    'I''ll take that egg out of your hands now.  We need to get this egg incubated... and hidden'
    ', quickly.  There are lots of angry dragons looking for this.$b$bIt''s good to see you agai'
    'n, by the way.', 0),
(27890, 1, 22, 0, 0, 0, 0, 0, 0,
    'You''re the $r we''ve been waiting for?  It''s about time you got here.  My legs could use a '
    'stretch.$b$bCome on boys!  Let''s go kill us some black dragons!', 0),
(27894, 4, 0, 0, 0, 0, 0, 0, 0,
    'One less dragon to worry about, one step closer to redemption.  Onward, my soldiers!', 0),
(27895, 1, 0, 0, 0, 0, 0, 0, 0,
    'Two more dangerous black dragons have been removed from this egg hunt.  Your greatest task'
    ', however, still awaits.', 0),
(27896, 1, 0, 0, 0, 0, 0, 0, 0,
    'Just think... Nyxondra may end up being the mother of the new black dragonflight.  In deat'
    'h, she has given a gift to the future generations of Azeroth.', 0),
(27897, 1, 0, 0, 0, 0, 0, 0, 0,
    'The egg must always be moving.  We are not safe anywhere.$b$bDeathwing, even in his madnes'
    's, knows all the hidden places in this world.  The egg must not rest.', 0),
(27898, 0, 0, 0, 0, 0, 0, 0, 0,
    'Thankfully, you have avoided Deathwing''s notice.  Rhea and the black dragon egg, however, '
    'may not have been so lucky...', 0),
(27913, 0, 0, 0, 0, 0, 0, 0, 0,
    'You peer into the chest...', 0),
(27927, 11, 6, 0, 0, 0, 0, 0, 0,
    'They sent you to check up on us?  Pshh... I''ve been around this desert longer than any of '
    'those chumps.  We''re just soaking in some of the scenery and telling stories about old tim'
    'es.$b$bYou like telling stories?', 0),
(27930, 0, 0, 0, 0, 0, 0, 0, 0,
    'Heroes:$b$bIf you are reading this, then my suspicions were correct.  Deathwing has found '
    'us.  The egg is destroyed, as am I.$b$bThis was, actually, the plan from the beginning.  Y'
    'ou see... the egg that Deathwing destroyed was not the egg he sought.$b$bIt was mine.', 0),
(28089, 66, 1, 5, 0, 0, 0, 0, 0,
    'I was wondering when reinforcements would show up. Suit up, $N. It''s time to dispense some'
    ' justice!', 0),
(28096, 6, 1, 274, 0, 0, 0, 0, 0,
    'So how was it? Everything that you dreamed it would be? Exciting, no?$B$BNo?$B$B<Darthalia'
    ' sighs.>$B$BI can see that you''re a true $g hero:heroine;. You need action. I guess a "des'
    'k job" isn''t for you.', 0),
(28102, 1, 0, 0, 0, 0, 0, 0, 0,
    'A few of the remaining satyr have fled into the deeper woods, but they have taken heavy lo'
    'sses. Good job, $n.', 0),
(28111, 1, 1, 5, 0, 0, 0, 0, 0,
    'We''re in a bit of a bind, $c. Sarus'' spiders are starting to get a little uppity as we''ve '
    'been unable to feed them for days. If we leave the murlocs will overtake our post! Further'
    'more, Warden Stillwater over at the Sludge Fields is demanding that we send him more human'
    's! He is insatiable! We need help!', 0),
(28113, 0, 0, 0, 0, 0, 0, 0, 0,
    'See what can get done with a little cooperation?$B$BI''ll make sure the claw is given to pe'
    'ople responsible enough to contain such things... assuming it can''t be destroyed.', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (28114, 28115, 28138, 28144, 28146, 28152, 28154, 28156, 28168, 28177, 28178, 28179, 28180, 28181, 28182, 28183, 28184, 28189, 28192, 28196, 28197, 28199, 28202, 28225, 28226, 28227, 28239, 28245, 28246, 28251, 28252, 28253, 28254, 28265, 28266, 28278, 28279, 28286, 28288, 28306);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(28114, 21, 5, 1, 0, 0, 0, 0, 0,
    'Wonderful! Now to place these eggs into a nice, dark alcove inside the mine and let the mi'
    'racle of life happen!', 0),
(28115, 1, 1, 1, 5, 0, 0, 0, 0,
    'The bear gods are cruel masters. They will continue to populate this world with bears unti'
    'l the end of days. It is our right as civilized people to make use of this nuisance - for '
    'the betterment of us all!', 0),
(28138, 1, 1, 0, 0, 0, 0, 0, 0,
    'These will do nicely. I do wonder what the warden has planned for them. Last I heard the S'
    'ludge Fields were overrun by some very bad things.', 0),
(28144, 1, 1, 1, 25, 0, 0, 0, 0,
    'At least we''ll be prepared for any future incidents. Moving "supplies" like this around is'
    ' a risky proposition. You never know who is going to open their big fat mouth.$B$B<Keyton '
    'raises what appears to be an eyebrow at you.>', 0),
(28146, 1, 1, 21, 0, 0, 0, 0, 0,
    'This should keep it happy and content for a few days. You''ve done a good thing here, $N!', 0),
(28152, 1, 0, 0, 0, 0, 0, 0, 0,
    'Ah, just what I was expecting. With these herbs, our preparations for Jaedenar are nearly '
    'ready.', 0),
(28154, 6, 274, 6, 0, 0, 0, 0, 0,
    'Muckgill you say? Never heard of him. What is this anyway? Some kind of fin or something?', 0),
(28156, 1, 1, 6, 1, 0, 0, 0, 0,
    'Have you ever heard the saying "survival of the fittest?" What you''re doing conflicts with'
    ' natural law, $g buddy:lady;! This idiot should have died in the mines. There''s no telling'
    ' what kind of harm he''ll cause to himself or another person now that you''ve saved him from'
    ' his inevitable demise.$B$BAnd you know who''s fault that''ll be, right?', 0),
(28168, 5, 6, 273, 0, 0, 0, 0, 0,
    'Who are you? Did Sylvanas send you? Everything is FINE! Yes, perfectly fine! I''ve got it a'
    'll under control!$B$BWell, fine all things considered that is... We''ve got a few problems '
    'that perhaps you could help with, $c.', 0),
(28177, 1, 0, 0, 0, 0, 0, 0, 0,
    'Those scorpids are easy to underestimate.  You''re lucky you didn''t end up on the end of on'
    'e of these barbs.  Or maybe you''re just good.$b$bI''ll add these to the stockpile.  We''re n'
    'ot done yet, $r.', 0),
(28178, 1, 0, 0, 0, 0, 0, 0, 0,
    'Believe me, $N... I''m just as anxious to get to the killing as you are.  We''ve got to keep'
    ' to the plan.  The armageddon will come soon enough.$b$bI''ll keep these hides here.', 0),
(28179, 0, 0, 0, 0, 0, 0, 0, 0,
    'This is exactly what we need.$b$bDon''t worry, $N... the orc-killing will come soon enough.', 0),
(28180, 5, 1, 0, 0, 0, 0, 0, 0,
    'Gah!  Who are you?$b$bOh, so Keeshan sent you?  Good.  Would ya mind sticking around for a'
    ' while?  It''s nothing big... I just need you to kill some warlocks for me.', 0),
(28181, 1, 0, 0, 0, 0, 0, 0, 0,
    'I hope that''s what Keeshan was looking for.  It''s not doing me much good right now, anyhow'
    '.', 0),
(28182, 1, 0, 0, 0, 0, 0, 0, 0,
    'Knowing the way those orcs operate, there''ll be another one to take his place soon.  I''ll '
    'see if I can''t sneak back into the altar before that happens.$b$bThanks, $g buddy: my dear'
    ';.', 0),
(28183, 1, 1, 0, 0, 0, 0, 0, 0,
    '<Keeshan looks through the crate.>$b$bGood, good, good.  We can move on.  Our war takes us'
    ' east, away from Blackrock Mountain... for now.', 0),
(28184, 1, 6, 0, 0, 0, 0, 0, 0,
    'You''ll have to excuse me, but we''re not taking visitors right now.  I''ll ask you to leave '
    'Chiselgrip out the same door you came in.$b$bOh, Keeshan... is that you?', 0),
(28189, 0, 0, 0, 0, 0, 0, 0, 0,
    'Undoubtedly you did the right thing. Hopefully the humans that you saved will show similar'
    ' mercy to you should the time of your planting ever come.$B$BThis is all assuming you resc'
    'ued the humans and didn''t splatter their brains all over the dirt - of course.$B$BKeep the'
    ' shovel as a reminder of the horrors of the Sludge Fields and the depravity of mortals.', 0),
(28192, 5, 1, 1, 20, 0, 0, 0, 0,
    'As you can see, they''re all monsters! Most of my guards died and the ones that managed to '
    'escape are now holding down the barricades, preventing any of these potentially dangerous '
    'creatures from getting out.$B$BWe need your help!', 0),
(28196, 1, 1, 5, 0, 0, 0, 0, 0,
    '<Warden Stillwater flips through the journal, reading under his breath.>$B$BRamblings of a'
    ' mad man! Clearly he had been ingesting the mushrooms. It is good that you brought this to'
    ' me, $N. I will burn it myself!', 0),
(28197, 1, 1, 1, 274, 0, 0, 0, 0,
    'Well done! Wilkes was hanged after we discovered that he was ingesting mass quantities of '
    'mushrooms and other highly toxic substances. After he died he awoke, reborn as an undead g'
    'eist. Many of my guards fell to Wilkes before he ran off into hiding. Fearing something li'
    'ke this might happen again, we incinerated the Clerk until only bones were left!$B$BWhy wo'
    'uld they willingly ingest toxic substances? I have no idea! This is a farm, $g sir:miss;, '
    'nothing more!', 0),
(28199, 1, 1, 0, 0, 0, 0, 0, 0,
    'These samples will give us a better understanding of the mindless undead. Take these coins'
    ' as a reward.', 0),
(28202, 1, 5, 0, 0, 0, 0, 0, 0,
    'That''s it?  That''s your disguise?$b$bI''m feeling less confident about our chances.  It was'
    ' nice knowing you, kid.', 0),
(28225, 0, 0, 0, 0, 0, 0, 0, 0,
    'Now that''s what I like to see!  Yer alright, $r.', 0),
(28226, 1, 0, 0, 0, 0, 0, 0, 0,
    'This is exactly what we needed.  I''ll get the boys workin'' on the next batch of golems rig'
    'ht away.', 0),
(28227, 4, 1, 1, 0, 0, 0, 0, 0,
    'Yer a lifesaver, $N.  With golems like these, we won''t have to worry about Dark Irons, Bla'
    'ckrock orcs... maybe even dragons!$b$bIf ye ever need anything from the Thorium Brotherhoo'
    'd, don''t hesitate to ask.  That goes for yer friends, too.', 0),
(28239, 25, 0, 0, 0, 0, 0, 0, 0,
    'Where have you been, grunt?  You''re late!  Give me one reason why I shouldn''t kill you on '
    'the spot!', 0),
(28245, 66, 0, 0, 0, 0, 0, 0, 0,
    'Hmph.  Good work, grunt.', 0),
(28246, 0, 0, 0, 0, 0, 0, 0, 0,
    'Not only did you pull off the executions, you made them all look like accidents!$b$bYou we'
    're the right $r for this undercover work.  Good job, soldier.', 0),
(28251, 1, 0, 0, 0, 0, 0, 0, 0,
    'The worgen situation hasn''t gotten any better and Helcular is really creeping me out.', 0),
(28252, 0, 0, 0, 0, 0, 0, 0, 0,
    'Your job is complete.  You take a look at the horn that they gave you, and decide to hang '
    'onto it for a while longer.', 0),
(28253, 0, 0, 0, 0, 0, 0, 0, 0,
    'I didn''t count on obtaining an item like this.  I will change our plans accordingly.', 0),
(28254, 1, 6, 0, 0, 0, 0, 0, 0,
    'You need a disguise?  Well, you came to the right place, $g honey: sister;.$b$bLet me take'
    ' a look... mm-hmm.  I know exactly what we''ll do.', 0),
(28265, 0, 0, 0, 0, 0, 0, 0, 0,
    'More outsiders?  What do you want?', 0),
(28266, 66, 0, 0, 0, 0, 0, 0, 0,
    'I had a feeling you''d be the one returning to me.  I like your style, soldier.', 0),
(28278, 66, 0, 0, 0, 0, 0, 0, 0,
    'I have a feeling we''ll be hearing about you and your exploits for a long time, soldier.  I'
    ' look forward to fighting by your side in Redridge.$b$bYou are dismissed.', 0),
(28279, 1, 0, 0, 0, 0, 0, 0, 0,
    'Without those sergeants, Thorg''izog will be hard-pressed getting his troops ready for batt'
    'le.$b$bAlready the dominoes are beginning to fall, $n.', 0),
(28286, 6, 273, 0, 0, 0, 0, 0, 0,
    'You alright?$b$bGood.  You did a fine job out there, $n.  Now pack up your things.  We''re '
    'moving out of here.', 0),
(28288, 0, 0, 0, 0, 0, 0, 0, 0,
    'I see... their eyes are open$B$B<Delaris smiles with bemusement.>$B$BMaybe I''ll keep Impsy'
    ' around after all. He''s got a lot to teach me...', 0),
(28306, 0, 0, 0, 0, 0, 0, 0, 0,
    'Kelnir? Hahaha...$B$BSometimes I wonder if her chatter drove all the other dryads away. Bu'
    't I''m glad she is safe.$B$BWelcome to Whisperwind Grove, $c. Hold peace in your heart, and'
    ' you will find a home here.', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (28310, 28311, 28312, 28313, 28314, 28315, 28316, 28317, 28318, 28319, 28320, 28321, 28322, 28324, 28325, 28329, 28330, 28331, 28332, 28333, 28334, 28335, 28336, 28338, 28339, 28340, 28356, 28357, 28360, 28361, 28362, 28364, 28366, 28368, 28370, 28372, 28373, 28374, 28380, 28387);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(28310, 5, 482, 22, 5, 0, 0, 0, 0,
    'You''ve arrived!  And just in time for the friendship ceremony!$b$b<Oralius looks wistfully'
    ' over his shoulder at the ogre head, and quickly becomes panicked.>$b$bCaptain Winky!  Whe'
    're''d Captain Winky go?$b$bNo, don''t tell me he got cold feet!', 0),
(28311, 273, 0, 0, 0, 0, 0, 0, 0,
    'Yes, these will do.  I will get this packed up for you.', 0),
(28312, 1, 1, 0, 0, 0, 0, 0, 0,
    'To the untrained eye, these will look exactly like imps.$b$bWe just need to get them to th'
    'at untrained eye.  I''ll work on preparing them for delivery.', 0),
(28313, 1, 2, 0, 0, 0, 0, 0, 0,
    'This meat looks good... but I think it needs a little "seasoning".  I''ll make sure that ge'
    'ts taken care of.$b$bThank you, $n.', 0),
(28314, 0, 0, 0, 0, 0, 0, 0, 0,
    '<Keeshan is covered in blood and sweat.>$b$bThat was exactly what I needed.', 0),
(28315, 1, 0, 0, 0, 0, 0, 0, 0,
    'Your kill count is adding up, $n.  We''re chipping away at them.$b$bAnd we are going to win'
    '.  Redridge will NOT fall to these cowards.', 0),
(28316, 0, 0, 0, 0, 0, 0, 0, 0,
    'Yes, the whelplings.  I will take care of them.$b$bAs for the agreement I made with your C'
    'olonel Troteman earlier, tell him that I will hold up my end of the bargain.  You will hav'
    'e your dragon for the battle against the orcs.$b$bWe hold no particular love for the Redri'
    'dge Mountains, but we do share your grudge against the Blackrock clan.', 0),
(28317, 1, 1, 0, 0, 0, 0, 0, 0,
    'Well would you look at that!  My favorite soldier comes through in the clutch!$b$bI''ll mak'
    'e sure to get this distributed among the ogres.$b$bI''ll see you in Redridge, soldier.  For'
    ' the glory of the Blackrock!', 0),
(28318, 0, 0, 0, 0, 0, 0, 0, 0,
    'What are these?  Oh, are these imps?$b$bI''m pretty sure that imps don''t just fall asleep i'
    'n boxes!$b$bI''ll take your word for it, though.  I don''t understand any of this warlock cr'
    'ap.  Leave them in the corner.', 0),
(28319, 1, 6, 66, 0, 0, 0, 0, 0,
    'Pff!  You''re late!  Do you know how long I''ve been waiting for Ner''gosh to deliver this or'
    'b?$b$b<Xi''lun looks down at the orb, then up at you.>$b$bThere''s something strange about t'
    'his orb... it''s too...$b$b<Xi''lun trails off.>$b$bNever mind, it must be my nerves talking'
    '.  Thank you for the delivery.  For blood and honor!', 0),
(28320, 4, 1, 0, 0, 0, 0, 0, 0,
    'Did you see them run?  They didn''t know what was happening!  Beautiful!$b$bOur job''s almos'
    't done, $n.  It''s time to deliver the deathblow.', 0),
(28321, 273, 0, 0, 0, 0, 0, 0, 0,
    '<Colonel Troteman is beaming.>$b$bWelcome home, $g boys: you two;.', 0),
(28322, 0, 0, 0, 0, 0, 0, 0, 0,
    'You peer inside, and find...', 0),
(28324, 5, 6, 1, 1, 0, 0, 0, 0,
    'Oh my. 250? This thing doesn''t go past 250. How are you still standing? You should be a pu'
    'ddle of goo by now. Sylvanas will be most displeased with this information. There might be'
    ' some things we can do to reduce the lethality levels of the area by a few decades, but th'
    'at still leaves us out by about a hundred or so years.', 0),
(28325, 5, 1, 0, 0, 0, 0, 0, 0,
    'Excellent work, $N. You are incredibly resilient to this blight. We''ll have to take you in'
    ' for testing some time.', 0),
(28329, 0, 0, 0, 0, 0, 0, 0, 0,
    'All signs indicate to a breeding pool being inside the ruined town hall. You''ll need to in'
    'vestigate!', 0),
(28330, 1, 1, 5, 0, 0, 0, 0, 0,
    'Perhaps with Chet vanquished, the lethality levels of this place will decrease a tad faste'
    'r. A job well done, $N!', 0),
(28331, 1, 273, 0, 0, 0, 0, 0, 0,
    'As I said, the rod giveth to our dark rangers and doth taketh away from our enemy!', 0),
(28332, 274, 1, 1, 0, 0, 0, 0, 0,
    'We should have killed Bloodfang in Silverpine. It''s a shame he still lives. It''s an even b'
    'igger shame that we have as of yet been unable to turn worgen into undead. Surely there is'
    ' a way...', 0),
(28333, 25, 0, 0, 0, 0, 0, 0, 0,
    'Efficiency in the workforce! Wonderful.$B$BMaybe I should check on the goblins inside thos'
    'e shredders later.', 0),
(28334, 1, 0, 0, 0, 0, 0, 0, 0,
    'Mangy curs think they can just waltz in here and ruin my finely-tuned operation. Hah!$B$BI'
    ' told you not to look directly at the flares, right? Oops.', 0),
(28335, 0, 0, 0, 0, 0, 0, 0, 0,
    'You turn the largest handle you can find on the Master Control Pump, and the rattling nois'
    'es in the nearby pipes stop.$B$BThis gives you a few moments to hear the sound of flames o'
    'utside before a familiar voice cuts in through a tinny, crackling speaker.', 0),
(28336, 1, 0, 0, 0, 0, 0, 0, 0,
    'It''s not working! We''re going to have to shut it off at the source.$B$BGo talk to the Depu'
    'ty outside, he''ll walk you through it!', 0),
(28338, 1, 2, 0, 0, 0, 0, 0, 0,
    'I sense that you have achieved victory.  Victory... such a hollow word considering what ha'
    'd to be done.  Regardless, you''ve proven yourself to be worthy of our trust.$B$BIt may tak'
    'e some time before the Timbermaw welcome you without hostility within the Hold.  Still, yo'
    'ur perseverance will erode any suspicion my brethren may have about you.  So long as you n'
    'ever betray us and raise weapons against us, we will find common ground.', 0),
(28339, 24, 0, 0, 0, 0, 0, 0, 0,
    'Thank goodness the oil is safe! Well done, $n.', 0),
(28340, 273, 0, 0, 0, 0, 0, 0, 0,
    'Hey, nice! I''ll just take those... carefully...$B$BDon''t go tellin'' the workers I didn''t h'
    'ave the guts to go down there myself, you hear? Here''s your pay... and a little somethin'' '
    'extra.', 0),
(28356, 5, 274, 11, 1, 0, 0, 0, 0,
    'HAH! Those naga have some balls on them! To think that they could take Southshore from us '
    'in our own territory! Such a preposterous notion.$B$B<Helcular laughs.>$B$BYou have done w'
    'ell to thwart their attack - though I do wonder if they could have survived for even a min'
    'ute in the blight.', 0),
(28357, 21, 0, 0, 0, 0, 0, 0, 0,
    'Let''s hope we put down enough of them to get the message across.', 0),
(28360, 0, 0, 0, 0, 0, 0, 0, 0,
    'Thank you, $n. They won''t spread the corruption any further, and they won''t be in pain eit'
    'her.', 0),
(28361, 396, 0, 0, 0, 0, 0, 0, 0,
    'Aren''t they just adorable?$B$BIt''s those little victories that keep me going. We''ll save t'
    'his forest one squirrel at a time.', 0),
(28362, 0, 0, 0, 0, 0, 0, 0, 0,
    'Help! Please help!', 0),
(28364, 0, 0, 0, 0, 0, 0, 0, 0,
    'Thank you, thank you! I''m getting out of here right away!$B$BAnd if Ferli sent you here...'
    ' don''t tell her I was crying!', 0),
(28366, 1, 0, 0, 0, 0, 0, 0, 0,
    'Thank you, $r. An action like this will go a long way towards proving yourself as an ally '
    'of the Timbermaw.', 0),
(28368, 0, 0, 0, 0, 0, 0, 0, 0,
    'Well, my entire operation''s nearly been ruined. But you came through in the clinch, $N.$B$'
    'BIt could''ve been worse! I gotta hand it to you.', 0),
(28370, 273, 0, 0, 0, 0, 0, 0, 0,
    'Pretty little things, aren''t they? I wonder if we can figure out how to make more of them.', 0),
(28372, 0, 0, 0, 0, 0, 0, 0, 0,
    'Fez sent you, hmm? At least he''s good for something.', 0),
(28373, 0, 0, 0, 0, 0, 0, 0, 0,
    'We furbolg are not foolish, $n. We will not yield Timbermaw Hold to any askers.$B$BHowever'
    ', we are also in dire need of assistance. If you help us, we will grant you our favor and '
    'allow you passage.', 0),
(28374, 396, 0, 0, 0, 0, 0, 0, 0,
    'It''s hard work, but it''s so rewarding when you see them growing up big and strong.$B$BWhen'
    ' they''re not covered with demonic thorns, that is!', 0),
(28380, 20, 0, 0, 0, 0, 0, 0, 0,
    'It''s a disaster down here! The pump''s thrown, all my men in there are gone...$B$BYou gotta'
    ' help!', 0),
(28387, 1, 0, 0, 0, 0, 0, 0, 0,
    'Look at them run... the live ones, that is. Glorious.', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (28388, 28389, 28392, 28395, 28396, 28400, 28415, 28416, 28417, 28418, 28419, 28420, 28421, 28422, 28423, 28424, 28425, 28426, 28427, 28428, 28430, 28432, 28433, 28434, 28435, 28436, 28437, 28438, 28439, 28440, 28441, 28442, 28443, 28444, 28445, 28446, 28447, 28448, 28449, 28450);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(28388, 1, 0, 0, 0, 0, 0, 0, 0,
    'Serves every last one of them right. Let''s hope those in charge send the rest of their gre'
    'edy scavengers somewhere else.', 0),
(28389, 0, 0, 0, 0, 0, 0, 0, 0,
    'Let the goblins and all the Horde know we will not have offers of peace and sanctuary abus'
    'ed... most of all not in our new home.$B$BI am grateful my people have found allies as bol'
    'd as you, $n. This reward will represent your bond with our pack. You will always be welco'
    'me here.', 0),
(28392, 0, 0, 0, 0, 0, 0, 0, 0,
    'The druids of Talonbranch Glade have assisted us before. We are still unused to "friendly"'
    ' worgen in these woods, but our people are also familiar with the sorrows of curses and co'
    'rruption...$B$BSorrows that I hope you can aid us in, $c.', 0),
(28395, 1, 0, 0, 0, 0, 0, 0, 0,
    'Well done, $n!  I will make sure that your deeds are known amongst my kind.$B$BRemember to'
    ' bring any of the feathers you find to me.  I will continue to accept them as long as nece'
    'ssary.', 0),
(28396, 1, 0, 0, 0, 0, 0, 0, 0,
    'Well done, $n!  I will make sure that your deeds are known amongst my kind.$B$BRemember to'
    ' bring any of the feathers you find to me.  I will continue to accept them as long as nece'
    'ssary.', 0),
(28400, 66, 1, 1, 0, 0, 0, 0, 0,
    '<High Warlord Cromush salutes.>$B$BHe will be honored as a hero of the Horde, just as he a'
    'lways hoped. What you and Orkus did will save hundreds of lives and ensure that our footho'
    'ld in Hillsbrad is not lost.', 0),
(28415, 5, 5, 0, 0, 0, 0, 0, 0,
    'You''ll never guess what happened!  Winky came back!  No flameflies needed.$b$bCan a dwarf '
    'get a celebratory belly rub?  Come on now!  RUBBA MAH BELLY!', 0),
(28416, 0, 0, 0, 0, 0, 0, 0, 0,
    'Glad to have you on my side, $n.  Bravo Company reunited, right?$b$bOh, did I mention that'
    ' Troteman''s here, too?', 0),
(28417, 2, 0, 0, 0, 0, 0, 0, 0,
    'I will see to it that these dragons are taken care of.', 0),
(28418, 0, 0, 0, 0, 0, 0, 0, 0,
    'So you''re in, then?$b$bGood.', 0),
(28419, 1, 0, 0, 0, 0, 0, 0, 0,
    'Those scorpids are easy to underestimate.  You''re lucky you didn''t end up on the end of on'
    'e of these barbs.  Or maybe you''re just good.$b$bI''ll add these to the stockpile.  We''re n'
    'ot done yet, $r.', 0),
(28420, 1, 0, 0, 0, 0, 0, 0, 0,
    'Believe me, $N... I''m just as anxious to get to the killing as you are.  We''ve got to keep'
    ' to the plan.  The armageddon will come soon enough.$b$bI''ll keep these hides here.', 0),
(28421, 0, 0, 0, 0, 0, 0, 0, 0,
    'This is exactly what we need.$b$bDon''t worry, $N... the killing will come soon enough.', 0),
(28422, 5, 1, 0, 0, 0, 0, 0, 0,
    'Gah!  Who are you?$b$bOh, so Ariok sent you?  Good.  Would ya mind sticking around for a w'
    'hile?  It''s nothing big... I just need you to kill some warlocks for me.', 0),
(28423, 1, 0, 0, 0, 0, 0, 0, 0,
    'I hope that''s what Ariok was looking for.  It''s not doing me much good right now, anyhow.', 0),
(28424, 1, 0, 0, 0, 0, 0, 0, 0,
    'Knowing the way those orcs operate, there''ll be another one to take his place soon.  I''ll '
    'see if I can''t sneak back into the altar before that happens.$b$bThanks, $g buddy: my dear'
    ';.', 0),
(28425, 1, 1, 0, 0, 0, 0, 0, 0,
    '<Ariok looks through the crate.>$b$bGood, good, good.  We can move on.  Our war takes us e'
    'ast, away from Blackrock Mountain... for now.', 0),
(28426, 1, 6, 0, 0, 0, 0, 0, 0,
    'You''ll have to excuse me, but we''re not taking visitors right now.  I''ll ask you to leave '
    'Chiselgrip out the same door you came in.$b$bOh, Ariok... is that you?', 0),
(28427, 1, 6, 0, 0, 0, 0, 0, 0,
    'You need a disguise?  Well, you came to the right place, $g honey: sister;.$b$bLet me take'
    ' a look... mm-hmm.  I know exactly what we''ll do.', 0),
(28428, 1, 5, 0, 0, 0, 0, 0, 0,
    'That''s it?  That''s your disguise?  I''m feeling less confident about our chances.$b$bBut st'
    'ill confident.', 0),
(28430, 1, 5, 0, 0, 0, 0, 0, 0,
    'That''s it?  That''s your disguise?  I''m feeling less confident about our chances.$b$bBut st'
    'ill confident.', 0),
(28432, 25, 0, 0, 0, 0, 0, 0, 0,
    'Where have you been, grunt?  You''re late!  Give me one reason why I shouldn''t kill you on '
    'the spot!', 0),
(28433, 66, 0, 0, 0, 0, 0, 0, 0,
    'Hmph.  Good work, grunt.', 0),
(28434, 0, 0, 0, 0, 0, 0, 0, 0,
    'Not only did you pull off the executions, you managed to make them all look like accidents'
    '.$b$bYou were the right $r for this undercover work.  Good job, soldier.', 0),
(28435, 0, 0, 0, 0, 0, 0, 0, 0,
    'Your job is complete.  You take a look at the horn that they gave you, and decide to hang '
    'onto it for a while longer.', 0),
(28436, 1, 0, 0, 0, 0, 0, 0, 0,
    'True, an attack on Redridge is an attack against the Alliance... but it is also an attack '
    'against innocents.$b$bI won''t stand for that.  Not as a Crusader.  Not as an orc.$b$bIt''s '
    'time we taught the Blackrock clan - my old clan - that their raiding days are over.', 0),
(28437, 0, 0, 0, 0, 0, 0, 0, 0,
    'More outsiders?  What do you want?', 0),
(28438, 66, 0, 0, 0, 0, 0, 0, 0,
    'I had a feeling you''d be the one returning to me.  I like your style, soldier.', 0),
(28439, 66, 0, 0, 0, 0, 0, 0, 0,
    'I have a feeling we''ll be hearing about you and your exploits for a long time, soldier.  I'
    ' look forward to fighting by your side in Redridge.$b$bYou are dismissed.', 0),
(28440, 1, 0, 0, 0, 0, 0, 0, 0,
    'Without those sergeants, Thorg''izog will be hard-pressed getting his troops ready for batt'
    'le.$b$bAlready the dominoes are beginning to fall, $N.', 0),
(28441, 6, 273, 0, 0, 0, 0, 0, 0,
    'Are you alright?$b$bGood.  You were strong out there, $N.  Strong, and wise.$b$bNow pack u'
    'p your things.  We''re moving out of here.', 0),
(28442, 5, 0, 0, 0, 0, 0, 0, 0,
    'Oh.  Visitors?', 0),
(28443, 273, 0, 0, 0, 0, 0, 0, 0,
    'Yes, these will do.  I will get this packed up for you.', 0),
(28444, 1, 1, 0, 0, 0, 0, 0, 0,
    'To the untrained eye, these will look exactly like imps.$b$bWe just need to get them to th'
    'at untrained eye.  I''ll work on preparing them for delivery.', 0),
(28445, 1, 2, 0, 0, 0, 0, 0, 0,
    'This meat looks good... but I think it needs a little "seasoning".  I''ll make sure that ge'
    'ts taken care of.$b$bThank you, $N.', 0),
(28446, 0, 0, 0, 0, 0, 0, 0, 0,
    '<Ariok is covered in blood and sweat.>$b$bThat was exactly what I needed.', 0),
(28447, 1, 0, 0, 0, 0, 0, 0, 0,
    'Your kill count is adding up, $N.  We''re chipping away at them.$b$bAnd we are going to win'
    '.', 0),
(28448, 0, 0, 0, 0, 0, 0, 0, 0,
    'Yes, the whelplings.  I will take care of them.$b$bAs for the agreement I made with your f'
    'ather earlier, tell him that I will hold up my end of the bargain.  You will have your dra'
    'gon for the battle against the orcs.$b$bWe share your grudge against the Blackrock clan.', 0),
(28449, 1, 0, 0, 0, 0, 0, 0, 0,
    'Good, you''re back.$b$bI hope you''ve still got that disguise.  You''re going back undercover'
    ', $N.', 0),
(28450, 1, 1, 0, 0, 0, 0, 0, 0,
    'Well would you look at that!  My favorite soldier comes through in the clutch!$b$bI''ll mak'
    'e sure to get this distributed among the ogres.$b$bI''ll see you in Redridge, soldier.  For'
    ' the glory of the Blackrock!', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (28451, 28452, 28453, 28454, 28455, 28456, 28484, 28485, 28487, 28489, 28491, 28495, 28506, 28512, 28514, 28515, 28521, 28524, 28532, 28538, 28539, 28542, 28556, 28566, 28568, 28571, 28573, 28574, 28575, 28576, 28577, 28578, 28579, 28580, 28587, 28600, 28602, 28603, 28605, 28608);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(28451, 0, 0, 0, 0, 0, 0, 0, 0,
    'What are these?  Oh, are these imps?$b$bI''m pretty sure that imps don''t just fall asleep i'
    'n boxes!$b$bI''ll take your word for it, though.  I don''t understand any of this warlock cr'
    'ap.  Leave them in the corner.', 0),
(28452, 1, 6, 66, 0, 0, 0, 0, 0,
    'Pff!  You''re late!  Do you know how long I''ve been waiting for Ner''gosh to deliver this or'
    'b?$b$b<Xi''lun looks down at the orb, then up at you.>$b$bThere''s something strange about t'
    'his orb... it''s too...$b$b<Xi''lun trails off.>$b$bNever mind, it must be my nerves talking'
    '.  Thank you for the delivery.  For blood and honor!', 0),
(28453, 1, 273, 0, 0, 0, 0, 0, 0,
    '$N''s here!  We can get started.$b$bThis is our big moment, $N.  I hope you are prepared.', 0),
(28454, 4, 1, 0, 0, 0, 0, 0, 0,
    '<Eitrigg looks over the devastation below.>$b$bOur job is almost done, $N.  It''s time to d'
    'eliver the deathblow.', 0),
(28455, 2, 66, 0, 0, 0, 0, 0, 0,
    '<Eitrigg bows.>$b$bWelcome home, $g boys: you two;.', 0),
(28456, 0, 0, 0, 0, 0, 0, 0, 0,
    'You peer inside, and find...', 0),
(28484, 24, 274, 6, 0, 0, 0, 0, 0,
    'I... um... well... turns out he doesn''t need the hearts anymore. Sorry about that! Hope it'
    ' wasn''t too inconvenient! A deal''s a deal though, so here is your reward. You can go ahead'
    ' and keep the yeti hearts. I hear they hold excellent nutritional value - if you''re into e'
    'ating.', 0),
(28485, 273, 4, 1, 0, 0, 0, 0, 0,
    'So it''s true, you did kill the beast! The people of Hillsbrad are indebted to you, $N. You'
    ' have made the land safer for our citizens.$B$BTake whatever you may desire from our coffe'
    'rs.', 0),
(28487, 66, 1, 0, 0, 0, 0, 0, 0,
    'Thank you, $N! I promise you that this is the last time I take this gear off.', 0),
(28489, 4, 1, 25, 0, 0, 0, 0, 0,
    'That''s a hefty load you''re carrying. It should keep my customers satisfied for the time be'
    'ing.$B$BHere is your pay, as promised.$B', 0),
(28491, 5, 5, 0, 0, 0, 0, 0, 0,
    'Nice work!  More pets for Kibler!', 0),
(28495, 5, 20, 274, 1, 0, 0, 0, 0,
    'WHAT!? No, don''t tell me that, $N! It can''t be true! My... I... I would never...$B$BI won'''
    't give up, $c. Just you wait and see. I will save those fawns!', 0),
(28506, 273, 15, 0, 0, 0, 0, 0, 0,
    'The time to act is now. The Stormpike must be crushed!', 0),
(28512, 1, 0, 0, 0, 0, 0, 0, 0,
    'Well whadda we have here?  You here to help?', 0),
(28514, 1, 0, 0, 0, 0, 0, 0, 0,
    'Oh, Oilfist sent you?  Hah!$b$bDid he ever tell you how he got the name Oilfist?  You''ll h'
    'ave to ask him about that one sometime.', 0),
(28515, 1, 0, 0, 0, 0, 0, 0, 0,
    'Oh, Oilfist sent you?  Hah!$b$bDid he ever tell you how he got the name Oilfist?  You''ll h'
    'ave to ask him about that one sometime.', 0),
(28521, 1, 2, 0, 0, 0, 0, 0, 0,
    'Greetings, $c - I stand guard here as both a speaker for the Timbermaw here in Wintersprin'
    'g and as a defender of the tribe.$B$BOur Winterfall brethren here in this frigid land have'
    ' fallen under the same corruptive sway as the furbolg of Felwood.  If you''ve come here off'
    'ering the Timbermaw furbolgs aid, then we are ready to accept such an offer.', 0),
(28524, 0, 0, 0, 0, 0, 0, 0, 0,
    'Oh, how nice of those dear furbolg. I feel so bad for them, cooped up in that hold, afraid'
    ' of the world.$B$BBut can you blame them? These Winterfall furbolg are turning just as vic'
    'ious as any in Felwood. I''d like to put a stop to it... if only for the sake of my own res'
    'earch, let alone the dear Timbermaw.', 0),
(28532, 66, 1, 5, 0, 0, 0, 0, 0,
    'So you''re to deploy to Stonetalon? Good, we''ll need your abilities to defeat the Alliance '
    'there.', 0),
(28538, 0, 0, 0, 0, 0, 0, 0, 0,
    '<Melisara''s voice pervades your thoughts.>$B$BThe humans will serve us in life and in deat'
    'h. I will be in contact with you shortly.', 0),
(28539, 0, 0, 0, 0, 0, 0, 0, 0,
    'The Horde has bored a giant pass into the mountains, and we have few enough sentinels to s'
    'pare. We have to find a way to stop them!', 0),
(28542, 66, 1, 5, 0, 0, 0, 0, 0,
    'Welcome. My brothers and I are dedicated to the redemption and rejuvenation of this once-s'
    'acred forest.', 0),
(28556, 5, 0, 0, 0, 0, 0, 0, 0,
    'Once Melisara is through with you we will detonate the explosives!', 0),
(28566, 0, 0, 0, 0, 0, 0, 0, 0,
    '<Melisara''s voice pervades your thoughts.>$B$BThey will see the bloodshed and they will he'
    'sitate. Hesitation will make them think twice about ever attacking us again.', 0),
(28568, 5, 21, 0, 0, 0, 0, 0, 0,
    'Most excellent! A new recruit has arrived. There is much to do... much to do I say.', 0),
(28571, 66, 1, 5, 0, 0, 0, 0, 0,
    'I was wondering when reinforcements would show up. Suit up, $n. It''s time to dispense some'
    ' justice!', 0),
(28573, 1, 0, 0, 0, 0, 0, 0, 0,
    'Would that you were a company, but we''ll have to make do with with what we have.', 0),
(28574, 66, 1, 5, 0, 0, 0, 0, 0,
    'Have you come to help us against the Wildhammers? The Warchief knows that what happens her'
    'e will be important to the Horde''s future.', 0),
(28575, 66, 1, 5, 0, 0, 0, 0, 0,
    'Is this all the warchief can spare? Don''t worry, you''ll be put to good use.', 0),
(28576, 0, 0, 0, 0, 0, 0, 0, 0,
    'There is much to be done here. Both of our enemies are relentless and would slaughter us w'
    'ithout mercy the moment we sheathe our blades.', 0),
(28577, 1, 1, 5, 0, 0, 0, 0, 0,
    'Perhaps you can help, $c.', 0),
(28578, 1, 0, 0, 0, 0, 0, 0, 0,
    'Perhaps you can help, $c.', 0),
(28579, 1, 0, 0, 0, 0, 0, 0, 0,
    'You must be here to help Fuselight! Let''s get you to the Badlands right away.', 0),
(28580, 1, 1, 5, 0, 0, 0, 0, 0,
    'Sure, I can get you to the Badlands, but when you get there, I want you to agree to help m'
    'y comrades.', 0),
(28587, 6, 1, 0, 0, 0, 0, 0, 0,
    'You come from Tarren Mill? You reek of death...', 0),
(28600, 5, 274, 16, 15, 0, 0, 0, 0,
    '<High Warlord Cromush''s face turns white.>$B$BTHEY HAVE FORSAKEN US? THEY HAVE FORSAKEN TH'
    'E HORDE? This cannot be!$B$BI...$B$B<Cromush falls to one knee.>$B$BI... I WILL BE FINE. W'
    'e will do this without their aid. To hell with the Frostwolf!', 0),
(28602, 1, 0, 0, 0, 0, 0, 0, 0,
    'Something tells me I''m going to need this.', 0),
(28603, 0, 0, 0, 0, 0, 0, 0, 0,
    '<Melisara''s voice pervades your thoughts.>$B$BPerfectly handled. You could easily be a Dea'
    'thstalker. And what could they have even done to you? You acted in self defense!$B$BNow to'
    ' deal with the final finger.', 0),
(28605, 1, 0, 0, 0, 0, 0, 0, 0,
    'With the Stormpike forces maimed, the time has come for detonation!', 0),
(28608, 2, 1, 0, 0, 0, 0, 0, 0,
    'Exactly what I needed.  You''ll be an asset to the Forsaken, $N.$b$bYou know, word has it t'
    'hat you were quite the $c in your previous life.  Perhaps I should assign you to a more ex'
    'citing task.', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (28614, 28615, 28616, 28617, 28619, 28620, 28634, 28635, 28636, 28640, 28643, 28644, 28645, 28646, 28647, 28651, 28652, 28653, 28672, 28733, 28742, 28744, 28747, 28748, 28749, 28750, 28756, 28849, 28881, 28885, 28962, 28966, 28971, 28972, 29066, 29101, 29122, 29123, 29125, 29126);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(28614, 0, 0, 0, 0, 0, 0, 0, 0,
    'Your actions prove yourself a mighty warrior to me and all the Timbermaw!$B$BLet us hope t'
    'he Winterfall will be defeated for good now...', 0),
(28615, 0, 0, 0, 0, 0, 0, 0, 0,
    'May the Winterfall never threaten the Timbermaw again. Thank you, $n.', 0),
(28616, 1, 273, 1, 5, 0, 0, 0, 0,
    'With the fingers destroyed and the hand shattered, the Stormpike will have no choice but t'
    'o scurry back to their cave in Alterac Valley.$B$B<Cromush spits.>$B$BWarchief Hellscream '
    'will hear about your bravery, $N.$B$BAnd rest assured that he will know of the Frostwolf c'
    'lan''s treason!', 0),
(28617, 5, 430, 0, 0, 0, 0, 0, 0,
    'I think that was just the start of it, $g bud:lady;! MORE INCOMING!', 0),
(28619, 66, 1, 5, 0, 0, 0, 0, 0,
    'At last, the Warchief''s reinforcements have arrived. The Dark Lady has plans for you, as s'
    'he does for us.', 0),
(28620, 6, 25, 1, 0, 0, 0, 0, 0,
    'That imbecile finally sent help, did he? These two orcs are a lost cause. They are stricke'
    'n with something that I have termed "Durnholde Syndrome." They were both locked up for so '
    'long that they grew an affinity for their captors. Now they sit upon my couch with their b'
    'ig, iron balls and cry.$B$BHopefully you will prove to be more useful.', 0),
(28634, 1, 1, 0, 0, 0, 0, 0, 0,
    'The itching has stopped - for now - but they will return.$B$BOh yes, they will return...', 0),
(28635, 6, 1, 0, 0, 0, 0, 0, 0,
    'Haunted? Ye could say that!', 0),
(28636, 1, 1, 273, 0, 0, 0, 0, 0,
    'They fight for their land even after death - much like the Forsaken. I will report back to'
    ' high command that Dun Garok is uninhabitable. Let them keep what they hold so dear.', 0),
(28640, 0, 0, 0, 0, 0, 0, 0, 0,
    'Alright! Don''t stop now, we''re after the big ones next!', 0),
(28643, 0, 0, 0, 0, 0, 0, 0, 0,
    'Zephyrus was a mighty adversary. Surely the remaining elementals will challenge you furthe'
    'r!$B$B<You open the guide that Jekyll gave to you.>', 0),
(28644, 0, 0, 0, 0, 0, 0, 0, 0,
    'Teracula was an even mightier adversary than Zephyrus.$B$B<You open the guide that Jekyll '
    'gave to you.>', 0),
(28645, 0, 0, 0, 0, 0, 0, 0, 0,
    'Now you know why the monster was called Bloodvenom. What challenges remain?$B$B<You open t'
    'he guide that Jekyll gave to you.>', 0),
(28646, 0, 0, 0, 0, 0, 0, 0, 0,
    'Though you have defeated the four elements, one final challenge awaits. What could it be?$'
    'B$B<You open the guide that Jekyll gave to you.>', 0),
(28647, 1, 4, 0, 0, 0, 0, 0, 0,
    'This is the first time anyone has actually completed the challenge. You truly are a powerf'
    'ul $c, $N. As promised, choose your reward.', 0),
(28651, 6, 0, 0, 0, 0, 0, 0, 0,
    'May the Dark Lady watch over you, $N.', 0),
(28652, 0, 0, 0, 0, 0, 0, 0, 0,
    'Yes?  And who might you be?', 0),
(28653, 1, 6, 0, 0, 0, 0, 0, 0,
    'Greetings, $n.$b$bI see you wield a weapon.  Can you fight?', 0),
(28672, 0, 0, 0, 0, 0, 0, 0, 0,
    'What do we have here?  A new $c, ready for battle, eh?', 0),
(28733, 1, 273, 5, 25, 0, 0, 0, 0,
    'PHEW! That was close! You''re a real natural with these plants, $c. You know, I brought the'
    ' seeds here with me from Lost Isles. I figure once I get them all figured out I''ll make a '
    'fortune in the deadly flower business!$B$BWha... LOOK! MORE ARE COMING!', 0),
(28742, 21, 0, 0, 0, 0, 0, 0, 0,
    'Amazing, kid. You''re a cut above! I went through about five different contracted hunters t'
    'rying to get that cat.$B$BWell, we found two of them after the Captain got the corpse, but'
    ' let''s not dwell on that...', 0),
(28744, 273, 1, 0, 0, 0, 0, 0, 0,
    'I think that made Stillwater angry. He''s sending the heavy-hitters after us now. No time t'
    'o lose, friend, let''s go!', 0),
(28747, 1, 5, 0, 0, 0, 0, 0, 0,
    'D... Do you hear that rumblin''? I think Stillwater is comin''! HOLY MOLY LOOK OUT!', 0),
(28748, 5, 1, 1, 0, 0, 0, 0, 0,
    'I can''t believe we defeated him, $n! That was the toughest fight yet, but there are still '
    'hundreds of crazed zombies roaming around Hillsbrad. We''ll need to stay alert.', 0),
(28749, 396, 0, 0, 0, 0, 0, 0, 0,
    'It''s about time you arrived, $c.', 0),
(28750, 396, 0, 0, 0, 0, 0, 0, 0,
    'It''s about time you arrived, $c.', 0),
(28756, 1, 0, 0, 0, 0, 0, 0, 0,
    'Your deeds do honor to those who fell in battle defending this hallowed ground.', 0),
(28849, 5, 0, 0, 0, 0, 0, 0, 0,
    'Another $c for the Highlands? Here, sign this indemnification waiver...', 0),
(28881, 6, 0, 0, 0, 0, 0, 0, 0,
    'What, you here to help?', 0),
(28885, 5, 18, 0, 0, 0, 0, 0, 0,
    'Oh no! My weapons and totems!$B$BThey''re destroyed!!!', 0),
(28962, 0, 0, 0, 0, 0, 0, 0, 0,
    'Candy buckets like this are located in inns throughout the realms. Go ahead... take some!', 0),
(28966, 0, 0, 0, 0, 0, 0, 0, 0,
    'Candy buckets like this are located in inns throughout the realms. Go ahead... take some!', 0),
(28971, 0, 0, 0, 0, 0, 0, 0, 0,
    'Candy buckets like this are located in inns throughout the realms. Go ahead... take some!', 0),
(28972, 0, 0, 0, 0, 0, 0, 0, 0,
    'Candy buckets like this are located in inns throughout the realms. Go ahead... take some!', 0),
(29066, 6, 5, 0, 0, 0, 0, 0, 0,
    'What? Blackhorn helped you combat the inferno but escaped in the process? That crafty weas'
    'el!$B$BIt''s not your fault, $N. He''d probably been plotting this the moment he saw the fla'
    'mes begin creeping up the mountain. We''ll have to deal with him later.', 0),
(29101, 0, 0, 0, 0, 0, 0, 0, 0,
    '<Mylune''s voice echoes in your head, along with an unwanted image of playful kittens.>$B$B'
    'You saved the wee turtles, $N! I hope you gently, lovingly kicked them as hard as you poss'
    'ibly could.', 0),
(29122, 1, 0, 0, 0, 0, 0, 0, 0,
    'Hooray! It just goes to show you, when a turtle puts his mind to something -$B$B<Mylune is'
    ' distracted by a butterfly and never finishes her thought.>', 0),
(29123, 1, 0, 0, 0, 0, 0, 0, 0,
    'Well-fought, $N. Take a break from the flames for a while.$b$bHyjal will live to see anoth'
    'er day, and when that day comes, I will need you alive.', 0),
(29125, 1, 0, 0, 0, 0, 0, 0, 0,
    '<Immediately after touching the final spirit of Malorne, you hear Matoclaw''s voice.>$b$bWe'
    'll done, $N. With the horns of Malorne on our side, we stand a chance against one of the F'
    'irelands'' most difficult foes: Galenges.', 0),
(29126, 1, 0, 0, 0, 0, 0, 0, 0,
    'Galenges has fallen, the unbreakable is broken... but our work is not done.', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (29127, 29128, 29137, 29139, 29141, 29142, 29143, 29145, 29147, 29148, 29149, 29159, 29160, 29161, 29162, 29163, 29164, 29165, 29166, 29177, 29179, 29182, 29189, 29192, 29195, 29196, 29197, 29198, 29199, 29200, 29201, 29202, 29205, 29206, 29210, 29211, 29214, 29215, 29243, 29245);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(29127, 1, 0, 0, 0, 0, 0, 0, 0,
    'Well-fought, $N. Take a break from the flames for a while.$b$bHyjal will live to see anoth'
    'er day, and when that day comes, I will need you alive.', 0),
(29128, 1, 66, 0, 0, 0, 0, 0, 0,
    'A job well done, soldier. While our mission in the Firelands is critical, we must not forg'
    'et about the well-being of Hyjal.$b$bSpeak with my brother again tomorrow, and he will hav'
    'e another squad prepared for you.', 0),
(29137, 1, 0, 0, 0, 0, 0, 0, 0,
    'We''re grateful for your support. Your presence on the battlefield gives us the time we nee'
    'd to refortify. Your efforts make all the difference.', 0),
(29139, 1, 0, 0, 0, 0, 0, 0, 0,
    'We will win this battle. Whatever it takes, we will not let these elementals back into Hyj'
    'al.', 0),
(29141, 1, 0, 0, 0, 0, 0, 0, 0,
    'The elementals shall grow to fear you.', 0),
(29142, 1, 0, 0, 0, 0, 0, 0, 0,
    'Good. Our enemies now know that our strength is to be feared.', 0),
(29143, 1, 0, 0, 0, 0, 0, 0, 0,
    'Well done, $c. I''ll have to make more use of your skills in the future.', 0),
(29145, 1, 0, 0, 0, 0, 0, 0, 0,
    '$N. It is good to see you again. Our gate is nearly opened.', 0),
(29147, 1, 0, 0, 0, 0, 0, 0, 0,
    '<Amidst the chirps, hoots, and frenzied caws of your fellow birds, you hear the voice of M'
    'atoclaw speaking to you from afar.>$b$bWell done, $r. Now that the flock is assembled, we '
    'strike.', 0),
(29148, 0, 0, 0, 0, 0, 0, 0, 0,
    'Well done, champion.', 0),
(29149, 1, 0, 0, 0, 0, 0, 0, 0,
    'Well-fought, $n. Take a break from the flames for a while.$b$bHyjal will live to see anoth'
    'er day, and when that day comes, I will need you alive.', 0),
(29159, 0, 0, 0, 0, 0, 0, 0, 0,
    'Wonderful! The more spiders we clear out, the easier it will be to push forward.', 0),
(29160, 0, 0, 0, 0, 0, 0, 0, 0,
    'Wonderful work, $c. Let''s hope those little spider bites aren''t infectious.', 0),
(29161, 1, 1, 0, 0, 0, 0, 0, 0,
    '<Mylune''s thoughts echo in your mind, along with unwanted images of flowers and squirrels.'
    '>$B$BOh, you did it, $N! The baby bears are so happy.$B$BI''m beginning to think they''ve st'
    'arted doing this on purpose.', 0),
(29162, 1, 0, 0, 0, 0, 0, 0, 0,
    'Oh NO you''re covered in SPIDER-SPORCH!$B$B<Mylune hides her eyes from the sight of you.>$B'
    '$BYou''re such a brave $r. I hope you''ll go into the Firelands soon and step on ALL the spi'
    'ders.', 0),
(29163, 1, 0, 0, 0, 0, 0, 0, 0,
    'Well-fought, $N. Take a break from the flames for a while.$b$bHyjal will live to see anoth'
    'er day, and when that day comes, I will need you alive.', 0),
(29164, 0, 0, 0, 0, 0, 0, 0, 0,
    '<Matoclaw''s familiar voice enters your consciousness.>$b$bYes, $n, you are ready. Now, we '
    'strike against Lylagar.', 0),
(29165, 0, 0, 0, 0, 0, 0, 0, 0,
    'I heard your triumphant cries echo across the mountain cliffs.$b$bI also heard Lylagar utt'
    'er a... different type of cry.', 0),
(29166, 0, 0, 0, 0, 0, 0, 0, 0,
    'I will have these packaged and shipped off right away.', 0),
(29177, 1, 2, 0, 0, 0, 0, 0, 0,
    'Well done, $c. I hope you don''t forget about us here in the Hatchery.', 0),
(29179, 1, 0, 0, 0, 0, 0, 0, 0,
    'Your continued efforts are appreciated, $c. We will win this war as long as people like yo'
    'u stand beside us.', 0),
(29182, 1, 0, 0, 0, 0, 0, 0, 0,
    'These skies are indeed oppressive, but we''ve been able to navigate them for the most part.'
    '$B$BWe may need your help to secure additional landing territory past the Furnace. I will '
    'call for you when we are ready.', 0),
(29189, 0, 0, 0, 0, 0, 0, 0, 0,
    'Our lost allies have already made it back. They are shaken, but alive. Thank you for rescu'
    'ing them.', 0),
(29192, 0, 0, 0, 0, 0, 0, 0, 0,
    'I am impressed, $c. Your deeds will be remembered among the Shadow Wardens.', 0),
(29195, 1, 0, 0, 0, 0, 0, 0, 0,
    'Leyara... she lives. I sense Fandral''s hand at play here...', 0),
(29196, 5, 1, 0, 0, 0, 0, 0, 0,
    'What happened up there? I saw fire and... never mind, you can tell me later. We have other'
    ', more immediate matters to attend to.', 0),
(29197, 5, 1, 0, 0, 0, 0, 0, 0,
    '$N! You''re back!$b$bThey''ve pushed us back to the Sanctuary. We are vastly outnumbered. At'
    ' this rate, the Guardians of Hyjal stand little chance of survival.$b$bI''m glad you''re her'
    'e with us.', 0),
(29198, 1, 1, 1, 0, 0, 0, 0, 0,
    'Malorne''s strength alone may have just saved Kalimdor. To imagine, Malorne has returned to'
    'day, after so long an absence...$b$b<Malfurion surveys the area.>$b$bWe''ve taken heavy los'
    'ses. Though the immediate threat is no longer present, our forces will need time to heal, '
    'and to put out any remaining fires here in Hyjal.$b$bOur attack on the Firelands will have'
    ' to wait.', 0),
(29199, 1, 1, 0, 0, 0, 0, 0, 0,
    'Excellent work. I will send for our reinforcements right away.', 0),
(29200, 273, 5, 6, 0, 500, 500, 0, 0,
    '<Matoclaw listens intently as you explain what happened.>$b$b<She is visibly distressed.>$'
    'b$bYou deviated from our plan, $N. Our attack was supposed to happen today! All this prepa'
    'ration... how will we succeed without the aid of Hamuul?', 0),
(29201, 1, 0, 0, 0, 0, 0, 0, 0,
    'Very well done, $c. We''ve managed to take a foothold in our enemy''s realm without their no'
    'tice. Our armies are moving through to establish a front as we speak.$B$BWe have a long, b'
    'rutal war ahead of us. It is my hope that you''ll be around to help us see it through.', 0),
(29202, 1, 274, 1, 0, 0, 0, 0, 0,
    'Yes, Hamuul lives. You can visit him in the tent behind me, but please, be careful. He is '
    'in a fragile condition, and we are doing everything in our power just to keep him alive an'
    'd comfortable.$b$bWhoever did this to the Arch Druid showed no mercy. I hope that you are '
    'someday able to return the favor.', 0),
(29205, 1, 0, 0, 0, 0, 0, 0, 0,
    'Well done, $c. This should prove a good staging ground for pushing further into enemy terr'
    'itory.$B$BI sense Druids of the Flame nearby. Perhaps we shall have some sport of them as '
    'well.', 0),
(29206, 1, 0, 0, 0, 0, 0, 0, 0,
    'Glad to see the Skylord was finally able to get someone capable through without wings. Our'
    ' flight has been of little use to us in these confined spaces and amidst the thermals beyo'
    'nd this ridge.$B$BLooks like we''ll have to resort to more conventional tactics. You game?', 0),
(29210, 1, 0, 0, 0, 0, 0, 0, 0,
    'Well done!$B$BThey''ve been attempting to start rituals of this sort all over the Molten Fr'
    'ont, but we''ve been able to thwart them every time so far. Hopefully you will be present i'
    'n the future to help us keep up that trend.', 0),
(29211, 0, 0, 0, 0, 0, 0, 0, 0,
    'It is destroyed? Good. I doubt this will deter Fandral for long, but we must gain every ad'
    'vantage we can muster.', 0),
(29214, 0, 0, 0, 0, 0, 0, 0, 0,
    'I see. It is time for us to join the hunt in the Firelands then. My sisters will be with y'
    'ou, $c.', 0),
(29215, 0, 0, 0, 0, 0, 0, 0, 0,
    'Hello, $n. It''s good to see you again.$B$BYou needn''t worry. We''ve settled in quite well. '
    'I''ve dispatched several of my wardens to assist in hunting down the Druids of the Flame, a'
    'nd I''ve drawn assault plans for the Forlorn Spire. When the time is right, perhaps you wil'
    'l join us there.', 0),
(29243, 5, 0, 0, 0, 0, 0, 0, 0,
    'Very well done, $n! This should delay them significantly.$B$BIf we keep this up, we can ea'
    'sily push the fight back to Ragnaros himself.', 0),
(29245, 0, 0, 0, 0, 0, 0, 0, 0,
    'Fascinating! It appears to be an acorn!', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (29249, 29254, 29255, 29257, 29263, 29264, 29265, 29272, 29273, 29274, 29275, 29276, 29278, 29279, 29280, 29281, 29282, 29283, 29284, 29287, 29288, 29290, 29293, 29295, 29296, 29297, 29299, 29304, 29305, 29315, 29317, 29319, 29320, 29322, 29326, 29332, 29333, 29334, 29360, 29361);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(29249, 0, 0, 0, 0, 0, 0, 0, 0,
    'A red flower pops its head out of the soil.', 0),
(29254, 0, 0, 0, 0, 0, 0, 0, 0,
    'Oh my! Who''s your little friend? It followed you, you say?', 0),
(29255, 0, 0, 0, 0, 0, 0, 0, 0,
    'It isn''t very pleasant-smelling, but this should fix the Lasher right up.', 0),
(29257, 0, 0, 0, 0, 0, 0, 0, 0,
    'Thank you, $N. I will start analyzing these samples at once.', 0),
(29263, 11, 5, 0, 0, 0, 0, 0, 0,
    'Ah knew Ricket''s bombs''d come in handy. Twas just a matter ah findin'' somethin'' big enough'
    ' to explode.', 0),
(29264, 0, 0, 0, 0, 0, 0, 0, 0,
    'I like the way you work, $N.', 0),
(29265, 1, 0, 0, 0, 0, 0, 0, 0,
    'These things never cease to amaze me. Whether they''re actual plants, or just delicate ston'
    'e formations, the fact that they can grow in such hostile conditions astounds me.$b$bI''ll '
    'have these sent to Avrilla for analysis right away.', 0),
(29272, 11, 1, 2, 0, 0, 0, 0, 0,
    'You! You''re the one who saved Anren. My best friend, Anren.$b$bWe got separated in that ca'
    've. I didn''t know what to do without Anren.$b$bYou are a resourceful $c. We may call upon '
    'you later to assist us in our reconnaissance missions. With your help, Anren and I might n'
    'o longer face the terrifying risk of being separated from one another.', 0),
(29273, 1, 1, 2, 0, 0, 0, 0, 0,
    'These results will go a long way to help us understand the fire hawks, and - more importan'
    'tly - Alysrazor, their new, fiery queen.$b$bTholo and I are thankful that you''ve been help'
    'ing us out.', 0),
(29274, 11, 1, 2, 0, 0, 0, 0, 0,
    'This ash may seem indistinguishable from any other type of ash you find on this forsaken i'
    'sland, but trust me... you have found the right stuff.$b$bWe will have it analyzed immedia'
    'tely.$b$bReturn again soon. While I do enjoy spending time with Anren, we also appreciate '
    'your company, $N.', 0),
(29275, 5, 1, 2, 0, 0, 0, 0, 0,
    'Anren, look what $N found! This is exactly what we needed!$b$bIt will take us some time to'
    ' look through these supplies. For now, you have our thanks.', 0),
(29276, 2, 1, 2, 0, 0, 0, 0, 0,
    'You are an asset to our cause, $N. Tholo and I thank you.', 0),
(29278, 0, 0, 0, 0, 0, 0, 0, 0,
    'Fantastic! Now ah kin get ta work.', 0),
(29279, 1, 0, 0, 0, 0, 0, 0, 0,
    'Of course. I will see to it that the sacred waters are transported through the portal righ'
    't away.$B$BThank you, $c.', 0),
(29280, 1, 0, 0, 0, 0, 0, 0, 0,
    'You will be pleased to know that the waters arrived safely. With the moonwell filled, and '
    'the shade of the Sentinel Tree upon us, I can almost forget we''re in the Firelands for mom'
    'ents at a time.$B$BI''ve spread the moonwell''s blessing upon these trees and bushes. Take t'
    'he fruit with you before you venture out. It is more refreshing than you can possibly imag'
    'ine.', 0),
(29281, 1, 0, 0, 0, 0, 0, 0, 0,
    'I was wondering if those two would come in handy. They''ve seemed quite out of place ever s'
    'ince they arrived.$B$BI saw Ricket around here just a moment ago. I''ll gladly send her bac'
    'k through the portal with you. She''s less likely to be blowing up any local plant life on '
    'that side of things anyway.$B$BLet''s see... where is she...', 0),
(29282, 1, 0, 0, 0, 0, 0, 0, 0,
    'Hey you! Good to see you again!$B$BI''m settled in good and fine, actually! It''s good to be'
    ' with good old Damek again. I never thought I''d be mixing with a dwarf so well, but he and'
    ' I, we''ve got like minds on all the important stuff.$B$BYou go do your thing. Don''t be wor'
    'rying about us. If we cook up any good toys for you, we''ll be sure to let ya know!', 0),
(29283, 1, 0, 0, 0, 0, 0, 0, 0,
    'I understand. We are prepared. We shall join the march and meet you on the far side of the'
    ' portal.', 0),
(29284, 1, 0, 0, 0, 0, 0, 0, 0,
    'You chose a wise time to call upon us, $c. I was concerned for our ability to stand agains'
    't the elements in this realm, but the protection of the Sentinel Tree has proven far more '
    'than sufficient shelter.$B$BWe will do anything we can to aid your efforts here. Witherbra'
    'nch has met with your other allies and is discussing a way to corner some of Ragnaros'' lie'
    'utenants. You should speak with them when the time comes.', 0),
(29287, 1, 0, 0, 0, 0, 0, 0, 0,
    'This will do perfectly! Come see me again in a day or two and we''ll see how things have pr'
    'ogressed.', 0),
(29288, 1, 0, 0, 0, 0, 0, 0, 0,
    'They look to have singed your gloves a bit, but I don''t see any damage otherwise. Well don'
    'e, $c.$B$BCome by again within the next few days to see how the training has gone.', 0),
(29290, 1, 0, 0, 0, 0, 0, 0, 0,
    'I take it your assault was a success! Brilliant. This could be a key moment in opening up '
    'Ragnaros'' defenses.', 0),
(29293, 1, 0, 0, 0, 0, 0, 0, 0,
    'Several of our brothers and sisters passed by while returning to the safety of the Sentine'
    'l Tree. You did very well out there, $n. Thank you.', 0),
(29295, 0, 0, 0, 0, 0, 0, 0, 0,
    'This''ll do. Nice work, $N.', 0),
(29296, 1, 0, 0, 0, 0, 0, 0, 0,
    'Well done, $n. It''s good to know I can count on you.', 0),
(29297, 0, 0, 0, 0, 0, 0, 0, 0,
    'Those blasted burds are dead? Good riddance!', 0),
(29299, 0, 0, 0, 0, 0, 0, 0, 0,
    'Did it work? So my theory was correct?', 0),
(29304, 1, 0, 0, 0, 0, 0, 0, 0,
    'Good, $c. The enemy may be tough, but you have proven today that you are tougher.', 0),
(29305, 5, 0, 0, 0, 0, 0, 0, 0,
    'Very well done, $n! This should delay them significantly.$B$BIf we keep this up, we can ea'
    'sily push the fight back to Ragnaros himself.', 0),
(29315, 396, 0, 0, 0, 0, 0, 0, 0,
    'These smell absolutely wretched. Perfect!', 0),
(29317, 21, 0, 0, 0, 0, 0, 0, 0,
    'Ah! THERE it is! How ever did you find it?$B$BWell, no matter. My apprentices weren''t able'
    ' to recover the head despite hours splashing about in the slime, though they DID recover t'
    'his bag of shiny things... perhaps you''ve a use for what''s inside?$B$BMy thanks.', 0),
(29319, 396, 0, 0, 0, 0, 0, 0, 0,
    'Excellent work, $N. I''ll see that these are, ah, disposed of immediately.$B$BAfter all, wh'
    'at would our fine apothecaries want with an army of monstrous, poison-spitting, flesh-eati'
    'ng super-toads?', 0),
(29320, 396, 0, 0, 0, 0, 0, 0, 0,
    'That''s a fine, fat pike, $N.  Well done.', 0),
(29322, 396, 0, 0, 0, 0, 0, 0, 0,
    'These slimes look perfect.  I will send these along to Eunice for preparation, thank you.', 0),
(29326, 274, 5, 0, 0, 0, 0, 0, 0,
    'It can''t be over. We mustn''t give up hope!', 0),
(29332, 396, 0, 0, 0, 0, 0, 0, 0,
    'Ah, what a luscious batch of lilies. Bravo! I''ll boil them down right away...', 0),
(29333, 396, 0, 0, 0, 0, 0, 0, 0,
    'You must be quite the swimmer... all I can manage is the dead man''s float.$B$BIn any case,'
    ' excellent batch of snails you''ve gathered. Thank you.', 0),
(29334, 396, 0, 0, 0, 0, 0, 0, 0,
    'Oh, and just as I was nearly out. Thank you!', 0),
(29360, 396, 0, 0, 0, 0, 0, 0, 0,
    'Ah!  Perfect!  Fat, slow and ready to be eaten!  Next up, we will feed them to our spiders'
    '.  Fatten them up, and then, we feed the spiders to the frogs...$b$bListen to me go on.  Y'
    'ou don''t need to know all the details.  This is just a small step in a grand cuisine in a '
    'grand scheme.', 0),
(29361, 396, 0, 0, 0, 0, 0, 0, 0,
    'The dead feed the flies.  The flies feed the spiders.  The spiders feed the frogs.  The fr'
    'ogs feed our moat monster... It''s a beautiful circle of life with the goal of ending life.', 0);
DELETE FROM `quest_offer_reward` WHERE `ID` IN (29374, 29375, 29376, 29377, 29387, 29389, 29400, 29439, 29440, 226920, 226926, 226930, 226952, 226979);
INSERT INTO `quest_offer_reward` (`ID`, `Emote1`, `Emote2`, `Emote3`, `Emote4`, `EmoteDelay1`,
    `EmoteDelay2`, `EmoteDelay3`, `EmoteDelay4`, `RewardText`, `VerifiedBuild`) VALUES
(29374, 0, 0, 0, 0, 0, 0, 0, 0,
    'That will show the fools in the Alliance who is the strongest.$b$bTake these treats and tr'
    'eat yourself to something nice, $c.', 0),
(29375, 0, 0, 0, 0, 0, 0, 0, 0,
    'I didn''t notice a smell before, but I''ve come to expect weak magic from those Alliance hag'
    's.  However, the orc guards complained enough and will surely appreciate your efforts.', 0),
(29376, 1, 0, 0, 0, 0, 0, 0, 0,
    'NOW is the time of the Forsaken! Power to the Forsaken - NOW AND FOREVER!!!', 0),
(29377, 1, 0, 0, 0, 0, 0, 0, 0,
    'Ah, so it is done.  A momentary setback, but if it is as annoying as their attacks have be'
    'en, then it is worth it.$b$bThe children learned about your adventure and were very excite'
    'd.  They seemed to revel in the mayhem that you helped bring about... Oh those little rasc'
    'als...$b$bThey did want you to have some of these treats as a reward.  Enjoy, $n.', 0),
(29387, 0, 0, 0, 0, 0, 0, 0, 0,
    'Thank you for answering our call for aid, $N.', 0),
(29389, 0, 0, 0, 0, 0, 0, 0, 0,
    'Thank you for answering our call for aid, $N.', 0),
(29400, 0, 0, 0, 0, 0, 0, 0, 0,
    'The Wickerman ceremony is a time honored tradition.  It is good to see the Horde joining u'
    's in celebration.', 0),
(29439, 1, 0, 0, 0, 0, 0, 0, 0,
    'It would appear my message has been heard in Stormwind.$B$BThank you, $n. Let us get to wo'
    'rk...', 0),
(29440, 1, 0, 0, 0, 0, 0, 0, 0,
    'I see my message has reached Orgrimmar.$B$BThank you, $n. Let us get to work...', 0),
(226920, 396, 0, 0, 0, 0, 0, 0, 0,
    'It''s about time you arrived, $c.', 0),
(226926, 0, 0, 0, 0, 0, 0, 0, 0,
    'Word arrived shortly before you did, $N.  With the Scourge ejected from Andorhal, the Fors'
    'aken has cemented its foothold in Lordaeron.', 0),
(226930, 6, 1, 0, 0, 0, 0, 0, 0,
    'Burning bodies?  No survivors?  I guessed correctly.$b$bAll the better!  We''re better off '
    'without the Scarlet taint upon Lordaeron.  They epitomized all the worst things about huma'
    'ns.', 0),
(226952, 1, 0, 0, 0, 0, 0, 0, 0,
    'Welcome, $c.  As you can see, our camp is a joint expedition between Argent Crusade member'
    's and Cenarion Circle druids, but we welcome all who wish to help heal the land.', 0),
(226979, 2, 0, 0, 0, 0, 0, 0, 0,
    '$N.  The Dark Lady watches over you.', 0);

-- 2. Hand-in (request items) text
DELETE FROM `quest_request_items` WHERE `ID` IN (7163, 7164, 7165, 7166, 7167, 11403, 13640, 13651, 13796, 13797, 13869, 13872, 13874, 13875, 13880, 13883, 13920, 13922, 13928, 13942, 13977, 13979, 13983, 14118, 14131, 14190, 14192, 14197, 14201, 14230, 14249, 14250, 14258, 14263, 14270, 14308, 14310, 14323, 14324, 14370);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`,
    `VerifiedBuild`) VALUES
(7163, 1, 0,
    '<Warmaster Laggrond salutes you.>$B$BIt is your time, $N. You have done much for the Frost'
    'wolf Clan and in doing so, earned a place as not only a soldier of Frostwolf but also as a'
    ' friend.$B$BWell done! Present your initiate''s insignia.', 0),
(7164, 1, 0,
    'It is good to see you again, $C. I had not expected you to return. Alas, you have proven y'
    'ourself a brave and honorable soldier of the Frostwolf.$B$BYour time has come again, $N. Y'
    'ou have earned a new ranking and as such, a new insignia denoting this rise in stature.$B$'
    'BPresent your insignia.', 0),
(7165, 1, 0,
    'So many slain. Blood drenches the fields. Yet... You live... You have persevered. You have'
    ' led our armies to many victories. For this, then, soldier, you have earned a new rank.$B$'
    'BPresent your insignia.', 0),
(7166, 1, 0,
    'Your radiate command and power, $C. Exalted in the eyes of Frostwolf - the enemy cowers at'
    ' the mention of your name.$B$BRise, Hero of Frostwolf. Rise and be honored!$B$BPresent you'
    'r insignia.', 0),
(7167, 1, 0,
    'Drek''Thar sings your praises. Kalimdor is abuzz with tales of your heroics. The Warchief g'
    'lows - your stalwart defense of our clan has pleased him greatly.$B$BYou have earned the E'
    'ye of Command.$B$BPresent your insignia, Commander $N.', 0),
(11403, 1, 1,
    '$n, it is good to see you again.  I''m sure the children enjoy tales of your heroism.', 0),
(13640, 0, 0,
    'Did you get the wood you need?', 0),
(13651, 5, 6,
    'Were you able to collect the oil we need, $c?', 0),
(13796, 51, 0,
    '$N, you have returned.', 0),
(13797, 0, 0,
    'Have you collected the ore we need?', 0),
(13869, 51, 51,
    'Have you the remains, little one?', 0),
(13872, 0, 0,
    '<The worgen gives you a blank look as you walk up to him.>', 0),
(13874, 6, 6,
    'Do you think that you retrieved all of the troll charms from Thistlefur Hold?$B$BIf any ar'
    'e left behind, the Thistlefur tribe will continue to be influenced by them, and eventually'
    ' they will attack this place.', 0),
(13875, 0, 0,
    'Hello, $n.', 0),
(13880, 34, 34,
    'Done?', 0),
(13883, 0, 0,
    'Were you able to recover that armor plating, $r?', 0),
(13920, 0, 0,
    'Yes, $r?', 0),
(13922, 1, 1,
    'Five moonstones are required to assure that the girl is healed.', 0),
(13928, 1, 0,
    'I''m amazed that you broke through the Horde lines and managed to get in here, $r.', 0),
(13942, 0, 0,
    'Let''s see what you''ve brought me, $r.', 0),
(13977, 0, 0,
    'Whatcha got there, boss?', 0),
(13979, 6, 6,
    'Did you shut that disgusting, wart-ridden goblin up for good?', 0),
(13983, 0, 0,
    'You got those parts I need, friend?', 0),
(14118, 0, 0,
    'You smell of fresh kill, $c.', 0),
(14131, 0, 0,
    'So tired, it''s hard to concentrate.', 0),
(14190, 0, 0,
    '<Strange goblin speakers hiss and crackle.>', 0),
(14192, 0, 0,
    '<The weapons cabinet is loaded with heinous and broken experimental devices, some of which'
    ' still have goblin limbs attached. You discover the laser drill lovingly ensconced in a ve'
    'lvet-lined wooden case.>', 0),
(14197, 6, 6,
    'Did you get my shipment together?', 0),
(14201, 0, 0,
    'Have you gotten your hands dirty for me?', 0),
(14230, 0, 0,
    'And here you are... back... talking to me again. I assume this means that you have my book'
    '?', 0),
(14249, 0, 0,
    'My robe''s looking pretty good. Did you bring those feathers?', 0),
(14250, 1, 1,
    'I heard a few explosions. I can hardly tell if one of them was yours or not... these gobli'
    'ns can be quite a nuisance.', 0),
(14258, 0, 0,
    'I hope you have more ammo for me. I''ve got nothing to shoot off over here but my mouth!', 0),
(14263, 0, 0,
    'Do you have that thyme for me?', 0),
(14270, 0, 0,
    'The Naga power stone pulses with an expectant hum.', 0),
(14308, 0, 0,
    '<Greely''s squeaky voice peels through a set of speakers.>$B$BRocketway to Secret Lab! Rock'
    'etway to Secret Lab! Come in, Secret Lab...', 0),
(14310, 0, 0,
    'Don''t worry about the residual effects of all those burning chemicals in the lab. Hair gro'
    'ws back!', 0),
(14323, 0, 0,
    'The Azshari Sea Sponge undulates with living water.', 0),
(14324, 5, 0,
    'You''re back!', 0),
(14370, 0, 0,
    'Have you got more samples? Careless adventurers have been looting this stuff for years - t'
    'hey don''t know how precious it is!', 0);
DELETE FROM `quest_request_items` WHERE `ID` IN (14371, 14385, 14428, 14429, 14431, 14432, 14433, 14464, 14469, 14470, 14486, 24449, 24458, 24686, 24691, 24700, 24701, 24702, 24708, 24709, 24715, 24717, 24718, 24719, 24730, 24734, 24736, 24737, 24740, 24742, 24865, 24866, 24906, 24926, 24949, 24957, 24962, 24972, 24975, 24976);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`,
    `VerifiedBuild`) VALUES
(14371, 274, 274,
    'I probably should''ve warned you that mistwing chimaeras can shoot lightning. ', 0),
(14385, 0, 0,
    'Once you have the laxative, try to feed it to Gormungan. And maybe give him a magazine or '
    'something. Do it for science!', 0),
(14428, 0, 0,
    '<Andorel''s distorted face appears within the scrying stone.>$B$B$n, have you made contact?'
    ' What can you tell me?', 0),
(14429, 0, 0,
    '<Andorel''s image is blurry and indistinct. He squints at you and taps against the glass of'
    ' the scrying stone.>$B$B$n, is that you? The resolution on this stone is terrible. What ki'
    'nd of hardware are they using?', 0),
(14431, 1, 1,
    'The Blackmaw are ferocious. Were they ever to organize, they would prove to be an immense '
    'disruption to our work here.', 0),
(14432, 0, 0,
    'How goes the hunt? I sampled that briaroot stuff myself once, but it was too bitter, even '
    'for an old gravel-eater like myself.', 0),
(14433, 6, 6,
    'Do you have the robes? Andorel here has been whipping up some magic for us to use.', 0),
(14464, 1, 0,
    'I trust you''ve got good news, $n?', 0),
(14469, 1, 1,
    'Nothing wrong with recycled goods.', 0),
(14470, 6, 6,
    'Where''s my rocket launcher, recruit?', 0),
(14486, 1, 1,
    'The blood elves eat those tablets up. Top dollar.', 0),
(24449, 5, 0,
    'Ah, the $G man:woman; of the hour!', 0),
(24458, 6, 0,
    'What''s that you''ve got there - did Grapplehammer send you?', 0),
(24686, 0, 0,
    'Have you obtained the seeds yet?', 0),
(24691, 0, 0,
    'I need a lot of them because I''ve got to pay for shipping, handling, marketing... oh, and '
    'I''ve got to pay you as well.', 0),
(24700, 0, 0,
    'Have you obtained the tarblossoms yet?  I don''t see them...', 0),
(24701, 0, 0,
    'Did you find anything good?', 0),
(24702, 0, 0,
    'Sturdy mount and trusted friend.$b$bDied shortly after the Cataclysm.  He always hated lou'
    'd noises.$b$bIn lieu of flowers, please drop off a few Bloodpetal sprouts.  In life, he lo'
    'ved nothing more.', 0),
(24708, 0, 0,
    'Have you found anything?  Did it work?', 0),
(24709, 0, 0,
    'Is the deed done?  Did you manage to salvage his notes?', 0),
(24715, 0, 0,
    '<A-Me 01 has gone into power save mode.>', 0),
(24717, 2, 2,
    'I never know what style is in vogue, so I''ll want a few different colors.  Try to get hide'
    's from each different type of gorilla there.', 0),
(24718, 1, 0,
    'Red fur?  What''re you waiting for!  Go back and get that red gorilla!  I''ll pay you double'
    '!', 0),
(24719, 6, 6,
    'Have you gotten any of the claws yet?', 0),
(24730, 1, 1,
    'Think whatever you want of me, but they''re not going to care if the bones they get to rese'
    'arch are from ancient stegodons and diemetradons or the ones that almost devoured us whole'
    'sale when we were trying to set up our camps.  I''ll just be happy if we get out of here al'
    'ive...', 0),
(24734, 0, 0,
    'Ringo''s sack rests on the rock in front of you.', 0),
(24736, 1, 1,
    'Every great vehicle needs a name... I was thinking I''d call it... Pwned!', 0),
(24737, 4, 4,
    'Tara''s done it again -- this super sticky glue will be all the rage!', 0),
(24740, 6, 6,
    'Do you think the volcano is active?  I wonder why it didn''t explode when the cataclysm hit'
    '.', 0),
(24742, 1, 1,
    'I''d go there myself, but... I''m a little scared of the fire elementals there!', 0),
(24865, 0, 0,
    'What have you got there?', 0),
(24866, 0, 0,
    'Yes, $N?', 0),
(24906, 0, 0,
    'Let''s see what you''ve got.', 0),
(24926, 6, 0,
    'Wh... what''s this?', 0),
(24949, 0, 0,
    'Let''s see what you''ve got. You''re not hiding any for yourself, are you? You''ll never find '
    'a buyer without me, you know.', 0),
(24957, 1, 1,
    'Have you got enough? These ogres don''t look like the type to like small portions.', 0),
(24962, 1, 0,
    'Ah, so you''ve arrived. Good. I overheard that a few others were able to escape "death" and'
    ' were heading into town. Perhaps that resilience will pay off in the future also.$B$BYou m'
    'ay thank Sylvanas for your freedom... freedom of mind and body. Though you still remain to'
    'rtured by the plague and its effects, you are now free to come and go as you see fit.', 0),
(24972, 0, 0,
    'Yes, what do you want?', 0),
(24975, 6, 6,
    'Were you able to gather 10 pumpkins yet, $N?', 0),
(24976, 0, 0,
    'I''ve got a feeling this will be my best batch yet, good $c.', 0);
DELETE FROM `quest_request_items` WHERE `ID` IN (24977, 24979, 24981, 24988, 24990, 24994, 24995, 24996, 24997, 24998, 25004, 25005, 25013, 25014, 25020, 25029, 25038, 25056, 25062, 25063, 25065, 25068, 25090, 25107, 25224, 25234, 25270, 25271, 25272, 25273, 25274, 25276, 25297, 25298, 25321, 25353, 25355, 25372, 25385, 25408);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`,
    `VerifiedBuild`) VALUES
(24977, 5, 0,
    'Stay away, foul and unholy creature!  May the Light protect me!  The Scarlet Crusade shall'
    ' rid Azeroth of your...$b$b...oh wait.  Is that food for me?  I am so hungry...', 0),
(24979, 0, 0,
    'A letter?  What does it say?', 0),
(24981, 1, 1,
    'We shall herd the Scarlet Crusade like cattle to their demise.', 0),
(24988, 6, 6,
    'Do you have five duskbat pelts yet, $N?', 0),
(24990, 5, 5,
    'Have you collected the darkhound blood yet, $N? Time is fleeting!', 0),
(24994, 6, 6,
    '<The apothecary mutters to himself.>$b$bThey brought me gloom weed?  GLOOM WEED?!', 0),
(24995, 6, 6,
    '$N, were you able to obtain those scales from the murlocs?', 0),
(24996, 14, 0,
    'Why if I had my trusted rifle you''d be as good as dead, $C.  Just wait until the Steam Tan'
    'k Brigade arrives to rescue me!', 0),
(24997, 0, 0,
    'Is your task complete?  Have you destroyed those dog-things and drained them of their icho'
    'r?', 0),
(24998, 6, 6,
    'Yes?', 0),
(25004, 0, 0,
    'Our battles with the Scourge wage on, $N.  Do your part and throw those cursed, mindless u'
    'ndead back into the Plaguelands!', 0),
(25005, 0, 0,
    'The fetor of Scourge hangs about you, $n.  What is it you seek?', 0),
(25013, 6, 6,
    'Do you have some venom from a Vicious Night Web Spider yet, $N?  It''s the final component '
    'I need in order to test my experiment.', 0),
(25014, 0, 0,
    'Find something?', 0),
(25020, 0, 0,
    'Do you have the tablets?', 0),
(25029, 0, 0,
    'Do you have the remains of the Agamands?  Are those cursed beasts finally destroyed?', 0),
(25038, 5, 5,
    'Where''s that useless abomination? Either you have what I need or you''d best get out there '
    'and find it.', 0),
(25056, 6, 6,
    'Let''s see... do you have enough hides?', 0),
(25062, 0, 0,
    'What have you found?', 0),
(25063, 0, 0,
    'Hopefully your spree of turtle destruction left it intact.', 0),
(25065, 0, 0,
    'Do be careful with the contents of the chest.', 0),
(25068, 0, 0,
    'Handle those carefully, $n; they are as ancient as the world itself.', 0),
(25090, 0, 0,
    'Have you completed the task with which I have charged you?  Do you have those putrid claws'
    '?', 0),
(25107, 0, 0,
    'You''re back! What have you found?', 0),
(25224, 0, 0,
    'Yes, $Ndamus?', 0),
(25234, 6, 6,
    'Have you created some havoc down there, $N?', 0),
(25270, 6, 6,
    'These animals were once men, but they''ve turned into mindless beasts under the influence o'
    'f the Twilight''s hammer. Do not hesitate to slay them all.', 0),
(25271, 0, 0,
    'Worgen like myself were drawn to the story of Goldrinn, his strength and wisdom. But these'
    ' vandals - they worship a different aspect of the wolf god entirely.', 0),
(25272, 1, 0,
    'Your bravery is an inspiration to others, $c. Tell me your name. ', 0),
(25273, 0, 0,
    'Your bravery is an inspiration to others, $c. Tell me your name.', 0),
(25274, 0, 0,
    'Did you get the papers?', 0),
(25276, 0, 0,
    'You will address me with the respect I am due, recruit.', 0),
(25297, 0, 0,
    '<The cauldron burbles, filled with a disgusting liquid.>', 0),
(25298, 6, 6,
    'Did the draught work?', 0),
(25321, 0, 0,
    'The key, $N.  Did you get it?', 0),
(25353, 0, 0,
    'We meet again, $c. You carve a path of fear and confusion in your wake.$B$B<Goldrinn''s eye'
    's twinkle expectantly.> ', 0),
(25355, 0, 0,
    'We meet again, $c. You fight well! You carve a path of fear and confusion in your wake.$B$'
    'B<Lo''Gosh peers at you, expectantly.>', 0),
(25372, 6, 0,
    'I am at my wit''s end, $N! Aessina is silent.$B$BHave you found something? What is this?', 0),
(25385, 6, 6,
    'Did you save the wee animals? And their wee little friends? ', 0),
(25408, 1, 1,
    'Has the local flora been giving you a hard time?$B$B<Blackhorn grins disturbingly.>', 0);
DELETE FROM `quest_request_items` WHERE `ID` IN (25421, 25428, 25472, 25491, 25493, 25494, 25507, 25541, 25552, 25554, 25565, 25599, 25607, 25656, 25663, 25664, 25758, 25761, 25776, 25901, 25904, 26022, 26024, 26025, 26029, 26030, 26031, 26032, 26033, 26035, 26036, 26037, 26038, 26039, 26041, 26042, 26048, 26049, 26051, 26052);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`,
    `VerifiedBuild`) VALUES
(25421, 0, 0,
    'You''re back! What have you found?', 0),
(25428, 6, 6,
    'Tell me! Have you fought Thol''embaar yet?$B$BI am living vicariously through you, $r. Do n'
    'ot disappoint!', 0),
(25472, 0, 0,
    'Yes, $N?', 0),
(25491, 0, 0,
    'I suspect life still struggles beneath the ash. What were you able to find?', 0),
(25493, 6, 6,
    'Have you collected the innards?$B$BCore hounds are not native to this part of the world, t'
    'hey accompanied Twilight''s Hammer from the nether regions of the earth. Do not trouble you'
    'rself over their elimination.', 0),
(25494, 0, 0,
    'Did you get it?', 0),
(25507, 1, 1,
    'Nemesis is a molten ball of fury protected by a stony shell of pure hatred.$B$BHis time wi'
    'll come.', 0),
(25541, 0, 0,
    'Don''t get squeamish on me now.', 0),
(25552, 0, 0,
    'You''ve returned, $r.', 0),
(25554, 0, 0,
    'Did you succeed in your task, $N?', 0),
(25565, 0, 0,
    'Do you have the tablets?', 0),
(25599, 6, 6,
    'The tome! Have you found it?', 0),
(25607, 6, 6,
    'Ze junk? Do you have zit?', 0),
(25656, 0, 0,
    '<Thisalee is cleaning her nails with a dagger. She looks up at you expectantly.>', 0),
(25663, 0, 0,
    '<The spirit fades in and out of your vision, as though here and elsewhere at the same time'
    '.>', 0),
(25664, 1, 1,
    'Don''t trouble yourself over Blaithe''s condition. Grief robbed that creature of a soul epoc'
    'hs ago. He was but a shell of his former self, a beast of pure rage.', 0),
(25758, 6, 6,
    'Did you get a hold of some plates? Did you have to kill anyone to get them?$B$BI hope so.', 0),
(25761, 1, 1,
    'Oh good.$B$BYou''re still alive.', 0),
(25776, 274, 274,
    'If a minor dragon like Sethria can cause us so many problems, I hate to see what else Twil'
    'ight''s Hammer has in store...', 0),
(25901, 1, 1,
    'Warden''s arrows are crafted of living oak, blessed in the moonwells, and tipped with obsid'
    'ian arrowheads scrawled with runes invoking the blessings of nature.$B$BThey''re not cheap.', 0),
(25904, 0, 0,
    'The glyph. Show it to me.', 0),
(26022, 0, 0,
    'I won''t be swayed by empty claims. Have you proof of your loyalty?', 0),
(26024, 0, 0,
    'Greetings, $c.  You have a report to make?', 0),
(26025, 0, 0,
    'The burning in my blood... it grows by the day. The warlock must be stopped.', 0),
(26029, 0, 0,
    'Speak quickly.', 0),
(26030, 0, 0,
    'Only the Syndicate agents in Stromgarde will have the sigil. Spilling blood outside the fo'
    'rtress''s walls will be a waste of your time.', 0),
(26031, 1, 1,
    'All five pieces are needed to restore the sigil...', 0),
(26032, 0, 0,
    'Have you the sigil?', 0),
(26033, 1, 1,
    'Have you Trol''kalar?', 0),
(26035, 6, 6,
    'Have you had any luck so far?', 0),
(26036, 1, 1,
    'Our goal is the wand, $N. Focus on that for now.', 0),
(26037, 6, 6,
    '$N, hello again. Have you found an azure agate yet?', 0),
(26038, 1, 0,
    'You do this, an'' I''m sure Malin''ll be more than pleased with you.', 0),
(26039, 0, 0,
    'This cluster of shards looks much like the Shards of Myzrael.  But the same feeling of sec'
    'urity does not pulse through them.', 0),
(26041, 0, 0,
    'This is the Stone of Inner Binding.  It is the strongest of the binding stones and must be'
    ' unlocked for the others to open.', 0),
(26042, 0, 0,
    'The Keystone is charged with tremendous geomantic energy.', 0),
(26048, 6, 0,
    'Get my parts?', 0),
(26049, 0, 0,
    'The Shards of Myzrael are now strangely quiet.', 0),
(26051, 6, 6,
    'How did the goggles work? Did everything function properly? Adjustments can be made if nec'
    'essary.$b$bOh, and I''ll need those goggles back when you''re done. I am sure Captain O''Bree'
    'n will have many uses for them later on.', 0),
(26052, 6, 0,
    'Ahoy, $c.  What brings you to the bridge?', 0);
DELETE FROM `quest_request_items` WHERE `ID` IN (26079, 26095, 26107, 26108, 26110, 26176, 26210, 26212, 26225, 26268, 26283, 26309, 26310, 26361, 26363, 26366, 26368, 26369, 26381, 26382, 26406, 26418, 26428, 26454, 26455, 26456, 26468, 26469, 26475, 26476, 26477, 26478, 26479, 26485, 26486, 26490, 26492, 26517, 26518, 26523);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`,
    `VerifiedBuild`) VALUES
(26079, 0, 0,
    'Hello.  Do you have a report to submit?', 0),
(26095, 0, 0,
    'Have you retrieved any Stromgarde Badges, $N?  The Syndicate must learn they cannot profit'
    ' from our dead.', 0),
(26107, 0, 0,
    'The fierceness in the eyes of the raptors will be matched by those of our warriors.', 0),
(26108, 0, 0,
    'My preparations are made, all I need are the raptor hearts.', 0),
(26110, 1, 1,
    'We appreciate your help in looking for that courier, $N.$B$BWhile you were gone, Kin saw a'
    'n apothecary come out of that same house to the south of here. I''m confident that they''re '
    'up to no good--I just need proof of it before we go off and do something rash.$B$BHave you'
    ' had any luck yet?', 0),
(26176, 0, 0,
    'What can I do for you?', 0),
(26210, 6, 6,
    'Did you get it yet?', 0),
(26212, 1, 1,
    '<Lard rubs his enormous belly.>$B$BLard so hungry.', 0),
(26225, 0, 0,
    'Do you have 12 bottles? I know how to count, you know!', 0),
(26268, 1, 1,
    'How many crates did you find?', 0),
(26283, 1, 1,
    'Well? What did you find?', 0),
(26309, 1, 1,
    'Be careful near those cauldrons, $c. The Vilebranch won''t let you take their treats withou'
    't a fight.', 0),
(26310, 0, 0,
    'How many did you get?', 0),
(26361, 273, 273,
    'Smoot''s a good engineer.$B$BA samophlange can kill from thirty yards if you misalign the r'
    'eduction caliphracts.', 0),
(26363, 0, 0,
    'What did you find?', 0),
(26366, 0, 0,
    'Let''s see it!', 0),
(26368, 0, 0,
    'Have you the venom...?', 0),
(26369, 0, 0,
    'Be sure you search her body. I don''t want any traps laid by the Vilebranch to be hidden by'
    ' their deaths.', 0),
(26381, 6, 6,
    'If the tablet was a ruse, I will not be pleased. Did you find the eye?', 0),
(26382, 0, 0,
    'I hope you brought enough.', 0),
(26406, 0, 0,
    'Have you got the fang?', 0),
(26418, 0, 0,
    'Do you have it?', 0),
(26428, 5, 5,
    'Kill them all and bring me their heads!', 0),
(26454, 1, 0,
    '<The ancient creaks as it turns toward you.>$B$BArchitect Nemos said that you might be bri'
    'nging wood salvaged from befouled Satyrnaar.', 0),
(26455, 1, 1,
    'Can you feel it, $N, the touch of corruption upon the wind? If we do nothing, it will cont'
    'inue to advance. That is why I seek the Chalice of Elune. Were you able to find it?', 0),
(26456, 6, 0,
    'What''s that you have there, $c?', 0),
(26468, 6, 0,
    'Have you found them? What did Anilia say? Where is she?', 0),
(26469, 0, 0,
    'Please, help me avenge Anilia''s death.', 0),
(26475, 6, 6,
    '$N, did you find the remains of the lake?  Do you have the Tear?', 0),
(26476, 6, 0,
    'Hello. How are you?', 0),
(26477, 1, 1,
    'It upsets me so that the treants have become corrupt. I wish I could do more to help them.', 0),
(26478, 6, 6,
    'Did you find the final piece of the rod, $N? How did my technique work?', 0),
(26479, 6, 0,
    'Yes, $N? How go your efforts?', 0),
(26485, 6, 6,
    'Got those gizzards?', 0),
(26486, 0, 0,
    'About 12 should do the trick, aye?', 0),
(26490, 1, 1,
    'Aye, do ya have it?', 0),
(26492, 1, 1,
    'You got the crates?', 0),
(26517, 0, 0,
    'What did you find?', 0),
(26518, 0, 0,
    'Let''s see it!', 0),
(26523, 0, 0,
    'Let''s see what you''ve got.', 0);
DELETE FROM `quest_request_items` WHERE `ID` IN (26524, 26526, 26528, 26529, 26530, 26641, 26802, 26912, 26925, 26934, 26999, 27011, 27012, 27017, 27047, 27051, 27053, 27054, 27057, 27082, 27096, 27164, 27166, 27167, 27172, 27322, 27342, 27364, 27385, 27386, 27387, 27391, 27392, 27432, 27450, 27456, 27458, 27468, 27476, 27478);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`,
    `VerifiedBuild`) VALUES
(26524, 1, 1,
    'Be careful near those cauldrons, $c. The Vilebranch won''t give them up easily!', 0),
(26526, 0, 0,
    'Be sure you search her body. I don''t want any traps laid by the Vilebranch to be hidden by'
    ' their deaths.', 0),
(26528, 6, 6,
    'Was the tablet right? Did you find the eye?', 0),
(26529, 0, 0,
    'Have you got the fang?', 0),
(26530, 0, 0,
    'Do you have it?', 0),
(26641, 0, 0,
    'Do you have the eggs?', 0),
(26802, 1, 1,
    'Do try your best to keep yourself unharmed until I get you some armor.', 0),
(26912, 0, 0,
    'The Shards of Myzrael are now strangely quiet.', 0),
(26925, 0, 0,
    'Araj is a formidable opponent.  Be prepared.', 0),
(26934, 0, 0,
    'Animal tissue holds onto disease so much better than plant tissue, doesn''t it?', 0),
(26999, 0, 0,
    'Once the animals are healed, our duties here will be nearly complete.', 0),
(27011, 0, 0,
    'Some of the older lumberjacks tell me that the Redpine lived in the area several years ago'
    ', but left when the plague arrived.  That doesn''t make it OK for them to steal, though.', 0),
(27012, 0, 0,
    'I don''t want to order some sort of mass gnoll genocide because of a mother''s worries.  I''d'
    ' just like to feel safe in my own home.', 0),
(27017, 0, 0,
    'I wouldn''t expect you to indulge the whims of a nostalgic old man, $N.  Still, if you find'
    ' yourself in the area...', 0),
(27047, 1, 1,
    'Painite is one of the most valuable materials to us, particularly due to our inability to '
    'reach most of the deposits on our own.', 0),
(27051, 1, 1,
    'Have you done as I''ve asked of you? We must weed out whatever growth agent remains within '
    'their possession.', 0),
(27053, 0, 0,
    'An access panel to the cauldron remains securely fastened.  In order to open it, you will '
    'need to find the key.', 0),
(27054, 0, 0,
    'You take a look at the paperwork Malicia was carrying...', 0),
(27057, 0, 0,
    'Gahrron''s Withering houses a viciously potent plague cauldron.  Once we have a sample of t'
    'he plague it spews forth, we will be able to determine whether the Cult of the Damned is t'
    'ruly responsible for continuing to poison the land.', 0),
(27082, 5, 5,
    'We are Forsaken! This is how we do it, $c.', 0),
(27096, 6, 0,
    'And the orcs?', 0),
(27164, 0, 0,
    'Araj is a formidable opponent.  Be prepared.', 0),
(27166, 0, 0,
    'It''s good to see you back, $N.', 0),
(27167, 0, 0,
    'We''ve traveled a long way.  Anything you can spare would be appreciated.', 0),
(27172, 0, 0,
    'Did Valorfist send you?  He doesn''t know when to let up, does he?', 0),
(27322, 6, 0,
    'Korok is dead?', 0),
(27342, 6, 6,
    'Did you gather the wolfsbane?', 0),
(27364, 0, 0,
    'Status?', 0),
(27385, 0, 0,
    'Any news of my Pammy?', 0),
(27386, 6, 0,
    'There is something timely about your visit.  You''re not from the future, are you?', 0),
(27387, 0, 0,
    'Did you find the skull and the sword, $N?', 0),
(27391, 0, 0,
    'This chest is old and covered in grime.', 0),
(27392, 0, 0,
    'Daddy loved his animal sword.  He seemed sad when he didn''t have it anymore.', 0),
(27432, 5, 5,
    'Did you find the hideout, $N?  Did you take care of Zaeldarr?', 0),
(27450, 0, 0,
    'Did... did you bring the fish?', 0),
(27456, 0, 0,
    'You will grow to tolerate the taste, $r.  I did.', 0),
(27458, 0, 0,
    'You''ve been fightin'' undead.  Did ya find Browman?', 0),
(27468, 274, 274,
    'Rocks an'' stumps an'' hills an'' mud... Bah.$B$BI hate nature.', 0),
(27476, 6, 0,
    'Yes? What is it?', 0),
(27478, 6, 6,
    'Did you recover a Dalaran Archmage''s Signet Ring?', 0);
DELETE FROM `quest_request_items` WHERE `ID` IN (27479, 27480, 27484, 27488, 27500, 27512, 27515, 27523, 27531, 27532, 27534, 27537, 27539, 27551, 27614, 27626, 27647, 27649, 27652, 27695, 27745, 27753, 27754, 27805, 27815, 27877, 27878, 27879, 27882, 27888, 27889, 28104, 28114, 28144, 28154, 28196, 28199, 28211, 28212, 28215);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`,
    `VerifiedBuild`) VALUES
(27479, 0, 0,
    '<Deacon Andaal is deep in prayer.>', 0),
(27480, 6, 0,
    'What''s that you''ve got there, $n?', 0),
(27484, 6, 0,
    'What have you learned?', 0),
(27488, 0, 0,
    'Northdale is home to a few ghosts and banshees.  Nothing ol'' Giddy can''t handle.', 0),
(27500, 25, 0,
    'Is that blood dripping from your pack?', 0),
(27512, 0, 0,
    '<The portal hums.>', 0),
(27515, 6, 6,
    'Didja get me roots, $c? Well?', 0),
(27523, 1, 1,
    'I hope you''ve done away with that creature.', 0),
(27531, 0, 0,
    'You got the stuff?', 0),
(27532, 0, 0,
    'Highbeacon''s Parcel... is Argus safe?  Did something happen?', 0),
(27534, 0, 0,
    'Do you have my receipt book?  I can''t wait to get back to business!', 0),
(27537, 6, 0,
    'Hello, $c. Kurdran tells me you''ve got a solution to getting this portal opened?', 0),
(27539, 0, 0,
    'You seem to have your hands full.  Are those skulls I see?', 0),
(27551, 0, 0,
    'What?  Did you find something?', 0),
(27614, 0, 0,
    'I hope you gave them a fight.', 0),
(27626, 0, 0,
    'Are they safe?', 0),
(27647, 5, 0,
    'You stink of sober! Find me some drink!', 0),
(27649, 1, 1,
    'Where''s me booze?', 0),
(27652, 6, 6,
    'How many pendants do you have?', 0),
(27695, 6, 6,
    'Do you have the axe? They''re going to kill Lirastrasza soon.', 0),
(27745, 5, 0,
    '$N!', 0),
(27753, 6, 6,
    'Got some eats?', 0),
(27754, 6, 6,
    'How goes the fight, $c?', 0),
(27805, 1, 1,
    'Were you able to find their valuables? I know it seems so minor, but little things make a '
    'big difference to some people in times like these.', 0),
(27815, 0, 0,
    'What have we here?', 0),
(27877, 0, 0,
    '<Lidia waits expectantly.>', 0),
(27878, 0, 0,
    'Back so soon?', 0),
(27879, 0, 0,
    'Welcome back.', 0),
(27882, 0, 0,
    'You''ve returned with liberated artifacts, I presume?', 0),
(27888, 0, 0,
    'Well?  Has our long shot paid off?', 0),
(27889, 0, 0,
    'That''s some precious cargo you carry there, $N.', 0),
(28104, 1, 1,
    'They''ve grown overconfident. More and more, that seems the downfall of the most powerful a'
    'rmies.', 0),
(28114, 6, 6,
    'Have you brought my harvest?', 0),
(28144, 5, 5,
    'Recover our "supplies," $N!', 0),
(28154, 6, 0,
    'Do I look like some kind of murloc scientist?', 0),
(28196, 6, 0,
    'What''s this?', 0),
(28199, 5, 5,
    'For science!', 0),
(28211, 6, 6,
    'Spears, yes? My rapid-fire speargun would be rendered ineffective without them.', 0),
(28212, 6, 6,
    'Do you have the molten fury? No no, don''t put it in my hand. Here, use the tongs!', 0),
(28215, 6, 6,
    'If you start pulling heaps of elementium coils out of your backpack right now, you''re goin'
    'g to make me one happy gnome!', 0);
DELETE FROM `quest_request_items` WHERE `ID` IN (28216, 28243, 28325, 28339, 28340, 28364, 28366, 28400, 28408, 28410, 28411, 28443, 28444, 28445, 28448, 28450, 28451, 28452, 28484, 28485, 28487, 28489, 28491, 28608, 28755, 29160, 29166, 29255, 29257, 29265, 29274, 29275, 29276, 29278, 29287, 29288, 29295, 29315, 29317, 29319);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`,
    `VerifiedBuild`) VALUES
(28216, 274, 274,
    'All these years ol'' Humboldt thought his worst problems were from the Glopgut ogres up on '
    'the ridge. Then the Twilight''s Hammer came.$B$BIn an instant, they set the whole valley ab'
    'laze like it were a birthday cake. Heartless.', 0),
(28243, 6, 0,
    'You again? Wot? You bring me somethun''?', 0),
(28325, 5, 5,
    'Bring me those canisters!', 0),
(28339, 25, 25,
    'That stuff better not still be moving when you bring it back here.', 0),
(28340, 0, 0,
    'We had a deal, right? Right?', 0),
(28364, 0, 0,
    'Did you get the key?', 0),
(28366, 0, 0,
    'Do you have the weapons?', 0),
(28400, 0, 0,
    '<High Warlord Cromush looks somber.>', 0),
(28408, 6, 6,
    'Have you Fanny''s feathers?', 0),
(28410, 6, 6,
    'How did the air raid go?', 0),
(28411, 6, 6,
    'What''s the food situation, $n?', 0),
(28443, 0, 0,
    'The ashes of the obsidian elementals are particularly dark - exactly what we need for our '
    'purposes.', 0),
(28444, 0, 0,
    'The flamekin are weak, but they travel in packs.  Be cautious.', 0),
(28445, 0, 0,
    'Any luck out there?', 0),
(28448, 0, 0,
    'You''ve arrived, $N.', 0),
(28450, 0, 0,
    'What''ve you got there, soldier?', 0),
(28451, 0, 0,
    'What?', 0),
(28452, 0, 0,
    'I don''t have time for games, fool.  Get out of my sight.', 0),
(28484, 25, 25,
    'Bring me yeti hearts, $N.', 0),
(28485, 5, 5,
    'Yetimus must die!', 0),
(28487, 6, 6,
    'I''m practically naked here, $N. Help me out, eh?', 0),
(28489, 5, 5,
    'I need stag meat!', 0),
(28491, 35, 35,
    'Well?', 0),
(28608, 0, 0,
    'You will find the items within the Shadow Grave.  I believe I left them on my work table.', 0),
(28755, 0, 1,
    'Have you recovered any of the lost histories of the Silver Hand?', 0),
(29160, 0, 0,
    'It appears the Cinderweb Spinners are the caretakers of Beth''tilac''s brood.', 0),
(29166, 0, 0,
    'Let''s see... how many have you managed to gather?', 0),
(29255, 0, 0,
    'The Lasher is growing quite quickly.', 0),
(29257, 0, 0,
    'Fascinating! The more time I spend in the Firelands, the more I see there is an ecosystem '
    'at work here.', 0),
(29265, 0, 0,
    'They could be growing anywhere. Keep your eyes open.', 0),
(29274, 0, 0,
    'Any information we can get will be instrumental in helping our men defeat Shannox.', 0),
(29275, 0, 0,
    'Trust me - whatever information we can gather here will go far to helping us understand th'
    'e source of Fandral''s powers.', 0),
(29276, 0, 0,
    'Be careful with those fluids, $N. We don''t want them spilling anywhere.', 0),
(29278, 0, 0,
    'How''s it going? Found any meteorites yet?', 0),
(29287, 0, 0,
    'Were you able to recover an egg?', 0),
(29288, 1, 1,
    'I can''t make up my mind on how to regard these creatures. They act much like other avians,'
    ' but they are very obviously native to this fiery place.$B$BI wonder why Ragnaros and his '
    'minions have not made attempts to rally them against us...', 0),
(29295, 0, 0,
    'Did you bring me the goods?', 0),
(29315, 0, 0,
    'Did you find enough Sewer Caps?', 0),
(29317, 0, 0,
    'You haven''t by any chance come across a severed abomination head, have you...?', 0),
(29319, 0, 0,
    'Catch any mutant tadpoles? Don''t try to handle them with your bare hands.', 0);
DELETE FROM `quest_request_items` WHERE `ID` IN (29320, 29322, 29332, 29333, 29334, 29360);
INSERT INTO `quest_request_items` (`ID`, `EmoteOnComplete`, `EmoteOnIncomplete`, `CompletionText`,
    `VerifiedBuild`) VALUES
(29320, 0, 0,
    'Catch that pike, yet?', 0),
(29322, 0, 0,
    'Difficult to catch, aren''t they?', 0),
(29332, 0, 0,
    'Did you find enough Stillwater Lilies?', 0),
(29333, 0, 0,
    'Gather those freshwater snails, yet?', 0),
(29334, 0, 0,
    'I call my little traps "Cockroach Cabins."$B$BCockroaches check in, but they don''t check o'
    'ut!', 0),
(29360, 0, 0,
    'I bet some of that "meat" is still good.  ', 0);

-- 3. Map POIs
DELETE FROM `quest_poi` WHERE `QuestID` IN (13618, 13628, 13803, 13872, 13921, 13928, 14299, 14391, 14392, 14477, 14478, 24449, 25615, 26324, 26920, 26926, 26930, 26952, 26979, 27170, 28505, 28845, 28870);
INSERT INTO `quest_poi` (`QuestID`, `id`, `ObjectiveIndex`, `MapID`, `WorldMapAreaId`, `Floor`, `Priority`, `Flags`,
    `VerifiedBuild`) VALUES
(13618, 0, -1, 750, 1261, 0, 0, 1, 0),
(13628, 0, 0, 750, 1261, 0, 0, 1, 0),
(13628, 1, -1, 750, 1261, 0, 0, 1, 0),
(13803, 0, -1, 750, 1261, 0, 0, 1, 0),
(13872, 0, -1, 750, 1261, 0, 0, 1, 0),
(13921, 0, -1, 750, 1261, 0, 0, 1, 0),
(13928, 0, -1, 750, 1261, 0, 0, 1, 0),
(13928, 1, 4, 750, 1261, 0, 0, 1, 0),
(14299, 0, -1, 750, 1260, 0, 0, 1, 0),
(14391, 0, -1, 750, 1260, 0, 0, 1, 0),
(14392, 0, -1, 750, 1260, 0, 0, 1, 0),
(14477, 0, -1, 750, 1260, 0, 0, 1, 0),
(14477, 1, 16, 750, 1260, 0, 0, 1, 0),
(14478, 0, -1, 750, 1260, 0, 0, 1, 0),
(24449, 0, -1, 750, 1260, 0, 0, 1, 0),
(25615, 0, -1, 750, 1261, 0, 0, 3, 0),
(26324, 0, -1, 750, 1260, 0, 0, 1, 0),
(26920, 0, -1, 751, 1268, 0, 0, 7, 0),
(26926, 0, -1, 751, 1268, 0, 0, 1, 0),
(26930, 0, 16, 751, 1268, 0, 0, 1, 0),
(26930, 1, -1, 751, 1268, 0, 0, 1, 0),
(26952, 0, -1, 751, 1268, 0, 0, 1, 0),
(26979, 0, -1, 751, 1268, 0, 0, 7, 0),
(27170, 0, -1, 751, 1268, 0, 0, 1, 0),
(28505, 0, -1, 751, 1268, 0, 0, 7, 0),
(28845, 0, -1, 752, 1287, 0, 0, 7, 0),
(28870, 0, -1, 752, 1287, 0, 0, 7, 0);
DELETE FROM `quest_poi_points` WHERE `QuestID` IN (13618, 13628, 13803, 13872, 13921, 13928, 14299, 14391, 14392, 14477, 14478, 24449, 25615, 26324, 26920, 26926, 26930, 26952, 26979, 27170, 28505, 28845, 28870);
INSERT INTO `quest_poi_points` (`QuestID`, `Idx1`, `Idx2`, `X`, `Y`, `VerifiedBuild`) VALUES
(13618, 0, 0, 1425, -2000, 0),
(13628, 0, 0, 1195, -2258, 0),
(13628, 1, 0, 1581, -2506, 0),
(13803, 0, 0, 2457, -2463, 0),
(13872, 0, 0, 2758, -400, 0),
(13921, 0, 0, 2368, -1706, 0),
(13928, 0, 0, 2710, -1891, 0),
(13928, 1, 0, 2719, -1918, 0),
(13928, 1, 1, 2761, -1891, 0),
(13928, 1, 2, 2802, -1861, 0),
(13928, 1, 3, 2804, -1810, 0),
(13928, 1, 4, 2563, -1673, 0),
(13928, 1, 5, 2510, -1652, 0),
(13928, 1, 6, 2472, -1692, 0),
(13928, 1, 7, 2504, -1809, 0),
(14299, 0, 0, 3985, -4784, 0),
(14391, 0, 0, 4635, -7050, 0),
(14392, 0, 0, 3544, -6310, 0),
(14477, 0, 0, 2990, -4164, 0),
(14477, 1, 0, 2596, -4168, 0),
(14478, 0, 0, 3521, -6717, 0),
(24449, 0, 0, 3523, -6715, 0),
(25615, 0, 0, 1922, -323, 0),
(26324, 0, 0, 3529, -6691, 0),
(26920, 0, 0, 1553, -1630, 0),
(26926, 0, 0, 1759, -729, 0),
(26930, 0, 0, 1876, -1377, 0),
(26930, 0, 1, 1921, -1332, 0),
(26930, 0, 2, 1876, -1287, 0),
(26930, 0, 3, 1831, -1332, 0),
(26930, 1, 0, 1759, -729, 0),
(26952, 0, 0, 1786, -1699, 0),
(26979, 0, 0, 1863, -1335, 0),
(27170, 0, 0, 1061, -1895, 0),
(28505, 0, 0, 1365, -1333, 0),
(28845, 0, 0, -11527, -2288, 0),
(28870, 0, 0, -10744, -1315, 0);
