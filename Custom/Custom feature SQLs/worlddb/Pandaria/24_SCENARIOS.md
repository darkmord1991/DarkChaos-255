# Pandaria: the other sixteen scenarios

State 12-31, 19:20 CET: **all sixteen are live since 12-31, 11:05 CET, and all but the Proving Grounds were played from the entrance to the finished quest by an automatic test character.** No person has played them yet. The first four scenarios (release 13) are live since 12-23.
Work folder: `K:/tmp/pandaria_step2/scenarios16/`, one folder for each scenario with its own `FINDINGS.md`.

All are for level 230, one to three players; the playerbots of the group come along. No roles are needed: whoever falls gets up at the last checkpoint after six seconds. Enemies have
45 / 75 / 100 % of their health for one / two / three players. Nothing has to be clicked where MoP wants clicks: a countdown or the walk to the place does it.
Each has one daily quest: 11 gold 40 silver, experience and 100 Upgrade Tokens, if the table does not say something else.

| Nr | Scenario | Map | For | Quest giver | What happens | Minutes |
|---|---|---|---|---|---|---|
| 01 | Crypt of Forgotten Kings | 1030 | both | Novice Rain, Winter's Blossom, Kun-Lai Summit | Jin Ironfist, the cursed pool, four guardians, the Abomination of Anger | 11-13 |
| 02 | Theramore's Fall, Alliance | 1000 | Alliance | the survivor, Shrine of Seven Stars | the ruins after the bomb: harbour, wyverns, Jaina, stolen standards, Warlord Rok'nah | 12-18 |
| 03 | Theramore's Fall, Horde | 999 | Horde | Captain Drok, Shrine of Two Moons | the evening before the bomb: burning ships, Sparkfuse's charges, tanks, Thalen Songweaver | 15-20 |
| 04 | Assault on Zan'vess | 1050 | both | Klaxxi'va Vor, Klaxxi'vess, Dread Wastes | nine sonic towers under the fire of the gunship, Commander Tel'vrak | 15 |
| 05 | Brewmoon Festival | 1051 | both | Brewmaster Boof, Binan Village, Kun-Lai Summit | ingredients, scouts, three waves on the village, Warbringer Qobi | 12-16 |
| 06 | Dagger in the Dark | 1095 | Horde | Darkspear Messenger, Shrine of Two Moons; General Nazgrim, Domination Point | with Vol'jin into the saurok caves, the broodmaster, Rak'gor's betrayal | 15 |
| 07 | Battle on the High Seas | 1099 | both, two stories | Admiral Hagman / Admiral Hodgson, Marista, Krasarang Wilds | boarding fights on four ships, the admiral of the other side | 10-12 |
| 08 | A Little Patience | 1104 | Alliance | Shieldwall Messenger, Shrine of Seven Stars; Admiral Taylor, Lion's Landing | three defences are built under attack, then Commander Scargash | 13-15 |
| 09 | Blood in the Snow | 1130 | both | Envoy Emberbraid, One Keg, Kun-Lai Summit | Varian and Moira against the Zandalari, three captives, Hekima | 8-10 |
| 10 | The Secrets of Ragefire | 1131 | both | Grit, Tavern in the Mists | the Gob Squad under Orgrimmar, Xorenth, the sealed gate, Overseer Elaglo | 8-10 |
| 11 | Dark Heart of Pandaria | 1144 | both | Lorewalker Cho, Seat of Knowledge, Vale | the dig in the Vale, artifacts, the Echo of Y'Shaarj | 10-13 |
| 12 | Proving Grounds | 1148 | both, one player | Trial Master Rotun, Temple of the White Tiger, Kun-Lai Summit | trials for damage, tank and healer, each with bronze, silver, gold and endless | 5, 7 or 11 for one trial |
| 13 | The Secret Ingredient | 1157 | both | Sungshin Ironpaw, Halfhill Market | noodle soups for hungry guests; nobody fights | 6-8 |
| 14 | Troves of the Thunder King | 1135 | both | Taoshi, Bleak Hollow, Isle of Thunder | a raid on the treasure rooms against the clock | 8 |
| 15 | Pursuing the Black Harvest | 1112 | both | Shinfel Blightsworn, Tavern in the Mists | a copy of the Black Temple, seven stages, Kanrethad Ebonlocke | 13-17 |
| 16 | The story of the Isle of Thunder | 1126 | both, two stories | Lor'themar Theron / Lady Jaina Proudmoore, Isle of Thunder | five chapters, each its own visit: assault, wall, mine, harbour, the fall of Shan Bu | 8-11 for one chapter |

