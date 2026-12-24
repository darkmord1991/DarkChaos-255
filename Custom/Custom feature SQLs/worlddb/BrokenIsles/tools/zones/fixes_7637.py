"""Suramar: hand-made repairs, chapter by chapter in the order of the story. Each answers a quest a player could take but not finish,
a chain that broke, or a load fault. What the original did was read in LegionCore-Reforged, LegionCore-7.3.5 and ArgusCore; the quest
texts decide where they disagree. Rows that are wrong in the sources themselves are in source_7637.py, who is seen when stands in
phases_7637.py. A rule is written as legion_phases.py writes it: "40010 taken & 41138 !rew OR 40747 rew"."""
import sqlite3
from collections import defaultdict

import import_common as IC
import legion_band as LB
import legion_common as LC
import legion_phases as LP
from legion_fix_tools import *  # noqa: F401,F403

COND, SPAWN, GO_SPAWN, _place = tables(SURAMAR)
REWARDED, NEAR = 8, 29                              # condition types: quest handed in, creature near
MAP, FRIEND, HOSTILE = 1220, 35, 14
_DB = sqlite3.connect("file:%s/db/legion548.sqlite?mode=ro" % LC.STAGE, uri=True)
_DB.row_factory = sqlite3.Row


# ---- the words the chapters are written in -------------------------------------------------------------------------------
def _tpl(kind, entry):
    return dict(_DB.execute("SELECT * FROM %s_template WHERE entry = ?" % ("creature" if kind == "c" else "gameobject"),
                            (entry,)).fetchone())


def _name(entry, kind="c"):
    return _tpl(kind, entry)["name"]


def _slot(quest, target):
    """the npc / object slot of a goal: types 0, 2 and 3 share the four of 3.3.5, in the order of the goals"""
    ids = [r[0] for r in _DB.execute("SELECT objectId FROM quest_objective WHERE questId = ? AND type IN (0, 2, 3) ORDER BY `index`, id",
                                     (quest,))]
    return ids.index(target)


def on(event, ep=(), action=None, ap=(), what="", tgt=1, tp=(), xyz=None, flags=0):
    return _sr(0, event, action, what, ep=ep, ap=ap, tgt=tgt, tp=tp, xyz=xyz, flags=flags)


def then(action, ap=(), what="", tgt=1, tp=(), xyz=None):
    return _sr(0, 61, action, what, ap=ap, tgt=tgt, tp=tp, xyz=xyz)


def add(entry, st, rows, quest=None, cond=()):
    """one chain of rows behind the ones the owner has: the first with its event, the others with then()"""
    G.SMART_ADD.setdefault((entry, st), []).append(dict(rows=rows, quest=quest, cond=list(cond)))


def only(entry, st, *chains):
    """these chains instead of the source's rows"""
    out = []
    for rows in chains:
        base = len(out)
        out += [dict(r, id=base + n, link=base + n + 1 if n + 1 < len(rows) else 0) for n, r in enumerate(rows)]
    G.SMART_FIXES[(entry, st)] = out


def template(entry, why, **cols):
    G.TEMPLATE_FIXES.setdefault(entry, {}).update({k: (v, why) for k, v in cols.items()})


def bring_object(entry, why):
    G.PC.EXTRA_GO_TEMPLATES.setdefault(SURAMAR, {})[entry] = ("legion", why)


def bring(entry, why):
    """a creature that is only summoned or placed by hand: its template has to come along"""
    _summoned(SURAMAR, {entry: why})


def when(kind, entry, guid, rule):
    COND.extend(LP.conditions("creature" if kind == "c" else "gameobject", entry, guid, _name(entry, kind), rule))


def put(entry, area, at, why, rule=None, quest=0, secs=30, kind="c"):
    """a spawn by hand; rule: when it is seen"""
    (bring if kind == "c" else bring_object)(entry, why)
    guid = _place(SPAWN if kind == "c" else GO_SPAWN, entry, area, tuple(at) + (0.0,) * (4 - len(at)), quest, why, secs)
    if rule:
        when(kind, entry, guid, rule)
    return guid


