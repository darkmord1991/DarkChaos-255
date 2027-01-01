-- Takes back 20_cone_angles.sql: the seven spells use the 104 degrees of the server again.
-- For the database acore_world. Takes effect at the next restart, or at once with ".reload spell_cone".

DELETE FROM `spell_cone` WHERE `ID` IN (79923, 80195, 80807, 81828, 92640, 92651, 92656);
