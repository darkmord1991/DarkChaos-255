# Naxxramas 40 ("special edition") - map 2921

Ported out of `mod-vanilla-naxxramas` (sogladev, commit 5e6f54f) into the DC tree.
C++ lives in `src/server/scripts/DC/Naxx40/`, loaded via `AddDCNaxx40Scripts()`
from `dc_script_loader.cpp`. There is no module any more, so **this SQL is not
applied automatically** - run the files in numeric order, by hand.

| file | what |
|---|---|
| `01_naxx40.sql` | map/difficulty registration, DBC override tables, areatrigger scripts |
| `02_naxx40_creatures.sql` | 93 creature templates (351000-351092) + 1066 spawns |
| `03_naxx40_gameobjects.sql` | entrance teleporter + props |
| `04_naxx40_frozen_runes.sql` | 209 frozen-rune GOs (guids 5330300-5330508) |
| `05_naxx40_spells.sql` | 16 `spell_script_names` rows for the `_40` spell scripts |
| `06_naxx40_quests.sql` | attunement + class quests |
| ~~`07_naxx40_omarion.sql`~~ | **SKIPPED** - only modifies stock NPC 16365 |
| ~~`08_naxx40_archmage_tarsis.sql`~~ | **SKIPPED** - only modifies stock NPC 16381 |
| **`99_retarget_naxx40_to_map_2921.sql`** | **run LAST** - moves everything from 533 to 2921 |

## Why 99_ has to run last

The upstream SQL is written for map 533. `99_` moves the spawns onto 2921 by
keying on the module's own reserved id ranges. **Never search-replace "533" in
these files** - it also matches coordinates (`-3533.4387`) and guid prefixes
(`5330450`).

## Changes made to the upstream SQL

`01_naxx40.sql` had five UPDATEs that mutate **stock** Naxxramas on map 533
(mass `spawnMask` rewrites on its creatures and gameobjects, plus the Orb of
Naxxramas). They are commented out - the 40-man has its own map now, and
`99_` clones what it needs instead. Upstream copy: `01_naxx40.sql.upstream.bak`.

Map ids in `disables`, `mapdifficulty_dbc`, `dungeon_access_template`,
`lfgdungeons_dbc` and the 15 `dungeonencounter_dbc` rows were retargeted to 2921.

## Deliberately NOT changed

(Until 2026-12-26. File 13 takes these script names out again: the raid of level 160 has spells of its own.)

The 12 spell/aura scripts that share a name with core's Naxxramas scripts keep
those names, so they replace AzerothCore's handlers globally. That is the
"vanilla mechanics everywhere" behaviour: each one branches internally, giving
vanilla values at `RAID_DIFFICULTY_10MAN_HEROIC` and falling through to the
WotLK behaviour on every other difficulty.

## Stock-533 guard

Every statement that would modify stock WotLK Naxxramas has been disabled - see
`00_STOCK_533_AUDIT.md` for the full list, what the 40-man loses as a result, and
the clone work needed to get it back. `06_naxx40_quests.sql` is the deliberate
exception: it rewrites the 91 stock Naxxramas quests (QuestSortID 3456), which was
kept on purpose because quests are global rows and cannot be scoped per map.

## Level 160 (owner 2026-12-26: "160 with an always open raid fits, go ahead")

The raid becomes the end of map 751 (130 to 160): always open, 10 to 40 players, spells of its own, and eight fights with something new.
**Run files 10 to 13 only together with the build that has the new scripts and with the new `Spell.dbc` on the server** (spells 947001 to 947140).
Run earlier, the raid of today loses its spell scripts; run later, the new scripts have no crystals, runes and shades.
**State 2026-12-26 15:45 CET: files 10 to 13 are in the live database** (every part checked), the build with the scripts comes with the next stop.
If the server restarts before that, only this raid is broken until the build is in.

| file | what |
|---|---|
| `10_level_160_creatures.sql` | 90 creatures: level + 100, health x 30 (bosses) or x 15 (trash), weapon damage, access from level 160 |
| `11_level_160_trash_spells.sql` | trash and auras use the raid's own spells; casts with amounts written in the script row become ordinary casts |
| `12_stock_trash_gets_behaviour.sql` | 97 stock creatures (8 kinds, 7 without any ability) get copies 351100 to 351107 with abilities |
| `13_level_160_fights.sql` | what the new fights need: creatures 351108 to 351120, the Frozen Rune 361002, texts, conditions, spell script names, a place to arrive |

Each has an `_undo.sql`. Generator and lists: `K:/tmp/naxx160/` (`amounts.py` = every level 160 amount, `spell_list.txt` = old and new side by side).

### What is new in the fights (C++ in `src/server/scripts/DC/Naxx40/`)