def mark(entry, area, at, yards, quest, title, *more):
    """an invisible marker that counts for every player who comes near; more: further places"""
    template(entry, "a marker of %d: only its script counts" % quest, flags_extra=TRIGGER)
    G.SMART_FIXES[(entry, 0)] = _near(_name(entry), title, entry, yards)
    for p in (at,) + more:
        put(entry, area, p, "marker of %d %s" % (quest, title), quest=quest)


def counts(entry):
    return (33, (entry,), 7, (), None)


def goes(x, y, z, o=0.0):
    return (62, (MAP,), 7, (), (x, y, z, o))


def calls(entry, ms, xyz=None, tgt=7):
    """a summon only this player sees"""
    return (12, (entry, 3, ms, 0, 0, 3), 8 if xyz else tgt, (), xyz)


_TALK = defaultdict(list)


def talk(entry, text, quest, *rows, goal=None, cond=()):
    """a line to click while the quest is taken; goal: only while this goal of the quest is open"""
    c = [(Q, quest)] if quest else []
    if goal:
        c.append((PROGRESS, quest, _slot(quest, goal), 0))
    _TALK[entry].append((text, c + list(cond), rows, quest))


def _menus():
    """talk() -> menus: a template without one gets a menu of its own, any other gets the option behind the source's"""
    for e, opts in sorted(_TALK.items()):
        t = _tpl("c", e)
        m = t["gossip_menu_id"]
        if not int(t["npcflag"]) & 1:
            template(e, "it is talked to", npcflag=int(t["npcflag"]) | 1)
        if not m:
            m, first = 1000000 + e, 0
            G.MENU_NEW[m] = (e, 68, [(text, 0, c) for text, c, _r, _q in opts], "%s: the quest's talk" % t["name"])
        else:
            ids = [r[0] for r in _DB.execute("SELECT id FROM gossip_menu_option WHERE menu_id = ?", (m,))] + [
                x[0] for x in G.GOSSIP_OPTIONS_EXTRA.get(m, ())]
            first = max(ids, default=-1) + 1
            for n, (text, c, _r, q) in enumerate(opts):
                G.GOSSIP_OPTIONS_EXTRA.setdefault(m, []).append((first + n, 0, text, 1, 1, (q,) if q else (), "%s: the quest's talk" % t["name"]))
                for x in c[1 if q else 0:]:
                    v = (tuple(x) + (0, 0, 0, 0))[:5]
                    COND.append([15, m, first + n, 0, 0, v[0], 0, v[1], v[2], v[3], v[4], 0, 0, "", "%s - option %d (DC)" % (t["name"], first + n)])
        for n, (_text, _c, rows, _q) in enumerate(opts):
            rows = list(rows)
            rows.insert(len(rows) - 1 if rows and rows[-1][0] in (62, 41) else len(rows), (72, (), 7, (), None))
            out = []
            for k, (act, ap, tgt, tp, xyz) in enumerate(rows):
                what = "%s - On Gossip Option %d Selected - %s" % (t["name"], first + n, {
                    72: "Close Gossip", 62: "Teleport", 41: "Despawn", 33: "Quest Credit", 12: "Summon", 1: "Say Line"}.get(act, "Action %d" % act))
                out.append(_sr(0, 61 if k else 62, act, what, ep=() if k else (m, first + n), ap=ap, tgt=tgt, tp=tp, xyz=xyz))
            add(e, 0, out)


def click(obj, quest, *rows, goal=None, what="used"):
    """an object that counts when it is clicked while the quest is taken"""
    c = [(PROGRESS, quest, _slot(quest, goal), 0)] if goal else []
    out = []
    for k, (act, ap, tgt, tp, xyz) in enumerate(rows):
        out.append(_sr(0, 61 if k else 64, act, "%s - %s - Action %d" % (_name(obj, "g"), what, act), ep=() if k else (1,), ap=ap, tgt=tgt, tp=tp, xyz=xyz))
    add(obj, 1, out, quest=quest, cond=c)


