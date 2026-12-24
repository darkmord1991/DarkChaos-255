"""Stormheim: hand-made repairs (see fixes_7334.py for the shape). Each answers a line of the credit audit, a break in a quest
chain, a load message or a fight between the two sides. What the original did was read in LegionCore-7.3.5; the quest texts decide
where they disagree. Rows of the source that are simply wrong are put right in source_7541.py."""
from legion_band import health_factor
from legion_fix_tools import *  # noqa: F401,F403

COND, SPAWN, GO_SPAWN, _place = tables(STORMHEIM)
AURA, TEAM, REWARDED, NEAR, COMPLETE = 1, 6, 8, 29, 28          # more condition types
ALLIANCE, HORDE = 469, 67
IMMUNE_NPC, STORY = 0x8200, 0x8300                              # no fights with NPCs; no fights at all


def _cond(kind, group, entry, els, ctype, v1, v2=0, v3=0, neg=0, why=""):
    COND.append([kind, group, entry, 0, els, ctype, 0, v1, v2, v3, neg, 0, 0, "", why + " (DC)"])


def _solo(level, entries, mult=3.0):
    """A quest enemy one player has to beat: mult times the health of a normal enemy of its level."""
    for e, why in entries.items():
        G.HEALTH_FIXES[e] = (round(mult * health_factor(level), 2), why)


# ---- the two sides -----------------------------------------------------------------------------------------------------
# Copies of the same moment of the story, one per side, a few steps apart: Legion shows each side its own by phases
for _side, _what, _all in ((HORDE, "Horde", {
        95611: "Sylvanas in Skold-Ashil", 94228: "Sylvanas at the Vault of Eyir", 94227: "Sylvanas at Ranger's Foothold",
        92566: "Cullen below Hrydshal", 92567: "Cullen in Hrydshal", 92573: "Cullen at the harpoons", 93624: "Cullen in Valdisdall"}),
        (ALLIANCE, "Alliance", {
            95921: "Crowley in Skold-Ashil", 95804: "Greymane at the Vault of Eyir", 95859: "Greymane's guards at the Vault of Eyir",
            91481: "Crowley below Hrydshal", 91519: "Crowley in Hrydshal", 91553: "Crowley at the harpoons",
            94346: "Ensign Ward in Valdisdall", 109678: "Ensign Ward's gryphon"})):
    for _e, _name in _all.items():
        G.TEMPLATE_FIXES[_e] = {"unit_flags": (STORY, "%s: stands beside the other side's story, nobody fights there" % _name)}
        _cond(30, 0, _e, 0, TEAM, _side, why="%s - only visible to the %s" % (_name, _what))
# enemies of one side that Legion lets fight an endless war with that side's guards: they wait for the players
for _all, _flags in (((92609, 92611, 92613, 92633, 92634, 91581, 94614, 109633, 109635, 93860, 94338, 94337, 109640), IMMUNE_NPC),
                     ((92604, 92626), IMMUNE_NPC | 0x40), ((94825,), IMMUNE_NPC | 0x10)):
    for _e in _all:
        G.TEMPLATE_FIXES[_e] = {"unit_flags": (_flags, "an enemy for players; left alone it would fight the other side's guards for ever")}

# ---- the crossing: 38035 A Royal Summons (Rogers) and 38307 The Warchief Beckons (Nathanos), both in Dalaran's Violet Citadel (their
# spawns are the hub's, sql/Dalaran_Stormheim). Legion goes on through a portal to a flagship; here the option is the voyage
G.TEMPLATE_FIXES[96683] = {"npcflag": (3, "Nathanos in Dalaran: the voyage of 38307 is a gossip option")}
G.MENU_NEW[96683] = (96683, 68, [("Set sail for Stormheim!", 0, [])], "The Warchief Beckons 38307: the voyage")
for _e, _name, _menu, _quest, _goal, _at in (
        (96644, "Sky Admiral Rogers", 19355, 38035, 96663, (3200.0, 3072.0, 440.3, 0.9)),
        (96683, "Nathanos Blightcaller", 96683, 38307, 96686, (4112.0, 2937.0, 27.4, 0.2))):
    G.SMART_ADD[(_e, 0)] = [dict(rows=_option_rows(_name, _menu, 0, "Quest Credit, voyage to Stormheim", [
        (1, (0,), 7, (), None), (33, (_goal,), 7, (), None), (62, (PC.MAP,), 7, (), _at)]))]
    _cond(15, _menu, 0, 0, PROGRESS, _quest, 0, 1, why="%s - option 0 once the summons of %d is read" % (_name, _quest))
    _cond(15, _menu, 0, 1, REWARDED, _quest, why="%s - option 0 for who has made the voyage before (%d)" % (_name, _quest))
