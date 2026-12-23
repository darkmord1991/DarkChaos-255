-- Pandaria, daily hubs of 230: Shado-Pan (Townlong Steppes): takes back 27_shadopan_rotation.sql

DELETE FROM `game_event` WHERE `eventEntry` IN (204,205,206,207,208);

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 19 AND `SourceGroup` = 0 AND `SourceEntry` IN (31039,31040,31041,31042,31043,31044,31045,31046,31047,31048,31049,31061,31062,31105,31106,31113,31114,31116,31117,31118,31119,31120,31196,31197,31198,31199,31200,31201,31203,31204);