def portal(obj, x, y, z, o=0.0, credit=None):
    """a portal or transport device: a click takes the player there. Kind 22 without a spell has no state, so ten can click at once."""
    n = _name(obj, "g")
    why = "a click teleports (SmartAI); the spell is Legion's"
    G.GO_TEMPLATE_FIXES[obj] = dict({"Data%d" % k: (0, why) for k in range(24)}, type=(22, why))
    G.SMART_FIXES[(obj, 1)] = [
        _sr(0, 64, 62, "%s - On Use - Teleport" % n, ep=(1,), ap=(MAP,), tgt=7, xyz=(x, y, z, o))]
    if credit:
        for c in credit if isinstance(credit, tuple) else (credit,):
            G.SMART_FIXES[(obj, 1)].append(_sr(len(G.SMART_FIXES[(obj, 1)]), 64, 33, "%s - On Use - Quest Credit" % n, ep=(1,), ap=(c,), tgt=7))


def needs(quest, *groups):
    """the quest is only offered when every quest of one group is handed in"""
    for n, g in enumerate(groups):
        for q in g:
            COND.append([19, 0, quest, 0, n, REWARDED, 0, q, 0, 0, 0, 0, 0, "", "%d - offered after %d (DC)" % (quest, q)])


def health(entry, times, level, why):
    """times: a multiple of a player's health at the creature's level, before the zone's extra health"""
    G.HEALTH_FIXES[entry] = (round(times * LB.health_factor(level), 2), "%s: %.1f x a player's health" % (why, times))


def dies(entry, credit, quest, yards=40):
    """the death counts for everybody near, not only for the one with the last hit"""
    add(entry, 0, [on(6, (), 33, (credit,), "%s - On Death - Quest Credit of %d" % (_name(entry), quest), 17, (0, yards))])


# ---- the story's phases: bits, conditions (phases_7637.py, legion_phases.py) ---------------------------------------------
LP.install(SURAMAR, G, PC, IC)
# ---- numbers that are taken here ---------------------------------------------------------------------------------------
PC.FOREIGN_ENTRIES[SURAMAR] = {"c": {100100: "Keystone Vendor"}}


# ---- the hub: portals out of Shal'Aran and home (their rules are in phases_7637.py) ---------------------------------------
_HUB = (1776.7, 4637.4, 124.2, 0.9)
for _e, _to in {
        254129: (1710.0, 4642.6, 170.3, 0.6), 254131: (622.5, 4485.4, -111.3, 1.6), 254133: (2363.8, 5439.4, 16.3, 0.5),
        254135: (3043.5, 4949.0, 357.5, 4.0), 254136: (2136.0, 4317.2, 258.3, 4.0), 254137: (411.3, 4023.6, 1.6, 4.0),
        254139: (1194.9, 3099.8, 133.4, 2.7), 254143: (1197.8, 4248.9, 12.8, 1.5), 265956: (518.3, 3774.7, 33.2, 4.0),
        266030: (871.9, 3637.2, 98.3, 1.0), 260260: _HUB, 260264: _HUB, 260265: _HUB, 260268: _HUB, 260269: _HUB, 265529: _HUB,
        266031: _HUB, 242574: (871.5, 4414.0, 44.7, 2.0), 242575: (866.0, 4422.5, 117.4, 5.0)}.items():
    portal(_e, *_to)
portal(254134, 517.3, 4237.3, 134.6, 4.0, credit=(97140, 115807))
portal(266828, *_HUB, credit=116644)
G.GO_TEMPLATE_FIXES[253144] = {"type": (5, "a teleporter without a destination: decoration"), "Data0": (0, "its spell is Legion's")}

# ---- 1. Nightfall (39985-42229) ---------------------------------------------------------------------------------------------
# 39986: Khadgar in Dalaran or in Meredil. The message plays and counts at once (the list of the source counted after the echo left).
put(114909, 7840, (1610.0, 4742.0, 138.9, 3.4), "Khadgar of 39986 and 39987 in Meredil", "39987 none")
put(98266, 7840, (1605.5, 4740.5, 138.9, 0.4), "the Arcane Anomaly of 39986 beside Khadgar", "39987 none")
only(98266, 0, [on(8, (193618,), 12, (98209, 3, 45000), "Arcane Anomaly - On Spellhit - Summon the echo of Thalyssra"),
                then(33, (98266,), "Arcane Anomaly - Linked - Quest Credit 'Magic Message'", 7)])
