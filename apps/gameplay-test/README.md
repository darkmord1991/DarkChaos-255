# DarkChaos gameplay test harness (v1)

Repeatable gameplay scenarios executed **inside the running worldserver**, with its real DBCs,
database, scripts, maps and updates. A scenario is a JSON file: it names characters of one lab
account, a list of steps (teleport, cast, spawn, add items, ...) and assertions on what the game
then reports (health, auras, stats, item upgrade level, Mythic+ state, ...). Every run writes a
JSON report.

- Server side: `src/server/scripts/DC/GameplayTest/` (`.dca test ...`, registered by
  `AddSC_dc_gameplay_test()`).
- This directory: `run.py` (SOAP runner and offline validator), `scenarios/`, `suites.json` (named sets of
  scenarios) and `test_run.py` (offline tests of the runner).

It complements the protocol-level suite in `e2e/` (AzerothGhost clients against a live stack, stock
behaviour): this harness needs no client or authserver, runs DC systems through their own C++ APIs,
and observes state directly instead of through packets.

## Safety rules

1. **Off by default.** Nothing happens unless `DC.GameplayTest.Enable = 1`.
2. **Lab account only.** Actors must be characters of `DC.GameplayTest.Account`; a character of any
   other account is refused before anything touches it. Accounts named like random-bot accounts
   (`Playerbots.RandomBotAccountPrefix`) are refused, since the bot rotation would log them out.
3. **Administrators only.** All `.dca test` commands are `SEC_ADMINISTRATOR`. Console and SOAP are
   allowed; in game the commands are accepted only from the lab account itself.
4. **Private phase.** Actors are put in `DC.GameplayTest.PhaseMask` through an exclusive phase layer
   (id 100), and everything the run spawns gets the same mask, so real players neither see nor
   touch the run. A mask containing the normal phase (bit 1) is refused. An online actor in GM mode
   is refused (GM mode sees every phase); if anything moves an actor out of the mask mid-run the
   report carries a warning.
5. **References only.** Steps act on actors and on objects the run spawned, nothing else.
6. **Destructive needs two keys.** Steps that change persistent progression (`prestige`) need
   `"destructive": true` in the scenario **and** `DC.GameplayTest.AllowDestructive = 1`.
7. **Cleanup always runs**, also after a failure, an abort, a timeout or a server shutdown: spawns are
   despawned (and carry a timed despawn as a safety net), actors are revived and restored as the
   `cleanup` policy says, headless actors are parked back at the lab location, logged out (saved) and
   their sessions deleted.

## Setup

1. Create a lab account (not a bot account), e.g. `account create gptlab <password>`. Its security
   level does not matter: headless test sessions always run as `SEC_PLAYER`.
2. Add the config block to the worldserver config (`darkchaos-custom.conf`):

   ```ini
   DC.GameplayTest.Enable = 1
   DC.GameplayTest.Account = "gptlab"
   DC.GameplayTest.ScenarioDir = "gameplay-tests/scenarios"
   DC.GameplayTest.OutputDir = "gameplay-tests/reports"
   DC.GameplayTest.PhaseMask = 2147483648
   DC.GameplayTest.MaxRunMs = 600000
   DC.GameplayTest.MaxActors = 5
   DC.GameplayTest.MaxSpawns = 50
   DC.GameplayTest.AllowCreateCharacters = 1
   DC.GameplayTest.AllowDestructive = 0
   DC.GameplayTest.LogCapture = 1
   DC.GameplayTest.LogReportLines = 200
   ```

   Relative directories resolve against the worldserver's working directory.
3. Copy scenarios into the scenario directory (`run.py run --sync-to <dir>` does it per run).
4. For the runner: `SOAP.Enabled = 1` in `worldserver.conf`, and an administrator account in the
   environment as `DC_SOAP_USER` / `DC_SOAP_PASSWORD`. The runner never prints them.
5. Command help text: `rev_1795298469743500000.sql` (now archived in `Custom/Custom feature SQLs/worlddb/`).
   Without it the server only warns that the `command` rows are missing.

## Commands

| Command | Does |
| --- | --- |
| `.dca test run <file.json>` | Validates and starts a run (one at a time). Prints `GAMEPLAYTEST run_id=<id> state=started`. |
| `.dca test validate <file.json>` | Parses and validates only (also checks spell, item, quest, creature, gameobject and map ids). |
| `.dca test status [run_id]` | Active run (`state=preparing/running/cleanup`, current step), or a finished run's result, per-step lines and report path. |
| `.dca test abort` | Stops the active run; cleanup and the report still happen. |
| `.dca test list` | Scenario files the server can see. |

`<file>` is a relative path inside `DC.GameplayTest.ScenarioDir` (letters, digits, `- _ . /`, no `..`).

## Runner

```sh
# Offline schema check, no server needed
python apps/gameplay-test/run.py validate apps/gameplay-test/scenarios/*.json

# Run on the server, copy the scenarios there first, collect the reports
python apps/gameplay-test/run.py run apps/gameplay-test/scenarios/harness-smoke.json \
    apps/gameplay-test/scenarios/dc-item-upgrade-stats.json \
    --sync-to K:/Dark-Chaos/Server/gameplay-tests/scenarios \
    --report-dir K:/Dark-Chaos/Server/gameplay-tests/reports

# A named set instead of a file list (run.py suites -v shows what each holds)
python apps/gameplay-test/run.py run --suite smoke \
    --sync-to K:/Dark-Chaos/Server/gameplay-tests/scenarios \
    --report-dir K:/Dark-Chaos/Server/gameplay-tests/reports

python apps/gameplay-test/run.py status
python apps/gameplay-test/run.py abort

# Offline: the suites, the runner's tables against the server source and this README, the runner's own tests
python apps/gameplay-test/run.py suites -v
python apps/gameplay-test/run.py check-schema
python apps/gameplay-test/test_run.py
```

