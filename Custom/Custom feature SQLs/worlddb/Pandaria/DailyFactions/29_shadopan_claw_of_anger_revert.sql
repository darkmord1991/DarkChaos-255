-- Pandaria, daily hubs of 230: Shado-Pan (Townlong Steppes): takes back 29_shadopan_claw_of_anger.sql

DELETE FROM `creature_loot_template` WHERE (`Entry`, `Item`, `Reference`, `GroupId`) IN ((2360491,89317,0,0));

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 1 AND `SourceGroup` = 2360491 AND `SourceEntry` = 89317;