mark(98707, 7928, (1693.0, 4698.0, 136.2), 14, 40008, "The Only Way Out is Through")
template(99524, "her shield breaks in Legion when two keepers fall; here she is fought at once", unit_flags=ATTACKABLE)
only(99524, 0, [on(0, (3000, 5000, 12000, 15000), 11, (195787,), "Keeper Selentia - In Combat - Cast 'Forlorn Tears'")])
dies(99524, 115028, 40009)
template(111110, "Downfall's loot table has no row in any source", lootid=0)
# 40123: the bandage gives its credit over two more spells; the click itself is enough
add(99482, 0, [on(73, (), 33, (99482,), "First Arcanist Thalyssra - On Spellclick - Quest Credit 'The Nightborne Pact'", 7)], quest=40123)

# ---- 2. The Light Below, Kel'danath, the withered, the telemancer (40010-41138) --------------------------------------------
mark(113894, 8329, (2011.0, 4351.0, 164.9), 5, 40010, "Tapping the Leylines")
template(98555, "41760: Legion charms a beaten withered with the spellstone; here beating it counts", KillCredit2=112801)
portal(245925, 1975.1, 3560.8, 363.3, 4.6, credit=101542)
portal(246237, 2088.4, 3342.2, 280.2, 1.4, credit=101703)
for _e, _to in {245926: (2143.0, 3439.0, 658.8, 2.2), 245927: (1775.3, 3763.8, 268.6, 0.0), 245954: (1800.0, 3647.0, 304.1, 3.0),
                245942: (1975.1, 3560.8, 363.3, 4.6), 245932: (1975.1, 3560.8, 363.3, 4.6), 245948: (1975.1, 3560.8, 363.3, 4.6),
                245947: (2083.4, 3711.7, 454.4, 5.0), 245928: (1709.8, 3915.3, 168.2, 2.8), 245950: (1800.0, 3647.0, 304.1, 3.0)}.items():
    portal(_e, *_to)

# ---- 3. Masquerade, An Ancient Gift (41762-42230) ---------------------------------------------------------------------------
# 41989: the memorial calls Anarys' guard; when the guard falls, Anarys gives up
G.SMART_FIXES[(249697, 1)] = [_sr(0, 64, 33, "Lunastre Memorial - On Use - Quest Credit 'Blood of My Blood'", ep=(1,), ap=(114257,),
                                  tgt=7, gate=41989)]
add(249697, 1, [on(64, (1,), 12, (114357, 4, 120000, 1), "Lunastre Memorial - On Use - Summon Anarys", 7, xyz=(6.0, -6.0, 0.0, 2.3))],
    quest=41989, cond=[(NEAR, 114357, 60, 0, 1), (NEAR, 106173, 60, 0, 1)])
template(114357, "41989: an enemy", faction=HOSTILE, npcflag=0, gossip_menu_id=0)
bring(114357, "Anarys Lunastre as an enemy, 41989")
bring(106173, "Anarys Lunastre beaten, 41989")
dies(114357, 106239, 41989)
mark(107446, 7995, (2047.0, 5677.0, 86.2), 25, 42224, "Cloaked in Moonshade")
# 42227: nobody can walk from the sanctum to the catacombs, so Farodin takes the player there and out again
talk(107126, "Lead on, Valewalker. Into the tunnels.", 42227, counts(107126), goes(1881.5, 5478.5, -67.4, 3.9))
talk(107126, "Take me back into the tunnels.", 0, goes(1881.5, 5478.5, -67.4, 3.9), cond=((REWARDED, 42227), (REWARDED, 42230, 0, 0, 1)))
talk(107126, "Bring me back to the surface.", 0, goes(2044.0, 5688.0, 86.4, 2.0), cond=((23, 8160),))
add(108008, 0, [on(54, (), 29, (3, 90), "Night Elf Valewalker - Just Summoned - Follow", 23)])
mark(107918, 8160, (1878.0, 5472.0, -67.5), 20, 42227, "Into the Crevasse")

# ---- 4. The Waning Crescent (41877-42489) -----------------------------------------------------------------------------------
# 40947: the couriers do not notice the hand in their bag
template(106919, "40947: talked to, not stabbed: the blade is a spell of Legion", npcflag=1)
talk(106919, "<Quietly take the letters out of the courier's bag.>", 40947, (56, (137601, 1), 7, (), None),
     (41, (1500, 60), 1, (), None), cond=((ITEM, 137601, 3, 0, 1),))