The SOAP host and port come from `--config` (default `K:/Dark-Chaos/Server/configs/worldserver.conf`,
or `DC_WORLDSERVER_CONF`), overridable with `--host` / `--port`. Runs are sequential. Exit code: `0` all
passed, `1` a run failed or errored, `2` infrastructure (SOAP, invalid scenario, timeout).

**Suites** (`suites.json`): `smoke` (after every deploy, about half a minute), `balance`, `professions`,
`regression` (those three together), `crafts` (every recipe above skill 450, hours: start it detached),
`destructive` and `all`. A suite lists scenario names or shell patterns, may `include` other suites and
`exclude` patterns. `run.py suites` fails when a scenario file is in no suite, so a new file cannot be
forgotten. `--suite` can be given several times and mixed with file names.

**What `run` does with a file it will not run.** Every local file is checked before the server is
touched, and every invalid one is named; nothing runs then, unless `--skip-invalid` is given (the exit
code stays `2`). A scenario marked `"destructive": true` is skipped, not refused, unless `--destructive`
is given. A scenario the server refuses (`.dca test validate`) counts as `invalid` and the rest still run.

**Results** land in `apps/gameplay-test/results/<stamp>/` (git-ignored):

| File | Holds |
| --- | --- |
| `summary.json` | One entry per scenario: `result` (`pass`, `fail`, `error`, `aborted`, `invalid`, `skipped`, `timeout`, `log`), `run_id`, step counts, `duration_ms`, the step lines, `error`, `log_lines`, `log_actor_lines`, the copied `report`. |
| `junit.xml` | The same as JUnit XML (one test case per scenario), for CI and editors; `--junit FILE` copies it. |
| `progress.json` | Rewritten before and after each scenario: `state` (`running`, `done`), `done`/`total`, `passed`, `not_passed`, `current`. |
| `<run_id>.json` | The server's reports, when `--report-dir` is given. |

`results/latest.json` is a copy of the newest run's `progress.json` (with its `dir`). To wait for a
detached run, poll that file for `"state": "done"`; the output is line-buffered, so a log file also shows
each scenario as it finishes, and the last line is still `N/M passed; summary in ...`.