PC.SKIP_SPAWN_ENTRIES_ZONE.setdefault(STORMHEIM, {}).update({
    107460: "Archmage Landon stands on a cliff nobody passes; Auldbridge in Dalaran gives 44700 and 44701"})

# ---- the way in: one battle on the ground for each side in place of the scenario on two ships -----------------------------
# 39800 Greymane's Gambit / 39801 The Splintered Fleet: a captain with a guard, his death calls the second captain, whose death counts
# for everybody near who has the quest. After a lost fight the gossip option starts it again.
_BATTLE = 113320


def _battle(quest, giver, gname, wave, last, at, area):
    (cap, cname), (guard, gu), (boss, bname) = wave[0], wave[1], last
    free = [(NEAR, cap, 80, 0, 1), (NEAR, boss, 80, 0, 1)]
    call = [(12, (cap, 4, 120000, 1), 8, (), at[0]), (12, (guard, 4, 120000, 1), 8, (), at[1])]
    G.SMART_ADD[(giver, 0)] = [
        dict(quest=quest, cond=free, rows=_chain(
            _sr(0, 19, 12, "%s - On Quest %d Accepted - Summon %s" % (gname, quest, cname), ep=(quest,), ap=call[0][1], tgt=8, xyz=at[0]),
            _sr(0, 61, 12, "%s - Linked - Summon %s" % (gname, gu), ap=call[1][1], tgt=8, xyz=at[1]))),
        dict(quest=quest, cond=free, rows=_option_rows(gname, wave[2], 0, "Summon %s" % cname, call))]
    G.SMART_FIXES[(cap, 0)] = [_sr(0, 6, 12, "%s - On Death - Summon %s, who attacks the killer" % (cname, bname),
                                   ap=(boss, 4, 120000, 1), tgt=1)]
    G.SMART_FIXES[(boss, 0)] = [_sr(0, 6, 33, "%s - On Death - Quest Credit for all players within 60 yd" % bname, ap=(_BATTLE,), tgt=18,
                                    tp=(60,))]
    _summoned(STORMHEIM, {cap: "%s of %d: %s calls the battle" % (cname, quest, gname), guard: "guard of %d" % quest,
                          boss: "%s of %d, called by the first captain's death" % (bname, quest)})
    for menu in (wave[2],):
        for ctype, e in ((NEAR, cap), (NEAR, boss)):
            _cond(15, menu, 0, 0, ctype, e, 80, 0, 1, why="%s - option 0 not while the battle runs" % gname)


G.TEMPLATE_FIXES[95891] = {"npcflag": (3, "Genn Greymane at the camp gives 39800")}
G.MENU_NEW[95891] = (95891, 68, [("I am ready. Let them come.", 0, [(Q, 39800)])], "Greymane's Gambit 39800: starts the battle again")
_battle(39800, 95891, "Genn Greymane", ((93560, "Deathweaver Cassandra"), (93490, "Royal Dreadguard"), 95891),
        (93563, "Cauldronmaster Mills"), ((3196.0, 3064.0, 439.4, 0.9), (3199.0, 3067.0, 440.1, 0.9)), 7555)
G.GOSSIP_OPTIONS_EXTRA[18742] = [(0, 0, "I am ready. Let them come.", 1, 1, (39801,), "The Splintered Fleet 39801: starts the battle again")]
_battle(39801, 91473, "Dread-Rider Cullen", ((94737, "7th Legion Battlemage"), (93961, "Worgen Tracker"), 18742),
        (94809, "Knight-Captain Brimley"), ((4104.0, 2936.0, 27.5, 0.2), (4107.0, 2940.0, 27.5, 6.1)), 7563)
_solo(245, {93560: "Deathweaver Cassandra, first captain of 39800", 93563: "Cauldronmaster Mills, last captain of 39800",
            94737: "7th Legion Battlemage, first enemy of 39801", 94809: "Knight-Captain Brimley, last enemy of 39801"})
_solo(245, {93490: "Royal Dreadguard, the guard of 39800", 93961: "Worgen Tracker, the guard of 39801"}, 1.0)

# ---- Skyfire Triage Camp (Alliance) ----------------------------------------------------------------------------------------
# 38058 Lightning Rod: Legion charges an aura by the drakes' lightning; here a beaten drake is a charge
for _e in (90903, 110667):
    G.TEMPLATE_FIXES[_e] = {"KillCredit1": (90866, "Adolescent Storm Drake: its lightning charges the transponder of 38058")}
# 38060 Signal Boost: the propeller calls the controller, whose list (source_7541) sends four riders and then Vethir
G.SMART_ADD[(240235, 1)] = [dict(quest=38060, rows=_chain(
    _credit("Skyfire Propeller", 70, (2,), 92475, "Signal Boost"),
    _sr(0, 61, 45, "Skyfire Propeller - Linked - The controller starts the fight, if none runs", ap=(1, 1), tgt=19, tp=(92475, 80))))]