# 40745: the basket, the guard who walks to Korine's house (the source's way points), the barrier
template(107474, "40745: a click hides the player", npcflag=1)
only(107474, 0, [on(64, (), 33, (107474,), "Conveniently Placed Basket - On Gossip Hello - Quest Credit 'Shift Change'", 7),
                 then(12, (107318, 3, 240000, 0, 0, 3), "Conveniently Placed Basket - Linked - Summon Guard Morgaine for this player", 7),
                 then(72, (), "Conveniently Placed Basket - Linked - Close Gossip", 7)])
put(107474, 7970, (534.0, 4078.0, 6.5), "the basket of 40745 where the guard's way begins", "40745 taken")
bring(107318, "Guard Morgaine of 40745, summoned for one player")
bring(108616, "Guard Morgaine as an enemy at the house, 40745")
click(250991, 40745, counts(107526))
template(107526, "a marker of 40745: only its script counts", flags_extra=TRIGGER)
G.SMART_FIXES[(107526, 0)] = _near("Korine's house", "Shift Change", 107318, 12)
put(107526, 8386, (741.0, 4200.0, 3.7), "marker of 40745 at Korine's house")
# 42722: the cages open without the orb of the guards
G.GO_TEMPLATE_FIXES[251190] = {"Data0": (43, "42722: the lock wants a control orb nobody drops")}
G.GO_TEMPLATE_FIXES[250991] = {"Data0": (43, "40745: the lock wants a key of Legion's own")}
for _e in (251034, 251035, 251046):
    G.GO_TEMPLATE_FIXES[_e] = {"Data0": (43, "42489: Legion's lock is read as Mining 850 here")}
for _e in (248055, 248064, 248065, 248114, 249023, 250552, 250609, 251499, 251506, 251507, 252219, 266138, 267065):
    G.GO_TEMPLATE_FIXES.setdefault(_e, {}).setdefault("Data0", (43, "its lock has no way a player of 3.3.5 can open it"))
for _e in (246757, 246758, 246759, 246761, 246762, 246833, 247389, 247390, 247392, 247393, 247394, 247395, 249697, 252219, 250379, 250380, 250381,
           250382):
    G.GO_TEMPLATE_FIXES.setdefault(_e, {})["Data10"] = (0, "a spell of Legion's own that no table here has")
click(251190, 42722, counts(108520), (45, (1, 1), 19, (108068, 6), None))
# 42486: Korine follows the player home (the source's follower); Verene waits in the tavern
put(107712, 8434, (373.0, 4001.0, 3.4, 5.5), "Verene in the tavern: the ender of 42486", "42486 !rew")
talk(108063, "Come, Korine. We are going home.", 42486, (134, (213948,), 7, (), None), goal=108063)
add(108075, 0, [on(38, (1, 1), 41, (6000,), "Korine - On Data Set - Despawn: she is home")])

# ---- 5. Blood and Wine, Statecraft, Growing Pains, A Change of Seasons (42828-43569) -----------------------------------------
# 42833: Margaux leads the tour and counts on the way; whoever loses Margaux finds the four places alone
for _e, _at in ((109241, (1467.7, 3550.8, 132.9)), (109242, (1440.0, 3482.6, 133.2)), (109243, (1372.8, 3420.4, 132.9)),
                (109244, (1480.9, 3425.2, 132.8))):
    mark(_e, 8149, _at, 18, 42833, "How It's Made: Arcwine")
template(109345, "42834: the drops fall here", flags_extra=TRIGGER)
G.SMART_FIXES[(109345, 0)] = [_sr(0, 1, 33, "Nightwell Spring Bunny - Every 3 s - Quest Credit 'Intense Concentration' within 6 yd",
                                  ep=(0, 0, 3000, 3000), ap=(109345,), tgt=17, tp=(0, 6))]
for _p in ((1494.0, 3457.0, 131.6), (1472.0, 3451.0, 131.6), (1482.0, 3460.0, 131.6)):
    put(109345, 8149, _p, "42834: a place where the drops fall", quest=42834)
