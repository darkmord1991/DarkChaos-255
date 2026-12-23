-- Pandaria, daily hubs of 230: the Klaxxi (Dread Wastes): takes back 14_klaxxi_loot.sql

DELETE FROM `gameobject_questitem` WHERE (`GameObjectEntry`, `Idx`) IN ((213319,0));

DELETE FROM `gameobject_loot_template` WHERE (`Entry`, `Item`) IN ((42824,85664));
