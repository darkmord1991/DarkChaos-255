-- Pandaria 60: spell power for 2582 caster items (required level 190 to 230)
-- For the database acore_world. Changes only the first 5 stats of these items. Can be run again.
-- Takes effect at the next restart; players clear the client folder Cache/WDB. Undo: 60_item_spell_power_revert.sql
--
-- Why: MoP gives spell power from intellect, 3.3.5 does not. These items kept MoP's intellect and had no spell power.
-- Rule (the same as for the Broken Isles items): the points of an item are split the way our own drops of the same slot
-- (440000 to 446999) split theirs: 45 spell power, 5 intellect, 7 stamina, side stats in their old relation.

UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 428, `stat_type2` = 7, `stat_value2` = 521, `stat_type3` = 36, `stat_value3` = 372, `stat_type4` = 45, `stat_value4` = 596, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (80687);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 429, `stat_type2` = 7, `stat_value2` = 522, `stat_type3` = 36, `stat_value3` = 373, `stat_type4` = 45, `stat_value4` = 596, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (80688);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 428, `stat_type2` = 7, `stat_value2` = 522, `stat_type3` = 31, `stat_value3` = 220, `stat_type4` = 32, `stat_value4` = 153, `stat_type5` = 45, `stat_value5` = 596
WHERE `entry` IN (80690);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 450, `stat_type2` = 7, `stat_value2` = 548, `stat_type3` = 36, `stat_value3` = 352, `stat_type4` = 45, `stat_value4` = 626, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (80695);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 450, `stat_type2` = 7, `stat_value2` = 548, `stat_type3` = 6, `stat_value3` = 180, `stat_type4` = 36, `stat_value4` = 173, `stat_type5` = 45, `stat_value5` = 626
WHERE `entry` IN (80696);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 450, `stat_type2` = 7, `stat_value2` = 548, `stat_type3` = 32, `stat_value3` = 211, `stat_type4` = 36, `stat_value4` = 141, `stat_type5` = 45, `stat_value5` = 626
WHERE `entry` IN (80697);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 411, `stat_type2` = 7, `stat_value2` = 501, `stat_type3` = 36, `stat_value3` = 358, `stat_type4` = 45, `stat_value4` = 572, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (80704);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 411, `stat_type2` = 7, `stat_value2` = 500, `stat_type3` = 32, `stat_value3` = 211, `stat_type4` = 36, `stat_value4` = 146, `stat_type5` = 45, `stat_value5` = 572
WHERE `entry` IN (80705);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 411, `stat_type2` = 7, `stat_value2` = 501, `stat_type3` = 36, `stat_value3` = 179, `stat_type4` = 32, `stat_value4` = 179, `stat_type5` = 45, `stat_value5` = 572
WHERE `entry` IN (80706);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 411, `stat_type2` = 7, `stat_value2` = 501, `stat_type3` = 32, `stat_value3` = 195, `stat_type4` = 36, `stat_value4` = 180, `stat_type5` = 45, `stat_value5` = 572
WHERE `entry` IN (80713);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 411, `stat_type2` = 7, `stat_value2` = 500, `stat_type3` = 36, `stat_value3` = 154, `stat_type4` = 32, `stat_value4` = 222, `stat_type5` = 45, `stat_value5` = 572
WHERE `entry` IN (80714);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 411, `stat_type2` = 7, `stat_value2` = 500, `stat_type3` = 32, `stat_value3` = 222, `stat_type4` = 36, `stat_value4` = 154, `stat_type5` = 45, `stat_value5` = 572
WHERE `entry` IN (80715);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 279, `stat_type2` = 7, `stat_value2` = 340, `stat_type3` = 36, `stat_value3` = 352, `stat_type4` = 45, `stat_value4` = 389, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (80723);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 279, `stat_type2` = 7, `stat_value2` = 340, `stat_type3` = 6, `stat_value3` = 166, `stat_type4` = 36, `stat_value4` = 187, `stat_type5` = 45, `stat_value5` = 389
WHERE `entry` IN (80724);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 280, `stat_type2` = 7, `stat_value2` = 340, `stat_type3` = 32, `stat_value3` = 176, `stat_type4` = 36, `stat_value4` = 176, `stat_type5` = 45, `stat_value5` = 389
WHERE `entry` IN (80726);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 326, `stat_type3` = 36, `stat_value3` = 280, `stat_type4` = 45, `stat_value4` = 373, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (80731);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 326, `stat_type3` = 6, `stat_value3` = 129, `stat_type4` = 32, `stat_value4` = 151, `stat_type5` = 45, `stat_value5` = 373
WHERE `entry` IN (80732);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 326, `stat_type3` = 32, `stat_value3` = 157, `stat_type4` = 36, `stat_value4` = 123, `stat_type5` = 45, `stat_value5` = 373
WHERE `entry` IN (80733);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 326, `stat_type3` = 36, `stat_value3` = 257, `stat_type4` = 45, `stat_value4` = 373, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (80740, 80742);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 326, `stat_type3` = 32, `stat_value3` = 128, `stat_type4` = 36, `stat_value4` = 128, `stat_type5` = 45, `stat_value5` = 373
WHERE `entry` IN (80741);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 326, `stat_type3` = 6, `stat_value3` = 111, `stat_type4` = 36, `stat_value4` = 111, `stat_type5` = 45, `stat_value5` = 373
WHERE `entry` IN (80750);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 326, `stat_type3` = 6, `stat_value3` = 97, `stat_type4` = 36, `stat_value4` = 124, `stat_type5` = 45, `stat_value5` = 373
WHERE `entry` IN (80751);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 326, `stat_type3` = 32, `stat_value3` = 111, `stat_type4` = 36, `stat_value4` = 111, `stat_type5` = 45, `stat_value5` = 373
WHERE `entry` IN (80753);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 326, `stat_type2` = 7, `stat_value2` = 373, `stat_type3` = 36, `stat_value3` = 105, `stat_type4` = 32, `stat_value4` = 129, `stat_type5` = 45, `stat_value5` = 268
WHERE `entry` IN (80758);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 326, `stat_type2` = 7, `stat_value2` = 373, `stat_type3` = 32, `stat_value3` = 119, `stat_type4` = 36, `stat_value4` = 114, `stat_type5` = 45, `stat_value5` = 268
WHERE `entry` IN (80759);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 326, `stat_type2` = 7, `stat_value2` = 373, `stat_type3` = 36, `stat_value3` = 245, `stat_type4` = 45, `stat_value4` = 268, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (80763, 80764);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 326, `stat_type2` = 7, `stat_value2` = 373, `stat_type3` = 36, `stat_value3` = 100, `stat_type4` = 32, `stat_value4` = 145, `stat_type5` = 45, `stat_value5` = 268
WHERE `entry` IN (80768);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 326, `stat_type2` = 7, `stat_value2` = 373, `stat_type3` = 32, `stat_value3` = 122, `stat_type4` = 36, `stat_value4` = 122, `stat_type5` = 45, `stat_value5` = 268
WHERE `entry` IN (80769);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 326, `stat_type2` = 7, `stat_value2` = 373, `stat_type3` = 32, `stat_value3` = 79, `stat_type4` = 36, `stat_value4` = 119, `stat_type5` = 45, `stat_value5` = 268
WHERE `entry` IN (80783);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 326, `stat_type2` = 7, `stat_value2` = 373, `stat_type3` = 32, `stat_value3` = 103, `stat_type4` = 36, `stat_value4` = 95, `stat_type5` = 45, `stat_value5` = 268
WHERE `entry` IN (80784);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 395, `stat_type2` = 7, `stat_value2` = 451, `stat_type3` = 6, `stat_value3` = 229, `stat_type4` = 36, `stat_value4` = 292, `stat_type5` = 45, `stat_value5` = 324
WHERE `entry` IN (80801);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 523, `stat_type2` = 7, `stat_value2` = 637, `stat_type3` = 6, `stat_value3` = 214, `stat_type4` = 32, `stat_value4` = 241, `stat_type5` = 45, `stat_value5` = 728
WHERE `entry` IN (80860);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 341, `stat_type2` = 7, `stat_value2` = 415, `stat_type3` = 6, `stat_value3` = 219, `stat_type4` = 36, `stat_value4` = 211, `stat_type5` = 45, `stat_value5` = 475
WHERE `entry` IN (80862);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 341, `stat_type2` = 7, `stat_value2` = 415, `stat_type3` = 32, `stat_value3` = 164, `stat_type4` = 31, `stat_value4` = 192, `stat_type5` = 45, `stat_value5` = 475
WHERE `entry` IN (80864);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 341, `stat_type2` = 7, `stat_value2` = 415, `stat_type3` = 6, `stat_value3` = 189, `stat_type4` = 36, `stat_value4` = 167, `stat_type5` = 45, `stat_value5` = 475
WHERE `entry` IN (80865);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 415, `stat_type2` = 7, `stat_value2` = 475, `stat_type3` = 32, `stat_value3` = 126, `stat_type4` = 36, `stat_value4` = 126, `stat_type5` = 45, `stat_value5` = 341
WHERE `entry` IN (80866);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 523, `stat_type2` = 7, `stat_value2` = 637, `stat_type3` = 6, `stat_value3` = 255, `stat_type4` = 36, `stat_value4` = 200, `stat_type5` = 45, `stat_value5` = 728
WHERE `entry` IN (80870);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 455, `stat_type2` = 7, `stat_value2` = 554, `stat_type3` = 6, `stat_value3` = 189, `stat_type4` = 36, `stat_value4` = 167, `stat_type5` = 45, `stat_value5` = 633
WHERE `entry` IN (80871);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 362, `stat_type2` = 7, `stat_value2` = 441, `stat_type3` = 36, `stat_value3` = 315, `stat_type4` = 45, `stat_value4` = 504, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (80893);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 362, `stat_type2` = 7, `stat_value2` = 440, `stat_type3` = 36, `stat_value3` = 299, `stat_type4` = 45, `stat_value4` = 503, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (80897);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 555, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 6, `stat_value3` = 253, `stat_type4` = 36, `stat_value4` = 253, `stat_type5` = 45, `stat_value5` = 772
WHERE `entry` IN (80901);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 555, `stat_type2` = 7, `stat_value2` = 676, `stat_type3` = 6, `stat_value3` = 275, `stat_type4` = 36, `stat_value4` = 208, `stat_type5` = 45, `stat_value5` = 772
WHERE `entry` IN (80902);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 362, `stat_type2` = 7, `stat_value2` = 440, `stat_type3` = 6, `stat_value3` = 227, `stat_type4` = 36, `stat_value4` = 151, `stat_type5` = 45, `stat_value5` = 503
WHERE `entry` IN (80903);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 736, `stat_type3` = 32, `stat_value3` = 282, `stat_type4` = 36, `stat_value4` = 270, `stat_type5` = 45, `stat_value5` = 841
WHERE `entry` IN (80910);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 394, `stat_type2` = 7, `stat_value2` = 480, `stat_type3` = 6, `stat_value3` = 206, `stat_type4` = 36, `stat_value4` = 206, `stat_type5` = 45, `stat_value5` = 548
WHERE `entry` IN (80911);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 394, `stat_type2` = 7, `stat_value2` = 480, `stat_type3` = 36, `stat_value3` = 377, `stat_type4` = 45, `stat_value4` = 548, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (80913);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 394, `stat_type2` = 7, `stat_value2` = 480, `stat_type3` = 32, `stat_value3` = 234, `stat_type4` = 36, `stat_value4` = 263, `stat_type5` = 45, `stat_value5` = 548
WHERE `entry` IN (80917);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 394, `stat_type2` = 7, `stat_value2` = 480, `stat_type3` = 6, `stat_value3` = 192, `stat_type4` = 36, `stat_value4` = 185, `stat_type5` = 45, `stat_value5` = 548
WHERE `entry` IN (80918);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 736, `stat_type3` = 6, `stat_value3` = 298, `stat_type4` = 36, `stat_value4` = 254, `stat_type5` = 45, `stat_value5` = 841
WHERE `entry` IN (80919);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 679, `stat_type2` = 7, `stat_value2` = 827, `stat_type3` = 6, `stat_value3` = 313, `stat_type4` = 36, `stat_value4` = 278, `stat_type5` = 45, `stat_value5` = 945
WHERE `entry` IN (80920);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 443, `stat_type2` = 7, `stat_value2` = 540, `stat_type3` = 6, `stat_value3` = 269, `stat_type4` = 36, `stat_value4` = 290, `stat_type5` = 45, `stat_value5` = 617
WHERE `entry` IN (80922);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 679, `stat_type2` = 7, `stat_value2` = 827, `stat_type3` = 36, `stat_value3` = 620, `stat_type4` = 45, `stat_value4` = 945, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (80926);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 679, `stat_type2` = 7, `stat_value2` = 827, `stat_type3` = 6, `stat_value3` = 307, `stat_type4` = 36, `stat_value4` = 284, `stat_type5` = 45, `stat_value5` = 945
WHERE `entry` IN (80930);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 617, `stat_type3` = 36, `stat_value3` = 399, `stat_type4` = 6, `stat_value4` = 314, `stat_type5` = 45, `stat_value5` = 443
WHERE `entry` IN (80931);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 617, `stat_type3` = 31, `stat_value3` = 212, `stat_type4` = 32, `stat_value4` = 174, `stat_type5` = 45, `stat_value5` = 443
WHERE `entry` IN (80934);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 260, `stat_type2` = 7, `stat_value2` = 316, `stat_type3` = 31, `stat_value3` = 147, `stat_type4` = 32, `stat_value4` = 124, `stat_type5` = 45, `stat_value5` = 362
WHERE `entry` IN (81024);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 260, `stat_type2` = 7, `stat_value2` = 316, `stat_type3` = 32, `stat_value3` = 133, `stat_type4` = 36, `stat_value4` = 138, `stat_type5` = 45, `stat_value5` = 362
WHERE `entry` IN (81026);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 260, `stat_type2` = 7, `stat_value2` = 316, `stat_type3` = 6, `stat_value3` = 163, `stat_type4` = 36, `stat_value4` = 108, `stat_type5` = 45, `stat_value5` = 362
WHERE `entry` IN (81027);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 32, `stat_value3` = 220, `stat_type4` = 31, `stat_value4` = 259, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (81058);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 6, `stat_value3` = 288, `stat_type4` = 36, `stat_value4` = 191, `stat_type5` = 45, `stat_value5` = 639
WHERE `entry` IN (81059);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 6, `stat_value3` = 254, `stat_type4` = 36, `stat_value4` = 225, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (81060);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 36, `stat_value3` = 379, `stat_type4` = 45, `stat_value4` = 638, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81064, 87517, 89648);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 612, `stat_type2` = 7, `stat_value2` = 745, `stat_type3` = 6, `stat_value3` = 255, `stat_type4` = 36, `stat_value4` = 224, `stat_type5` = 45, `stat_value5` = 852
WHERE `entry` IN (81069);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 6, `stat_value3` = 296, `stat_type4` = 36, `stat_value4` = 283, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (81072, 81292);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 6, `stat_value3` = 283, `stat_type4` = 32, `stat_value4` = 329, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (81075);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 36, `stat_value3` = 399, `stat_type4` = 45, `stat_value4` = 638, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81076, 89684);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 6, `stat_value3` = 321, `stat_type4` = 36, `stat_value4` = 321, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (81078, 89664);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 6, `stat_value3` = 352, `stat_type4` = 36, `stat_value4` = 260, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (81081);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 6, `stat_value3` = 345, `stat_type4` = 36, `stat_value4` = 266, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (81082);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 638, `stat_type3` = 32, `stat_value3` = 170, `stat_type4` = 36, `stat_value4` = 170, `stat_type5` = 45, `stat_value5` = 459
WHERE `entry` IN (81084);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 6, `stat_value3` = 240, `stat_type4` = 36, `stat_value4` = 240, `stat_type5` = 45, `stat_value5` = 639
WHERE `entry` IN (81087);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 32, `stat_value3` = 329, `stat_type4` = 36, `stat_value4` = 314, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (81092);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 6, `stat_value3` = 349, `stat_type4` = 36, `stat_value4` = 294, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (81093);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 638, `stat_type3` = 31, `stat_value3` = 219, `stat_type4` = 32, `stat_value4` = 180, `stat_type5` = 45, `stat_value5` = 459
WHERE `entry` IN (81095);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 638, `stat_type3` = 36, `stat_value3` = 414, `stat_type4` = 6, `stat_value4` = 325, `stat_type5` = 45, `stat_value5` = 459
WHERE `entry` IN (81097);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 36, `stat_value3` = 439, `stat_type4` = 45, `stat_value4` = 638, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81102, 87363);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 6, `stat_value3` = 224, `stat_type4` = 36, `stat_value4` = 215, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (81103);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 6, `stat_value3` = 329, `stat_type4` = 36, `stat_value4` = 283, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (81104);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 36, `stat_value3` = 642, `stat_type4` = 45, `stat_value4` = 979, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81106);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 6, `stat_value3` = 319, `stat_type4` = 36, `stat_value4` = 293, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (81109);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 6, `stat_value3` = 277, `stat_type4` = 36, `stat_value4` = 302, `stat_type5` = 45, `stat_value5` = 639
WHERE `entry` IN (81111);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 558, `stat_type3` = 32, `stat_value3` = 270, `stat_type4` = 36, `stat_value4` = 308, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (81114);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 6, `stat_value3` = 390, `stat_type4` = 32, `stat_value4` = 252, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (81126);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 6, `stat_value3` = 302, `stat_type4` = 36, `stat_value4` = 277, `stat_type5` = 45, `stat_value5` = 639
WHERE `entry` IN (81127);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 638, `stat_type3` = 32, `stat_value3` = 219, `stat_type4` = 36, `stat_value4` = 180, `stat_type5` = 45, `stat_value5` = 459
WHERE `entry` IN (81131);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 6, `stat_value3` = 237, `stat_type4` = 36, `stat_value4` = 202, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (81132, 81246, 85184);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 6, `stat_value3` = 327, `stat_type4` = 36, `stat_value4` = 251, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (81134);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 638, `stat_type3` = 36, `stat_value3` = 204, `stat_type4` = 6, `stat_value4` = 135, `stat_type5` = 45, `stat_value5` = 459
WHERE `entry` IN (81136);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 638, `stat_type3` = 36, `stat_value3` = 222, `stat_type4` = 32, `stat_value4` = 197, `stat_type5` = 45, `stat_value5` = 459
WHERE `entry` IN (81141);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 6, `stat_value3` = 205, `stat_type4` = 36, `stat_value4` = 174, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (81179);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 638, `stat_type3` = 31, `stat_value3` = 214, `stat_type4` = 36, `stat_value4` = 205, `stat_type5` = 45, `stat_value5` = 459
WHERE `entry` IN (81182);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 638, `stat_type3` = 36, `stat_value3` = 228, `stat_type4` = 6, `stat_value4` = 171, `stat_type5` = 45, `stat_value5` = 459
WHERE `entry` IN (81184);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 32, `stat_value3` = 306, `stat_type4` = 36, `stat_value4` = 306, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (81188);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 638, `stat_type3` = 36, `stat_value3` = 419, `stat_type4` = 45, `stat_value4` = 459, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81189);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 838, `stat_type2` = 45, `stat_value2` = 1157, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81192, 81264, 93342, 93343, 93347, 93348);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 32, `stat_value3` = 251, `stat_type4` = 36, `stat_value4` = 188, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (81229);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 638, `stat_type3` = 6, `stat_value3` = 226, `stat_type4` = 36, `stat_value4` = 193, `stat_type5` = 45, `stat_value5` = 459
WHERE `entry` IN (81232);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 612, `stat_type2` = 7, `stat_value2` = 745, `stat_type3` = 32, `stat_value3` = 239, `stat_type4` = 36, `stat_value4` = 239, `stat_type5` = 45, `stat_value5` = 852
WHERE `entry` IN (81235);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 558, `stat_type3` = 6, `stat_value3` = 197, `stat_type4` = 36, `stat_value4` = 182, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (81236);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 6, `stat_value3` = 282, `stat_type4` = 36, `stat_value4` = 196, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (81238, 85176);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 31, `stat_value3` = 246, `stat_type4` = 36, `stat_value4` = 193, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (81240, 85178);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 6, `stat_value3` = 289, `stat_type4` = 36, `stat_value4` = 289, `stat_type5` = 45, `stat_value5` = 639
WHERE `entry` IN (81242);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 638, `stat_type3` = 32, `stat_value3` = 139, `stat_type4` = 36, `stat_value4` = 200, `stat_type5` = 45, `stat_value5` = 459
WHERE `entry` IN (81244, 85182);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 638, `stat_type3` = 6, `stat_value3` = 224, `stat_type4` = 32, `stat_value4` = 175, `stat_type5` = 45, `stat_value5` = 459
WHERE `entry` IN (81254);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 36, `stat_value3` = 327, `stat_type4` = 32, `stat_value4` = 251, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (81255);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 6, `stat_value3` = 240, `stat_type4` = 32, `stat_value4` = 372, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (81256);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 612, `stat_type2` = 7, `stat_value2` = 745, `stat_type3` = 6, `stat_value3` = 239, `stat_type4` = 36, `stat_value4` = 239, `stat_type5` = 45, `stat_value5` = 852
WHERE `entry` IN (81257, 85194);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 6, `stat_value3` = 294, `stat_type4` = 32, `stat_value4` = 318, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (81262);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 795, `stat_type2` = 45, `stat_value2` = 1098, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81266);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 6, `stat_value3` = 215, `stat_type4` = 32, `stat_value4` = 264, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (81272);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 6, `stat_value3` = 299, `stat_type4` = 32, `stat_value4` = 313, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (81275);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 6, `stat_value3` = 178, `stat_type4` = 36, `stat_value4` = 201, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (81276);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 6, `stat_value3` = 163, `stat_type4` = 32, `stat_value4` = 216, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (81280);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 6, `stat_value3` = 255, `stat_type4` = 36, `stat_value4` = 184, `stat_type5` = 45, `stat_value5` = 639
WHERE `entry` IN (81281);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 703, `stat_type2` = 7, `stat_value2` = 856, `stat_type3` = 36, `stat_value3` = 612, `stat_type4` = 45, `stat_value4` = 979, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81289);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 6, `stat_value3` = 215, `stat_type4` = 36, `stat_value4` = 264, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (81290);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 612, `stat_type2` = 7, `stat_value2` = 745, `stat_type3` = 36, `stat_value3` = 479, `stat_type4` = 45, `stat_value4` = 851, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81291);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 455, `stat_type2` = 7, `stat_value2` = 554, `stat_type3` = 32, `stat_value3` = 194, `stat_type4` = 36, `stat_value4` = 202, `stat_type5` = 45, `stat_value5` = 633
WHERE `entry` IN (81440);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 455, `stat_type2` = 7, `stat_value2` = 554, `stat_type3` = 36, `stat_value3` = 194, `stat_type4` = 32, `stat_value4` = 202, `stat_type5` = 45, `stat_value5` = 633
WHERE `entry` IN (81441);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 455, `stat_type2` = 7, `stat_value2` = 554, `stat_type3` = 36, `stat_value3` = 396, `stat_type4` = 45, `stat_value4` = 633, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81442);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 492, `stat_type2` = 7, `stat_value2` = 598, `stat_type3` = 36, `stat_value3` = 196, `stat_type4` = 32, `stat_value4` = 188, `stat_type5` = 45, `stat_value5` = 684
WHERE `entry` IN (81449);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 492, `stat_type2` = 7, `stat_value2` = 598, `stat_type3` = 32, `stat_value3` = 196, `stat_type4` = 36, `stat_value4` = 188, `stat_type5` = 45, `stat_value5` = 684
WHERE `entry` IN (81450);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 492, `stat_type2` = 7, `stat_value2` = 598, `stat_type3` = 36, `stat_value3` = 385, `stat_type4` = 45, `stat_value4` = 684, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81451);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 469, `stat_type2` = 7, `stat_value2` = 570, `stat_type3` = 36, `stat_value3` = 196, `stat_type4` = 32, `stat_value4` = 212, `stat_type5` = 45, `stat_value5` = 652
WHERE `entry` IN (81458);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 468, `stat_type2` = 7, `stat_value2` = 570, `stat_type3` = 36, `stat_value3` = 240, `stat_type4` = 32, `stat_value4` = 167, `stat_type5` = 45, `stat_value5` = 652
WHERE `entry` IN (81459);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 468, `stat_type2` = 7, `stat_value2` = 570, `stat_type3` = 32, `stat_value3` = 240, `stat_type4` = 36, `stat_value4` = 167, `stat_type5` = 45, `stat_value5` = 652
WHERE `entry` IN (81460);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 455, `stat_type2` = 7, `stat_value2` = 554, `stat_type3` = 36, `stat_value3` = 416, `stat_type4` = 45, `stat_value4` = 633, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81467, 84320);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 455, `stat_type2` = 7, `stat_value2` = 554, `stat_type3` = 32, `stat_value3` = 170, `stat_type4` = 36, `stat_value4` = 245, `stat_type5` = 45, `stat_value5` = 633
WHERE `entry` IN (81468);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 455, `stat_type2` = 7, `stat_value2` = 554, `stat_type3` = 36, `stat_value3` = 415, `stat_type4` = 45, `stat_value4` = 633, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81469);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 358, `stat_type2` = 7, `stat_value2` = 436, `stat_type3` = 36, `stat_value3` = 452, `stat_type4` = 45, `stat_value4` = 499, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81476);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 358, `stat_type2` = 7, `stat_value2` = 436, `stat_type3` = 32, `stat_value3` = 226, `stat_type4` = 36, `stat_value4` = 226, `stat_type5` = 45, `stat_value5` = 498
WHERE `entry` IN (81477);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 358, `stat_type2` = 7, `stat_value2` = 436, `stat_type3` = 36, `stat_value3` = 203, `stat_type4` = 32, `stat_value4` = 248, `stat_type5` = 45, `stat_value5` = 499
WHERE `entry` IN (81478);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 369, `stat_type2` = 7, `stat_value2` = 449, `stat_type3` = 36, `stat_value3` = 385, `stat_type4` = 45, `stat_value4` = 513, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81486);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 368, `stat_type2` = 7, `stat_value2` = 449, `stat_type3` = 36, `stat_value3` = 215, `stat_type4` = 32, `stat_value4` = 169, `stat_type5` = 45, `stat_value5` = 513
WHERE `entry` IN (81487);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 369, `stat_type2` = 7, `stat_value2` = 449, `stat_type3` = 36, `stat_value3` = 157, `stat_type4` = 32, `stat_value4` = 227, `stat_type5` = 45, `stat_value5` = 513
WHERE `entry` IN (81489);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 297, `stat_type2` = 7, `stat_value2` = 361, `stat_type3` = 36, `stat_value3` = 142, `stat_type4` = 32, `stat_value4` = 142, `stat_type5` = 45, `stat_value5` = 413
WHERE `entry` IN (81495, 81496);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 296, `stat_type2` = 7, `stat_value2` = 361, `stat_type3` = 36, `stat_value3` = 130, `stat_type4` = 32, `stat_value4` = 153, `stat_type5` = 45, `stat_value5` = 412
WHERE `entry` IN (81498);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 305, `stat_type2` = 7, `stat_value2` = 372, `stat_type3` = 32, `stat_value3` = 136, `stat_type4` = 36, `stat_value4` = 116, `stat_type5` = 45, `stat_value5` = 425
WHERE `entry` IN (81503);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 305, `stat_type2` = 7, `stat_value2` = 372, `stat_type3` = 36, `stat_value3` = 252, `stat_type4` = 45, `stat_value4` = 425, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81504);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 305, `stat_type2` = 7, `stat_value2` = 372, `stat_type3` = 36, `stat_value3` = 126, `stat_type4` = 32, `stat_value4` = 126, `stat_type5` = 45, `stat_value5` = 425
WHERE `entry` IN (81505);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 361, `stat_type2` = 7, `stat_value2` = 413, `stat_type3` = 6, `stat_value3` = 139, `stat_type4` = 32, `stat_value4` = 119, `stat_type5` = 45, `stat_value5` = 297
WHERE `entry` IN (81512);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 361, `stat_type2` = 7, `stat_value2` = 413, `stat_type3` = 36, `stat_value3` = 258, `stat_type4` = 45, `stat_value4` = 297, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81513, 81814);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 361, `stat_type2` = 7, `stat_value2` = 413, `stat_type3` = 32, `stat_value3` = 149, `stat_type4` = 36, `stat_value4` = 122, `stat_type5` = 45, `stat_value5` = 297
WHERE `entry` IN (81517);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 361, `stat_type2` = 7, `stat_value2` = 413, `stat_type3` = 36, `stat_value3` = 135, `stat_type4` = 32, `stat_value4` = 135, `stat_type5` = 45, `stat_value5` = 297
WHERE `entry` IN (81518, 81523);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 361, `stat_type2` = 7, `stat_value2` = 413, `stat_type3` = 6, `stat_value3` = 113, `stat_type4` = 36, `stat_value4` = 157, `stat_type5` = 45, `stat_value5` = 297
WHERE `entry` IN (81522);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 372, `stat_type2` = 7, `stat_value2` = 425, `stat_type3` = 36, `stat_value3` = 90, `stat_type4` = 32, `stat_value4` = 135, `stat_type5` = 45, `stat_value5` = 305
WHERE `entry` IN (81537);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 372, `stat_type2` = 7, `stat_value2` = 425, `stat_type3` = 31, `stat_value3` = 110, `stat_type4` = 36, `stat_value4` = 115, `stat_type5` = 45, `stat_value5` = 305
WHERE `entry` IN (81538);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 372, `stat_type2` = 7, `stat_value2` = 425, `stat_type3` = 36, `stat_value3` = 491, `stat_type4` = 45, `stat_value4` = 305, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81555);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 484, `stat_type2` = 7, `stat_value2` = 554, `stat_type3` = 31, `stat_value3` = 145, `stat_type4` = 36, `stat_value4` = 218, `stat_type5` = 45, `stat_value5` = 398
WHERE `entry` IN (81560);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 484, `stat_type2` = 7, `stat_value2` = 553, `stat_type3` = 36, `stat_value3` = 214, `stat_type4` = 32, `stat_value4` = 149, `stat_type5` = 45, `stat_value5` = 398
WHERE `entry` IN (81562);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 440, `stat_type2` = 7, `stat_value2` = 503, `stat_type3` = 6, `stat_value3` = 185, `stat_type4` = 32, `stat_value4` = 145, `stat_type5` = 45, `stat_value5` = 362
WHERE `entry` IN (81563);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 440, `stat_type2` = 7, `stat_value2` = 503, `stat_type3` = 32, `stat_value3` = 142, `stat_type4` = 36, `stat_value4` = 173, `stat_type5` = 45, `stat_value5` = 362
WHERE `entry` IN (81565);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 530, `stat_type2` = 7, `stat_value2` = 606, `stat_type3` = 31, `stat_value3` = 167, `stat_type4` = 36, `stat_value4` = 212, `stat_type5` = 45, `stat_value5` = 435
WHERE `entry` IN (81566);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 530, `stat_type2` = 7, `stat_value2` = 645, `stat_type3` = 36, `stat_value3` = 226, `stat_type4` = 32, `stat_value4` = 189, `stat_type5` = 45, `stat_value5` = 738
WHERE `entry` IN (81569);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 484, `stat_type2` = 7, `stat_value2` = 553, `stat_type3` = 31, `stat_value3` = 126, `stat_type4` = 36, `stat_value4` = 168, `stat_type5` = 45, `stat_value5` = 397
WHERE `entry` IN (81575);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 610, `stat_type2` = 7, `stat_value2` = 742, `stat_type3` = 36, `stat_value3` = 296, `stat_type4` = 6, `stat_value4` = 234, `stat_type5` = 45, `stat_value5` = 848
WHERE `entry` IN (81578);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 411, `stat_type2` = 7, `stat_value2` = 501, `stat_type3` = 6, `stat_value3` = 175, `stat_type4` = 36, `stat_value4` = 182, `stat_type5` = 45, `stat_value5` = 572
WHERE `entry` IN (81579);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 411, `stat_type2` = 7, `stat_value2` = 501, `stat_type3` = 6, `stat_value3` = 175, `stat_type4` = 32, `stat_value4` = 182, `stat_type5` = 45, `stat_value5` = 572
WHERE `entry` IN (81580);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 411, `stat_type2` = 7, `stat_value2` = 501, `stat_type3` = 6, `stat_value3` = 189, `stat_type4` = 36, `stat_value4` = 168, `stat_type5` = 45, `stat_value5` = 572
WHERE `entry` IN (81581);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 411, `stat_type2` = 7, `stat_value2` = 501, `stat_type3` = 6, `stat_value3` = 179, `stat_type4` = 36, `stat_value4` = 179, `stat_type5` = 45, `stat_value5` = 572
WHERE `entry` IN (81582);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 411, `stat_type2` = 7, `stat_value2` = 500, `stat_type3` = 31, `stat_value3` = 157, `stat_type4` = 36, `stat_value4` = 200, `stat_type5` = 45, `stat_value5` = 572
WHERE `entry` IN (81583);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 357, `stat_type2` = 7, `stat_value2` = 435, `stat_type3` = 36, `stat_value3` = 143, `stat_type4` = 32, `stat_value4` = 137, `stat_type5` = 45, `stat_value5` = 497
WHERE `entry` IN (81588);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 357, `stat_type2` = 7, `stat_value2` = 435, `stat_type3` = 6, `stat_value3` = 143, `stat_type4` = 36, `stat_value4` = 137, `stat_type5` = 45, `stat_value5` = 497
WHERE `entry` IN (81589);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 358, `stat_type2` = 7, `stat_value2` = 435, `stat_type3` = 36, `stat_value3` = 280, `stat_type4` = 45, `stat_value4` = 498, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81590);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 357, `stat_type2` = 7, `stat_value2` = 435, `stat_type3` = 6, `stat_value3` = 112, `stat_type4` = 36, `stat_value4` = 168, `stat_type5` = 45, `stat_value5` = 497
WHERE `entry` IN (81591);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 357, `stat_type2` = 7, `stat_value2` = 435, `stat_type3` = 36, `stat_value3` = 137, `stat_type4` = 32, `stat_value4` = 143, `stat_type5` = 45, `stat_value5` = 497
WHERE `entry` IN (81592);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 411, `stat_type2` = 7, `stat_value2` = 501, `stat_type3` = 6, `stat_value3` = 171, `stat_type4` = 32, `stat_value4` = 186, `stat_type5` = 45, `stat_value5` = 572
WHERE `entry` IN (81597);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 411, `stat_type2` = 7, `stat_value2` = 501, `stat_type3` = 36, `stat_value3` = 211, `stat_type4` = 32, `stat_value4` = 146, `stat_type5` = 45, `stat_value5` = 572
WHERE `entry` IN (81598);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 411, `stat_type2` = 7, `stat_value2` = 501, `stat_type3` = 6, `stat_value3` = 211, `stat_type4` = 36, `stat_value4` = 146, `stat_type5` = 45, `stat_value5` = 572
WHERE `entry` IN (81599);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 411, `stat_type2` = 7, `stat_value2` = 501, `stat_type3` = 6, `stat_value3` = 179, `stat_type4` = 32, `stat_value4` = 179, `stat_type5` = 45, `stat_value5` = 572
WHERE `entry` IN (81600);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 411, `stat_type2` = 7, `stat_value2` = 501, `stat_type3` = 36, `stat_value3` = 171, `stat_type4` = 32, `stat_value4` = 186, `stat_type5` = 45, `stat_value5` = 572
WHERE `entry` IN (81601);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 411, `stat_type2` = 7, `stat_value2` = 501, `stat_type3` = 6, `stat_value3` = 196, `stat_type4` = 36, `stat_value4` = 180, `stat_type5` = 45, `stat_value5` = 572
WHERE `entry` IN (81606);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 411, `stat_type2` = 7, `stat_value2` = 501, `stat_type3` = 6, `stat_value3` = 154, `stat_type4` = 36, `stat_value4` = 222, `stat_type5` = 45, `stat_value5` = 572
WHERE `entry` IN (81607);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 411, `stat_type2` = 7, `stat_value2` = 501, `stat_type3` = 6, `stat_value3` = 222, `stat_type4` = 36, `stat_value4` = 154, `stat_type5` = 45, `stat_value5` = 572
WHERE `entry` IN (81608);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 411, `stat_type2` = 7, `stat_value2` = 501, `stat_type3` = 6, `stat_value3` = 158, `stat_type4` = 36, `stat_value4` = 218, `stat_type5` = 45, `stat_value5` = 572
WHERE `entry` IN (81609);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 411, `stat_type2` = 7, `stat_value2` = 501, `stat_type3` = 31, `stat_value3` = 191, `stat_type4` = 36, `stat_value4` = 184, `stat_type5` = 45, `stat_value5` = 572
WHERE `entry` IN (81610);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 326, `stat_type3` = 6, `stat_value3` = 159, `stat_type4` = 36, `stat_value4` = 179, `stat_type5` = 45, `stat_value5` = 373
WHERE `entry` IN (81615);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 326, `stat_type3` = 6, `stat_value3` = 169, `stat_type4` = 36, `stat_value4` = 169, `stat_type5` = 45, `stat_value5` = 373
WHERE `entry` IN (81616);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 326, `stat_type3` = 6, `stat_value3` = 152, `stat_type4` = 32, `stat_value4` = 186, `stat_type5` = 45, `stat_value5` = 373
WHERE `entry` IN (81617);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 326, `stat_type3` = 36, `stat_value3` = 169, `stat_type4` = 32, `stat_value4` = 169, `stat_type5` = 45, `stat_value5` = 373
WHERE `entry` IN (81618);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 326, `stat_type3` = 36, `stat_value3` = 338, `stat_type4` = 45, `stat_value4` = 373, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81619);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 326, `stat_type3` = 6, `stat_value3` = 148, `stat_type4` = 36, `stat_value4` = 132, `stat_type5` = 45, `stat_value5` = 373
WHERE `entry` IN (81624);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 326, `stat_type3` = 6, `stat_value3` = 118, `stat_type4` = 36, `stat_value4` = 162, `stat_type5` = 45, `stat_value5` = 373
WHERE `entry` IN (81625);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 326, `stat_type3` = 36, `stat_value3` = 156, `stat_type4` = 32, `stat_value4` = 123, `stat_type5` = 45, `stat_value5` = 373
WHERE `entry` IN (81626);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 326, `stat_type3` = 6, `stat_value3` = 140, `stat_type4` = 36, `stat_value4` = 140, `stat_type5` = 45, `stat_value5` = 373
WHERE `entry` IN (81627);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 326, `stat_type3` = 36, `stat_value3` = 115, `stat_type4` = 32, `stat_value4` = 165, `stat_type5` = 45, `stat_value5` = 373
WHERE `entry` IN (81628);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 326, `stat_type3` = 6, `stat_value3` = 118, `stat_type4` = 32, `stat_value4` = 138, `stat_type5` = 45, `stat_value5` = 373
WHERE `entry` IN (81633);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 326, `stat_type3` = 6, `stat_value3` = 128, `stat_type4` = 32, `stat_value4` = 128, `stat_type5` = 45, `stat_value5` = 373
WHERE `entry` IN (81634, 81635, 81636);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 326, `stat_type3` = 36, `stat_value3` = 118, `stat_type4` = 32, `stat_value4` = 138, `stat_type5` = 45, `stat_value5` = 373
WHERE `entry` IN (81637);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 327, `stat_type3` = 6, `stat_value3` = 120, `stat_type4` = 36, `stat_value4` = 102, `stat_type5` = 45, `stat_value5` = 373
WHERE `entry` IN (81642);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 327, `stat_type3` = 6, `stat_value3` = 111, `stat_type4` = 36, `stat_value4` = 111, `stat_type5` = 45, `stat_value5` = 373
WHERE `entry` IN (81643);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 327, `stat_type3` = 6, `stat_value3` = 111, `stat_type4` = 32, `stat_value4` = 111, `stat_type5` = 45, `stat_value5` = 373
WHERE `entry` IN (81644);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 326, `stat_type3` = 36, `stat_value3` = 133, `stat_type4` = 32, `stat_value4` = 89, `stat_type5` = 45, `stat_value5` = 373
WHERE `entry` IN (81645);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 268, `stat_type2` = 7, `stat_value2` = 327, `stat_type3` = 36, `stat_value3` = 111, `stat_type4` = 32, `stat_value4` = 111, `stat_type5` = 45, `stat_value5` = 373
WHERE `entry` IN (81646);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 326, `stat_type2` = 7, `stat_value2` = 373, `stat_type3` = 6, `stat_value3` = 105, `stat_type4` = 32, `stat_value4` = 128, `stat_type5` = 45, `stat_value5` = 268
WHERE `entry` IN (81651);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 326, `stat_type2` = 7, `stat_value2` = 373, `stat_type3` = 36, `stat_value3` = 233, `stat_type4` = 45, `stat_value4` = 268, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81652);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 326, `stat_type2` = 7, `stat_value2` = 373, `stat_type3` = 32, `stat_value3` = 134, `stat_type4` = 36, `stat_value4` = 110, `stat_type5` = 45, `stat_value5` = 268
WHERE `entry` IN (81656);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 327, `stat_type2` = 7, `stat_value2` = 373, `stat_type3` = 36, `stat_value3` = 123, `stat_type4` = 32, `stat_value4` = 123, `stat_type5` = 45, `stat_value5` = 268
WHERE `entry` IN (81657);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 326, `stat_type2` = 7, `stat_value2` = 373, `stat_type3` = 6, `stat_value3` = 79, `stat_type4` = 32, `stat_value4` = 119, `stat_type5` = 45, `stat_value5` = 268
WHERE `entry` IN (81666);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 326, `stat_type2` = 7, `stat_value2` = 373, `stat_type3` = 31, `stat_value3` = 103, `stat_type4` = 36, `stat_value4` = 95, `stat_type5` = 45, `stat_value5` = 268
WHERE `entry` IN (81667);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 327, `stat_type2` = 7, `stat_value2` = 373, `stat_type3` = 6, `stat_value3` = 216, `stat_type4` = 36, `stat_value4` = 216, `stat_type5` = 45, `stat_value5` = 268
WHERE `entry` IN (81684);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 610, `stat_type2` = 7, `stat_value2` = 742, `stat_type3` = 6, `stat_value3` = 296, `stat_type4` = 32, `stat_value4` = 261, `stat_type5` = 45, `stat_value5` = 848
WHERE `entry` IN (81689);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 530, `stat_type2` = 7, `stat_value2` = 645, `stat_type3` = 6, `stat_value3` = 226, `stat_type4` = 32, `stat_value4` = 189, `stat_type5` = 45, `stat_value5` = 738
WHERE `entry` IN (81690);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 610, `stat_type2` = 7, `stat_value2` = 742, `stat_type3` = 32, `stat_value3` = 278, `stat_type4` = 36, `stat_value4` = 252, `stat_type5` = 45, `stat_value5` = 848
WHERE `entry` IN (81692);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 362, `stat_type2` = 7, `stat_value2` = 440, `stat_type3` = 31, `stat_value3` = 213, `stat_type4` = 32, `stat_value4` = 243, `stat_type5` = 45, `stat_value5` = 503
WHERE `entry` IN (81699);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 533, `stat_type2` = 7, `stat_value2` = 649, `stat_type3` = 36, `stat_value3` = 464, `stat_type4` = 45, `stat_value4` = 742, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81742, 81743);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 533, `stat_type2` = 7, `stat_value2` = 649, `stat_type3` = 36, `stat_value3` = 269, `stat_type4` = 32, `stat_value4` = 195, `stat_type5` = 45, `stat_value5` = 742
WHERE `entry` IN (81744);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 384, `stat_type2` = 7, `stat_value2` = 467, `stat_type3` = 36, `stat_value3` = 147, `stat_type4` = 32, `stat_value4` = 153, `stat_type5` = 45, `stat_value5` = 534
WHERE `entry` IN (81751);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 384, `stat_type2` = 7, `stat_value2` = 467, `stat_type3` = 36, `stat_value3` = 132, `stat_type4` = 32, `stat_value4` = 168, `stat_type5` = 45, `stat_value5` = 534
WHERE `entry` IN (81752);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 384, `stat_type2` = 7, `stat_value2` = 468, `stat_type3` = 36, `stat_value3` = 159, `stat_type4` = 32, `stat_value4` = 141, `stat_type5` = 45, `stat_value5` = 534
WHERE `entry` IN (81753);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 549, `stat_type2` = 7, `stat_value2` = 668, `stat_type3` = 36, `stat_value3` = 220, `stat_type4` = 32, `stat_value4` = 258, `stat_type5` = 45, `stat_value5` = 764
WHERE `entry` IN (81760);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 549, `stat_type2` = 7, `stat_value2` = 669, `stat_type3` = 36, `stat_value3` = 478, `stat_type4` = 45, `stat_value4` = 764, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81761, 87604, 87605);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 549, `stat_type2` = 7, `stat_value2` = 669, `stat_type3` = 36, `stat_value3` = 267, `stat_type4` = 32, `stat_value4` = 210, `stat_type5` = 45, `stat_value5` = 764
WHERE `entry` IN (81762);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 441, `stat_type2` = 7, `stat_value2` = 537, `stat_type3` = 32, `stat_value3` = 218, `stat_type4` = 36, `stat_value4` = 185, `stat_type5` = 45, `stat_value5` = 614
WHERE `entry` IN (81769, 81770);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 442, `stat_type2` = 7, `stat_value2` = 538, `stat_type3` = 36, `stat_value3` = 214, `stat_type4` = 32, `stat_value4` = 189, `stat_type5` = 45, `stat_value5` = 614
WHERE `entry` IN (81771);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 288, `stat_type2` = 7, `stat_value2` = 351, `stat_type3` = 32, `stat_value3` = 163, `stat_type4` = 36, `stat_value4` = 200, `stat_type5` = 45, `stat_value5` = 401
WHERE `entry` IN (81778);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 288, `stat_type2` = 7, `stat_value2` = 351, `stat_type3` = 36, `stat_value3` = 178, `stat_type4` = 32, `stat_value4` = 185, `stat_type5` = 45, `stat_value5` = 401
WHERE `entry` IN (81779);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 288, `stat_type2` = 7, `stat_value2` = 351, `stat_type3` = 36, `stat_value3` = 363, `stat_type4` = 45, `stat_value4` = 401, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81780);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 297, `stat_type2` = 7, `stat_value2` = 361, `stat_type3` = 36, `stat_value3` = 310, `stat_type4` = 45, `stat_value4` = 413, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81787);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 297, `stat_type2` = 7, `stat_value2` = 361, `stat_type3` = 32, `stat_value3` = 146, `stat_type4` = 36, `stat_value4` = 164, `stat_type5` = 45, `stat_value5` = 413
WHERE `entry` IN (81788);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 297, `stat_type2` = 7, `stat_value2` = 361, `stat_type3` = 32, `stat_value3` = 179, `stat_type4` = 36, `stat_value4` = 130, `stat_type5` = 45, `stat_value5` = 413
WHERE `entry` IN (81789);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 288, `stat_type2` = 7, `stat_value2` = 350, `stat_type3` = 36, `stat_value3` = 121, `stat_type4` = 32, `stat_value4` = 154, `stat_type5` = 45, `stat_value5` = 400
WHERE `entry` IN (81796);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 288, `stat_type2` = 7, `stat_value2` = 351, `stat_type3` = 36, `stat_value3` = 146, `stat_type4` = 32, `stat_value4` = 130, `stat_type5` = 45, `stat_value5` = 401
WHERE `entry` IN (81797);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 288, `stat_type2` = 7, `stat_value2` = 351, `stat_type3` = 36, `stat_value3` = 140, `stat_type4` = 32, `stat_value4` = 135, `stat_type5` = 45, `stat_value5` = 401
WHERE `entry` IN (81798);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 288, `stat_type2` = 7, `stat_value2` = 351, `stat_type3` = 36, `stat_value3` = 238, `stat_type4` = 45, `stat_value4` = 401, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81805, 81807);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 288, `stat_type2` = 7, `stat_value2` = 351, `stat_type3` = 36, `stat_value3` = 102, `stat_type4` = 32, `stat_value4` = 136, `stat_type5` = 45, `stat_value5` = 401
WHERE `entry` IN (81806);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 361, `stat_type2` = 7, `stat_value2` = 413, `stat_type3` = 36, `stat_value3` = 132, `stat_type4` = 32, `stat_value4` = 126, `stat_type5` = 45, `stat_value5` = 297
WHERE `entry` IN (81815);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 437, `stat_type2` = 7, `stat_value2` = 499, `stat_type3` = 6, `stat_value3` = 147, `stat_type4` = 32, `stat_value4` = 180, `stat_type5` = 45, `stat_value5` = 359
WHERE `entry` IN (81819);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 437, `stat_type2` = 7, `stat_value2` = 499, `stat_type3` = 32, `stat_value3` = 144, `stat_type4` = 36, `stat_value4` = 183, `stat_type5` = 45, `stat_value5` = 359
WHERE `entry` IN (81820);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 351, `stat_type2` = 7, `stat_value2` = 401, `stat_type3` = 32, `stat_value3` = 134, `stat_type4` = 36, `stat_value4` = 128, `stat_type5` = 45, `stat_value5` = 288
WHERE `entry` IN (81824);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 351, `stat_type2` = 7, `stat_value2` = 401, `stat_type3` = 31, `stat_value3` = 132, `stat_type4` = 32, `stat_value4` = 132, `stat_type5` = 45, `stat_value5` = 288
WHERE `entry` IN (81825);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 351, `stat_type2` = 7, `stat_value2` = 401, `stat_type3` = 6, `stat_value3` = 89, `stat_type4` = 36, `stat_value4` = 123, `stat_type5` = 45, `stat_value5` = 288
WHERE `entry` IN (81839);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 351, `stat_type2` = 7, `stat_value2` = 401, `stat_type3` = 32, `stat_value3` = 111, `stat_type4` = 36, `stat_value4` = 102, `stat_type5` = 45, `stat_value5` = 288
WHERE `entry` IN (81840);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 361, `stat_type2` = 7, `stat_value2` = 413, `stat_type3` = 36, `stat_value3` = 477, `stat_type4` = 45, `stat_value4` = 297, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (81857);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 482, `stat_type2` = 7, `stat_value2` = 587, `stat_type3` = 36, `stat_value3` = 419, `stat_type4` = 45, `stat_value4` = 671, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (82487, 82488, 82614);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 482, `stat_type2` = 7, `stat_value2` = 587, `stat_type3` = 36, `stat_value3` = 247, `stat_type4` = 32, `stat_value4` = 172, `stat_type5` = 45, `stat_value5` = 671
WHERE `entry` IN (82489, 82616);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 431, `stat_type2` = 7, `stat_value2` = 525, `stat_type3` = 36, `stat_value3` = 338, `stat_type4` = 45, `stat_value4` = 600, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (82497);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 432, `stat_type2` = 7, `stat_value2` = 526, `stat_type3` = 6, `stat_value3` = 162, `stat_type4` = 32, `stat_value4` = 176, `stat_type5` = 45, `stat_value5` = 601
WHERE `entry` IN (82498);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 431, `stat_type2` = 7, `stat_value2` = 525, `stat_type3` = 31, `stat_value3` = 169, `stat_type4` = 36, `stat_value4` = 169, `stat_type5` = 45, `stat_value5` = 600
WHERE `entry` IN (82500);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 496, `stat_type2` = 7, `stat_value2` = 604, `stat_type3` = 36, `stat_value3` = 431, `stat_type4` = 45, `stat_value4` = 690, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (82505, 82507);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 496, `stat_type2` = 7, `stat_value2` = 604, `stat_type3` = 32, `stat_value3` = 237, `stat_type4` = 36, `stat_value4` = 194, `stat_type5` = 45, `stat_value5` = 690
WHERE `entry` IN (82506);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 598, `stat_type2` = 7, `stat_value2` = 729, `stat_type3` = 36, `stat_value3` = 323, `stat_type4` = 32, `stat_value4` = 224, `stat_type5` = 45, `stat_value5` = 833
WHERE `entry` IN (82514);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 598, `stat_type2` = 7, `stat_value2` = 729, `stat_type3` = 36, `stat_value3` = 546, `stat_type4` = 45, `stat_value4` = 833, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (82515);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 598, `stat_type2` = 7, `stat_value2` = 729, `stat_type3` = 36, `stat_value3` = 289, `stat_type4` = 32, `stat_value4` = 257, `stat_type5` = 45, `stat_value5` = 833
WHERE `entry` IN (82516);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 324, `stat_type2` = 7, `stat_value2` = 394, `stat_type3` = 36, `stat_value3` = 408, `stat_type4` = 45, `stat_value4` = 451, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (82523);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 324, `stat_type2` = 7, `stat_value2` = 394, `stat_type3` = 6, `stat_value3` = 224, `stat_type4` = 32, `stat_value4` = 184, `stat_type5` = 45, `stat_value5` = 450
WHERE `entry` IN (82524);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 324, `stat_type2` = 7, `stat_value2` = 394, `stat_type3` = 36, `stat_value3` = 408, `stat_type4` = 45, `stat_value4` = 450, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (82525);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 324, `stat_type2` = 7, `stat_value2` = 394, `stat_type3` = 36, `stat_value3` = 199, `stat_type4` = 32, `stat_value4` = 139, `stat_type5` = 45, `stat_value5` = 450
WHERE `entry` IN (82532);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 324, `stat_type2` = 7, `stat_value2` = 394, `stat_type3` = 32, `stat_value3` = 176, `stat_type4` = 36, `stat_value4` = 162, `stat_type5` = 45, `stat_value5` = 450
WHERE `entry` IN (82533);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 324, `stat_type2` = 7, `stat_value2` = 394, `stat_type3` = 32, `stat_value3` = 159, `stat_type4` = 36, `stat_value4` = 179, `stat_type5` = 45, `stat_value5` = 451
WHERE `entry` IN (82534);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 390, `stat_type2` = 7, `stat_value2` = 475, `stat_type3` = 36, `stat_value3` = 179, `stat_type4` = 32, `stat_value4` = 194, `stat_type5` = 45, `stat_value5` = 543
WHERE `entry` IN (82541);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 391, `stat_type2` = 7, `stat_value2` = 475, `stat_type3` = 32, `stat_value3` = 168, `stat_type4` = 36, `stat_value4` = 206, `stat_type5` = 45, `stat_value5` = 543
WHERE `entry` IN (82542);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 390, `stat_type2` = 7, `stat_value2` = 475, `stat_type3` = 36, `stat_value3` = 373, `stat_type4` = 45, `stat_value4` = 543, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (82543);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 380, `stat_type2` = 7, `stat_value2` = 462, `stat_type3` = 36, `stat_value3` = 166, `stat_type4` = 32, `stat_value4` = 147, `stat_type5` = 45, `stat_value5` = 528
WHERE `entry` IN (82550);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 380, `stat_type2` = 7, `stat_value2` = 462, `stat_type3` = 36, `stat_value3` = 172, `stat_type4` = 32, `stat_value4` = 141, `stat_type5` = 45, `stat_value5` = 528
WHERE `entry` IN (82551);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 380, `stat_type2` = 7, `stat_value2` = 462, `stat_type3` = 36, `stat_value3` = 314, `stat_type4` = 45, `stat_value4` = 528, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (82552);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 394, `stat_type2` = 7, `stat_value2` = 450, `stat_type3` = 36, `stat_value3` = 281, `stat_type4` = 45, `stat_value4` = 324, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (82559);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 394, `stat_type2` = 7, `stat_value2` = 450, `stat_type3` = 36, `stat_value3` = 124, `stat_type4` = 32, `stat_value4` = 158, `stat_type5` = 45, `stat_value5` = 324
WHERE `entry` IN (82560);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 383, `stat_type2` = 7, `stat_value2` = 437, `stat_type3` = 36, `stat_value3` = 126, `stat_type4` = 32, `stat_value4` = 161, `stat_type5` = 45, `stat_value5` = 314
WHERE `entry` IN (82564);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 383, `stat_type2` = 7, `stat_value2` = 438, `stat_type3` = 32, `stat_value3` = 167, `stat_type4` = 36, `stat_value4` = 121, `stat_type5` = 45, `stat_value5` = 315
WHERE `entry` IN (82565);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 383, `stat_type2` = 7, `stat_value2` = 438, `stat_type3` = 36, `stat_value3` = 287, `stat_type4` = 45, `stat_value4` = 315, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (82569);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 383, `stat_type2` = 7, `stat_value2` = 438, `stat_type3` = 31, `stat_value3` = 147, `stat_type4` = 36, `stat_value4` = 141, `stat_type5` = 45, `stat_value5` = 315
WHERE `entry` IN (82570);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 394, `stat_type2` = 7, `stat_value2` = 450, `stat_type3` = 6, `stat_value3` = 127, `stat_type4` = 36, `stat_value4` = 112, `stat_type5` = 45, `stat_value5` = 324
WHERE `entry` IN (82584);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 394, `stat_type2` = 7, `stat_value2` = 450, `stat_type3` = 36, `stat_value3` = 125, `stat_type4` = 32, `stat_value4` = 115, `stat_type5` = 45, `stat_value5` = 324
WHERE `entry` IN (82585);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 394, `stat_type2` = 7, `stat_value2` = 450, `stat_type3` = 36, `stat_value3` = 266, `stat_type4` = 32, `stat_value4` = 255, `stat_type5` = 45, `stat_value5` = 324
WHERE `entry` IN (82602);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 482, `stat_type2` = 7, `stat_value2` = 587, `stat_type3` = 6, `stat_value3` = 247, `stat_type4` = 36, `stat_value4` = 172, `stat_type5` = 45, `stat_value5` = 671
WHERE `entry` IN (82615);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 482, `stat_type2` = 7, `stat_value2` = 587, `stat_type3` = 6, `stat_value3` = 222, `stat_type4` = 32, `stat_value4` = 197, `stat_type5` = 45, `stat_value5` = 671
WHERE `entry` IN (82617);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 482, `stat_type2` = 7, `stat_value2` = 587, `stat_type3` = 32, `stat_value3` = 214, `stat_type4` = 36, `stat_value4` = 205, `stat_type5` = 45, `stat_value5` = 670
WHERE `entry` IN (82618);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 419, `stat_type2` = 7, `stat_value2` = 510, `stat_type3` = 6, `stat_value3` = 184, `stat_type4` = 36, `stat_value4` = 144, `stat_type5` = 45, `stat_value5` = 583
WHERE `entry` IN (82623);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 419, `stat_type2` = 7, `stat_value2` = 510, `stat_type3` = 6, `stat_value3` = 191, `stat_type4` = 36, `stat_value4` = 138, `stat_type5` = 45, `stat_value5` = 583
WHERE `entry` IN (82624);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 419, `stat_type2` = 7, `stat_value2` = 510, `stat_type3` = 6, `stat_value3` = 180, `stat_type4` = 32, `stat_value4` = 148, `stat_type5` = 45, `stat_value5` = 583
WHERE `entry` IN (82625);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 419, `stat_type2` = 7, `stat_value2` = 510, `stat_type3` = 6, `stat_value3` = 141, `stat_type4` = 36, `stat_value4` = 187, `stat_type5` = 45, `stat_value5` = 583
WHERE `entry` IN (82626);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 419, `stat_type2` = 7, `stat_value2` = 510, `stat_type3` = 31, `stat_value3` = 138, `stat_type4` = 36, `stat_value4` = 191, `stat_type5` = 45, `stat_value5` = 583
WHERE `entry` IN (82627);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 482, `stat_type2` = 7, `stat_value2` = 587, `stat_type3` = 6, `stat_value3` = 218, `stat_type4` = 36, `stat_value4` = 201, `stat_type5` = 45, `stat_value5` = 671
WHERE `entry` IN (82632);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 482, `stat_type2` = 7, `stat_value2` = 587, `stat_type3` = 6, `stat_value3` = 231, `stat_type4` = 36, `stat_value4` = 188, `stat_type5` = 45, `stat_value5` = 670
WHERE `entry` IN (82633);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 482, `stat_type2` = 7, `stat_value2` = 587, `stat_type3` = 6, `stat_value3` = 205, `stat_type4` = 36, `stat_value4` = 214, `stat_type5` = 45, `stat_value5` = 670
WHERE `entry` IN (82634);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 482, `stat_type2` = 7, `stat_value2` = 587, `stat_type3` = 6, `stat_value3` = 235, `stat_type4` = 36, `stat_value4` = 185, `stat_type5` = 45, `stat_value5` = 671
WHERE `entry` IN (82635);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 482, `stat_type2` = 7, `stat_value2` = 587, `stat_type3` = 31, `stat_value3` = 172, `stat_type4` = 36, `stat_value4` = 247, `stat_type5` = 45, `stat_value5` = 671
WHERE `entry` IN (82636);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 482, `stat_type2` = 7, `stat_value2` = 587, `stat_type3` = 36, `stat_value3` = 194, `stat_type4` = 32, `stat_value4` = 246, `stat_type5` = 45, `stat_value5` = 671
WHERE `entry` IN (82641);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 482, `stat_type2` = 7, `stat_value2` = 587, `stat_type3` = 36, `stat_value3` = 440, `stat_type4` = 45, `stat_value4` = 671, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (82642);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 482, `stat_type2` = 7, `stat_value2` = 587, `stat_type3` = 6, `stat_value3` = 233, `stat_type4` = 32, `stat_value4` = 207, `stat_type5` = 45, `stat_value5` = 671
WHERE `entry` IN (82643);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 482, `stat_type2` = 7, `stat_value2` = 587, `stat_type3` = 32, `stat_value3` = 202, `stat_type4` = 36, `stat_value4` = 238, `stat_type5` = 45, `stat_value5` = 671
WHERE `entry` IN (82644);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 482, `stat_type2` = 7, `stat_value2` = 587, `stat_type3` = 36, `stat_value3` = 202, `stat_type4` = 32, `stat_value4` = 238, `stat_type5` = 45, `stat_value5` = 671
WHERE `entry` IN (82645);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 314, `stat_type2` = 7, `stat_value2` = 383, `stat_type3` = 6, `stat_value3` = 159, `stat_type4` = 36, `stat_value4` = 238, `stat_type5` = 45, `stat_value5` = 437
WHERE `entry` IN (82650);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 315, `stat_type2` = 7, `stat_value2` = 383, `stat_type3` = 6, `stat_value3` = 190, `stat_type4` = 32, `stat_value4` = 206, `stat_type5` = 45, `stat_value5` = 438
WHERE `entry` IN (82651);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 314, `stat_type2` = 7, `stat_value2` = 383, `stat_type3` = 6, `stat_value3` = 218, `stat_type4` = 36, `stat_value4` = 179, `stat_type5` = 45, `stat_value5` = 437
WHERE `entry` IN (82652);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 314, `stat_type2` = 7, `stat_value2` = 382, `stat_type3` = 6, `stat_value3` = 225, `stat_type4` = 36, `stat_value4` = 171, `stat_type5` = 45, `stat_value5` = 437
WHERE `entry` IN (82653);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 314, `stat_type2` = 7, `stat_value2` = 382, `stat_type3` = 36, `stat_value3` = 210, `stat_type4` = 32, `stat_value4` = 186, `stat_type5` = 45, `stat_value5` = 437
WHERE `entry` IN (82654);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 314, `stat_type2` = 7, `stat_value2` = 383, `stat_type3` = 6, `stat_value3` = 194, `stat_type4` = 32, `stat_value4` = 134, `stat_type5` = 45, `stat_value5` = 437
WHERE `entry` IN (82659);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 315, `stat_type2` = 7, `stat_value2` = 383, `stat_type3` = 6, `stat_value3` = 171, `stat_type4` = 36, `stat_value4` = 158, `stat_type5` = 45, `stat_value5` = 438
WHERE `entry` IN (82660);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 314, `stat_type2` = 7, `stat_value2` = 382, `stat_type3` = 6, `stat_value3` = 154, `stat_type4` = 36, `stat_value4` = 174, `stat_type5` = 45, `stat_value5` = 437
WHERE `entry` IN (82661);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 314, `stat_type2` = 7, `stat_value2` = 382, `stat_type3` = 36, `stat_value3` = 154, `stat_type4` = 32, `stat_value4` = 174, `stat_type5` = 45, `stat_value5` = 437
WHERE `entry` IN (82662);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 315, `stat_type2` = 7, `stat_value2` = 383, `stat_type3` = 31, `stat_value3` = 151, `stat_type4` = 36, `stat_value4` = 177, `stat_type5` = 45, `stat_value5` = 438
WHERE `entry` IN (82663);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 315, `stat_type2` = 7, `stat_value2` = 383, `stat_type3` = 6, `stat_value3` = 144, `stat_type4` = 36, `stat_value4` = 157, `stat_type5` = 45, `stat_value5` = 438
WHERE `entry` IN (82668);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 314, `stat_type2` = 7, `stat_value2` = 383, `stat_type3` = 6, `stat_value3` = 168, `stat_type4` = 36, `stat_value4` = 132, `stat_type5` = 45, `stat_value5` = 437
WHERE `entry` IN (82669);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 315, `stat_type2` = 7, `stat_value2` = 383, `stat_type3` = 36, `stat_value3` = 301, `stat_type4` = 45, `stat_value4` = 438, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (82670);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 315, `stat_type2` = 7, `stat_value2` = 383, `stat_type3` = 6, `stat_value3` = 163, `stat_type4` = 36, `stat_value4` = 138, `stat_type5` = 45, `stat_value5` = 438
WHERE `entry` IN (82671);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 314, `stat_type2` = 7, `stat_value2` = 382, `stat_type3` = 31, `stat_value3` = 130, `stat_type4` = 36, `stat_value4` = 171, `stat_type5` = 45, `stat_value5` = 437
WHERE `entry` IN (82672);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 314, `stat_type2` = 7, `stat_value2` = 383, `stat_type3` = 36, `stat_value3` = 138, `stat_type4` = 32, `stat_value4` = 122, `stat_type5` = 45, `stat_value5` = 437
WHERE `entry` IN (82677);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 314, `stat_type2` = 7, `stat_value2` = 383, `stat_type3` = 6, `stat_value3` = 114, `stat_type4` = 32, `stat_value4` = 145, `stat_type5` = 45, `stat_value5` = 437
WHERE `entry` IN (82678);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 314, `stat_type2` = 7, `stat_value2` = 383, `stat_type3` = 6, `stat_value3` = 109, `stat_type4` = 36, `stat_value4` = 151, `stat_type5` = 45, `stat_value5` = 437
WHERE `entry` IN (82679);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 315, `stat_type2` = 7, `stat_value2` = 383, `stat_type3` = 6, `stat_value3` = 117, `stat_type4` = 36, `stat_value4` = 143, `stat_type5` = 45, `stat_value5` = 438
WHERE `entry` IN (82680);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 314, `stat_type2` = 7, `stat_value2` = 383, `stat_type3` = 36, `stat_value3` = 260, `stat_type4` = 45, `stat_value4` = 437, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (82681);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 383, `stat_type2` = 7, `stat_value2` = 437, `stat_type3` = 6, `stat_value3` = 131, `stat_type4` = 36, `stat_value4` = 142, `stat_type5` = 45, `stat_value5` = 314
WHERE `entry` IN (82686);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 383, `stat_type2` = 7, `stat_value2` = 437, `stat_type3` = 36, `stat_value3` = 120, `stat_type4` = 32, `stat_value4` = 153, `stat_type5` = 45, `stat_value5` = 314
WHERE `entry` IN (82687);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 383, `stat_type2` = 7, `stat_value2` = 437, `stat_type3` = 6, `stat_value3` = 146, `stat_type4` = 32, `stat_value4` = 141, `stat_type5` = 45, `stat_value5` = 314
WHERE `entry` IN (82691);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 383, `stat_type2` = 7, `stat_value2` = 437, `stat_type3` = 32, `stat_value3` = 167, `stat_type4` = 36, `stat_value4` = 120, `stat_type5` = 45, `stat_value5` = 314
WHERE `entry` IN (82692);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 383, `stat_type2` = 7, `stat_value2` = 437, `stat_type3` = 6, `stat_value3` = 100, `stat_type4` = 36, `stat_value4` = 133, `stat_type5` = 45, `stat_value5` = 314
WHERE `entry` IN (82701);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 383, `stat_type2` = 7, `stat_value2` = 437, `stat_type3` = 36, `stat_value3` = 121, `stat_type4` = 32, `stat_value4` = 111, `stat_type5` = 45, `stat_value5` = 314
WHERE `entry` IN (82702);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 383, `stat_type2` = 7, `stat_value2` = 437, `stat_type3` = 6, `stat_value3` = 242, `stat_type4` = 32, `stat_value4` = 264, `stat_type5` = 45, `stat_value5` = 314
WHERE `entry` IN (82719);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 555, `stat_type2` = 7, `stat_value2` = 676, `stat_type3` = 31, `stat_value3` = 267, `stat_type4` = 32, `stat_value4` = 215, `stat_type5` = 45, `stat_value5` = 772
WHERE `entry` IN (82817);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 362, `stat_type2` = 7, `stat_value2` = 440, `stat_type3` = 6, `stat_value3` = 184, `stat_type4` = 36, `stat_value4` = 162, `stat_type5` = 45, `stat_value5` = 503
WHERE `entry` IN (82818);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 555, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 6, `stat_value3` = 286, `stat_type4` = 36, `stat_value4` = 221, `stat_type5` = 45, `stat_value5` = 772
WHERE `entry` IN (82819);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 435, `stat_type2` = 7, `stat_value2` = 530, `stat_type3` = 6, `stat_value3` = 187, `stat_type4` = 36, `stat_value4` = 173, `stat_type5` = 45, `stat_value5` = 605
WHERE `entry` IN (82820);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 435, `stat_type2` = 7, `stat_value2` = 530, `stat_type3` = 31, `stat_value3` = 194, `stat_type4` = 32, `stat_value4` = 165, `stat_type5` = 45, `stat_value5` = 606
WHERE `entry` IN (82825);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 435, `stat_type2` = 7, `stat_value2` = 530, `stat_type3` = 6, `stat_value3` = 208, `stat_type4` = 36, `stat_value4` = 208, `stat_type5` = 45, `stat_value5` = 606
WHERE `entry` IN (82827);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 530, `stat_type2` = 7, `stat_value2` = 606, `stat_type3` = 36, `stat_value3` = 350, `stat_type4` = 6, `stat_value4` = 350, `stat_type5` = 45, `stat_value5` = 435
WHERE `entry` IN (82847);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 667, `stat_type2` = 7, `stat_value2` = 813, `stat_type3` = 31, `stat_value3` = 327, `stat_type4` = 36, `stat_value4` = 254, `stat_type5` = 45, `stat_value5` = 929
WHERE `entry` IN (82848);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 667, `stat_type2` = 7, `stat_value2` = 813, `stat_type3` = 32, `stat_value3` = 364, `stat_type4` = 36, `stat_value4` = 245, `stat_type5` = 45, `stat_value5` = 929
WHERE `entry` IN (82854);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 667, `stat_type2` = 7, `stat_value2` = 813, `stat_type3` = 6, `stat_value3` = 321, `stat_type4` = 32, `stat_value4` = 259, `stat_type5` = 45, `stat_value5` = 929
WHERE `entry` IN (82855);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 435, `stat_type2` = 7, `stat_value2` = 530, `stat_type3` = 6, `stat_value3` = 204, `stat_type4` = 36, `stat_value4` = 213, `stat_type5` = 45, `stat_value5` = 606
WHERE `entry` IN (82860);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 435, `stat_type2` = 7, `stat_value2` = 530, `stat_type3` = 36, `stat_value3` = 238, `stat_type4` = 31, `stat_value4` = 216, `stat_type5` = 45, `stat_value5` = 606
WHERE `entry` IN (82861);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 581, `stat_type2` = 7, `stat_value2` = 707, `stat_type3` = 6, `stat_value3` = 237, `stat_type4` = 32, `stat_value4` = 217, `stat_type5` = 45, `stat_value5` = 808
WHERE `entry` IN (82862);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 525, `stat_type2` = 7, `stat_value2` = 639, `stat_type3` = 6, `stat_value3` = 219, `stat_type4` = 36, `stat_value4` = 237, `stat_type5` = 45, `stat_value5` = 730
WHERE `entry` IN (83158);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 525, `stat_type2` = 7, `stat_value2` = 639, `stat_type3` = 32, `stat_value3` = 265, `stat_type4` = 36, `stat_value4` = 191, `stat_type5` = 45, `stat_value5` = 730
WHERE `entry` IN (83159);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 525, `stat_type2` = 7, `stat_value2` = 639, `stat_type3` = 36, `stat_value3` = 456, `stat_type4` = 45, `stat_value4` = 730, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (83160, 83178, 83179);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 525, `stat_type2` = 7, `stat_value2` = 639, `stat_type3` = 6, `stat_value3` = 210, `stat_type4` = 36, `stat_value4` = 246, `stat_type5` = 45, `stat_value5` = 730
WHERE `entry` IN (83161);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 525, `stat_type2` = 7, `stat_value2` = 639, `stat_type3` = 31, `stat_value3` = 255, `stat_type4` = 32, `stat_value4` = 201, `stat_type5` = 45, `stat_value5` = 730
WHERE `entry` IN (83162);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 456, `stat_type2` = 7, `stat_value2` = 556, `stat_type3` = 32, `stat_value3` = 192, `stat_type4` = 36, `stat_value4` = 165, `stat_type5` = 45, `stat_value5` = 635
WHERE `entry` IN (83167);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 456, `stat_type2` = 7, `stat_value2` = 556, `stat_type3` = 6, `stat_value3` = 190, `stat_type4` = 36, `stat_value4` = 168, `stat_type5` = 45, `stat_value5` = 635
WHERE `entry` IN (83168);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 456, `stat_type2` = 7, `stat_value2` = 556, `stat_type3` = 6, `stat_value3` = 192, `stat_type4` = 36, `stat_value4` = 165, `stat_type5` = 45, `stat_value5` = 635
WHERE `entry` IN (83169);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 456, `stat_type2` = 7, `stat_value2` = 556, `stat_type3` = 6, `stat_value3` = 165, `stat_type4` = 32, `stat_value4` = 192, `stat_type5` = 45, `stat_value5` = 635
WHERE `entry` IN (83170);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 456, `stat_type2` = 7, `stat_value2` = 556, `stat_type3` = 36, `stat_value3` = 357, `stat_type4` = 45, `stat_value4` = 635, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (83171);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 525, `stat_type2` = 7, `stat_value2` = 639, `stat_type3` = 6, `stat_value3` = 260, `stat_type4` = 36, `stat_value4` = 196, `stat_type5` = 45, `stat_value5` = 730
WHERE `entry` IN (83176);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 525, `stat_type2` = 7, `stat_value2` = 639, `stat_type3` = 6, `stat_value3` = 260, `stat_type4` = 32, `stat_value4` = 196, `stat_type5` = 45, `stat_value5` = 730
WHERE `entry` IN (83177);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 525, `stat_type2` = 7, `stat_value2` = 639, `stat_type3` = 31, `stat_value3` = 237, `stat_type4` = 32, `stat_value4` = 219, `stat_type5` = 45, `stat_value5` = 730
WHERE `entry` IN (83180);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 525, `stat_type2` = 7, `stat_value2` = 639, `stat_type3` = 6, `stat_value3` = 216, `stat_type4` = 36, `stat_value4` = 263, `stat_type5` = 45, `stat_value5` = 730
WHERE `entry` IN (83185);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 525, `stat_type2` = 7, `stat_value2` = 639, `stat_type3` = 36, `stat_value3` = 479, `stat_type4` = 45, `stat_value4` = 730, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (83186, 88104);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 525, `stat_type2` = 7, `stat_value2` = 639, `stat_type3` = 6, `stat_value3` = 263, `stat_type4` = 36, `stat_value4` = 216, `stat_type5` = 45, `stat_value5` = 730
WHERE `entry` IN (83187);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 525, `stat_type2` = 7, `stat_value2` = 639, `stat_type3` = 6, `stat_value3` = 230, `stat_type4` = 32, `stat_value4` = 249, `stat_type5` = 45, `stat_value5` = 730
WHERE `entry` IN (83188);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 525, `stat_type2` = 7, `stat_value2` = 639, `stat_type3` = 31, `stat_value3` = 240, `stat_type4` = 36, `stat_value4` = 240, `stat_type5` = 45, `stat_value5` = 730
WHERE `entry` IN (83189);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 36, `stat_value3` = 194, `stat_type4` = 32, `stat_value4` = 237, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83194, 83680);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 6, `stat_value3` = 220, `stat_type4` = 36, `stat_value4` = 212, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83195);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 6, `stat_value3` = 233, `stat_type4` = 32, `stat_value4` = 198, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83196);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 416, `stat_type3` = 6, `stat_value3` = 242, `stat_type4` = 36, `stat_value4` = 190, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83197);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 31, `stat_value3` = 225, `stat_type4` = 36, `stat_value4` = 207, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83198);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 6, `stat_value3` = 204, `stat_type4` = 36, `stat_value4` = 153, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83203);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 6, `stat_value3` = 189, `stat_type4` = 36, `stat_value4` = 168, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83204);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 6, `stat_value3` = 175, `stat_type4` = 32, `stat_value4` = 182, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83205);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 6, `stat_value3` = 171, `stat_type4` = 36, `stat_value4` = 186, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83206);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 32, `stat_value3` = 168, `stat_type4` = 36, `stat_value4` = 189, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83207);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 32, `stat_value3` = 167, `stat_type4` = 36, `stat_value4` = 161, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83212);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 6, `stat_value3` = 193, `stat_type4` = 36, `stat_value4` = 134, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83213);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 6, `stat_value3` = 177, `stat_type4` = 32, `stat_value4` = 151, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83214);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 6, `stat_value3` = 174, `stat_type4` = 36, `stat_value4` = 154, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83215);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 36, `stat_value3` = 327, `stat_type4` = 45, `stat_value4` = 476, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (83216);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 6, `stat_value3` = 155, `stat_type4` = 36, `stat_value4` = 128, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83221);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 6, `stat_value3` = 136, `stat_type4` = 36, `stat_value4` = 147, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83222, 83223);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 32, `stat_value3` = 133, `stat_type4` = 36, `stat_value4` = 150, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83224);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 32, `stat_value3` = 124, `stat_type4` = 36, `stat_value4` = 159, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83225);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 417, `stat_type2` = 7, `stat_value2` = 476, `stat_type3` = 6, `stat_value3` = 149, `stat_type4` = 32, `stat_value4` = 149, `stat_type5` = 45, `stat_value5` = 342
WHERE `entry` IN (83230, 83716);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 417, `stat_type2` = 7, `stat_value2` = 476, `stat_type3` = 32, `stat_value3` = 140, `stat_type4` = 36, `stat_value4` = 158, `stat_type5` = 45, `stat_value5` = 342
WHERE `entry` IN (83231);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 417, `stat_type2` = 7, `stat_value2` = 476, `stat_type3` = 6, `stat_value3` = 166, `stat_type4` = 36, `stat_value4` = 147, `stat_type5` = 45, `stat_value5` = 342
WHERE `entry` IN (83235, 83721);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 417, `stat_type2` = 7, `stat_value2` = 476, `stat_type3` = 36, `stat_value3` = 312, `stat_type4` = 45, `stat_value4` = 342, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (83236, 83722);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 417, `stat_type2` = 7, `stat_value2` = 476, `stat_type3` = 6, `stat_value3` = 122, `stat_type4` = 36, `stat_value4` = 131, `stat_type5` = 45, `stat_value5` = 342
WHERE `entry` IN (83255);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 417, `stat_type2` = 7, `stat_value2` = 476, `stat_type3` = 36, `stat_value3` = 253, `stat_type4` = 45, `stat_value4` = 342, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (83256, 83742);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 417, `stat_type2` = 7, `stat_value2` = 476, `stat_type3` = 6, `stat_value3` = 281, `stat_type4` = 36, `stat_value4` = 270, `stat_type5` = 45, `stat_value5` = 342
WHERE `entry` IN (83273);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 633, `stat_type2` = 7, `stat_value2` = 770, `stat_type3` = 36, `stat_value3` = 550, `stat_type4` = 45, `stat_value4` = 880, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (83644, 83646);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 633, `stat_type2` = 7, `stat_value2` = 770, `stat_type3` = 32, `stat_value3` = 319, `stat_type4` = 36, `stat_value4` = 231, `stat_type5` = 45, `stat_value5` = 880
WHERE `entry` IN (83645);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 32, `stat_value3` = 281, `stat_type4` = 36, `stat_value4` = 330, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (83647);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 444, `stat_type2` = 7, `stat_value2` = 540, `stat_type3` = 32, `stat_value3` = 188, `stat_type4` = 36, `stat_value4` = 160, `stat_type5` = 45, `stat_value5` = 618
WHERE `entry` IN (83653, 83655);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 444, `stat_type2` = 7, `stat_value2` = 540, `stat_type3` = 32, `stat_value3` = 184, `stat_type4` = 36, `stat_value4` = 163, `stat_type5` = 45, `stat_value5` = 617
WHERE `entry` IN (83654);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 615, `stat_type2` = 7, `stat_value2` = 749, `stat_type3` = 32, `stat_value3` = 305, `stat_type4` = 36, `stat_value4` = 230, `stat_type5` = 45, `stat_value5` = 856
WHERE `entry` IN (83662);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 615, `stat_type2` = 7, `stat_value2` = 749, `stat_type3` = 36, `stat_value3` = 305, `stat_type4` = 32, `stat_value4` = 230, `stat_type5` = 45, `stat_value5` = 856
WHERE `entry` IN (83663);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 616, `stat_type2` = 7, `stat_value2` = 750, `stat_type3` = 36, `stat_value3` = 535, `stat_type4` = 45, `stat_value4` = 857, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (83664);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 510, `stat_type2` = 7, `stat_value2` = 621, `stat_type3` = 36, `stat_value3` = 466, `stat_type4` = 45, `stat_value4` = 710, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (83672);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 510, `stat_type2` = 7, `stat_value2` = 621, `stat_type3` = 32, `stat_value3` = 257, `stat_type4` = 36, `stat_value4` = 209, `stat_type5` = 45, `stat_value5` = 710
WHERE `entry` IN (83673);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 511, `stat_type2` = 7, `stat_value2` = 622, `stat_type3` = 31, `stat_value3` = 251, `stat_type4` = 36, `stat_value4` = 215, `stat_type5` = 45, `stat_value5` = 710
WHERE `entry` IN (83675);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 6, `stat_value3` = 224, `stat_type4` = 36, `stat_value4` = 207, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83681);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 416, `stat_type3` = 6, `stat_value3` = 246, `stat_type4` = 32, `stat_value4` = 185, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83682);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 333, `stat_type2` = 7, `stat_value2` = 405, `stat_type3` = 32, `stat_value3` = 177, `stat_type4` = 36, `stat_value4` = 170, `stat_type5` = 45, `stat_value5` = 463
WHERE `entry` IN (83689);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 333, `stat_type2` = 7, `stat_value2` = 405, `stat_type3` = 32, `stat_value3` = 205, `stat_type4` = 36, `stat_value4` = 142, `stat_type5` = 45, `stat_value5` = 463
WHERE `entry` IN (83690);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 333, `stat_type2` = 7, `stat_value2` = 405, `stat_type3` = 36, `stat_value3` = 187, `stat_type4` = 32, `stat_value4` = 160, `stat_type5` = 45, `stat_value5` = 463
WHERE `entry` IN (83691);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 416, `stat_type3` = 36, `stat_value3` = 327, `stat_type4` = 45, `stat_value4` = 476, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (83698);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 32, `stat_value3` = 174, `stat_type4` = 36, `stat_value4` = 154, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83699);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 36, `stat_value3` = 161, `stat_type4` = 32, `stat_value4` = 167, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83700);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 6, `stat_value3` = 156, `stat_type4` = 36, `stat_value4` = 127, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83708);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 6, `stat_value3` = 153, `stat_type4` = 36, `stat_value4` = 130, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83709);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 32, `stat_value3` = 125, `stat_type4` = 36, `stat_value4` = 158, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (83711);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 416, `stat_type2` = 7, `stat_value2` = 476, `stat_type3` = 36, `stat_value3` = 297, `stat_type4` = 45, `stat_value4` = 342, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (83717);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 503, `stat_type2` = 7, `stat_value2` = 574, `stat_type3` = 36, `stat_value3` = 166, `stat_type4` = 32, `stat_value4` = 211, `stat_type5` = 45, `stat_value5` = 413
WHERE `entry` IN (83726);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 502, `stat_type2` = 7, `stat_value2` = 574, `stat_type3` = 32, `stat_value3` = 169, `stat_type4` = 36, `stat_value4` = 207, `stat_type5` = 45, `stat_value5` = 413
WHERE `entry` IN (83727);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 417, `stat_type2` = 7, `stat_value2` = 476, `stat_type3` = 6, `stat_value3` = 121, `stat_type4` = 36, `stat_value4` = 132, `stat_type5` = 45, `stat_value5` = 342
WHERE `entry` IN (83741);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 539, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 36, `stat_value3` = 281, `stat_type4` = 32, `stat_value4` = 188, `stat_type5` = 45, `stat_value5` = 750
WHERE `entry` IN (83983);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 539, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 36, `stat_value3` = 469, `stat_type4` = 45, `stat_value4` = 750, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (83984, 83985);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 585, `stat_type2` = 7, `stat_value2` = 713, `stat_type3` = 36, `stat_value3` = 261, `stat_type4` = 32, `stat_value4` = 197, `stat_type5` = 45, `stat_value5` = 814
WHERE `entry` IN (83992);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 586, `stat_type2` = 7, `stat_value2` = 713, `stat_type3` = 36, `stat_value3` = 458, `stat_type4` = 45, `stat_value4` = 815, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (83993);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 585, `stat_type2` = 7, `stat_value2` = 713, `stat_type3` = 36, `stat_value3` = 458, `stat_type4` = 45, `stat_value4` = 814, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (83994);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 612, `stat_type2` = 7, `stat_value2` = 745, `stat_type3` = 6, `stat_value3` = 278, `stat_type4` = 36, `stat_value4` = 201, `stat_type5` = 45, `stat_value5` = 851
WHERE `entry` IN (83995);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 681, `stat_type3` = 36, `stat_value3` = 486, `stat_type4` = 45, `stat_value4` = 778, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (84001);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 36, `stat_value3` = 486, `stat_type4` = 45, `stat_value4` = 778, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (84002);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 681, `stat_type3` = 36, `stat_value3` = 287, `stat_type4` = 32, `stat_value4` = 199, `stat_type5` = 45, `stat_value5` = 778
WHERE `entry` IN (84003);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 36, `stat_value3` = 510, `stat_type4` = 45, `stat_value4` = 778, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (84010);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 681, `stat_type3` = 6, `stat_value3` = 281, `stat_type4` = 36, `stat_value4` = 229, `stat_type5` = 45, `stat_value5` = 778
WHERE `entry` IN (84011);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 681, `stat_type3` = 36, `stat_value3` = 511, `stat_type4` = 45, `stat_value4` = 778, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (84012);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 439, `stat_type2` = 7, `stat_value2` = 535, `stat_type3` = 6, `stat_value3` = 310, `stat_type4` = 36, `stat_value4` = 244, `stat_type5` = 45, `stat_value5` = 611
WHERE `entry` IN (84020);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 439, `stat_type2` = 7, `stat_value2` = 535, `stat_type3` = 36, `stat_value3` = 310, `stat_type4` = 6, `stat_value4` = 244, `stat_type5` = 45, `stat_value5` = 611
WHERE `entry` IN (84021);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 439, `stat_type2` = 7, `stat_value2` = 535, `stat_type3` = 31, `stat_value3` = 238, `stat_type4` = 36, `stat_value4` = 316, `stat_type5` = 45, `stat_value5` = 611
WHERE `entry` IN (84023);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 6, `stat_value3` = 244, `stat_type4` = 36, `stat_value4` = 235, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (84028);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 32, `stat_value3` = 278, `stat_type4` = 36, `stat_value4` = 201, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (84029);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 36, `stat_value3` = 268, `stat_type4` = 6, `stat_value4` = 211, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (84030);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 31, `stat_value3` = 201, `stat_type4` = 36, `stat_value4` = 278, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (84032);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 352, `stat_type2` = 7, `stat_value2` = 428, `stat_type3` = 36, `stat_value3` = 195, `stat_type4` = 6, `stat_value4` = 142, `stat_type5` = 45, `stat_value5` = 489
WHERE `entry` IN (84038);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 352, `stat_type2` = 7, `stat_value2` = 428, `stat_type3` = 32, `stat_value3` = 189, `stat_type4` = 6, `stat_value4` = 148, `stat_type5` = 45, `stat_value5` = 489
WHERE `entry` IN (84039);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 352, `stat_type2` = 7, `stat_value2` = 428, `stat_type3` = 32, `stat_value3` = 158, `stat_type4` = 36, `stat_value4` = 178, `stat_type5` = 45, `stat_value5` = 489
WHERE `entry` IN (84041);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 365, `stat_type2` = 7, `stat_value2` = 444, `stat_type3` = 36, `stat_value3` = 163, `stat_type4` = 6, `stat_value4` = 138, `stat_type5` = 45, `stat_value5` = 507
WHERE `entry` IN (84047);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 365, `stat_type2` = 7, `stat_value2` = 444, `stat_type3` = 36, `stat_value3` = 157, `stat_type4` = 6, `stat_value4` = 145, `stat_type5` = 45, `stat_value5` = 508
WHERE `entry` IN (84048);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 365, `stat_type2` = 7, `stat_value2` = 444, `stat_type3` = 31, `stat_value3` = 141, `stat_type4` = 36, `stat_value4` = 160, `stat_type5` = 45, `stat_value5` = 507
WHERE `entry` IN (84050);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 428, `stat_type2` = 7, `stat_value2` = 489, `stat_type3` = 32, `stat_value3` = 140, `stat_type4` = 36, `stat_value4` = 165, `stat_type5` = 45, `stat_value5` = 352
WHERE `entry` IN (84055);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 428, `stat_type2` = 7, `stat_value2` = 490, `stat_type3` = 36, `stat_value3` = 135, `stat_type4` = 32, `stat_value4` = 171, `stat_type5` = 45, `stat_value5` = 352
WHERE `entry` IN (84056);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 428, `stat_type2` = 7, `stat_value2` = 489, `stat_type3` = 6, `stat_value3` = 151, `stat_type4` = 32, `stat_value4` = 170, `stat_type5` = 45, `stat_value5` = 352
WHERE `entry` IN (84060);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 428, `stat_type2` = 7, `stat_value2` = 489, `stat_type3` = 36, `stat_value3` = 131, `stat_type4` = 32, `stat_value4` = 190, `stat_type5` = 45, `stat_value5` = 352
WHERE `entry` IN (84061);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 428, `stat_type2` = 7, `stat_value2` = 489, `stat_type3` = 36, `stat_value3` = 138, `stat_type4` = 32, `stat_value4` = 183, `stat_type5` = 45, `stat_value5` = 352
WHERE `entry` IN (84065);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 428, `stat_type2` = 7, `stat_value2` = 489, `stat_type3` = 36, `stat_value3` = 174, `stat_type4` = 32, `stat_value4` = 147, `stat_type5` = 45, `stat_value5` = 352
WHERE `entry` IN (84066);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 444, `stat_type2` = 7, `stat_value2` = 507, `stat_type3` = 6, `stat_value3` = 127, `stat_type4` = 32, `stat_value4` = 143, `stat_type5` = 45, `stat_value5` = 365
WHERE `entry` IN (84080);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 444, `stat_type2` = 7, `stat_value2` = 507, `stat_type3` = 31, `stat_value3` = 127, `stat_type4` = 32, `stat_value4` = 143, `stat_type5` = 45, `stat_value5` = 365
WHERE `entry` IN (84081);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 444, `stat_type2` = 7, `stat_value2` = 507, `stat_type3` = 36, `stat_value3` = 299, `stat_type4` = 32, `stat_value4` = 288, `stat_type5` = 45, `stat_value5` = 365
WHERE `entry` IN (84098);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 280, `stat_type2` = 7, `stat_value2` = 340, `stat_type3` = 6, `stat_value3` = 120, `stat_type4` = 36, `stat_value4` = 147, `stat_type5` = 45, `stat_value5` = 389
WHERE `entry` IN (84244);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 279, `stat_type2` = 7, `stat_value2` = 340, `stat_type3` = 6, `stat_value3` = 144, `stat_type4` = 32, `stat_value4` = 123, `stat_type5` = 45, `stat_value5` = 388
WHERE `entry` IN (84245);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 280, `stat_type2` = 7, `stat_value2` = 340, `stat_type3` = 31, `stat_value3` = 139, `stat_type4` = 32, `stat_value4` = 128, `stat_type5` = 45, `stat_value5` = 389
WHERE `entry` IN (84247);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 340, `stat_type2` = 7, `stat_value2` = 389, `stat_type3` = 32, `stat_value3` = 202, `stat_type4` = 36, `stat_value4` = 248, `stat_type5` = 45, `stat_value5` = 280
WHERE `entry` IN (84264);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 469, `stat_type2` = 7, `stat_value2` = 570, `stat_type3` = 6, `stat_value3` = 205, `stat_type4` = 36, `stat_value4` = 222, `stat_type5` = 45, `stat_value5` = 652
WHERE `entry` IN (84273);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 469, `stat_type2` = 7, `stat_value2` = 570, `stat_type3` = 6, `stat_value3` = 193, `stat_type4` = 32, `stat_value4` = 235, `stat_type5` = 45, `stat_value5` = 652
WHERE `entry` IN (84274);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 469, `stat_type2` = 7, `stat_value2` = 570, `stat_type3` = 32, `stat_value3` = 227, `stat_type4` = 36, `stat_value4` = 201, `stat_type5` = 45, `stat_value5` = 652
WHERE `entry` IN (84276);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 361, `stat_type2` = 7, `stat_value2` = 413, `stat_type3` = 32, `stat_value3` = 132, `stat_type4` = 36, `stat_value4` = 126, `stat_type5` = 45, `stat_value5` = 297
WHERE `entry` IN (84281);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 361, `stat_type2` = 7, `stat_value2` = 413, `stat_type3` = 31, `stat_value3` = 116, `stat_type4` = 32, `stat_value4` = 142, `stat_type5` = 45, `stat_value5` = 297
WHERE `entry` IN (84282);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 372, `stat_type2` = 7, `stat_value2` = 425, `stat_type3` = 6, `stat_value3` = 104, `stat_type4` = 36, `stat_value4` = 122, `stat_type5` = 45, `stat_value5` = 305
WHERE `entry` IN (84291);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 372, `stat_type2` = 7, `stat_value2` = 425, `stat_type3` = 32, `stat_value3` = 93, `stat_type4` = 36, `stat_value4` = 133, `stat_type5` = 45, `stat_value5` = 305
WHERE `entry` IN (84292);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 455, `stat_type2` = 7, `stat_value2` = 554, `stat_type3` = 6, `stat_value3` = 250, `stat_type4` = 32, `stat_value4` = 166, `stat_type5` = 45, `stat_value5` = 633
WHERE `entry` IN (84321);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 455, `stat_type2` = 7, `stat_value2` = 554, `stat_type3` = 6, `stat_value3` = 170, `stat_type4` = 36, `stat_value4` = 245, `stat_type5` = 45, `stat_value5` = 633
WHERE `entry` IN (84322);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 361, `stat_type2` = 7, `stat_value2` = 413, `stat_type3` = 6, `stat_value3` = 152, `stat_type4` = 36, `stat_value4` = 106, `stat_type5` = 45, `stat_value5` = 297
WHERE `entry` IN (84329);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 361, `stat_type2` = 7, `stat_value2` = 413, `stat_type3` = 31, `stat_value3` = 150, `stat_type4` = 36, `stat_value4` = 108, `stat_type5` = 45, `stat_value5` = 297
WHERE `entry` IN (84330);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 361, `stat_type2` = 7, `stat_value2` = 413, `stat_type3` = 32, `stat_value3` = 110, `stat_type4` = 36, `stat_value4` = 110, `stat_type5` = 45, `stat_value5` = 297
WHERE `entry` IN (84339);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 361, `stat_type2` = 7, `stat_value2` = 412, `stat_type3` = 31, `stat_value3` = 116, `stat_type4` = 36, `stat_value4` = 103, `stat_type5` = 45, `stat_value5` = 296
WHERE `entry` IN (84340);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 419, `stat_type2` = 7, `stat_value2` = 510, `stat_type3` = 36, `stat_value3` = 328, `stat_type4` = 45, `stat_value4` = 583, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (84509, 84511);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 419, `stat_type2` = 7, `stat_value2` = 510, `stat_type3` = 6, `stat_value3` = 164, `stat_type4` = 32, `stat_value4` = 164, `stat_type5` = 45, `stat_value5` = 583
WHERE `entry` IN (84510);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 315, `stat_type2` = 7, `stat_value2` = 383, `stat_type3` = 36, `stat_value3` = 397, `stat_type4` = 45, `stat_value4` = 438, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (84519);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 315, `stat_type2` = 7, `stat_value2` = 383, `stat_type3` = 6, `stat_value3` = 182, `stat_type4` = 32, `stat_value4` = 214, `stat_type5` = 45, `stat_value5` = 438
WHERE `entry` IN (84520);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 314, `stat_type2` = 7, `stat_value2` = 383, `stat_type3` = 31, `stat_value3` = 186, `stat_type4` = 36, `stat_value4` = 210, `stat_type5` = 45, `stat_value5` = 437
WHERE `entry` IN (84522);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 383, `stat_type2` = 7, `stat_value2` = 437, `stat_type3` = 36, `stat_value3` = 506, `stat_type4` = 45, `stat_value4` = 314, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (84540);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 525, `stat_type2` = 7, `stat_value2` = 639, `stat_type3` = 36, `stat_value3` = 183, `stat_type4` = 32, `stat_value4` = 274, `stat_type5` = 45, `stat_value5` = 730
WHERE `entry` IN (84587);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 525, `stat_type2` = 7, `stat_value2` = 639, `stat_type3` = 6, `stat_value3` = 269, `stat_type4` = 36, `stat_value4` = 187, `stat_type5` = 45, `stat_value5` = 730
WHERE `entry` IN (84588);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 525, `stat_type2` = 7, `stat_value2` = 639, `stat_type3` = 36, `stat_value3` = 210, `stat_type4` = 32, `stat_value4` = 246, `stat_type5` = 45, `stat_value5` = 730
WHERE `entry` IN (84589);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 525, `stat_type2` = 7, `stat_value2` = 639, `stat_type3` = 6, `stat_value3` = 232, `stat_type4` = 36, `stat_value4` = 224, `stat_type5` = 45, `stat_value5` = 730
WHERE `entry` IN (84597);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 525, `stat_type2` = 7, `stat_value2` = 639, `stat_type3` = 36, `stat_value3` = 269, `stat_type4` = 32, `stat_value4` = 187, `stat_type5` = 45, `stat_value5` = 730
WHERE `entry` IN (84598);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 525, `stat_type2` = 7, `stat_value2` = 639, `stat_type3` = 32, `stat_value3` = 260, `stat_type4` = 36, `stat_value4` = 196, `stat_type5` = 45, `stat_value5` = 730
WHERE `entry` IN (84600);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 405, `stat_type2` = 7, `stat_value2` = 463, `stat_type3` = 32, `stat_value3` = 157, `stat_type4` = 36, `stat_value4` = 133, `stat_type5` = 45, `stat_value5` = 333
WHERE `entry` IN (84605);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 405, `stat_type2` = 7, `stat_value2` = 463, `stat_type3` = 36, `stat_value3` = 162, `stat_type4` = 32, `stat_value4` = 127, `stat_type5` = 45, `stat_value5` = 333
WHERE `entry` IN (84606);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 405, `stat_type2` = 7, `stat_value2` = 463, `stat_type3` = 6, `stat_value3` = 161, `stat_type4` = 32, `stat_value4` = 143, `stat_type5` = 45, `stat_value5` = 333
WHERE `entry` IN (84610);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 405, `stat_type2` = 7, `stat_value2` = 463, `stat_type3` = 36, `stat_value3` = 125, `stat_type4` = 32, `stat_value4` = 179, `stat_type5` = 45, `stat_value5` = 333
WHERE `entry` IN (84611);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 681, `stat_type3` = 6, `stat_value3` = 258, `stat_type4` = 32, `stat_value4` = 229, `stat_type5` = 45, `stat_value5` = 778
WHERE `entry` IN (84618);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 681, `stat_type3` = 6, `stat_value3` = 204, `stat_type4` = 36, `stat_value4` = 282, `stat_type5` = 45, `stat_value5` = 778
WHERE `entry` IN (84619);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 681, `stat_type3` = 31, `stat_value3` = 258, `stat_type4` = 36, `stat_value4` = 229, `stat_type5` = 45, `stat_value5` = 778
WHERE `entry` IN (84621);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 539, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 272, `stat_type4` = 32, `stat_value4` = 197, `stat_type5` = 45, `stat_value5` = 750
WHERE `entry` IN (84627);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 539, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 272, `stat_type4` = 36, `stat_value4` = 197, `stat_type5` = 45, `stat_value5` = 750
WHERE `entry` IN (84628);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 539, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 36, `stat_value3` = 248, `stat_type4` = 32, `stat_value4` = 221, `stat_type5` = 45, `stat_value5` = 750
WHERE `entry` IN (84630);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 428, `stat_type2` = 7, `stat_value2` = 489, `stat_type3` = 6, `stat_value3` = 131, `stat_type4` = 36, `stat_value4` = 174, `stat_type5` = 45, `stat_value5` = 352
WHERE `entry` IN (84635);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 428, `stat_type2` = 7, `stat_value2` = 489, `stat_type3` = 36, `stat_value3` = 144, `stat_type4` = 31, `stat_value4` = 162, `stat_type5` = 45, `stat_value5` = 352
WHERE `entry` IN (84636);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 672, `stat_type2` = 7, `stat_value2` = 768, `stat_type3` = 32, `stat_value3` = 225, `stat_type4` = 36, `stat_value4` = 183, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (84801);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 672, `stat_type2` = 7, `stat_value2` = 768, `stat_type3` = 6, `stat_value3` = 225, `stat_type4` = 32, `stat_value4` = 183, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (84802);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 673, `stat_type2` = 7, `stat_value2` = 769, `stat_type3` = 36, `stat_value3` = 408, `stat_type4` = 45, `stat_value4` = 552, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (84803, 102772);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 36, `stat_value3` = 357, `stat_type4` = 32, `stat_value4` = 339, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (84811, 84815, 84819);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 357, `stat_type4` = 36, `stat_value4` = 339, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (84812, 84813, 84816);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 32, `stat_value3` = 357, `stat_type4` = 36, `stat_value4` = 339, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (84814);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 672, `stat_type2` = 7, `stat_value2` = 768, `stat_type3` = 32, `stat_value3` = 278, `stat_type4` = 36, `stat_value4` = 227, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (84823);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 672, `stat_type2` = 7, `stat_value2` = 768, `stat_type3` = 31, `stat_value3` = 278, `stat_type4` = 36, `stat_value4` = 227, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (84824);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 672, `stat_type2` = 7, `stat_value2` = 768, `stat_type3` = 6, `stat_value3` = 278, `stat_type4` = 36, `stat_value4` = 227, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (84825);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 243, `stat_type4` = 36, `stat_value4` = 286, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (84831, 84833, 84846, 84847);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 31, `stat_value3` = 243, `stat_type4` = 32, `stat_value4` = 286, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (84837, 84842);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 243, `stat_type4` = 32, `stat_value4` = 286, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (84838, 84843, 84845);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 673, `stat_type2` = 7, `stat_value2` = 769, `stat_type3` = 36, `stat_value3` = 480, `stat_type4` = 45, `stat_value4` = 552, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (84886, 102757);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 672, `stat_type2` = 7, `stat_value2` = 768, `stat_type3` = 32, `stat_value3` = 264, `stat_type4` = 36, `stat_value4` = 216, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (84887);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 672, `stat_type2` = 7, `stat_value2` = 768, `stat_type3` = 6, `stat_value3` = 264, `stat_type4` = 36, `stat_value4` = 216, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (84888);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 296, `stat_type4` = 36, `stat_value4` = 281, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (84946, 84952, 84953, 84956);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 32, `stat_value3` = 296, `stat_type4` = 36, `stat_value4` = 281, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (84951, 84954, 84959, 84960);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 31, `stat_value3` = 296, `stat_type4` = 36, `stat_value4` = 281, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (84955);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 36, `stat_value3` = 456, `stat_type4` = 45, `stat_value4` = 769, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (84974, 84978, 84982, 84983, 102665, 102695, 102723, 102733);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 672, `stat_type3` = 6, `stat_value3` = 251, `stat_type4` = 32, `stat_value4` = 205, `stat_type5` = 45, `stat_value5` = 768
WHERE `entry` IN (84975, 84976, 84979, 84984);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 672, `stat_type3` = 31, `stat_value3` = 251, `stat_type4` = 32, `stat_value4` = 205, `stat_type5` = 45, `stat_value5` = 768
WHERE `entry` IN (84977);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 558, `stat_type3` = 6, `stat_value3` = 289, `stat_type4` = 36, `stat_value4` = 289, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (85180);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 639, `stat_type3` = 6, `stat_value3` = 223, `stat_type4` = 32, `stat_value4` = 176, `stat_type5` = 45, `stat_value5` = 459
WHERE `entry` IN (85191);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 36, `stat_value3` = 324, `stat_type4` = 32, `stat_value4` = 254, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (85192);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 6, `stat_value3` = 245, `stat_type4` = 32, `stat_value4` = 367, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (85193);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1054, `stat_type3` = 32, `stat_value3` = 410, `stat_type4` = 36, `stat_value4` = 343, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (85289, 85305, 85367, 85372, 85375);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 687, `stat_type3` = 36, `stat_value3` = 297, `stat_type4` = 6, `stat_value4` = 243, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (85290, 85308, 85347, 85352, 85358, 85363, 85364);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1054, `stat_type3` = 32, `stat_value3` = 341, `stat_type4` = 36, `stat_value4` = 412, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (85291, 85307, 85365, 85370, 85377);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1054, `stat_type3` = 36, `stat_value3` = 791, `stat_type4` = 45, `stat_value4` = 1205, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (85292, 85306, 85366, 85371, 85376);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 753, `stat_type2` = 7, `stat_value2` = 917, `stat_type3` = 6, `stat_value3` = 309, `stat_type4` = 36, `stat_value4` = 280, `stat_type5` = 45, `stat_value5` = 1048
WHERE `entry` IN (85293, 85304, 85368);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 753, `stat_type2` = 7, `stat_value2` = 917, `stat_type3` = 32, `stat_value3` = 297, `stat_type4` = 6, `stat_value4` = 293, `stat_type5` = 45, `stat_value5` = 1048
WHERE `entry` IN (85344, 85349, 85354, 85359);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1054, `stat_type3` = 32, `stat_value3` = 404, `stat_type4` = 36, `stat_value4` = 387, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (85345, 85350, 85356, 85361);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1054, `stat_type3` = 36, `stat_value3` = 377, `stat_type4` = 6, `stat_value4` = 377, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (85346, 85351, 85357, 85362);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1054, `stat_type3` = 36, `stat_value3` = 351, `stat_type4` = 6, `stat_value4` = 402, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (85348, 85353, 85355, 85360);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 687, `stat_type3` = 36, `stat_value3` = 297, `stat_type4` = 31, `stat_value4` = 243, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (85369, 85378);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 753, `stat_type2` = 7, `stat_value2` = 917, `stat_type3` = 31, `stat_value3` = 309, `stat_type4` = 36, `stat_value4` = 280, `stat_type5` = 45, `stat_value5` = 1048
WHERE `entry` IN (85373, 85374);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 36, `stat_value3` = 373, `stat_type4` = 32, `stat_value4` = 324, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (85975);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 6, `stat_value3` = 377, `stat_type4` = 36, `stat_value4` = 359, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (85976);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 288, `stat_type4` = 36, `stat_value4` = 288, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (85977);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 6, `stat_value3` = 369, `stat_type4` = 36, `stat_value4` = 404, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (85978);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 673, `stat_type2` = 7, `stat_value2` = 769, `stat_type3` = 32, `stat_value3` = 216, `stat_type4` = 6, `stat_value4` = 192, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (85979);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 673, `stat_type2` = 7, `stat_value2` = 769, `stat_type3` = 31, `stat_value3` = 254, `stat_type4` = 32, `stat_value4` = 226, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (85986);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 295, `stat_type4` = 32, `stat_value4` = 281, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (85987);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 6, `stat_value3` = 421, `stat_type4` = 36, `stat_value4` = 352, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (85988);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1032, `stat_type3` = 6, `stat_value3` = 338, `stat_type4` = 36, `stat_value4` = 398, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (85989);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 32, `stat_value3` = 393, `stat_type4` = 36, `stat_value4` = 343, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (85990);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 673, `stat_type2` = 7, `stat_value2` = 769, `stat_type3` = 36, `stat_value3` = 471, `stat_type4` = 6, `stat_value4` = 418, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (85996);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 328, `stat_type4` = 32, `stat_value4` = 368, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (85997);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 228, `stat_type4` = 36, `stat_value4` = 228, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (86027);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 673, `stat_type2` = 7, `stat_value2` = 769, `stat_type3` = 6, `stat_value3` = 267, `stat_type4` = 32, `stat_value4` = 237, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (86038);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 736, `stat_type2` = 7, `stat_value2` = 896, `stat_type3` = 6, `stat_value3` = 294, `stat_type4` = 36, `stat_value4` = 282, `stat_type5` = 45, `stat_value5` = 1024
WHERE `entry` IN (86039);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 36, `stat_value3` = 447, `stat_type4` = 6, `stat_value4` = 326, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (86040);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 736, `stat_type2` = 7, `stat_value2` = 896, `stat_type3` = 36, `stat_value3` = 294, `stat_type4` = 32, `stat_value4` = 282, `stat_type5` = 45, `stat_value5` = 1024
WHERE `entry` IN (86041);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 1009, `stat_type2` = 45, `stat_value2` = 1393, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86044, 86045);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 673, `stat_type2` = 7, `stat_value2` = 769, `stat_type3` = 6, `stat_value3` = 260, `stat_type4` = 36, `stat_value4` = 221, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (86083);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 36, `stat_value3` = 697, `stat_type4` = 45, `stat_value4` = 769, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86084);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 672, `stat_type3` = 6, `stat_value3` = 254, `stat_type4` = 32, `stat_value4` = 322, `stat_type5` = 45, `stat_value5` = 768
WHERE `entry` IN (86086);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 423, `stat_type2` = 7, `stat_value2` = 484, `stat_type3` = 36, `stat_value3` = 154, `stat_type4` = 31, `stat_value4` = 148, `stat_type5` = 45, `stat_value5` = 348
WHERE `entry` IN (86111);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 423, `stat_type2` = 7, `stat_value2` = 484, `stat_type3` = 6, `stat_value3` = 175, `stat_type4` = 36, `stat_value4` = 127, `stat_type5` = 45, `stat_value5` = 348
WHERE `entry` IN (86112);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 369, `stat_type2` = 7, `stat_value2` = 449, `stat_type3` = 36, `stat_value3` = 465, `stat_type4` = 45, `stat_value4` = 513, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86117, 86118);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 369, `stat_type2` = 7, `stat_value2` = 449, `stat_type3` = 32, `stat_value3` = 232, `stat_type4` = 36, `stat_value4` = 232, `stat_type5` = 45, `stat_value5` = 513
WHERE `entry` IN (86119);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 369, `stat_type2` = 7, `stat_value2` = 449, `stat_type3` = 36, `stat_value3` = 209, `stat_type4` = 6, `stat_value4` = 256, `stat_type5` = 45, `stat_value5` = 513
WHERE `entry` IN (86120);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 369, `stat_type2` = 7, `stat_value2` = 449, `stat_type3` = 36, `stat_value3` = 232, `stat_type4` = 32, `stat_value4` = 232, `stat_type5` = 45, `stat_value5` = 513
WHERE `entry` IN (86121);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 215, `stat_type4` = 32, `stat_value4` = 242, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (86127);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 36, `stat_value3` = 528, `stat_type4` = 45, `stat_value4` = 769, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86128);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 6, `stat_value3` = 391, `stat_type4` = 32, `stat_value4` = 346, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (86129);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 672, `stat_type3` = 6, `stat_value3` = 388, `stat_type4` = 32, `stat_value4` = 308, `stat_type5` = 45, `stat_value5` = 768
WHERE `entry` IN (86138);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 36, `stat_value3` = 576, `stat_type4` = 45, `stat_value4` = 769, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86139, 90452, 90454);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 736, `stat_type2` = 7, `stat_value2` = 897, `stat_type3` = 6, `stat_value3` = 263, `stat_type4` = 36, `stat_value4` = 313, `stat_type5` = 45, `stat_value5` = 1025
WHERE `entry` IN (86141);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 737, `stat_type2` = 7, `stat_value2` = 897, `stat_type3` = 6, `stat_value3` = 307, `stat_type4` = 36, `stat_value4` = 270, `stat_type5` = 45, `stat_value5` = 1025
WHERE `entry` IN (86149);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 6, `stat_value3` = 474, `stat_type4` = 36, `stat_value4` = 300, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (86150);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1032, `stat_type3` = 31, `stat_value3` = 427, `stat_type4` = 36, `stat_value4` = 309, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (86151);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 673, `stat_type2` = 7, `stat_value2` = 769, `stat_type3` = 36, `stat_value3` = 245, `stat_type4` = 32, `stat_value4` = 235, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (86152);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 688, `stat_type2` = 7, `stat_value2` = 786, `stat_type3` = 31, `stat_value3` = 232, `stat_type4` = 32, `stat_value4` = 284, `stat_type5` = 45, `stat_value5` = 565
WHERE `entry` IN (86156);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 687, `stat_type3` = 36, `stat_value3` = 466, `stat_type4` = 45, `stat_value4` = 786, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86157);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1055, `stat_type3` = 6, `stat_value3` = 335, `stat_type4` = 36, `stat_value4` = 419, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (86158, 86180);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 6, `stat_value3` = 212, `stat_type4` = 32, `stat_value4` = 328, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (86159);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1054, `stat_type3` = 6, `stat_value3` = 377, `stat_type4` = 36, `stat_value4` = 377, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (86160);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 6, `stat_value3` = 253, `stat_type4` = 32, `stat_value4` = 288, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (86161);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 6, `stat_value3` = 374, `stat_type4` = 36, `stat_value4` = 338, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (86167, 86329);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 687, `stat_type3` = 6, `stat_value3` = 224, `stat_type4` = 36, `stat_value4` = 243, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (86168);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 687, `stat_type2` = 7, `stat_value2` = 786, `stat_type3` = 36, `stat_value3` = 225, `stat_type4` = 6, `stat_value4` = 192, `stat_type5` = 45, `stat_value5` = 565
WHERE `entry` IN (86169);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 687, `stat_type3` = 31, `stat_value3` = 229, `stat_type4` = 36, `stat_value4` = 238, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (86170);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 31, `stat_value3` = 196, `stat_type4` = 32, `stat_value4` = 295, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (86171);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 31, `stat_value3` = 282, `stat_type4` = 36, `stat_value4` = 431, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (86178);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 687, `stat_type3` = 6, `stat_value3` = 311, `stat_type4` = 32, `stat_value4` = 229, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (86179);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1054, `stat_type3` = 36, `stat_value3` = 753, `stat_type4` = 45, `stat_value4` = 1205, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86181, 89835);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 688, `stat_type2` = 7, `stat_value2` = 786, `stat_type3` = 31, `stat_value3` = 184, `stat_type4` = 32, `stat_value4` = 234, `stat_type5` = 45, `stat_value5` = 565
WHERE `entry` IN (86182);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 688, `stat_type2` = 7, `stat_value2` = 786, `stat_type3` = 6, `stat_value3` = 221, `stat_type4` = 32, `stat_value4` = 270, `stat_type5` = 45, `stat_value5` = 565
WHERE `entry` IN (86205);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 31, `stat_value3` = 274, `stat_type4` = 36, `stat_value4` = 315, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (86210);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 688, `stat_type2` = 7, `stat_value2` = 786, `stat_type3` = 6, `stat_value3` = 227, `stat_type4` = 36, `stat_value4` = 289, `stat_type5` = 45, `stat_value5` = 565
WHERE `entry` IN (86211);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 462, `stat_type2` = 7, `stat_value2` = 528, `stat_type3` = 32, `stat_value3` = 112, `stat_type4` = 36, `stat_value4` = 168, `stat_type5` = 45, `stat_value5` = 380
WHERE `entry` IN (86221);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 462, `stat_type2` = 7, `stat_value2` = 528, `stat_type3` = 32, `stat_value3` = 146, `stat_type4` = 36, `stat_value4` = 135, `stat_type5` = 45, `stat_value5` = 380
WHERE `entry` IN (86222);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1055, `stat_type3` = 36, `stat_value3` = 307, `stat_type4` = 32, `stat_value4` = 484, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (86229);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 688, `stat_type2` = 7, `stat_value2` = 786, `stat_type3` = 6, `stat_value3` = 232, `stat_type4` = 36, `stat_value4` = 284, `stat_type5` = 45, `stat_value5` = 565
WHERE `entry` IN (86315, 89933, 90525);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 688, `stat_type2` = 7, `stat_value2` = 786, `stat_type3` = 36, `stat_value3` = 418, `stat_type4` = 45, `stat_value4` = 565, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86316, 90526);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 6, `stat_value3` = 233, `stat_type4` = 36, `stat_value4` = 233, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (86317, 87043);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1054, `stat_type3` = 36, `stat_value3` = 415, `stat_type4` = 6, `stat_value4` = 339, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (86318);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 6, `stat_value3` = 274, `stat_type4` = 36, `stat_value4` = 438, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (86319, 90529);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 6, `stat_value3` = 336, `stat_type4` = 36, `stat_value4` = 376, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (86320, 90528);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 6, `stat_value3` = 343, `stat_type4` = 36, `stat_value4` = 247, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (86326);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 1032, `stat_type2` = 45, `stat_value2` = 1424, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86327, 86388);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 687, `stat_type3` = 36, `stat_value3` = 712, `stat_type4` = 45, `stat_value4` = 786, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86330);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1055, `stat_type3` = 31, `stat_value3` = 326, `stat_type4` = 36, `stat_value4` = 427, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (86334);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 6, `stat_value3` = 301, `stat_type4` = 36, `stat_value4` = 288, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (86337);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 31, `stat_value3` = 263, `stat_type4` = 36, `stat_value4` = 326, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (86338);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 32, `stat_value3` = 308, `stat_type4` = 36, `stat_value4` = 282, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (86339);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 6, `stat_value3` = 320, `stat_type4` = 36, `stat_value4` = 270, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (86340);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 6, `stat_value3` = 270, `stat_type4` = 36, `stat_value4` = 320, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (86342);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 6, `stat_value3` = 358, `stat_type4` = 36, `stat_value4` = 231, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (86383);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1054, `stat_type3` = 31, `stat_value3` = 369, `stat_type4` = 36, `stat_value4` = 422, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (86389);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1054, `stat_type3` = 32, `stat_value3` = 377, `stat_type4` = 6, `stat_value4` = 377, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (86513, 89834);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 36, `stat_value3` = 241, `stat_type4` = 32, `stat_value4` = 299, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (86514);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 516, `stat_type2` = 7, `stat_value2` = 590, `stat_type3` = 36, `stat_value3` = 369, `stat_type4` = 45, `stat_value4` = 424, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86521);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 32, `stat_value3` = 393, `stat_type4` = 36, `stat_value4` = 327, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (86629, 86645, 86707, 86712, 86715);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 36, `stat_value3` = 284, `stat_type4` = 6, `stat_value4` = 232, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (86630, 86648, 86687, 86692, 86698, 86703, 86704);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 32, `stat_value3` = 325, `stat_type4` = 36, `stat_value4` = 395, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (86631, 86647, 86705, 86710, 86717);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 36, `stat_value3` = 756, `stat_type4` = 45, `stat_value4` = 1152, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86632, 86646, 86706, 86711, 86716);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 720, `stat_type2` = 7, `stat_value2` = 876, `stat_type3` = 6, `stat_value3` = 298, `stat_type4` = 36, `stat_value4` = 265, `stat_type5` = 45, `stat_value5` = 1001
WHERE `entry` IN (86633, 86644, 86708);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 720, `stat_type2` = 7, `stat_value2` = 876, `stat_type3` = 32, `stat_value3` = 287, `stat_type4` = 6, `stat_value4` = 277, `stat_type5` = 45, `stat_value5` = 1002
WHERE `entry` IN (86684, 86689, 86694, 86699);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 32, `stat_value3` = 386, `stat_type4` = 36, `stat_value4` = 370, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (86685, 86690, 86696, 86701);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 36, `stat_value3` = 360, `stat_type4` = 6, `stat_value4` = 360, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (86686, 86691, 86697, 86702);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 36, `stat_value3` = 336, `stat_type4` = 6, `stat_value4` = 384, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (86688, 86693, 86695, 86700);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 36, `stat_value3` = 284, `stat_type4` = 31, `stat_value4` = 232, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (86709, 86718);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 720, `stat_type2` = 7, `stat_value2` = 876, `stat_type3` = 31, `stat_value3` = 298, `stat_type4` = 36, `stat_value4` = 265, `stat_type5` = 45, `stat_value5` = 1001
WHERE `entry` IN (86713, 86714);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 36, `stat_value3` = 360, `stat_type4` = 32, `stat_value4` = 313, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (86744);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 819, `stat_type2` = 7, `stat_value2` = 997, `stat_type3` = 6, `stat_value3` = 365, `stat_type4` = 36, `stat_value4` = 347, `stat_type5` = 45, `stat_value5` = 1139
WHERE `entry` IN (86745);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 279, `stat_type4` = 36, `stat_value4` = 279, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (86746, 96913);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 818, `stat_type2` = 7, `stat_value2` = 996, `stat_type3` = 6, `stat_value3` = 356, `stat_type4` = 36, `stat_value4` = 391, `stat_type5` = 45, `stat_value5` = 1139
WHERE `entry` IN (86747);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 650, `stat_type2` = 7, `stat_value2` = 743, `stat_type3` = 6, `stat_value3` = 209, `stat_type4` = 32, `stat_value4` = 185, `stat_type5` = 45, `stat_value5` = 534
WHERE `entry` IN (86748);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 650, `stat_type2` = 7, `stat_value2` = 743, `stat_type3` = 31, `stat_value3` = 246, `stat_type4` = 32, `stat_value4` = 218, `stat_type5` = 45, `stat_value5` = 534
WHERE `entry` IN (86754);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 285, `stat_type4` = 32, `stat_value4` = 272, `stat_type5` = 45, `stat_value5` = 742
WHERE `entry` IN (86755);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 819, `stat_type2` = 7, `stat_value2` = 997, `stat_type3` = 6, `stat_value3` = 408, `stat_type4` = 36, `stat_value4` = 340, `stat_type5` = 45, `stat_value5` = 1139
WHERE `entry` IN (86756);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 819, `stat_type2` = 7, `stat_value2` = 997, `stat_type3` = 6, `stat_value3` = 328, `stat_type4` = 36, `stat_value4` = 383, `stat_type5` = 45, `stat_value5` = 1139
WHERE `entry` IN (86757);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 819, `stat_type2` = 7, `stat_value2` = 997, `stat_type3` = 32, `stat_value3` = 381, `stat_type4` = 36, `stat_value4` = 331, `stat_type5` = 45, `stat_value5` = 1139
WHERE `entry` IN (86758);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 650, `stat_type2` = 7, `stat_value2` = 743, `stat_type3` = 36, `stat_value3` = 456, `stat_type4` = 6, `stat_value4` = 403, `stat_type5` = 45, `stat_value5` = 534
WHERE `entry` IN (86764);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 316, `stat_type4` = 32, `stat_value4` = 357, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (86765);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 220, `stat_type4` = 36, `stat_value4` = 220, `stat_type5` = 45, `stat_value5` = 742
WHERE `entry` IN (86766);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 650, `stat_type2` = 7, `stat_value2` = 743, `stat_type3` = 6, `stat_value3` = 259, `stat_type4` = 32, `stat_value4` = 229, `stat_type5` = 45, `stat_value5` = 534
WHERE `entry` IN (86767);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 712, `stat_type2` = 7, `stat_value2` = 867, `stat_type3` = 6, `stat_value3` = 285, `stat_type4` = 36, `stat_value4` = 273, `stat_type5` = 45, `stat_value5` = 991
WHERE `entry` IN (86768);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 819, `stat_type2` = 7, `stat_value2` = 997, `stat_type3` = 36, `stat_value3` = 434, `stat_type4` = 6, `stat_value4` = 314, `stat_type5` = 45, `stat_value5` = 1139
WHERE `entry` IN (86769);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 712, `stat_type2` = 7, `stat_value2` = 867, `stat_type3` = 36, `stat_value3` = 285, `stat_type4` = 32, `stat_value4` = 273, `stat_type5` = 45, `stat_value5` = 991
WHERE `entry` IN (86770);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 975, `stat_type2` = 45, `stat_value2` = 1346, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86773, 86774);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 650, `stat_type2` = 7, `stat_value2` = 743, `stat_type3` = 6, `stat_value3` = 251, `stat_type4` = 36, `stat_value4` = 213, `stat_type5` = 45, `stat_value5` = 534
WHERE `entry` IN (86783);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 36, `stat_value3` = 673, `stat_type4` = 45, `stat_value4` = 743, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86784);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 245, `stat_type4` = 32, `stat_value4` = 312, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (86785);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 207, `stat_type4` = 32, `stat_value4` = 234, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (86786);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 36, `stat_value3` = 511, `stat_type4` = 45, `stat_value4` = 743, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86787);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 819, `stat_type2` = 7, `stat_value2` = 997, `stat_type3` = 6, `stat_value3` = 380, `stat_type4` = 32, `stat_value4` = 332, `stat_type5` = 45, `stat_value5` = 1139
WHERE `entry` IN (86788);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 374, `stat_type4` = 32, `stat_value4` = 298, `stat_type5` = 45, `stat_value5` = 742
WHERE `entry` IN (86797);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 36, `stat_value3` = 557, `stat_type4` = 45, `stat_value4` = 743, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86798);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 712, `stat_type2` = 7, `stat_value2` = 867, `stat_type3` = 6, `stat_value3` = 254, `stat_type4` = 36, `stat_value4` = 303, `stat_type5` = 45, `stat_value5` = 991
WHERE `entry` IN (86800);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 712, `stat_type2` = 7, `stat_value2` = 866, `stat_type3` = 6, `stat_value3` = 297, `stat_type4` = 36, `stat_value4` = 260, `stat_type5` = 45, `stat_value5` = 990
WHERE `entry` IN (86807);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 819, `stat_type2` = 7, `stat_value2` = 997, `stat_type3` = 6, `stat_value3` = 459, `stat_type4` = 36, `stat_value4` = 288, `stat_type5` = 45, `stat_value5` = 1139
WHERE `entry` IN (86808);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 818, `stat_type2` = 7, `stat_value2` = 996, `stat_type3` = 31, `stat_value3` = 419, `stat_type4` = 36, `stat_value4` = 293, `stat_type5` = 45, `stat_value5` = 1139
WHERE `entry` IN (86809);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 650, `stat_type2` = 7, `stat_value2` = 743, `stat_type3` = 36, `stat_value3` = 237, `stat_type4` = 32, `stat_value4` = 227, `stat_type5` = 45, `stat_value5` = 534
WHERE `entry` IN (86810);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 657, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 31, `stat_value3` = 222, `stat_type4` = 32, `stat_value4` = 271, `stat_type5` = 45, `stat_value5` = 540
WHERE `entry` IN (86814);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 658, `stat_type3` = 36, `stat_value3` = 446, `stat_type4` = 45, `stat_value4` = 752, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86815);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 6, `stat_value3` = 319, `stat_type4` = 36, `stat_value4` = 401, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (86816, 86838);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 202, `stat_type4` = 32, `stat_value4` = 314, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (86817);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 6, `stat_value3` = 360, `stat_type4` = 36, `stat_value4` = 360, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (86818);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 658, `stat_type3` = 6, `stat_value3` = 242, `stat_type4` = 32, `stat_value4` = 275, `stat_type5` = 45, `stat_value5` = 752
WHERE `entry` IN (86819);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 357, `stat_type4` = 36, `stat_value4` = 324, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (86825, 86887);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 215, `stat_type4` = 36, `stat_value4` = 232, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (86826);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 657, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 36, `stat_value3` = 215, `stat_type4` = 6, `stat_value4` = 184, `stat_type5` = 45, `stat_value5` = 540
WHERE `entry` IN (86827);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 658, `stat_type3` = 31, `stat_value3` = 218, `stat_type4` = 36, `stat_value4` = 228, `stat_type5` = 45, `stat_value5` = 752
WHERE `entry` IN (86828);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 31, `stat_value3` = 188, `stat_type4` = 32, `stat_value4` = 282, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (86829);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 31, `stat_value3` = 268, `stat_type4` = 36, `stat_value4` = 413, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (86836);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 298, `stat_type4` = 32, `stat_value4` = 219, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (86837);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 36, `stat_value3` = 720, `stat_type4` = 45, `stat_value4` = 1152, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86839, 89962);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 657, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 31, `stat_value3` = 176, `stat_type4` = 32, `stat_value4` = 224, `stat_type5` = 45, `stat_value5` = 540
WHERE `entry` IN (86840);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 31, `stat_value3` = 201, `stat_type4` = 32, `stat_value4` = 246, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (86841);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 32, `stat_value3` = 246, `stat_type4` = 36, `stat_value4` = 201, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (86842);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 32, `stat_value3` = 241, `stat_type4` = 36, `stat_value4` = 205, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (86844);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 36, `stat_value3` = 446, `stat_type4` = 45, `stat_value4` = 751, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86845);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 192, `stat_type4` = 36, `stat_value4` = 254, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (86846);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 250, `stat_type4` = 36, `stat_value4` = 196, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (86850);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 657, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 6, `stat_value3` = 211, `stat_type4` = 32, `stat_value4` = 258, `stat_type5` = 45, `stat_value5` = 540
WHERE `entry` IN (86856);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 31, `stat_value3` = 262, `stat_type4` = 36, `stat_value4` = 302, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (86857);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 657, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 6, `stat_value3` = 217, `stat_type4` = 36, `stat_value4` = 276, `stat_type5` = 45, `stat_value5` = 540
WHERE `entry` IN (86858);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 36, `stat_value3` = 292, `stat_type4` = 32, `stat_value4` = 464, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (86867);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 657, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 6, `stat_value3` = 222, `stat_type4` = 36, `stat_value4` = 271, `stat_type5` = 45, `stat_value5` = 540
WHERE `entry` IN (86873);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 657, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 36, `stat_value3` = 399, `stat_type4` = 45, `stat_value4` = 540, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86874);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 223, `stat_type4` = 36, `stat_value4` = 223, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (86875);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 36, `stat_value3` = 398, `stat_type4` = 6, `stat_value4` = 322, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (86876);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 261, `stat_type4` = 36, `stat_value4` = 420, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (86877);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 658, `stat_type3` = 6, `stat_value3` = 320, `stat_type4` = 36, `stat_value4` = 361, `stat_type5` = 45, `stat_value5` = 752
WHERE `entry` IN (86878);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 329, `stat_type4` = 36, `stat_value4` = 235, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (86884);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 986, `stat_type2` = 45, `stat_value2` = 1362, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86885, 86907, 89080, 89081);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 36, `stat_value3` = 681, `stat_type4` = 45, `stat_value4` = 751, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86888);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 31, `stat_value3` = 311, `stat_type4` = 36, `stat_value4` = 409, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (86892);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 288, `stat_type4` = 36, `stat_value4` = 275, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (86895);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 31, `stat_value3` = 251, `stat_type4` = 36, `stat_value4` = 312, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (86896);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 32, `stat_value3` = 294, `stat_type4` = 36, `stat_value4` = 269, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (86897);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 306, `stat_type4` = 36, `stat_value4` = 257, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (86898);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 257, `stat_type4` = 36, `stat_value4` = 306, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (86900);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 343, `stat_type4` = 36, `stat_value4` = 221, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (86902);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 31, `stat_value3` = 352, `stat_type4` = 36, `stat_value4` = 404, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (86908);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 32, `stat_value3` = 360, `stat_type4` = 6, `stat_value4` = 360, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (86911, 89960);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 36, `stat_value3` = 230, `stat_type4` = 32, `stat_value4` = 286, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (86912);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 703, `stat_type3` = 36, `stat_value3` = 304, `stat_type4` = 6, `stat_value4` = 249, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (86928, 86933, 87105, 87114, 87119, 87130, 87140);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 886, `stat_type2` = 7, `stat_value2` = 1078, `stat_type3` = 36, `stat_value3` = 385, `stat_type4` = 6, `stat_value4` = 385, `stat_type5` = 45, `stat_value5` = 1232
WHERE `entry` IN (86929, 87106, 87115, 87131);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 886, `stat_type2` = 7, `stat_value2` = 1078, `stat_type3` = 32, `stat_value3` = 413, `stat_type4` = 36, `stat_value4` = 396, `stat_type5` = 45, `stat_value5` = 1232
WHERE `entry` IN (86930, 87107, 87116, 87132);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 886, `stat_type2` = 7, `stat_value2` = 1078, `stat_type3` = 36, `stat_value3` = 360, `stat_type4` = 6, `stat_value4` = 410, `stat_type5` = 45, `stat_value5` = 1232
WHERE `entry` IN (86931, 87104, 87117, 87129);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 770, `stat_type2` = 7, `stat_value2` = 938, `stat_type3` = 32, `stat_value3` = 301, `stat_type4` = 6, `stat_value4` = 302, `stat_type5` = 45, `stat_value5` = 1072
WHERE `entry` IN (86932, 87108, 87118, 87133);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 886, `stat_type2` = 7, `stat_value2` = 1078, `stat_type3` = 32, `stat_value3` = 350, `stat_type4` = 36, `stat_value4` = 420, `stat_type5` = 45, `stat_value5` = 1232
WHERE `entry` IN (86934, 87008, 87120, 87141, 87188);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 886, `stat_type2` = 7, `stat_value2` = 1078, `stat_type3` = 36, `stat_value3` = 809, `stat_type4` = 45, `stat_value4` = 1232, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86935, 87009, 87121, 87142, 87189);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 886, `stat_type2` = 7, `stat_value2` = 1078, `stat_type3` = 32, `stat_value3` = 419, `stat_type4` = 36, `stat_value4` = 351, `stat_type5` = 45, `stat_value5` = 1232
WHERE `entry` IN (86936, 87010, 87122, 87139, 87190);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 770, `stat_type2` = 7, `stat_value2` = 937, `stat_type3` = 6, `stat_value3` = 314, `stat_type4` = 36, `stat_value4` = 289, `stat_type5` = 45, `stat_value5` = 1071
WHERE `entry` IN (86937, 87123, 87143);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 703, `stat_type3` = 6, `stat_value3` = 259, `stat_type4` = 32, `stat_value4` = 294, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (86947);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 703, `stat_type3` = 36, `stat_value3` = 477, `stat_type4` = 45, `stat_value4` = 804, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86948);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 804, `stat_type3` = 31, `stat_value3` = 237, `stat_type4` = 32, `stat_value4` = 290, `stat_type5` = 45, `stat_value5` = 578
WHERE `entry` IN (86949);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 703, `stat_type3` = 6, `stat_value3` = 217, `stat_type4` = 32, `stat_value4` = 335, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (86950);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 886, `stat_type2` = 7, `stat_value2` = 1078, `stat_type3` = 6, `stat_value3` = 385, `stat_type4` = 36, `stat_value4` = 385, `stat_type5` = 45, `stat_value5` = 1232
WHERE `entry` IN (86951);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 886, `stat_type2` = 7, `stat_value2` = 1078, `stat_type3` = 6, `stat_value3` = 342, `stat_type4` = 36, `stat_value4` = 428, `stat_type5` = 45, `stat_value5` = 1232
WHERE `entry` IN (86952, 86972);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 704, `stat_type3` = 31, `stat_value3` = 234, `stat_type4` = 36, `stat_value4` = 244, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (86958);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 703, `stat_type3` = 6, `stat_value3` = 383, `stat_type4` = 36, `stat_value4` = 345, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (86959, 87165);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 703, `stat_type3` = 31, `stat_value3` = 201, `stat_type4` = 32, `stat_value4` = 301, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (86960);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 703, `stat_type2` = 7, `stat_value2` = 804, `stat_type3` = 36, `stat_value3` = 231, `stat_type4` = 6, `stat_value4` = 196, `stat_type5` = 45, `stat_value5` = 578
WHERE `entry` IN (86961);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 703, `stat_type3` = 6, `stat_value3` = 229, `stat_type4` = 36, `stat_value4` = 248, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (86962);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 704, `stat_type3` = 31, `stat_value3` = 290, `stat_type4` = 36, `stat_value4` = 439, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (86969);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 886, `stat_type2` = 7, `stat_value2` = 1079, `stat_type3` = 36, `stat_value3` = 770, `stat_type4` = 45, `stat_value4` = 1233, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (86970);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 703, `stat_type2` = 7, `stat_value2` = 804, `stat_type3` = 31, `stat_value3` = 188, `stat_type4` = 32, `stat_value4` = 239, `stat_type5` = 45, `stat_value5` = 578
WHERE `entry` IN (86971);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 703, `stat_type3` = 6, `stat_value3` = 317, `stat_type4` = 32, `stat_value4` = 235, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (86973);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 886, `stat_type2` = 7, `stat_value2` = 1078, `stat_type3` = 32, `stat_value3` = 385, `stat_type4` = 6, `stat_value4` = 385, `stat_type5` = 45, `stat_value5` = 1232
WHERE `entry` IN (86975, 89925);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 804, `stat_type3` = 6, `stat_value3` = 226, `stat_type4` = 32, `stat_value4` = 276, `stat_type5` = 45, `stat_value5` = 578
WHERE `entry` IN (86976);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 703, `stat_type3` = 36, `stat_value3` = 247, `stat_type4` = 32, `stat_value4` = 306, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (86977);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 703, `stat_type3` = 31, `stat_value3` = 281, `stat_type4` = 36, `stat_value4` = 322, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (86981);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 703, `stat_type2` = 7, `stat_value2` = 804, `stat_type3` = 6, `stat_value3` = 232, `stat_type4` = 36, `stat_value4` = 295, `stat_type5` = 45, `stat_value5` = 578
WHERE `entry` IN (86982);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 886, `stat_type2` = 7, `stat_value2` = 1079, `stat_type3` = 36, `stat_value3` = 315, `stat_type4` = 32, `stat_value4` = 493, `stat_type5` = 45, `stat_value5` = 1233
WHERE `entry` IN (86989);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 703, `stat_type3` = 36, `stat_value3` = 304, `stat_type4` = 31, `stat_value4` = 249, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (87007, 87187);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 770, `stat_type2` = 7, `stat_value2` = 937, `stat_type3` = 31, `stat_value3` = 314, `stat_type4` = 36, `stat_value4` = 289, `stat_type5` = 45, `stat_value5` = 1071
WHERE `entry` IN (87011, 87191);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1054, `stat_type3` = 6, `stat_value3` = 378, `stat_type4` = 36, `stat_value4` = 413, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (87017);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 688, `stat_type2` = 7, `stat_value2` = 786, `stat_type3` = 32, `stat_value3` = 221, `stat_type4` = 6, `stat_value4` = 196, `stat_type5` = 45, `stat_value5` = 565
WHERE `entry` IN (87018);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 6, `stat_value3` = 295, `stat_type4` = 36, `stat_value4` = 295, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (87019);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1055, `stat_type3` = 6, `stat_value3` = 386, `stat_type4` = 36, `stat_value4` = 368, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (87020);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 36, `stat_value3` = 382, `stat_type4` = 32, `stat_value4` = 331, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (87021);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1054, `stat_type3` = 32, `stat_value3` = 401, `stat_type4` = 36, `stat_value4` = 352, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (87027);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 688, `stat_type2` = 7, `stat_value2` = 786, `stat_type3` = 31, `stat_value3` = 260, `stat_type4` = 32, `stat_value4` = 231, `stat_type5` = 45, `stat_value5` = 565
WHERE `entry` IN (87028);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1054, `stat_type3` = 6, `stat_value3` = 345, `stat_type4` = 36, `stat_value4` = 408, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (87029);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 6, `stat_value3` = 302, `stat_type4` = 32, `stat_value4` = 288, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (87030);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1054, `stat_type3` = 6, `stat_value3` = 430, `stat_type4` = 36, `stat_value4` = 361, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (87031);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 687, `stat_type3` = 6, `stat_value3` = 336, `stat_type4` = 32, `stat_value4` = 376, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (87037);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 753, `stat_type2` = 7, `stat_value2` = 917, `stat_type3` = 36, `stat_value3` = 301, `stat_type4` = 32, `stat_value4` = 288, `stat_type5` = 45, `stat_value5` = 1048
WHERE `entry` IN (87038);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 688, `stat_type2` = 7, `stat_value2` = 786, `stat_type3` = 36, `stat_value3` = 482, `stat_type4` = 6, `stat_value4` = 427, `stat_type5` = 45, `stat_value5` = 565
WHERE `entry` IN (87039);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 688, `stat_type2` = 7, `stat_value2` = 786, `stat_type3` = 6, `stat_value3` = 273, `stat_type4` = 32, `stat_value4` = 242, `stat_type5` = 45, `stat_value5` = 565
WHERE `entry` IN (87040);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 753, `stat_type2` = 7, `stat_value2` = 917, `stat_type3` = 6, `stat_value3` = 301, `stat_type4` = 36, `stat_value4` = 288, `stat_type5` = 45, `stat_value5` = 1048
WHERE `entry` IN (87041);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1054, `stat_type3` = 36, `stat_value3` = 457, `stat_type4` = 6, `stat_value4` = 334, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (87042);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1055, `stat_type3` = 6, `stat_value3` = 398, `stat_type4` = 32, `stat_value4` = 356, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (87051);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 36, `stat_value3` = 540, `stat_type4` = 45, `stat_value4` = 786, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (87052);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 688, `stat_type2` = 7, `stat_value2` = 786, `stat_type3` = 6, `stat_value3` = 265, `stat_type4` = 36, `stat_value4` = 226, `stat_type5` = 45, `stat_value5` = 565
WHERE `entry` IN (87053);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 6, `stat_value3` = 219, `stat_type4` = 32, `stat_value4` = 247, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (87054);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 36, `stat_value3` = 712, `stat_type4` = 45, `stat_value4` = 786, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (87055);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 6, `stat_value3` = 261, `stat_type4` = 32, `stat_value4` = 329, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (87056);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 36, `stat_value3` = 589, `stat_type4` = 45, `stat_value4` = 786, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (87064);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 6, `stat_value3` = 397, `stat_type4` = 32, `stat_value4` = 315, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (87067);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 753, `stat_type2` = 7, `stat_value2` = 917, `stat_type3` = 6, `stat_value3` = 270, `stat_type4` = 36, `stat_value4` = 320, `stat_type5` = 45, `stat_value5` = 1048
WHERE `entry` IN (87068);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1055, `stat_type3` = 31, `stat_value3` = 432, `stat_type4` = 36, `stat_value4` = 321, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (87073);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 688, `stat_type2` = 7, `stat_value2` = 786, `stat_type3` = 36, `stat_value3` = 251, `stat_type4` = 32, `stat_value4` = 240, `stat_type5` = 45, `stat_value5` = 565
WHERE `entry` IN (87076);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1054, `stat_type3` = 6, `stat_value3` = 483, `stat_type4` = 36, `stat_value4` = 308, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (87077);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 753, `stat_type2` = 7, `stat_value2` = 917, `stat_type3` = 6, `stat_value3` = 314, `stat_type4` = 36, `stat_value4` = 276, `stat_type5` = 45, `stat_value5` = 1048
WHERE `entry` IN (87078);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 998, `stat_type2` = 45, `stat_value2` = 1378, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (87080, 87081, 95641, 95814, 95817);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 703, `stat_type3` = 6, `stat_value3` = 239, `stat_type4` = 36, `stat_value4` = 239, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (87149);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 703, `stat_type2` = 7, `stat_value2` = 804, `stat_type3` = 36, `stat_value3` = 427, `stat_type4` = 45, `stat_value4` = 578, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (87150, 90512);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 804, `stat_type3` = 6, `stat_value3` = 237, `stat_type4` = 36, `stat_value4` = 290, `stat_type5` = 45, `stat_value5` = 578
WHERE `entry` IN (87151);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 703, `stat_type3` = 6, `stat_value3` = 344, `stat_type4` = 36, `stat_value4` = 384, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (87153, 90514);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 704, `stat_type3` = 6, `stat_value3` = 282, `stat_type4` = 36, `stat_value4` = 447, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (87154);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 886, `stat_type2` = 7, `stat_value2` = 1078, `stat_type3` = 36, `stat_value3` = 422, `stat_type4` = 6, `stat_value4` = 349, `stat_type5` = 45, `stat_value5` = 1232
WHERE `entry` IN (87155);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 703, `stat_type3` = 6, `stat_value3` = 350, `stat_type4` = 36, `stat_value4` = 253, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (87161);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 703, `stat_type3` = 36, `stat_value3` = 728, `stat_type4` = 45, `stat_value4` = 804, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (87162);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 1055, `stat_type2` = 45, `stat_value2` = 1457, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (87163, 87175);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 886, `stat_type2` = 7, `stat_value2` = 1078, `stat_type3` = 31, `stat_value3` = 334, `stat_type4` = 36, `stat_value4` = 436, `stat_type5` = 45, `stat_value5` = 1232
WHERE `entry` IN (87169);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 886, `stat_type2` = 7, `stat_value2` = 1078, `stat_type3` = 31, `stat_value3` = 378, `stat_type4` = 36, `stat_value4` = 431, `stat_type5` = 45, `stat_value5` = 1232
WHERE `entry` IN (87174);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 703, `stat_type3` = 31, `stat_value3` = 269, `stat_type4` = 36, `stat_value4` = 334, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (87177);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 703, `stat_type3` = 6, `stat_value3` = 308, `stat_type4` = 36, `stat_value4` = 295, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (87178);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 703, `stat_type3` = 32, `stat_value3` = 314, `stat_type4` = 36, `stat_value4` = 289, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (87179);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 703, `stat_type3` = 6, `stat_value3` = 327, `stat_type4` = 36, `stat_value4` = 275, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (87181);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 703, `stat_type3` = 6, `stat_value3` = 275, `stat_type4` = 36, `stat_value4` = 327, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (87183);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 703, `stat_type3` = 6, `stat_value3` = 366, `stat_type4` = 36, `stat_value4` = 237, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (87184);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 558, `stat_type3` = 32, `stat_value3` = 246, `stat_type4` = 6, `stat_value4` = 193, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (87364);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 36, `stat_value3` = 255, `stat_type4` = 6, `stat_value4` = 184, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (87365);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 36, `stat_value3` = 361, `stat_type4` = 32, `stat_value4` = 251, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (87382);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 324, `stat_type2` = 7, `stat_value2` = 395, `stat_type3` = 36, `stat_value3` = 155, `stat_type4` = 32, `stat_value4` = 155, `stat_type5` = 45, `stat_value5` = 451
WHERE `entry` IN (87447);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 6, `stat_value3` = 282, `stat_type4` = 36, `stat_value4` = 330, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (87451);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 703, `stat_type2` = 7, `stat_value2` = 856, `stat_type3` = 6, `stat_value3` = 322, `stat_type4` = 36, `stat_value4` = 289, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (87454);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 638, `stat_type3` = 6, `stat_value3` = 384, `stat_type4` = 36, `stat_value4` = 354, `stat_type5` = 45, `stat_value5` = 459
WHERE `entry` IN (87487);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 650, `stat_type2` = 7, `stat_value2` = 743, `stat_type3` = 36, `stat_value3` = 488, `stat_type4` = 45, `stat_value4` = 534, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (87550);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 497, `stat_type2` = 7, `stat_value2` = 605, `stat_type3` = 32, `stat_value3` = 236, `stat_type4` = 36, `stat_value4` = 218, `stat_type5` = 45, `stat_value5` = 692
WHERE `entry` IN (87586);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 497, `stat_type2` = 7, `stat_value2` = 605, `stat_type3` = 36, `stat_value3` = 186, `stat_type4` = 32, `stat_value4` = 268, `stat_type5` = 45, `stat_value5` = 692
WHERE `entry` IN (87587);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 497, `stat_type2` = 7, `stat_value2` = 605, `stat_type3` = 32, `stat_value3` = 268, `stat_type4` = 36, `stat_value4` = 186, `stat_type5` = 45, `stat_value5` = 692
WHERE `entry` IN (87588);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 497, `stat_type2` = 7, `stat_value2` = 605, `stat_type3` = 36, `stat_value3` = 191, `stat_type4` = 32, `stat_value4` = 263, `stat_type5` = 45, `stat_value5` = 692
WHERE `entry` IN (87589);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 497, `stat_type2` = 7, `stat_value2` = 605, `stat_type3` = 31, `stat_value3` = 232, `stat_type4` = 36, `stat_value4` = 222, `stat_type5` = 45, `stat_value5` = 692
WHERE `entry` IN (87590);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 348, `stat_type2` = 7, `stat_value2` = 423, `stat_type3` = 32, `stat_value3` = 133, `stat_type4` = 36, `stat_value4` = 200, `stat_type5` = 45, `stat_value5` = 484
WHERE `entry` IN (87597);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 348, `stat_type2` = 7, `stat_value2` = 424, `stat_type3` = 36, `stat_value3` = 146, `stat_type4` = 32, `stat_value4` = 186, `stat_type5` = 45, `stat_value5` = 484
WHERE `entry` IN (87598);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 348, `stat_type2` = 7, `stat_value2` = 423, `stat_type3` = 36, `stat_value3` = 176, `stat_type4` = 32, `stat_value4` = 156, `stat_type5` = 45, `stat_value5` = 484
WHERE `entry` IN (87599);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 348, `stat_type2` = 7, `stat_value2` = 423, `stat_type3` = 36, `stat_value3` = 170, `stat_type4` = 32, `stat_value4` = 163, `stat_type5` = 45, `stat_value5` = 484
WHERE `entry` IN (87600);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 348, `stat_type2` = 7, `stat_value2` = 423, `stat_type3` = 36, `stat_value3` = 190, `stat_type4` = 32, `stat_value4` = 143, `stat_type5` = 45, `stat_value5` = 484
WHERE `entry` IN (87601);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 549, `stat_type2` = 7, `stat_value2` = 669, `stat_type3` = 36, `stat_value3` = 282, `stat_type4` = 32, `stat_value4` = 196, `stat_type5` = 45, `stat_value5` = 764
WHERE `entry` IN (87606);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 549, `stat_type2` = 7, `stat_value2` = 668, `stat_type3` = 36, `stat_value3` = 253, `stat_type4` = 32, `stat_value4` = 224, `stat_type5` = 45, `stat_value5` = 764
WHERE `entry` IN (87607);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 549, `stat_type2` = 7, `stat_value2` = 669, `stat_type3` = 32, `stat_value3` = 243, `stat_type4` = 36, `stat_value4` = 234, `stat_type5` = 45, `stat_value5` = 764
WHERE `entry` IN (87608);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 380, `stat_type2` = 7, `stat_value2` = 462, `stat_type3` = 32, `stat_value3` = 157, `stat_type4` = 36, `stat_value4` = 157, `stat_type5` = 45, `stat_value5` = 528
WHERE `entry` IN (87615);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 380, `stat_type2` = 7, `stat_value2` = 462, `stat_type3` = 6, `stat_value3` = 169, `stat_type4` = 32, `stat_value4` = 144, `stat_type5` = 45, `stat_value5` = 528
WHERE `entry` IN (87616);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 380, `stat_type2` = 7, `stat_value2` = 462, `stat_type3` = 6, `stat_value3` = 157, `stat_type4` = 36, `stat_value4` = 157, `stat_type5` = 45, `stat_value5` = 528
WHERE `entry` IN (87617);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 380, `stat_type2` = 7, `stat_value2` = 462, `stat_type3` = 6, `stat_value3` = 138, `stat_type4` = 36, `stat_value4` = 175, `stat_type5` = 45, `stat_value5` = 528
WHERE `entry` IN (87618);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 380, `stat_type2` = 7, `stat_value2` = 462, `stat_type3` = 32, `stat_value3` = 188, `stat_type4` = 36, `stat_value4` = 125, `stat_type5` = 45, `stat_value5` = 528
WHERE `entry` IN (87619);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 489, `stat_type2` = 7, `stat_value2` = 558, `stat_type3` = 32, `stat_value3` = 161, `stat_type4` = 36, `stat_value4` = 188, `stat_type5` = 45, `stat_value5` = 401
WHERE `entry` IN (87624);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 489, `stat_type2` = 7, `stat_value2` = 558, `stat_type3` = 36, `stat_value3` = 154, `stat_type4` = 32, `stat_value4` = 195, `stat_type5` = 45, `stat_value5` = 401
WHERE `entry` IN (87625);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 650, `stat_type2` = 7, `stat_value2` = 791, `stat_type3` = 36, `stat_value3` = 249, `stat_type4` = 6, `stat_value4` = 317, `stat_type5` = 45, `stat_value5` = 904
WHERE `entry` IN (87629);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 650, `stat_type2` = 7, `stat_value2` = 791, `stat_type3` = 36, `stat_value3` = 334, `stat_type4` = 32, `stat_value4` = 232, `stat_type5` = 45, `stat_value5` = 904
WHERE `entry` IN (87630);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 650, `stat_type2` = 7, `stat_value2` = 791, `stat_type3` = 36, `stat_value3` = 565, `stat_type4` = 45, `stat_value4` = 904, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (87631, 87634);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 650, `stat_type2` = 7, `stat_value2` = 791, `stat_type3` = 31, `stat_value3` = 243, `stat_type4` = 36, `stat_value4` = 322, `stat_type5` = 45, `stat_value5` = 904
WHERE `entry` IN (87635);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 549, `stat_type2` = 7, `stat_value2` = 627, `stat_type3` = 6, `stat_value3` = 157, `stat_type4` = 32, `stat_value4` = 176, `stat_type5` = 45, `stat_value5` = 451
WHERE `entry` IN (87638);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 549, `stat_type2` = 7, `stat_value2` = 627, `stat_type3` = 31, `stat_value3` = 157, `stat_type4` = 32, `stat_value4` = 176, `stat_type5` = 45, `stat_value5` = 451
WHERE `entry` IN (87639);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 399, `stat_type2` = 7, `stat_value2` = 486, `stat_type3` = 6, `stat_value3` = 226, `stat_type4` = 36, `stat_value4` = 276, `stat_type5` = 45, `stat_value5` = 555
WHERE `entry` IN (87695);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 442, `stat_type2` = 7, `stat_value2` = 538, `stat_type3` = 36, `stat_value3` = 384, `stat_type4` = 45, `stat_value4` = 614, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (88012);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 442, `stat_type2` = 7, `stat_value2` = 538, `stat_type3` = 6, `stat_value3` = 223, `stat_type4` = 32, `stat_value4` = 161, `stat_type5` = 45, `stat_value5` = 614
WHERE `entry` IN (88014);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 442, `stat_type2` = 7, `stat_value2` = 538, `stat_type3` = 6, `stat_value3` = 219, `stat_type4` = 36, `stat_value4` = 165, `stat_type5` = 45, `stat_value5` = 615
WHERE `entry` IN (88015);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 396, `stat_type2` = 7, `stat_value2` = 482, `stat_type3` = 31, `stat_value3` = 174, `stat_type4` = 36, `stat_value4` = 136, `stat_type5` = 45, `stat_value5` = 550
WHERE `entry` IN (88023);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 396, `stat_type2` = 7, `stat_value2` = 482, `stat_type3` = 6, `stat_value3` = 167, `stat_type4` = 36, `stat_value4` = 142, `stat_type5` = 45, `stat_value5` = 550
WHERE `entry` IN (88025);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 396, `stat_type2` = 7, `stat_value2` = 482, `stat_type3` = 6, `stat_value3` = 164, `stat_type4` = 36, `stat_value4` = 145, `stat_type5` = 45, `stat_value5` = 550
WHERE `entry` IN (88026);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 455, `stat_type2` = 7, `stat_value2` = 554, `stat_type3` = 6, `stat_value3` = 225, `stat_type4` = 36, `stat_value4` = 170, `stat_type5` = 45, `stat_value5` = 633
WHERE `entry` IN (88032);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 455, `stat_type2` = 7, `stat_value2` = 554, `stat_type3` = 6, `stat_value3` = 222, `stat_type4` = 36, `stat_value4` = 174, `stat_type5` = 45, `stat_value5` = 633
WHERE `entry` IN (88033);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 455, `stat_type2` = 7, `stat_value2` = 554, `stat_type3` = 6, `stat_value3` = 217, `stat_type4` = 32, `stat_value4` = 178, `stat_type5` = 45, `stat_value5` = 633
WHERE `entry` IN (88034);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 306, `stat_type2` = 7, `stat_value2` = 372, `stat_type3` = 36, `stat_value3` = 385, `stat_type4` = 45, `stat_value4` = 425, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (88039);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 305, `stat_type2` = 7, `stat_value2` = 372, `stat_type3` = 6, `stat_value3` = 223, `stat_type4` = 36, `stat_value4` = 162, `stat_type5` = 45, `stat_value5` = 425
WHERE `entry` IN (88041);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 305, `stat_type2` = 7, `stat_value2` = 372, `stat_type3` = 6, `stat_value3` = 201, `stat_type4` = 36, `stat_value4` = 185, `stat_type5` = 45, `stat_value5` = 425
WHERE `entry` IN (88042);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 297, `stat_type2` = 7, `stat_value2` = 361, `stat_type3` = 36, `stat_value3` = 127, `stat_type4` = 32, `stat_value4` = 183, `stat_type5` = 45, `stat_value5` = 413
WHERE `entry` IN (88048);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 296, `stat_type2` = 7, `stat_value2` = 361, `stat_type3` = 6, `stat_value3` = 167, `stat_type4` = 36, `stat_value4` = 142, `stat_type5` = 45, `stat_value5` = 412
WHERE `entry` IN (88050);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 296, `stat_type2` = 7, `stat_value2` = 361, `stat_type3` = 6, `stat_value3` = 167, `stat_type4` = 32, `stat_value4` = 142, `stat_type5` = 45, `stat_value5` = 412
WHERE `entry` IN (88051);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 297, `stat_type2` = 7, `stat_value2` = 361, `stat_type3` = 31, `stat_value3` = 139, `stat_type4` = 36, `stat_value4` = 145, `stat_type5` = 45, `stat_value5` = 413
WHERE `entry` IN (88057);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 297, `stat_type2` = 7, `stat_value2` = 361, `stat_type3` = 6, `stat_value3` = 148, `stat_type4` = 36, `stat_value4` = 136, `stat_type5` = 45, `stat_value5` = 413
WHERE `entry` IN (88059);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 297, `stat_type2` = 7, `stat_value2` = 361, `stat_type3` = 6, `stat_value3` = 150, `stat_type4` = 36, `stat_value4` = 134, `stat_type5` = 45, `stat_value5` = 413
WHERE `entry` IN (88060);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 324, `stat_type2` = 7, `stat_value2` = 394, `stat_type3` = 36, `stat_value3` = 267, `stat_type4` = 45, `stat_value4` = 450, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (88066);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 324, `stat_type2` = 7, `stat_value2` = 394, `stat_type3` = 6, `stat_value3` = 139, `stat_type4` = 32, `stat_value4` = 128, `stat_type5` = 45, `stat_value5` = 450
WHERE `entry` IN (88068);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 324, `stat_type2` = 7, `stat_value2` = 394, `stat_type3` = 6, `stat_value3` = 142, `stat_type4` = 36, `stat_value4` = 126, `stat_type5` = 45, `stat_value5` = 450
WHERE `entry` IN (88069);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 496, `stat_type2` = 7, `stat_value2` = 604, `stat_type3` = 31, `stat_value3` = 211, `stat_type4` = 36, `stat_value4` = 220, `stat_type5` = 45, `stat_value5` = 690
WHERE `entry` IN (88075);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 496, `stat_type2` = 7, `stat_value2` = 604, `stat_type3` = 6, `stat_value3` = 246, `stat_type4` = 36, `stat_value4` = 185, `stat_type5` = 45, `stat_value5` = 690
WHERE `entry` IN (88077);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 496, `stat_type2` = 7, `stat_value2` = 604, `stat_type3` = 6, `stat_value3` = 242, `stat_type4` = 32, `stat_value4` = 189, `stat_type5` = 45, `stat_value5` = 690
WHERE `entry` IN (88078);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 496, `stat_type2` = 7, `stat_value2` = 604, `stat_type3` = 6, `stat_value3` = 233, `stat_type4` = 32, `stat_value4` = 198, `stat_type5` = 45, `stat_value5` = 690
WHERE `entry` IN (88084);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 496, `stat_type2` = 7, `stat_value2` = 604, `stat_type3` = 6, `stat_value3` = 228, `stat_type4` = 36, `stat_value4` = 203, `stat_type5` = 45, `stat_value5` = 690
WHERE `entry` IN (88085);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 496, `stat_type2` = 7, `stat_value2` = 604, `stat_type3` = 6, `stat_value3` = 224, `stat_type4` = 36, `stat_value4` = 207, `stat_type5` = 45, `stat_value5` = 691
WHERE `entry` IN (88086);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 444, `stat_type2` = 7, `stat_value2` = 540, `stat_type3` = 31, `stat_value3` = 184, `stat_type4` = 36, `stat_value4` = 163, `stat_type5` = 45, `stat_value5` = 617
WHERE `entry` IN (88091);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 444, `stat_type2` = 7, `stat_value2` = 540, `stat_type3` = 6, `stat_value3` = 160, `stat_type4` = 36, `stat_value4` = 188, `stat_type5` = 45, `stat_value5` = 618
WHERE `entry` IN (88093);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 444, `stat_type2` = 7, `stat_value2` = 540, `stat_type3` = 6, `stat_value3` = 163, `stat_type4` = 36, `stat_value4` = 184, `stat_type5` = 45, `stat_value5` = 617
WHERE `entry` IN (88094);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 525, `stat_type2` = 7, `stat_value2` = 639, `stat_type3` = 6, `stat_value3` = 215, `stat_type4` = 36, `stat_value4` = 264, `stat_type5` = 45, `stat_value5` = 730
WHERE `entry` IN (88102);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 525, `stat_type2` = 7, `stat_value2` = 639, `stat_type3` = 6, `stat_value3` = 225, `stat_type4` = 36, `stat_value4` = 254, `stat_type5` = 45, `stat_value5` = 730
WHERE `entry` IN (88103);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 31, `stat_value3` = 182, `stat_type4` = 36, `stat_value4` = 175, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (88109);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 417, `stat_type3` = 6, `stat_value3` = 164, `stat_type4` = 32, `stat_value4` = 193, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (88111);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 342, `stat_type2` = 7, `stat_value2` = 416, `stat_type3` = 6, `stat_value3` = 146, `stat_type4` = 36, `stat_value4` = 210, `stat_type5` = 45, `stat_value5` = 476
WHERE `entry` IN (88112);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 352, `stat_type2` = 7, `stat_value2` = 428, `stat_type3` = 31, `stat_value3` = 190, `stat_type4` = 36, `stat_value4` = 253, `stat_type5` = 45, `stat_value5` = 489
WHERE `entry` IN (88118);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 352, `stat_type2` = 7, `stat_value2` = 428, `stat_type3` = 36, `stat_value3` = 195, `stat_type4` = 32, `stat_value4` = 249, `stat_type5` = 45, `stat_value5` = 489
WHERE `entry` IN (88120);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 352, `stat_type2` = 7, `stat_value2` = 428, `stat_type3` = 36, `stat_value3` = 443, `stat_type4` = 45, `stat_value4` = 489, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (88121);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 365, `stat_type2` = 7, `stat_value2` = 444, `stat_type3` = 36, `stat_value3` = 153, `stat_type4` = 6, `stat_value4` = 195, `stat_type5` = 45, `stat_value5` = 508
WHERE `entry` IN (88129);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 365, `stat_type2` = 7, `stat_value2` = 444, `stat_type3` = 36, `stat_value3` = 147, `stat_type4` = 32, `stat_value4` = 202, `stat_type5` = 45, `stat_value5` = 507
WHERE `entry` IN (88130);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 365, `stat_type2` = 7, `stat_value2` = 444, `stat_type3` = 36, `stat_value3` = 349, `stat_type4` = 45, `stat_value4` = 507, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (88131);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 352, `stat_type2` = 7, `stat_value2` = 428, `stat_type3` = 36, `stat_value3` = 291, `stat_type4` = 45, `stat_value4` = 489, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (88138);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 352, `stat_type2` = 7, `stat_value2` = 428, `stat_type3` = 36, `stat_value3` = 133, `stat_type4` = 6, `stat_value4` = 157, `stat_type5` = 45, `stat_value5` = 489
WHERE `entry` IN (88139);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 352, `stat_type2` = 7, `stat_value2` = 428, `stat_type3` = 32, `stat_value3` = 133, `stat_type4` = 36, `stat_value4` = 157, `stat_type5` = 45, `stat_value5` = 489
WHERE `entry` IN (88140);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 279, `stat_type2` = 7, `stat_value2` = 340, `stat_type3` = 31, `stat_value3` = 120, `stat_type4` = 36, `stat_value4` = 110, `stat_type5` = 45, `stat_value5` = 389
WHERE `entry` IN (88694);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 279, `stat_type2` = 7, `stat_value2` = 340, `stat_type3` = 6, `stat_value3` = 139, `stat_type4` = 32, `stat_value4` = 92, `stat_type5` = 45, `stat_value5` = 389
WHERE `entry` IN (88696);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 279, `stat_type2` = 7, `stat_value2` = 340, `stat_type3` = 6, `stat_value3` = 139, `stat_type4` = 36, `stat_value4` = 92, `stat_type5` = 45, `stat_value5` = 389
WHERE `entry` IN (88697);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 326, `stat_type2` = 7, `stat_value2` = 373, `stat_type3` = 31, `stat_value3` = 95, `stat_type4` = 36, `stat_value4` = 103, `stat_type5` = 45, `stat_value5` = 268
WHERE `entry` IN (88702);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 326, `stat_type2` = 7, `stat_value2` = 373, `stat_type3` = 6, `stat_value3` = 97, `stat_type4` = 36, `stat_value4` = 101, `stat_type5` = 45, `stat_value5` = 268
WHERE `entry` IN (88703);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 326, `stat_type2` = 7, `stat_value2` = 373, `stat_type3` = 31, `stat_value3` = 128, `stat_type4` = 32, `stat_value4` = 117, `stat_type5` = 45, `stat_value5` = 268
WHERE `entry` IN (88707);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 327, `stat_type2` = 7, `stat_value2` = 373, `stat_type3` = 6, `stat_value3` = 113, `stat_type4` = 36, `stat_value4` = 132, `stat_type5` = 45, `stat_value5` = 268
WHERE `entry` IN (88708);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 232, `stat_type4` = 36, `stat_value4` = 284, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (88741);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 31, `stat_value3` = 263, `stat_type4` = 32, `stat_value4` = 253, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (88742);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 36, `stat_value3` = 517, `stat_type4` = 45, `stat_value4` = 751, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (88743, 88748);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 658, `stat_type3` = 6, `stat_value3` = 290, `stat_type4` = 36, `stat_value4` = 227, `stat_type5` = 45, `stat_value5` = 752
WHERE `entry` IN (88749);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 658, `stat_type3` = 6, `stat_value3` = 382, `stat_type4` = 36, `stat_value4` = 299, `stat_type5` = 45, `stat_value5` = 752
WHERE `entry` IN (88865);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 313, `stat_type4` = 32, `stat_value4` = 367, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (88867);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 32, `stat_value3` = 354, `stat_type4` = 36, `stat_value4` = 327, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (88876);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 658, `stat_type3` = 6, `stat_value3` = 341, `stat_type4` = 36, `stat_value4` = 341, `stat_type5` = 45, `stat_value5` = 752
WHERE `entry` IN (88877);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 31, `stat_value3` = 334, `stat_type4` = 32, `stat_value4` = 347, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (88878);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 658, `stat_type3` = 32, `stat_value3` = 250, `stat_type4` = 36, `stat_value4` = 196, `stat_type5` = 45, `stat_value5` = 752
WHERE `entry` IN (88881);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 32, `stat_value3` = 259, `stat_type4` = 36, `stat_value4` = 187, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (88883);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 36, `stat_value3` = 245, `stat_type4` = 32, `stat_value4` = 200, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (88885);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 241, `stat_type4` = 32, `stat_value4` = 205, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (88892);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 31, `stat_value3` = 214, `stat_type4` = 36, `stat_value4` = 232, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (88893);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 36, `stat_value3` = 563, `stat_type4` = 45, `stat_value4` = 751, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (89057);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 36, `stat_value3` = 564, `stat_type4` = 45, `stat_value4` = 751, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (89059);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 294, `stat_type4` = 32, `stat_value4` = 270, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (89061);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 31, `stat_value3` = 318, `stat_type4` = 32, `stat_value4` = 245, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (89062);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 318, `stat_type4` = 36, `stat_value4` = 245, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (89063);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 657, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 6, `stat_value3` = 221, `stat_type4` = 36, `stat_value4` = 249, `stat_type5` = 45, `stat_value5` = 540
WHERE `entry` IN (89067);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 658, `stat_type2` = 7, `stat_value2` = 752, `stat_type3` = 31, `stat_value3` = 263, `stat_type4` = 36, `stat_value4` = 206, `stat_type5` = 45, `stat_value5` = 540
WHERE `entry` IN (89068);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 658, `stat_type2` = 7, `stat_value2` = 752, `stat_type3` = 31, `stat_value3` = 200, `stat_type4` = 36, `stat_value4` = 200, `stat_type5` = 45, `stat_value5` = 540
WHERE `entry` IN (89077);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 657, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 36, `stat_value3` = 159, `stat_type4` = 6, `stat_value4` = 240, `stat_type5` = 45, `stat_value5` = 540
WHERE `entry` IN (89078);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 6, `stat_value3` = 354, `stat_type4` = 32, `stat_value4` = 402, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (89087);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 31, `stat_value3` = 354, `stat_type4` = 32, `stat_value4` = 402, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (89088);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 6, `stat_value3` = 386, `stat_type4` = 36, `stat_value4` = 370, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (89089, 89094);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 32, `stat_value3` = 378, `stat_type4` = 6, `stat_value4` = 378, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (89091);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 32, `stat_value3` = 328, `stat_type4` = 6, `stat_value4` = 392, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (89096);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 6, `stat_value3` = 394, `stat_type4` = 32, `stat_value4` = 326, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (89296);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 6, `stat_value3` = 288, `stat_type4` = 32, `stat_value4` = 432, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (89308);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 31, `stat_value3` = 349, `stat_type4` = 32, `stat_value4` = 371, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (89337);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 6, `stat_value3` = 417, `stat_type4` = 36, `stat_value4` = 303, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (89338);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 216, `stat_type4` = 36, `stat_value4` = 264, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (89424);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 6, `stat_value3` = 221, `stat_type4` = 36, `stat_value4` = 270, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (89425);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 209, `stat_type4` = 36, `stat_value4` = 255, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (89426);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 639, `stat_type3` = 31, `stat_value3` = 176, `stat_type4` = 36, `stat_value4` = 243, `stat_type5` = 45, `stat_value5` = 459
WHERE `entry` IN (89523);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 558, `stat_type2` = 7, `stat_value2` = 638, `stat_type3` = 6, `stat_value3` = 209, `stat_type4` = 36, `stat_value4` = 209, `stat_type5` = 45, `stat_value5` = 459
WHERE `entry` IN (89524);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 638, `stat_type3` = 36, `stat_value3` = 190, `stat_type4` = 31, `stat_value4` = 149, `stat_type5` = 45, `stat_value5` = 459
WHERE `entry` IN (89533);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 638, `stat_type3` = 6, `stat_value3` = 149, `stat_type4` = 36, `stat_value4` = 190, `stat_type5` = 45, `stat_value5` = 459
WHERE `entry` IN (89534);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 558, `stat_type3` = 32, `stat_value3` = 197, `stat_type4` = 36, `stat_value4` = 182, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (89644);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 6, `stat_value3` = 216, `stat_type4` = 32, `stat_value4` = 163, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (89646);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 6, `stat_value3` = 206, `stat_type4` = 36, `stat_value4` = 233, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (89650);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 36, `stat_value3` = 193, `stat_type4` = 31, `stat_value4` = 246, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (89651);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 6, `stat_value3` = 211, `stat_type4` = 36, `stat_value4` = 228, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (89652);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 32, `stat_value3` = 264, `stat_type4` = 36, `stat_value4` = 175, `stat_type5` = 45, `stat_value5` = 639
WHERE `entry` IN (89654);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 459, `stat_type2` = 7, `stat_value2` = 559, `stat_type3` = 6, `stat_value3` = 198, `stat_type4` = 32, `stat_value4` = 241, `stat_type5` = 45, `stat_value5` = 638
WHERE `entry` IN (89656);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 6, `stat_value3` = 263, `stat_type4` = 36, `stat_value4` = 379, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (89658);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 703, `stat_type2` = 7, `stat_value2` = 856, `stat_type3` = 32, `stat_value3` = 347, `stat_type4` = 31, `stat_value4` = 295, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (89659);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 32, `stat_value3` = 353, `stat_type4` = 36, `stat_value4` = 289, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (89660);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 703, `stat_type2` = 7, `stat_value2` = 856, `stat_type3` = 32, `stat_value3` = 302, `stat_type4` = 36, `stat_value4` = 340, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (89662);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 6, `stat_value3` = 361, `stat_type4` = 36, `stat_value4` = 251, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (89666);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 6, `stat_value3` = 318, `stat_type4` = 36, `stat_value4` = 294, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (89668);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 32, `stat_value3` = 355, `stat_type4` = 36, `stat_value4` = 257, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (89670);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 36, `stat_value3` = 612, `stat_type4` = 45, `stat_value4` = 979, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (89672);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 31, `stat_value3` = 306, `stat_type4` = 36, `stat_value4` = 306, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (89673);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 31, `stat_value3` = 226, `stat_type4` = 36, `stat_value4` = 351, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (89767);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 32, `stat_value3` = 299, `stat_type4` = 36, `stat_value4` = 230, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (89768);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 673, `stat_type2` = 7, `stat_value2` = 769, `stat_type3` = 6, `stat_value3` = 227, `stat_type4` = 36, `stat_value4` = 278, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (89803);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 673, `stat_type2` = 7, `stat_value2` = 769, `stat_type3` = 36, `stat_value3` = 208, `stat_type4` = 32, `stat_value4` = 200, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (89819);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 32, `stat_value3` = 371, `stat_type4` = 6, `stat_value4` = 366, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (89821);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 319, `stat_type4` = 32, `stat_value4` = 257, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (89822);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 306, `stat_type4` = 32, `stat_value4` = 222, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (89825);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 6, `stat_value3` = 381, `stat_type4` = 36, `stat_value4` = 331, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (89829);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1054, `stat_type3` = 32, `stat_value3` = 363, `stat_type4` = 36, `stat_value4` = 390, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (89831);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 753, `stat_type2` = 7, `stat_value2` = 917, `stat_type3` = 6, `stat_value3` = 288, `stat_type4` = 36, `stat_value4` = 301, `stat_type5` = 45, `stat_value5` = 1048
WHERE `entry` IN (89833);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 753, `stat_type2` = 7, `stat_value2` = 917, `stat_type3` = 31, `stat_value3` = 299, `stat_type4` = 36, `stat_value4` = 291, `stat_type5` = 45, `stat_value5` = 1048
WHERE `entry` IN (89883);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1054, `stat_type3` = 6, `stat_value3` = 422, `stat_type4` = 32, `stat_value4` = 369, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (89884);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1054, `stat_type3` = 36, `stat_value3` = 318, `stat_type4` = 6, `stat_value4` = 435, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (89887);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 704, `stat_type3` = 6, `stat_value3` = 391, `stat_type4` = 36, `stat_value4` = 338, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (89918);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 886, `stat_type2` = 7, `stat_value2` = 1079, `stat_type3` = 32, `stat_value3` = 370, `stat_type4` = 36, `stat_value4` = 400, `stat_type5` = 45, `stat_value5` = 1233
WHERE `entry` IN (89922);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 770, `stat_type2` = 7, `stat_value2` = 938, `stat_type3` = 6, `stat_value3` = 295, `stat_type4` = 36, `stat_value4` = 308, `stat_type5` = 45, `stat_value5` = 1072
WHERE `entry` IN (89924);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 886, `stat_type2` = 7, `stat_value2` = 1078, `stat_type3` = 36, `stat_value3` = 770, `stat_type4` = 45, `stat_value4` = 1232, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (89927);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 31, `stat_value3` = 232, `stat_type4` = 36, `stat_value4` = 358, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (89930);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 32, `stat_value3` = 305, `stat_type4` = 36, `stat_value4` = 236, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (89931);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 688, `stat_type2` = 7, `stat_value2` = 786, `stat_type3` = 36, `stat_value3` = 213, `stat_type4` = 32, `stat_value4` = 204, `stat_type5` = 45, `stat_value5` = 565
WHERE `entry` IN (89936);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 6, `stat_value3` = 326, `stat_type4` = 32, `stat_value4` = 263, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (89938);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1054, `stat_type3` = 32, `stat_value3` = 378, `stat_type4` = 6, `stat_value4` = 375, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (89939);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 6, `stat_value3` = 313, `stat_type4` = 32, `stat_value4` = 227, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (89942);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 771, `stat_type2` = 7, `stat_value2` = 938, `stat_type3` = 31, `stat_value3` = 305, `stat_type4` = 36, `stat_value4` = 298, `stat_type5` = 45, `stat_value5` = 1072
WHERE `entry` IN (89947);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 886, `stat_type2` = 7, `stat_value2` = 1078, `stat_type3` = 6, `stat_value3` = 431, `stat_type4` = 32, `stat_value4` = 378, `stat_type5` = 45, `stat_value5` = 1232
WHERE `entry` IN (89948);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 886, `stat_type2` = 7, `stat_value2` = 1078, `stat_type3` = 36, `stat_value3` = 326, `stat_type4` = 6, `stat_value4` = 444, `stat_type5` = 45, `stat_value5` = 1232
WHERE `entry` IN (89949);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 364, `stat_type4` = 36, `stat_value4` = 316, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (89953);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 32, `stat_value3` = 349, `stat_type4` = 36, `stat_value4` = 372, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (89957);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 720, `stat_type2` = 7, `stat_value2` = 876, `stat_type3` = 6, `stat_value3` = 276, `stat_type4` = 36, `stat_value4` = 288, `stat_type5` = 45, `stat_value5` = 1002
WHERE `entry` IN (89959);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 31, `stat_value3` = 218, `stat_type4` = 36, `stat_value4` = 340, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (89965);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 32, `stat_value3` = 289, `stat_type4` = 36, `stat_value4` = 222, `stat_type5` = 45, `stat_value5` = 742
WHERE `entry` IN (89966);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 650, `stat_type2` = 7, `stat_value2` = 743, `stat_type3` = 6, `stat_value3` = 219, `stat_type4` = 36, `stat_value4` = 268, `stat_type5` = 45, `stat_value5` = 534
WHERE `entry` IN (89968);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 650, `stat_type2` = 7, `stat_value2` = 743, `stat_type3` = 36, `stat_value3` = 201, `stat_type4` = 32, `stat_value4` = 193, `stat_type5` = 45, `stat_value5` = 534
WHERE `entry` IN (89971);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 309, `stat_type4` = 32, `stat_value4` = 248, `stat_type5` = 45, `stat_value5` = 742
WHERE `entry` IN (89973);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 818, `stat_type2` = 7, `stat_value2` = 996, `stat_type3` = 32, `stat_value3` = 360, `stat_type4` = 6, `stat_value4` = 352, `stat_type5` = 45, `stat_value5` = 1139
WHERE `entry` IN (89974);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 296, `stat_type4` = 32, `stat_value4` = 214, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (89977);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 720, `stat_type2` = 7, `stat_value2` = 876, `stat_type3` = 31, `stat_value3` = 286, `stat_type4` = 36, `stat_value4` = 277, `stat_type5` = 45, `stat_value5` = 1002
WHERE `entry` IN (89982);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 6, `stat_value3` = 404, `stat_type4` = 32, `stat_value4` = 352, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (89983);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 36, `stat_value3` = 303, `stat_type4` = 6, `stat_value4` = 417, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (89984);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 365, `stat_type2` = 7, `stat_value2` = 444, `stat_type3` = 6, `stat_value3` = 159, `stat_type4` = 32, `stat_value4` = 159, `stat_type5` = 45, `stat_value5` = 508
WHERE `entry` IN (90104);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 365, `stat_type2` = 7, `stat_value2` = 444, `stat_type3` = 36, `stat_value3` = 317, `stat_type4` = 45, `stat_value4` = 507, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (90105);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 399, `stat_type2` = 7, `stat_value2` = 485, `stat_type3` = 6, `stat_value3` = 139, `stat_type4` = 36, `stat_value4` = 208, `stat_type5` = 45, `stat_value5` = 555
WHERE `entry` IN (90286, 90343);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 399, `stat_type2` = 7, `stat_value2` = 485, `stat_type3` = 6, `stat_value3` = 155, `stat_type4` = 32, `stat_value4` = 191, `stat_type5` = 45, `stat_value5` = 555
WHERE `entry` IN (90287, 90342);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 399, `stat_type2` = 7, `stat_value2` = 485, `stat_type3` = 32, `stat_value3` = 198, `stat_type4` = 36, `stat_value4` = 149, `stat_type5` = 45, `stat_value5` = 555
WHERE `entry` IN (90289, 90340);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 399, `stat_type2` = 7, `stat_value2` = 485, `stat_type3` = 36, `stat_value3` = 347, `stat_type4` = 45, `stat_value4` = 555, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (90297, 90349);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 398, `stat_type2` = 7, `stat_value2` = 485, `stat_type3` = 32, `stat_value3` = 180, `stat_type4` = 36, `stat_value4` = 166, `stat_type5` = 45, `stat_value5` = 554
WHERE `entry` IN (90299, 90351);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 399, `stat_type2` = 7, `stat_value2` = 485, `stat_type3` = 6, `stat_value3` = 149, `stat_type4` = 32, `stat_value4` = 198, `stat_type5` = 45, `stat_value5` = 555
WHERE `entry` IN (90300, 90352);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 399, `stat_type2` = 7, `stat_value2` = 485, `stat_type3` = 32, `stat_value3` = 208, `stat_type4` = 36, `stat_value4` = 156, `stat_type5` = 45, `stat_value5` = 555
WHERE `entry` IN (90307, 90359);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 399, `stat_type2` = 7, `stat_value2` = 485, `stat_type3` = 6, `stat_value3` = 193, `stat_type4` = 36, `stat_value4` = 171, `stat_type5` = 45, `stat_value5` = 555
WHERE `entry` IN (90308, 90360);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 399, `stat_type2` = 7, `stat_value2` = 485, `stat_type3` = 6, `stat_value3` = 156, `stat_type4` = 36, `stat_value4` = 208, `stat_type5` = 45, `stat_value5` = 555
WHERE `entry` IN (90309, 90361);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 260, `stat_type2` = 7, `stat_value2` = 316, `stat_type3` = 32, `stat_value3` = 190, `stat_type4` = 36, `stat_value4` = 138, `stat_type5` = 45, `stat_value5` = 362
WHERE `entry` IN (90316, 90368);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 260, `stat_type2` = 7, `stat_value2` = 316, `stat_type3` = 6, `stat_value3` = 157, `stat_type4` = 36, `stat_value4` = 171, `stat_type5` = 45, `stat_value5` = 362
WHERE `entry` IN (90317, 90369);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 260, `stat_type2` = 7, `stat_value2` = 316, `stat_type3` = 6, `stat_value3` = 134, `stat_type4` = 32, `stat_value4` = 194, `stat_type5` = 45, `stat_value5` = 362
WHERE `entry` IN (90318, 90370);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 6, `stat_value3` = 321, `stat_type4` = 36, `stat_value4` = 416, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (90408);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1032, `stat_type3` = 31, `stat_value3` = 347, `stat_type4` = 32, `stat_value4` = 390, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (90409);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 6, `stat_value3` = 425, `stat_type4` = 32, `stat_value4` = 312, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (90410);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1032, `stat_type3` = 6, `stat_value3` = 360, `stat_type4` = 32, `stat_value4` = 377, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (90412);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 32, `stat_value3` = 467, `stat_type4` = 6, `stat_value4` = 270, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (90416);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 36, `stat_value3` = 344, `stat_type4` = 6, `stat_value4` = 393, `stat_type5` = 45, `stat_value5` = 1178
WHERE `entry` IN (90417);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 31, `stat_value3` = 426, `stat_type4` = 36, `stat_value4` = 311, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (90418);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 32, `stat_value3` = 450, `stat_type4` = 36, `stat_value4` = 286, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (90419);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1032, `stat_type3` = 32, `stat_value3` = 360, `stat_type4` = 36, `stat_value4` = 377, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (90422);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 6, `stat_value3` = 286, `stat_type4` = 36, `stat_value4` = 450, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (90423);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 673, `stat_type2` = 7, `stat_value2` = 769, `stat_type3` = 31, `stat_value3` = 226, `stat_type4` = 36, `stat_value4` = 254, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (90429);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 673, `stat_type2` = 7, `stat_value2` = 769, `stat_type3` = 6, `stat_value3` = 259, `stat_type4` = 36, `stat_value4` = 221, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (90430);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 672, `stat_type2` = 7, `stat_value2` = 768, `stat_type3` = 6, `stat_value3` = 283, `stat_type4` = 32, `stat_value4` = 222, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (90434);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 673, `stat_type2` = 7, `stat_value2` = 769, `stat_type3` = 31, `stat_value3` = 212, `stat_type4` = 36, `stat_value4` = 293, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (90435);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 672, `stat_type3` = 31, `stat_value3` = 320, `stat_type4` = 32, `stat_value4` = 376, `stat_type5` = 45, `stat_value5` = 768
WHERE `entry` IN (90439);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 418, `stat_type4` = 36, `stat_value4` = 278, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (90440);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 32, `stat_value3` = 334, `stat_type4` = 36, `stat_value4` = 363, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (90441);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 383, `stat_type4` = 32, `stat_value4` = 314, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (90443);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 341, `stat_type4` = 36, `stat_value4` = 355, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (90445);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 553, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 258, `stat_type4` = 36, `stat_value4` = 319, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (90448);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 31, `stat_value3` = 288, `stat_type4` = 32, `stat_value4` = 288, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (90449);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 338, `stat_type4` = 32, `stat_value4` = 239, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (90450);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 314, `stat_type2` = 7, `stat_value2` = 383, `stat_type3` = 6, `stat_value3` = 137, `stat_type4` = 36, `stat_value4` = 137, `stat_type5` = 45, `stat_value5` = 437
WHERE `entry` IN (90467);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 314, `stat_type2` = 7, `stat_value2` = 383, `stat_type3` = 36, `stat_value3` = 137, `stat_type4` = 32, `stat_value4` = 137, `stat_type5` = 45, `stat_value5` = 437
WHERE `entry` IN (90468);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 324, `stat_type2` = 7, `stat_value2` = 394, `stat_type3` = 32, `stat_value3` = 141, `stat_type4` = 36, `stat_value4` = 141, `stat_type5` = 45, `stat_value5` = 450
WHERE `entry` IN (90488);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 324, `stat_type2` = 7, `stat_value2` = 394, `stat_type3` = 6, `stat_value3` = 141, `stat_type4` = 36, `stat_value4` = 141, `stat_type5` = 45, `stat_value5` = 450
WHERE `entry` IN (90489);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 704, `stat_type3` = 6, `stat_value3` = 239, `stat_type4` = 36, `stat_value4` = 239, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (90510);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 703, `stat_type2` = 7, `stat_value2` = 804, `stat_type3` = 6, `stat_value3` = 237, `stat_type4` = 36, `stat_value4` = 290, `stat_type5` = 45, `stat_value5` = 578
WHERE `entry` IN (90511);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 703, `stat_type3` = 6, `stat_value3` = 282, `stat_type4` = 36, `stat_value4` = 446, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (90515);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 886, `stat_type2` = 7, `stat_value2` = 1079, `stat_type3` = 36, `stat_value3` = 421, `stat_type4` = 6, `stat_value4` = 350, `stat_type5` = 45, `stat_value5` = 1233
WHERE `entry` IN (90516);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 687, `stat_type3` = 6, `stat_value3` = 233, `stat_type4` = 36, `stat_value4` = 233, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (90524);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 866, `stat_type2` = 7, `stat_value2` = 1054, `stat_type3` = 36, `stat_value3` = 413, `stat_type4` = 6, `stat_value4` = 340, `stat_type5` = 45, `stat_value5` = 1205
WHERE `entry` IN (90530);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 297, `stat_type2` = 7, `stat_value2` = 361, `stat_type3` = 36, `stat_value3` = 129, `stat_type4` = 32, `stat_value4` = 129, `stat_type5` = 45, `stat_value5` = 413
WHERE `entry` IN (90542);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 297, `stat_type2` = 7, `stat_value2` = 361, `stat_type3` = 6, `stat_value3` = 129, `stat_type4` = 36, `stat_value4` = 129, `stat_type5` = 45, `stat_value5` = 413
WHERE `entry` IN (90545);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 305, `stat_type2` = 7, `stat_value2` = 372, `stat_type3` = 6, `stat_value3` = 133, `stat_type4` = 32, `stat_value4` = 133, `stat_type5` = 45, `stat_value5` = 425
WHERE `entry` IN (90546);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 305, `stat_type2` = 7, `stat_value2` = 372, `stat_type3` = 36, `stat_value3` = 133, `stat_type4` = 32, `stat_value4` = 133, `stat_type5` = 45, `stat_value5` = 425
WHERE `entry` IN (90547);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 251, `stat_type4` = 36, `stat_value4` = 213, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (90571);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 819, `stat_type2` = 7, `stat_value2` = 997, `stat_type3` = 6, `stat_value3` = 344, `stat_type4` = 36, `stat_value4` = 404, `stat_type5` = 45, `stat_value5` = 1139
WHERE `entry` IN (90572);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 819, `stat_type2` = 7, `stat_value2` = 997, `stat_type3` = 6, `stat_value3` = 320, `stat_type4` = 36, `stat_value4` = 392, `stat_type5` = 45, `stat_value5` = 1139
WHERE `entry` IN (90573);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 281, `stat_type4` = 36, `stat_value4` = 230, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (90574);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 819, `stat_type2` = 7, `stat_value2` = 997, `stat_type3` = 31, `stat_value3` = 387, `stat_type4` = 32, `stat_value4` = 325, `stat_type5` = 45, `stat_value5` = 1139
WHERE `entry` IN (90587);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 32, `stat_value3` = 281, `stat_type4` = 36, `stat_value4` = 230, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (90588);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 650, `stat_type2` = 7, `stat_value2` = 743, `stat_type3` = 6, `stat_value3` = 189, `stat_type4` = 36, `stat_value4` = 205, `stat_type5` = 45, `stat_value5` = 534
WHERE `entry` IN (90589);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 650, `stat_type2` = 7, `stat_value2` = 743, `stat_type3` = 36, `stat_value3` = 464, `stat_type4` = 45, `stat_value4` = 534, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (90590);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 650, `stat_type2` = 7, `stat_value2` = 743, `stat_type3` = 31, `stat_value3` = 234, `stat_type4` = 32, `stat_value4` = 253, `stat_type5` = 45, `stat_value5` = 534
WHERE `entry` IN (90591);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 647, `stat_type2` = 7, `stat_value2` = 739, `stat_type3` = 6, `stat_value3` = 249, `stat_type4` = 36, `stat_value4` = 213, `stat_type5` = 45, `stat_value5` = 531
WHERE `entry` IN (90595);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 646, `stat_type2` = 7, `stat_value2` = 739, `stat_type3` = 31, `stat_value3` = 217, `stat_type4` = 32, `stat_value4` = 244, `stat_type5` = 45, `stat_value5` = 531
WHERE `entry` IN (90596);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 692, `stat_type2` = 7, `stat_value2` = 842, `stat_type3` = 6, `stat_value3` = 294, `stat_type4` = 32, `stat_value4` = 307, `stat_type5` = 45, `stat_value5` = 962
WHERE `entry` IN (90598);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 691, `stat_type2` = 7, `stat_value2` = 842, `stat_type3` = 6, `stat_value3` = 301, `stat_type4` = 32, `stat_value4` = 301, `stat_type5` = 45, `stat_value5` = 962
WHERE `entry` IN (90599);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 6, `stat_value3` = 337, `stat_type4` = 36, `stat_value4` = 275, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (90601);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 692, `stat_type2` = 7, `stat_value2` = 842, `stat_type3` = 31, `stat_value3` = 307, `stat_type4` = 36, `stat_value4` = 294, `stat_type5` = 45, `stat_value5` = 962
WHERE `entry` IN (90607);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 704, `stat_type2` = 7, `stat_value2` = 857, `stat_type3` = 6, `stat_value3` = 367, `stat_type4` = 32, `stat_value4` = 245, `stat_type5` = 45, `stat_value5` = 979
WHERE `entry` IN (90609);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 549, `stat_type2` = 7, `stat_value2` = 627, `stat_type3` = 31, `stat_value3` = 173, `stat_type4` = 32, `stat_value4` = 239, `stat_type5` = 45, `stat_value5` = 451
WHERE `entry` IN (90615);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 549, `stat_type2` = 7, `stat_value2` = 627, `stat_type3` = 6, `stat_value3` = 206, `stat_type4` = 36, `stat_value4` = 206, `stat_type5` = 45, `stat_value5` = 451
WHERE `entry` IN (90616);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 667, `stat_type2` = 7, `stat_value2` = 812, `stat_type3` = 31, `stat_value3` = 341, `stat_type4` = 32, `stat_value4` = 268, `stat_type5` = 45, `stat_value5` = 928
WHERE `entry` IN (90721);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 667, `stat_type2` = 7, `stat_value2` = 812, `stat_type3` = 6, `stat_value3` = 298, `stat_type4` = 36, `stat_value4` = 311, `stat_type5` = 45, `stat_value5` = 928
WHERE `entry` IN (90723);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 667, `stat_type2` = 7, `stat_value2` = 812, `stat_type3` = 6, `stat_value3` = 287, `stat_type4` = 36, `stat_value4` = 322, `stat_type5` = 45, `stat_value5` = 928
WHERE `entry` IN (90724);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 667, `stat_type2` = 7, `stat_value2` = 812, `stat_type3` = 6, `stat_value3` = 347, `stat_type4` = 36, `stat_value4` = 262, `stat_type5` = 45, `stat_value5` = 928
WHERE `entry` IN (90725);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 565, `stat_type2` = 7, `stat_value2` = 688, `stat_type3` = 32, `stat_value3` = 249, `stat_type4` = 6, `stat_value4` = 292, `stat_type5` = 45, `stat_value5` = 786
WHERE `entry` IN (90738);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 32, `stat_value3` = 238, `stat_type4` = 6, `stat_value4` = 279, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (90739);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 578, `stat_type2` = 7, `stat_value2` = 703, `stat_type3` = 32, `stat_value3` = 254, `stat_type4` = 6, `stat_value4` = 299, `stat_type5` = 45, `stat_value5` = 804
WHERE `entry` IN (90740);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 650, `stat_type2` = 7, `stat_value2` = 743, `stat_type3` = 6, `stat_value3` = 195, `stat_type4` = 36, `stat_value4` = 292, `stat_type5` = 45, `stat_value5` = 534
WHERE `entry` IN (90858);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 650, `stat_type2` = 7, `stat_value2` = 743, `stat_type3` = 31, `stat_value3` = 292, `stat_type4` = 36, `stat_value4` = 195, `stat_type5` = 45, `stat_value5` = 534
WHERE `entry` IN (90859);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 32, `stat_value3` = 316, `stat_type4` = 36, `stat_value4` = 357, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (90907);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 337, `stat_type4` = 36, `stat_value4` = 337, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (90908);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 364, `stat_type4` = 32, `stat_value4` = 309, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (90909);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 303, `stat_type4` = 36, `stat_value4` = 370, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (90911);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 31, `stat_value3` = 323, `stat_type4` = 36, `stat_value4` = 350, `stat_type5` = 45, `stat_value5` = 742
WHERE `entry` IN (90913);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 1079, `stat_type2` = 45, `stat_value2` = 1489, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (94514, 94524, 94530);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1102, `stat_type3` = 36, `stat_value3` = 445, `stat_type4` = 6, `stat_value4` = 342, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (94731);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 590, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 6, `stat_value3` = 219, `stat_type4` = 32, `stat_value4` = 268, `stat_type5` = 45, `stat_value5` = 821
WHERE `entry` IN (94732);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 787, `stat_type2` = 7, `stat_value2` = 958, `stat_type3` = 31, `stat_value3` = 298, `stat_type4` = 32, `stat_value4` = 318, `stat_type5` = 45, `stat_value5` = 1095
WHERE `entry` IN (94733);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1103, `stat_type3` = 32, `stat_value3` = 316, `stat_type4` = 36, `stat_value4` = 471, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (94734);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 719, `stat_type2` = 7, `stat_value2` = 822, `stat_type3` = 32, `stat_value3` = 188, `stat_type4` = 6, `stat_value4` = 249, `stat_type5` = 45, `stat_value5` = 591
WHERE `entry` IN (94735);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 6, `stat_value3` = 423, `stat_type4` = 36, `stat_value4` = 322, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94736);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 31, `stat_value3` = 295, `stat_type4` = 36, `stat_value4` = 271, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94737);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 719, `stat_type2` = 7, `stat_value2` = 822, `stat_type3` = 31, `stat_value3` = 253, `stat_type4` = 32, `stat_value4` = 286, `stat_type5` = 45, `stat_value5` = 591
WHERE `entry` IN (94738);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1103, `stat_type3` = 31, `stat_value3` = 332, `stat_type4` = 36, `stat_value4` = 495, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (94739);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 6, `stat_value3` = 244, `stat_type4` = 36, `stat_value4` = 244, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94750);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 31, `stat_value3` = 293, `stat_type4` = 32, `stat_value4` = 195, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94751, 94804);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1102, `stat_type3` = 32, `stat_value3` = 445, `stat_type4` = 36, `stat_value4` = 342, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (94752);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 787, `stat_type2` = 7, `stat_value2` = 958, `stat_type3` = 6, `stat_value3` = 360, `stat_type4` = 36, `stat_value4` = 256, `stat_type5` = 45, `stat_value5` = 1095
WHERE `entry` IN (94753);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 719, `stat_type2` = 7, `stat_value2` = 822, `stat_type3` = 6, `stat_value3` = 226, `stat_type4` = 36, `stat_value4` = 288, `stat_type5` = 45, `stat_value5` = 591
WHERE `entry` IN (94754);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1102, `stat_type3` = 36, `stat_value3` = 395, `stat_type4` = 32, `stat_value4` = 431, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (94756);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 6, `stat_value3` = 330, `stat_type4` = 32, `stat_value4` = 235, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94757);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1103, `stat_type3` = 32, `stat_value3` = 419, `stat_type4` = 31, `stat_value4` = 368, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (94761);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 590, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 6, `stat_value3` = 415, `stat_type4` = 32, `stat_value4` = 329, `stat_type5` = 45, `stat_value5` = 821
WHERE `entry` IN (94762);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1103, `stat_type3` = 6, `stat_value3` = 316, `stat_type4` = 36, `stat_value4` = 471, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (94765);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 36, `stat_value3` = 293, `stat_type4` = 31, `stat_value4` = 195, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94767);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 719, `stat_type2` = 7, `stat_value2` = 821, `stat_type3` = 36, `stat_value3` = 413, `stat_type4` = 6, `stat_value4` = 537, `stat_type5` = 45, `stat_value5` = 590
WHERE `entry` IN (94778);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1102, `stat_type3` = 6, `stat_value3` = 394, `stat_type4` = 36, `stat_value4` = 394, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (94779, 94969, 94977, 94989);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 590, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 32, `stat_value3` = 282, `stat_type4` = 36, `stat_value4` = 282, `stat_type5` = 45, `stat_value5` = 821
WHERE `entry` IN (94780);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 32, `stat_value3` = 278, `stat_type4` = 36, `stat_value4` = 210, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94781);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1103, `stat_type3` = 6, `stat_value3` = 458, `stat_type4` = 32, `stat_value4` = 330, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (94782);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 787, `stat_type2` = 7, `stat_value2` = 958, `stat_type3` = 6, `stat_value3` = 367, `stat_type4` = 36, `stat_value4` = 249, `stat_type5` = 45, `stat_value5` = 1095
WHERE `entry` IN (94783);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 6, `stat_value3` = 329, `stat_type4` = 36, `stat_value4` = 288, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94784);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 719, `stat_type2` = 7, `stat_value2` = 822, `stat_type3` = 36, `stat_value3` = 231, `stat_type4` = 32, `stat_value4` = 205, `stat_type5` = 45, `stat_value5` = 591
WHERE `entry` IN (94785);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 6, `stat_value3` = 263, `stat_type4` = 36, `stat_value4` = 225, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94786);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 6, `stat_value3` = 253, `stat_type4` = 32, `stat_value4` = 312, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94787);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 590, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 31, `stat_value3` = 273, `stat_type4` = 32, `stat_value4` = 240, `stat_type5` = 45, `stat_value5` = 821
WHERE `entry` IN (94796);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1102, `stat_type3` = 6, `stat_value3` = 462, `stat_type4` = 36, `stat_value4` = 325, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (94797);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 6, `stat_value3` = 369, `stat_type4` = 36, `stat_value4` = 376, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94798);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 590, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 31, `stat_value3` = 376, `stat_type4` = 32, `stat_value4` = 368, `stat_type5` = 45, `stat_value5` = 821
WHERE `entry` IN (94799);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1103, `stat_type3` = 6, `stat_value3` = 440, `stat_type4` = 32, `stat_value4` = 348, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (94800);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 787, `stat_type2` = 7, `stat_value2` = 958, `stat_type3` = 6, `stat_value3` = 301, `stat_type4` = 32, `stat_value4` = 315, `stat_type5` = 45, `stat_value5` = 1095
WHERE `entry` IN (94801);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 6, `stat_value3` = 315, `stat_type4` = 36, `stat_value4` = 301, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94802);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 719, `stat_type2` = 7, `stat_value2` = 822, `stat_type3` = 31, `stat_value3` = 257, `stat_type4` = 32, `stat_value4` = 257, `stat_type5` = 45, `stat_value5` = 591
WHERE `entry` IN (94803);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1102, `stat_type3` = 36, `stat_value3` = 787, `stat_type4` = 45, `stat_value4` = 1260, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (94806);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 6, `stat_value3` = 260, `stat_type4` = 36, `stat_value4` = 305, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94808);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1102, `stat_type3` = 6, `stat_value3` = 493, `stat_type4` = 36, `stat_value4` = 295, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (94809);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 31, `stat_value3` = 343, `stat_type4` = 36, `stat_value4` = 274, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94813);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1102, `stat_type3` = 36, `stat_value3` = 323, `stat_type4` = 32, `stat_value4` = 503, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (94923);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 6, `stat_value3` = 320, `stat_type4` = 36, `stat_value4` = 245, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94924, 94991);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 31, `stat_value3` = 244, `stat_type4` = 36, `stat_value4` = 321, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94925);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 6, `stat_value3` = 288, `stat_type4` = 36, `stat_value4` = 200, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94926);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 6, `stat_value3` = 408, `stat_type4` = 32, `stat_value4` = 337, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94927);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 787, `stat_type2` = 7, `stat_value2` = 958, `stat_type3` = 36, `stat_value3` = 321, `stat_type4` = 32, `stat_value4` = 295, `stat_type5` = 45, `stat_value5` = 1095
WHERE `entry` IN (94928);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 719, `stat_type2` = 7, `stat_value2` = 821, `stat_type3` = 36, `stat_value3` = 228, `stat_type4` = 32, `stat_value4` = 209, `stat_type5` = 45, `stat_value5` = 590
WHERE `entry` IN (94929);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1103, `stat_type3` = 32, `stat_value3` = 387, `stat_type4` = 36, `stat_value4` = 440, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (94930);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 719, `stat_type2` = 7, `stat_value2` = 822, `stat_type3` = 6, `stat_value3` = 310, `stat_type4` = 32, `stat_value4` = 230, `stat_type5` = 45, `stat_value5` = 591
WHERE `entry` IN (94931);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1102, `stat_type3` = 6, `stat_value3` = 458, `stat_type4` = 32, `stat_value4` = 368, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (94946);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 6, `stat_value3` = 314, `stat_type4` = 32, `stat_value4` = 251, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94947);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 32, `stat_value3` = 249, `stat_type4` = 36, `stat_value4` = 239, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94948);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 905, `stat_type2` = 7, `stat_value2` = 1102, `stat_type3` = 36, `stat_value3` = 787, `stat_type4` = 45, `stat_value4` = 1260, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (94949, 94959);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 788, `stat_type2` = 7, `stat_value2` = 959, `stat_type3` = 6, `stat_value3` = 374, `stat_type4` = 36, `stat_value4` = 243, `stat_type5` = 45, `stat_value5` = 1096
WHERE `entry` IN (94950);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1102, `stat_type3` = 32, `stat_value3` = 411, `stat_type4` = 36, `stat_value4` = 376, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (94951);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 6, `stat_value3` = 239, `stat_type4` = 36, `stat_value4` = 249, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94952);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1102, `stat_type3` = 6, `stat_value3` = 413, `stat_type4` = 32, `stat_value4` = 413, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (94953);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1102, `stat_type3` = 6, `stat_value3` = 431, `stat_type4` = 36, `stat_value4` = 395, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (94956);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 6, `stat_value3` = 289, `stat_type4` = 32, `stat_value4` = 276, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94957);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 719, `stat_type2` = 7, `stat_value2` = 822, `stat_type3` = 36, `stat_value3` = 237, `stat_type4` = 6, `stat_value4` = 200, `stat_type5` = 45, `stat_value5` = 591
WHERE `entry` IN (94960);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 6, `stat_value3` = 307, `stat_type4` = 36, `stat_value4` = 207, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94965);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1102, `stat_type3` = 6, `stat_value3` = 458, `stat_type4` = 36, `stat_value4` = 368, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (94966);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 31, `stat_value3` = 329, `stat_type4` = 36, `stat_value4` = 416, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94968);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 6, `stat_value3` = 294, `stat_type4` = 32, `stat_value4` = 322, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94970);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1102, `stat_type3` = 36, `stat_value3` = 413, `stat_type4` = 32, `stat_value4` = 413, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (94975);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 6, `stat_value3` = 308, `stat_type4` = 36, `stat_value4` = 308, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (94978);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 719, `stat_type2` = 7, `stat_value2` = 821, `stat_type3` = 6, `stat_value3` = 246, `stat_type4` = 32, `stat_value4` = 268, `stat_type5` = 45, `stat_value5` = 590
WHERE `entry` IN (94980);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1102, `stat_type3` = 31, `stat_value3` = 323, `stat_type4` = 32, `stat_value4` = 504, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (94990);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1102, `stat_type3` = 36, `stat_value3` = 342, `stat_type4` = 6, `stat_value4` = 485, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (94992);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 590, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 6, `stat_value3` = 339, `stat_type4` = 36, `stat_value4` = 226, `stat_type5` = 45, `stat_value5` = 821
WHERE `entry` IN (94993);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 719, `stat_type2` = 7, `stat_value2` = 821, `stat_type3` = 6, `stat_value3` = 317, `stat_type4` = 36, `stat_value4` = 196, `stat_type5` = 45, `stat_value5` = 590
WHERE `entry` IN (94994);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 377, `stat_type4` = 36, `stat_value4` = 253, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (94995);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 31, `stat_value3` = 266, `stat_type4` = 32, `stat_value4` = 364, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (94996);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 377, `stat_type4` = 32, `stat_value4` = 253, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (94997);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 36, `stat_value3` = 630, `stat_type4` = 45, `stat_value4` = 840, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (94999);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 321, `stat_type4` = 32, `stat_value4` = 309, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (95001);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 36, `stat_value3` = 374, `stat_type4` = 32, `stat_value4` = 387, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (95004);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 432, `stat_type4` = 36, `stat_value4` = 329, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (95005);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 603, `stat_type2` = 7, `stat_value2` = 734, `stat_type3` = 32, `stat_value3` = 315, `stat_type4` = 36, `stat_value4` = 446, `stat_type5` = 45, `stat_value5` = 839
WHERE `entry` IN (95006);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 391, `stat_type4` = 32, `stat_value4` = 370, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (95008);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 399, `stat_type4` = 32, `stat_value4` = 362, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (95010);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 735, `stat_type2` = 7, `stat_value2` = 840, `stat_type3` = 36, `stat_value3` = 223, `stat_type4` = 6, `stat_value4` = 223, `stat_type5` = 45, `stat_value5` = 604
WHERE `entry` IN (95013);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 735, `stat_type2` = 7, `stat_value2` = 840, `stat_type3` = 31, `stat_value3` = 247, `stat_type4` = 36, `stat_value4` = 199, `stat_type5` = 45, `stat_value5` = 604
WHERE `entry` IN (95014);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 735, `stat_type2` = 7, `stat_value2` = 840, `stat_type3` = 6, `stat_value3` = 283, `stat_type4` = 36, `stat_value4` = 268, `stat_type5` = 45, `stat_value5` = 604
WHERE `entry` IN (95018);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 735, `stat_type2` = 7, `stat_value2` = 840, `stat_type3` = 31, `stat_value3` = 224, `stat_type4` = 36, `stat_value4` = 327, `stat_type5` = 45, `stat_value5` = 604
WHERE `entry` IN (95019);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 925, `stat_type2` = 7, `stat_value2` = 1126, `stat_type3` = 6, `stat_value3` = 479, `stat_type4` = 32, `stat_value4` = 366, `stat_type5` = 45, `stat_value5` = 1287
WHERE `entry` IN (95024);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 925, `stat_type2` = 7, `stat_value2` = 1126, `stat_type3` = 32, `stat_value3` = 366, `stat_type4` = 6, `stat_value4` = 479, `stat_type5` = 45, `stat_value5` = 1287
WHERE `entry` IN (95027);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 6, `stat_value3` = 498, `stat_type4` = 36, `stat_value4` = 347, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (95029);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 36, `stat_value3` = 845, `stat_type4` = 45, `stat_value4` = 1288, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (95030);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 925, `stat_type2` = 7, `stat_value2` = 1126, `stat_type3` = 6, `stat_value3` = 488, `stat_type4` = 36, `stat_value4` = 356, `stat_type5` = 45, `stat_value5` = 1287
WHERE `entry` IN (95031);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 36, `stat_value3` = 805, `stat_type4` = 45, `stat_value4` = 1288, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (95032, 95036, 95039, 96463, 96509, 96515);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 925, `stat_type2` = 7, `stat_value2` = 1126, `stat_type3` = 36, `stat_value3` = 805, `stat_type4` = 45, `stat_value4` = 1287, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (95035);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 31, `stat_value3` = 313, `stat_type4` = 36, `stat_value4` = 492, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (95040);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 787, `stat_type2` = 7, `stat_value2` = 958, `stat_type3` = 31, `stat_value3` = 259, `stat_type4` = 36, `stat_value4` = 357, `stat_type5` = 45, `stat_value5` = 1095
WHERE `entry` IN (95061);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 787, `stat_type2` = 7, `stat_value2` = 958, `stat_type3` = 36, `stat_value3` = 616, `stat_type4` = 45, `stat_value4` = 1095, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (95062, 95069);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 787, `stat_type2` = 7, `stat_value2` = 958, `stat_type3` = 32, `stat_value3` = 301, `stat_type4` = 36, `stat_value4` = 315, `stat_type5` = 45, `stat_value5` = 1095
WHERE `entry` IN (95064);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 787, `stat_type2` = 7, `stat_value2` = 958, `stat_type3` = 6, `stat_value3` = 347, `stat_type4` = 36, `stat_value4` = 269, `stat_type5` = 45, `stat_value5` = 1095
WHERE `entry` IN (95066);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 788, `stat_type2` = 7, `stat_value2` = 959, `stat_type3` = 36, `stat_value3` = 308, `stat_type4` = 32, `stat_value4` = 308, `stat_type5` = 45, `stat_value5` = 1096
WHERE `entry` IN (95067);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 787, `stat_type2` = 7, `stat_value2` = 958, `stat_type3` = 31, `stat_value3` = 357, `stat_type4` = 36, `stat_value4` = 259, `stat_type5` = 45, `stat_value5` = 1095
WHERE `entry` IN (95096);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 787, `stat_type2` = 7, `stat_value2` = 958, `stat_type3` = 6, `stat_value3` = 265, `stat_type4` = 32, `stat_value4` = 351, `stat_type5` = 45, `stat_value5` = 1095
WHERE `entry` IN (95097, 95101);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 788, `stat_type2` = 7, `stat_value2` = 959, `stat_type3` = 6, `stat_value3` = 271, `stat_type4` = 32, `stat_value4` = 345, `stat_type5` = 45, `stat_value5` = 1096
WHERE `entry` IN (95099);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 787, `stat_type2` = 7, `stat_value2` = 958, `stat_type3` = 36, `stat_value3` = 283, `stat_type4` = 32, `stat_value4` = 333, `stat_type5` = 45, `stat_value5` = 1095
WHERE `entry` IN (95102);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 787, `stat_type2` = 7, `stat_value2` = 958, `stat_type3` = 6, `stat_value3` = 283, `stat_type4` = 32, `stat_value4` = 333, `stat_type5` = 45, `stat_value5` = 1095
WHERE `entry` IN (95104);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 719, `stat_type2` = 7, `stat_value2` = 821, `stat_type3` = 31, `stat_value3` = 273, `stat_type4` = 36, `stat_value4` = 240, `stat_type5` = 45, `stat_value5` = 590
WHERE `entry` IN (95203);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 719, `stat_type2` = 7, `stat_value2` = 822, `stat_type3` = 6, `stat_value3` = 279, `stat_type4` = 36, `stat_value4` = 235, `stat_type5` = 45, `stat_value5` = 591
WHERE `entry` IN (95204);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 31, `stat_value3` = 269, `stat_type4` = 32, `stat_value4` = 347, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (95207);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 6, `stat_value3` = 374, `stat_type4` = 36, `stat_value4` = 243, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (95208);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 36, `stat_value3` = 256, `stat_type4` = 32, `stat_value4` = 360, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (95210);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 36, `stat_value3` = 282, `stat_type4` = 32, `stat_value4` = 334, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (95212);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 590, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 36, `stat_value3` = 308, `stat_type4` = 32, `stat_value4` = 308, `stat_type5` = 45, `stat_value5` = 821
WHERE `entry` IN (95213);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 36, `stat_value3` = 745, `stat_type4` = 45, `stat_value4` = 822, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (95216);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 6, `stat_value3` = 402, `stat_type4` = 36, `stat_value4` = 343, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (95221);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 36, `stat_value3` = 373, `stat_type4` = 32, `stat_value4` = 373, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (95222);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 590, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 31, `stat_value3` = 320, `stat_type4` = 36, `stat_value4` = 424, `stat_type5` = 45, `stat_value5` = 821
WHERE `entry` IN (95223);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 590, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 36, `stat_value3` = 744, `stat_type4` = 45, `stat_value4` = 821, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (95224);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 36, `stat_value3` = 261, `stat_type4` = 6, `stat_value4` = 304, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (95240, 95286, 95295, 95311);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1103, `stat_type3` = 36, `stat_value3` = 358, `stat_type4` = 6, `stat_value4` = 430, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (95241, 95287, 95296, 95312);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1102, `stat_type3` = 6, `stat_value3` = 414, `stat_type4` = 36, `stat_value4` = 413, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (95242, 95288, 95297, 95313);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1102, `stat_type3` = 36, `stat_value3` = 394, `stat_type4` = 32, `stat_value4` = 394, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (95243, 95285, 95298, 95310);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 787, `stat_type2` = 7, `stat_value2` = 958, `stat_type3` = 6, `stat_value3` = 315, `stat_type4` = 36, `stat_value4` = 301, `stat_type5` = 45, `stat_value5` = 1095
WHERE `entry` IN (95244, 95289, 95299, 95314);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 36, `stat_value3` = 292, `stat_type4` = 32, `stat_value4` = 273, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (95245, 95260, 95300, 95321, 95325);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1102, `stat_type3` = 36, `stat_value3` = 376, `stat_type4` = 6, `stat_value4` = 411, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (95246, 95301, 95322);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1102, `stat_type3` = 36, `stat_value3` = 360, `stat_type4` = 32, `stat_value4` = 467, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (95247, 95262, 95302, 95323, 95327);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1102, `stat_type3` = 36, `stat_value3` = 420, `stat_type4` = 6, `stat_value4` = 367, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (95248, 95303, 95320);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 788, `stat_type2` = 7, `stat_value2` = 959, `stat_type3` = 36, `stat_value3` = 322, `stat_type4` = 32, `stat_value4` = 294, `stat_type5` = 45, `stat_value5` = 1096
WHERE `entry` IN (95249, 95264, 95304, 95324, 95329);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1102, `stat_type3` = 36, `stat_value3` = 376, `stat_type4` = 31, `stat_value4` = 411, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (95261, 95326);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 906, `stat_type2` = 7, `stat_value2` = 1102, `stat_type3` = 36, `stat_value3` = 420, `stat_type4` = 31, `stat_value4` = 367, `stat_type5` = 45, `stat_value5` = 1260
WHERE `entry` IN (95263, 95328);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 591, `stat_type2` = 7, `stat_value2` = 719, `stat_type3` = 32, `stat_value3` = 290, `stat_type4` = 36, `stat_value4` = 223, `stat_type5` = 45, `stat_value5` = 822
WHERE `entry` IN (95473);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 719, `stat_type2` = 7, `stat_value2` = 822, `stat_type3` = 36, `stat_value3` = 216, `stat_type4` = 32, `stat_value4` = 323, `stat_type5` = 45, `stat_value5` = 591
WHERE `entry` IN (95512);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 719, `stat_type2` = 7, `stat_value2` = 822, `stat_type3` = 6, `stat_value3` = 323, `stat_type4` = 36, `stat_value4` = 216, `stat_type5` = 45, `stat_value5` = 591
WHERE `entry` IN (95514);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 719, `stat_type2` = 7, `stat_value2` = 821, `stat_type3` = 36, `stat_value3` = 371, `stat_type4` = 6, `stat_value4` = 579, `stat_type5` = 45, `stat_value5` = 590
WHERE `entry` IN (95515);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 535, `stat_type2` = 7, `stat_value2` = 652, `stat_type3` = 6, `stat_value3` = 302, `stat_type4` = 36, `stat_value4` = 257, `stat_type5` = 45, `stat_value5` = 745
WHERE `entry` IN (95517, 95526);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 535, `stat_type2` = 7, `stat_value2` = 652, `stat_type3` = 31, `stat_value3` = 279, `stat_type4` = 36, `stat_value4` = 279, `stat_type5` = 45, `stat_value5` = 745
WHERE `entry` IN (95518, 95527);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 536, `stat_type2` = 7, `stat_value2` = 652, `stat_type3` = 6, `stat_value3` = 296, `stat_type4` = 36, `stat_value4` = 263, `stat_type5` = 45, `stat_value5` = 745
WHERE `entry` IN (95520, 95525, 95529, 95534);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 535, `stat_type2` = 7, `stat_value2` = 652, `stat_type3` = 6, `stat_value3` = 330, `stat_type4` = 36, `stat_value4` = 229, `stat_type5` = 45, `stat_value5` = 745
WHERE `entry` IN (95521, 95530);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 535, `stat_type2` = 7, `stat_value2` = 652, `stat_type3` = 32, `stat_value3` = 319, `stat_type4` = 36, `stat_value4` = 240, `stat_type5` = 45, `stat_value5` = 745
WHERE `entry` IN (95523, 95532);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 31, `stat_value3` = 272, `stat_type4` = 36, `stat_value4` = 250, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95634);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 31, `stat_value3` = 306, `stat_type4` = 36, `stat_value4` = 459, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95635);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 728, `stat_type2` = 7, `stat_value2` = 886, `stat_type3` = 31, `stat_value3` = 276, `stat_type4` = 32, `stat_value4` = 293, `stat_type5` = 45, `stat_value5` = 1013
WHERE `entry` IN (95636);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 36, `stat_value3` = 412, `stat_type4` = 6, `stat_value4` = 316, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95637);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 665, `stat_type2` = 7, `stat_value2` = 760, `stat_type3` = 31, `stat_value3` = 234, `stat_type4` = 32, `stat_value4` = 264, `stat_type5` = 45, `stat_value5` = 546
WHERE `entry` IN (95638);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 665, `stat_type2` = 7, `stat_value2` = 760, `stat_type3` = 32, `stat_value3` = 174, `stat_type4` = 6, `stat_value4` = 230, `stat_type5` = 45, `stat_value5` = 546
WHERE `entry` IN (95639);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 203, `stat_type4` = 32, `stat_value4` = 248, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95642);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 392, `stat_type4` = 36, `stat_value4` = 297, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95643);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 32, `stat_value3` = 291, `stat_type4` = 36, `stat_value4` = 437, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95644);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 32, `stat_value3` = 417, `stat_type4` = 36, `stat_value4` = 311, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95655);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 226, `stat_type4` = 36, `stat_value4` = 226, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95656);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 665, `stat_type2` = 7, `stat_value2` = 760, `stat_type3` = 6, `stat_value3` = 209, `stat_type4` = 36, `stat_value4` = 266, `stat_type5` = 45, `stat_value5` = 546
WHERE `entry` IN (95658);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 665, `stat_type2` = 7, `stat_value2` = 760, `stat_type3` = 6, `stat_value3` = 300, `stat_type4` = 36, `stat_value4` = 199, `stat_type5` = 45, `stat_value5` = 546
WHERE `entry` IN (95659);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 36, `stat_value3` = 366, `stat_type4` = 32, `stat_value4` = 399, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95661);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 728, `stat_type2` = 7, `stat_value2` = 886, `stat_type3` = 6, `stat_value3` = 334, `stat_type4` = 36, `stat_value4` = 236, `stat_type5` = 45, `stat_value5` = 1013
WHERE `entry` IN (95662);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 36, `stat_value3` = 382, `stat_type4` = 32, `stat_value4` = 382, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95663);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 384, `stat_type4` = 32, `stat_value4` = 305, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95667);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 32, `stat_value3` = 388, `stat_type4` = 31, `stat_value4` = 340, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95668);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 6, `stat_value3` = 291, `stat_type4` = 36, `stat_value4` = 437, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95671);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 32, `stat_value3` = 257, `stat_type4` = 36, `stat_value4` = 194, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95688);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 838, `stat_type2` = 7, `stat_value2` = 1020, `stat_type3` = 6, `stat_value3` = 428, `stat_type4` = 32, `stat_value4` = 301, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95689);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 32, `stat_value3` = 261, `stat_type4` = 36, `stat_value4` = 261, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95690);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 665, `stat_type2` = 7, `stat_value2` = 760, `stat_type3` = 36, `stat_value3` = 214, `stat_type4` = 32, `stat_value4` = 190, `stat_type5` = 45, `stat_value5` = 546
WHERE `entry` IN (95691);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 665, `stat_type2` = 7, `stat_value2` = 760, `stat_type3` = 36, `stat_value3` = 376, `stat_type4` = 6, `stat_value4` = 503, `stat_type5` = 45, `stat_value5` = 546
WHERE `entry` IN (95692);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 244, `stat_type4` = 36, `stat_value4` = 208, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95693);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 6, `stat_value3` = 364, `stat_type4` = 36, `stat_value4` = 364, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95694, 95788, 95792, 95821);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 728, `stat_type2` = 7, `stat_value2` = 886, `stat_type3` = 6, `stat_value3` = 340, `stat_type4` = 36, `stat_value4` = 230, `stat_type5` = 45, `stat_value5` = 1013
WHERE `entry` IN (95695);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 305, `stat_type4` = 36, `stat_value4` = 265, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95696);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 233, `stat_type4` = 32, `stat_value4` = 289, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95697);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 31, `stat_value3` = 347, `stat_type4` = 32, `stat_value4` = 341, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95706);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 728, `stat_type2` = 7, `stat_value2` = 886, `stat_type3` = 6, `stat_value3` = 279, `stat_type4` = 32, `stat_value4` = 291, `stat_type5` = 45, `stat_value5` = 1013
WHERE `entry` IN (95707);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 665, `stat_type2` = 7, `stat_value2` = 760, `stat_type3` = 31, `stat_value3` = 238, `stat_type4` = 32, `stat_value4` = 238, `stat_type5` = 45, `stat_value5` = 546
WHERE `entry` IN (95709);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 31, `stat_value3` = 253, `stat_type4` = 32, `stat_value4` = 222, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95710);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 6, `stat_value3` = 410, `stat_type4` = 32, `stat_value4` = 318, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95713);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 292, `stat_type4` = 36, `stat_value4` = 278, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95714);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 6, `stat_value3` = 429, `stat_type4` = 36, `stat_value4` = 299, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95715);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 340, `stat_type4` = 36, `stat_value4` = 349, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95716);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 31, `stat_value3` = 318, `stat_type4` = 36, `stat_value4` = 252, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95718);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 36, `stat_value3` = 728, `stat_type4` = 45, `stat_value4` = 1165, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (95719, 95765, 95771);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 240, `stat_type4` = 36, `stat_value4` = 282, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95722);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 838, `stat_type2` = 7, `stat_value2` = 1020, `stat_type3` = 6, `stat_value3` = 460, `stat_type4` = 36, `stat_value4` = 268, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95723);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 31, `stat_value3` = 223, `stat_type4` = 36, `stat_value4` = 299, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95738);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 36, `stat_value3` = 298, `stat_type4` = 32, `stat_value4` = 467, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95739);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 728, `stat_type2` = 7, `stat_value2` = 886, `stat_type3` = 36, `stat_value3` = 297, `stat_type4` = 32, `stat_value4` = 273, `stat_type5` = 45, `stat_value5` = 1013
WHERE `entry` IN (95740);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 665, `stat_type2` = 7, `stat_value2` = 760, `stat_type3` = 36, `stat_value3` = 211, `stat_type4` = 32, `stat_value4` = 193, `stat_type5` = 45, `stat_value5` = 546
WHERE `entry` IN (95741);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 665, `stat_type2` = 7, `stat_value2` = 760, `stat_type3` = 6, `stat_value3` = 284, `stat_type4` = 32, `stat_value4` = 214, `stat_type5` = 45, `stat_value5` = 546
WHERE `entry` IN (95742);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 376, `stat_type4` = 32, `stat_value4` = 312, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95744);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 266, `stat_type4` = 36, `stat_value4` = 185, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95745);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 296, `stat_type4` = 36, `stat_value4` = 227, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95746, 95819);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 32, `stat_value3` = 357, `stat_type4` = 36, `stat_value4` = 408, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95747);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 32, `stat_value3` = 380, `stat_type4` = 36, `stat_value4` = 348, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95759);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 290, `stat_type4` = 32, `stat_value4` = 233, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95760);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 6, `stat_value3` = 382, `stat_type4` = 32, `stat_value4` = 382, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95761);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 32, `stat_value3` = 230, `stat_type4` = 36, `stat_value4` = 221, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95762);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 6, `stat_value3` = 424, `stat_type4` = 32, `stat_value4` = 340, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95764);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 221, `stat_type4` = 36, `stat_value4` = 230, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95766);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 728, `stat_type2` = 7, `stat_value2` = 886, `stat_type3` = 6, `stat_value3` = 346, `stat_type4` = 36, `stat_value4` = 224, `stat_type5` = 45, `stat_value5` = 1013
WHERE `entry` IN (95767);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 665, `stat_type2` = 7, `stat_value2` = 760, `stat_type3` = 36, `stat_value3` = 219, `stat_type4` = 6, `stat_value4` = 184, `stat_type5` = 45, `stat_value5` = 546
WHERE `entry` IN (95773);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 266, `stat_type4` = 32, `stat_value4` = 257, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95776);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 6, `stat_value3` = 399, `stat_type4` = 36, `stat_value4` = 366, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95777);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 272, `stat_type4` = 32, `stat_value4` = 298, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95782);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 6, `stat_value3` = 424, `stat_type4` = 36, `stat_value4` = 340, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95783);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 31, `stat_value3` = 303, `stat_type4` = 36, `stat_value4` = 386, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95784);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 665, `stat_type2` = 7, `stat_value2` = 760, `stat_type3` = 36, `stat_value3` = 197, `stat_type4` = 32, `stat_value4` = 302, `stat_type5` = 45, `stat_value5` = 546
WHERE `entry` IN (95785);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 284, `stat_type4` = 36, `stat_value4` = 191, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95786);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 665, `stat_type2` = 7, `stat_value2` = 760, `stat_type3` = 6, `stat_value3` = 227, `stat_type4` = 32, `stat_value4` = 248, `stat_type5` = 45, `stat_value5` = 546
WHERE `entry` IN (95793);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 665, `stat_type2` = 7, `stat_value2` = 760, `stat_type3` = 36, `stat_value3` = 337, `stat_type4` = 6, `stat_value4` = 542, `stat_type5` = 45, `stat_value5` = 546
WHERE `entry` IN (95794);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 285, `stat_type4` = 36, `stat_value4` = 285, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95797);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 306, `stat_type4` = 32, `stat_value4` = 217, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95801);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 838, `stat_type2` = 7, `stat_value2` = 1020, `stat_type3` = 31, `stat_value3` = 297, `stat_type4` = 32, `stat_value4` = 468, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95812);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 313, `stat_type4` = 36, `stat_value4` = 209, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95813);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 665, `stat_type2` = 7, `stat_value2` = 760, `stat_type3` = 6, `stat_value3` = 295, `stat_type4` = 36, `stat_value4` = 180, `stat_type5` = 45, `stat_value5` = 546
WHERE `entry` IN (95816);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 32, `stat_value3` = 269, `stat_type4` = 36, `stat_value4` = 207, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95818);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 36, `stat_value3` = 315, `stat_type4` = 6, `stat_value4` = 450, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95820);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 36, `stat_value3` = 241, `stat_type4` = 6, `stat_value4` = 282, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95840, 95916, 95925, 95941);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 36, `stat_value3` = 330, `stat_type4` = 6, `stat_value4` = 398, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95841, 95917, 95926, 95942);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 6, `stat_value3` = 379, `stat_type4` = 36, `stat_value4` = 385, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95842, 95918, 95927, 95943);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 36, `stat_value3` = 364, `stat_type4` = 32, `stat_value4` = 364, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95843, 95915, 95928, 95940);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 728, `stat_type2` = 7, `stat_value2` = 886, `stat_type3` = 6, `stat_value3` = 292, `stat_type4` = 36, `stat_value4` = 278, `stat_type5` = 45, `stat_value5` = 1013
WHERE `entry` IN (95844, 95919, 95929, 95944);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 36, `stat_value3` = 269, `stat_type4` = 32, `stat_value4` = 253, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95845, 95890, 95930, 95951, 95981);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 838, `stat_type2` = 7, `stat_value2` = 1020, `stat_type3` = 36, `stat_value3` = 347, `stat_type4` = 6, `stat_value4` = 381, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95846, 95931, 95952);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 36, `stat_value3` = 329, `stat_type4` = 32, `stat_value4` = 436, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95847, 95892, 95932, 95953, 95983);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 36, `stat_value3` = 389, `stat_type4` = 6, `stat_value4` = 339, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95848, 95933, 95950);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 728, `stat_type2` = 7, `stat_value2` = 886, `stat_type3` = 36, `stat_value3` = 298, `stat_type4` = 32, `stat_value4` = 272, `stat_type5` = 45, `stat_value5` = 1013
WHERE `entry` IN (95849, 95894, 95934, 95954, 95985);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 728, `stat_type2` = 7, `stat_value2` = 886, `stat_type3` = 31, `stat_value3` = 240, `stat_type4` = 36, `stat_value4` = 330, `stat_type5` = 45, `stat_value5` = 1013
WHERE `entry` IN (95863);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 728, `stat_type2` = 7, `stat_value2` = 886, `stat_type3` = 6, `stat_value3` = 321, `stat_type4` = 36, `stat_value4` = 249, `stat_type5` = 45, `stat_value5` = 1013
WHERE `entry` IN (95864);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 728, `stat_type2` = 7, `stat_value2` = 887, `stat_type3` = 36, `stat_value3` = 285, `stat_type4` = 32, `stat_value4` = 285, `stat_type5` = 45, `stat_value5` = 1013
WHERE `entry` IN (95865);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 728, `stat_type2` = 7, `stat_value2` = 886, `stat_type3` = 36, `stat_value3` = 570, `stat_type4` = 45, `stat_value4` = 1013, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (95869, 95872);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 728, `stat_type2` = 7, `stat_value2` = 886, `stat_type3` = 32, `stat_value3` = 279, `stat_type4` = 36, `stat_value4` = 291, `stat_type5` = 45, `stat_value5` = 1013
WHERE `entry` IN (95871);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 838, `stat_type2` = 7, `stat_value2` = 1020, `stat_type3` = 36, `stat_value3` = 347, `stat_type4` = 31, `stat_value4` = 381, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95891, 95982);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 837, `stat_type2` = 7, `stat_value2` = 1019, `stat_type3` = 36, `stat_value3` = 389, `stat_type4` = 31, `stat_value4` = 339, `stat_type5` = 45, `stat_value5` = 1165
WHERE `entry` IN (95893, 95984);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 31, `stat_value3` = 249, `stat_type4` = 32, `stat_value4` = 321, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95961);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 346, `stat_type4` = 36, `stat_value4` = 224, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95962);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 31, `stat_value3` = 296, `stat_type4` = 36, `stat_value4` = 393, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95963);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 665, `stat_type2` = 7, `stat_value2` = 760, `stat_type3` = 31, `stat_value3` = 253, `stat_type4` = 36, `stat_value4` = 222, `stat_type5` = 45, `stat_value5` = 546
WHERE `entry` IN (95964);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 36, `stat_value3` = 689, `stat_type4` = 45, `stat_value4` = 760, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (95965, 95968, 98138);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 372, `stat_type4` = 36, `stat_value4` = 317, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95966, 98139);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 36, `stat_value3` = 344, `stat_type4` = 32, `stat_value4` = 344, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95967);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 665, `stat_type2` = 7, `stat_value2` = 760, `stat_type3` = 6, `stat_value3` = 258, `stat_type4` = 36, `stat_value4` = 217, `stat_type5` = 45, `stat_value5` = 546
WHERE `entry` IN (95969);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 36, `stat_value3` = 236, `stat_type4` = 32, `stat_value4` = 334, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95971);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 36, `stat_value3` = 261, `stat_type4` = 32, `stat_value4` = 309, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95973);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 36, `stat_value3` = 285, `stat_type4` = 32, `stat_value4` = 285, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (95974);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 603, `stat_type2` = 7, `stat_value2` = 734, `stat_type3` = 31, `stat_value3` = 300, `stat_type4` = 36, `stat_value4` = 277, `stat_type5` = 45, `stat_value5` = 839
WHERE `entry` IN (96378);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 31, `stat_value3` = 341, `stat_type4` = 36, `stat_value4` = 504, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96379);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 805, `stat_type2` = 7, `stat_value2` = 980, `stat_type3` = 31, `stat_value3` = 305, `stat_type4` = 32, `stat_value4` = 325, `stat_type5` = 45, `stat_value5` = 1120
WHERE `entry` IN (96380);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 36, `stat_value3` = 454, `stat_type4` = 6, `stat_value4` = 350, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96381);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 735, `stat_type2` = 7, `stat_value2` = 840, `stat_type3` = 31, `stat_value3` = 259, `stat_type4` = 32, `stat_value4` = 292, `stat_type5` = 45, `stat_value5` = 604
WHERE `entry` IN (96382);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 735, `stat_type2` = 7, `stat_value2` = 840, `stat_type3` = 32, `stat_value3` = 192, `stat_type4` = 6, `stat_value4` = 254, `stat_type5` = 45, `stat_value5` = 604
WHERE `entry` IN (96383);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 1102, `stat_type2` = 45, `stat_value2` = 1522, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (96385, 96558, 96561);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 224, `stat_type4` = 32, `stat_value4` = 274, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96386);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 432, `stat_type4` = 36, `stat_value4` = 328, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96387);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 32, `stat_value3` = 324, `stat_type4` = 36, `stat_value4` = 480, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96388);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 32, `stat_value3` = 451, `stat_type4` = 36, `stat_value4` = 354, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96399);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 249, `stat_type4` = 36, `stat_value4` = 249, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96400);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 735, `stat_type2` = 7, `stat_value2` = 840, `stat_type3` = 6, `stat_value3` = 231, `stat_type4` = 36, `stat_value4` = 294, `stat_type5` = 45, `stat_value5` = 604
WHERE `entry` IN (96402);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 734, `stat_type2` = 7, `stat_value2` = 839, `stat_type3` = 6, `stat_value3` = 330, `stat_type4` = 36, `stat_value4` = 220, `stat_type5` = 45, `stat_value5` = 603
WHERE `entry` IN (96403);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 36, `stat_value3` = 405, `stat_type4` = 32, `stat_value4` = 441, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96405);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 805, `stat_type2` = 7, `stat_value2` = 980, `stat_type3` = 6, `stat_value3` = 368, `stat_type4` = 36, `stat_value4` = 262, `stat_type5` = 45, `stat_value5` = 1120
WHERE `entry` IN (96406);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 36, `stat_value3` = 423, `stat_type4` = 32, `stat_value4` = 423, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96407);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 32, `stat_value3` = 299, `stat_type4` = 36, `stat_value4` = 199, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96408);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 425, `stat_type4` = 32, `stat_value4` = 336, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96411);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 32, `stat_value3` = 428, `stat_type4` = 31, `stat_value4` = 377, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96412);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 6, `stat_value3` = 324, `stat_type4` = 36, `stat_value4` = 480, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96415);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 36, `stat_value3` = 299, `stat_type4` = 31, `stat_value4` = 199, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96417, 96452);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 32, `stat_value3` = 284, `stat_type4` = 36, `stat_value4` = 214, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96432);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 6, `stat_value3` = 466, `stat_type4` = 32, `stat_value4` = 339, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96433);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 32, `stat_value3` = 289, `stat_type4` = 36, `stat_value4` = 289, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96434);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 735, `stat_type2` = 7, `stat_value2` = 840, `stat_type3` = 36, `stat_value3` = 236, `stat_type4` = 32, `stat_value4` = 210, `stat_type5` = 45, `stat_value5` = 604
WHERE `entry` IN (96435);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 735, `stat_type2` = 7, `stat_value2` = 840, `stat_type3` = 36, `stat_value3` = 425, `stat_type4` = 6, `stat_value4` = 547, `stat_type5` = 45, `stat_value5` = 604
WHERE `entry` IN (96436);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 269, `stat_type4` = 36, `stat_value4` = 229, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96437);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 6, `stat_value3` = 403, `stat_type4` = 36, `stat_value4` = 403, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96438, 96532, 96536, 96565);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 805, `stat_type2` = 7, `stat_value2` = 980, `stat_type3` = 6, `stat_value3` = 375, `stat_type4` = 36, `stat_value4` = 255, `stat_type5` = 45, `stat_value5` = 1120
WHERE `entry` IN (96439);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 336, `stat_type4` = 36, `stat_value4` = 294, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96440);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 258, `stat_type4` = 32, `stat_value4` = 319, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96441);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 31, `stat_value3` = 385, `stat_type4` = 32, `stat_value4` = 376, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96450);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 805, `stat_type2` = 7, `stat_value2` = 980, `stat_type3` = 6, `stat_value3` = 308, `stat_type4` = 32, `stat_value4` = 321, `stat_type5` = 45, `stat_value5` = 1120
WHERE `entry` IN (96451);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 735, `stat_type2` = 7, `stat_value2` = 840, `stat_type3` = 31, `stat_value3` = 263, `stat_type4` = 32, `stat_value4` = 263, `stat_type5` = 45, `stat_value5` = 604
WHERE `entry` IN (96453);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 31, `stat_value3` = 279, `stat_type4` = 32, `stat_value4` = 245, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96454);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 925, `stat_type2` = 7, `stat_value2` = 1126, `stat_type3` = 6, `stat_value3` = 448, `stat_type4` = 32, `stat_value4` = 357, `stat_type5` = 45, `stat_value5` = 1287
WHERE `entry` IN (96457);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 322, `stat_type4` = 36, `stat_value4` = 308, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96458);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 6, `stat_value3` = 471, `stat_type4` = 36, `stat_value4` = 333, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96459);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 377, `stat_type4` = 36, `stat_value4` = 384, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96460);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 31, `stat_value3` = 350, `stat_type4` = 36, `stat_value4` = 280, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96462);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 266, `stat_type4` = 36, `stat_value4` = 311, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96466);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 6, `stat_value3` = 501, `stat_type4` = 36, `stat_value4` = 304, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96467);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 31, `stat_value3` = 250, `stat_type4` = 36, `stat_value4` = 327, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96482);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 36, `stat_value3` = 332, `stat_type4` = 32, `stat_value4` = 513, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96483);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 805, `stat_type2` = 7, `stat_value2` = 980, `stat_type3` = 36, `stat_value3` = 328, `stat_type4` = 32, `stat_value4` = 302, `stat_type5` = 45, `stat_value5` = 1120
WHERE `entry` IN (96484);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 735, `stat_type2` = 7, `stat_value2` = 840, `stat_type3` = 36, `stat_value3` = 233, `stat_type4` = 32, `stat_value4` = 213, `stat_type5` = 45, `stat_value5` = 604
WHERE `entry` IN (96485);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 735, `stat_type2` = 7, `stat_value2` = 840, `stat_type3` = 6, `stat_value3` = 317, `stat_type4` = 32, `stat_value4` = 234, `stat_type5` = 45, `stat_value5` = 604
WHERE `entry` IN (96486);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 417, `stat_type4` = 32, `stat_value4` = 344, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96488);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 603, `stat_type2` = 7, `stat_value2` = 734, `stat_type3` = 6, `stat_value3` = 294, `stat_type4` = 36, `stat_value4` = 204, `stat_type5` = 45, `stat_value5` = 839
WHERE `entry` IN (96489);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 327, `stat_type4` = 36, `stat_value4` = 250, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96490, 96563);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 32, `stat_value3` = 395, `stat_type4` = 36, `stat_value4` = 450, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96491);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 32, `stat_value3` = 420, `stat_type4` = 36, `stat_value4` = 385, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96503);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 321, `stat_type4` = 32, `stat_value4` = 257, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96504);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 6, `stat_value3` = 423, `stat_type4` = 32, `stat_value4` = 423, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96505);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 32, `stat_value3` = 254, `stat_type4` = 36, `stat_value4` = 244, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96506);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 6, `stat_value3` = 468, `stat_type4` = 32, `stat_value4` = 377, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96508);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 244, `stat_type4` = 36, `stat_value4` = 254, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96510);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 805, `stat_type2` = 7, `stat_value2` = 980, `stat_type3` = 6, `stat_value3` = 381, `stat_type4` = 36, `stat_value4` = 249, `stat_type5` = 45, `stat_value5` = 1120
WHERE `entry` IN (96511);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 735, `stat_type2` = 7, `stat_value2` = 840, `stat_type3` = 36, `stat_value3` = 242, `stat_type4` = 6, `stat_value4` = 204, `stat_type5` = 45, `stat_value5` = 604
WHERE `entry` IN (96517);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 296, `stat_type4` = 32, `stat_value4` = 282, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96520);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 6, `stat_value3` = 441, `stat_type4` = 36, `stat_value4` = 405, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96521);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 301, `stat_type4` = 32, `stat_value4` = 329, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96526);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 6, `stat_value3` = 468, `stat_type4` = 36, `stat_value4` = 377, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96527);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 31, `stat_value3` = 337, `stat_type4` = 36, `stat_value4` = 424, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96528);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 735, `stat_type2` = 7, `stat_value2` = 840, `stat_type3` = 36, `stat_value3` = 223, `stat_type4` = 32, `stat_value4` = 328, `stat_type5` = 45, `stat_value5` = 604
WHERE `entry` IN (96529);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 313, `stat_type4` = 36, `stat_value4` = 212, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96530);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 735, `stat_type2` = 7, `stat_value2` = 840, `stat_type3` = 6, `stat_value3` = 251, `stat_type4` = 32, `stat_value4` = 274, `stat_type5` = 45, `stat_value5` = 604
WHERE `entry` IN (96537);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 735, `stat_type2` = 7, `stat_value2` = 840, `stat_type3` = 36, `stat_value3` = 383, `stat_type4` = 6, `stat_value4` = 588, `stat_type5` = 45, `stat_value5` = 604
WHERE `entry` IN (96538);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 315, `stat_type4` = 36, `stat_value4` = 315, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96541);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 337, `stat_type4` = 32, `stat_value4` = 240, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96545);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 31, `stat_value3` = 331, `stat_type4` = 32, `stat_value4` = 514, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96556);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 6, `stat_value3` = 346, `stat_type4` = 36, `stat_value4` = 231, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96557);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 734, `stat_type2` = 7, `stat_value2` = 839, `stat_type3` = 6, `stat_value3` = 322, `stat_type4` = 36, `stat_value4` = 202, `stat_type5` = 45, `stat_value5` = 603
WHERE `entry` IN (96560);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 32, `stat_value3` = 296, `stat_type4` = 36, `stat_value4` = 229, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96562);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 36, `stat_value3` = 350, `stat_type4` = 6, `stat_value4` = 495, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96564);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 604, `stat_type2` = 7, `stat_value2` = 735, `stat_type3` = 36, `stat_value3` = 268, `stat_type4` = 6, `stat_value4` = 310, `stat_type5` = 45, `stat_value5` = 840
WHERE `entry` IN (96584, 96660, 96669, 96685);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 36, `stat_value3` = 366, `stat_type4` = 6, `stat_value4` = 438, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96585, 96661, 96670, 96686);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 6, `stat_value3` = 425, `stat_type4` = 36, `stat_value4` = 420, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96586, 96662, 96671, 96687);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 925, `stat_type2` = 7, `stat_value2` = 1126, `stat_type3` = 36, `stat_value3` = 402, `stat_type4` = 32, `stat_value4` = 402, `stat_type5` = 45, `stat_value5` = 1287
WHERE `entry` IN (96587, 96659, 96672, 96684);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 805, `stat_type2` = 7, `stat_value2` = 980, `stat_type3` = 6, `stat_value3` = 322, `stat_type4` = 36, `stat_value4` = 308, `stat_type5` = 45, `stat_value5` = 1120
WHERE `entry` IN (96588, 96663, 96673, 96688);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 603, `stat_type2` = 7, `stat_value2` = 734, `stat_type3` = 36, `stat_value3` = 298, `stat_type4` = 32, `stat_value4` = 279, `stat_type5` = 45, `stat_value5` = 839
WHERE `entry` IN (96589, 96634, 96674, 96695, 96725);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 36, `stat_value3` = 385, `stat_type4` = 6, `stat_value4` = 420, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96590, 96675, 96696);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 36, `stat_value3` = 370, `stat_type4` = 32, `stat_value4` = 475, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96591, 96636, 96676, 96697, 96727);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 36, `stat_value3` = 429, `stat_type4` = 6, `stat_value4` = 375, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96592, 96677, 96694);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 805, `stat_type2` = 7, `stat_value2` = 980, `stat_type3` = 36, `stat_value3` = 329, `stat_type4` = 32, `stat_value4` = 301, `stat_type5` = 45, `stat_value5` = 1120
WHERE `entry` IN (96593, 96638, 96678, 96698, 96729);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 805, `stat_type2` = 7, `stat_value2` = 980, `stat_type3` = 31, `stat_value3` = 265, `stat_type4` = 36, `stat_value4` = 365, `stat_type5` = 45, `stat_value5` = 1120
WHERE `entry` IN (96607);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 805, `stat_type2` = 7, `stat_value2` = 979, `stat_type3` = 6, `stat_value3` = 355, `stat_type4` = 36, `stat_value4` = 275, `stat_type5` = 45, `stat_value5` = 1119
WHERE `entry` IN (96608);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 805, `stat_type2` = 7, `stat_value2` = 980, `stat_type3` = 36, `stat_value3` = 315, `stat_type4` = 32, `stat_value4` = 315, `stat_type5` = 45, `stat_value5` = 1120
WHERE `entry` IN (96609);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 805, `stat_type2` = 7, `stat_value2` = 980, `stat_type3` = 36, `stat_value3` = 630, `stat_type4` = 45, `stat_value4` = 1120, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (96613, 96616);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 805, `stat_type2` = 7, `stat_value2` = 980, `stat_type3` = 32, `stat_value3` = 308, `stat_type4` = 36, `stat_value4` = 321, `stat_type5` = 45, `stat_value5` = 1120
WHERE `entry` IN (96615);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 36, `stat_value3` = 385, `stat_type4` = 31, `stat_value4` = 420, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96635, 96726);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 926, `stat_type2` = 7, `stat_value2` = 1127, `stat_type3` = 36, `stat_value3` = 429, `stat_type4` = 31, `stat_value4` = 375, `stat_type5` = 45, `stat_value5` = 1288
WHERE `entry` IN (96637, 96728);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 818, `stat_type2` = 7, `stat_value2` = 996, `stat_type3` = 31, `stat_value3` = 301, `stat_type4` = 36, `stat_value4` = 446, `stat_type5` = 45, `stat_value5` = 1139
WHERE `entry` IN (96751);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 712, `stat_type2` = 7, `stat_value2` = 867, `stat_type3` = 31, `stat_value3` = 269, `stat_type4` = 32, `stat_value4` = 288, `stat_type5` = 45, `stat_value5` = 990
WHERE `entry` IN (96752);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 819, `stat_type2` = 7, `stat_value2` = 997, `stat_type3` = 36, `stat_value3` = 402, `stat_type4` = 6, `stat_value4` = 310, `stat_type5` = 45, `stat_value5` = 1139
WHERE `entry` IN (96753);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 198, `stat_type4` = 32, `stat_value4` = 243, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (96758);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 387, `stat_type4` = 36, `stat_value4` = 294, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (96759);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 818, `stat_type2` = 7, `stat_value2` = 996, `stat_type3` = 32, `stat_value3` = 287, `stat_type4` = 36, `stat_value4` = 425, `stat_type5` = 45, `stat_value5` = 1139
WHERE `entry` IN (96760);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 221, `stat_type4` = 36, `stat_value4` = 221, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (96772);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 657, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 6, `stat_value3` = 207, `stat_type4` = 36, `stat_value4` = 263, `stat_type5` = 45, `stat_value5` = 540
WHERE `entry` IN (96774);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 819, `stat_type2` = 7, `stat_value2` = 997, `stat_type3` = 36, `stat_value3` = 358, `stat_type4` = 32, `stat_value4` = 390, `stat_type5` = 45, `stat_value5` = 1139
WHERE `entry` IN (96777);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 712, `stat_type2` = 7, `stat_value2` = 867, `stat_type3` = 6, `stat_value3` = 325, `stat_type4` = 36, `stat_value4` = 232, `stat_type5` = 45, `stat_value5` = 991
WHERE `entry` IN (96778);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 818, `stat_type2` = 7, `stat_value2` = 996, `stat_type3` = 6, `stat_value3` = 287, `stat_type4` = 36, `stat_value4` = 425, `stat_type5` = 45, `stat_value5` = 1139
WHERE `entry` IN (96787);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 32, `stat_value3` = 251, `stat_type4` = 36, `stat_value4` = 190, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (96804);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 650, `stat_type2` = 7, `stat_value2` = 743, `stat_type3` = 36, `stat_value3` = 377, `stat_type4` = 6, `stat_value4` = 482, `stat_type5` = 45, `stat_value5` = 534
WHERE `entry` IN (96808);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 241, `stat_type4` = 36, `stat_value4` = 205, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (96809);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 818, `stat_type2` = 7, `stat_value2` = 996, `stat_type3` = 6, `stat_value3` = 356, `stat_type4` = 36, `stat_value4` = 356, `stat_type5` = 45, `stat_value5` = 1139
WHERE `entry` IN (96810, 96904, 96937);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 712, `stat_type2` = 7, `stat_value2` = 866, `stat_type3` = 6, `stat_value3` = 331, `stat_type4` = 36, `stat_value4` = 226, `stat_type5` = 45, `stat_value5` = 990
WHERE `entry` IN (96811);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 297, `stat_type4` = 36, `stat_value4` = 260, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (96812);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 229, `stat_type4` = 32, `stat_value4` = 282, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (96813);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 712, `stat_type2` = 7, `stat_value2` = 867, `stat_type3` = 6, `stat_value3` = 273, `stat_type4` = 32, `stat_value4` = 284, `stat_type5` = 45, `stat_value5` = 990
WHERE `entry` IN (96823);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 31, `stat_value3` = 247, `stat_type4` = 32, `stat_value4` = 217, `stat_type5` = 45, `stat_value5` = 742
WHERE `entry` IN (96826);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 818, `stat_type2` = 7, `stat_value2` = 996, `stat_type3` = 6, `stat_value3` = 395, `stat_type4` = 32, `stat_value4` = 316, `stat_type5` = 45, `stat_value5` = 1139
WHERE `entry` IN (96829);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 284, `stat_type4` = 36, `stat_value4` = 272, `stat_type5` = 45, `stat_value5` = 742
WHERE `entry` IN (96830);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 819, `stat_type2` = 7, `stat_value2` = 997, `stat_type3` = 6, `stat_value3` = 417, `stat_type4` = 36, `stat_value4` = 295, `stat_type5` = 45, `stat_value5` = 1139
WHERE `entry` IN (96831);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 337, `stat_type4` = 36, `stat_value4` = 343, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (96832);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 235, `stat_type4` = 36, `stat_value4` = 276, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (96838);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 819, `stat_type2` = 7, `stat_value2` = 997, `stat_type3` = 6, `stat_value3` = 442, `stat_type4` = 36, `stat_value4` = 270, `stat_type5` = 45, `stat_value5` = 1139
WHERE `entry` IN (96839);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 819, `stat_type2` = 7, `stat_value2` = 997, `stat_type3` = 36, `stat_value3` = 293, `stat_type4` = 32, `stat_value4` = 454, `stat_type5` = 45, `stat_value5` = 1139
WHERE `entry` IN (96855);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 373, `stat_type4` = 32, `stat_value4` = 308, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (96860);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 260, `stat_type4` = 36, `stat_value4` = 181, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (96861);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 290, `stat_type4` = 36, `stat_value4` = 221, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (96862, 96935);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 818, `stat_type2` = 7, `stat_value2` = 996, `stat_type3` = 32, `stat_value3` = 350, `stat_type4` = 36, `stat_value4` = 398, `stat_type5` = 45, `stat_value5` = 1139
WHERE `entry` IN (96863);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 819, `stat_type2` = 7, `stat_value2` = 997, `stat_type3` = 36, `stat_value3` = 712, `stat_type4` = 45, `stat_value4` = 1139, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (96881);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 216, `stat_type4` = 36, `stat_value4` = 225, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (96882);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 712, `stat_type2` = 7, `stat_value2` = 867, `stat_type3` = 6, `stat_value3` = 337, `stat_type4` = 36, `stat_value4` = 220, `stat_type5` = 45, `stat_value5` = 991
WHERE `entry` IN (96883);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 6, `stat_value3` = 262, `stat_type4` = 32, `stat_value4` = 249, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (96892);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 828, `stat_type2` = 7, `stat_value2` = 1008, `stat_type3` = 6, `stat_value3` = 394, `stat_type4` = 36, `stat_value4` = 362, `stat_type5` = 45, `stat_value5` = 1152
WHERE `entry` IN (96893);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 6, `stat_value3` = 280, `stat_type4` = 36, `stat_value4` = 190, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (96902);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 657, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 36, `stat_value3` = 343, `stat_type4` = 6, `stat_value4` = 525, `stat_type5` = 45, `stat_value5` = 540
WHERE `entry` IN (96910);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 534, `stat_type2` = 7, `stat_value2` = 650, `stat_type3` = 32, `stat_value3` = 262, `stat_type4` = 36, `stat_value4` = 202, `stat_type5` = 45, `stat_value5` = 743
WHERE `entry` IN (96934);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 720, `stat_type2` = 7, `stat_value2` = 876, `stat_type3` = 36, `stat_value3` = 563, `stat_type4` = 45, `stat_value4` = 1002, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (96988);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 36, `stat_value3` = 235, `stat_type4` = 32, `stat_value4` = 329, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (97087);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 657, `stat_type3` = 36, `stat_value3` = 258, `stat_type4` = 32, `stat_value4` = 305, `stat_type5` = 45, `stat_value5` = 751
WHERE `entry` IN (97089);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 540, `stat_type2` = 7, `stat_value2` = 658, `stat_type3` = 36, `stat_value3` = 282, `stat_type4` = 32, `stat_value4` = 282, `stat_type5` = 45, `stat_value5` = 752
WHERE `entry` IN (97090);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 399, `stat_type4` = 32, `stat_value4` = 290, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (98140);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 6, `stat_value3` = 379, `stat_type4` = 36, `stat_value4` = 310, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (98142);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 546, `stat_type2` = 7, `stat_value2` = 665, `stat_type3` = 31, `stat_value3` = 358, `stat_type4` = 32, `stat_value4` = 331, `stat_type5` = 45, `stat_value5` = 760
WHERE `entry` IN (98144);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 849, `stat_type2` = 7, `stat_value2` = 1034, `stat_type3` = 6, `stat_value3` = 411, `stat_type4` = 36, `stat_value4` = 328, `stat_type5` = 45, `stat_value5` = 1182
WHERE `entry` IN (98979, 98989, 99011, 99013, 99015, 99024);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 849, `stat_type2` = 7, `stat_value2` = 1034, `stat_type3` = 6, `stat_value3` = 430, `stat_type4` = 36, `stat_value4` = 346, `stat_type5` = 45, `stat_value5` = 1182
WHERE `entry` IN (98980, 98990, 99014, 99025, 99090);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 6, `stat_value3` = 271, `stat_type4` = 36, `stat_value4` = 259, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (98982, 98988, 99012, 99023);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 738, `stat_type2` = 7, `stat_value2` = 899, `stat_type3` = 6, `stat_value3` = 321, `stat_type4` = 36, `stat_value4` = 256, `stat_type5` = 45, `stat_value5` = 1027
WHERE `entry` IN (98991, 99016, 99018, 99076);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 32, `stat_value3` = 271, `stat_type4` = 36, `stat_value4` = 259, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (98994, 99083);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 850, `stat_type2` = 7, `stat_value2` = 1034, `stat_type3` = 36, `stat_value3` = 428, `stat_type4` = 32, `stat_value4` = 311, `stat_type5` = 45, `stat_value5` = 1182
WHERE `entry` IN (98995);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 849, `stat_type2` = 7, `stat_value2` = 1034, `stat_type3` = 36, `stat_value3` = 354, `stat_type4` = 32, `stat_value4` = 421, `stat_type5` = 45, `stat_value5` = 1182
WHERE `entry` IN (98996, 99021, 99055, 99077);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 849, `stat_type2` = 7, `stat_value2` = 1034, `stat_type3` = 36, `stat_value3` = 739, `stat_type4` = 45, `stat_value4` = 1182, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (98997, 99054, 105149);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 739, `stat_type2` = 7, `stat_value2` = 899, `stat_type3` = 36, `stat_value3` = 354, `stat_type4` = 32, `stat_value4` = 224, `stat_type5` = 45, `stat_value5` = 1028
WHERE `entry` IN (98998, 99005, 99045, 99079, 99091);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 849, `stat_type2` = 7, `stat_value2` = 1034, `stat_type3` = 6, `stat_value3` = 369, `stat_type4` = 36, `stat_value4` = 369, `stat_type5` = 45, `stat_value5` = 1182
WHERE `entry` IN (99003, 99017, 104978);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 849, `stat_type2` = 7, `stat_value2` = 1034, `stat_type3` = 36, `stat_value3` = 394, `stat_type4` = 32, `stat_value4` = 345, `stat_type5` = 45, `stat_value5` = 1182
WHERE `entry` IN (99004, 99056, 99078, 99087);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 36, `stat_value3` = 530, `stat_type4` = 45, `stat_value4` = 771, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (99019, 99053, 99088, 105133);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 849, `stat_type2` = 7, `stat_value2` = 1034, `stat_type3` = 36, `stat_value3` = 436, `stat_type4` = 32, `stat_value4` = 303, `stat_type5` = 45, `stat_value5` = 1182
WHERE `entry` IN (99020, 99084);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 850, `stat_type2` = 7, `stat_value2` = 1034, `stat_type3` = 36, `stat_value3` = 739, `stat_type4` = 45, `stat_value4` = 1182, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (99089);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 616, `stat_type2` = 7, `stat_value2` = 750, `stat_type3` = 36, `stat_value3` = 590, `stat_type4` = 45, `stat_value4` = 858, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (99092, 99096, 99121, 103819);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 945, `stat_type2` = 7, `stat_value2` = 1151, `stat_type3` = 36, `stat_value3` = 822, `stat_type4` = 45, `stat_value4` = 1315, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (99093);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 945, `stat_type2` = 7, `stat_value2` = 1151, `stat_type3` = 6, `stat_value3` = 478, `stat_type4` = 36, `stat_value4` = 386, `stat_type5` = 45, `stat_value5` = 1315
WHERE `entry` IN (99094, 99099, 99118, 99124, 99171);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 822, `stat_type2` = 7, `stat_value2` = 1001, `stat_type3` = 36, `stat_value3` = 392, `stat_type4` = 32, `stat_value4` = 252, `stat_type5` = 45, `stat_value5` = 1144
WHERE `entry` IN (99095, 99111, 99153, 99169, 99205);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 946, `stat_type2` = 7, `stat_value2` = 1151, `stat_type3` = 36, `stat_value3` = 822, `stat_type4` = 45, `stat_value4` = 1316, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (99097, 99177, 103901);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 946, `stat_type2` = 7, `stat_value2` = 1151, `stat_type3` = 36, `stat_value3` = 395, `stat_type4` = 32, `stat_value4` = 468, `stat_type5` = 45, `stat_value5` = 1316
WHERE `entry` IN (99098, 99123, 99162, 99176);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 822, `stat_type2` = 7, `stat_value2` = 1001, `stat_type3` = 6, `stat_value3` = 357, `stat_type4` = 36, `stat_value4` = 287, `stat_type5` = 45, `stat_value5` = 1144
WHERE `entry` IN (99100, 99120, 99125, 99173);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 946, `stat_type2` = 7, `stat_value2` = 1151, `stat_type3` = 36, `stat_value3` = 438, `stat_type4` = 32, `stat_value4` = 384, `stat_type5` = 45, `stat_value5` = 1316
WHERE `entry` IN (99106, 99110, 99152, 99204);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 946, `stat_type2` = 7, `stat_value2` = 1151, `stat_type3` = 6, `stat_value3` = 456, `stat_type4` = 36, `stat_value4` = 366, `stat_type5` = 45, `stat_value5` = 1316
WHERE `entry` IN (99107, 99109, 99117, 99135, 99172, 99178);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 616, `stat_type2` = 7, `stat_value2` = 750, `stat_type3` = 6, `stat_value3` = 303, `stat_type4` = 36, `stat_value4` = 287, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (99108, 99131, 99134, 99185);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 946, `stat_type2` = 7, `stat_value2` = 1151, `stat_type3` = 6, `stat_value3` = 411, `stat_type4` = 36, `stat_value4` = 411, `stat_type5` = 45, `stat_value5` = 1316
WHERE `entry` IN (99119, 99133, 103876);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 946, `stat_type2` = 7, `stat_value2` = 1151, `stat_type3` = 36, `stat_value3` = 483, `stat_type4` = 32, `stat_value4` = 339, `stat_type5` = 45, `stat_value5` = 1316
WHERE `entry` IN (99122, 99161);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 616, `stat_type2` = 7, `stat_value2` = 750, `stat_type3` = 32, `stat_value3` = 303, `stat_type4` = 36, `stat_value4` = 287, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (99160, 99174);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 945, `stat_type2` = 7, `stat_value2` = 1151, `stat_type3` = 36, `stat_value3` = 474, `stat_type4` = 32, `stat_value4` = 348, `stat_type5` = 45, `stat_value5` = 1315
WHERE `entry` IN (99175);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 966, `stat_type2` = 7, `stat_value2` = 1176, `stat_type3` = 36, `stat_value3` = 840, `stat_type4` = 45, `stat_value4` = 1344, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (99332, 99425, 99427, 104651);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 966, `stat_type2` = 7, `stat_value2` = 1176, `stat_type3` = 6, `stat_value3` = 488, `stat_type4` = 36, `stat_value4` = 394, `stat_type5` = 45, `stat_value5` = 1344
WHERE `entry` IN (99333, 99354, 99367, 99377, 99429);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 840, `stat_type2` = 7, `stat_value2` = 1023, `stat_type3` = 36, `stat_value3` = 399, `stat_type4` = 32, `stat_value4` = 258, `stat_type5` = 45, `stat_value5` = 1169
WHERE `entry` IN (99334, 99363, 99401, 99417, 99428);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 966, `stat_type2` = 7, `stat_value2` = 1176, `stat_type3` = 36, `stat_value3` = 448, `stat_type4` = 32, `stat_value4` = 393, `stat_type5` = 45, `stat_value5` = 1344
WHERE `entry` IN (99344, 99362, 99400, 99416);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 36, `stat_value3` = 603, `stat_type4` = 45, `stat_value4` = 876, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (99345, 99359, 99424, 104635);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 840, `stat_type2` = 7, `stat_value2` = 1023, `stat_type3` = 6, `stat_value3` = 364, `stat_type4` = 36, `stat_value4` = 293, `stat_type5` = 45, `stat_value5` = 1169
WHERE `entry` IN (99346, 99358, 99378, 99431);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 966, `stat_type2` = 7, `stat_value2` = 1176, `stat_type3` = 6, `stat_value3` = 466, `stat_type4` = 36, `stat_value4` = 374, `stat_type5` = 45, `stat_value5` = 1344
WHERE `entry` IN (99351, 99353, 99366, 99376, 99430, 99436);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 6, `stat_value3` = 309, `stat_type4` = 36, `stat_value4` = 293, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (99352, 99365, 99375, 99435);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 966, `stat_type2` = 7, `stat_value2` = 1176, `stat_type3` = 6, `stat_value3` = 420, `stat_type4` = 36, `stat_value4` = 420, `stat_type5` = 45, `stat_value5` = 1344
WHERE `entry` IN (99357, 99374, 104480);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 966, `stat_type2` = 7, `stat_value2` = 1176, `stat_type3` = 36, `stat_value3` = 493, `stat_type4` = 32, `stat_value4` = 347, `stat_type5` = 45, `stat_value5` = 1344
WHERE `entry` IN (99360, 99398);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 966, `stat_type2` = 7, `stat_value2` = 1176, `stat_type3` = 36, `stat_value3` = 404, `stat_type4` = 32, `stat_value4` = 478, `stat_type5` = 45, `stat_value5` = 1344
WHERE `entry` IN (99361, 99399, 99426, 99434);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 32, `stat_value3` = 309, `stat_type4` = 36, `stat_value4` = 293, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (99397, 99432);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 966, `stat_type2` = 7, `stat_value2` = 1176, `stat_type3` = 36, `stat_value3` = 484, `stat_type4` = 32, `stat_value4` = 356, `stat_type5` = 45, `stat_value5` = 1344
WHERE `entry` IN (99433);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 36, `stat_value3` = 534, `stat_type4` = 45, `stat_value4` = 777, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (99567, 99580, 99586);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 857, `stat_type2` = 7, `stat_value2` = 1043, `stat_type3` = 36, `stat_value3` = 745, `stat_type4` = 45, `stat_value4` = 1192, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (99568, 99620, 104900);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 857, `stat_type2` = 7, `stat_value2` = 1043, `stat_type3` = 36, `stat_value3` = 358, `stat_type4` = 32, `stat_value4` = 425, `stat_type5` = 45, `stat_value5` = 1192
WHERE `entry` IN (99569, 99588, 99619, 99657);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 857, `stat_type2` = 7, `stat_value2` = 1043, `stat_type3` = 36, `stat_value3` = 397, `stat_type4` = 32, `stat_value4` = 348, `stat_type5` = 45, `stat_value5` = 1192
WHERE `entry` IN (99570, 99579, 99627, 99658);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 32, `stat_value3` = 274, `stat_type4` = 36, `stat_value4` = 260, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (99575, 99617);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 857, `stat_type2` = 7, `stat_value2` = 1043, `stat_type3` = 36, `stat_value3` = 439, `stat_type4` = 32, `stat_value4` = 306, `stat_type5` = 45, `stat_value5` = 1192
WHERE `entry` IN (99576, 99587);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 857, `stat_type2` = 7, `stat_value2` = 1043, `stat_type3` = 6, `stat_value3` = 433, `stat_type4` = 36, `stat_value4` = 349, `stat_type5` = 45, `stat_value5` = 1192
WHERE `entry` IN (99581, 99592, 99613, 99646, 99666);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 857, `stat_type2` = 7, `stat_value2` = 1043, `stat_type3` = 6, `stat_value3` = 414, `stat_type4` = 36, `stat_value4` = 331, `stat_type5` = 45, `stat_value5` = 1192
WHERE `entry` IN (99582, 99591, 99612, 99636, 99638, 99665);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 745, `stat_type2` = 7, `stat_value2` = 907, `stat_type3` = 6, `stat_value3` = 323, `stat_type4` = 36, `stat_value4` = 259, `stat_type5` = 45, `stat_value5` = 1036
WHERE `entry` IN (99583, 99585, 99614, 99656);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 856, `stat_type2` = 7, `stat_value2` = 1042, `stat_type3` = 6, `stat_value3` = 372, `stat_type4` = 36, `stat_value4` = 372, `stat_type5` = 45, `stat_value5` = 1191
WHERE `entry` IN (99584, 99626, 104729);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 6, `stat_value3` = 274, `stat_type4` = 36, `stat_value4` = 260, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (99590, 99611, 99637, 99648);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 745, `stat_type2` = 7, `stat_value2` = 907, `stat_type3` = 36, `stat_value3` = 356, `stat_type4` = 32, `stat_value4` = 227, `stat_type5` = 45, `stat_value5` = 1037
WHERE `entry` IN (99601, 99621, 99628, 99647, 99659);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 857, `stat_type2` = 7, `stat_value2` = 1043, `stat_type3` = 36, `stat_value3` = 430, `stat_type4` = 32, `stat_value4` = 314, `stat_type5` = 45, `stat_value5` = 1192
WHERE `entry` IN (99618);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 856, `stat_type2` = 7, `stat_value2` = 1042, `stat_type3` = 36, `stat_value3` = 745, `stat_type4` = 45, `stat_value4` = 1191, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (99645);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 638, `stat_type2` = 7, `stat_value2` = 777, `stat_type3` = 6, `stat_value3` = 269, `stat_type4` = 32, `stat_value4` = 286, `stat_type5` = 45, `stat_value5` = 888
WHERE `entry` IN (100952);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 416, `stat_type2` = 7, `stat_value2` = 507, `stat_type3` = 6, `stat_value3` = 195, `stat_type4` = 32, `stat_value4` = 239, `stat_type5` = 45, `stat_value5` = 579
WHERE `entry` IN (100953);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 416, `stat_type2` = 7, `stat_value2` = 507, `stat_type3` = 6, `stat_value3` = 162, `stat_type4` = 36, `stat_value4` = 182, `stat_type5` = 45, `stat_value5` = 579
WHERE `entry` IN (100956);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 638, `stat_type2` = 7, `stat_value2` = 777, `stat_type3` = 6, `stat_value3` = 272, `stat_type4` = 32, `stat_value4` = 283, `stat_type5` = 45, `stat_value5` = 888
WHERE `entry` IN (100957);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 416, `stat_type2` = 7, `stat_value2` = 507, `stat_type3` = 6, `stat_value3` = 231, `stat_type4` = 36, `stat_value4` = 167, `stat_type5` = 45, `stat_value5` = 579
WHERE `entry` IN (100962);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 760, `stat_type2` = 45, `stat_value2` = 1050, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (100963);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 417, `stat_type2` = 7, `stat_value2` = 507, `stat_type3` = 6, `stat_value3` = 148, `stat_type4` = 32, `stat_value4` = 196, `stat_type5` = 45, `stat_value5` = 580
WHERE `entry` IN (100964);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 638, `stat_type2` = 7, `stat_value2` = 777, `stat_type3` = 36, `stat_value3` = 555, `stat_type4` = 45, `stat_value4` = 888, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (100971);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 555, `stat_type2` = 7, `stat_value2` = 676, `stat_type3` = 36, `stat_value3` = 434, `stat_type4` = 45, `stat_value4` = 772, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (100972);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 416, `stat_type2` = 7, `stat_value2` = 507, `stat_type3` = 6, `stat_value3` = 195, `stat_type4` = 36, `stat_value4` = 239, `stat_type5` = 45, `stat_value5` = 579
WHERE `entry` IN (100974);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 416, `stat_type2` = 7, `stat_value2` = 507, `stat_type3` = 6, `stat_value3` = 268, `stat_type4` = 36, `stat_value4` = 257, `stat_type5` = 45, `stat_value5` = 579
WHERE `entry` IN (100975);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 1126, `stat_type2` = 45, `stat_value2` = 1555, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (102309);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 253, `stat_type4` = 36, `stat_value4` = 275, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (102615, 102657, 102722, 102774);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 36, `stat_value3` = 370, `stat_type4` = 32, `stat_value4` = 326, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (102620, 102638);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 36, `stat_value3` = 773, `stat_type4` = 45, `stat_value4` = 1179, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (102621, 102648, 102755, 102767, 102781);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 370, `stat_type4` = 36, `stat_value4` = 326, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (102623, 102639, 102752);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 251, `stat_type4` = 32, `stat_value4` = 205, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (102624, 102666, 102691, 102765);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 36, `stat_value3` = 370, `stat_type4` = 32, `stat_value4` = 327, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (102631);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 673, `stat_type2` = 7, `stat_value2` = 769, `stat_type3` = 31, `stat_value3` = 277, `stat_type4` = 36, `stat_value4` = 227, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (102649);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 31, `stat_value3` = 306, `stat_type4` = 36, `stat_value4` = 270, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (102662);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 306, `stat_type4` = 36, `stat_value4` = 270, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (102668, 102709, 102748, 102775);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 673, `stat_type2` = 7, `stat_value2` = 769, `stat_type3` = 32, `stat_value3` = 225, `stat_type4` = 36, `stat_value4` = 184, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (102669);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 673, `stat_type2` = 7, `stat_value2` = 769, `stat_type3` = 32, `stat_value3` = 277, `stat_type4` = 36, `stat_value4` = 227, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (102674);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 32, `stat_value3` = 306, `stat_type4` = 36, `stat_value4` = 270, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (102677, 102684, 102694, 102764);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 32, `stat_value3` = 370, `stat_type4` = 36, `stat_value4` = 326, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (102686);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 31, `stat_value3` = 251, `stat_type4` = 32, `stat_value4` = 205, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (102687);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 253, `stat_type4` = 32, `stat_value4` = 275, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (102692, 102696, 102707);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 32, `stat_value3` = 362, `stat_type4` = 36, `stat_value4` = 411, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (102704, 102719, 102761, 102768);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 31, `stat_value3` = 253, `stat_type4` = 32, `stat_value4` = 275, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (102725, 102735);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 673, `stat_type2` = 7, `stat_value2` = 769, `stat_type3` = 6, `stat_value3` = 264, `stat_type4` = 36, `stat_value4` = 216, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (102736);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 673, `stat_type2` = 7, `stat_value2` = 769, `stat_type3` = 6, `stat_value3` = 225, `stat_type4` = 32, `stat_value4` = 184, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (102756);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 673, `stat_type2` = 7, `stat_value2` = 769, `stat_type3` = 6, `stat_value3` = 277, `stat_type4` = 36, `stat_value4` = 227, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (102758);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 673, `stat_type2` = 7, `stat_value2` = 769, `stat_type3` = 32, `stat_value3` = 264, `stat_type4` = 36, `stat_value4` = 216, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (102773);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 946, `stat_type2` = 7, `stat_value2` = 1151, `stat_type3` = 36, `stat_value3` = 411, `stat_type4` = 32, `stat_value4` = 411, `stat_type5` = 45, `stat_value5` = 1316
WHERE `entry` IN (103751, 104308);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 6, `stat_value3` = 315, `stat_type4` = 32, `stat_value4` = 275, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103752, 103859);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 6, `stat_value3` = 238, `stat_type4` = 36, `stat_value4` = 351, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103753, 103860);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 616, `stat_type2` = 7, `stat_value2` = 750, `stat_type3` = 6, `stat_value3` = 335, `stat_type4` = 36, `stat_value4` = 255, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103754);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 822, `stat_type2` = 7, `stat_value2` = 1001, `stat_type3` = 6, `stat_value3` = 364, `stat_type4` = 32, `stat_value4` = 279, `stat_type5` = 45, `stat_value5` = 1144
WHERE `entry` IN (103755);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 822, `stat_type2` = 7, `stat_value2` = 1001, `stat_type3` = 6, `stat_value3` = 322, `stat_type4` = 36, `stat_value4` = 322, `stat_type5` = 45, `stat_value5` = 1144
WHERE `entry` IN (103756, 103925);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 6, `stat_value3` = 204, `stat_type4` = 32, `stat_value4` = 306, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103757);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 6, `stat_value3` = 270, `stat_type4` = 36, `stat_value4` = 240, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103758, 103809, 103865);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 6, `stat_value3` = 285, `stat_type4` = 36, `stat_value4` = 224, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103759);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 6, `stat_value3` = 386, `stat_type4` = 36, `stat_value4` = 392, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103760, 103766, 103812);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 36, `stat_value3` = 777, `stat_type4` = 45, `stat_value4` = 858, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (103761, 103768, 103805, 103814);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 6, `stat_value3` = 361, `stat_type4` = 32, `stat_value4` = 416, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103762, 103767, 103813);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 6, `stat_value3` = 290, `stat_type4` = 32, `stat_value4` = 300, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103763);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 6, `stat_value3` = 251, `stat_type4` = 36, `stat_value4` = 339, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103764);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 616, `stat_type2` = 7, `stat_value2` = 750, `stat_type3` = 32, `stat_value3` = 328, `stat_type4` = 36, `stat_value4` = 261, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103765);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 750, `stat_type2` = 7, `stat_value2` = 858, `stat_type3` = 31, `stat_value3` = 228, `stat_type4` = 36, `stat_value4` = 228, `stat_type5` = 45, `stat_value5` = 616
WHERE `entry` IN (103769);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 751, `stat_type2` = 7, `stat_value2` = 858, `stat_type3` = 36, `stat_value3` = 456, `stat_type4` = 45, `stat_value4` = 617, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (103770);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 750, `stat_type2` = 7, `stat_value2` = 858, `stat_type3` = 6, `stat_value3` = 325, `stat_type4` = 36, `stat_value4` = 238, `stat_type5` = 45, `stat_value5` = 616
WHERE `entry` IN (103771);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 751, `stat_type2` = 7, `stat_value2` = 858, `stat_type3` = 6, `stat_value3` = 308, `stat_type4` = 32, `stat_value4` = 255, `stat_type5` = 45, `stat_value5` = 617
WHERE `entry` IN (103772);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 751, `stat_type2` = 7, `stat_value2` = 858, `stat_type3` = 6, `stat_value3` = 290, `stat_type4` = 36, `stat_value4` = 273, `stat_type5` = 45, `stat_value5` = 617
WHERE `entry` IN (103773);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 751, `stat_type2` = 7, `stat_value2` = 858, `stat_type3` = 36, `stat_value3` = 563, `stat_type4` = 45, `stat_value4` = 617, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (103774);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 616, `stat_type2` = 7, `stat_value2` = 750, `stat_type3` = 6, `stat_value3` = 319, `stat_type4` = 36, `stat_value4` = 217, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103801);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 945, `stat_type2` = 7, `stat_value2` = 1151, `stat_type3` = 31, `stat_value3` = 321, `stat_type4` = 36, `stat_value4` = 501, `stat_type5` = 45, `stat_value5` = 1315
WHERE `entry` IN (103802, 103900);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 946, `stat_type2` = 7, `stat_value2` = 1151, `stat_type3` = 36, `stat_value3` = 429, `stat_type4` = 32, `stat_value4` = 393, `stat_type5` = 45, `stat_value5` = 1316
WHERE `entry` IN (103803);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 31, `stat_value3` = 304, `stat_type4` = 36, `stat_value4` = 473, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103804);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 32, `stat_value3` = 345, `stat_type4` = 36, `stat_value4` = 432, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103806);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 822, `stat_type2` = 7, `stat_value2` = 1001, `stat_type3` = 31, `stat_value3` = 266, `stat_type4` = 36, `stat_value4` = 378, `stat_type5` = 45, `stat_value5` = 1144
WHERE `entry` IN (103807);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 822, `stat_type2` = 7, `stat_value2` = 1001, `stat_type3` = 31, `stat_value3` = 252, `stat_type4` = 36, `stat_value4` = 392, `stat_type5` = 45, `stat_value5` = 1144
WHERE `entry` IN (103808);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 616, `stat_type2` = 7, `stat_value2` = 750, `stat_type3` = 32, `stat_value3` = 255, `stat_type4` = 36, `stat_value4` = 255, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103810);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 616, `stat_type2` = 7, `stat_value2` = 750, `stat_type3` = 6, `stat_value3` = 275, `stat_type4` = 36, `stat_value4` = 234, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103811);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 822, `stat_type2` = 7, `stat_value2` = 1001, `stat_type3` = 6, `stat_value3` = 315, `stat_type4` = 32, `stat_value4` = 329, `stat_type5` = 45, `stat_value5` = 1144
WHERE `entry` IN (103815);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 822, `stat_type2` = 7, `stat_value2` = 1001, `stat_type3` = 6, `stat_value3` = 350, `stat_type4` = 36, `stat_value4` = 294, `stat_type5` = 45, `stat_value5` = 1144
WHERE `entry` IN (103816);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 6, `stat_value3` = 296, `stat_type4` = 36, `stat_value4` = 294, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103817);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 6, `stat_value3` = 232, `stat_type4` = 32, `stat_value4` = 358, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103818);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 945, `stat_type2` = 7, `stat_value2` = 1151, `stat_type3` = 6, `stat_value3` = 321, `stat_type4` = 32, `stat_value4` = 501, `stat_type5` = 45, `stat_value5` = 1315
WHERE `entry` IN (103820, 103949);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 946, `stat_type2` = 7, `stat_value2` = 1151, `stat_type3` = 6, `stat_value3` = 420, `stat_type4` = 36, `stat_value4` = 402, `stat_type5` = 45, `stat_value5` = 1316
WHERE `entry` IN (103821, 103950);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 751, `stat_type2` = 7, `stat_value2` = 858, `stat_type3` = 31, `stat_value3` = 310, `stat_type4` = 32, `stat_value4` = 253, `stat_type5` = 45, `stat_value5` = 617
WHERE `entry` IN (103822);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 750, `stat_type2` = 7, `stat_value2` = 858, `stat_type3` = 31, `stat_value3` = 281, `stat_type4` = 36, `stat_value4` = 281, `stat_type5` = 45, `stat_value5` = 616
WHERE `entry` IN (103823);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 751, `stat_type2` = 7, `stat_value2` = 858, `stat_type3` = 31, `stat_value3` = 265, `stat_type4` = 36, `stat_value4` = 298, `stat_type5` = 45, `stat_value5` = 617
WHERE `entry` IN (103824);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 750, `stat_type2` = 7, `stat_value2` = 858, `stat_type3` = 6, `stat_value3` = 427, `stat_type4` = 36, `stat_value4` = 565, `stat_type5` = 45, `stat_value5` = 616
WHERE `entry` IN (103847);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 751, `stat_type2` = 7, `stat_value2` = 858, `stat_type3` = 6, `stat_value3` = 480, `stat_type4` = 36, `stat_value4` = 512, `stat_type5` = 45, `stat_value5` = 617
WHERE `entry` IN (103848);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 31, `stat_value3` = 270, `stat_type4` = 36, `stat_value4` = 240, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103849);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 31, `stat_value3` = 290, `stat_type4` = 32, `stat_value4` = 219, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103850);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 36, `stat_value3` = 509, `stat_type4` = 45, `stat_value4` = 858, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (103851);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 31, `stat_value3` = 258, `stat_type4` = 32, `stat_value4` = 332, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103852);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 32, `stat_value3` = 296, `stat_type4` = 36, `stat_value4` = 294, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103853, 103858);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 31, `stat_value3` = 226, `stat_type4` = 36, `stat_value4` = 364, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103854);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 616, `stat_type2` = 7, `stat_value2` = 750, `stat_type3` = 6, `stat_value3` = 364, `stat_type4` = 32, `stat_value4` = 279, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103855, 103905, 103940, 103965);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 6, `stat_value3` = 308, `stat_type4` = 36, `stat_value4` = 336, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103856, 103906, 103941, 103966);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 822, `stat_type2` = 7, `stat_value2` = 1001, `stat_type3` = 36, `stat_value3` = 336, `stat_type4` = 32, `stat_value4` = 307, `stat_type5` = 45, `stat_value5` = 1144
WHERE `entry` IN (103857);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 6, `stat_value3` = 301, `stat_type4` = 32, `stat_value4` = 209, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103861);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 616, `stat_type2` = 7, `stat_value2` = 750, `stat_type3` = 6, `stat_value3` = 255, `stat_type4` = 36, `stat_value4` = 255, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103862, 103866);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 6, `stat_value3` = 265, `stat_type4` = 36, `stat_value4` = 244, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103863);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 6, `stat_value3` = 280, `stat_type4` = 32, `stat_value4` = 229, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103864);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 751, `stat_type2` = 7, `stat_value2` = 858, `stat_type3` = 31, `stat_value3` = 257, `stat_type4` = 36, `stat_value4` = 279, `stat_type5` = 45, `stat_value5` = 617
WHERE `entry` IN (103867);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 751, `stat_type2` = 7, `stat_value2` = 858, `stat_type3` = 31, `stat_value3` = 322, `stat_type4` = 36, `stat_value4` = 214, `stat_type5` = 45, `stat_value5` = 617
WHERE `entry` IN (103868);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 946, `stat_type2` = 7, `stat_value2` = 1151, `stat_type3` = 36, `stat_value3` = 420, `stat_type4` = 32, `stat_value4` = 402, `stat_type5` = 45, `stat_value5` = 1316
WHERE `entry` IN (103877);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 751, `stat_type2` = 7, `stat_value2` = 858, `stat_type3` = 6, `stat_value3` = 274, `stat_type4` = 36, `stat_value4` = 263, `stat_type5` = 45, `stat_value5` = 617
WHERE `entry` IN (103881);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 751, `stat_type2` = 7, `stat_value2` = 858, `stat_type3` = 6, `stat_value3` = 300, `stat_type4` = 36, `stat_value4` = 236, `stat_type5` = 45, `stat_value5` = 617
WHERE `entry` IN (103882);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 31, `stat_value3` = 357, `stat_type4` = 36, `stat_value4` = 287, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103898);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 616, `stat_type2` = 7, `stat_value2` = 750, `stat_type3` = 31, `stat_value3` = 364, `stat_type4` = 32, `stat_value4` = 279, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103899);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 6, `stat_value3` = 442, `stat_type4` = 36, `stat_value4` = 336, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103902);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 6, `stat_value3` = 353, `stat_type4` = 36, `stat_value4` = 424, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103904);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 945, `stat_type2` = 7, `stat_value2` = 1151, `stat_type3` = 6, `stat_value3` = 487, `stat_type4` = 32, `stat_value4` = 376, `stat_type5` = 45, `stat_value5` = 1315
WHERE `entry` IN (103907, 103942, 103967);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 32, `stat_value3` = 288, `stat_type4` = 36, `stat_value4` = 249, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103918);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 31, `stat_value3` = 234, `stat_type4` = 36, `stat_value4` = 302, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103919);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 36, `stat_value3` = 536, `stat_type4` = 45, `stat_value4` = 858, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (103920);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 946, `stat_type2` = 7, `stat_value2` = 1151, `stat_type3` = 36, `stat_value3` = 863, `stat_type4` = 45, `stat_value4` = 1316, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (103921);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 946, `stat_type2` = 7, `stat_value2` = 1151, `stat_type3` = 6, `stat_value3` = 447, `stat_type4` = 32, `stat_value4` = 375, `stat_type5` = 45, `stat_value5` = 1316
WHERE `entry` IN (103922);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 946, `stat_type2` = 7, `stat_value2` = 1151, `stat_type3` = 6, `stat_value3` = 465, `stat_type4` = 36, `stat_value4` = 357, `stat_type5` = 45, `stat_value5` = 1316
WHERE `entry` IN (103923, 103938, 103956);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 822, `stat_type2` = 7, `stat_value2` = 1001, `stat_type3` = 6, `stat_value3` = 343, `stat_type4` = 32, `stat_value4` = 301, `stat_type5` = 45, `stat_value5` = 1144
WHERE `entry` IN (103924);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 946, `stat_type2` = 7, `stat_value2` = 1151, `stat_type3` = 6, `stat_value3` = 420, `stat_type4` = 32, `stat_value4` = 402, `stat_type5` = 45, `stat_value5` = 1316
WHERE `entry` IN (103939, 103947);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 822, `stat_type2` = 7, `stat_value2` = 1001, `stat_type3` = 6, `stat_value3` = 322, `stat_type4` = 32, `stat_value4` = 322, `stat_type5` = 45, `stat_value5` = 1144
WHERE `entry` IN (103943);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 822, `stat_type2` = 7, `stat_value2` = 1001, `stat_type3` = 6, `stat_value3` = 371, `stat_type4` = 36, `stat_value4` = 273, `stat_type5` = 45, `stat_value5` = 1144
WHERE `entry` IN (103944);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 945, `stat_type2` = 7, `stat_value2` = 1151, `stat_type3` = 6, `stat_value3` = 348, `stat_type4` = 36, `stat_value4` = 474, `stat_type5` = 45, `stat_value5` = 1315
WHERE `entry` IN (103948);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 945, `stat_type2` = 7, `stat_value2` = 1151, `stat_type3` = 6, `stat_value3` = 348, `stat_type4` = 32, `stat_value4` = 474, `stat_type5` = 45, `stat_value5` = 1315
WHERE `entry` IN (103955);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 946, `stat_type2` = 7, `stat_value2` = 1151, `stat_type3` = 6, `stat_value3` = 456, `stat_type4` = 32, `stat_value4` = 366, `stat_type5` = 45, `stat_value5` = 1316
WHERE `entry` IN (103957);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 946, `stat_type2` = 7, `stat_value2` = 1151, `stat_type3` = 6, `stat_value3` = 438, `stat_type4` = 36, `stat_value4` = 384, `stat_type5` = 45, `stat_value5` = 1316
WHERE `entry` IN (103958);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 751, `stat_type2` = 7, `stat_value2` = 858, `stat_type3` = 6, `stat_value3` = 255, `stat_type4` = 36, `stat_value4` = 200, `stat_type5` = 45, `stat_value5` = 617
WHERE `entry` IN (103959);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 750, `stat_type2` = 7, `stat_value2` = 858, `stat_type3` = 6, `stat_value3` = 228, `stat_type4` = 36, `stat_value4` = 228, `stat_type5` = 45, `stat_value5` = 616
WHERE `entry` IN (103960);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 617, `stat_type2` = 7, `stat_value2` = 751, `stat_type3` = 32, `stat_value3` = 290, `stat_type4` = 36, `stat_value4` = 300, `stat_type5` = 45, `stat_value5` = 858
WHERE `entry` IN (103970);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 6, `stat_value3` = 323, `stat_type4` = 32, `stat_value4` = 280, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104422);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 840, `stat_type2` = 7, `stat_value2` = 1023, `stat_type3` = 6, `stat_value3` = 371, `stat_type4` = 32, `stat_value4` = 286, `stat_type5` = 45, `stat_value5` = 1169
WHERE `entry` IN (104423);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 966, `stat_type2` = 7, `stat_value2` = 1176, `stat_type3` = 36, `stat_value3` = 420, `stat_type4` = 32, `stat_value4` = 420, `stat_type5` = 45, `stat_value5` = 1344
WHERE `entry` IN (104424, 104608);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 767, `stat_type2` = 7, `stat_value2` = 876, `stat_type3` = 31, `stat_value3` = 233, `stat_type4` = 36, `stat_value4` = 233, `stat_type5` = 45, `stat_value5` = 630
WHERE `entry` IN (104425);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 767, `stat_type2` = 7, `stat_value2` = 876, `stat_type3` = 6, `stat_value3` = 333, `stat_type4` = 36, `stat_value4` = 242, `stat_type5` = 45, `stat_value5` = 630
WHERE `entry` IN (104427);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 6, `stat_value3` = 394, `stat_type4` = 36, `stat_value4` = 400, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104428, 104432, 104450);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 6, `stat_value3` = 208, `stat_type4` = 32, `stat_value4` = 312, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104429);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 6, `stat_value3` = 297, `stat_type4` = 32, `stat_value4` = 306, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104430);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 6, `stat_value3` = 315, `stat_type4` = 36, `stat_value4` = 343, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104431, 104601, 104650, 104655);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 31, `stat_value3` = 312, `stat_type4` = 36, `stat_value4` = 483, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104443);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 966, `stat_type2` = 7, `stat_value2` = 1176, `stat_type3` = 31, `stat_value3` = 329, `stat_type4` = 36, `stat_value4` = 512, `stat_type5` = 45, `stat_value5` = 1344
WHERE `entry` IN (104444, 104499);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 840, `stat_type2` = 7, `stat_value2` = 1022, `stat_type3` = 31, `stat_value3` = 272, `stat_type4` = 36, `stat_value4` = 385, `stat_type5` = 45, `stat_value5` = 1168
WHERE `entry` IN (104445);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 6, `stat_value3` = 276, `stat_type4` = 36, `stat_value4` = 245, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104446, 104506, 104581);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 767, `stat_type2` = 7, `stat_value2` = 876, `stat_type3` = 31, `stat_value3` = 317, `stat_type4` = 32, `stat_value4` = 258, `stat_type5` = 45, `stat_value5` = 630
WHERE `entry` IN (104447);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 6, `stat_value3` = 326, `stat_type4` = 36, `stat_value4` = 222, `stat_type5` = 45, `stat_value5` = 877
WHERE `entry` IN (104448);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 840, `stat_type2` = 7, `stat_value2` = 1023, `stat_type3` = 6, `stat_value3` = 350, `stat_type4` = 32, `stat_value4` = 308, `stat_type5` = 45, `stat_value5` = 1169
WHERE `entry` IN (104449);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 840, `stat_type2` = 7, `stat_value2` = 1023, `stat_type3` = 6, `stat_value3` = 322, `stat_type4` = 32, `stat_value4` = 336, `stat_type5` = 45, `stat_value5` = 1169
WHERE `entry` IN (104451);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 6, `stat_value3` = 304, `stat_type4` = 36, `stat_value4` = 299, `stat_type5` = 45, `stat_value5` = 877
WHERE `entry` IN (104452);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 966, `stat_type2` = 7, `stat_value2` = 1176, `stat_type3` = 6, `stat_value3` = 329, `stat_type4` = 32, `stat_value4` = 512, `stat_type5` = 45, `stat_value5` = 1344
WHERE `entry` IN (104453, 104558);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 31, `stat_value3` = 276, `stat_type4` = 36, `stat_value4` = 245, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104465);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 31, `stat_value3` = 264, `stat_type4` = 32, `stat_value4` = 338, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104466);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 6, `stat_value3` = 371, `stat_type4` = 32, `stat_value4` = 286, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104467, 104504, 104547, 104603);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 840, `stat_type2` = 7, `stat_value2` = 1023, `stat_type3` = 36, `stat_value3` = 343, `stat_type4` = 32, `stat_value4` = 315, `stat_type5` = 45, `stat_value5` = 1169
WHERE `entry` IN (104468);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 767, `stat_type2` = 7, `stat_value2` = 876, `stat_type3` = 31, `stat_value3` = 263, `stat_type4` = 36, `stat_value4` = 285, `stat_type5` = 45, `stat_value5` = 630
WHERE `entry` IN (104469);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 767, `stat_type2` = 7, `stat_value2` = 876, `stat_type3` = 6, `stat_value3` = 438, `stat_type4` = 36, `stat_value4` = 575, `stat_type5` = 45, `stat_value5` = 630
WHERE `entry` IN (104470);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 6, `stat_value3` = 369, `stat_type4` = 32, `stat_value4` = 425, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104471, 104527, 104529);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 32, `stat_value3` = 304, `stat_type4` = 36, `stat_value4` = 299, `stat_type5` = 45, `stat_value5` = 877
WHERE `entry` IN (104472, 104607);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 6, `stat_value3` = 307, `stat_type4` = 32, `stat_value4` = 213, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104473);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 966, `stat_type2` = 7, `stat_value2` = 1176, `stat_type3` = 6, `stat_value3` = 497, `stat_type4` = 32, `stat_value4` = 385, `stat_type5` = 45, `stat_value5` = 1344
WHERE `entry` IN (104474, 104507, 104600);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 6, `stat_value3` = 287, `stat_type4` = 32, `stat_value4` = 234, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104475);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 767, `stat_type2` = 7, `stat_value2` = 876, `stat_type3` = 6, `stat_value3` = 279, `stat_type4` = 36, `stat_value4` = 268, `stat_type5` = 45, `stat_value5` = 630
WHERE `entry` IN (104477);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 966, `stat_type2` = 7, `stat_value2` = 1176, `stat_type3` = 6, `stat_value3` = 429, `stat_type4` = 36, `stat_value4` = 411, `stat_type5` = 45, `stat_value5` = 1344
WHERE `entry` IN (104481, 104657);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 36, `stat_value3` = 794, `stat_type4` = 45, `stat_value4` = 876, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (104497, 104580, 104604, 104622);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 31, `stat_value3` = 297, `stat_type4` = 32, `stat_value4` = 224, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104498);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 6, `stat_value3` = 452, `stat_type4` = 36, `stat_value4` = 342, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104500);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 840, `stat_type2` = 7, `stat_value2` = 1023, `stat_type3` = 6, `stat_value3` = 329, `stat_type4` = 36, `stat_value4` = 329, `stat_type5` = 45, `stat_value5` = 1169
WHERE `entry` IN (104501, 104656);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 767, `stat_type2` = 7, `stat_value2` = 876, `stat_type3` = 31, `stat_value3` = 287, `stat_type4` = 36, `stat_value4` = 287, `stat_type5` = 45, `stat_value5` = 630
WHERE `entry` IN (104502);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 32, `stat_value3` = 336, `stat_type4` = 36, `stat_value4` = 267, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104505);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 31, `stat_value3` = 364, `stat_type4` = 36, `stat_value4` = 293, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104519);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 966, `stat_type2` = 7, `stat_value2` = 1176, `stat_type3` = 36, `stat_value3` = 882, `stat_type4` = 45, `stat_value4` = 1344, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (104520);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 6, `stat_value3` = 281, `stat_type4` = 36, `stat_value4` = 239, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104521);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 6, `stat_value3` = 342, `stat_type4` = 36, `stat_value4` = 261, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104522);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 966, `stat_type2` = 7, `stat_value2` = 1176, `stat_type3` = 6, `stat_value3` = 456, `stat_type4` = 32, `stat_value4` = 384, `stat_type5` = 45, `stat_value5` = 1344
WHERE `entry` IN (104523);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 767, `stat_type2` = 7, `stat_value2` = 876, `stat_type3` = 6, `stat_value3` = 297, `stat_type4` = 36, `stat_value4` = 278, `stat_type5` = 45, `stat_value5` = 630
WHERE `entry` IN (104524);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 32, `stat_value3` = 293, `stat_type4` = 36, `stat_value4` = 254, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104525);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 6, `stat_value3` = 291, `stat_type4` = 36, `stat_value4` = 229, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104526);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 6, `stat_value3` = 271, `stat_type4` = 36, `stat_value4` = 250, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104528);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 32, `stat_value3` = 353, `stat_type4` = 36, `stat_value4` = 441, `stat_type5` = 45, `stat_value5` = 877
WHERE `entry` IN (104541);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 966, `stat_type2` = 7, `stat_value2` = 1176, `stat_type3` = 6, `stat_value3` = 475, `stat_type4` = 36, `stat_value4` = 365, `stat_type5` = 45, `stat_value5` = 1344
WHERE `entry` IN (104542, 104575, 104634);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 767, `stat_type2` = 7, `stat_value2` = 876, `stat_type3` = 31, `stat_value3` = 329, `stat_type4` = 36, `stat_value4` = 219, `stat_type5` = 45, `stat_value5` = 630
WHERE `entry` IN (104543);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 966, `stat_type2` = 7, `stat_value2` = 1176, `stat_type3` = 36, `stat_value3` = 429, `stat_type4` = 32, `stat_value4` = 411, `stat_type5` = 45, `stat_value5` = 1344
WHERE `entry` IN (104546);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 840, `stat_type2` = 7, `stat_value2` = 1023, `stat_type3` = 6, `stat_value3` = 357, `stat_type4` = 36, `stat_value4` = 301, `stat_type5` = 45, `stat_value5` = 1169
WHERE `entry` IN (104548);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 6, `stat_value3` = 260, `stat_type4` = 36, `stat_value4` = 260, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104549, 104602);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 840, `stat_type2` = 7, `stat_value2` = 1023, `stat_type3` = 6, `stat_value3` = 329, `stat_type4` = 32, `stat_value4` = 329, `stat_type5` = 45, `stat_value5` = 1169
WHERE `entry` IN (104550);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 6, `stat_value3` = 361, `stat_type4` = 36, `stat_value4` = 433, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104552);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 966, `stat_type2` = 7, `stat_value2` = 1176, `stat_type3` = 6, `stat_value3` = 429, `stat_type4` = 32, `stat_value4` = 411, `stat_type5` = 45, `stat_value5` = 1344
WHERE `entry` IN (104556, 104574);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 840, `stat_type2` = 7, `stat_value2` = 1023, `stat_type3` = 31, `stat_value3` = 258, `stat_type4` = 36, `stat_value4` = 399, `stat_type5` = 45, `stat_value5` = 1169
WHERE `entry` IN (104561);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 31, `stat_value3` = 371, `stat_type4` = 32, `stat_value4` = 286, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104573);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 767, `stat_type2` = 7, `stat_value2` = 876, `stat_type3` = 6, `stat_value3` = 261, `stat_type4` = 36, `stat_value4` = 205, `stat_type5` = 45, `stat_value5` = 630
WHERE `entry` IN (104577);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 767, `stat_type2` = 7, `stat_value2` = 876, `stat_type3` = 6, `stat_value3` = 315, `stat_type4` = 32, `stat_value4` = 260, `stat_type5` = 45, `stat_value5` = 630
WHERE `entry` IN (104578);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 767, `stat_type2` = 7, `stat_value2` = 876, `stat_type3` = 6, `stat_value3` = 492, `stat_type4` = 36, `stat_value4` = 521, `stat_type5` = 45, `stat_value5` = 630
WHERE `entry` IN (104579);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 966, `stat_type2` = 7, `stat_value2` = 1176, `stat_type3` = 6, `stat_value3` = 356, `stat_type4` = 32, `stat_value4` = 484, `stat_type5` = 45, `stat_value5` = 1344
WHERE `entry` IN (104582);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 966, `stat_type2` = 7, `stat_value2` = 1176, `stat_type3` = 6, `stat_value3` = 466, `stat_type4` = 32, `stat_value4` = 374, `stat_type5` = 45, `stat_value5` = 1344
WHERE `entry` IN (104583);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 36, `stat_value3` = 520, `stat_type4` = 45, `stat_value4` = 876, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (104595);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 966, `stat_type2` = 7, `stat_value2` = 1176, `stat_type3` = 36, `stat_value3` = 438, `stat_type4` = 32, `stat_value4` = 402, `stat_type5` = 45, `stat_value5` = 1344
WHERE `entry` IN (104596);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 767, `stat_type2` = 7, `stat_value2` = 876, `stat_type3` = 6, `stat_value3` = 307, `stat_type4` = 36, `stat_value4` = 241, `stat_type5` = 45, `stat_value5` = 630
WHERE `entry` IN (104597);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 6, `stat_value3` = 245, `stat_type4` = 36, `stat_value4` = 358, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104599);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 31, `stat_value3` = 239, `stat_type4` = 36, `stat_value4` = 309, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104609);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 767, `stat_type2` = 7, `stat_value2` = 876, `stat_type3` = 36, `stat_value3` = 575, `stat_type4` = 45, `stat_value4` = 630, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (104610);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 32, `stat_value3` = 297, `stat_type4` = 36, `stat_value4` = 306, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104617);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 1150, `stat_type2` = 45, `stat_value2` = 1589, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (104619);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 32, `stat_value3` = 260, `stat_type4` = 36, `stat_value4` = 260, `stat_type5` = 45, `stat_value5` = 876
WHERE `entry` IN (104630);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 767, `stat_type2` = 7, `stat_value2` = 876, `stat_type3` = 31, `stat_value3` = 271, `stat_type4` = 36, `stat_value4` = 305, `stat_type5` = 45, `stat_value5` = 630
WHERE `entry` IN (104632);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 966, `stat_type2` = 7, `stat_value2` = 1176, `stat_type3` = 6, `stat_value3` = 356, `stat_type4` = 36, `stat_value4` = 484, `stat_type5` = 45, `stat_value5` = 1344
WHERE `entry` IN (104633);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 630, `stat_type2` = 7, `stat_value2` = 767, `stat_type3` = 36, `stat_value3` = 548, `stat_type4` = 45, `stat_value4` = 876, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (104654);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 966, `stat_type2` = 7, `stat_value2` = 1176, `stat_type3` = 6, `stat_value3` = 448, `stat_type4` = 36, `stat_value4` = 393, `stat_type5` = 45, `stat_value5` = 1344
WHERE `entry` IN (104658);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 840, `stat_type2` = 7, `stat_value2` = 1022, `stat_type3` = 6, `stat_value3` = 378, `stat_type4` = 36, `stat_value4` = 279, `stat_type5` = 45, `stat_value5` = 1168
WHERE `entry` IN (104659);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 6, `stat_value3` = 285, `stat_type4` = 32, `stat_value4` = 249, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (104671, 105832);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 745, `stat_type2` = 7, `stat_value2` = 907, `stat_type3` = 6, `stat_value3` = 330, `stat_type4` = 32, `stat_value4` = 253, `stat_type5` = 45, `stat_value5` = 1036
WHERE `entry` IN (104672);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 856, `stat_type2` = 7, `stat_value2` = 1042, `stat_type3` = 36, `stat_value3` = 372, `stat_type4` = 32, `stat_value4` = 372, `stat_type5` = 45, `stat_value5` = 1191
WHERE `entry` IN (104673, 104857);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 680, `stat_type2` = 7, `stat_value2` = 778, `stat_type3` = 31, `stat_value3` = 207, `stat_type4` = 36, `stat_value4` = 207, `stat_type5` = 45, `stat_value5` = 559
WHERE `entry` IN (104674);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 6, `stat_value3` = 349, `stat_type4` = 36, `stat_value4` = 356, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (104677, 104681, 104699);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 558, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 6, `stat_value3` = 184, `stat_type4` = 32, `stat_value4` = 277, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (104678);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 6, `stat_value3` = 262, `stat_type4` = 32, `stat_value4` = 272, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (104679);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 558, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 6, `stat_value3` = 278, `stat_type4` = 36, `stat_value4` = 304, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (104680, 104850, 104899, 104904);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 31, `stat_value3` = 275, `stat_type4` = 36, `stat_value4` = 429, `stat_type5` = 45, `stat_value5` = 778
WHERE `entry` IN (104692);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 857, `stat_type2` = 7, `stat_value2` = 1043, `stat_type3` = 31, `stat_value3` = 289, `stat_type4` = 36, `stat_value4` = 455, `stat_type5` = 45, `stat_value5` = 1192
WHERE `entry` IN (104693, 104748);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 745, `stat_type2` = 7, `stat_value2` = 907, `stat_type3` = 31, `stat_value3` = 240, `stat_type4` = 36, `stat_value4` = 343, `stat_type5` = 45, `stat_value5` = 1036
WHERE `entry` IN (104694);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 6, `stat_value3` = 245, `stat_type4` = 36, `stat_value4` = 217, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (104695, 104755, 104830);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 558, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 6, `stat_value3` = 289, `stat_type4` = 36, `stat_value4` = 196, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (104697);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 745, `stat_type2` = 7, `stat_value2` = 907, `stat_type3` = 6, `stat_value3` = 311, `stat_type4` = 32, `stat_value4` = 272, `stat_type5` = 45, `stat_value5` = 1036
WHERE `entry` IN (104698);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 745, `stat_type2` = 7, `stat_value2` = 907, `stat_type3` = 6, `stat_value3` = 285, `stat_type4` = 32, `stat_value4` = 298, `stat_type5` = 45, `stat_value5` = 1036
WHERE `entry` IN (104700);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 6, `stat_value3` = 268, `stat_type4` = 36, `stat_value4` = 267, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (104701);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 857, `stat_type2` = 7, `stat_value2` = 1043, `stat_type3` = 6, `stat_value3` = 289, `stat_type4` = 32, `stat_value4` = 455, `stat_type5` = 45, `stat_value5` = 1192
WHERE `entry` IN (104702, 104807);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 31, `stat_value3` = 245, `stat_type4` = 36, `stat_value4` = 217, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (104714);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 31, `stat_value3` = 233, `stat_type4` = 32, `stat_value4` = 302, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (104715);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 6, `stat_value3` = 330, `stat_type4` = 32, `stat_value4` = 253, `stat_type5` = 45, `stat_value5` = 778
WHERE `entry` IN (104716, 104753, 104796, 104852);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 745, `stat_type2` = 7, `stat_value2` = 907, `stat_type3` = 36, `stat_value3` = 304, `stat_type4` = 32, `stat_value4` = 279, `stat_type5` = 45, `stat_value5` = 1036
WHERE `entry` IN (104717);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 680, `stat_type2` = 7, `stat_value2` = 777, `stat_type3` = 6, `stat_value3` = 384, `stat_type4` = 36, `stat_value4` = 514, `stat_type5` = 45, `stat_value5` = 558
WHERE `entry` IN (104719);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 6, `stat_value3` = 327, `stat_type4` = 32, `stat_value4` = 378, `stat_type5` = 45, `stat_value5` = 778
WHERE `entry` IN (104720, 104776, 104778);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 32, `stat_value3` = 268, `stat_type4` = 36, `stat_value4` = 267, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (104721, 104856);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 6, `stat_value3` = 273, `stat_type4` = 32, `stat_value4` = 189, `stat_type5` = 45, `stat_value5` = 778
WHERE `entry` IN (104722);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 856, `stat_type2` = 7, `stat_value2` = 1042, `stat_type3` = 6, `stat_value3` = 441, `stat_type4` = 32, `stat_value4` = 341, `stat_type5` = 45, `stat_value5` = 1191
WHERE `entry` IN (104723, 104756, 104849);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 6, `stat_value3` = 254, `stat_type4` = 32, `stat_value4` = 208, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (104724);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 857, `stat_type2` = 7, `stat_value2` = 1043, `stat_type3` = 6, `stat_value3` = 381, `stat_type4` = 36, `stat_value4` = 364, `stat_type5` = 45, `stat_value5` = 1192
WHERE `entry` IN (104730, 104906);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 558, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 36, `stat_value3` = 704, `stat_type4` = 45, `stat_value4` = 777, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (104746);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 558, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 31, `stat_value3` = 263, `stat_type4` = 32, `stat_value4` = 199, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (104747);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 6, `stat_value3` = 400, `stat_type4` = 36, `stat_value4` = 304, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (104749);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 745, `stat_type2` = 7, `stat_value2` = 907, `stat_type3` = 6, `stat_value3` = 291, `stat_type4` = 36, `stat_value4` = 291, `stat_type5` = 45, `stat_value5` = 1036
WHERE `entry` IN (104750, 104905);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 32, `stat_value3` = 298, `stat_type4` = 36, `stat_value4` = 237, `stat_type5` = 45, `stat_value5` = 778
WHERE `entry` IN (104754);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 31, `stat_value3` = 323, `stat_type4` = 36, `stat_value4` = 260, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (104768);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 857, `stat_type2` = 7, `stat_value2` = 1043, `stat_type3` = 36, `stat_value3` = 782, `stat_type4` = 45, `stat_value4` = 1192, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (104769);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 558, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 6, `stat_value3` = 249, `stat_type4` = 36, `stat_value4` = 212, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (104770);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 6, `stat_value3` = 303, `stat_type4` = 36, `stat_value4` = 231, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (104771);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 857, `stat_type2` = 7, `stat_value2` = 1043, `stat_type3` = 6, `stat_value3` = 406, `stat_type4` = 32, `stat_value4` = 339, `stat_type5` = 45, `stat_value5` = 1192
WHERE `entry` IN (104772);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 32, `stat_value3` = 261, `stat_type4` = 36, `stat_value4` = 225, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (104774);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 6, `stat_value3` = 259, `stat_type4` = 36, `stat_value4` = 203, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (104775);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 6, `stat_value3` = 240, `stat_type4` = 36, `stat_value4` = 222, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (104777);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 32, `stat_value3` = 312, `stat_type4` = 36, `stat_value4` = 392, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (104790);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 857, `stat_type2` = 7, `stat_value2` = 1043, `stat_type3` = 6, `stat_value3` = 422, `stat_type4` = 36, `stat_value4` = 323, `stat_type5` = 45, `stat_value5` = 1192
WHERE `entry` IN (104791, 104824, 104883);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 857, `stat_type2` = 7, `stat_value2` = 1043, `stat_type3` = 36, `stat_value3` = 381, `stat_type4` = 32, `stat_value4` = 364, `stat_type5` = 45, `stat_value5` = 1192
WHERE `entry` IN (104795);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 745, `stat_type2` = 7, `stat_value2` = 907, `stat_type3` = 6, `stat_value3` = 317, `stat_type4` = 36, `stat_value4` = 266, `stat_type5` = 45, `stat_value5` = 1036
WHERE `entry` IN (104797);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 6, `stat_value3` = 231, `stat_type4` = 36, `stat_value4` = 231, `stat_type5` = 45, `stat_value5` = 778
WHERE `entry` IN (104798, 104851);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 745, `stat_type2` = 7, `stat_value2` = 907, `stat_type3` = 6, `stat_value3` = 291, `stat_type4` = 32, `stat_value4` = 291, `stat_type5` = 45, `stat_value5` = 1036
WHERE `entry` IN (104799);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 6, `stat_value3` = 320, `stat_type4` = 36, `stat_value4` = 385, `stat_type5` = 45, `stat_value5` = 778
WHERE `entry` IN (104801);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 857, `stat_type2` = 7, `stat_value2` = 1043, `stat_type3` = 6, `stat_value3` = 381, `stat_type4` = 32, `stat_value4` = 364, `stat_type5` = 45, `stat_value5` = 1192
WHERE `entry` IN (104805, 104823);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 745, `stat_type2` = 7, `stat_value2` = 907, `stat_type3` = 31, `stat_value3` = 227, `stat_type4` = 36, `stat_value4` = 356, `stat_type5` = 45, `stat_value5` = 1037
WHERE `entry` IN (104810);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 31, `stat_value3` = 330, `stat_type4` = 32, `stat_value4` = 253, `stat_type5` = 45, `stat_value5` = 778
WHERE `entry` IN (104822);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 680, `stat_type2` = 7, `stat_value2` = 777, `stat_type3` = 6, `stat_value3` = 231, `stat_type4` = 36, `stat_value4` = 182, `stat_type5` = 45, `stat_value5` = 559
WHERE `entry` IN (104826);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 680, `stat_type2` = 7, `stat_value2` = 777, `stat_type3` = 6, `stat_value3` = 433, `stat_type4` = 36, `stat_value4` = 466, `stat_type5` = 45, `stat_value5` = 559
WHERE `entry` IN (104828);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 36, `stat_value3` = 704, `stat_type4` = 45, `stat_value4` = 777, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (104829, 104853, 104871);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 857, `stat_type2` = 7, `stat_value2` = 1043, `stat_type3` = 6, `stat_value3` = 314, `stat_type4` = 32, `stat_value4` = 430, `stat_type5` = 45, `stat_value5` = 1192
WHERE `entry` IN (104831);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 857, `stat_type2` = 7, `stat_value2` = 1043, `stat_type3` = 6, `stat_value3` = 414, `stat_type4` = 32, `stat_value4` = 331, `stat_type5` = 45, `stat_value5` = 1192
WHERE `entry` IN (104832);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 36, `stat_value3` = 462, `stat_type4` = 45, `stat_value4` = 777, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (104844);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 857, `stat_type2` = 7, `stat_value2` = 1043, `stat_type3` = 36, `stat_value3` = 389, `stat_type4` = 32, `stat_value4` = 356, `stat_type5` = 45, `stat_value5` = 1192
WHERE `entry` IN (104845);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 6, `stat_value3` = 215, `stat_type4` = 36, `stat_value4` = 320, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (104848, 105828);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 31, `stat_value3` = 212, `stat_type4` = 36, `stat_value4` = 274, `stat_type5` = 45, `stat_value5` = 778
WHERE `entry` IN (104858);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 32, `stat_value3` = 262, `stat_type4` = 36, `stat_value4` = 272, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (104866);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 32, `stat_value3` = 231, `stat_type4` = 36, `stat_value4` = 231, `stat_type5` = 45, `stat_value5` = 778
WHERE `entry` IN (104879);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 857, `stat_type2` = 7, `stat_value2` = 1043, `stat_type3` = 6, `stat_value3` = 314, `stat_type4` = 36, `stat_value4` = 430, `stat_type5` = 45, `stat_value5` = 1192
WHERE `entry` IN (104882);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 36, `stat_value3` = 535, `stat_type4` = 45, `stat_value4` = 778, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (104884);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 36, `stat_value3` = 486, `stat_type4` = 45, `stat_value4` = 777, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (104903);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 857, `stat_type2` = 7, `stat_value2` = 1043, `stat_type3` = 6, `stat_value3` = 397, `stat_type4` = 36, `stat_value4` = 348, `stat_type5` = 45, `stat_value5` = 1192
WHERE `entry` IN (104907);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 745, `stat_type2` = 7, `stat_value2` = 907, `stat_type3` = 6, `stat_value3` = 336, `stat_type4` = 36, `stat_value4` = 247, `stat_type5` = 45, `stat_value5` = 1036
WHERE `entry` IN (104908);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 674, `stat_type3` = 6, `stat_value3` = 282, `stat_type4` = 32, `stat_value4` = 247, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (104920, 105818);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 739, `stat_type2` = 7, `stat_value2` = 899, `stat_type3` = 6, `stat_value3` = 328, `stat_type4` = 32, `stat_value4` = 250, `stat_type5` = 45, `stat_value5` = 1028
WHERE `entry` IN (104921);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 849, `stat_type2` = 7, `stat_value2` = 1034, `stat_type3` = 36, `stat_value3` = 369, `stat_type4` = 32, `stat_value4` = 369, `stat_type5` = 45, `stat_value5` = 1182
WHERE `entry` IN (104922, 105106);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 675, `stat_type2` = 7, `stat_value2` = 771, `stat_type3` = 31, `stat_value3` = 205, `stat_type4` = 36, `stat_value4` = 205, `stat_type5` = 45, `stat_value5` = 554
WHERE `entry` IN (104923);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 675, `stat_type2` = 7, `stat_value2` = 771, `stat_type3` = 6, `stat_value3` = 291, `stat_type4` = 36, `stat_value4` = 215, `stat_type5` = 45, `stat_value5` = 554
WHERE `entry` IN (104925);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 6, `stat_value3` = 345, `stat_type4` = 36, `stat_value4` = 353, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (104926, 104930, 104948);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 6, `stat_value3` = 183, `stat_type4` = 32, `stat_value4` = 275, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (104927);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 6, `stat_value3` = 259, `stat_type4` = 32, `stat_value4` = 271, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (104928);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 6, `stat_value3` = 277, `stat_type4` = 36, `stat_value4` = 302, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (104929, 105099, 105148, 105153);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 31, `stat_value3` = 272, `stat_type4` = 36, `stat_value4` = 427, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (104941);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 849, `stat_type2` = 7, `stat_value2` = 1034, `stat_type3` = 31, `stat_value3` = 286, `stat_type4` = 36, `stat_value4` = 453, `stat_type5` = 45, `stat_value5` = 1182
WHERE `entry` IN (104942, 104997);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 739, `stat_type2` = 7, `stat_value2` = 899, `stat_type3` = 31, `stat_value3` = 237, `stat_type4` = 36, `stat_value4` = 341, `stat_type5` = 45, `stat_value5` = 1028
WHERE `entry` IN (104943);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 6, `stat_value3` = 243, `stat_type4` = 36, `stat_value4` = 215, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (104944, 105004, 105079);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 675, `stat_type2` = 7, `stat_value2` = 771, `stat_type3` = 31, `stat_value3` = 279, `stat_type4` = 32, `stat_value4` = 228, `stat_type5` = 45, `stat_value5` = 554
WHERE `entry` IN (104945);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 6, `stat_value3` = 288, `stat_type4` = 36, `stat_value4` = 194, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (104946);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 739, `stat_type2` = 7, `stat_value2` = 899, `stat_type3` = 6, `stat_value3` = 308, `stat_type4` = 32, `stat_value4` = 270, `stat_type5` = 45, `stat_value5` = 1028
WHERE `entry` IN (104947);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 739, `stat_type2` = 7, `stat_value2` = 899, `stat_type3` = 6, `stat_value3` = 283, `stat_type4` = 32, `stat_value4` = 296, `stat_type5` = 45, `stat_value5` = 1028
WHERE `entry` IN (104949);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 6, `stat_value3` = 265, `stat_type4` = 36, `stat_value4` = 265, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (104950);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 849, `stat_type2` = 7, `stat_value2` = 1034, `stat_type3` = 6, `stat_value3` = 286, `stat_type4` = 32, `stat_value4` = 453, `stat_type5` = 45, `stat_value5` = 1182
WHERE `entry` IN (104951, 105056);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 31, `stat_value3` = 243, `stat_type4` = 36, `stat_value4` = 215, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (104963);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 31, `stat_value3` = 230, `stat_type4` = 32, `stat_value4` = 300, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (104964);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 6, `stat_value3` = 327, `stat_type4` = 32, `stat_value4` = 251, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (104965, 105002, 105045, 105101);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 739, `stat_type2` = 7, `stat_value2` = 899, `stat_type3` = 36, `stat_value3` = 302, `stat_type4` = 32, `stat_value4` = 276, `stat_type5` = 45, `stat_value5` = 1028
WHERE `entry` IN (104966);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 675, `stat_type2` = 7, `stat_value2` = 771, `stat_type3` = 31, `stat_value3` = 231, `stat_type4` = 36, `stat_value4` = 251, `stat_type5` = 45, `stat_value5` = 554
WHERE `entry` IN (104967);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 674, `stat_type2` = 7, `stat_value2` = 771, `stat_type3` = 6, `stat_value3` = 378, `stat_type4` = 36, `stat_value4` = 513, `stat_type5` = 45, `stat_value5` = 554
WHERE `entry` IN (104968);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 674, `stat_type3` = 6, `stat_value3` = 323, `stat_type4` = 32, `stat_value4` = 375, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (104969, 105025, 105027);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 32, `stat_value3` = 265, `stat_type4` = 36, `stat_value4` = 265, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (104970, 105105);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 6, `stat_value3` = 270, `stat_type4` = 32, `stat_value4` = 187, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (104971);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 849, `stat_type2` = 7, `stat_value2` = 1034, `stat_type3` = 6, `stat_value3` = 438, `stat_type4` = 32, `stat_value4` = 337, `stat_type5` = 45, `stat_value5` = 1182
WHERE `entry` IN (104972, 105005, 105098);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 6, `stat_value3` = 252, `stat_type4` = 32, `stat_value4` = 206, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (104973);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 675, `stat_type2` = 7, `stat_value2` = 771, `stat_type3` = 6, `stat_value3` = 246, `stat_type4` = 36, `stat_value4` = 236, `stat_type5` = 45, `stat_value5` = 554
WHERE `entry` IN (104975);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 850, `stat_type2` = 7, `stat_value2` = 1034, `stat_type3` = 6, `stat_value3` = 378, `stat_type4` = 36, `stat_value4` = 361, `stat_type5` = 45, `stat_value5` = 1182
WHERE `entry` IN (104979, 105155);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 36, `stat_value3` = 699, `stat_type4` = 45, `stat_value4` = 771, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (104995, 105078, 105102, 105120);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 31, `stat_value3` = 261, `stat_type4` = 32, `stat_value4` = 197, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (104996);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 6, `stat_value3` = 397, `stat_type4` = 36, `stat_value4` = 302, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (104998);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 738, `stat_type2` = 7, `stat_value2` = 899, `stat_type3` = 6, `stat_value3` = 289, `stat_type4` = 36, `stat_value4` = 289, `stat_type5` = 45, `stat_value5` = 1027
WHERE `entry` IN (104999, 105154);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 675, `stat_type2` = 7, `stat_value2` = 771, `stat_type3` = 31, `stat_value3` = 253, `stat_type4` = 36, `stat_value4` = 253, `stat_type5` = 45, `stat_value5` = 554
WHERE `entry` IN (105000);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 32, `stat_value3` = 294, `stat_type4` = 36, `stat_value4` = 236, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (105003);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 31, `stat_value3` = 321, `stat_type4` = 36, `stat_value4` = 257, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (105017);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 849, `stat_type2` = 7, `stat_value2` = 1034, `stat_type3` = 36, `stat_value3` = 776, `stat_type4` = 45, `stat_value4` = 1182, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (105018);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 6, `stat_value3` = 247, `stat_type4` = 36, `stat_value4` = 210, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (105019);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 6, `stat_value3` = 301, `stat_type4` = 36, `stat_value4` = 229, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (105020);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 849, `stat_type2` = 7, `stat_value2` = 1034, `stat_type3` = 6, `stat_value3` = 403, `stat_type4` = 32, `stat_value4` = 336, `stat_type5` = 45, `stat_value5` = 1182
WHERE `entry` IN (105021);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 675, `stat_type2` = 7, `stat_value2` = 771, `stat_type3` = 6, `stat_value3` = 259, `stat_type4` = 36, `stat_value4` = 247, `stat_type5` = 45, `stat_value5` = 554
WHERE `entry` IN (105022);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 32, `stat_value3` = 258, `stat_type4` = 36, `stat_value4` = 223, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (105023);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 6, `stat_value3` = 256, `stat_type4` = 36, `stat_value4` = 201, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (105024);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 6, `stat_value3` = 238, `stat_type4` = 36, `stat_value4` = 220, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (105026);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 32, `stat_value3` = 308, `stat_type4` = 36, `stat_value4` = 390, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (105039);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 849, `stat_type2` = 7, `stat_value2` = 1034, `stat_type3` = 6, `stat_value3` = 419, `stat_type4` = 36, `stat_value4` = 319, `stat_type5` = 45, `stat_value5` = 1182
WHERE `entry` IN (105040, 105073, 105132);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 675, `stat_type2` = 7, `stat_value2` = 771, `stat_type3` = 31, `stat_value3` = 289, `stat_type4` = 36, `stat_value4` = 193, `stat_type5` = 45, `stat_value5` = 554
WHERE `entry` IN (105041);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 850, `stat_type2` = 7, `stat_value2` = 1034, `stat_type3` = 36, `stat_value3` = 378, `stat_type4` = 32, `stat_value4` = 361, `stat_type5` = 45, `stat_value5` = 1182
WHERE `entry` IN (105044);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 739, `stat_type2` = 7, `stat_value2` = 899, `stat_type3` = 6, `stat_value3` = 315, `stat_type4` = 36, `stat_value4` = 263, `stat_type5` = 45, `stat_value5` = 1028
WHERE `entry` IN (105046);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 6, `stat_value3` = 229, `stat_type4` = 36, `stat_value4` = 229, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (105047, 105100);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 738, `stat_type2` = 7, `stat_value2` = 899, `stat_type3` = 6, `stat_value3` = 289, `stat_type4` = 32, `stat_value4` = 289, `stat_type5` = 45, `stat_value5` = 1027
WHERE `entry` IN (105048);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 674, `stat_type3` = 6, `stat_value3` = 316, `stat_type4` = 36, `stat_value4` = 382, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (105050);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 850, `stat_type2` = 7, `stat_value2` = 1034, `stat_type3` = 6, `stat_value3` = 378, `stat_type4` = 32, `stat_value4` = 361, `stat_type5` = 45, `stat_value5` = 1182
WHERE `entry` IN (105054, 105072);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 739, `stat_type2` = 7, `stat_value2` = 899, `stat_type3` = 31, `stat_value3` = 224, `stat_type4` = 36, `stat_value4` = 354, `stat_type5` = 45, `stat_value5` = 1028
WHERE `entry` IN (105059);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 31, `stat_value3` = 327, `stat_type4` = 32, `stat_value4` = 251, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (105071);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 675, `stat_type2` = 7, `stat_value2` = 771, `stat_type3` = 6, `stat_value3` = 229, `stat_type4` = 36, `stat_value4` = 180, `stat_type5` = 45, `stat_value5` = 554
WHERE `entry` IN (105075);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 675, `stat_type2` = 7, `stat_value2` = 771, `stat_type3` = 6, `stat_value3` = 275, `stat_type4` = 32, `stat_value4` = 231, `stat_type5` = 45, `stat_value5` = 554
WHERE `entry` IN (105076);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 675, `stat_type2` = 7, `stat_value2` = 771, `stat_type3` = 6, `stat_value3` = 427, `stat_type4` = 36, `stat_value4` = 464, `stat_type5` = 45, `stat_value5` = 554
WHERE `entry` IN (105077);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 850, `stat_type2` = 7, `stat_value2` = 1034, `stat_type3` = 6, `stat_value3` = 311, `stat_type4` = 32, `stat_value4` = 428, `stat_type5` = 45, `stat_value5` = 1182
WHERE `entry` IN (105080);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 849, `stat_type2` = 7, `stat_value2` = 1034, `stat_type3` = 6, `stat_value3` = 411, `stat_type4` = 32, `stat_value4` = 328, `stat_type5` = 45, `stat_value5` = 1182
WHERE `entry` IN (105081);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 36, `stat_value3` = 458, `stat_type4` = 45, `stat_value4` = 771, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (105093);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 849, `stat_type2` = 7, `stat_value2` = 1034, `stat_type3` = 36, `stat_value3` = 386, `stat_type4` = 32, `stat_value4` = 353, `stat_type5` = 45, `stat_value5` = 1182
WHERE `entry` IN (105094);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 675, `stat_type2` = 7, `stat_value2` = 771, `stat_type3` = 6, `stat_value3` = 270, `stat_type4` = 36, `stat_value4` = 212, `stat_type5` = 45, `stat_value5` = 554
WHERE `entry` IN (105095);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 6, `stat_value3` = 211, `stat_type4` = 36, `stat_value4` = 319, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (105097, 105814);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 31, `stat_value3` = 210, `stat_type4` = 36, `stat_value4` = 272, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (105107);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 675, `stat_type2` = 7, `stat_value2` = 771, `stat_type3` = 36, `stat_value3` = 506, `stat_type4` = 45, `stat_value4` = 554, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (105108);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 32, `stat_value3` = 259, `stat_type4` = 36, `stat_value4` = 271, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (105115);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 1012, `stat_type2` = 45, `stat_value2` = 1397, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (105117);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 32, `stat_value3` = 229, `stat_type4` = 36, `stat_value4` = 229, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (105128);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 675, `stat_type2` = 7, `stat_value2` = 771, `stat_type3` = 31, `stat_value3` = 238, `stat_type4` = 36, `stat_value4` = 268, `stat_type5` = 45, `stat_value5` = 554
WHERE `entry` IN (105130);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 850, `stat_type2` = 7, `stat_value2` = 1034, `stat_type3` = 6, `stat_value3` = 311, `stat_type4` = 36, `stat_value4` = 428, `stat_type5` = 45, `stat_value5` = 1182
WHERE `entry` IN (105131);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 36, `stat_value3` = 482, `stat_type4` = 45, `stat_value4` = 771, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (105152);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 849, `stat_type2` = 7, `stat_value2` = 1034, `stat_type3` = 6, `stat_value3` = 394, `stat_type4` = 36, `stat_value4` = 345, `stat_type5` = 45, `stat_value5` = 1182
WHERE `entry` IN (105156);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 739, `stat_type2` = 7, `stat_value2` = 899, `stat_type3` = 6, `stat_value3` = 334, `stat_type4` = 36, `stat_value4` = 244, `stat_type5` = 45, `stat_value5` = 1028
WHERE `entry` IN (105157);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 6, `stat_value3` = 289, `stat_type4` = 32, `stat_value4` = 250, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105169);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 751, `stat_type2` = 7, `stat_value2` = 914, `stat_type3` = 6, `stat_value3` = 332, `stat_type4` = 32, `stat_value4` = 256, `stat_type5` = 45, `stat_value5` = 1045
WHERE `entry` IN (105170);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 864, `stat_type2` = 7, `stat_value2` = 1052, `stat_type3` = 36, `stat_value3` = 376, `stat_type4` = 32, `stat_value4` = 376, `stat_type5` = 45, `stat_value5` = 1202
WHERE `entry` IN (105171, 105355);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 686, `stat_type2` = 7, `stat_value2` = 784, `stat_type3` = 31, `stat_value3` = 208, `stat_type4` = 36, `stat_value4` = 208, `stat_type5` = 45, `stat_value5` = 564
WHERE `entry` IN (105172);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 686, `stat_type2` = 7, `stat_value2` = 784, `stat_type3` = 6, `stat_value3` = 298, `stat_type4` = 36, `stat_value4` = 217, `stat_type5` = 45, `stat_value5` = 564
WHERE `entry` IN (105174);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 6, `stat_value3` = 352, `stat_type4` = 36, `stat_value4` = 358, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105175, 105179, 105197);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 563, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 6, `stat_value3` = 186, `stat_type4` = 32, `stat_value4` = 279, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105176);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 6, `stat_value3` = 265, `stat_type4` = 32, `stat_value4` = 274, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105177);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 6, `stat_value3` = 281, `stat_type4` = 36, `stat_value4` = 307, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105178, 105348, 105397, 105402);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 31, `stat_value3` = 279, `stat_type4` = 36, `stat_value4` = 432, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105190);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 864, `stat_type2` = 7, `stat_value2` = 1052, `stat_type3` = 31, `stat_value3` = 293, `stat_type4` = 36, `stat_value4` = 458, `stat_type5` = 45, `stat_value5` = 1202
WHERE `entry` IN (105191, 105246);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 751, `stat_type2` = 7, `stat_value2` = 914, `stat_type3` = 31, `stat_value3` = 243, `stat_type4` = 36, `stat_value4` = 345, `stat_type5` = 45, `stat_value5` = 1045
WHERE `entry` IN (105192);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 6, `stat_value3` = 247, `stat_type4` = 36, `stat_value4` = 219, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105193, 105253, 105328);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 686, `stat_type2` = 7, `stat_value2` = 784, `stat_type3` = 31, `stat_value3` = 283, `stat_type4` = 32, `stat_value4` = 231, `stat_type5` = 45, `stat_value5` = 564
WHERE `entry` IN (105194);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 6, `stat_value3` = 291, `stat_type4` = 36, `stat_value4` = 199, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105195);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 751, `stat_type2` = 7, `stat_value2` = 914, `stat_type3` = 6, `stat_value3` = 313, `stat_type4` = 32, `stat_value4` = 275, `stat_type5` = 45, `stat_value5` = 1045
WHERE `entry` IN (105196);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 751, `stat_type2` = 7, `stat_value2` = 914, `stat_type3` = 6, `stat_value3` = 287, `stat_type4` = 32, `stat_value4` = 301, `stat_type5` = 45, `stat_value5` = 1045
WHERE `entry` IN (105198);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 6, `stat_value3` = 271, `stat_type4` = 36, `stat_value4` = 268, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105199);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 864, `stat_type2` = 7, `stat_value2` = 1052, `stat_type3` = 6, `stat_value3` = 293, `stat_type4` = 32, `stat_value4` = 458, `stat_type5` = 45, `stat_value5` = 1202
WHERE `entry` IN (105200, 105305);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 31, `stat_value3` = 247, `stat_type4` = 36, `stat_value4` = 219, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105212);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 31, `stat_value3` = 236, `stat_type4` = 32, `stat_value4` = 303, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105213);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 6, `stat_value3` = 332, `stat_type4` = 32, `stat_value4` = 256, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105214, 105251, 105294, 105350);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 751, `stat_type2` = 7, `stat_value2` = 914, `stat_type3` = 36, `stat_value3` = 306, `stat_type4` = 32, `stat_value4` = 281, `stat_type5` = 45, `stat_value5` = 1045
WHERE `entry` IN (105215);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 686, `stat_type2` = 7, `stat_value2` = 784, `stat_type3` = 31, `stat_value3` = 235, `stat_type4` = 36, `stat_value4` = 255, `stat_type5` = 45, `stat_value5` = 564
WHERE `entry` IN (105216);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 686, `stat_type2` = 7, `stat_value2` = 784, `stat_type3` = 6, `stat_value3` = 391, `stat_type4` = 36, `stat_value4` = 515, `stat_type5` = 45, `stat_value5` = 564
WHERE `entry` IN (105217);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 6, `stat_value3` = 331, `stat_type4` = 32, `stat_value4` = 380, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105218, 105274, 105276);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 32, `stat_value3` = 271, `stat_type4` = 36, `stat_value4` = 268, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105219, 105354);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 6, `stat_value3` = 275, `stat_type4` = 32, `stat_value4` = 191, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105220);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 864, `stat_type2` = 7, `stat_value2` = 1052, `stat_type3` = 6, `stat_value3` = 445, `stat_type4` = 32, `stat_value4` = 344, `stat_type5` = 45, `stat_value5` = 1202
WHERE `entry` IN (105221, 105254, 105347);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 6, `stat_value3` = 256, `stat_type4` = 32, `stat_value4` = 209, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105222);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 686, `stat_type2` = 7, `stat_value2` = 784, `stat_type3` = 6, `stat_value3` = 250, `stat_type4` = 36, `stat_value4` = 240, `stat_type5` = 45, `stat_value5` = 563
WHERE `entry` IN (105224);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 864, `stat_type2` = 7, `stat_value2` = 1052, `stat_type3` = 6, `stat_value3` = 376, `stat_type4` = 36, `stat_value4` = 376, `stat_type5` = 45, `stat_value5` = 1202
WHERE `entry` IN (105227);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 864, `stat_type2` = 7, `stat_value2` = 1052, `stat_type3` = 6, `stat_value3` = 384, `stat_type4` = 36, `stat_value4` = 367, `stat_type5` = 45, `stat_value5` = 1202
WHERE `entry` IN (105228, 105404);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 36, `stat_value3` = 711, `stat_type4` = 45, `stat_value4` = 784, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (105244, 105327, 105351, 105369);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 31, `stat_value3` = 265, `stat_type4` = 32, `stat_value4` = 200, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105245);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 563, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 6, `stat_value3` = 404, `stat_type4` = 36, `stat_value4` = 306, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105247);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 751, `stat_type2` = 7, `stat_value2` = 915, `stat_type3` = 6, `stat_value3` = 294, `stat_type4` = 36, `stat_value4` = 294, `stat_type5` = 45, `stat_value5` = 1045
WHERE `entry` IN (105248, 105403);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 686, `stat_type2` = 7, `stat_value2` = 784, `stat_type3` = 31, `stat_value3` = 257, `stat_type4` = 36, `stat_value4` = 257, `stat_type5` = 45, `stat_value5` = 564
WHERE `entry` IN (105249);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 32, `stat_value3` = 300, `stat_type4` = 36, `stat_value4` = 239, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105252);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 31, `stat_value3` = 326, `stat_type4` = 36, `stat_value4` = 262, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105266);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 864, `stat_type2` = 7, `stat_value2` = 1052, `stat_type3` = 36, `stat_value3` = 789, `stat_type4` = 45, `stat_value4` = 1202, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (105267);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 6, `stat_value3` = 251, `stat_type4` = 36, `stat_value4` = 214, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105268);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 6, `stat_value3` = 306, `stat_type4` = 36, `stat_value4` = 233, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105269);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 864, `stat_type2` = 7, `stat_value2` = 1052, `stat_type3` = 6, `stat_value3` = 408, `stat_type4` = 32, `stat_value4` = 343, `stat_type5` = 45, `stat_value5` = 1202
WHERE `entry` IN (105270);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 686, `stat_type2` = 7, `stat_value2` = 784, `stat_type3` = 6, `stat_value3` = 265, `stat_type4` = 36, `stat_value4` = 249, `stat_type5` = 45, `stat_value5` = 564
WHERE `entry` IN (105271);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 563, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 32, `stat_value3` = 263, `stat_type4` = 36, `stat_value4` = 227, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105272);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 6, `stat_value3` = 261, `stat_type4` = 36, `stat_value4` = 205, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105273);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 6, `stat_value3` = 242, `stat_type4` = 36, `stat_value4` = 224, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105275);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 32, `stat_value3` = 316, `stat_type4` = 36, `stat_value4` = 395, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105288);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 864, `stat_type2` = 7, `stat_value2` = 1052, `stat_type3` = 6, `stat_value3` = 425, `stat_type4` = 36, `stat_value4` = 327, `stat_type5` = 45, `stat_value5` = 1202
WHERE `entry` IN (105289, 105322, 105381);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 686, `stat_type2` = 7, `stat_value2` = 784, `stat_type3` = 31, `stat_value3` = 294, `stat_type4` = 36, `stat_value4` = 196, `stat_type5` = 45, `stat_value5` = 563
WHERE `entry` IN (105290);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 864, `stat_type2` = 7, `stat_value2` = 1052, `stat_type3` = 36, `stat_value3` = 384, `stat_type4` = 32, `stat_value4` = 367, `stat_type5` = 45, `stat_value5` = 1202
WHERE `entry` IN (105293);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 751, `stat_type2` = 7, `stat_value2` = 914, `stat_type3` = 6, `stat_value3` = 319, `stat_type4` = 36, `stat_value4` = 268, `stat_type5` = 45, `stat_value5` = 1045
WHERE `entry` IN (105295);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 6, `stat_value3` = 233, `stat_type4` = 36, `stat_value4` = 233, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105296, 105349);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 751, `stat_type2` = 7, `stat_value2` = 915, `stat_type3` = 6, `stat_value3` = 294, `stat_type4` = 32, `stat_value4` = 294, `stat_type5` = 45, `stat_value5` = 1045
WHERE `entry` IN (105297);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 6, `stat_value3` = 323, `stat_type4` = 36, `stat_value4` = 387, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105299);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 864, `stat_type2` = 7, `stat_value2` = 1052, `stat_type3` = 6, `stat_value3` = 384, `stat_type4` = 32, `stat_value4` = 367, `stat_type5` = 45, `stat_value5` = 1202
WHERE `entry` IN (105303, 105321);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 751, `stat_type2` = 7, `stat_value2` = 914, `stat_type3` = 31, `stat_value3` = 230, `stat_type4` = 36, `stat_value4` = 357, `stat_type5` = 45, `stat_value5` = 1045
WHERE `entry` IN (105308);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 31, `stat_value3` = 332, `stat_type4` = 32, `stat_value4` = 256, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105320);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 686, `stat_type2` = 7, `stat_value2` = 784, `stat_type3` = 6, `stat_value3` = 233, `stat_type4` = 36, `stat_value4` = 183, `stat_type5` = 45, `stat_value5` = 564
WHERE `entry` IN (105324);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 686, `stat_type2` = 7, `stat_value2` = 784, `stat_type3` = 6, `stat_value3` = 282, `stat_type4` = 32, `stat_value4` = 233, `stat_type5` = 45, `stat_value5` = 564
WHERE `entry` IN (105325);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 686, `stat_type2` = 7, `stat_value2` = 784, `stat_type3` = 6, `stat_value3` = 439, `stat_type4` = 36, `stat_value4` = 467, `stat_type5` = 45, `stat_value5` = 564
WHERE `entry` IN (105326);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 864, `stat_type2` = 7, `stat_value2` = 1052, `stat_type3` = 6, `stat_value3` = 318, `stat_type4` = 32, `stat_value4` = 433, `stat_type5` = 45, `stat_value5` = 1202
WHERE `entry` IN (105329);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 864, `stat_type2` = 7, `stat_value2` = 1052, `stat_type3` = 6, `stat_value3` = 417, `stat_type4` = 32, `stat_value4` = 334, `stat_type5` = 45, `stat_value5` = 1202
WHERE `entry` IN (105330);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 36, `stat_value3` = 466, `stat_type4` = 45, `stat_value4` = 784, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (105342);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 864, `stat_type2` = 7, `stat_value2` = 1052, `stat_type3` = 36, `stat_value3` = 392, `stat_type4` = 32, `stat_value4` = 359, `stat_type5` = 45, `stat_value5` = 1202
WHERE `entry` IN (105343);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 686, `stat_type2` = 7, `stat_value2` = 784, `stat_type3` = 6, `stat_value3` = 275, `stat_type4` = 36, `stat_value4` = 215, `stat_type5` = 45, `stat_value5` = 564
WHERE `entry` IN (105344);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 563, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 6, `stat_value3` = 218, `stat_type4` = 36, `stat_value4` = 321, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105346);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 563, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 31, `stat_value3` = 214, `stat_type4` = 36, `stat_value4` = 276, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105356);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 686, `stat_type2` = 7, `stat_value2` = 784, `stat_type3` = 36, `stat_value3` = 515, `stat_type4` = 45, `stat_value4` = 564, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (105357);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 32, `stat_value3` = 265, `stat_type4` = 36, `stat_value4` = 274, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105364);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 1029, `stat_type2` = 45, `stat_value2` = 1421, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (105366);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 32, `stat_value3` = 233, `stat_type4` = 36, `stat_value4` = 233, `stat_type5` = 45, `stat_value5` = 784
WHERE `entry` IN (105377);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 686, `stat_type2` = 7, `stat_value2` = 784, `stat_type3` = 31, `stat_value3` = 242, `stat_type4` = 36, `stat_value4` = 273, `stat_type5` = 45, `stat_value5` = 564
WHERE `entry` IN (105379);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 864, `stat_type2` = 7, `stat_value2` = 1052, `stat_type3` = 6, `stat_value3` = 318, `stat_type4` = 36, `stat_value4` = 433, `stat_type5` = 45, `stat_value5` = 1202
WHERE `entry` IN (105380);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 36, `stat_value3` = 539, `stat_type4` = 45, `stat_value4` = 784, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (105382);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 864, `stat_type2` = 7, `stat_value2` = 1052, `stat_type3` = 36, `stat_value3` = 751, `stat_type4` = 45, `stat_value4` = 1202, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (105398);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 564, `stat_type2` = 7, `stat_value2` = 686, `stat_type3` = 36, `stat_value3` = 490, `stat_type4` = 45, `stat_value4` = 784, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (105401);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 864, `stat_type2` = 7, `stat_value2` = 1052, `stat_type3` = 6, `stat_value3` = 400, `stat_type4` = 36, `stat_value4` = 351, `stat_type5` = 45, `stat_value5` = 1202
WHERE `entry` IN (105405);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 751, `stat_type2` = 7, `stat_value2` = 914, `stat_type3` = 6, `stat_value3` = 338, `stat_type4` = 36, `stat_value4` = 249, `stat_type5` = 45, `stat_value5` = 1045
WHERE `entry` IN (105406);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 680, `stat_type2` = 7, `stat_value2` = 777, `stat_type3` = 6, `stat_value3` = 296, `stat_type4` = 36, `stat_value4` = 214, `stat_type5` = 45, `stat_value5` = 559
WHERE `entry` IN (105423);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 680, `stat_type2` = 7, `stat_value2` = 777, `stat_type3` = 31, `stat_value3` = 281, `stat_type4` = 32, `stat_value4` = 230, `stat_type5` = 45, `stat_value5` = 559
WHERE `entry` IN (105443);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 680, `stat_type2` = 7, `stat_value2` = 777, `stat_type3` = 31, `stat_value3` = 233, `stat_type4` = 36, `stat_value4` = 252, `stat_type5` = 45, `stat_value5` = 559
WHERE `entry` IN (105465);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 680, `stat_type2` = 7, `stat_value2` = 777, `stat_type3` = 6, `stat_value3` = 248, `stat_type4` = 36, `stat_value4` = 238, `stat_type5` = 45, `stat_value5` = 558
WHERE `entry` IN (105473);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 680, `stat_type2` = 7, `stat_value2` = 777, `stat_type3` = 31, `stat_value3` = 255, `stat_type4` = 36, `stat_value4` = 255, `stat_type5` = 45, `stat_value5` = 559
WHERE `entry` IN (105498);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 680, `stat_type2` = 7, `stat_value2` = 777, `stat_type3` = 6, `stat_value3` = 264, `stat_type4` = 36, `stat_value4` = 246, `stat_type5` = 45, `stat_value5` = 559
WHERE `entry` IN (105520);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 680, `stat_type2` = 7, `stat_value2` = 777, `stat_type3` = 31, `stat_value3` = 291, `stat_type4` = 36, `stat_value4` = 194, `stat_type5` = 45, `stat_value5` = 559
WHERE `entry` IN (105539);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 680, `stat_type2` = 7, `stat_value2` = 777, `stat_type3` = 6, `stat_value3` = 280, `stat_type4` = 32, `stat_value4` = 230, `stat_type5` = 45, `stat_value5` = 559
WHERE `entry` IN (105574);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 680, `stat_type2` = 7, `stat_value2` = 777, `stat_type3` = 6, `stat_value3` = 272, `stat_type4` = 36, `stat_value4` = 214, `stat_type5` = 45, `stat_value5` = 559
WHERE `entry` IN (105593);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 680, `stat_type2` = 7, `stat_value2` = 777, `stat_type3` = 36, `stat_value3` = 510, `stat_type4` = 45, `stat_value4` = 559, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (105606);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 1020, `stat_type2` = 45, `stat_value2` = 1409, `stat_type3` = 0, `stat_value3` = 0, `stat_type4` = 0, `stat_value4` = 0, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (105615);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 680, `stat_type2` = 7, `stat_value2` = 777, `stat_type3` = 31, `stat_value3` = 240, `stat_type4` = 36, `stat_value4` = 270, `stat_type5` = 45, `stat_value5` = 559
WHERE `entry` IN (105628);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 6, `stat_value3` = 346, `stat_type4` = 36, `stat_value4` = 428, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (105755);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 6, `stat_value3` = 346, `stat_type4` = 32, `stat_value4` = 428, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (105756);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 36, `stat_value3` = 773, `stat_type4` = 45, `stat_value4` = 1178, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (105757);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 6, `stat_value3` = 329, `stat_type4` = 32, `stat_value4` = 444, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (105760);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 673, `stat_type2` = 7, `stat_value2` = 769, `stat_type3` = 31, `stat_value3` = 245, `stat_type4` = 36, `stat_value4` = 235, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (105763);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 673, `stat_type2` = 7, `stat_value2` = 769, `stat_type3` = 6, `stat_value3` = 231, `stat_type4` = 36, `stat_value4` = 249, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (105764);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 6, `stat_value3` = 352, `stat_type4` = 32, `stat_value4` = 384, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (105770);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 6, `stat_value3` = 417, `stat_type4` = 32, `stat_value4` = 320, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (105771);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 31, `stat_value3` = 441, `stat_type4` = 36, `stat_value4` = 296, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (105773, 105808);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 6, `stat_value3` = 328, `stat_type4` = 32, `stat_value4` = 409, `stat_type5` = 45, `stat_value5` = 1178
WHERE `entry` IN (105774);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 6, `stat_value3` = 336, `stat_type4` = 36, `stat_value4` = 400, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (105775);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 295, `stat_type4` = 36, `stat_value4` = 282, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (105776);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 244, `stat_type4` = 32, `stat_value4` = 332, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (105778, 105780);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 31, `stat_value3` = 251, `stat_type4` = 36, `stat_value4` = 326, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (105781);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 244, `stat_type4` = 36, `stat_value4` = 332, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (105784);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 269, `stat_type4` = 32, `stat_value4` = 187, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (105787);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 672, `stat_type3` = 6, `stat_value3` = 210, `stat_type4` = 36, `stat_value4` = 246, `stat_type5` = 45, `stat_value5` = 768
WHERE `entry` IN (105788);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 672, `stat_type3` = 31, `stat_value3` = 210, `stat_type4` = 36, `stat_value4` = 246, `stat_type5` = 45, `stat_value5` = 768
WHERE `entry` IN (105789);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 553, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 183, `stat_type4` = 36, `stat_value4` = 274, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (105790);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 552, `stat_type2` = 7, `stat_value2` = 673, `stat_type3` = 6, `stat_value3` = 201, `stat_type4` = 32, `stat_value4` = 256, `stat_type5` = 45, `stat_value5` = 769
WHERE `entry` IN (105791);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 737, `stat_type2` = 7, `stat_value2` = 897, `stat_type3` = 6, `stat_value3` = 245, `stat_type4` = 32, `stat_value4` = 332, `stat_type5` = 45, `stat_value5` = 1025
WHERE `entry` IN (105795);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 737, `stat_type2` = 7, `stat_value2` = 897, `stat_type3` = 31, `stat_value3` = 332, `stat_type4` = 36, `stat_value4` = 245, `stat_type5` = 45, `stat_value5` = 1025
WHERE `entry` IN (105797);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 736, `stat_type2` = 7, `stat_value2` = 897, `stat_type3` = 6, `stat_value3` = 263, `stat_type4` = 32, `stat_value4` = 313, `stat_type5` = 45, `stat_value5` = 1025
WHERE `entry` IN (105798);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 736, `stat_type2` = 7, `stat_value2` = 897, `stat_type3` = 6, `stat_value3` = 288, `stat_type4` = 32, `stat_value4` = 288, `stat_type5` = 45, `stat_value5` = 1025
WHERE `entry` IN (105799);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 736, `stat_type2` = 7, `stat_value2` = 897, `stat_type3` = 6, `stat_value3` = 282, `stat_type4` = 32, `stat_value4` = 295, `stat_type5` = 45, `stat_value5` = 1025
WHERE `entry` IN (105802);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 6, `stat_value3` = 441, `stat_type4` = 32, `stat_value4` = 296, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (105804, 105811);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 6, `stat_value3` = 360, `stat_type4` = 36, `stat_value4` = 376, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (105806);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 847, `stat_type2` = 7, `stat_value2` = 1031, `stat_type3` = 6, `stat_value3` = 312, `stat_type4` = 36, `stat_value4` = 425, `stat_type5` = 45, `stat_value5` = 1179
WHERE `entry` IN (105810);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 31, `stat_value3` = 200, `stat_type4` = 36, `stat_value4` = 330, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (105813);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 675, `stat_type2` = 7, `stat_value2` = 771, `stat_type3` = 36, `stat_value3` = 410, `stat_type4` = 45, `stat_value4` = 554, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (105815);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 675, `stat_type2` = 7, `stat_value2` = 771, `stat_type3` = 6, `stat_value3` = 205, `stat_type4` = 36, `stat_value4` = 205, `stat_type5` = 45, `stat_value5` = 554
WHERE `entry` IN (105816);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 6, `stat_value3` = 224, `stat_type4` = 36, `stat_value4` = 306, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (105820);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 554, `stat_type2` = 7, `stat_value2` = 675, `stat_type3` = 6, `stat_value3` = 206, `stat_type4` = 32, `stat_value4` = 324, `stat_type5` = 45, `stat_value5` = 771
WHERE `entry` IN (105821);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 31, `stat_value3` = 203, `stat_type4` = 36, `stat_value4` = 331, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (105827);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 680, `stat_type2` = 7, `stat_value2` = 777, `stat_type3` = 36, `stat_value3` = 413, `stat_type4` = 45, `stat_value4` = 559, `stat_type5` = 0, `stat_value5` = 0
WHERE `entry` IN (105829);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 680, `stat_type2` = 7, `stat_value2` = 778, `stat_type3` = 6, `stat_value3` = 207, `stat_type4` = 36, `stat_value4` = 207, `stat_type5` = 45, `stat_value5` = 559
WHERE `entry` IN (105830);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 6, `stat_value3` = 227, `stat_type4` = 36, `stat_value4` = 308, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (105834);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 559, `stat_type2` = 7, `stat_value2` = 680, `stat_type3` = 6, `stat_value3` = 209, `stat_type4` = 32, `stat_value4` = 325, `stat_type5` = 45, `stat_value5` = 777
WHERE `entry` IN (105835);
UPDATE `item_template` SET `stat_type1` = 5, `stat_value1` = 673, `stat_type2` = 7, `stat_value2` = 769, `stat_type3` = 36, `stat_value3` = 498, `stat_type4` = 32, `stat_value4` = 391, `stat_type5` = 45, `stat_value5` = 552
WHERE `entry` IN (105922);