G.SMART_MORE[(114717, 0)] = [(None, [_sr(0, 54, 49, "Forsaken Bat-Rider - Just Summoned - Attack the closest player", tgt=21, tp=(80,))])]
G.SMART_FIXES[(90907, 0)] = [
    _sr(0, 54, 117, "Vethir - Just Summoned - No evade, he stays until the fight is over", ap=(1,), link=1),
    _sr(1, 61, 69, "Vethir - Linked - Land at the propeller", ap=(2,), tgt=8, xyz=(3249.2, 3181.6, 526.2, 0.0)),
    _sr(2, 34, 49, "Vethir - Landed - Attack the closest player", ep=(8, 2), tgt=21, tp=(80,)),
    _sr(3, 0, 11, "Vethir - In Combat - Cast 'Lightning Breath'", ep=(0, 5000, 4000, 10000), ap=(183454,), tgt=2),
    _sr(4, 0, 11, "Vethir - In Combat - Cast 'Crackling Tempest'", ep=(5000, 15000, 15000, 15000), ap=(220129,), tgt=2),
    _sr(5, 2, 33, "Vethir - At 50% Health - Quest Credit for all players within 80 yd", ep=(0, 50), ap=(90907,), tgt=18, tp=(80,),
        link=6, flags=1),
    _sr(6, 61, 2, "Vethir - Linked - Friendly", ap=(35,), link=7),
    _sr(7, 61, 27, "Vethir - Linked - Stop Combat", link=8),
    _sr(8, 61, 8, "Vethir - Linked - Passive", ap=(0,), link=9),
    _sr(9, 61, 69, "Vethir - Linked - Flies off", ap=(1,), tgt=8, xyz=(3178.4, 3119.5, 542.7, 0.0), link=10),
    _sr(10, 61, 41, "Vethir - Linked - Despawn in 8 s", ap=(8000,))]
_instead_of_spawn(STORMHEIM, {90907: "Vethir of 38060: the propeller's controller brings him"})
_solo(245, {90907: "Vethir of 38060, gives up at half his health: Legion counts on the camp's help"}, 4.0)

# ---- Cove of Nashal, Blackbeak Overlook (Horde) ------------------------------------------------------------------------------
# 38358 Pump it Up: Legion fills a power bar; here six barrels
for _go in (240600, 249829):
    G.SMART_ADD[(_go, 1)] = [dict(quest=38358, rows=[_credit("Volatile Barrel", 70, (2,), 91590, "Pump it Up")])]
# 38308 Eyes in the Overlook: the spymaster lies in his nest; the click takes the intel
G.TEMPLATE_FIXES[113911] = {"faction": (35, "Spymaster Knockwhistle, dead: an enemy cannot be searched"),
                            "npcflag": (1, "Spymaster Knockwhistle: the search is a gossip option")}
G.MENU_NEW[113911] = (113911, 68, [("<Take the intel from the spymaster.>", 0, [(Q, 38308), (ITEM, 122581, 1, 0, 1)])],
                      "Eyes in the Overlook 38308")
G.SMART_MORE[(113911, 0)] = [(None, _option_rows("Spymaster Knockwhistle", 113911, 0, "Add Item 'SI:7 Intel'", [(56, (122581, 1), 7, (), None)]))]
G.SMART_MORE[(97250, 0)] = [(None, _option_rows("Forsaken Bat-Rider", 18762, 0, "Say Line 3", [
    (1, (3,), 7, (), None), (62, (PC.MAP,), 7, (), (3973.1, 2898.0, 242.0, 1.6))]))]
# 38459 The Ancient Trials: Huginn finds the Horde beside Nathanos, as Muninn finds the Alliance at the Skyfire
_place(SPAWN, 97305, 7563, (4350.5, 2833.5, 1.9, 2.9), 38459, "Huginn beside Nathanos; his other spawn stands with Havi, who ends the quest")

# ---- grapple: the launcher is an item that is used on a grapple point, or a click on a point beside the player ------------------
_LAUNCHER, _HOOK = 138111, 87937
_POINT = {"faction": (35, "Grapple Point: an item spell needs a target it may touch"),
          "unit_flags": (0, "Grapple Point: an item spell needs a target it may touch")}
for _e, _wall in ((91975, True), (91983, True), (91979, False), (91984, False), (92017, False), (92022, False), (92072, False)):
    G.TEMPLATE_FIXES[_e] = dict(_POINT)
    _rows = []
    for _ev, _ep, _what in ((8, (_HOOK,), "On Spellhit 'Hook Shot'"), (73, (), "On Spell Click")):
        n = len(_rows)
        _rows.append(_sr(n, _ev, 134, "Grapple Point - %s - The player lands on the point" % _what, ep=_ep, ap=(43797, 2), tgt=1,
                         link=n + 1 if _wall else 0))
        if _wall:
            _rows.append(_sr(n + 1, 61, 33, "Grapple Point - Linked - Quest Credit 'No Wings Required'", ap=(91484,), tgt=7))
    G.SMART_FIXES[(_e, 0)] = _rows