mark(111945, 7970, (770.0, 3968.0, 7.3), 30, 43565, "Bring Home the Beacon")
mark(111946, 8385, (585.0, 3933.0, 7.1), 30, 43565, "Bring Home the Beacon")
mark(111947, 8384, (289.0, 3860.0, 7.4), 30, 43565, "Bring Home the Beacon")
# 43567: Legion plays a scenario; here Oculeth's portal takes the strike team there and back
talk(98548, "The strike team is ready. Open the portal to the conduit.", 43567, counts(113069), counts(113062), counts(113070))

# ---- 6. Insurrection, part one (45260-44756) ---------------------------------------------------------------------------------
add(114970, 0, [on(73, (), 33, (114970,), "Deline's Gondola - On Spellclick - Quest Credit 'Regroup'", 7),
                then(62, (MAP,), "Deline's Gondola - Linked - Teleport to the Terrace", 7, (), (508.5, 3759.0, 33.2, 0.9))], quest=38694)
template(114958, "44723: the sigil is a spell of Legion; a beaten one counts as well", KillCredit1=114965)
talk(114948, "I am ready. Take me to the captives.", 44725, counts(115066), goes(166.0, 5272.0, 1.4, 1.9))
add(115067, 0, _near("Silgryn", "Hostage Situation", 115067, 25))
for _e in (115258, 115259, 115260):
    add(_e, 0, [on(73, (), 33, (_e,), "Echo of Vanthir - On Spellclick - Quest Credit 'Essence Triangulation'", 7)], quest=44752)

# ---- 7. The army of the elves (45316-44740) ------------------------------------------------------------------------------------
needs(44834, (44831,), (41607,))
needs(44843, (44831,), (41607,))
needs(44844, (44831,), (41607,))
for _p in ((2676.5, 4765.0, 272.3), (2623.0, 4884.5, 247.3), (2592.0, 4900.0, 247.4), (2797.5, 4973.0, 199.9), (2741.0, 5070.0, 174.8),
           (2724.5, 5064.5, 174.8), (2801.0, 5136.5, 174.7), (2743.0, 5158.5, 175.2)):
    put(266121, 8221, _p, "44829: a weapon cache of the garrison", quest=44829, secs=60, kind="g")
# (the books of 44830 are spawns of source_7637.py: only then their loot comes along)
template(116257, "44790: an enemy", faction=HOSTILE)
talk(114909, "I am ready. Take me to Astravar Harbor.", 44738, counts(115255), goes(896.5, 3752.5, 98.4, 0.6))
mark(115255, 8395, (903.0, 3755.0, 98.3), 20, 44738, "Full Might of the Elves")

# ---- 8. The Nighthold's gates (44736-44719) ----------------------------------------------------------------------------------------
talk(115039, "Let us find out how the spell is held.", 44822, counts(115745))
mark(115578, 8431, (1230.5, 4211.0, -66.8), 14, 44832, "Scouting the Breach")
# 44833: Valtrois works at the ley line, the player keeps two attackers away
mark(116089, 8400, (2026.0, 3388.0, 162.7), 25, 44833, "The Seal's Power")
put(115371, 8400, (2024.5, 3386.5, 162.7, 1.0), "Valtrois at Kel'balor, 44833", "44833 taken")
talk(115371, "Begin. I will keep them away from you.", 44833, (12, (101784, 4, 120000, 1), 7, (), (8.0, 0.0, 0.5, 3.1)),
     (12, (101784, 4, 120000, 1), 7, (), (0.0, 8.0, 0.5, 4.7)), counts(116051), goal=116051, cond=((23, 8400),))
talk(115710, "Send us to Azsuna.", 44873, counts(115365), goes(1191.0, 5887.5, -10.5, 0.8))
talk(115710, "Valtrois and the withered are ready. Send me to the breach.", 44719, counts(115110), counts(115111),
     goes(1228.3, 4208.5, -66.7, 0.9))
talk(115366, "Send me back to Shal'Aran.", 0, goes(*_HUB))

