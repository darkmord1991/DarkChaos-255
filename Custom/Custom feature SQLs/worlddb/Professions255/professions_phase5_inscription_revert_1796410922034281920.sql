-- DarkChaos professions phase 5.2: undo rev_1796410922034281300.sql (generated with it; values as they were then).
-- Apply to acore_world, then restart the worldserver. New item and creature templates stay:
-- nothing references them after this file.

-- inscription: recipes, trainer rows, enchants, ranks and groups gone
DELETE FROM `trainer_spell` WHERE `SpellId` IN (111645, 111646, 112045, 126994, 126995, 126996, 126997, 127016, 127017, 127018, 127019, 127020, 127021, 127023, 127024);
DELETE FROM `spell_dbc` WHERE `ID` IN (111645, 111646, 111922, 112045, 113045, 113046, 113047, 113048, 121192, 121193, 121194, 121195, 126994, 126995, 126996, 126997, 127012, 127013, 127014, 127015, 127016, 127017, 127018, 127019, 127020, 127021, 127023, 127024);
DELETE FROM `skilllineability_dbc` WHERE `ID` IN (61366, 61367, 61368, 61369, 61370, 61371, 61372, 61373, 61374, 61375, 61376, 61377, 61378, 61379, 61380);
DELETE FROM `spellitemenchantment_dbc` WHERE `ID` IN (4803, 4804, 4805, 4806, 4907, 4908, 4909, 4910, 4912, 4913, 4914, 4915);
DELETE FROM `spell_group` WHERE `spell_id` IN (111922);

DELETE FROM `itemdisplayinfo_dbc` WHERE `ID` IN (8237052, 8463462, 8632260, 8632261, 8632655, 8632656, 8633005, 8633008);
DELETE FROM `item_dbc` WHERE `ID` IN (79251, 79253, 79254, 79255, 79257, 83006, 83007, 87559, 87560, 87577, 87578, 87579, 87580, 87581, 87582, 87584, 87585);