# who has lost the launcher gets another one with every quest that needs it
for _e, _name, _quest in ((91222, "Commander Lorna Crowley", 38312), (92561, "Dread-Rider Cullen", 38612),
                          (91481, "Commander Lorna Crowley", 38318), (92566, "Dread-Rider Cullen", 38613),
                          (91519, "Commander Lorna Crowley", 38410), (92567, "Dread-Rider Cullen", 38615),
                          (91558, "Commander Lorna Crowley", 38412), (92569, "Dread-Rider Cullen", 38618)):
    G.SMART_ADD[(_e, 0)] = [dict(cond=[(ITEM, _LAUNCHER, 1, 0, 1)], rows=[
        _sr(0, 19, 56, "%s - On Quest %d Accepted - Add Item 'Stormforged Grapple Launcher'" % (_name, _quest), ep=(_quest,),
            ap=(_LAUNCHER, 1), tgt=7)])]

# ---- Hrydshal and Thorim's Peak ------------------------------------------------------------------------------------------------
# 38412 / 38618 Above the Winter Moonlight: Legion counts by area triggers
for _e, _name, _area, _at, _yd in ((91728, "Grappled to the mountain path", 7611, (2299.9, 2343.4, 311.8, 0.0), 6),
                                   (91729, "Top of the mountain path", 7611, (2174.7, 2454.5, 481.4, 0.0), 12)):
    _place(SPAWN, _e, _area, _at, 38412, _name)
    G.TEMPLATE_FIXES[_e] = {"flags_extra": (TRIGGER, "a marker of 38412 / 38618: only its script counts")}
    G.SMART_FIXES[(_e, 0)] = _near(_name, "Above the Winter Moonlight", _e, _yd)
_summoned(STORMHEIM, {e: "marker of 38412 / 38618, hand-placed" for e in (91728, 91729)})
# 38414 Heart of a Dragon: Azariah stands in front of the mother; his death is the finding as well
G.TEMPLATE_FIXES[91737] = {"KillCredit1": (91734, "Azariah guards the Thorignir mother of 38414: beating him is finding her")}
# 39652 Where Dragons Rule: the ride must stay for who falls off the summit
_cond(15, 18693, 0, 1, COMPLETE, 39652, why="Vethir - option 0 also when 39652 is complete")
_cond(15, 18693, 0, 2, REWARDED, 39652, why="Vethir - option 0 also when 39652 is rewarded")
# 38624 Cry Thunder!: Legion's ride on Vethir over Hrydshal. Here he carries the player there and back; the fight is on foot
_BACK = (1977.5, 2551.4, 489.0, 5.5)
G.TEMPLATE_FIXES[91767] = {"npcflag": (1, "Vethir at the summit: the flight of 38624 is a gossip option")}
G.MENU_NEW[91767] = (91767, 68, [("Carry me to Hrydshal, Vethir. It is time.", 0, [(Q, 38624)]), ("Take me back down to the refuge.", 0, [])],
                     "Cry Thunder! 38624, and the way down for everybody")
G.SMART_MORE[(91767, 0)] = [
    (None, _option_rows("Vethir", 91767, 0, "Quest Credit 'Cry Thunder!'", [
        (33, (91767,), 7, (), None), (62, (PC.MAP,), 7, (), (2493.5, 2301.5, 238.8, 1.3))])),
    (None, _option_rows("Vethir", 91767, 1, "Teleport", [(62, (PC.MAP,), 7, (), _BACK)]))]
for _e in (91202, 91204, 91205, 91240, 91417, 91517):
    G.TEMPLATE_FIXES[_e] = {"KillCredit1": (92360, "one of the God-King's allies in Hrydshal, 38624")}
_place(SPAWN, 92302, 7608, (2488.0, 2298.0, 239.3, 0.8), 38624, "Vethir waits below Hrydshal while the player fights")
_summoned(STORMHEIM, {92302: "Vethir of 38624, hand-placed"})
G.TEMPLATE_FIXES[92302] = {"npcflag": (1, "Vethir of 38624: his gossip takes the player to Huginn"),
                           "unit_flags": (STORY, "Vethir of 38624: he only waits")}
