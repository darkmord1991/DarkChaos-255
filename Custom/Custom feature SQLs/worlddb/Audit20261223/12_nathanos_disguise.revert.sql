-- Undo of 12_nathanos_disguise.sql: the server uses the row of AreaGroup.dbc again
DELETE FROM `areagroup_dbc` WHERE `ID` = 25;
