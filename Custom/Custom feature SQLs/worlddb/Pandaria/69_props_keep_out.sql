-- Raids and dungeons of Pandaria: props that nobody can target no longer start fights (2026-12-25).
--
-- These creatures are decoration: not selectable, hostile, no script. Without an AI name the server gave them the one of an
-- ordinary enemy. In Siege of Orgrimmar two Tesla Coils and two Levers of Thok's room attacked the raid, followed it for 600 yards
-- and held it in combat for good: no resurrection, no rest, no way to kill them. The other entries are built the same way.
-- Now they do nothing, and area spells of players pass them by (256 = immune to players).
--
--   Siege of Orgrimmar 73198 Tesla Coil, 73199 Lever
--   Throne of Thunder  64693 Invisible Man, 68398/68696/68697/68698 Lei Shen's conduits (they only speak), 68459 Sewer Boulder,
--                      69381 Malformed Saurok, 69920/69921 Lightning Visual
--   Heart of Fear      64247 Lesser Sha
--   Mogu'shan Palace   63739 Quilen Statue
--   Gate of the Setting Sun 56799 Krik'thik Bombadier
--
-- Run any time, works from the next server start. Can be run twice. Way back: 69_props_keep_out_revert.sql

UPDATE `creature_template` SET `AIName` = 'NullCreatureAI', `unit_flags` = `unit_flags` | 256 WHERE `entry` IN (56799, 63739, 64247, 64693, 68398, 68459, 68696, 68697, 68698, 69381, 69920, 69921, 73198, 73199) AND `ScriptName` = '';