| boss | change |
|---|---|
| Razuvious | two to four Obedience Crystals steer his students, no priest needed |
| Loatheb | Necrotic Aura 15 s on, 5 s off, with a warning; more or fewer spores by raid size |
| Four Horsemen | marks every 20 s with 10 players, every 12 s with 40; they last 25 s, so two tanks are enough |
| Anub'Rekhan | burrows at 66 and 33 %, spikes hunt a player, scarabs crawl out |
| Maexxna | a cocoon nobody opens hatches every 20 s |
| Patchwerk | sews on a part at 75, 50 and 25 %: Meat Cleaver, Bile Gland, Flesh Hook |
| Sapphiron | Frozen Runes protect from the breath |
| Kel'Thuzad | from 45 % on the shade of one boss of each wing, 40 s apart |

How many players are caught and how many helpers come follows the raid's size (`naxx40_raid_size.h`).

Old faults that go with it: Heigan never hit or cast; Maexxna cast Widow's Embrace instead of Poison Shock; the dead side of Gothik's room stayed
empty; Widow's Embrace never reached Faerlina; Decimate missed the zombies; Thaddius' coils and Noth's berserk had no target; nobody could leave
through the portal; the arrival point hung 10 yd above the floor; 181 healing spells of all players asked for Loatheb's old curse on every cast.

### Yardstick

* 115,000 health per player, 160,000 for a tank, 100,000 mana for a healer. Assumed, to be measured in a test run: about 15,000 damage per second and
  player. Patchwerk then takes about five minutes, his limit is seven.
* Frost Aura is 3,500 every two seconds: no frost resistance gear needed.
* The marks of the horsemen, Decimate and Detonate Mana have no amount in a spell row, the scripts work it out.

### Bots, client, settings

* Bots: strategy `naxx160` (mod-playerbots, `Ai/Raid/Naxx/Naxx160Strategy.cpp` and `Ai/Dungeon/MopCommon/Rules/VanillaRulesNaxxramas.cpp`).
* `Spell.csv` / `Spell.dbc` (140 rows at the end) and `MapDifficulty` 9334 (its text names level 160): repo and Windows server folder have them since
  2026-12-26, both clients since 15:43 CET (players: patch-4 and patch-enGB-4, only these rows). The minipc gets them at the stop.
* Settings: `DC.RaidFlex.Maps` 2921 from 10 players on (`2921:2:10:40`), `DC.Naxx40.RequireAttunement = 0`.
* Journal pages: DC-Journal `DarkChaos_Content.lua`, section "Naxxramas (160)".

### Loot and Tier 3 at level 160 (2026-12-26)

**State 2026-12-26 16:18 CET: files 14 to 16 are in the live database**, every row checked; they show after the next start. Each file has an `_undo.sql`. Generators: `K:/tmp/naxx160/loot/` (`g_spells.py`, `g_items.py`, `g_sql.py`, `puttab.py`, `journal2.py`).

| file | what |
|---|---|
| `14_level_160_items.sql` | 303 items 506000 to 506388, their `item_dbc` rows, 19 sets (1301 to 1319), rules of the 52 new spells (947141 to 947192) |
| `15_level_160_loot.sql` | bosses, chest of the Four Horsemen, trash |
| `16_level_160_tier3_quests.sql` | 90 set quests and the phylactery at Light's Hope Chapel on map 751, two craftsmen who were missing, a smith for death knights |

* Item level 560 (first bosses) to 572 (Kel'Thuzad, chest piece, ring). Budget and armor go on where the 536 epics of our level 160 ladder stop.
* Items keep names and looks. Old level 60 stats are translated by role: spell damage to spell power, defense and block to today's ratings, frost resistance x 2.6.
* **19 sets, one per role, nine pieces** (the originals had one set per class). The original sets keep their own bonuses, with amounts of level 160; the added roles use
  the percentage bonuses of later sets. New: Gravelord (death knight, two sets).
* **Tokens** 506000 to 506023 go to the old three class groups, death knights with warriors and rogues. Kel'Thuzad drops three ring tokens (506024 to 506026)
  instead of nine finished rings.
* **Quests**: level 160, one token and the old number of wartorn scraps; arcanite, nexus crystals and hides are gone. No quest before them, no standing needed, repeatable.
  They replace the 17 level 60 copies at 209045 to 209084.
* **Trash**: scraps stay; 0.6 % one of twelve epics (table 304810), 4 % green or blue, 0.3 % world epic. Level 60 gems, recipes, books and greens are gone.
* Not changed: Splinter of Atiesh and its quests, the shoulder enchants of Sapphiron.

### Still open

The other quests of the raid (91 stock ones), Atiesh, a test run with bots, the names in finder and teleporter of other addons, later the Scourge Invasion
around Stratholme on map 751.