**Server log lines.** After each scenario the runner prints how many server log lines the run captured
and lists the ones that name a test character (see [Server log capture](#server-log-capture)). With
`--strict-log` a passed scenario counts as failed (result `log`) when the server logged an error that
names one of its characters.

## How a run works

1. **Preparing.** For each actor: find the character by name. If it is missing and the actor has a
   `create` block, create it on the lab account (the `RandomPlayerbotFactory` recipe:
   `Player::Create`, `SaveToDB`, character cache entry) and wait until the row is readable (async
   probe). If the character is online with a client, use it (`session` `auto`/`online`); otherwise log
   it in **headless**: a socketless `WorldSession` plus a `LoginQueryHolder`, exactly as mod-playerbots
   logs in its bots. Then apply the phase layer, revive, set `level`, fill health/mana, reset
   cooldowns, and teleport to the scenario `location` (default GM Island).
2. **Running.** One step per world tick at most, so effects get a map update before the next step.
   Assertions with `within_ms` poll until they hold or the window closes.
3. **Cleanup** (see safety rule 7), then the report.

Everything runs on the world thread (`WorldScript::OnUpdate`, command handlers), between map
updates, like any GM command. Headless teleports are acknowledged by the harness (a real client sends
the acks), and a client trying to log into a character the harness holds headless is refused
(`CMSG_PLAYER_LOGIN` guard) instead of loading a second copy of the character.

## Scenario schema (version 1)

```json
{
  "schema": 1,
  "name": "What is checked, in one line",
  "description": "Optional: requirements, config assumptions",
  "timeout_ms": 120000,
  "setup_timeout_ms": 45000,
  "stop_on_failure": true,
  "destructive": false,
  "location": { "map": 1, "x": 16222.1, "y": 16252.1, "z": 12.5872, "o": 0 },
  "cleanup": { "remove_items": true },
  "actors": [ { "id": "hero", "name": "Gtwarrior", "create": { "race": 1, "class": 1 }, "level": 80 } ],
  "steps": [ { "action": "assert", "metric": "level", "equals": 80 } ]
}
```

| Top-level key | Meaning |
| --- | --- |
| `schema` | Must be `1`. |
| `name` | Required. |
| `timeout_ms` | Whole run (default 120000, capped by `DC.GameplayTest.MaxRunMs`). |
| `setup_timeout_ms` | Logins, creation and the first teleport (default 45000). |
| `stop_on_failure` | Default `true`: the first failed or errored step skips the rest. |
| `destructive` | Allows `prestige`; needs `DC.GameplayTest.AllowDestructive = 1`. |
| `location` | Where actors are placed at setup (default GM Island, map 1). |
| `log_capture` | Server log lines kept during the run: `error` (default), `warn`, `info`, `debug`, `fatal` or `off`. See [Server log capture](#server-log-capture). |
| `cleanup` | `remove_items`, `remove_auras`, `remove_quests`, `restore_spells`, `restore_money`, `restore_prestige`, `restore_equipment`, `restore_position` default `true`; `restore_level` default `false` (it also puts back the XP the run's kills gave). They only undo what the run did (items it added, spells it learned or unlearned, auras it added, quests it touched, worn pieces `unequip`/`equip` moved to the bags, which go back into their slots after the run's own items are destroyed). `restore_position` sends online actors back where they were and parks headless actors at `location` before they log out. |

**Actors** (1 to `MaxActors`): `id` (lower-case, used by steps), `name` (character name, capitalised),
`session` (`auto` default, `headless`, `online`), `create` (`race`, `class`, optional `gender`; only
used when the character does not exist), `level`, `reset` (default `true`: revive, full
health/mana, cooldowns). The first actor is the default `actor`/`unit` of every step.

**References.** `actor` names a player actor; `target`, `unit`, `caster`, `to` name an actor or an
`id` an earlier `spawn`/`spawn_object` step created. `<actor>.pet` (for example `hunter.pet`) is the pet that
actor has out now, alive or dead; every metric for a unit works on it. A pet that is away or still loading does
not count as in the world. `<actor>.lured` is the beast that came to the lure of that hunter's quest (`go_dc_pet_lure`).

### Actions

Common keys: `action`, `label` (shown in reports), `timeout_ms` (per step).

| Action | Keys | Notes |
| --- | --- | --- |
| `teleport` | `actor`, `map` `x` `y` `z` [`o`] or `to` [`distance`, `angle`], `force` | Waits until the actor arrived (headless acks included). `force` = `TELE_TO_GM_MODE`. |
| `world_phase` | `actor`, `enabled` (default true) | Takes the run's actors out of the private phase, so that they meet the spawns of the world. For dungeons, where an actor has a copy of its own; cleanup puts the phase back. |
| `set_difficulty` | `actor`, `dungeon` 0-2, `raid` 0-3 | Before entering. |
| `clear_instances` | `actor` | Gives up the actor's instance copies, as `.instance unbind all`: the next entry makes a new one. |
| `fight` | `actor`, `entries` `[...]`, `stages` `[70, 40, 15, 0]`, `stage_ms`, `range`, `health` | Only inside a dungeon or raid. Fights the nearest living creature of each entry: starts the fight, waits `stage_ms`, brings them down to the first stage's health, waits, and so on; 0 kills. The actor has `health` points (default 100 million) and gets them back every tick, so `damage_taken`, `damage_per_second` and `damage_largest_tick` are what the encounter does. Also reports `casts`, `auras_on_actor` and `attackers` (id x times seen), `evades`, `refused_damage`, `targets_alive`, `encounters_done`, `loot_items`. Fails when nobody fights any more, when nothing happened, or when a target still stands at the end. `gen_boss_scenarios.py` writes the boss tours. |
| `set_level` | `actor`, `level` | `GiveLevel` + talents, like `.character level`. |
| `learn` / `unlearn` | `actor`, `spell` | Tracked for `restore_spells`. Unlearning a ranked spell also drops its higher ranks (core behaviour). A profession or rank spell also snapshots its skill, which `restore_spells` puts back. |
| `set_skill` | `actor`, `skill`, `value`, [`max` (default `value`), `step`] | `Player::SetSkill`, like `.setskill`; also learns what the skill grants at that value. Cleanup (`restore_spells`) puts the skill back as the run found it, or removes it with everything it taught. |
| `skill_up` | `actor`, `skill`, [`points` 1-100, default 1] | `Player::UpdateSkillPro` at 100% chance, the path a craft or a gather takes, so `OnPlayerUpdateSkill` fires (`set_skill` does not fire it). Use it to cross a skill line such as 749 to 750, where the profession title is granted. Tracked for `restore_spells` like `set_skill`. |
| `add_item` / `remove_item` | `actor`, `item`, `count` (1-1000), [`all`] | `remove_item` with `"all": true` destroys every one the actor holds (a craft's product, whose count can be random). |
| `equip` | `actor`, `item` | Takes it from the bags or adds one, then the client's auto-equip request. A worn piece it swaps out is remembered for `restore_equipment`. |
| `set_xp_gain` | `actor`, `enabled` | `false` sets PLAYER_FLAGS_NO_XP_GAIN (the Experience Eliminator's flag), `true` clears it. The core also sets it when a level step reaches the max level and never clears it; cleanup puts the flag back as the run found it. |
| `set_rest_bonus` | `actor`, `value` | Sets the rested XP pool; `0` makes kill XP plain. Cleanup puts the old pool back. |
| `unequip` | `actor`, `slot` (0-18) | Moves the worn piece to the bags (an empty slot passes). For a bare-character baseline, unequip every slot first. |
| `cast` | `actor`, `spell`, [`target`, `caster`], `triggered`, `require_known`, `expect` | `caster`: a unit that casts in the place of the actor, such as `hunter.pet`. `target`: a unit, or a gameobject the run spawned (a gathering node for Herb Gathering, Mining, ...). `require_known` (default `!triggered`) refuses spells not in the spellbook, as a client would. `expect`: `"ok"` (default), `"fail"`, or a `SpellCastResult` number. |
| `add_aura` / `remove_aura` | `target`, `spell`, [`caster`, `stacks`, `duration_ms`] | |
| `spawn` | `id`, `entry`, [`actor` anchor, `distance` 5, `angle` 0, `level`, `scale_stats`, `health`, `faction`, `passive`, `duration_ms`] | Temporary creature in the run's phase, facing the anchor. `level` alone only changes the number; with `"scale_stats": true` the core recomputes the creature for that level (UpdateEntry/SelectLevel: creature_classlevelstats x template modifiers, health/mana/armor/attack power). |
| `spawn_object` | `id`, `entry`, [`actor`, `distance`, `angle`, `duration_ms`] | Temporary gameobject in the run's phase. |
| `despawn` | `target` | Spawned objects only. |
| `kill` | `target`, [`actor` as killer] | `Unit::Kill`, no durability loss. With `actor` the actor tags the creature (loot recipient), so the kill gives XP, quest credit and loot like a real killing blow. |
| `talk` | `target`, [`actor`] | The request a right click on an NPC sends: its gossip script runs. `target` is a spawned creature within reach (`distance` 3). |
| `use_object` | `target`, [`actor`, `expect` `"fail"`] | The request a right click on an object sends. `target` is a spawned object within reach (`distance` 3). Passes when the request was sent; what comes of it is for the next steps to check. With `"expect": "fail"` it passes when the actor cannot use the object, for example without its quest. |
| `revive` | [`target` or `actor`], `pct` | |
| `accept_resurrect` | `actor` | Accepts a pending resurrection request (what `CMSG_RESURRECT_RESPONSE` does). |
| `set_health` | `target`, `pct` or `value` | |
| `set_power` | `target`, `value`, [`power`] | |
| `set_money` | `actor`, `copper` | |
| `quest_add` / `quest_complete` / `quest_remove` | `actor`, `quest` | `.quest add/complete/remove` semantics. |
| `item_upgrade` | `actor`, `slot`, [`expect` `"fail"`] | One level through `DarkChaos::ItemUpgradeApi` (spends currency, persists, re-applies stats). |
| `prestige` | `actor`, [`expect` `"refused"`] | Destructive. Waits for the teleport to the starting zone. |
| `wait` | `ms`, or `until` (an assertion object) with `timeout_ms` (default 10000) | |
| `snapshot` | metric keys + `save_as` | Saves a value for `relative_to`. |
| `assert` | metric keys + comparators, [`within_ms`] | |
| `log` | `message`, [`severity`: `info` default, `error`, `warn`, `debug`] | A marker: written to the report and to the server log in category `scripts.dc.test.mark` at that severity. The log capture keeps it like any other line, so it shows between the server's own lines. |
| `force_masterwork` | `actor`, `enabled` | Makes every Masterwork roll of the actor succeed (`true`) or roll normally (`false`); headless test actors only. The flag lives on the character in memory and is dropped at cleanup. |
| `force_kit` | `actor`, `enabled` | Makes every chance roll of the actor's profession kit succeed (`true`) or roll normally (`false`): gathering tool and accessories, crafting tool, keeper and teacher. Which piece counts (skill, tier, grey node) is not changed. Headless test actors only; dropped at cleanup. |
| `order_post` | `actor`, `spell`, [`tip` copper, `save_as`, `expect`] | Posts a crafting order for the recipe, as the Orders page does: needs clerk 360014 within reach (spawn it), the reagents in the bags and the tip plus the 1g fee. `save_as` keeps the order id for the steps below. |
| `order_fill` / `order_cancel` | `actor`, `order`, [`expect`] | Fill as the crafter (needs the recipe and its tools, not the requester), or cancel as the requester (reagents and tip come back by mail). |
| `order_bot_fill` | `order`, [`expect`] | One online bot that knows the recipe fills the order now (what the board's timer does). Needs `DC.Professions.Orders.BotFill` on and an online playerbot with the recipe; answers `nobot` otherwise. |
| `order_expire` | `order`, [`expect`] | Expires the order now (reagents and tip back by mail), as the board does after `DC.Professions.Orders.ExpireHours`. |
| `clear_mail` | `actor` | Deletes the actor's mail, items included, so mail metrics start at zero. |
| `reset_achievements` | `actor` | Deletes all achievements and their progress, so that a test can earn them again. Titles stay. Headless test actors only. |
| `pet_create` | `actor`, `entry` | A hunter gets a tamed pet of this creature entry at the hunter's level, made as the Beastmaster makes it. It first deletes every pet the character has (out, dismissed and stabled), so only for headless actors; cleanup deletes the pets again. Exotic beasts need the Beast Mastery talent. |
| `pet_tame` | `actor`, `target`, [`keep`] | What Tame Beast does at the end of its cast, with a beast the scenario has spawned. Deletes the pets the character has first, like `pet_create`; with `"keep": true` it leaves the stabled ones, and fails when the hunter has one at the side. Headless hunters only. |
| `pet_dismiss` | `actor` | What Dismiss Pet does at the end of its cast. |
| `pet_call` | `actor`, [`spell`, default 883 Call Pet] | Casts the spell without cast time and passes when the pet is loaded, so `duration_ms` is the time a player waits for a pet that can act. With `spell` also a demon or an elemental. |
| `pet_attack` | `actor`, `target`, [`expect` `"fail"`] | The request a click on the pet bar's Attack button sends. Passes when the pet took the target. |
| `pet_stable_give` | `actor`, `entry`, [`code`] | A beast of this creature entry goes straight into the first free stable slot, as an adopted one does. |
| `pet_stable_store` | `actor`, [`code`] | Store the pet that is out, or the dismissed one, in the first free stable slot. |
| `pet_stable_open` | `actor` | What the server does before the stable window lists the pets: those without a temperament get one. |
| `pet_stable_take` | `actor`, `stable` 1-50, [`code`] | Take the pet in this stable slot; the actor's own pet goes to its slot. Passes when the pet is loaded. |
| `pet_stable_release` | `actor`, `stable`, [`code`] | Release the pet in this stable slot for good. |
| `pet_favourite` | `actor`, `stable`, [`on`, default `true`], [`code`] | Give the pet in this stable slot a star or take it away. |
| `pet_call_favourite` | `actor`, `stable`, [`code`] | Call the favourite in this stable slot, away from a stable master. Passes when the pet is loaded. |
| `pet_set` | `actor`, [`nature`], [`quirk`], [`quirk2`], [`size_pct`, default 100], [`bond_level`], [`food`: favourite food, 1 meat, 2 fish, 3 cheese, 4 bread, 5 fungus, 6 fruit] | The pet that is out has exactly these, whatever it rolled. What is left out is none (0). The numbers are the ids of `dc_pet_natures` and `dc_pet_quirks`. What is none is rolled the next time the pet appears. |
| `pet_set_name` | `actor`, `name`, [`code`] | The name button of the pet page. The numbers of `code` are `DCPets::BondAnswer` in `DC/Pets/dc_pet_bond.h`, default 0 = done, 36 = the bond is too low. |
| `pet_set_glow` | `actor`, `enabled`, [`code`] | The glow of bond level 7, off or on. `code` as above. |
| `pet_spend_talents` | `actor` | The pet learns talents in the order of the table until no point is left. |
| `pet_learn_talent` | `actor`, `talent` (`Talent.dbc` id), [`refused`, default `false`] | The pet that is out learns every rank of this talent it has points for. Passes when it knows one of them afterwards. With `"refused": true` it is the other way round: passes only when the pet knows none, as with the talent of another family. |
| `pet_autocast` | `actor`, `spell`, [`enabled`, default `true`] | A right click on a spell of the pet bar. Passes when the spell is on autocast, or off, afterwards. |
| `pet_reroll` | `actor`, [`code`] | What the Temperament Tonic does, without the item. The numbers of `code` are `DCPets::RerollAnswer` in `DC/Pets/dc_pet_identity.h`, default 0 = done. |
| `pet_as_bot` | `actor`, `enabled` | From now on the actor's pets are treated like those of a random bot: traits from the character and the creature, no rows. Use it before `pet_create`. |
| `pet_move_to` | `actor`, `x`, `y`, `z` | The command Move To, without the spell in front of it. Fails when the pet has no way there. |
| `pet_feed` | `actor`, `item`, [`code`] | Casts Feed Pet on one of these items, which the step puts into the bags when there is none. Its cooldown is taken away first. `code` is the cast result (`SpellCastResult`), default 255 = cast; with any other the item must still be there. |
| `board_ship` | `actor`, `entry`, [`range`] | Boards the ship or zeppelin `entry` (a gameobject of type 15) by the movement a client sends, as soon as it is within `range` yards (default 60). Waits for it, so give a long `timeout_ms`. |
| `leave_ship` | `actor` | Off the ship again, at the place where it is. |

The stable steps ask the same functions as the stable window, without the window and its stable master. They pass when
the answer is `code` (default 0 = done; the numbers are `DCPets::StableAnswer` in `DC/Pets/dc_pets.h`), and wait when the
pet was stored a moment ago. Headless actors only. `pet_create` and cleanup delete the actor's pets and reset the
cooldown of the favourite call.

`order_*` steps pass when the board answers the result code in `expect` (default `"ok"`). Codes are the
ones the Orders page shows: `board` (no clerk in reach), `recipe` (not orderable), `unusable` (the requester
could not use the product), `reagents`, `money` (tip plus fee), `tip` (above the cap), `limit` (too many open
orders), `own` (filling or cancelling the wrong side's order), `known` (the crafter lacks the recipe), `tools`,
`missing` (no such open order), `nobot`, `disabled`. A run that touched the board discards the orders its actors still
have open at cleanup, without refunds, and deletes the mail it created.

### Metrics and comparators

Metric keys: `metric`, `unit` (measured object, default first actor), plus what the metric needs.

| Metrics | Extra keys |
| --- | --- |
| `health`, `max_health`, `health_pct`, `level`, `alive`, `in_combat`, `display_id`, `native_display_id` | |
| `power`, `max_power` | [`power`: `mana`, `rage`, `focus`, `energy`, `happiness`, `runes`, `runic_power` or 0-6] |
| `stat` | `stat`: `strength`, `agility`, `stamina`, `intellect`, `spirit` |
| `attack_power` (total, multiplier included), `armor` | [`attack`: `melee` default, `ranged`] |
| `pet_nature`, `pet_quirk`, `pet_quirk2`, `pet_size_pct` (what the pet that is out has; `unit` is `"<actor>.pet"`) | |
| `pet_bond_level`, `pet_bond` (points), `pet_kills` (the last two only for the pets of players), `pet_talent_points` (all it may have at its level), `pet_talents_spent` | |
| `pet_named` (1 when the pet has exactly this name) | `name` |
| `pet_autocast` (0/1, whether `<actor>.pet` casts the spell by itself) | `spell` |
| `pet_identity_rows` (rows in `dc_pet_identity` of the actor; written asynchronously) | |
| `scale`, `weapon_damage` (average of a white hit before the target's armour), `attack_time_ms`, `cast_speed` (1 = normal, less is faster), `melee_crit_pct` (against a target of its own level); for any unit, so also for a pet | |
| `damage_taken_pct` (100 = normal, from the unit's auras) | `school`: 0 physical, 1 holy, 2 fire, 3 nature, 4 frost, 5 shadow, 6 arcane |
| `pets_without_traits` (pets in the stable that lack a temperament, a quirk, a size or a favourite food) | |
| `pets_stabled`, `pets_dismissed` (a dismissed pet is "not in slot"), `pet_rows` (rows in `character_pet`; written asynchronously, so give it `within_ms`) | |
| `threat` (what `target` has on the threat list of `unit`; 0 when it is not on the list) | `target` |
| `rating` (points), `rating_pct` (percent at the player's level: gtCombatRatings x class scalar) | `rating`: `defense`, `dodge`, `parry`, `block`, `hit_melee`, `hit_ranged`, `hit_spell`, `crit_melee`, `crit_ranged`, `crit_spell`, `resilience`, `haste_melee`, `haste_ranged`, `haste_spell`, `expertise`, `armor_penetration` |
| `crit_pct` (total crit chance; spell = lowest school, as the character sheet) | `attack`: `melee`, `ranged`, `spell` |
| `speed_rate` (1.0 = base speed; a 310% flyer = 4.1) | `move`: `walk`, `run`, `run_back`, `swim`, `swim_back`, `flight`, `flight_back` |
| `spell_power` (lowest school, as the character sheet) | |
| `aura`, `aura_stacks`, `aura_charges`, `aura_duration_ms` | `spell`, [`caster`] |
| `aura_amount` (the effect's amount now; 0 without the aura) | `spell`, [`effect`: 0 default, 1, 2], [`caster`] |
| `aura_count` (how many of the listed auras the unit has) | `spells` (array of spell ids), [`caster`] |
| `phase_mask`, `map_id`, `zone_id` | (gameobjects too) |
| `distance` | `target` (centre to centre) |
| `exists`, `creature_alive` | 0 instead of waiting when the object is gone |
| `knows_spell` (a player's spellbook, or what `<actor>.pet` has learned) | `spell` |
| `spell_cooldown_ms` (what is left of the spell's own or category cooldown, 0 when ready; for a pet the proof that it cast the spell) | `spell` |
| `spell_mod` (what talents and items make of `base` for this spell of the unit; what changes a pet's spells is kept at its owner, so it works for `<actor>.pet` too; without any change it is `base`) | `spell`, `base`, [`op`: number of a `SpellModOp` in `SpellDefines.h`, default 0 damage; for example 1 duration, 3 first effect, 8 all effects, 11 cooldown, 22 damage over time] |
| `skill`, `skill_max` (base value and maximum, without bonuses) | `skill` (SkillLine id) |
| `item_count` | `item`, [`bank`] |
| `equipped_item` | `slot` (0-18, `EQUIPMENT_SLOT_*`; returns the item entry) |
| `quest_status` (0 none, 1 complete, 3 incomplete, 5 failed, 6 rewarded), `quest_rewarded`, `quest_available` (0/1, whether the actor could take it now) | `quest` |
| `money`, `resurrect_requested`, `xp` (into the current level), `rest_bonus` (rested XP pool) | |
| `mplus_active`, `mplus_keystone_level`, `mplus_run_deaths` (-1 without a run) | unit's map |
| `mplus_can_activate` (0/1, refusal text in `values.detail`), `mplus_activation_error` (text) | `target`: a spawned Font of Power, [`forced_level`] |
| `battle_res_charges` | remaining charges, `-1` where no limit applies |
| `prestige_level`, `prestige_restart_level`, `prestige_refusal` (text, empty when allowed) | |
| `item_upgrade_level` | `slot` (waits for the upgrade cache) |
| `upgrade_currency` | `currency`: `token`, `essence`, `sap` |
| `pet_food` (the favourite food of the pet, 1-6 as in `pet_set`, 0 none) | |
| `pet_variant` (1 Alpha, 2 Elder, 3 Runt, 0 none; the ids of `dc_pet_wild_variants`) | |
| `pet_lines` (lines that pets have said to their owners since the server started, all players together: compare it with a snapshot) | `mood`: 1 greets, 2 rests, 3 a boss is dead, 4 its owner is badly hurt |
| `stand_state` (0 stands, 1 sits, 3 lies) | |
| `pet_stance` (0 passive, 1 defensive, 2 aggressive) | |
| `has_title` (0/1) | `title` (CharTitles id) |
| `has_achievement` (0/1) | `achievement`. A lab character keeps what it has earned: this proves something only in its first run, before any other scenario has given it |
| `mail_count`, `mail_money` (copper on unread and read mail, not yet taken), `mail_items` | `mail_items`: `item` (count over every mail) |
| `orders_open` (the actor's open orders), `order_open` (0/1) | `order_open`: `order` (an id saved by `order_post`) |
| `masterworks` (Masterwork crafts of the actor since setup) | |
| `prof_week` (the actor's weekly board count since setup; test actors are counted in memory, not in `dc_profession_weekly`) | `board`: `crafts`, `gathers`, `orders` |
| `log_count` (server log lines captured since the run started; no `unit`) | [`severity`: `error` default, `fatal`, `warn`, `info`, `debug`: that severity and worse], [`category`: that category and the ones below it], [`text`: substring], [`mentions`: an actor, lines that hold its character name] |

Comparators (all present must hold): `equals` / `not_equals` (number, string or boolean),
`min` / `max` (numbers), `contains` / `not_contains` (text). `tolerance` (default 0.0001) applies to
numbers. `relative_to: "<snapshot>"` compares the difference to a saved value, `ratio_to: "<snapshot>"`
the quotient (1.10 = 10% above it; a snapshot of 0 is an error). Both together give `(value - relative) / ratio`, and a
`snapshot` with either saves the transformed value: snapshot `xp` with `relative_to` before a kill to save one kill's XP,
then compare the next kill against it with `relative_to` + `ratio_to`. A metric that is not
available yet (unit mid-teleport, cold cache) is retried for up to 5 s before the step fails.

## Server log capture

While a run is active the harness keeps the server's own log lines: everything a `LOG_ERROR`, `LOG_WARN`,
... call writes anywhere in the server, from the moment the run starts until cleanup is done. The lines go
into the report, and a scenario can assert on them:

```json
{ "action": "snapshot", "metric": "log_count", "category": "sql", "save_as": "sql_errors" },
{ "action": "add_aura", "target": "hero", "spell": 800010 },
{ "action": "wait", "ms": 1000 },
{ "action": "assert", "label": "The aura logs no SQL error", "metric": "log_count", "category": "sql",
  "relative_to": "sql_errors", "equals": 0 },
{ "action": "assert", "label": "Nothing complains about the character", "metric": "log_count",
  "mentions": "hero", "equals": 0 }
```

- **What is kept.** The scenario's top-level `"log_capture"` names the least severe level kept: `"error"`
  (default), `"warn"`, `"info"`, `"debug"`, or `"off"`. `DC.GameplayTest.LogCapture = 0` turns it off for
  every run; a scenario that uses `log_count` is then refused at validation.
- **Only what the loggers let through.** A line the logger configuration drops (`Logger.root=2` keeps
  errors only for a category with no logger of its own) never reaches the capture. To see a system's info
  lines, that system needs a logger at level 4.
- **The whole server, not just the run.** On a busy server most captured lines belong to other players and
  bots. Narrow an assertion with `category`, `text` or `mentions`; the report marks the lines that name one
  of the run's characters (`"actor"`) and lists those first when `DC.GameplayTest.LogReportLines` cuts the
  list. The harness's own lines (`scripts.dc.test`) are left out, `log` markers are kept.
- **Timing.** A line is captured the moment it is logged, on the thread that logs it. What a step causes
  on the world thread is there for the next step; what a map or database worker logs arrives a tick or a
  query later. So give "this was logged" a `within_ms`, and put a `wait` before "nothing was logged".
- **Limits.** 20,000 lines a run, 600 characters a line. Lines past the limit are counted (`dropped`, and
  a report warning) but not kept, and `log_count` does not see them.

The report's `log` object: `level`, `captured`, `actor_lines`, `dropped`, `by_level`, `by_category` (the 30
busiest) and `lines`, each with `ms` (since run start), `step` (the step that was current, its effects in
the following map update included) or `stage` (`setup`, `cleanup`), `level`, `category`, `text` and, when
it names a test character, `actor`. `.dca test status <run_id>` carries `log_lines` and `log_actor_lines`.

The core side is one hook, `Acore::Logging::SetObserver` (`src/common/Logging/LogObserver.h`), set only
while a run is active.

## Report

`<OutputDir>/<run_id>.json`:

```json
{
  "schema": 1, "run_id": "20261121-221500-1-harness-smoke", "scenario": "harness-smoke.json",
  "name": "...", "result": "pass", "started_at": "2026-11-21 22:15:00", "setup_ms": 2100,
  "duration_ms": 4800, "phase_mask": 2147483648, "server_revision": "...",
  "actors": [ { "id": "hero", "name": "Gtwarrior", "guid": "...", "session": "headless", "created": false } ],
  "summary": { "total": 24, "passed": 24, "failed": 0, "errors": 0, "skipped": 0 },
  "steps": [ { "index": 4, "action": "assert", "result": "pass", "started_ms": 2200, "duration_ms": 0,
               "values": { "metric": "money", "value": 123456 } } ],
  "cleanup": [ { "what": "despawn dummy", "result": "ok" } ],
  "log": { "level": "error", "captured": 1, "actor_lines": 0, "dropped": 0, "listed": 1,
           "by_level": { "error": 1 }, "by_category": { "sql.sql": 1 },
           "lines": [ { "ms": 3100, "step": 7, "level": "error", "category": "sql.sql", "text": "..." } ] }
}
```

`result` is `pass`, `fail` (an assertion or game refusal), `error` (scenario or harness problem,
setup failure, timeout) or `aborted`.

## Example scenarios

| File | Checks |
| --- | --- |
| `harness-smoke.json` | The harness itself: phase, level, money, items, spawn, aura, kill, despawn. |
| `harness-log-capture.json` | The log capture itself, with the scenario's own markers: counts by severity, category, text and actor, and since a snapshot. |
| `mage-spellbook-and-frostbolt.json` | Spellbook gate (unknown spell refused), Frostbolt damage, slow and mana cost, Slow after learning. |
| `dc-prestige-aura.json` | DC custom spell 800010 (prestige aura) raises stamina and gives it back exactly. |
| `dc-item-upgrade-stats.json` | Item upgrade: one level on a tier 1 robe spends tokens and raises stamina. |
| `dc-mythicplus-keystone-preconditions.json` | Font of Power refuses in the open world and in a normal-difficulty dungeon; no battle-res limit without a run. |
| `dc-battle-res-open-world.json` | Battle-res limit is off in the open world; Rebirth requests a resurrection that can be accepted. |
| `dc-prestige-level-drop.json` | Destructive: prestige refused below the required level, then drops to the restart level and adds a prestige level. |
| `dc-balance-raid-buffs-percent.json` | The percentage raid buffs (Kings, Mark of the Wild, Fortitude, Horn of Winter, Commanding/Battle Shout, Arcane Intellect, Divine Spirit) give the same share at level 80 and 200. |
| `dc-balance-buff-stacking.json` | Two buffs of one category give one buff's percentage (spell_group stack rules); Kings + Fortitude is the stacking control. |
| `dc-balance-rating-curve.json` | Crit, hit and haste rating from two rings convert to percent by gtCombatRatings at levels 80-200, and reach the spell crit chance. |
| `dc-balance-heirloom-scaling.json` | A DC heirloom (300349) and a stock one (44107) give ScalingStatValues x SSD stats and armor at levels 80-255. |
| `dc-balance-mage-stat-conversions.json` | A bare mage's stamina, intellect, health, mana and spell crit per level match player_class_stats and the crit GT tables. |
| `dc-balance-creature-scaling.json` | Two plain stock creatures spawned at 80-255 with `scale_stats` get exactly the creature_classlevelstats health, mana, armor and attack power. |
| `dc-prestige-auras-all-levels.json` | Prestige auras 800010-800019 give level x Prestige.StatBonusPercent to all stats (level 255 warrior). |
| `dc-item-upgrade-tiers.json` | Item upgrade costs and stat growth: tier 1 all 6 levels (10-60 tokens, x1.07 per level), tier 2 first 3, level 7 refused. |
| `dc-mount-speed-riding.json` | Riding skill sets standard mounts' speed (follow mode), the 310% rule, and every speed bonus adds to the percentage. |
| `dc-balance-scaling-slows.json` | Creature slows that grow with caster level (Thunderclap, Slowing Poison, Trample, Lacerate) stop growing at level 80 and never go below -90%; a slowed creature still chases without a `MoveSplineInitArgs` velocity error. |
| `dc-well-rested-xp.json` | Well Rested (800030) adds 10% to kill XP while it is on, measured against a plain kill. |

The pet file belongs to the suite `pets`:

| File | Checks |
| --- | --- |
| `dc-pets-movement.json` | A hunter's pet after a drop, at a target with its back to a wall or to an edge, at a target without any way, a bird around an obstacle, the leash, a teleport on the same map, following under water, dismiss and call. |
| `dc-pets-smoke.json` | Under a minute, after every deploy: create, dismiss, call, store and take out one pet; the number of rows in the database stays the same. |
| `dc-pets-stable.json` | Seven pets and twenty swaps without a loss, favourites and their call (combat, cooldown, not a favourite), an exotic beast without Beast Mastery, a dead pet, a hunter below level 10, release. |
| `dc-pets-taming.json` | Tame Beast by its real cast on a normal beast, an elite, a rare and a rare elite: 20, 30, 30 and 40 seconds. |
| `dc-pets-bite-ranks.json` | Bite above level 80 for the eight newer families (fox, quilen, direhorn, ...): the right rank at 100 and at 230. Needs `worlddb/Pets/01c_bite_new_families.sql`. |
| `dc-pets-growl-threat.json` | The exact threat of Growl's ranks 9-16 at their first and last level, the rank a pet knows at each level, a pet that growls by itself. Written by `tools/pets/gen_growl_ranks.py`. |

The `dc-balance-*` files and the four after them are written by `gen_balance_scenarios.py`, which holds the expected numbers copied from the
world tables and DBCs; update a constant there when a table changes on purpose, then regenerate.

The examples use the lab characters `Gtwarrior`, `Gtmage`, `Gtdruid`, `Gtprestige` and `Gthunter`, created on
first use.

## Known limits (v1)

- **Headless actors count as bots.** Core `WorldSession::IsBot()` is `_isBot || _headless`, so DC
  code that skips bots (addon messages, collection grants, Mythic+ "bot run" rules, ...) treats
  headless actors as bots. The harness marks its headless actors (`GameplayTestSession.h`,
  `IsGameplayTestActor`); a system that should be testable checks the mark and treats them as players
  (Well Rested does). Otherwise use `"session": "online"` with the lab character logged in through a
  client.
- **Real clock only.** No simulated or accelerated clock; waits take real time.
- **One run at a time**, steps strictly sequential, no parallel lanes.
- **Private phase only.** Actors cannot see or use phase-1 world objects (NPCs, quest givers,
  stock Fonts of Power); scenarios spawn what they need.
- Brief visibility at login: a headless actor appears at its saved position for one tick before the
  phase layer applies (normally the lab location, where cleanup parked it).
- No packet observation (combat log, client messages) and no SmartAI/encounter timeline capture. The
  server's log lines are observed (see Server log capture), which covers systems that report through the log.
- Actors on the same lab account share account-wide DC state (accountwide pools, prestige talent
  points); destructive scenarios may leave account-wide rewards behind.
- **Profession titles are account-wide.** A title the run grants (rank 10 at skill 750) is revoked at
  cleanup from the character and the account's collection, so the lab account does not keep it.
- **Weekly boards** count test actors in memory only; the `dc_profession_weekly` table and the live
  boards are untouched. Gathers cannot be driven yet (no node-loot step).
- Battle-res charge refusal and Mythic+ activation inside a running keystone need a listed raid with
  an encounter in progress or a Mythic dungeon: not covered yet.

Follow-ups: accelerated clock, packet/combat-log observers, multi-lane parallel runs in separate
phases, a `command` step restricted to actor sessions, encounter/boss scenarios.
