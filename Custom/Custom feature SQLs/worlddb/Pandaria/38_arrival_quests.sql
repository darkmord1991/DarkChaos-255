-- Pandaria: the arrival quest can also be taken where the teleporter puts you down
--
-- The first quest of the Jade Forest (The Mission 29548 for the Alliance, Into the Mists 29690 for the Horde) was only
-- given by the two envoys on map 753. Who came by the teleporter stood beside Sully McLeary or General Nazgrim, who
-- take this quest but did not offer it, and every ground quest of the start asks for it. Now both also give it.
-- Horde: taking it there starts the ride on Hellscream's Fist, as with the envoy; without the ship it is handed in on
-- the spot. Bots stay on the ground.
-- Works from the next start of the server. Safe to run twice.

DELETE FROM `creature_queststarter` WHERE (`id`, `quest`) IN ((54616, 29548), (66656, 29690));
INSERT INTO `creature_queststarter` (`id`, `quest`) VALUES
(54616, 29548), -- Sully "The Pickle" McLeary: The Mission
(66656, 29690); -- General Nazgrim, Thunder Hold: Into the Mists
