-- Mogu'shan Vaults: the helper creature under Elegon's floor leaves the raid alone
--
-- Database: acore_world. Active after a restart of the worldserver.
--
-- The Energy Vortex Stalker (61330) in the middle of Elegon's platform is hostile (faction 2191), has no script and no
-- flags. It attacks everybody near it, cannot walk on the floor and starts again at once: seen on 2026-12-24 from 12:07
-- CET, when ten bots stayed in combat for minutes after Elegon was dead. Players would stay in combat as well.
-- It gets the flags of a helper: not attackable (2), immune to players (256) and creatures (512), not selectable
-- (33554432). Its look (aura 118983) stays.
-- Way back: 51_elegon_stalker_revert.sql. Safe to run twice.

UPDATE `creature_template` SET `unit_flags` = 33555202 WHERE `entry` = 61330 AND `unit_flags` = 0;