COND.append(_visible(0, 92302, 38624, "Vethir"))
G.MENU_NEW[92302] = (92302, 68, [("It is done. Let us leave.", 0, [(Q, 38624), (PROGRESS, 38624, 1, 20)])], "Cry Thunder! 38624: the flight to Huginn")
G.SMART_FIXES[(92302, 0)] = _option_rows("Vethir", 92302, 0, "Quest Credit 'Leave Hrydshal'", [
    (1, (3,), 7, (), None), (33, (91768,), 7, (), None), (62, (PC.MAP,), 7, (), (3070.2, 2249.2, 223.4, 3.8))])
# Vethir at Lorna's Watch flies who has walked the way once
for _opt, _quests, _at in ((3, (38412, 38618), (2174.7, 2454.5, 481.5, 0.8)), (4, (39652,), _BACK), (5, (39652,), (2082.4, 2643.0, 677.0, 3.6))):
    G.SMART_MORE.setdefault((108685, 0), []).append((None, _option_rows("Vethir", 19855, _opt, "Teleport", [(62, (PC.MAP,), 7, (), _at)])))
    for _n, _quest in enumerate(_quests):
        _cond(15, 19855, _opt, _n, REWARDED, _quest, why="Vethir - option %d once quest %d is rewarded" % (_opt, _quest))

# ---- the trials at Aggramar's Vault ----------------------------------------------------------------------------------------------
# 38331 Havi's Test: Legion lets the player throw the ingredients from a vehicle
for _go, _name, _e in ((252074, "Basket of Root Vegetables", 110610), (252076, "Barrel of Crabs", 110611),
                       (252080, "Hearty Vrykul Grains", 110612)):
    G.SMART_ADD[(_go, 1)] = [dict(quest=38331, rows=[_credit(_name, 70, (2,), _e, "Havi's Test")])]
# 39594 A Trial of Might: the console calls Yotnar, who gives up at a quarter of his health
G.SMART_ADD[(243817, 1)] = [dict(quest=39594, cond=[(PROGRESS, 39594, 1, 0), (NEAR, 96175, 80, 0, 1)], rows=[
    _sr(0, 70, 12, "Powered Console - On Use - Summon Yotnar", ep=(2,), ap=(96175, 4, 120000), tgt=8, xyz=(3524.0, 2164.0, 229.5, 0.0))])]
G.TEMPLATE_FIXES[96175] = {"unit_flags": (STORY, "Yotnar of 39594: his script begins the fight when he has spoken")}
G.SMART_FIXES[(96175, 0)] = [
    _sr(0, 54, 1, "Yotnar - Just Summoned - Say Line 3", ap=(3, 5000)),
    _sr(1, 52, 1, "Yotnar - On Text 3 Over - Say Line 1", ep=(3, 96175), ap=(1,), link=2),
    _sr(2, 61, 19, "Yotnar - Linked - Can be fought", ap=(0x300,), link=3),
    _sr(3, 61, 42, "Yotnar - Linked - He cannot die", ap=(1,), link=4),
    _sr(4, 61, 49, "Yotnar - Linked - Attack the closest player", tgt=21, tp=(60,)),
    _sr(5, 2, 33, "Yotnar - At 25% Health - Quest Credit for all players within 60 yd", ep=(0, 25), ap=(96175,), tgt=18, tp=(60,), link=6,
        flags=1),
    _sr(6, 61, 2, "Yotnar - Linked - Friendly", ap=(35,), link=7),
    _sr(7, 61, 27, "Yotnar - Linked - Stop Combat", link=8),
    _sr(8, 61, 8, "Yotnar - Linked - Passive", ap=(0,), link=9),
    _sr(9, 61, 1, "Yotnar - Linked - Say Line 2", ap=(2,), link=10),
    _sr(10, 61, 41, "Yotnar - Linked - Despawn in 10 s", ap=(10000,))]
_instead_of_spawn(STORMHEIM, {96175: "Yotnar of 39594: the console calls him"})
# his two selves at the vault's entrance: the one that starts the last trial, then the one that has passed the player
_cond(30, 0, 96257, 0, REWARDED, 39593, why="Yotnar - stands here once his body is whole (39593)")
_cond(30, 0, 96257, 0, REWARDED, 39594, neg=1, why="Yotnar - until the Trial of Might is over (39594)")
_cond(30, 0, 96258, 0, COMPLETE, 39594, why="Yotnar - back from the Trial of Might (39594 complete)")
_cond(30, 0, 96258, 1, REWARDED, 39594, why="Yotnar - back from the Trial of Might (39594 rewarded)")
_cond(15, 18672, 0, 0, Q, 39597, why="Yotnar - option 0 only while quest 39597 is taken")
G.SMART_MORE[(96258, 0)] = [(None, _option_rows("Yotnar", 18672, 0, "Quest Credit 'The Blessing of the Watchers'", [
    (33, (96285,), 7, (), None), (1, (3,), 7, (), None)]))]

