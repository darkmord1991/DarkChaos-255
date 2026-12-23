-- Pandaria, daily hubs of 230: the August Celestials (four temples): takes back 32_celestials_spawns.sql

DELETE FROM `spell_area` WHERE (`spell`, `area`, `quest_start`, `aura_spell`, `racemask`, `gender`) IN ((49416,6174,30879,0,0,2), (49416,6174,30881,0,0,2), (49416,6174,30883,0,0,2), (49416,6174,30907,0,0,2), (49417,5974,30068,0,0,2), (49417,6174,30880,0,0,2), (49417,6174,30882,0,0,2), (49417,6174,30885,0,0,2), (49417,6174,30902,0,0,2));