Minutes are calculated for a well geared player, not measured.
Every one is also in the teleporter menu "Scenarios and events": the line leads to the quest giver.

**Rewards that differ from the usual daily**

| Scenario | Reward |
|---|---|
| Proving Grounds | daily for any medal as usual; once for silver 22 gold 80 silver and 200 tokens, once for gold 45 gold 60 silver and 400 tokens |
| The Secret Ingredient | "The Secret Ingredient" (33027) pays 100 tokens once on top of the daily; the bonus quest 33358 money and experience only |
| Troves of the Thunder King | the chests pay on top: all together about 11 gold 20 silver and 23 tokens, a normal run about a third of it |
| Battle on the High Seas | two dailies, one for each story (a character can do only the one of its faction) |
| Pursuing the Black Harvest | warlocks have a second quest, once: gold and experience |
| Isle of Thunder | the ten story quests once each, one daily for any chapter |

## Steps

| Step | State |
|---|---|
| 1 The 16 SQL files below, in this order, once each on `acore_world` | run by the owner, checked 12-31, 09:43 CET: every row is there |
| 2 C++ into the repo; 13 tables, 1,024 map files and the object model list to the server; stop, build, start | done: live since 12-31, 11:05 CET, and since 11:57 CET with merge 64 (program de356630), no new error lines |
| 3 Test client: 7 archives, with backups | done 09:47 CET, all 1,819 files read back equal |
| 4 After the start: every map loaded once by command, then a play test of each scenario | maps: 15 of 16 passed with a test character (the Proving Grounds send bots and test characters out on purpose, so they need a real player). Automatic play tests, entrance to fulfilled quest: see "Play tests" below |

1. [01_crypt_of_forgotten_kings](Scenarios/01_crypt_of_forgotten_kings.sql)
2. [02_theramores_fall_alliance](Scenarios/02_theramores_fall_alliance.sql)
3. [03_theramores_fall_horde](Scenarios/03_theramores_fall_horde.sql)
4. [04_assault_on_zanvess](Scenarios/04_assault_on_zanvess.sql)
5. [05_brewmoon_festival](Scenarios/05_brewmoon_festival.sql)
6. [06_dagger_in_the_dark](Scenarios/06_dagger_in_the_dark.sql)
7. [07_battle_on_the_high_seas](Scenarios/07_battle_on_the_high_seas.sql)
8. [08_a_little_patience](Scenarios/08_a_little_patience.sql)
9. [09_blood_in_the_snow](Scenarios/09_blood_in_the_snow.sql)
10. [10_secrets_of_ragefire](Scenarios/10_secrets_of_ragefire.sql)
11. [11_dark_heart_of_pandaria](Scenarios/11_dark_heart_of_pandaria.sql)
12. [12_proving_grounds](Scenarios/12_proving_grounds.sql)
13. [13_the_secret_ingredient](Scenarios/13_the_secret_ingredient.sql)
14. [14_troves_of_the_thunder_king](Scenarios/14_troves_of_the_thunder_king.sql)
15. [15_pursuing_the_black_harvest](Scenarios/15_pursuing_the_black_harvest.sql)
16. [16_isle_of_thunder_story](Scenarios/16_isle_of_thunder_story.sql)

Undo: the file with `_revert` beside each one. Theramore: undo 03 before 02.

## Play tests

12-31, 12:05 to 19:01 CET, on the live server: a test character of level 230 goes from the entrance through every stage to the finished daily. "Passed" = every stage came in the
right order, every boss fell, the quest was fulfilled. Times are the test's, not a player's.

| Scenario | Result |
|---|---|
| 01 Crypt of Forgotten Kings, 02 and 03 Theramore's Fall (both sides), 04 Assault on Zan'vess, 05 Brewmoon Festival | passed |
| 06 Dagger in the Dark | passed at the second try (18:53 CET). At the first try Vol'jin's scene stood still, because he counted as alone while the player stood farther into the nest than he did: repaired, live since 12-31, 21:40 CET. The same walk that had stood still was played again with the new program: passed (21:50 CET) |
| 07 Battle on the High Seas, Alliance | passed |
| 07 Battle on the High Seas, Horde | passed at the second try (19:01 CET); the first one failed through the test's own route |
| 08 A Little Patience, 09 Blood in the Snow, 10 The Secrets of Ragefire, 11 Dark Heart of Pandaria | passed |
| 12 Proving Grounds | not testable this way: they send bots and test characters out on purpose. Needs a real player |
| 13 The Secret Ingredient, 14 Troves of the Thunder King, 15 Pursuing the Black Harvest (also with the warlock quest) | passed |
| 16 Isle of Thunder, chapters 1 to 10 | passed, each as its own visit |
| The four older ones: Arena of Annihilation, A Brewing Storm, Greenstone Village, Unga Ingoo | passed |