# ---- Valdisdall, Runewood, Haustvald ----------------------------------------------------------------------------------------------
# 39804 Speaking of Bones: the click is Havi's knife
G.SMART_ADD[(98230, 0)] = [dict(quest=39804, rows=[_credit("Ironhorn Buck", 73, (), 97340, "Speaking of Bones")])]
# 39793 Only the Finest: the goats lie dead in the source, all 61
G.TEMPLATE_FIXES[97828] = {"unit_flags": (ATTACKABLE, "Silvertail Mountain Goat: alive, an enemy that drops the hair of 39793"),
                           "unit_flags2": (2048, "Silvertail Mountain Goat: does not play dead")}
# 38818 The Final Judgment: Faljar can be beaten; in Legion he sends the player to Helheim (map 1463, not here)
G.TEMPLATE_FIXES[93093] = {"unit_flags": (ATTACKABLE, "Runeseer Faljar, enemy of 38818"),
                           "KillCredit1": (93442, "Runeseer Faljar: his death is the goal of 38818")}
G.SMART_FIXES[(93093, 0)] = [
    _sr(0, 4, 1, "Runeseer Faljar - On Aggro - Say Line 0", ap=(0,)),
    _sr(1, 0, 11, "Runeseer Faljar - In Combat - Cast 'Shattered Rune'", ep=(10000, 10000, 20000, 22000), ap=(195493,), tgt=2),
    _sr(2, 2, 11, "Runeseer Faljar - Below 40% Health - Cast 'Forbidden Rune'", ep=(0, 40, 22000, 25000), ap=(209182, 2), tgt=2),
    _sr(3, 2, 1, "Runeseer Faljar - Below 25% Health - Say Line 2", ep=(0, 25), ap=(2,), flags=1)]
# 40078 A Heavy Burden: the barrel puts the fish on the player's back, the spear takes it
G.SMART_ADD[(244872, 1)] = [dict(quest=40078, cond=[(AURA, 193563, 0)], rows=_chain(
    _credit("Spear", 70, (2,), 98239, "A Heavy Burden"),
    _sr(0, 61, 28, "Spear - Linked - The fish is off the player's back", ap=(193563,), tgt=7)))]
G.GO_TEMPLATE_FIXES[244872] = {"Data10": (0, "the Spear: its script counts, and only with the fish")}

# ---- Tideskorn Harbor, Morheim, Dreyrgrot ------------------------------------------------------------------------------------------
# 40120 A Murky Fate: a burning corpse counts once
G.SMART_FIXES[(98577, 0)] = [
    _sr(0, 8, 33, "Decaying Corpse - On Spellhit 'Burning Body' - Quest Credit 'A Murky Fate'", ep=(194067,), ap=(98577,), tgt=7, link=1),
    _sr(1, 61, 75, "Decaying Corpse - Linked - Burn", ap=(194069,), link=2),
    _sr(2, 61, 41, "Decaying Corpse - Linked - Despawn in 4 s, back after 60 s", ap=(4000, 60))]
# 42641 What the Bonespeakers Buried: he waits for the stake, laughs, and fights
_WAITS = ((2, (35,), "Friendly"), (18, (0x100,), "Cannot be fought"), (81, (0x1000000,), "Can be clicked"))
G.TEMPLATE_FIXES[107588] = {"unit_flags": (ATTACKABLE, "Blood-Thane Lucard, enemy of 42641: his script protects him until the stake")}
G.SMART_FIXES[(107588, 0)] = [
    _sr(0, 73, 80, "Blood-Thane Lucard - On Spell Click - The stake does not work", ap=(10758800, 2)),
    _sr(1, 0, 11, "Blood-Thane Lucard - In Combat - Cast 'Lingering Hunger'", ep=(10000, 10000, 20000, 25000), ap=(215041,), tgt=2),
    _sr(2, 6, 1, "Blood-Thane Lucard - On Death - Say Line 6", ap=(6,), link=3),
    _sr(3, 61, 33, "Blood-Thane Lucard - Linked - Quest Credit for all players within 40 yd", ap=(107588,), tgt=18, tp=(40,))]
for _ev, _what in ((11, "On Respawn"), (7, "On Evade")):
    for _k, (_act, _ap, _why) in enumerate(_WAITS):
        n = len(G.SMART_FIXES[(107588, 0)])
        G.SMART_FIXES[(107588, 0)].append(_sr(n, _ev if _k == 0 else 61, _act, "Blood-Thane Lucard - %s - %s" % (
            _what if _k == 0 else "Linked", _why), ap=_ap, link=n + 1 if _k < 2 else 0))

