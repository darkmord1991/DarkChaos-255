# Pandaria (map 870, levels 190-230): sources, assets, status

The full Pandaria port: every zone of map 870, the nine MoP five-mans, the five raids and the features of the plan
(`C:/Users/flori/.claude/plans/check-all-sources-for-zesty-waterfall-of-2e0dacee-835f-4617-9b20-16e2ff10c541.md`,
approved 2026-12-20). Players start at 190 through the rebuilt gunship intro. The release is staged with a moving
level cap: 206 (Jade Forest, Four Winds), 209 (Krasarang), 215 (Kun-Lai), 221 (Townlong), 228 (Dread Wastes),
230 (Vale and endgame).

## STATUS (resume from here)

| Step | What | State |
|---|---|---|
| 0a | Source repos updated and re-compared, LoA pinned | done 2026-12-20 (LoA 02665d9f); again 2026-12-22 (LoA 27def5c1, SkyFire c3bde0c781, see "Re-check 2026-12-22"); again 2026-12-24 (SkyFire 1c98598294, see "Re-check 2026-12-24"); again 2026-12-28 (SkyFire e8fc562743 and its open pull requests); again 2027-01-01 (SkyFire 7265ee0453, see "Re-check 2027-01-01") |
| 0b | Zone and instance inventory (`tools/p0_inventory.py`) | done 2026-12-20 (below) |
| 0c | Arrival inventory, both gunship chains (`tools/p0_arrival.py`) | done 2026-12-20 (below) |
| 0d | QuestieDB clone | done 2026-12-20: `K:/Dark-Chaos/QuestieDB` 05524aea (12-19). Its MoP data is byte-identical to Questie `be86675f8^` (NPC, object, item; the quest file differs in one comment line): no MoP data newer than 2026-09-01 exists |
| 0e | Client data check: MoP Classic CASC coverage, swaps 971 / 1076 in the 870 bake, Vale state, ship models | done 2026-12-20 (section "Terrain and client data" below): everything local; our Vale is the destroyed one, the earlier one is MoP Classic map 2862; neither swap is baked; Skyfire model missing from the test client; no WorldSafeLocs in MoP Classic |
| 0f | Optional single-file import of the LegionCore dump | not done (owner's choice; the plan reads the five files directly) |
| 1 | Map 870 foundations (AreaTable, lights, triggers, graveyards, balance to 230, taxi cap, phase `team` column) | started 2026-12-20: status in `01_FOUNDATIONS.md` (AreaTable repair on repo + Windows server, test client pending; C++ for taxi cap and `team` column written, not built) |

## Sources (pinned 2026-12-20)

| Source | Where | Version | Role |
|---|---|---|---|
| `world` (alexkulya 5.4.8 dump DB_2026_08_16) | game host | imported 12-18 | PRIMARY: spawns, templates, quests + objectives + texts, loot, vendors, SmartAI, pools. Query it as `` `world`.table `` from another schema (the ACMCP tool maps a bare `world` to acore_world) |
| `bfa_world` (HavenCore) | game host | 07-08 dump | fill: entries and spawns the primary lacks, SmartAI on entries without AI, Vale daily givers. Flat (no phases) |
| `tcmaster_world`, `skyfire_world` | game host | TDB 1210.26091 / SFDB 28 | turn-in text fill, tie-breaker |
| Legends-of-Azeroth `pandaria_5.4.8` (LoA) | `K:/Dark-Chaos/Pandaria stuff/Legends-of-Azeroth-Pandaria-5.4.8` | **27def5c1** (12-21; scripts identical to 02665d9f) | all C++ scripts (GPL-2.0 or later) |
| alexkulya `pandaria_5.4.8` | `K:/Dark-Chaos/Pandaria stuff/pandaria_5.4.8` | e6b18fd | Horde arrival scripts (`Zones/zone_the_jade_forest.cpp` lines 4853-5347), Yan-Zhu, Wise Mari summon |
| TrinityCore master | `K:/Dark-Chaos/tc master/TrinityCore` | 59a4d9ab8d | Jade Forest scene and turret spell ids (cross-check) |
| LegionCore-Reforged world dump | `.../sql/base/world/world_database_01..05.sql` | f91cd89b | patrol paths (1,634 spawns), fishing pools (2,243), read straight from the files |
| Questie / QuestieDB | `K:/Dark-Chaos/Questie`, `K:/Dark-Chaos/QuestieDB` | ffbc7a3c9 / 05524aea | quest chain wiring check, positions as fill |
| MoP Classic 5.5.4.69155 client | `K:/UntouchedClients/World of Warcraft 12.07` (`wow_classic`) | read-only | terrain, models, db2 tables. Its strings are partly German (deDE install): English names come from another source (open item) |

### Re-check 2027-01-01 (11:55 to 12:07 CET)

- LoA 27def5c1 and alexkulya e6b18fd: unchanged, equal to online. **SkyFire_548: 7265ee0453 (9 new commits):** Wandering Isle scripts sorted into `scripts/Pandaria/WanderingIsle/` (7,582 lines), Deeprun Tram rats, population, services and gossip of Bizmo's Brawlpub (Alliance side of the Brawler's Guild). Our guild has one arena for both sides (`BrawlersGuild/03_creature_templates.sql` left Bizmo out on purpose): the pub would be decoration only.
- **SkyFire_548W: the local copy 4f60be8b23 is old, online is fbc5584c9a (242 commits more); the owner has to pull it.** Six of its commits read on GitHub: 142 quests of one side (56 are here, 14 offered, only the stock gnome quests 25212, 25283, 25286, 25500 open to the other side: left), hand-ins 27494/27495 right here, loot of 68318/68319 here. 70400 God-Hulk Gulkan (Troves, map 1135): their one row is a 10 % chance for currency 752 (Mogu Rune of Fate, bonus roll coin), which does not exist here: nothing to take.
- Open pull requests: SkyFire #2109 (SmartAI from the same dump as ours; only 57319, 58704, 61962, 64336, 67337, 67785, 67885 stand here without a script, 36 spawns), #2110, #2116-#2118; LoA #544-#548 (#546 = retail course of 31732-31738, #548 = Wandering Isle fixes).
- **Wandering Isle (map 860, not on the server, skipped by the plan):** levels 1-10, 79 quests started there, 2,138 creatures of 302 kinds and 779 objects of 154 kinds in the 5.4.8 dump, 134 kinds with SmartAI, 12 with C++; 1,853 spawns in the normal phase, the rest in about nine story phases. All 100 tiles are in the local MoP Classic client, plus 2 x 4 tiles for the turtle's wound (maps 975, 976). Looks missing by number: 182 of 280 creatures, 43 of 84 objects. Scripts: SkyFire_548 7,582 lines (the most complete), LoA 5,452. Our pandaren (race 22 and 23, no monk class) start on map 37, zone 268, like the others.

