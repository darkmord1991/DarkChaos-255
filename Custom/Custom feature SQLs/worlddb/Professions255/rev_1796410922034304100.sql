-- DarkChaos professions: two skill-up gaps and the Blingtron quest log header (from the 12-12 overnight log check).
-- 1. Engineering 476-479 and First Aid 514-524 had only green recipes (check_professions.py skill-up ladder INFO):
--    Electrified Ether 94748 is now learned at 475 (was 480) and Heavy Embersilk Bandage 74557 at 510 (was 525), on
--    every trainer that teaches them; the trainer cost follows the spec formula (20000 + 500 per point above 450).
--    Source: 'learn_override' in tools/professions/spec/crafts.json and recipes.json (gen_recipes.Plan.learn_skill).
-- 2. Blingtron 5000 / 7000 dailies 304000 / 304001: quest log header 'Special' (-284) instead of Engineering (-201).
--    A skill sort made the core log "RequiredSkillId does not have a corresponding value" at every start, though
--    the gift needs no skill (gen_phase8_devices.py QUEST_SORT_SPECIAL).
-- Apply to acore_world. The stored files 269100, 272300 and 300300 now carry the same values, so re-running one of
-- them gives the same result. Re-running this file gives the same result. The client caches quests: delete the WDB
-- folder to see the new header. professions_log_fixes_revert_1796410922034304900.sql undoes it.

-- Electrified Ether
UPDATE `trainer_spell` SET `ReqSkillRank` = 475, `MoneyCost` = 32500 WHERE `SpellId` = 94748 AND `ReqSkillLine` = 202;
-- Heavy Embersilk Bandage
UPDATE `trainer_spell` SET `ReqSkillRank` = 510, `MoneyCost` = 50000 WHERE `SpellId` = 74557 AND `ReqSkillLine` = 129;
-- Blingtron 5000, Blingtron 7000
UPDATE `quest_template` SET `QuestSortID` = -284 WHERE `ID` IN (304000, 304001);