# ---- Skold-Ashil and the two landings ------------------------------------------------------------------------------------------------
# the flights to the front: Valdisdall has one NPC for each side
G.SMART_MORE[(94346, 0)] = [(None, _option_rows("Ensign Ward", 18656, 0, "Teleport", [(62, (PC.MAP,), 7, (), (2851.9, 863.4, 77.9, 1.1))]))]
G.SMART_MORE[(93624, 0)] = [(None, _option_rows("Dread-Rider Cullen", 18657, 0, "Teleport", [(62, (PC.MAP,), 7, (), (2370.0, 1849.3, 29.3, 4.7))]))]
# 38873 Clear the Deck!: the click fires; a catapult needs 20 s to be ready again
G.SMART_FIXES[(95212, 0)] = [
    _sr(0, 73, 33, "Forsaken Catapult - On Spell Click - Quest Credit 'Clear the Deck!'", ap=(95391,), tgt=7, link=1),
    _sr(1, 61, 11, "Forsaken Catapult - Linked - Cast 'Explosion Visual'", ap=(71495, 2), tgt=1, link=2),
    _sr(2, 61, 83, "Forsaken Catapult - Linked - Cannot be clicked", ap=(0x1000000,), link=3),
    _sr(3, 61, 67, "Forsaken Catapult - Linked - Ready again in 20 s", ap=(1, 20000, 20000)),
    _sr(4, 59, 82, "Forsaken Catapult - On Timed Event 1 - Can be clicked", ep=(1,), ap=(0x1000000,))]
# 39385 A Gift for Greymane: three charges on the hull, then the rowboat is the safe distance
_place(SPAWN, 95412, 7773, (2396.3, 1690.0, 1.8, 0.0), 39385, "the rowboat: from here the charges go off")
_summoned(STORMHEIM, {95412: "marker of 39385, hand-placed"})
G.TEMPLATE_FIXES[95412] = {"flags_extra": (TRIGGER, "a marker of 39385: only its script counts")}
G.SMART_ADD[(95412, 0)] = [dict(quest=39385, cond=[(PROGRESS, 39385, 0, 3)], rows=_chain(
    _credit("Explosives Detonated", 10, (2, 15, 2000, 2000, 1), 95412, "A Gift for Greymane"),
    _sr(0, 61, 1, "Explosives Detonated - Linked - Whisper Line 0", ap=(0,), tgt=7),
    _sr(0, 61, 11, "Explosives Detonated - Linked - Cast 'Cosmetic - Explosion'", ap=(46419, 2), tgt=1)))]
# 39122 Ending the New Beginning: the fight in the vault is a scene; the player wakes up in Greywatch
G.SMART_FIXES[(95804, 0)] = [
    _sr(0, 19, 1, "Genn Greymane - On Quest 39122 Accepted - Say Line 0", ep=(39122,), ap=(0,), tgt=7, link=1),
    _sr(1, 61, 33, "Genn Greymane - Linked - Quest Credit 'Ending the New Beginning'", ap=(95269,), tgt=7, link=2),
    _sr(2, 61, 62, "Genn Greymane - Linked - Teleport", ap=(PC.MAP,), tgt=7, xyz=(2851.9, 863.4, 77.9, 0.3))]
# the rowboats between Dreadwake's Landing and Ranger's Foothold
for _e, _name, _at in ((109454, "Rowboat to Skold Ashil", (2567.0, 1742.0, 2.2, 0.0)),
                       (109458, "Rowboat to Dreadwake's Landing", (2511.0, 1830.0, 0.8, 2.6))):
    G.SMART_MORE[(_e, 0)] = [(None, [_sr(0, 73, 62, "%s - On Spell Click - Teleport" % _name, ap=(PC.MAP,), tgt=7, xyz=_at)])]

# ---- order of the story ----------------------------------------------------------------------------------------------------------------
G.BREADCRUMBS.update({44700: (38035, "Auldbridge in Dalaran sends the Alliance to Rogers"), 44701: (38307, "Auldbridge in Dalaran sends the Horde to Nathanos")})
for _q, _done, _name in ((44700, 39800, "the battle at the camp"), (38035, 39800, "the battle at the camp"),
                         (44701, 39801, "the battle at the cove"), (38307, 39801, "the battle at the cove")):
    _cond(19, 0, _q, 0, REWARDED, _done, neg=1, why="quest %d - only until %s is over (%d)" % (_q, _name, _done))


def _order(why, **cols):
    return dict(cols), why


