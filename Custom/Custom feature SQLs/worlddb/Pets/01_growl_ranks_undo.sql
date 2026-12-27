-- Takes the seven ranks of 01_growl_ranks.sql out again. Database: acore_world, server stopped.
-- Run 02_growl_ranks_undo_characters.sql too.

DELETE FROM `spell_ranks` WHERE `spell_id` BETWEEN 970001 AND 970007;
