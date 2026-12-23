-- Upper Blackrock Spire: five bosses no longer lock the group to the instance on Heroic.
-- They are the only regular bosses of the classic dungeons with CREATURE_FLAG_EXTRA_INSTANCE_BIND (1).
-- Only that bit is cleared; Lord Victor Nefarius keeps his 2.
-- Source: azerothcore-wotlk-coa dd57550e24 (#16538), steviecraycray.
-- 9816 Pyroguard Emberseer, 10162 Lord Victor Nefarius, 10363 General Drakkisath,
-- 10429 Warchief Rend Blackhand, 10430 The Beast
UPDATE `creature_template` SET `flags_extra` = `flags_extra` & ~1
WHERE `entry` IN (9816, 10162, 10363, 10429, 10430);