# ---- side stories ----------------------------------------------------------------------------------------------------------------
# the withered in the ruins: Iadreth and Astoril (40401-40470)
mark(102014, 7840, (1257.0, 4722.0, 144.1), 30, 40424, "A Desperate Journey")
mark(102023, 7840, (1189.0, 4655.0, 125.3), 30, 40424, "A Desperate Journey")
mark(102631, 7840, (1163.0, 4560.0, 119.8), 20, 40424, "A Desperate Journey")
template(100381, "40470: Astoril betrays them: an enemy", faction=HOSTILE)
talk(100331, "Lead the way, Iadreth.", 40470, counts(100382), (12, (100381, 4, 120000, 1), 7, (), (6.0, 0.0, 0.5, 3.1)), goal=100381)
bring(100381, "Astoril as an enemy, 40470")
dies(100381, 100381, 40470)
mark(117669, 7928, (1722.0, 4612.0, 124.1), 40, 40470, "Quality of Life")
# Kyrtos calls what he cannot hold (40694, 42366): the menu's two options are the two rituals
for _o, _q, _foe, _credit_of in ((0, 40694, 115014, 101253), (1, 42366, 100047, 107224)):
    COND.append([15, 19152, _o, 0, 0, Q, 0, _q, 0, 0, 0, 0, 0, "", "Kyrtos - option %d only while quest %d is taken (DC)" % (_o, _q)])
    add(101076, 0, [on(62, (19152, _o), 72, (), "Kyrtos - On Gossip Option %d Selected - Close Gossip" % _o, 7),
                    then(12, (_foe, 4, 120000, 1), "Kyrtos - Linked - Summon the demon", 7, (), (6.0, 0.0, 0.5, 3.1))])
    dies(_foe, _credit_of, _q)
mark(117671, 7928, (1722.0, 4612.0, 124.1), 40, 42366, "The Bigger They Are, The Harder They Fel")
put(101434, 7844, (386.0, 5008.0, -87.7), "Grand Summoner Abraxeton of 40713; no source has a place", quest=40713, secs=120)
template(101434, "40713: an enemy", faction=HOSTILE)
# the Moon Guard (40963-41111)
put(101768, 8222, (2617.0, 4635.0, 259.1, 1.6), "Lothrius in the library until the last stand", "40970 !rew & 40971 !rew & 40972 none")
template(102242, "40971: the crystal is a spell of Legion; a beaten conjurer is overcharged", KillCredit2=111657)
# Jandvik (40927)
template(99866, "40927: an enemy", faction=HOSTILE)
add(99866, 0, [on(2, (0, 30), 33, (104319,), "Tidemistress Sashj'tar - At 30% Health - Quest Credit of 40927", 17, (0, 50), flags=1)])
# Irongrove Retreat and the menagerie
mark(103644, 7844, (314.0, 5045.0, -86.7), 25, 41140, "Search and Rescue!")
mark(108602, 7843, (1642.0, 5664.0, 44.8), 20, 41143, "Mglrgrs Of Our Grmlgrlr")
only(103511, 0,
     [on(10, (1, 5, 5000, 5000, 1), 33, (103511,), "Lost Feathermane Kitten - A player comes near - Quest Credit", 7),
      then(1, (0,), "Lost Feathermane Kitten - Linked - Say Line 0"),
      then(41, (2500, 45), "Lost Feathermane Kitten - Linked - Runs home, back in 45 s")])
G.SMART_FIXES[(103511, 0)][0]["gate"] = 41197
for _p in ((2428.0, 5390.0, 134.7), (2452.0, 5402.0, 133.0), (2460.0, 5425.0, 134.7), (2430.0, 5430.0, 133.6), (2445.0, 5445.0, 135.0),
           (2439.0, 5412.0, 136.4)):
    put(103511, 8231, _p, "41197: a lost kitten", quest=41197)
portal(247854, 0, 0, 0)
del G.SMART_FIXES[(247854, 1)]
click(247854, 41467, counts(106696), what="burned")
add(111062, 0, [on(73, (), 33, (111062,), "Su'esh - On Spellclick - Quest Credit 'Shalassic Park'", 7),
                then(33, (113701,), "Su'esh - Linked - Quest Credit 'Shalassic Park'", 7)], quest=43582)
# the jeweller's tomb: the thief follows (41915)
template(105918, "41915: Lespin, an enemy", faction=HOSTILE)
bring(105918, "Lespin, summoned at the tomb of 41915")
add(249345, 1, [on(64, (1,), 12, (105918, 4, 120000, 1), "Overlooked Crate - On Use - Summon Lespin", 7, xyz=(6.0, 0.0, 0.5, 3.1))],
    quest=41915, cond=[(PROGRESS, 41915, 0, 0), (NEAR, 105918, 40, 0, 1)])