Also checked: 79 places in all scenarios were looked at in pictures from the test client, no missing model or texture. The sky and fog of 27 maps were wrong (the converter gives every map
the same stand-in) and have been replaced with those of the MoP client on 12-31, 18:26 CET, in the test client only.
Rooms without windows were black in the test client from 12-24 on. That was a fault of the client program, not of these maps. It has been repaired in the test client since the evening of 12-31
(checked by the client session in the Deadmines, the Theramore barracks and Ironforge). On 01-01 the rooms of the scenarios were looked at with the new program (50 places, also the barracks, both Black Temple maps and the Brawl'gar Arena): no room is black any more.

## Repairs of the four older scenarios

Live since 12-31, 11:05 CET:

| Scenario | Fault | Now |
|---|---|---|
| Greenstone Village | Wrath of the Wily Woodling hits for about 466,000 (a player has about 200,000 health): the core scales this spell once more | about the strength that was meant |
| Unga Ingoo | the spear of the Unga Spearscamp, the same fault, about 659,000 | the same repair |

Both numbers are calculated from the live tables. In the play tests of the repaired versions no normal hit was above 81,000.

## Checked

| What | Result |
|---|---|
| C++ (60 files, about 31,000 lines with the first four scenarios) | syntax check of all files together with the live build's settings: ok, no warning; style check ok; built and live |
| Second reader for every scenario | faults found and taken out, reports in `logs/review_A.md` to `review_G.md` |
| The 16 SQL files on temporary copies of the live tables | all sixteen in one run: 9,149 new rows, 10 changed ones (quest givers who already stand in the world), 0 errors, a second run changes nothing |
| The undo after it | every row as it is live now |
| Tables on top of the repo's | 25 tables, no old row lost or changed; the server needs 13 of them |
| Client files: 1,818 (840 MB, with the 219 map pictures), checked against the test client | 0 clashes with what is there |
| Server map files: 1,024 (653 MB) | none exists there with other content |
| Way to every enemy that has to be beaten | reachable on the path mesh |

## Known gaps

- **No person has played any of it**: the test character has 100 million health in its fights, so the course, the doors, the enemies and the quests are proven, the difficulty for real players is not.
- Playerbots walk along and fight. They do not click, do not start a scenario, and do not step out of every marked place.
- Many spell effects are stand-ins, because the 3.3.5 client has no counterpart.
- Isle of Thunder: the great wall of the second chapter has no model in any client here; barricades are blown up instead. The Thunder Forge (a step of the legendary cloak) is not built.
- No achievements or medals beyond the quests; the one title is "of the Black Harvest" for warlocks.
- A fallen player gets up at the checkpoint while an attack still runs, the same as in the four live scenarios.

## Decided by the owner (2027-01-01)

All settings stay as built, and the title is added. No question is open.

| Point | Decision |
|---|---|
| 1. 100 Upgrade Tokens a day for each scenario. One character can do 18 of the 20 scenarios a day: 1,800 tokens for about three and a half hours (a +10 key pays about 1,500) | **Stays**, the same for all |
| 2. Troves of the Thunder King: chests pay on top, eight minutes instead of MoP's five, Taoshi (70316) stands newly in Bleak Hollow on the live isle | **Stays** |
| 3. Proving Grounds: silver and gold pay once, all medals are open from the start | **Stays** |
| 4. The Secret Ingredient: 100 tokens once on top of the daily | **Stays** |
| 5. A title "of the Black Harvest" for warlocks who beat Kanrethad. The quest "A Seventh Seat" gives it | **Added**: title 88 is in the repo's title table, the quest gives it after `81_black_harvest_title.sql`. On the server with the next stop, in the test client with the next client change |
| 6. Isle of Thunder: barricades in place of the great wall, no Thunder Forge | **Stays** |
| 7. The same level fault in two older raids: Timbermaw Hold (Infected Bite, Frost Breath, Entangling Roots, two Shadow Bolts) and Emerald Sanctum (Shadow Bolt Volley). Not touched | **Done**: raids live since 12-31, 15:13 CET, the trash of Timbermaw Hold since 12-31, 21:40 CET. Played again after it: seven bosses beaten, largest hit 101,980 instead of 1,735,183 |