for _ids, _why, _c in (
        ((39800, 39801), "the first quest in the zone, also for who did not come with Rogers or Nathanos", dict(PrevQuestID=0)),
        ((38053, 38558), "Overspark needs battery and oscillator before Lightning Rod", dict(NextQuestID=38058, ExclusiveGroup=-38053)),
        ((38058, 38059), "the signal needs the charge and the lost dragoons", dict(NextQuestID=38060, ExclusiveGroup=-38058)),
        ((39591, 39592, 39593), "Yotnar's head gives all three after Ahead of the Game; the Trial of Might needs all three",
         dict(PrevQuestID=39590, NextQuestID=39594, ExclusiveGroup=-39591)),
        ((39595,), "Blood and Gold is on the side; it must not open the trials", dict(NextQuestID=0)),
        ((38611,), "Havi's next step for the Horde, as 38473 for the Alliance", dict(PrevQuestID=39597)),
        ((38318,), "the wall and the gear before the harpoons", dict(ExclusiveGroup=-38318)),
        ((38405,), "the wall and the gear before the harpoons", dict(PrevQuestID=38312, ExclusiveGroup=-38318)),
        ((38613,), "the wall and the gear before the harpoons", dict(ExclusiveGroup=-38613)),
        ((38614,), "the wall and the gear before the harpoons", dict(PrevQuestID=38612, ExclusiveGroup=-38613)),
        ((38413, 38414, 40568), "Vethir's three tasks before the ride to his mother", dict(PrevQuestID=0, NextQuestID=39652, ExclusiveGroup=-38413)),
        ((38778, 39788), "both of Vydhar's tasks before the offering", dict(ExclusiveGroup=-38778)),
        ((38808, 38810), "both offerings before the judgment", dict(ExclusiveGroup=-38808)),
        ((39791,), "Lay Them to Rest is on the side; it must not open Regal Remains", dict(PrevQuestID=38808, NextQuestID=0)),
        ((38816, 38817), "both tasks in Haustvald before Ashildir wakes", dict(ExclusiveGroup=-38816)),
        ((38823,), "the ritual stones are on the side; they must not wake Ashildir alone", dict(NextQuestID=0)),
        ((40078,), "Helheim (39837 and what follows, map 1463) is not here: the judgment is the last trial", dict(PrevQuestID=38818)),
        ((40003,), "portals and warlords before Skovald", dict(ExclusiveGroup=-40003)),
        ((40004,), "portals and warlords before Skovald", dict(PrevQuestID=40002, ExclusiveGroup=-40003)),
        ((40005,), "portals and warlords before Skovald", dict(PrevQuestID=40003)),
        ((39060, 39061), "both tasks of Greywatch before Skold-Ashil", dict(ExclusiveGroup=-39060)),
        ((39472,), "Cut Out the Heart is on the side", dict(NextQuestID=0)),
        ((38873, 39153), "both tasks of Dreadwake's Landing before Skold-Ashil", dict(ExclusiveGroup=-38873)),
        ((39385,), "A Gift for Greymane is on the side", dict(NextQuestID=0))):
    for _q in _ids:
        G.CHAIN_FIXES[_q] = (dict(_c), _why)
# 38413, 38414, 40568: open after the climb, which is 38412 for the Alliance and 38618 for the Horde
for _q in (38413, 38414, 40568):
    for _n, _p in enumerate((38412, 38618)):
        _cond(19, 0, _q, _n, REWARDED, _p, why="quest %d - after Above the Winter Moonlight (%d)" % (_q, _p))

# ---- quests that wait --------------------------------------------------------------------------------------------------------------------
G.QUEST_HOLD.update({
    40072: (1477, "its goal is Skovald in the Halls of Valor"), 43596: (1492, "its goal is Helya in the Maw of Souls"),
    44771: (1648, "lead-in to the raid Trial of Valor"), 44721: (1648, "lead-in to the raid Trial of Valor")})
PC.SKIP_SPAWN_ENTRIES_ZONE.setdefault(STORMHEIM, {}).update({114957: "Vagnhild of 44721, the lead-in to Trial of Valor"})

# ---- health ------------------------------------------------------------------------------------------------------------------------------
_solo(245, {91571: "Thane Wildsky, 38362: the rangers' arrows of Legion do half of the work", 90902: "Dread-Rider Malwick, 38053",
            91460: "Spymaster Shwayder, 38317", 91468: "Spymaster Illandris, 38317", 93987: "Apothecary Curseheart, 39472",
            107588: "Blood-Thane Lucard, 42641"})
_solo(247, {91737: "Azariah, 38414", 93093: "Runeseer Faljar, 38818", 96175: "Yotnar, 39594, gives up at a quarter of his health"})
_solo(248, {92307: "God-King Skovald, 40005: the last enemy of the zone's story"}, 4.0)

# ---- the pirate ships at Dreyrgrot: from the water onto the deck ---------------------------------------------------------------
# "Hanging Rope" 251027 (six, on the ships' sides) casts 214728 "Board Boat", a jump to the nearest entry. No source has the row that
# names the entry, so the core took any object. The ropes' own origins lie on the edge of the decks (terrain helper, 12-24).
COND.append([13, 1, 214728, 0, 0, 31, 0, 5, 251027, 0, 0, 0, 0, "",
             "Board Boat - lands at the nearest Hanging Rope, whose origin is the edge of the deck (DC)"])
