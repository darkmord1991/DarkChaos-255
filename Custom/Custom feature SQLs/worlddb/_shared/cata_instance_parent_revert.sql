-- DarkChaos: undo cata_instance_parent.sql (the seven Cata instances back to parent 0, as ported).
UPDATE `instance_template` SET `parent` = 0 WHERE `map` IN (725, 657, 755, 644, 754, 670, 671);
