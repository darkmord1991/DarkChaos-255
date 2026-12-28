-- Deepholm: the quest line of Therazane can be played (2026-12-27).
--
-- About 30 quests, from "Entrenched" (26436) to "The Stone Throne" (26709), were never handed in by anyone. Therazane hates every
-- character at first, and her people talk only to someone she is at least neutral to. The seven quests before "Entrenched" give
-- exactly the reputation for that, but:
--
-- 1. "Imposing Confrontation" (26315): the proclamation is read to Boden the Imposing before the first of that reputation is
--    given. He refused to talk to a hated player, so the line ended there. Now he listens to everyone, as Terrath does.
-- 2. "Hatred Runs Deep" (26376) and "Unsolid Ground" (26377) could be taken without the quests before them. Whoever did that
--    missed "Rocky Relations" (26328) and "Loose Stones" (26375) and stayed hated at "Entrenched". Now they come after "Rocky
--    Relations", and "Violent Gale" (26426) needs all three, as on Cataclysm.
-- 3. Terrath offered "Hard Falls" (26657), "Fragile Values" (26658) and "Resonating Blow" (26659) to everybody and then sent them to
--    Therazane, who did not talk to them. Now they follow "Don't. Stop. Moving." (26656), and "At the Stonemother's Call" (26750)
--    follows the quests of Gorsik and Ruberick.
-- 4. "Wrath of the Fungalmancer" (26583) could not be taken by the added races, which closed the rest of the line to them.
--
-- Quests that a character already has or has done stay as they are.

UPDATE `creature_template` SET `faction` = 35 WHERE `entry` = 42471;
UPDATE `quest_template_addon` SET `PrevQuestID` = 26328, `ExclusiveGroup` = -26375 WHERE `ID` IN (26376, 26377);
UPDATE `quest_template_addon` SET `PrevQuestID` = 26656, `NextQuestID` = 26659, `ExclusiveGroup` = -26657 WHERE `ID` IN (26657, 26658);
UPDATE `quest_template_addon` SET `NextQuestID` = 0 WHERE `ID` IN (26584, 26659);
UPDATE `quest_template` SET `AllowableRaces` = 2145390591 WHERE `ID` = 26583;