dies(105918, 105918, 41915)
# ley line feeds
click(253071, 43588, counts(111955))

# ---- rares that Legion makes enemies only while a world quest runs, or by a script nobody has: enemies at any time
for _e in (104519, 104521, 104522, 105899, 110832, 111329, 112705, 112756, 112759, 112760):
    template(_e, "a rare: Legion makes it an enemy by script", faction=HOSTILE)
for _e in (112757, 112758):
    template(_e, "a rare in the city: Legion makes it an enemy by script", faction=2821)

# ---- who carries riders is not clicked: the rows are there for the riders, the flag comes back with them in the importer
_RIDES = {98862, 99791, 102216, 102217, 102360, 102712, 102744, 103089, 103497, 103866, 104220, 104821, 109056, 109780, 110650, 111664, 112009}
_templates = G.Import.creature_templates


def _no_ride(self):
    _templates(self)
    if self.zone == SURAMAR:
        for t in self.ct:
            if t["entry"] in _RIDES:
                t["npcflag"] &= ~0x01000000


G.Import.creature_templates = _no_ride

# ---- people without a reputation --------------------------------------------------------------------------------------------
# In Legion the standing says that these are friends; 3.3.5 has no slot left for one, and the bare faction rows make the Nightfallen
# and the citizens fair game and the Jandvik vrykul enemies. Quest givers, vendors and helpers become plain friends.
for _r in _DB.execute("SELECT DISTINCT t.entry, t.faction, t.npcflag FROM creature_template t JOIN creature c ON c.id = t.entry WHERE "
                      "c.zoneId = 7637 AND t.faction IN (1801, 2785, 2799, 2802, 2809, 2811, 2847)").fetchall():    # 2810: Calder and Eynar of 40907
    if _r["faction"] != 2847 or _r["npcflag"]:
        template(_r["entry"], "a friend: Legion says so with a reputation", faction=FRIEND)

add(103155, 0, [on(62, (19301, 4), 33, (102600,), "Arcanist Valtrois - On Gossip 'Let us begin.' - Quest Credit 'Leyline Feed examined'", 7),
                then(72, (), "Arcanist Valtrois - Linked - Close Gossip", 7)], quest=41138)
talk(98548, "<Feed Oculeth ancient mana.>", 44691, counts(98548), goal=98548)

# ---- the lessons of Valtrois: Legion counts achievements, here the feeds themselves
needs(44492, (43587,))
needs(44493, (44492, 43592), )
needs(44495, (44493, 43594), )

# ---- enemies one player has to beat ------------------------------------------------------------------------------------------
for _e, _times, _level, _why in ((110354, 3.0, 254, "43318: Coryn"), (115607, 3.5, 254, "44754: Thoramir"),
                                 (104359, 3.5, 253, "40336: Tidemistress Sashj'tar"), (107959, 3.0, 250, "42228: Orathiss"),
                                 (103089, 3.0, 254, "41097: Vorgos")):
    health(_e, _times, _level, _why)

# ---- levels -----------------------------------------------------------------------------------------------------------------
# A quest gets the tier of the place where its giver stands. Two do not fit: the story must be playable without side quests (work/walk.py:
# 249.9 at 40746), and Kyrtos asks for the demons of Felsoul Hold while it stands at the edge of the first tier.
QUEST_TIER = {40746: 1, 40625: 2, 40657: 2, 40683: 2, 40919: 2, 40642: 2, 40694: 2, 40713: 2, 42366: 2}
_tier_spawns = G.Import.tier_spawns


def tier_spawns(self):
    done = _tier_spawns(self)
    if self.zone == SURAMAR:
        self.q_tier.update({q: t for q, t in QUEST_TIER.items() if q in self.q_tier})
    return done


G.Import.tier_spawns = tier_spawns

# ---- held back ------------------------------------------------------------------------------------------------------------------------
_ARCWAY = (1516, "The Arcway: offered when the five-man is open; no chain waits for it")
G.QUEST_HOLD.update({42490: _ARCWAY, 42491: _ARCWAY,
                     44636: (SURAMAR, "the training of the withered is a scenario of its own in Legion"),
                     45372: (1530, "after the Nighthold: Thalyssra waits in the palace")})

_menus()
