-- Undo of 09_cpp_port_bindings.sql (Gate of the Setting Sun, map 962). None of these rows existed before it.

DELETE FROM `conditions` WHERE `SourceTypeOrReferenceId` = 13 AND `SourceEntry` IN (106874,107121,107324,107343,113645,114971,115458,116297,118795,124656,124995,124999);