### Re-check 2026-12-30 (17:48 to 18:18 CET)

- LoA 27def5c1 and alexkulya e6b18fd: unchanged. SkyFire_548: 265c20002f, 4 new commits (Wandering Isle, experience hook), nothing for us.
- **NEW clone `SkyFire_548W`** (Willzman/SkyFire_548, branch Development, 4f60be8b23 of 12-30 05:05): about 1,456 own commits since November. Cata zones in C++ (Hillsbrad, Plaguelands, Fiona's Caravan, Felwood, Uldum, Tanaris), SmartAI in `2026_12_06_world_custom_01.sql` and `2026_12_11_world_custom_04.sql`, Andorhal in `2026_12_11_world_custom_77.sql`, quest gap lists in `reports/quest-gaps-*`. Its Pandaria scripts come from LoA and from 1LineAtaTime/LoA-Pandaria-Playerbots (not cloned here).
- It plays the rebuilt zones on maps 0 and 1 with stock ids and is 5.4.8 code: use it as a plan, not to copy over. Most of its scene spells are missing in our Spell table.
- Results: `K:/tmp/pandaria_step2/sfw1230/report_*.md`; repairs in `worlddb/Audit20261230/05` to `07`.

### Re-check 2026-12-28 (10:50 to 11:22 CET, all three repos at their remote HEAD)

- LoA (27def5c1) and alexkulya (e6b18fd): nothing new. LoA's open pull requests 542 and 543 hold nothing for us.
- SkyFire_548: 855130aa03 -> e8fc562743, 33 commits, only the Wandering Isle (map 860, not ported).
- SkyFire's open pull requests #2007 to #2108 (581 commits) are where the work is: zone by zone repairs of Kalimdor, the Eastern Kingdoms, the dungeons and Pandaria. 189 SQL changes compared with ours by meaning, not taken over as they
  are. Pandaria is right at ours except for scripts that never ran and races 24-31 missing in 29 area auras (`71_casts_and_races.sql`). The Cataclysm zones had real gaps: `Audit20261228/01` to `05`.
- Not taken: stock zones of level 1-80, looks and positions, damage numbers. Open points: `05_RESUME.md`, START HERE.

### Re-check 2026-12-24 (15:15 CET, all three repos at their remote HEAD)

- LoA (27def5c1) and alexkulya (e6b18fd): nothing new since 12-22.
- SkyFire_548: c3bde0c781 -> 1c98598294, 25 commits, 32 world updates. All of it is the goblin start (Kezan and the Lost Isles, map 648) plus one spot of the Wandering Isle (quest 29524, map 860, not ported). No row
  names map 870, 1062 or 1064 or one of our instances: nothing to take over.
- Its core fixes compared with ours: removing a rewarded quest is saved (ours always was), quest map points with 25 quests in the log (ours is right), quest marks only for visible quest givers (the 3.3.5 client only
  asks about those it sees). Nothing to do.
- If the goblin start (Kezan 648) is ever wanted: this repo now has the best data for it (heist, disguise, bombs, evacuation, patrols, loot).
- **Side branches and open pull requests (looked at 12-24, 15:20 to 15:40 CET; check them from now on, the useful work sits there):** SkyFire main has one more commit (19b5a7c699, Wandering Isle only). Its branch
  `zones-dungeons` (132 commits, 70 Pandaria files, about 92,000 lines) is mostly alexkulya's script base again (80 to 99 % the same lines); its repairs to Harlan, Braun, Liu, the palace doors, Stormstout, the trials,
  Gekkan, the Monastery and the Terrace are all covered in ours. Pull requests of all three repos (SkyFire #1930 to #2006, alexkulya #2732 to #2791, LoA #470 and #502) compared with ours:
  - 38 quests that need a script: 34 work here, 31312 to 31315 "The Old Map" were missing (file 58), 31679 and 33104 are left out on purpose.
  - Race masks of 392 shared quests: one difference (30757; TrinityCore and BfA say both sides, ours stays). Creature lines: one of about 5,450 missing on purpose (pet battle).
  - All 1,287 live Pandaria quests checked: every item and creature objective has a source. Working files: `K:/tmp/pandaria_step2/skyfire_side/`.

### Re-check 2026-12-22 (00:27 CET, both repos at their remote HEAD)

- **LoA 27def5c1** (one commit, #543): BreadcrumbForQuest in the core and one SQL file. No script changed. Its SmartAI
  switch-on names six MoP creatures (64360, 64362, 64363, 64364, 66527, 66654): five already run SmartAI here, 66527
  Mishka has no rows in any source. Its breadcrumb rows cover Classic to Cataclysm, none for Pandaria.
- **SkyFire c3bde0c781** (ten commits): Kezan only, nothing for Pandaria.
- **Found through it:** no live Pandaria quest has `BreadcrumbForQuestId`. Seven optional lead-in quests are required
  today, and ten live quests (five pairs, straight from the 5.4.8 dump) require each other and can never be accepted:
  29967 / 29968, 30031 / 30048, 30072 / 32035, 30182 / 30183, 30484 / 30499. The fix is staged with round 9.

## Zones (5.4.8 dump, `tools/out/p0_inventory.md`)

Spawns without a zone id were given to the nearest zone (100-yard grid). The Vale includes its subzones Guo-Lai
Halls (6074), Shrine of Two Moons (6141) and Shrine of Seven Stars (6553). Quest XP is one-time quests with a
reachable giver and ender, at the band level, `Rate.XP.Quest` 2, no XP doubling. Breadcrumbs and exclusive groups
are not taken out, so the real figure is up to about 10% lower.

| Zone | Band | Creature spawns (default / phase-only) | Entries | GO spawns | Quests (once / daily) | Reachable | One-time per side A / H | Quest XP A / H | XP needed | Looks missing cr / GO | Spells missing | Vehicles missing |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| The Jade Forest | 190-198 | 6716 (6405 / 311) | 917 | 6843 | 325 (288 / 36) | 232 | 229 / 232 | 12.0M / 12.2M | 11.8M | 758 / 182 | 388 | 20 |
| Valley of the Four Winds | 198-206 | 5228 (5213 / 15) | 528 | 5734 | 300 (197 / 53) | 240 | 192 / 192 | 12.1M / 12.3M | 12.4M | 488 / 157 | 247 | 12 |
| Krasarang Wilds | 203-209 | 4982 (3359 / 1623) | 524 | 2301 | 116 (94 / 22) | 87 | 73 / 72 | 4.7M / 4.1M | 9.5M | 512 / 73 | 284 | 16 |
| Kun-Lai Summit | 209-215 | 5175 (4947 / 228) | 783 | 5118 | 182 (167 / 15) | 132 | 144 / 144 | 9.6M / 9.6M | 9.9M | 643 / 157 | 375 | 27 |
| The Veiled Stair | 212-215 | 157 (156 / 1) | 53 | 247 | 6 (6 / 0) | 5 | 5 / 5 | 0.2M / 0.2M | 5.0M | 61 / 18 | 19 | 2 |
| Townlong Steppes | 215-221 | 4718 (4716 / 2) | 452 | 4298 | 159 (117 / 42) | 133 | 115 / 115 | 9.3M / 9.3M | 10.3M | 412 / 78 | 305 | 10 |
| Dread Wastes | 221-228 | 5575 (5573 / 2) | 369 | 5301 | 168 (126 / 36) | 134 | 125 / 125 | 9.4M / 9.4M | 12.4M | 288 / 95 | 266 | 7 |
| Vale of Eternal Blossoms | 228-230 | 2770 (2755 / 15) | 514 | 3221 | 191 (61 / 124) | 36 | 57 / 56 | 1.4M / 1.4M | 3.6M | 539 / 192 | 221 | 7 |
| Timeless Isle | 230 | 1195 (1191 / 4) | 210 | 915 | 32 (23 / 6) | 27 | 21 / 21 | 2.2M / 2.2M | - | 222 / 37 | 33 | 5 |
| Isle of Giants | 230 | 115 (115 / 0) | 33 | 2 | 5 (2 / 3) | 5 | 2 / 2 | - | - | 34 / 0 | 5 | 0 |

Map total: 36,631 creature spawns (4,215 entries), 33,980 gameobject spawns. DC's highest TaxiNodes id is 448.

**Quest XP per release** (the plan's caps, one-time quests only, Alliance / Horde):

| Release | Levels | Zones | Quest XP | Needed | Cover |
|---|---|---|---|---|---|
| 1 | 190-206 | Jade Forest + Four Winds | 24.14M / 24.47M | 24.15M | 100% / 101% |
| 2 | 206-209 | Krasarang | 4.74M / 4.13M | 4.81M | 99% / 86% |
| 3 | 209-215 | Kun-Lai + Veiled Stair | 9.86M / 9.85M | 9.89M | 100% |
| 4 | 215-221 | Townlong | 9.26M | 10.25M | 90% |
| 5 | 221-228 | Dread Wastes | 9.42M | 12.42M | 76% |
| 6 | 228-230 | Vale + Timeless Isle | 3.64M | 3.64M | 100% (+ the Vale dailies) |
| all | 190-230 | | 61.06M / 60.77M | 65.17M | 94% / 93% |

Kills and the zone dungeon cover the rest. No zone needs the Highlands-style XP doubling. Dread Wastes is the
thinnest (76%). If testing shows a grind there, raise its `RewardXPDifficulty` by one step for that zone only.

**Services in the default phase** (flight masters / innkeepers / spirit healers / graveyards, `game_graveyard_zone`):
Jade Forest 11 / 10 / 16 / 17, Four Winds 4 / 4 / 8 / 11, Krasarang 7 / 6 / 8 / 6, Kun-Lai 9 / 8 / 15 / 18,
Veiled Stair 1 / 1 / 2 / 2, Townlong 4 / 3 / 10 / 12, Dread Wastes 4 / 2 / 10 / 10, Vale 4 / 4 / 9 / 15 (+ 2
auctioneers, 10 bankers), Timeless Isle 2 / 1 / 10 / 11, Isle of Giants 2 / 0 / 1 / 1. That makes 48 flight
masters in the default phase on 870, so the taxi cap raise (step 1) is a precondition.

**Merge with `bfa_world`** (entries / spawns only `bfa_world` has; SmartAI entries only `bfa_world` scripts):
Jade Forest 129 / 586, AI 80; Four Winds 26 / 31, 70; Krasarang 76 / 421, 77; Kun-Lai 31 / 74, 122; Veiled Stair
9 / 48, 3; Townlong 16 / 59, 93; Dread Wastes 11 / 18, 71; Vale 38 / 230, 54; Timeless Isle 22 / 67, 2; Isle of
Giants 5 / 25, 0. Each `bfa_world` row is matched by entry and position to a 5.4.8 phase stage before it is
imported (plan section 9).

**Turn-in text** (`world` / filled from `tcmaster_world` / none): Jade Forest 239 / 4 / 82, Four Winds 256 / 2 / 42,
Krasarang 96 / 2 / 18, Kun-Lai 153 / 2 / 27, Veiled Stair 5 / 0 / 1, Townlong 135 / 0 / 24, Dread Wastes 135 / 1 /
32, Vale 159 / 0 / 32, Timeless Isle 27 / 0 / 5. `bfa_world` adds none.

**Quest rewards:** the 5.4.8 dump has a reward package on 42 / 22 / 28 / 31 / 25 / 24 Jade Forest / Four Winds /
Krasarang / Kun-Lai / Townlong / Dread Wastes quests and plain item rewards on few more. The rest comes from
`QuestPackageItem.db2` (decoded, step 0e).

**Gathering nodes** (pooled type 3 chests): Jade Forest 4,608, Four Winds 3,468, Kun-Lai 3,462, Townlong 3,091,
Dread Wastes 3,981, Vale 1,467, Krasarang 1,335, Veiled Stair 180, Timeless Isle 11.

**Quests started on 870 but sorted elsewhere:** 259, mostly professions (-397: 59, -344: 33, -396: 27), Shrine
of Seven Stars / Two Moons (5981: 20, 6081: 14) and class quests. They are handled with the Vale and professions
steps.

## Arrival: the two gunship chains (`tools/out/p0_arrival.json`)

| | Alliance (Skyfire) | Horde (Hellscream's Fist) |
|---|---|---|
| Chain | 29548 The Mission -> 31732 Unleash Hell -> 31733 Touching Ground -> camp: 31734 Welcome Wagons, 30069, 31735 The Right Tool For The Job, 31736 Envoy of the Alliance, 31737 The Cost of War | 31853 All Aboard! -> 29690 Into the Mists -> 31765 Paint it Red! -> 31766 Touching Ground -> 31767 Finish Them! / 31768 Fire Is Always the Answer -> 31769 The Final Blow! -> 31770, 31771 -> 29694 Regroup! |
| Stock-map part (dropped) | Rell Nightwind 55789 in Stormwind (map 0); the Skyfire docked over northern Elwynn (map 0, area 6555, about -7880 1300 339): Sky Admiral Rogers, Sky Captain Callanan, 32 marines, 8 pilots, 7 engineers | Nazgrim 54870 in Orgrimmar (map 1); Hellscream's Fist docked over Durotar (map 1, 1862 -5462 444): Nazgrim 55054 and the deckswabber 67040 (objective of 29690) |
| Ship on 870 | the Skyfire deck at about -664 -1483 130, all in phase 1 (seen by both factions): Rogers 66292 (8 SmartAI rows), Rell Nightwind 54617, a deck Sully 66510, Amber Kearnen, Captains Kerwin and Day, Corporal Rasmussen, Nodd and Nimm Codejack, Mishka, 6 engineers, the Skyfire Gyrocopter vehicle 66297 (vehicle 2458) and 7 parked gyrocopters 66473, a spirit healer, bunnies | Nazgrim 55135, Rivett Clutchpop 66667, 3 Gunship Turrets 66183 (vehicle 2455) at about 3127 -679 301, all in phase 1<<26 |
| Targets | Garrosh'ar Point (about -650 -1650): grunts 66398 x30, shredders 66397 x6, gear-greasers, war wagons 66339 x9 (vehicle 2460), Ga'trul, barricade bunnies; ship kill credits 66400 / 66401 | Thunder Hold (about 3200 -900): soldiers 66200 (80 kills), cannons 66203 (9), infantry, menders, sharp-shooters, barricades |
| Way down | Parachute Gear Bunny 67061 to Sully McLeary 54616 at Paw'Don | Rappelling Rope GO 215689 |
| Later phase | Sha at Paw'Don: Sha Haunt 66423 x40, Sha Harbinger 66424 x15 in phase 2, given by `spell_area` 59073 in area 5853 once 31735 is rewarded | Sha at Thunder Hold: 66425 x63, 66426 x17 in phase 1<<25, after 31769 |
| Entries / SmartAI rows | 22 / 33 (+4 action list) | 37 / 34 (+2) |
| Spells missing in DC | 18 of 24 in the data, 13 of 14 in the reference scripts | 30 of 30 in the data, 22 of 22 in the reference scripts |
| Vehicles missing in DC | 2458, 2459 (gyrocopter + its turret), 2460 | 2455 |
| Creature looks missing | 23 | 48 |

- Together about **65 spell ids** (before their triggered spells) and **4 vehicles** are missing. All four
  vehicles (with seats 11876, 11882 / 11989, 11883, 11885 / 11896) and every intro spell exist in the MoP Classic
  tables.
- The 5.4.8 dump's phasing for these bits is unconditional: `phase_definitions` 5785/1 (mask 1|1<<26, swap 1076)
  and 5785/7 (mask 1|1<<25) have no conditions, so in that core everyone in the Jade Forest sees both the Horde
  ship and the Thunder Hold Sha. DC needs its own rules (below).
- The plan stands with two corrections: the 1<<25 Sha stand at **Thunder Hold**, not Serpent's Heart; and the
  phase 2 group is the **Alliance** Sha at Paw'Don, given after 31735 (the plan named the Horde quests 29694 /
  31765 for it).
- No ship gameobject exists in any source: both ships are terrain placements (checked in step 0e).
- Rebuild per plan section 8: the breadcrumb starts at the 753 faction hubs. The Mission and Into the Mists
  teleport onto the ships on 870 (Rogers and Nazgrim 55135 already stand there), and the map 0 and map 1 parts
  are dropped.

## Phase rules for the first release (map 870)

| Bit | Zone | Spawns (creatures / GOs) | What | Rule |
|---|---|---|---|---|
| 1<<26 | Jade Forest | 132 / 44 | Hellscream's Fist, crew, turrets | Horde (new `team` column), from 29690 taken until 31766 rewarded; swap 1076 baked |
| 1<<25 | Jade Forest | 122 / 12 | Sha at Thunder Hold | Horde, 31769 rewarded |
| 2 | Jade Forest | 57 / 0 | Sha at Paw'Don (55) + 2 more | Alliance, 31735 rewarded (source: `spell_area` 59073, area 5853) |
| 2, 4 | Kun-Lai | 144 / 72, 84 / 24 | villages under attack; faction hub taken | from the LoA zone script's quests, at the Kun-Lai step |
| 2 | Four Winds | 15 / 60 | race course and tar pools | quest active, at the Four Winds step |
| 2, 4, 1024 | Vale | 13 / 15, 0 / 1, 2 / 0 | single props | case by case |
| 2, 4, 6 | Krasarang | 1,623 / 270 | patch 5.1 landfall | not in the first release |

Bits are renumbered into the 870 ranges of the plan (1-18 quest rules) when the rules are written. The table's
bit numbers are the 5.4.8 masks.

## Instances (5.4.8 dump, LoA 02665d9f)

| Map | Instance | Spawns / entries | Bosses | Boss loot ids | ScriptNames in LoA | LoA lines | Spells (missing) | Looks missing cr / GO | Vehicles missing |
|---|---|---|---|---|---|---|---|---|---|
| 960 | Temple of the Jade Serpent | 187 / 38 | 4 | 3 | 17 of 19 | 4615 | 120 (112) | 40 / 29 | 0 |
| 961 | Stormstout Brewery | 273 / 30 | 2 | 2 | 18 of 20 | 5500 | 103 (99) | 27 / 7 | 1 |
| 959 | Shado-Pan Monastery | 326 / 33 | 4 | 4 | 20 of 21 | 5669 | 115 (108) | 34 / 6 | 2 |
| 994 | Mogu'shan Palace | 313 / 45 | 5 | 3 | 18 of 20 | 5085 | 102 (99) | 26 / 11 | 0 |
| 1011 | Siege of Niuzao Temple | 319 / 29 | 3 | 3 | 22 of 23 | 4611 | 89 (88) | 25 / 7 | 1 |
| 962 | Gate of the Setting Sun | 517 / 63 | 4 | 4 | 24 of 27 | 5391 | 74 (72) | 42 / 15 | 6 |
| 1001 | Scarlet Halls | 255 / 35 | 3 | 3 | 22 of 25 | 3279 | 91 (82) | 41 / 5 | 3 |
| 1004 | Scarlet Monastery | 174 / 24 | 6 | 6 | 13 of 21 | 3655 | 86 (48) | 14 / 3 | 1 |
| 1007 | Scholomance | 614 / 35 | 5 | 4 | 24 of 28 | 4477 | 105 (92) | 30 / 5 | 3 |
| 1008 | Mogu'shan Vaults | 295 / 63 | 15 | 8 | 36 of 37 | 14859 | 371 (358) | 47 / 20 | 13 |
| 1009 | Heart of Fear | 479 / 71 | 6 | 6 | 41 of 42 | 13597 | 286 (275) | 49 / 5 | 5 |
| 996 | Terrace of Endless Spring | 67 / 20 | 6 | 6 | 16 of 17 | 9192 | 180 (175) | 13 / 4 | 2 |
| 1098 | Throne of Thunder | 1267 / 150 | 18 | 11 | 91 of 96 | 33584 | 1033 (1018) | 160 / 39 | 26 |
| 1136 | Siege of Orgrimmar | 1494 / 298 | 24 | 10 | 131 of 134 | 49533 | 1346 (1322) | 254 / 54 | 19 |

- "Bosses" counts rank 3 or `boss_` script names, so encounter parts are included (Stone Guard's four guardians,
  the Council of Elders in Throne of Thunder, Training Dummy). The journal tables (decoded) give the real encounter list per
  instance.
- No instance has heroic entries (`difficulty_entry_*` all 0 in 5.4.8): heroic and Mythic are DC runtime
  scaling, as planned.
- ScriptNames LoA lacks are mostly generic (`go_challenge_orb`, `generic_creature`, `npc_training_dummy`,
  `npc_scholomance_dark_candle` used outside Scholomance). Real gaps: Scarlet Monastery's Durand, Fairbanks and
  Whitemane, and `go_rattlegore_iron_door`. Other trees or SmartAI cover them.
- Entrance triggers in the source: 959 -> 7694, 960 -> 7854, 961 -> 7705, 962 -> 7726, 994 -> 8134, 996 -> 8027,
  1001 -> 614, 1004 -> 45, 1007 -> 2567, 1008 -> 7838, 1009 -> 8314, 1011 -> 8315, 1098 -> 8882, 1136 -> 9245.
  None of these map ids exists in DC.

## Terrain and client data (step 0e)

Full report with the script behind each number: `K:/tmp/pandaria_step0/terrain_casc/REPORT.md` (machine-readable
`result.json`). MoP Classic install = build 5.5.4.69155, deDE only (live is 71317).

- **Map rows.** All 23 ids exist: 870 (InstanceType 0); dungeons 959, 960, 961, 962, 994, 1001, 1004, 1007, 1011
  (difficulties 1, 2, 8, 237); raids 996, 1008, 1009, 1098, 1136 (3-7, plus 14 for Siege of Orgrimmar); 1064 Isle of
  Thunder; swaps 971, 972, 1061, 1062, 1076 (parent 870) and 1120, 1121 (parent 1064). MoP Classic adds 2862, 2864,
  2973 (parent 870).
- **Files.** Every requested map has its WDT and all flagged tiles local (870: 684 of 684 root/obj0/obj1/tex0/lod),
  and every placed WMO and M2 is local (870: 344 WMOs with 1,155 groups, 2,966 M2s). Only shaders are missing from
  the build.
- **Tables.** 49 of 50 decoded (German strings; enUS copies of AreaTable, Map, JournalEncounter, JournalInstance,
  DungeonEncounter, LFGDungeons, TaxiNodes, UiMap, MapDifficulty, Faction, CurrencyTypes, Achievement, CriteriaTree,
  AreaTrigger, SpellRange in `db2_enUS/`; SpellName and ItemSparse enUS only from live build 71317). Item, SpellName,
  SpellMisc, SpellEffect and CreatureDisplayInfo each miss 2 records in sections under unpublished keys.
  **WorldSafeLocs does not exist in this build**: graveyard positions come from `tcmaster_world` / `bfa_world`
  (`world_safe_locs`).
- **Vale: our 870 tiles show the destroyed 5.4 Vale** (raid entrance, destroyed statues, sha tendrils, area 6751).
  The earlier Vale the owner chose is MoP Classic **map 2862** (24 tiles, X 27-32, Y 28-31); 2864 is the 5.3
  excavation state, 2973 the Timeless Isle footprint as open sea. LoA's vale-patch-builder needs a 5.4.8 client,
  which we do not have; 2862 holds the same pre-5.4 data. -> new step 1 item: re-bake the Vale tiles from 2862.
- **Swaps.** Our 68 compared tiles all equal MoP base 870; neither 971 (Paw'Don built up) nor 1076 (Horde crash
  site) is baked in.
- **Ships.** Skyfire = `nd_alliancegunship_icecrown_helipad.wmo` (FDID 651030), placed only in swap 971 at
  (-690.6, -1472.2, 109.7); its root, 5 groups and `gnome_light.m2` are **missing from our test client**. Hellscream's
  Fist = stock WotLK `nd_hordegunship.wmo`, placed only in swap 1076 at (3137.5, -712.7, 290.9). Neither is on base
  870: both arrive as phased objects (or a transport) in the Jade Forest step. The Horde wreck (3 WMOs on 32_26 /
  33_26) is in base 870 and already in our patch-9.
- **Our ADTs.** 684 of 684 in test client `patch-4.MPQ` only, same tile set as MoP.

## Open items before step 1

1. Step 0e results: done (above). Follow-ups are step 1 items in `01_FOUNDATIONS.md`.
2. English strings for MoP client rows: the MoP Classic install carries German strings for localised fields
   (e.g. spell 130723 "In den Nebel (Szenenende)"). Source for enUS names: the retail 12.0.7 tables where the id
   still exists, otherwise the 5.4.8 dumps' English names.
3. Phase-only creature spawns without a zone id: 598 in mask 4, 303 in mask 2, 2 in mask 1024. 592 of the 598
   stand on the two landfall swap areas (tiles 27-28 / 35-37 = swap 1061 Domination Point, 33-34 / 33-34 =
   swap 1062 Lion's Landing), 3 elsewhere; of the mask 2 group 288 stand on tiles 33-34 / 33. They are the 5.1
   landfall and stay out of the first release. The few strays are checked one by one with their zone.

## Reproduce

```
cd "Custom/Custom feature SQLs/worlddb/Pandaria/tools"
PYTHONIOENCODING=utf-8 ../../../../../.venv/Scripts/python.exe p0_inventory.py --factiontemplate K:/tmp/pandaria_step0/terrain_casc/db2/FactionTemplate.csv
PYTHONIOENCODING=utf-8 ../../../../../.venv/Scripts/python.exe p0_arrival.py
```

Both only read (the game host's databases with the credentials of the Windows `worldserver.conf`, the repo CSVs,
the LoA / alexkulya / TrinityCore trees) and write `tools/out/`.
