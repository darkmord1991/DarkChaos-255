#!/usr/bin/env python3
"""Broken Isles: the looks of ONE zone into the test client K:/WoWDecompDark and the repo's tables. A zone goes in once.

    python legion_client_release.py <zone> stage      a stage of its own for the zone (needs the joint stage's final state), its rows
    python legion_client_release.py <zone> set        rows + files of exactly this zone, all checks           -> <stage>/set
    python legion_client_release.py 122005 set       rows of ours that the stage has with other values now (released_changed.csv); then dry, write
    python legion_client_release.py <zone> fix        a zone that is in already: its rows with what FILL says; then write
    python legion_client_release.py <zone> dry        what goes into which archive (reads the client, writes nothing there)
    python legion_client_release.py <zone> write      backup, client, read back, Custom/CSV DBC + Custom/DBCs, all under the lock
    python legion_client_release.py <zone> verify     reads everything back from the client again (new process); also: second run
    python legion_client_release.py <zone> back       puts the backups back (client archives and tables)
    python legion_client_release.py <zone> all        stage, set, dry; then write, once the client is free

What goes in: every creature and object look of the zone (models, textures, NPC skins, particle layers), NPC gear, sounds, the
spells its creatures and objects use with their visuals. A weapon a creature carries is looked up in our own Item table; only
one we lack would be added. Not in here: loot and quest items, factions, locks, vehicles, map rows and terrain, class ranks.
Rules: rows are only ever appended (a record of somebody else is never changed; a zone's own one only by `fix`), Spell.dbc with spell-dbc-append.py; the base is the
table that is in the client at that moment, and it has to be the repo's (else stop and look); only DarkChaos archives, the one
dc_mpq_layout.dest_for() names (INSTEAD: exceptions). No file the client has with other content is replaced, but for one case
(main session, 12-24): a model of tonight's terrain writes that lost a picture of its batches gives way to ours, which has all.
"""
import ctypes
import csv
import glob
import hashlib
import io
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import time
from collections import Counter, defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, "K:/Dark-Chaos/retroport_tools", "K:/Dark-Chaos/darkclient335/Tools/DarkChaosChecks",
                "K:/Dark-Chaos/wow.export-main/tools"]
import csv2wdbc  # noqa: E402
from dc_mpq_layout import dest_for, is_blizzard_archive  # noqa: E402
from dcchecks import chain as dcchain, mpq  # noqa: E402
from dcchecks.common import Config  # noqa: E402

JOINT = "K:/tmp/legion_step1"
ZONES = {7334: "Azsuna", 7502: "Dalaran", 7558: "Valsharah", 7503: "Highmountain", 7541: "Stormheim", 7637: "Suramar",
         1220: "WorldQuests", 122000: "WorldBosses", 122001: "SuramarInstances",       # legion_client_sets.py union
         122003: "LegionAssaults",
         122004: "SuramarAndRest", 122005: "RenewedRows"}                                                      # the same, part 1: what needs no instance
# patch-6 is 0.28 GB below 4 GiB since Azsuna (main session, 12-24): what the layout would put there goes into patch-5. Only names
# the client does not have yet are written, so the copy in patch-5 is the one that is read; and a later deploy by the layout into
# patch-6 still wins over it, which it would not over a copy in patch-7 to patch-9
INSTEAD = {"patch-6.MPQ": "patch-5.MPQ"}
CUSTOM = os.path.abspath(os.path.join(HERE, "..", "..", "..", ".."))
CSVS, DBCS = CUSTOM + "/CSV DBC", CUSTOM + "/DBCs"
CLIENT = "K:/WoWDecompDark"
DATA = CLIENT + "/Data"
LOCK = "K:/tmp/dc_shared_write.lock"
RT, WE = "K:/Dark-Chaos/retroport_tools/", "K:/Dark-Chaos/wow.export-main/tools/"
LAYERS, LAYERS_REPO = "wxl-particle-layers.tsv", CUSTOM + "/Client patches needed/_native/wxl-particle-layers.tsv"
RELEASED = HERE + "/client_released.json"
# a rehearsal: copies of the client's archives and of the repo's tables take the place of the real ones; no backups, nothing is noted
REHEARSAL = os.environ.get("LEGION_REHEARSAL", "")
if REHEARSAL:
    DATA, CSVS, DBCS = REHEARSAL + "/Data", REHEARSAL + "/repo/CSV DBC", REHEARSAL + "/repo/DBCs"
    LOCK, RELEASED, LAYERS_REPO = REHEARSAL + "/rehearsal.lock", REHEARSAL + "/repo/client_released.json", REHEARSAL + "/repo/" + LAYERS
# retail leaves these texture slots empty although the model draws something with them; our client would draw it white
FILL = {("CreatureDisplayInfo", "62741"): {"TextureVariation_1": "satyrskin_perotharn"},        # two triangles on his back
        ("CreatureDisplayInfo", "56187"): {"TextureVariation_1": "rabbitskin2_default"},        # an unseen helper (alpha 1 of 255)
        ("CreatureDisplayInfo", "64062"): {"TextureVariation_1": "rabbitskin2_default"},        # the same: controller and kill credit bunnies
        ("CreatureDisplayInfo", "880072"): {"TextureVariation_1": "rabbitskin2_default"},       # Legion's 21955, "Black Rook Rumble"
        ("CreatureDisplayInfo", "880038"): {"TextureVariation_1": "murloc2_green"}}             # Legion's 4: credit markers of Black Rook
FILL.update({("CreatureDisplayInfo", k): v for k, v in {
    "66323": {"TextureVariation_1": "bioworm2"}, "70251": {"TextureVariation_1": "bioworm2"},        # Legion's old model named it itself
    "46929": {"TextureVariation_2": "elitegryphonarmor"}, "62715": {"TextureVariation_2": "elitegryphonarmor"},      # our model wants it as the second
    "47166": {"TextureVariation_1": "elitegryphon", "TextureVariation_2": "elitegryphonarmor"},
    "885302": {"TextureVariation_1": "rabbitskin2_default"},        # Legion's 21955 again, as the Vault of the Wardens numbered it
    "52318": {"TextureVariation_1": "rabbitskin2_default"},                                             # an unseen helper
    "70172": {"TextureVariation_3": "nightborne_female_citizen_accessories_purple"}}.items()})          # as the others in these clothes
FILL["ItemDisplayInfo", "143838"] = {"ModelTexture_1": "dungeonrobe_dungeonrobe_c_04mage"}              # the client's name has no space
FILL["CreatureDisplayInfo", "69881"] = {"TextureVariation_1": "nightmaretentacleeye"}         # the Nightmare: 7.3.5's model named it itself
FILL["CreatureDisplayInfo", "66741"] = {"TextureVariation_1": "wrathofazshara1", "TextureVariation_2": "wrathofazshara2"}      # the boss of the Eye; so in today's retail row, Legion's model named them itself
FILL["CreatureDisplayInfo", "66364"] = {"TextureVariation_2": ""}         # withered: today's retail has no shine picture any more; empty as in map 2's rows 68062-68064
FILL["ItemDisplayInfo", "143986"] = {"ModelTexture_2": "shoulder_plate_allianceuprez_b_01"}     # Legion's row is empty, the model names it itself; without a name the client asks for ".blp"
FILL["GameObjectDisplayInfo", "17938"] = {"ModelName": "world\\khazmodan\\uldaman\\passivedoodads\\statues\\uldamanstonegiantstatue2.m2"}    # run_looks.py statue
# Azsuna went in before the particle colours came with the looks (run_looks.py colour_rows)
FILL.update({("CreatureDisplayInfo", k): {"ParticleColorID": v} for k, v in {
    "62180": "1953", "62261": "1953", "68732": "1953", "67552": "1667", "69191": "1667", "68603": "1666",
    "880032": "1830", "70355": "1645"}.items()})       # these two go in with the first write after 12-24, 01:15 (7334 fix, write)
LIMIT = 4.15e9          # an archive may hold 4 GiB (4.295e9); stop below it
# table, column pattern -> table it points at; "soft": a missing one only leaves a sound out
REFS = [("CreatureDisplayInfo", "ModelID", "CreatureModelData", 1), ("CreatureDisplayInfo", "SoundID", "CreatureSoundData", 1),
        ("CreatureDisplayInfo", "ExtendedDisplayInfoID", "CreatureDisplayInfoExtra", 1),
        ("CreatureDisplayInfo", "NPCSoundID", "NPCSounds", 1), ("CreatureDisplayInfo", "ParticleColorID", "ParticleColor", 1),
        ("CreatureModelData", "SoundID", "CreatureSoundData", 1), ("CreatureDisplayInfoExtra", r"NPCItemDisplay_\d+", "ItemDisplayInfo", 1),
        ("Item", "DisplayInfoID", "ItemDisplayInfo", 1), ("Spell", r"SpellVisualID_\d", "SpellVisual", 1),
        ("Spell", "SpellIconID|ActiveIconID", "SpellIcon", 1), ("Spell", "CastingTimeIndex", "SpellCastTimes", 1),
        ("Spell", "DurationIndex", "SpellDuration", 1), ("Spell", "RangeIndex", "SpellRange", 1),
        ("Spell", r"EffectRadiusIndex_\d", "SpellRadius", 1), ("Spell", "SpellMissileID", "SpellMissile", 0),
        ("SpellVisual", r".*Kit$", "SpellVisualKit", 1), ("SpellVisual", "MissileModel", "SpellVisualEffectName", 1),
        ("SpellVisual", "MissileMotion", "SpellMissileMotion", 1), ("SpellVisualKit", r".*Effect(_\d)?$", "SpellVisualEffectName", 1),
        ("SpellVisualKitModelAttach", "ParentSpellVisualKitID", "SpellVisualKit", 1),
        ("SpellVisualKitModelAttach", "SpellVisualEffectNameID", "SpellVisualEffectName", 1),
        ("SpellVisualKit", "SoundID", "SoundEntries", 0), ("CreatureSoundData", r"Sound(?!Impact|Footstep)\w+ID", "SoundEntries", 0),
        ("NPCSounds", r"SoundID_\d", "SoundEntries", 0)]


RENEW = 122005           # rows of ours (client_released.json, any zone) whose stage has other values now: changed in place, nothing else


def renew(_zone):
    """released_changed.csv of legion_client_rows.py -> the set of the renewed rows; rows only, and only ours"""
    out, ours = zone_stage(RENEW) + "/set", defaultdict(set)
    for tables_ in released().values():
        for t, ids in tables_.items():
            ours[t].update(map(str, ids))
    want = defaultdict(set)
    with open(JOINT + "/client_rows/released_changed.csv", encoding="utf-8", newline="") as fh:
        for r in csv.DictReader(fh):
            want[r["table"]].add(r["id"])
    shutil.rmtree(out, ignore_errors=True)
    os.makedirs(out + "/tree")
    open(out + "/layers.tsv", "w").close()
    for t, ids in sorted(want.items()):
        assert ids <= ours[t], (t, "not ours", sorted(ids - ours[t])[:5])
        head, now = read("%s/%s.csv" % (CSVS, t))
        staged = read("%s/client_rows/%s.csv" % (JOINT, t))[1]
        rows = {k: filled(t, head, staged[k]) for k in sorted(ids, key=int)}
        for k in list(rows):
            other = [(c, a, b) for c, a, b in zip(head, now[k], rows[k]) if a != b]
            print(t, k, other or "is in already")
            if not other:
                del rows[k]
        if rows:
            write("%s/rows/%s.csv" % (out, t), head, rows.values())
    return 0


def zone_stage(zone):
    return "K:/tmp/legion_step3/looks/rel_" + {1220: "worldquests", 122000: "worldbosses", 122001: "instances", 122003: "assaults", 122004: "part1", 122005: "renewed"}.get(zone, str(zone))


def read(path):
    with open(path, encoding="utf-8-sig", newline="") as fh:
        rows = [r for r in csv.reader(fh) if r]
    return rows[0], {r[0]: r for r in rows[1:]}


def write(path, head, rows):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", encoding="utf-8", newline="") as fh:
        w = csv.writer(fh, quoting=csv.QUOTE_ALL, lineterminator="\n")
        w.writerow(head)
        w.writerows(rows)


def norm(p):
    return p.replace("\\", "/").lower()


def m2name(p):
    p = norm(p)
    return p[:-4] + ".m2" if p.endswith((".mdx", ".mdl")) else p


def tool(*a, env=None):
    r = subprocess.run([sys.executable, "-B", "-X", "utf8", *map(str, a)], stdin=subprocess.DEVNULL, capture_output=True, text=True,
                       encoding="utf-8", errors="replace", env=env)
    return r.returncode, r.stdout + r.stderr


def patient(*a):
    """a tool that writes an archive: once more when somebody was just reading it (both steps can be repeated)"""
    for _n in range(6):
        code, text = tool(*a)
        if code == 0:
            break
        time.sleep(10)
    return code, text


def chain():
    return dcchain.Chain(mpq.StormLib(Config().get("stormlib")), DATA, "enUS")


def released():
    if os.path.exists(RELEASED):
        with open(RELEASED, encoding="utf-8") as fh:
            return json.load(fh)
    return {}


# ------------------------------------------------------------------ stage
def stage(zone):
    import _winapi
    assert str(zone) not in released(), "in the client already: its stage stays as it is"
    s = zone_stage(zone)
    for d in ("looks/dbc_rows", "looks/particles", "sounds", "visuals", "spells/stage/csv", "sql"):
        shutil.rmtree(s + "/" + d, ignore_errors=True)          # copies of an earlier run; the links below stay
    for d in ("looks/out", "looks/gear", "looks/particles", "sounds", "visuals", "out", "sql"):
        os.makedirs(s + "/" + d, exist_ok=True)
    for d in ("looks/models", "looks/bakes", "looks/heads", "looks/naga", "looks/chars", "looks/custom", "looks/db2", "db"):
        if not os.path.exists(s + "/" + d):
            _winapi.CreateJunction((JOINT + "/" + d).replace("/", "\\"), (s + "/" + d).replace("/", "\\"))
    for f in ("looks/client_inv.csv", "looks/out/p2_looks_%d.json" % zone, "looks/out/p2_looks_%d.md" % zone, "out/p2_looks_map.json",
              "out/staged_ids.json", "sounds/map.json", "sounds/plan.json", "sounds/voice_lines.json", "visuals/layer_rows.tsv",
              "looks/particles/wxl-particle-layers.azsuna.tsv"):
        if os.path.exists(s + "/" + f):
            os.remove(s + "/" + f)
        shutil.copyfile(JOINT + "/" + f, s + "/" + f)
    env = dict(os.environ, LEGION_STAGE=s)
    for step in (["gear"], ["gen", "--write"]):
        code, text = tool(HERE + "/run_looks.py", *step, env=env)
        print("\n".join(x for x in text.splitlines() if x.startswith(("Problems", "- display", "- extra", "Mapped"))) or text[-600:])
        assert code == 0, text[-2000:]
    spells(zone, s)
    parts(zone, s)


def zone_spells(zone):
    """what the zone's import names (out/spell_needs, legion_spells.py) and what these spells trigger, as far as it is staged"""
    head, rows = read(JOINT + "/spells/stage/csv/Spell.csv")
    with open("%s/out/spell_needs/missing_spells_%d.csv" % (JOINT, zone), encoding="utf-8", newline="") as fh:
        queue = [r["spell"] for r in csv.DictReader(fh)]
    more = zone_stage(zone) + "/spell_ids.more.txt"             # ids the main session wants besides
    if os.path.exists(more):
        with open(more, encoding="utf-8") as fh:
            queue += [x.strip() for x in fh if x.strip()]
    cols, out = [i for i, c in enumerate(head) if c.startswith("EffectTriggerSpell_")], set()
    while queue:
        k = queue.pop()
        if k in rows and k not in out:
            out.add(k)
            queue += [rows[k][i] for i in cols]
    return out


def zone_texts(zone):
    """({(creature, group, id)}, {sound}) of the zone's creature_text"""
    keys, sounds = set(), set()
    for p in glob.glob("%s/sql/%s/07_*.sql" % (JOINT, ZONES[zone])):
        if "revert" in p:
            continue
        with open(p, encoding="utf-8") as fh:
            for x in re.findall(r"INSERT INTO `creature_text` [^\n]*VALUES\n(.*?);\n", fh.read(), re.S):
                for m in re.finditer(r"^\((\d+),\s*(\d+),\s*(\d+),'(?:[^'\\]|\\.|'')*',([^']*),'", x, re.M):
                    keys.add(tuple(map(int, m.groups()[:3])))
                    sounds.add(m.group(4).split(",")[5].strip())        # Type, Language, Probability, Emote, Duration, Sound
    return keys, sounds - {"0"}


def parts(zone, s):
    """of the joint stage's sounds and spell visuals the rows and files this zone reaches: from its looks, models, texts, spells"""
    pool, heads, where, got = {}, {}, {}, defaultdict(set)
    for part in ("sounds", "visuals"):
        for p in glob.glob("%s/%s/dbc_rows/*.csv" % (JOINT, part)):
            t = os.path.basename(p)[:-4]
            heads[t], pool[t] = read(p)
            where[t] = part
    col = {t: {c: i for i, c in enumerate(h)} for t, h in heads.items()}
    for t in ("CreatureDisplayInfo", "CreatureModelData", "Spell"):
        heads[t], pool[t] = read(s + ("/spells/stage/csv/" if t == "Spell" else "/looks/dbc_rows/") + t + ".csv")
        col[t] = {c: i for i, c in enumerate(heads[t])}
    kids, steps, queue = defaultdict(list), defaultdict(list), []
    for k, r in pool["SpellVisualKitModelAttach"].items():
        kids[r[col["SpellVisualKitModelAttach"]["ParentSpellVisualKitID"]]].append(k)
    for k, r in pool["FootstepTerrainLookup"].items():
        steps[r[col["FootstepTerrainLookup"]["CreatureFootstepID"]]].append(k)

    def want(t, k):
        k = k.split(".")[0]
        if k in pool.get(t, {}) and k not in got[t]:
            got[t].add(k)
            queue.append((t, k))
    links = [(t, re.compile(pat), to) for t, pat, to, _h in REFS if to in where] + [
        ("CreatureSoundData", re.compile(r"(Sound(?!Footstep).*|CustomAttack_\d|LoopSound|BirthSound|SpellCastDirectedSound|SubmergeS.*|SubmergedS.*)"), "SoundEntries"),
        ("CreatureSoundData", re.compile("NPCSoundID"), "NPCSounds"), ("CreatureSoundData", re.compile("CreatureSoundDataIDPet"), "CreatureSoundData"),
        ("SpellVisual", re.compile("MissileSound|AnimEventSoundID"), "SoundEntries"), ("FootstepTerrainLookup", re.compile("SoundID|SoundIDSplash"), "SoundEntries")]
    for t in ("CreatureDisplayInfo", "CreatureModelData", "Spell"):
        for k in pool[t]:
            want(t, k)
    keys, sounds = zone_texts(zone)
    with open(s + "/sounds/plan.json", encoding="utf-8") as fh:
        plan = json.load(fh)
    with open(s + "/sounds/voice_lines.json", encoding="utf-8") as fh:
        spoken = {str(x["kit"]) for x in json.load(fh)["one_voice"] if (x["creature"], x["group"], x["id"]) in keys}
    models = set()
    for t, c in (("CreatureModelData", "ModelName"), ("GameObjectDisplayInfo", "ModelName")):
        h, rows = read(s + "/looks/dbc_rows/%s.csv" % t)
        models |= {m2name(r[h.index(c)]) for r in rows.values()}
    played = {k for k, w in plan["events"].items() if models & set(w)}
    for k in sounds | spoken | played:                   # Legion's number, or the one our row got
        x = plan["kits"].get(k, {})
        for i in {k, str(x.get("id", 0)), str(x.get("once_id", 0))}:
            want("SoundEntries", i)
    while queue:
        t, k = queue.pop()
        r = pool[t][k]
        for name, pat, to in links:
            if name == t:
                for c, i in col[t].items():
                    if pat.fullmatch(c):
                        want(to, r[i])
        if t == "SpellVisualKit":
            for x in kids[k]:
                want("SpellVisualKitModelAttach", x)
        if t == "CreatureSoundData":
            for x in steps[r[col[t]["SoundFootstepID"]]]:
                want("FootstepTerrainLookup", x)
    for t, part in sorted(where.items()):
        write("%s/%s/dbc_rows/%s.csv" % (s, part, t), heads[t], [pool[t][k] for k in sorted(got[t], key=int)])
        print("%-28s %5d of %5d staged" % (t, len(got[t]), len(pool[t])))
    # files: the sounds of the kits; the spell models with their skins, animations and pictures
    have, lost, files = {}, [], set()
    for part in ("sounds", "visuals"):
        for d, _s, fs in os.walk("%s/%s/client" % (JOINT, part)):
            for f in fs:
                have[norm(os.path.relpath(os.path.join(d, f), "%s/%s/client" % (JOINT, part)))] = part, os.path.join(d, f)
    c = col["SoundEntries"]
    for k in got["SoundEntries"]:
        r = pool["SoundEntries"][k]
        base = norm(r[c["DirectoryBase"]]).rstrip("/")
        files |= {(base + "/" if base else "") + norm(r[c["File_%d" % n]]) for n in range(1, 11) if r[c["File_%d" % n]]}
    stems = defaultdict(list)
    for n in have:
        stems[re.sub(r"(\d\d\.skin|\d{4}-\d\d\.anim|\.m2)$", "", n)].append(n)
    for k in got["SpellVisualEffectName"]:
        m = m2name(pool["SpellVisualEffectName"][k][col["SpellVisualEffectName"]["FileName"]])
        if m in have:
            files |= {m} | set(stems[m[:-3]]) | set(m2_textures(have[m][1]))
    n = Counter()
    for f in sorted(files):
        if f in have:
            to = "%s/%s/client/%s" % (s, have[f][0], f)
            os.makedirs(os.path.dirname(to), exist_ok=True)
            os.link(have[f][1], to)
            n[have[f][0]] += 1
        else:
            lost.append(f)                              # in the client already, or nowhere: `set` looks
    print("files:", dict(n), "not staged:", len(lost))


def spells(zone, s):
    """the spells of this zone alone: which ones says the zone's own list, the rows are the joint stage's"""
    want = zone_spells(zone)
    with open(s + "/spell_ids.txt", "w", encoding="utf-8", newline="\n") as fh:           # one id a line, for the release's SQL too
        fh.writelines(k + "\n" for k in sorted(want, key=int))
    src, dst = JOINT + "/spells/stage/csv/", s + "/spells/stage/csv/"
    shared = {}
    for t in ("Spell", "SpellIcon", "SpellCastTimes", "SpellDuration"):
        shared[t] = read("%s/%s.csv" % (CSVS, t))
    head, rows = read(src + "Spell.csv")
    lost = sorted(want - set(rows) - set(shared["Spell"][1]))
    assert not lost, ("spells without a row", lost[:20])
    mine = [rows[k] for k in sorted(want, key=int) if k not in shared["Spell"][1]]
    v, late = head.index("SpellVisualID_1"), 0              # the visuals of today: the joint Spell.csv has them once legion_spells.py ran again
    with open(JOINT + "/visuals/spell_visual_map.csv", encoding="utf-8", newline="") as fh:
        shown = {r["SpellID"]: r["SpellVisualID_1"] for r in csv.DictReader(fh)}
    for r in mine:
        late += shown.get(r[0], r[v]) != r[v]
        r[v] = shown.get(r[0], r[v])
    write(dst + "Spell.csv", head, mine)
    print("spells", len(mine), "| visuals the joint Spell.csv does not have yet (run legion_spells.py):", late)
    for t, cols in (("SpellIcon", ("SpellIconID", "ActiveIconID")), ("SpellCastTimes", ("CastingTimeIndex",)), ("SpellDuration", ("DurationIndex",))):
        need = {r[head.index(c)] for r in mine for c in cols} - {"0", ""} - set(shared[t][1])
        h, have = read(src + t + ".csv")
        assert need <= set(have), (t, sorted(need - set(have))[:10])
        write(dst + t + ".csv", h, [have[k] for k in sorted(need, key=int)])
        print(t, len(need))


# ------------------------------------------------------------------ set
def equipment(zone):
    """{item: creatures} of creature_equip_template"""
    out = defaultdict(set)
    for p in glob.glob("%s/sql/%s/*.sql" % (JOINT, ZONES[zone])):
        if "revert" in p or os.path.basename(p).startswith("undo"):
            continue
        with open(p, encoding="utf-8") as fh:
            for b in re.findall(r"INSERT INTO `creature_equip_template` [^\n]*VALUES\n(.*?);\n", fh.read(), re.S):
                for m in re.finditer(r"^\((\d+),\d+,(\d+),(\d+),(\d+)", b, re.M):
                    for i in m.groups()[1:]:
                        if i != "0":
                            out[i].add(m.group(1))
    return out


def m2_textures(path):
    with open(path, "rb") as fh:
        d = fh.read()
    n, o = struct.unpack_from("<II", d, 0x50)
    out = []
    for i in range(n):
        kind, _f, k, at = struct.unpack_from("<4I", d, o + 16 * i)
        name = d[at:at + k].split(b"\0")[0].decode("latin1") if k > 1 else ""
        if kind == 0 and name:
            out.append(norm(name))
    return out


def slots(model, skin, shown, which=(11, 12, 13)):
    """the texture slots a model leaves to the row (11, 12, 13) and draws with; shown = the row's CreatureGeosetData: a group
    with a number shows only the part of this number (0: every part)"""
    n, o = struct.unpack_from("<II", model, 0x50)
    kinds = [struct.unpack_from("<I", model, o + 16 * i)[0] for i in range(n)]
    n, o = struct.unpack_from("<II", model, 0x80)
    combos = struct.unpack_from("<%dH" % n, model, o)
    n, o = struct.unpack_from("<II", skin, 0x24)
    out, at = set(), struct.unpack_from("<I", skin, 0x20)[0]
    for i in range(n):
        q = struct.unpack_from("<BbHHHhHHHHHHH", skin, o + 24 * i)
        group, part = divmod(struct.unpack_from("<H", skin, at + 48 * q[3])[0], 100)
        if 0 < group < 9 and (shown >> 4 * (group - 1) & 15) not in (0, part):
            continue
        out |= {kinds[combos[k]] for k in range(q[9], min(q[9] + min(q[8], 2), len(combos))) if combos[k] < len(kinds)}
    return out & set(which)


def pictures(skin):
    n, o = struct.unpack_from("<II", skin, 0x24)
    return [min(struct.unpack_from("<BbHHHhHHHHHHH", skin, o + 24 * i)[8], 3) for i in range(n)]


def terrains():
    """the files the terrain helper's writes brought: nothing older lies under these names"""
    out = set()
    for p in glob.glob("K:/tmp/legion_step3/terrain/client_release/*/installed*/ship.txt"):
        with open(p, encoding="utf-8") as fh:
            out |= {norm(x.split("\t")[0]) for x in fh.read().splitlines() if x}
    return out


def swap(zone, names, baked, ch):
    """our files of a model instead of the client's poorer ones -> set/replace; every one must come from a terrain write"""
    root, lines, brought = zone_stage(zone) + "/set/replace", [], terrains()
    for m in sorted(names):
        d, f = m.rsplit("/", 1)
        for x in sorted(os.listdir(baked + d)):
            if x.lower() != f and not re.fullmatch(re.escape(f[:-3]) + r"\d\d\.skin", x.lower()):
                continue
            n, old = d + "/" + x.lower(), ch.read((d + "/" + x).replace("/", "\\"))
            with open(baked + d + "/" + x, "rb") as fh:
                if old == fh.read():
                    continue
            assert old is None or n in brought, ("not from a terrain write", n)
            os.makedirs(root + "/tree/" + d, exist_ok=True)
            os.link(os.path.realpath(baked + d + "/" + x), root + "/tree/" + n)
            lines.append("%s\t%s\t%s\n" % (n, ch.locate(m.replace("/", "\\"))[0], hashlib.sha256(old).hexdigest() if old else "new"))
    os.makedirs(root, exist_ok=True)
    with open(root + "/list.tsv", "w", encoding="utf-8", newline="\n") as fh:
        fh.writelines(lines)
    return len(lines)


def swaps(zone):
    """[(name in the client, our file, its archive, sha of what it replaces)]"""
    root, out = zone_stage(zone) + "/set/replace", []
    if os.path.exists(root + "/list.tsv"):
        with open(root + "/list.tsv", encoding="utf-8") as fh:
            for x in fh.read().splitlines():
                n, a, old = x.split("\t")
                assert not is_blizzard_archive(a) and a != "patch-6.MPQ", (n, a)
                out.append((n.replace("/", "\\"), root + "/tree/" + n, a, old))
    return out


def filled(t, head, r):
    more = FILL.get((t, r[0]))
    return [more.get(c, v) for c, v in zip(head, r)] if more else r


def fix(zone):
    """a released zone's own rows once more, with FILL; `write` then changes just these records"""
    assert str(zone) in released(), "not in the client yet: use set"
    for t in {t for t, _i in FILL}:
        p = "%s/set/rows/%s.csv" % (zone_stage(zone), t)
        head, rows = read(p)
        now = {k: filled(t, head, r) for k, r in rows.items()}
        print(t, "changed:", [k for k in rows if rows[k] != now[k]])
        write(p, head, now.values())
        if t == "CreatureDisplayInfo":                      # the colours these rows name and nobody has
            import run_looks
            i, (h, have) = head.index("ParticleColorID"), read(CSVS + "/ParticleColor.csv")
            mine = "%s/set/rows/ParticleColor.csv" % zone_stage(zone)
            old = read(mine)[1] if os.path.exists(mine) else {}
            lack = sorted({r[i] for r in now.values()} - {"0"} - set(have) - set(old), key=int)
            if lack:
                write(mine, h, list(old.values()) + [run_looks.colours()[int(k)] for k in lack])
                print("ParticleColor new:", lack)
    lst = zone_stage(zone) + "/swap_models.json"            # Azsuna: found after its write; a later zone finds them in `set`
    if os.path.exists(lst) and not os.path.exists(zone_stage(zone) + "/set/replace/list.tsv"):
        with open(lst, encoding="utf-8") as fh:
            ch = chain()
            print("files to replace:", swap(zone, json.load(fh), zone_stage(zone) + "/looks/models/baked/", ch))
            ch.close()
    return 0


def make_set(zone):
    if str(zone) in released():
        raise SystemExit("%s is in the client already; its set stays as it is (use fix)" % ZONES[zone])
    s, bad, note = zone_stage(zone), [], []
    out = s + "/set"
    shutil.rmtree(out, ignore_errors=True)
    ch = chain()
    names = set()
    for label, _p, _h in ch.archives:
        names |= {norm(n) for n in ch.listfile(label)}
    shared, new = {}, {}

    def table(t):
        if t not in shared:
            shared[t] = read("%s/%s.csv" % (CSVS, t)) if os.path.exists("%s/%s.csv" % (CSVS, t)) else ([], {})
        return shared[t]

    def take(t, head, rows, part):
        if [c.lower() for c in head] != [c.lower() for c in table(t)[0]]:
            bad.append("%s of %s: other columns than Custom/CSV DBC" % (t, part))
            return
        for r in rows:
            r = filled(t, head, r)
            have = table(t)[1].get(r[0])
            if have is not None:
                if have != r and part != "whole table":
                    bad.append("%s %s: the id is taken in Custom/CSV DBC" % (t, r[0]))
            elif r[0] in new.setdefault(t, {}) and new[t][r[0]] != r:
                bad.append("%s %s: two parts want it" % (t, r[0]))
            else:
                new[t][r[0]] = r
    for part, folder in (("looks", "/looks/dbc_rows"), ("sounds", "/sounds/dbc_rows"), ("visuals", "/visuals/dbc_rows"), ("spells", "/spells/stage/csv"),
                         ("items", "/items/dbc_rows")):          # items: only legion_client_sets.py makes that folder
        for p in sorted(glob.glob(s + folder + "/*.csv")):
            t = os.path.basename(p)[:-4]
            h, rows = read(p)
            take(t, h, rows.values(), part)
    # skin colours and hair colours that this zone's looks name
    eh, extras = table("CreatureDisplayInfoExtra")[0], new.get("CreatureDisplayInfoExtra", {})
    col = {c: i for i, c in enumerate(eh)}
    used = {(r[col["DisplayRaceID"]], r[col["DisplaySexID"]], "0", "0", r[col["SkinID"]]) for r in extras.values()}
    used |= {(r[col["DisplayRaceID"]], r[col["DisplaySexID"]], "3", r[col["HairStyleID"]], r[col["HairColorID"]]) for r in extras.values()}
    ch_, rows = read(s + "/looks/custom/CharSections.csv")
    cc = [ch_.index(c) for c in ("RaceID", "SexID", "BaseSection", "VariationIndex", "ColorIndex")]
    take("CharSections", ch_, [r for r in rows.values() if tuple(r[i] for i in cc) in used], "custom")
    # weapons and shields
    eq, (ih, items) = equipment(zone), table("Item")
    lack = sorted((i for i in eq if i not in items), key=int)
    if lack:
        h, rows = read(JOINT + "/dbc_closure/stage/csv/Item.csv")
        dh, displays = read(JOINT + "/dbc_closure/stage/csv/ItemDisplayInfo.csv")
        take("Item", h, [rows[i] for i in lack if i in rows], "weapons")
        need = {rows[i][h.index("DisplayInfoID")] for i in lack if i in rows} - set(table("ItemDisplayInfo")[1])
        take("ItemDisplayInfo", dh, [displays[d] for d in need if d in displays], "weapons")
        gone = [i for i in lack if i not in rows]
        if gone:
            note.append("weapons without any Item row (nothing is drawn): %s" % gone)
    note.append("weapons and shields carried: %d, of them our own server's items: %d" % (len(eq), len(eq) - len(lack)))
    # references
    checked = 0
    for t, pat, to, hard in REFS:
        if t not in new or not table(to)[0]:
            continue
        lost = Counter()
        for i, c in enumerate(table(t)[0]):
            if re.fullmatch(pat, c):
                for r in new[t].values():
                    v = r[i].split(".")[0]
                    if v in ("", "0", "4294967295") or v.startswith("-"):
                        continue
                    checked += 1
                    if v not in table(to)[1] and v not in new.get(to, {}):
                        lost[v] += 1
        if lost:
            (bad if hard else note).append("%s.%s -> %s: %d numbers without a row: %s" % (t, pat, to, len(lost), sorted(lost)[:12]))
    # files
    files, why, kept, other, poorer = {}, {}, set(), [], set()

    def ship(name, src, reason):
        name = norm(name)
        if name in files:
            return
        if name in names:
            old = ch.read(name.replace("/", "\\"))
            with open(src, "rb") as fh:
                if old == fh.read():
                    return
            if old is not None:
                other.append(name)
                return
        files[name] = src
        why[name] = reason

    baked, seen, brought, elder = s + "/looks/models/baked/", {}, terrains(), []
    for d, _s, fs in os.walk(baked):
        seen[norm(os.path.relpath(d, baked))] = {f.lower() for f in fs}

    def texture(name, reason):
        d, f = name.rsplit("/", 1) if "/" in name else (".", name)
        if name in names:
            return
        if f in seen.get(d, ()):
            ship(name, baked + name, reason)
        else:
            bad.append("texture nowhere: %s (%s)" % (name, reason))

    def model(name, reason):
        d, f = name.rsplit("/", 1)
        if f in seen.get(d, ()):
            stem = f[:-3]
            if name in names:               # the terrain's: the same model, only written with the combiner flag
                kept.add(name)
                old = ch.read(name.replace("/", "\\"))
                with open(baked + name, "rb") as fh:
                    mine = fh.read()
                if [struct.unpack_from("<I", old, k)[0] for k in (0x1C, 0x2C, 0x3C, 0x50, 0x128)] != [
                        struct.unpack_from("<I", mine, k)[0] for k in (0x1C, 0x2C, 0x3C, 0x50, 0x128)]:
                    bad.append("the client has another model of this name: " + name)
                theirs = ch.read((name[:-3] + "00.skin").replace("/", "\\"))
                with open(baked + name[:-3] + "00.skin", "rb") as fh:
                    mine = pictures(fh.read())
                if theirs is None or any(a < b for a, b in zip(pictures(theirs), mine)):
                    (poorer.add if name in brought else elder.append)(name)
                for x in seen[d]:
                    if re.fullmatch(re.escape(stem) + r"\d{4}-\d\d\.anim", x):
                        ship(d + "/" + x, baked + d + "/" + x, reason)
                for x in m2_textures(baked + name):
                    texture(x, name)
                return
            for x in sorted(seen[d]):
                if x == f or re.fullmatch(re.escape(stem) + r"(\d\d\.skin|\d{4}-\d\d\.anim)", x):
                    ship(d + "/" + x, baked + d + "/" + x, reason)
            for x in m2_textures(baked + name):
                texture(x, name)
        elif name not in names:
            bad.append("model nowhere: %s (%s)" % (name, reason))
    mh, models = table("CreatureModelData")
    path_of = {k: m2name(r[mh.index("ModelName")]) for x in (models, new.get("CreatureModelData", {})) for k, r in x.items()}
    for k in new.get("CreatureModelData", {}):
        model(path_of[k], "CreatureModelData %s" % k)
    dh = table("CreatureDisplayInfo")[0]
    for k, r in new.get("CreatureDisplayInfo", {}).items():
        folder = path_of[r[dh.index("ModelID")]].rsplit("/", 1)[0]
        for c in ("TextureVariation_1", "TextureVariation_2", "TextureVariation_3"):
            if r[dh.index(c)]:
                texture(norm("%s/%s.blp" % (folder, r[dh.index(c)])), "display %s" % k)
    empty = {}
    for k, r in new.get("CreatureDisplayInfo", {}).items():
        p, shown = path_of[r[dh.index("ModelID")]], int(r[dh.index("CreatureGeosetData")]) & 0xFFFFFFFF
        if (p, shown) not in empty:
            x = []
            for n in (p, p[:-3] + "00.skin"):
                if n in files:
                    with open(files[n], "rb") as fh:
                        x.append(fh.read())
                else:
                    x.append(ch.read(n.replace("/", "\\")))
            empty[p, shown] = slots(*x, shown) if all(x) else set()
        lack = [q for q in sorted(empty[p, shown]) if not r[dh.index("TextureVariation_%d" % (q - 10))]]
        if lack and r[dh.index("ExtendedDisplayInfoID")] == "0":
            bad.append("display %s: %s draws with texture slot %s, which is empty (white in the client): FILL" % (k, p, lack))
    gh = table("GameObjectDisplayInfo")[0]
    for k, r in new.get("GameObjectDisplayInfo", {}).items():
        p = m2name(r[gh.index("ModelName")])
        if p.endswith(".wmo"):
            if p not in names:
                bad.append("object %s: %s is not in the client" % (k, p))
        else:
            model(p, "object %s" % k)
    for k, r in extras.items():
        n = r[col["BakeName"]]
        src = s + "/looks/bakes/stage/textures/BakedNpcTextures/" + n
        if n and os.path.exists(src):
            ship("textures/bakednpctextures/" + n, src, "look %s" % k)
        elif n and "textures/bakednpctextures/" + n.lower() not in names:
            bad.append("skin nowhere: %s (look %s)" % (n, k))
    for r in new.get("CharSections", {}).values():
        for c in ("TextureName_1", "TextureName_2", "TextureName_3"):
            p = norm(r[ch_.index(c)])
            if p and p not in names:
                src = [q for q in (s + "/looks/custom/stage/" + r[ch_.index(c)].replace("\\", "/"),) if os.path.exists(q)]
                if src:
                    ship(p, src[0], "CharSections %s" % r[0])
                else:
                    bad.append("skin picture nowhere: %s (CharSections %s)" % (p, r[0]))
    item_files(new, table, names, bad, note, ch)
    for part, root in (("spell visual", s + "/visuals/client"), ("sound", s + "/sounds/client"), ("icon", JOINT + "/spells/stage/client"),
                       ("item picture", s + "/items/client")):
        icons = {norm(r[1]) + ".blp" for r in new.get("SpellIcon", {}).values()}
        for d, _s, fs in os.walk(root):
            for f in fs:
                p = norm(os.path.relpath(os.path.join(d, f), root))
                if part != "icon" or p in icons:
                    ship(p, os.path.join(d, f), part)
    for r in new.get("SpellIcon", {}).values():
        p = norm(r[1]) + ".blp"
        if p not in names and p not in files:
            bad.append("icon nowhere: %s" % p)
    eh_ = table("SpellVisualEffectName")[0]
    for k, r in new.get("SpellVisualEffectName", {}).items():
        p = m2name(r[eh_.index("FileName")])
        if p and p not in names and p not in files:
            bad.append("spell model nowhere: %s (SpellVisualEffectName %s)" % (p, k))
    sh = table("SoundEntries")[0]
    quiet = Counter()
    for k, r in new.get("SoundEntries", {}).items():
        base = norm(r[sh.index("DirectoryBase")]) if "DirectoryBase" in sh else ""
        for i, c in enumerate(sh):
            if re.fullmatch(r"File_?\d+", c) and r[i]:
                p = (base.rstrip("/") + "/" if base else "") + norm(r[i])
                if p not in names and p not in files:
                    quiet[k] += 1
    if quiet:
        note.append("sound files nowhere (silent): %d of %d kits: %s" % (sum(quiet.values()), len(quiet), sorted(quiet)[:10]))
    # particle layers of the models that go in
    here = {n.replace("/", "\\") for n in set(files) | kept if n.endswith(".m2")}
    have = {x.split("\t")[0].lower() for x in ch.read(LAYERS).decode("utf-8").splitlines()}
    layers = []
    for p in (s + "/looks/particles/wxl-particle-layers.azsuna.tsv", s + "/visuals/layer_rows.tsv"):
        with open(p, encoding="utf-8") as fh:
            for x in fh.read().splitlines():
                m = x.split("\t")[0].lower()
                if m in here and m not in have:
                    layers.append(x)
    layers = list(dict.fromkeys(layers))
    if poorer:
        note.append("models of a terrain write that lack a picture ours has, replaced by ours: %d (%d files): %s" % (
            len(poorer), swap(zone, poorer, baked, ch), sorted(poorer)))
    if elder:
        note.append("models older than tonight that lack a picture ours has, left as they are: %d: %s" % (len(elder), sorted(elder)))
    ch.close()
    note.append("object models the client has already (kept): %d; other files it has with other content (kept): %d, of them models %s" % (
        len(kept), len(other), sorted(n for n in other if n.endswith(".m2"))))
    for n, src in files.items():
        os.makedirs(os.path.dirname(out + "/tree/" + n), exist_ok=True)
        os.link(os.path.realpath(src), out + "/tree/" + n)
    for t, rows in new.items():
        if rows:
            write("%s/rows/%s.csv" % (out, t), table(t)[0], [rows[k] for k in sorted(rows, key=int)])
    with open(out + "/client_inv.csv", "w", encoding="utf-8", newline="\n") as fh:      # the client as it is now, for legion_model_check.py
        fh.write("archive;path;size\n" + "".join(";%s;0\n" % n for n in sorted(names)))
    with open(out + "/layers.tsv", "w", encoding="utf-8", newline="\n") as fh:
        fh.writelines(x + "\n" for x in layers)
    kinds = Counter(n.rsplit(".", 1)[-1] for n in files)
    lines = ["# %s: what goes into the test client" % ZONES[zone], "",
             "Files %d, %.1f MB: %s" % (len(files), sum(os.path.getsize(x) for x in files.values()) / 1e6, dict(kinds)),
             "Particle layer rows %d for %d models" % (len(layers), len({x.split("\t")[0] for x in layers})), "", "| Table | New rows |", "|---|---|"]
    lines += ["| %s | %d |" % (t, len(r)) for t, r in sorted(new.items()) if r]
    lines += ["", "References checked: %d" % checked, "", "Notes:"] + ["- " + x for x in note] + ["", "Faults: %d" % len(bad)] + ["- " + x for x in bad]
    with open(out + "/set.md", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(lines) + "\n")
    print("\n".join(lines[:60]) + ("\n... %d lines more" % (len(lines) - 60) if len(lines) > 60 else ""))
    _code, text = tool(HERE + "/legion_model_check.py", out + "/tree", env=dict(os.environ, LEGION_CLIENT_INV=out + "/client_inv.csv"))
    with open(out + "/model_check.txt", "w", encoding="utf-8", newline="\n") as fh:
        fh.write(text)
    print("models:", [x for x in text.splitlines() if "own checks" in x])
    from dc_m2_sequence_bounds_repair import check_tree         # dc_mpq_deploy.py refuses such a tree, in the middle of a write
    flat = check_tree(out + "/tree")
    if flat:
        print("Faults: models with an animation whose bounds are zero:", flat)
    return 1 if bad or flat else 0


def item_files(new, table, names, bad, note, ch):
    """gear and weapon rows: every named model and picture is in the client, the picture in the folder of its model"""
    h, bare = table("ItemDisplayInfo")[0], []
    folders = ("head", "shoulder", "weapon", "shield", "cape", "quiver", "ammo", "waist", "collections")
    for k, r in new.get("ItemDisplayInfo", {}).items():
        v = dict(zip(h, r))
        for c, d in (("ModelName_1", "ModelTexture_1"), ("ModelName_2", "ModelTexture_2")):
            base, models = norm(v[c]).rsplit(".", 1)[0], []
            if base:
                # a helmet's file name ends in race and sex
                models = [p + e for f in folders for p in ["item/objectcomponents/%s/%s" % (f, base)]
                          for e in [""] + ["_" + x for x in ("hum", "vrm", "nem", "tam", "dwm")] * (f == "head") if p + e + ".m2" in names]
                if not models:
                    bad.append("item display %s: %s %s is not in the client" % (k, c, v[c]))
            if v[d]:
                there = {f for f in folders if "item/objectcomponents/%s/%s.blp" % (f, norm(v[d])) in names}
                if not there & ({m.split("/")[2] for m in models} or set(folders)):
                    bad.append("item display %s: %s %s is not in the client, or not in its model's folder: %s" % (k, d, v[d], sorted(there)))
            elif models:                                    # a model that waits for the row's picture
                m, s = ch.read((models[0] + ".m2").replace("/", "\\")), ch.read((models[0] + "00.skin").replace("/", "\\"))
                if m and s and 2 in slots(m, s, 0, {2}):
                    r[h.index(c)] = ""                      # Legion's row has none either: the piece stays out, it would be white
                    bare.append("%s %s" % (k, v[c]))
    if bare:
        note.append("pieces of gear without a picture in Legion's table too, left out: %s" % bare)


# ------------------------------------------------------------------ tables
def merged(base, mini, fields, own=()):
    """base + the records of mini (the same table with only the new rows); no byte of an existing record changes, but
    a record named in `own` is written anew in its place"""
    def parts(b):
        magic, n, f, size, strings = struct.unpack_from("<4s4I", b, 0)
        assert magic == b"WDBC" and 20 + n * size + strings == len(b)
        return n, f, size, b[20:20 + n * size], b[20 + n * size:]
    n, f, size, recs, strings = parts(base)
    m, f2, size2, more, texts = parts(mini)
    assert (f, size) == (f2, size2), (f, size, f2, size2)
    ids = {struct.unpack_from("<i", recs, i * size)[0]: i for i in range(n)}
    where, at = {}, 0
    for x in strings.split(b"\0")[:-1]:
        where.setdefault(x, at)
        at += len(x) + 1
    strings, spots, at = bytearray(strings or b"\0"), [], 0
    for _name, typ in fields:
        if typ == "string":
            spots.append(at)
        at += csv2wdbc.field_size(typ)
    assert at == size, (at, size)
    out = bytearray(more)
    for i in range(m):
        k = struct.unpack_from("<i", more, i * size)[0]
        assert (k in ids) == (k in own), ("the id exists", k)
        for o in spots:
            k = struct.unpack_from("<I", out, i * size + o)[0]
            x = texts[k:texts.index(b"\0", k)]
            if not x:
                k = 0
            else:
                if x not in where:
                    where[x] = len(strings)
                    strings += x + b"\0"
                k = where[x]
            struct.pack_into("<I", out, i * size + o, k)
    recs, tail = bytearray(recs), b""
    for i in range(m):
        k, one = struct.unpack_from("<i", out, i * size)[0], bytes(out[i * size:(i + 1) * size])
        if k in ids:
            recs[ids[k] * size:(ids[k] + 1) * size] = one
        else:
            tail += one
    return struct.pack("<4s4I", b"WDBC", n + len(tail) // size, f, size, len(strings)) + bytes(recs) + tail + bytes(strings)


def appended(path, rows):
    """the CSV with our rows behind it, in the form its last row has"""
    with open(path, "rb") as fh:
        old = fh.read()
    eol = b"\r\n" if old.endswith(b"\r\n") else b"\n"
    assert old.endswith(b"\n"), path
    last = old[:-len(eol)].rsplit(b"\n", 1)[-1]
    quote = csv.QUOTE_ALL if last.startswith(b'"') and last.endswith(b'"') else csv.QUOTE_MINIMAL
    buf = io.StringIO()
    csv.writer(buf, quoting=quote, lineterminator=eol.decode()).writerows(rows)
    return old + buf.getvalue().encode("utf-8")


def line(row, quote, eol):
    buf = io.StringIO()
    csv.writer(buf, quoting=quote, lineterminator=eol).writerow(row)
    return buf.getvalue().encode("utf-8")


def spells_changed(work, base, ids):
    """Spell.dbc with these of its records in the values of work/Spell.fix.csv; every other record and the old texts stay byte for byte"""
    with open(work + "/Spell.base.dbc", "wb") as fh:
        fh.write(base)
    code, log = tool(WE + "spell-dbc-append.py", "--dbc", work + "/Spell.base.dbc", "--csv", work + "/Spell.fix.csv", "--out", work + "/Spell.dbc")
    assert code == 0 and "(0 added, %d replaced)" % len(ids) in log and "WARNING" not in log, log[-800:]
    with open(work + "/Spell.dbc", "rb") as fh:
        dbc = fh.read()
    n, size = struct.unpack_from("<I", base, 4)[0], struct.unpack_from("<I", base, 12)[0]
    assert dbc[4:16] == base[4:16] and dbc[20 + n * size:].startswith(base[20 + n * size:]), "Spell: other shape or texts"
    off = {struct.unpack_from("<I", base, o)[0] for o in range(20, 20 + n * size, size) if base[o:o + size] != dbc[o:o + size]}
    assert off == ids, ("Spell: other records changed", sorted(off ^ ids)[:5])
    return dbc


def tables(zone, ch):
    """{table: (new DBC bytes, new CSV bytes)}; stops when the client's table is not the repo's"""
    work = zone_stage(zone) + "/work"
    shutil.rmtree(work, ignore_errors=True)
    os.makedirs(work)
    out, off = {}, []
    for p in sorted(glob.glob(zone_stage(zone) + "/set/rows/*.csv")):
        t = os.path.basename(p)[:-4]
        head, rows = read(p)
        base = ch.read("DBFilesClient\\%s.dbc" % t)
        with open("%s/%s.dbc" % (DBCS, t), "rb") as fh:
            if fh.read() != base:
                off.append(t)
                continue
        have = read("%s/%s.csv" % (CSVS, t))[1]
        there = [k for k in rows if k in have]
        mine = set(released().get(str(zone), {}).get(t, ())) if zone != RENEW else {i for x in released().values() for i in x.get(t, ())}
        if there and len(there) < len(rows):        # the very same rows, from an earlier write of ours or a map package, stay; the new ones go in
            assert all(have[k] == rows[k] for k in there), (t, "some of the ids are taken", [k for k in there if have[k] != rows[k]][:5])
            rows, there, p = {k: r for k, r in rows.items() if k not in have}, [], "%s/%s.new.csv" % (work, t)
            write(p, head, rows.values())
        if there:
            other = [k for k in rows if have[k] != rows[k]]
            assert {int(k) for k in other} <= mine and (not other or t != "CharSections" and (t != "Spell" or zone == RENEW)), (t, "taken with other content", other[:5])
            if other:                   # this zone's own rows, corrected
                fields = csv2wdbc.load_fields(csv2wdbc.DEFAULT_DEFS, t, "12340")
                write("%s/%s.fix.csv" % (work, t), head, [rows[k] for k in other])
                if t == "Spell":
                    dbc = spells_changed(work, base, {int(k) for k in other})
                else:
                    csv2wdbc.compile_csv("%s/%s.fix.csv" % (work, t), "%s/%s.mini.dbc" % (work, t), fields, t)
                    with open("%s/%s.mini.dbc" % (work, t), "rb") as fh:
                        dbc = merged(base, fh.read(), fields, {int(k) for k in other})
                with open("%s/%s.csv" % (CSVS, t), "rb") as fh:
                    text = fh.read()
                for k in other:             # a line keeps its form: with or without quotes, its own line end
                    forms = [[line(r, q, e) for r in (have[k], rows[k])] for q in (csv.QUOTE_ALL, csv.QUOTE_MINIMAL) for e in ("\n", "\r\n")]
                    found = [(a, b) for a, b in forms if text.count(b"\n" + a) == 1]
                    assert len(found) == 1, (t, k, "its line is not in the CSV as we write it", forms[0][0][:80])
                    text = text.replace(b"\n" + found[0][0], b"\n" + found[0][1])
                with open("%s/%s.dbc" % (work, t), "wb") as fh:
                    fh.write(dbc)
                out[t] = dbc, text
            continue                    # this zone's rows are in already
        text = appended("%s/%s.csv" % (CSVS, t), rows.values())
        if t == "Spell":
            with open(work + "/Spell.base.dbc", "wb") as fh:
                fh.write(base)
            code, log = tool(WE + "spell-dbc-append.py", "--dbc", work + "/Spell.base.dbc", "--csv", p, "--out", work + "/Spell.dbc")
            assert code == 0 and "0 replaced" in log and "WARNING" not in log, log[-800:]
            with open(work + "/Spell.dbc", "rb") as fh:
                dbc = fh.read()
            assert dbc[20:20 + len(have) * 936] == base[20:20 + len(have) * 936], "Spell: an old record changed"
        else:
            with open("%s/%s.full.csv" % (work, t), "wb") as fh:
                fh.write(text)
            fields = csv2wdbc.load_fields(csv2wdbc.DEFAULT_DEFS, t, "12340")
            if t == "CharSections":     # its order matters: compiled whole (sorted), see csv2wdbc.sort_charsections
                csv2wdbc.compile_csv("%s/%s.full.csv" % (work, t), "%s/%s.dbc" % (work, t), fields, t)
                with open("%s/%s.dbc" % (work, t), "rb") as fh:
                    dbc = fh.read()
                old, now = records(base, fields), records(dbc, fields)
                assert all(now.get(k) == v for k, v in old.items()) and len(now) == len(old) + len(rows), "CharSections: an old record changed"
            else:
                csv2wdbc.compile_csv(p, "%s/%s.mini.dbc" % (work, t), fields, t)
                with open("%s/%s.mini.dbc" % (work, t), "rb") as fh:
                    dbc = merged(base, fh.read(), fields)
        with open("%s/%s.dbc" % (work, t), "wb") as fh:
            fh.write(dbc)
        out[t] = dbc, text
    if off:
        raise SystemExit("the client's tables are not the repo's: %s. Look before writing." % off)
    return out


def records(b, fields):
    """{id: values with the texts in place of their offsets}"""
    _m, n, _f, size, _s = struct.unpack_from("<4s4I", b, 0)
    texts, out = b[20 + n * size:], {}
    for i in range(n):
        row, at = [], 20 + i * size
        for _name, typ in fields:
            w = csv2wdbc.field_size(typ)
            v = b[at:at + w]
            if typ == "string":
                k = struct.unpack("<I", v)[0]
                v = texts[k:texts.index(b"\0", k)]
            row.append(v)
            at += w
        out[row[0]] = row
    return out


# ------------------------------------------------------------------ write
def busy():
    """programs whose file lies in the test client or in one of its copies (their archives are the same files on disk)"""
    if REHEARSAL:
        return ["open somewhere: " + x for x in held()]
    r = subprocess.run(["powershell", "-NoProfile", "-Command", "Get-Process | Where-Object { $_.Path -like 'K:\\WoWDecompDark*' } | "
                        "ForEach-Object { '{0} {1}' -f $_.Id, $_.Path }"], stdin=subprocess.DEVNULL, capture_output=True, text=True)
    return [x for x in r.stdout.splitlines() if x.strip()] + ["open somewhere: " + x for x in held()]


def quiet(seconds=900):
    """busy(), but a tool that reads an archive for a moment is waited for; never waits for a running client"""
    end = time.time() + seconds
    while True:
        run = busy()
        if not run or not all(x.startswith("open somewhere") for x in run) or time.time() > end:
            return run
        time.sleep(3)


def held():
    """DarkChaos archives that any program has open, under whatever name (links in K:/tmp, junctions, a helper's reading tool)"""
    k = ctypes.WinDLL("kernel32", use_last_error=True)
    k.CreateFileW.restype, out = ctypes.c_void_p, []
    k.CreateFileW.argtypes = [ctypes.c_wchar_p, ctypes.c_uint32, ctypes.c_uint32, ctypes.c_void_p, ctypes.c_uint32, ctypes.c_uint32, ctypes.c_void_p]
    k.CloseHandle.argtypes = [ctypes.c_void_p]
    for f in sorted(glob.glob(DATA + "/patch-?.MPQ")):
        if is_blizzard_archive(os.path.basename(f)):
            continue
        h = k.CreateFileW(f, 0x80000000, 0, None, 3, 0, None)       # reading, shared with nobody: fails while anyone has it
        if h in (None, ctypes.c_void_p(-1).value):
            out.append("%s (error %d)" % (os.path.basename(f), ctypes.get_last_error()))
        else:
            k.CloseHandle(h)
    return out


def plan(zone):
    root = zone_stage(zone) + "/set/tree"
    out = defaultdict(list)
    for d, _s, fs in os.walk(root):
        for f in fs:
            p = os.path.join(d, f)
            n = os.path.relpath(p, root).replace("/", "\\")
            a = dest_for(n)
            out[a if zone == 7334 else INSTEAD.get(a, a)].append((n, p))        # Azsuna went in before
    return out


def dry(zone):
    ch, files = chain(), plan(zone)
    t = tables(zone, ch)
    ok = True
    for a in sorted(set(files) | {"patch-4.MPQ", "patch-6.MPQ"}):
        assert not is_blizzard_archive(a)
        size = sum(os.path.getsize(p) for _n, p in files.get(a, ()))
        if a == "patch-4.MPQ":
            size += sum(len(d) for d, _c in t.values())
        now = os.path.getsize("%s/%s" % (DATA, a))
        only_list = a == "patch-6.MPQ" and not files.get(a)             # gets the list of particle layers and nothing else
        size += os.path.getsize(LAYERS_REPO) if only_list else 0
        full = now + size > (2**32 - 2**25 if only_list else LIMIT)
        ok &= not full
        print("%-12s %6d files %8.1f MB unpacked, archive %.2f GB%s" % (a, len(files.get(a, ())), size / 1e6, now / 1e9, "  TOO FULL" if full else ""))
    print("tables:", {k: len(d) for k, (d, _c) in t.items()} or "nothing new")
    there = [n for v in files.values() for n, _p in v if ch.exists(n)]
    print("files to replace:", len(swaps(zone)))
    print("files the client has already:", len(there), there[:5])
    ch.close()
    return 0 if ok else 1


def keep(path, tag, log):
    if REHEARSAL:
        return
    b = path + tag
    if not os.path.exists(b):
        shutil.copyfile(path, b)
        assert os.path.getsize(b) == os.path.getsize(path), b
    log.append((path, b))


def snapshot(archives):
    """{archive: {name: (size, packed size)}} without our reading every byte"""
    storm, out = mpq.StormLib(Config().get("stormlib")), {}
    for a in archives:
        h = storm.open("%s/%s" % (DATA, a))
        names = [n for n in storm.read(h, "(listfile)").decode("cp1252", "replace").replace("\r\n", "\n").split("\n") if n.strip()]
        out[a] = {n.lower(): None for n in names}
        storm.close(h)
    return out


def note(zone, log):
    """the way back, on disk before anything is changed; a second write adds to it"""
    if REHEARSAL:
        return
    p = zone_stage(zone) + "/backups.json"
    pairs = {b: q for q, b in log}
    if os.path.exists(p):
        with open(p, encoding="utf-8") as fh:
            pairs = dict(json.load(fh)) | pairs
    with open(p, "w", encoding="utf-8") as fh:
        json.dump(sorted(pairs.items()), fh, indent=1)


def put(path, data):
    """a shared table in one go: whoever reads it meanwhile sees the old or the new one, never half of it"""
    with open(path + ".new", "wb") as fh:
        fh.write(data)
    for i in range(60):
        try:
            return os.replace(path + ".new", path)
        except PermissionError:             # a reader has it open
            time.sleep(1)
    raise SystemExit("cannot replace %s: somebody keeps it open; the new one lies beside it as .new" % path)


def write_client(zone):
    run = quiet()
    if run:
        print("a program of the test client or of a copy of it runs, nothing written:", run)
        return 3
    try:
        fd = os.open(LOCK, os.O_CREAT | os.O_EXCL | os.O_WRONLY)
    except FileExistsError:
        with open(LOCK, encoding="utf-8", errors="replace") as fh:
            print("the shared lock is taken, nothing written:", " | ".join(fh.read().split("\n")[:3]))
        return 3
    s, log, tag = zone_stage(zone), [], ".pre-legion-looks-%s-%s.bak" % (ZONES[zone].lower(), time.strftime("%Y%m%d-%H%M"))
    try:
        ch = chain()
        files = {a: [(n, p) for n, p in v if not ch.exists(n)] for a, v in plan(zone).items()}
        with open(s + "/set/layers.tsv", encoding="utf-8") as fh:
            known = {x.split("\t")[0].lower() for x in ch.read(LAYERS).decode("utf-8").splitlines()}
            more = [x for x in fh.read().splitlines() if x.split("\t")[0].lower() not in known]
        t = tables(zone, ch)
        old_layers = ch.read(LAYERS)
        change = []
        for n, p, a, old in swaps(zone):
            b = ch.read(n)
            with open(p, "rb") as fh:
                if b == fh.read():
                    continue
            assert (hashlib.sha256(b).hexdigest() if b else "new") == old, ("somebody changed it since", n)
            change.append((n, p, a))
        ch.close()
        arcs = sorted({a for a, v in files.items() if v} | {a for _n, _p, a in change} | ({"patch-4.MPQ"} if t else set()) | ({"patch-6.MPQ"} if more else set()))
        os.write(fd, ("Claude, Broken Isles looks helper\n%s CET\n%s: looks, sounds, spell visuals into K:/WoWDecompDark/Data %s and Custom/CSV DBC + DBCs\n" % (
            time.strftime("%Y-%m-%d %H:%M:%S"), ZONES[zone], " ".join(a[6:-4] for a in arcs))).encode())
        os.close(fd)
        assert not any(is_blizzard_archive(a) for a in arcs)
        before = snapshot(arcs)
        for a in arcs:
            keep("%s/%s" % (DATA, a), tag, log)
        for k in t:
            keep("%s/%s.csv" % (CSVS, k), tag, log)
            keep("%s/%s.dbc" % (DBCS, k), tag, log)
        note(zone, log)
        layers = old_layers + ("" if old_layers.endswith(b"\n") else "\n").encode() + "".join(x + "\n" for x in more).encode()
        todo = {n: p for v in files.values() for n, p in v}
        run = quiet()               # the copies took minutes
        if run:
            print("a program of the test client started meanwhile, nothing written:", run)
            return 3
        if todo:
            shutil.rmtree(s + "/write", ignore_errors=True)
            # new names only in the race folders, no race model: --unsafe is for them
            assert not any(re.match(r"character\\(human|orc|dwarf|nightelf|scourge|tauren|gnome|troll|goblin|bloodelf|draenei|broken|worgen)"
                                    r"\\[^\\]+\\[^\\]+\.(m2|skin|anim)$", n) for n in todo), "a race model in the set"
            for a, v in sorted(files.items()):
                tree = "%s/write/%s" % (s, a[:-4])
                for n, p in v:
                    os.makedirs(os.path.dirname(tree + "/" + n.replace("\\", "/")), exist_ok=True)
                    os.link(p, tree + "/" + n.replace("\\", "/"))
            for how in ((), ("--apply",)):          # first a dry run for all of them: a refusal has to come before the first change
                for a in sorted(x for x, v in files.items() if v):
                    code, text = tool(RT + "dc_mpq_deploy.py", "--stage", "%s/write/%s" % (s, a[:-4]), "--data", DATA, *how, "--unsafe", "--archive", a)
                    if how or code:
                        print(text)
                    assert code == 0 and "FAIL" not in text and "FULL" not in text, "deploy failed" if how else "deploy refused, nothing written"
        one = [(a, "DBFilesClient\\%s.dbc" % k, "%s/work/%s.dbc" % (s, k)) for k in t for a in ("patch-4.MPQ",)]
        one += [(a, n, p) for n, p, a in change]
        os.makedirs(s + "/work", exist_ok=True)
        if more:
            with open(s + "/work/" + LAYERS, "wb") as fh:
                fh.write(layers)
            one.append(("patch-6.MPQ", LAYERS, s + "/work/" + LAYERS))
        for a in sorted({x[0] for x in one}):       # a table is replaced: out first, then in, so that no second entry stays
            names = [x for x in one if x[0] == a]
            old = [n for _a, n, _p in names if n.lower() in before[a]]
            code, text = patient(WE + "mpq_stormlib_remove.py", "--mpq", "%s/%s" % (DATA, a), "--no-backup", *sum((["--name", n] for n in old), [])) if old else (0, "")
            assert code == 0, text[-1500:]
            code, text = patient(WE + "mpq_stormlib_patch.py", "--mpq", "%s/%s" % (DATA, a), "--no-backup", *sum((["--set", "%s=%s" % (p, n)] for _a, n, p in names), []))
            assert code == 0, text[-1500:]
            print("%s: %d tables and files replaced" % (a, len(names)))
        sizes = {a: os.path.getsize("%s/%s" % (DATA, a)) for a in arcs}
        for k, (dbc, text) in t.items():
            for p, b in (("%s/%s.csv" % (CSVS, k), text), ("%s/%s.dbc" % (DBCS, k), dbc)):
                put(p, b)
        with open(LAYERS_REPO, "rb") as fh:
            repo = fh.read()
        with open(s + "/set/layers.tsv", encoding="utf-8") as fh:
            has = set(repo.decode("utf-8").splitlines())
            new = [x for x in fh.read().splitlines() if x not in has]
        if new:             # only our rows; what other sessions put into the client's list alone is theirs to bring here
            keep(LAYERS_REPO, tag, log)
            note(zone, log)
            with open(LAYERS_REPO, "wb") as fh:
                fh.write(repo + (b"" if repo.endswith(b"\n") else b"\n") + "".join(x + "\n" for x in new).encode())
            print("particle layer list of the repo: %d rows added; rows only the client has: %d" % (
                len(new), len(set(layers.decode("utf-8").splitlines()) - has - set(new))))
        after = snapshot(arcs)
        gone = {a: sorted(set(before[a]) - set(after[a]))[:5] for a in arcs if set(before[a]) - set(after[a])}
        assert not gone, ("files lost", gone)
        have = released()
        if t and zone != RENEW:
            have.setdefault(str(zone), {}).update({k: sorted(int(i) for i in read("%s/set/rows/%s.csv" % (s, k))[1]) for k in t})
            with open(RELEASED, "w", encoding="utf-8", newline="\n") as fh:
                json.dump(have, fh, separators=(",", ":"), sort_keys=True)
                fh.write("\n")
        print("written: files %d, replaced %d, tables %d, layer rows %d; backups %s; sizes after %s" % (len(todo), len(change), len(t), len(more), tag if log else "none", sizes))
    finally:
        try:
            os.close(fd)
        except OSError:
            pass
        os.remove(LOCK)
    code, text = tool(__file__, zone, "verify")
    print(text)
    return code


def verify(zone):
    s, ch, bad, n = zone_stage(zone), chain(), [], 0
    for a, v in sorted(plan(zone).items()):
        for name, p in v:
            with open(p, "rb") as fh:
                want = hashlib.sha256(fh.read()).digest()
            got, where = ch.read(name), ch.locate(name)
            n += 1
            if got is None or hashlib.sha256(got).digest() != want or where[0] != a:
                bad.append("%s: %s" % (name, "missing" if got is None else "other content or archive %s" % where[0]))
    for name, p, a, _old in swaps(zone):
        with open(p, "rb") as fh:
            n += 1
            if ch.read(name) != fh.read() or ch.locate(name)[0] != a:
                bad.append("%s: not ours" % name)
    for p in sorted(glob.glob(s + "/set/rows/*.csv")):
        t = os.path.basename(p)[:-4]
        _h, rows = read(p)
        have = read("%s/%s.csv" % (CSVS, t))[1]
        with open("%s/%s.dbc" % (DBCS, t), "rb") as fh:
            repo = fh.read()
        client = ch.read("DBFilesClient\\%s.dbc" % t)
        _m, cnt, _f, size, _x = struct.unpack_from("<4s4I", client, 0)
        ids = {struct.unpack_from("<I", client, 20 + i * size)[0] for i in range(cnt)}
        if client != repo or cnt != len(have) or any(have.get(k) != r for k, r in rows.items()) or not {int(k) for k in rows} <= ids:
            bad.append("table %s: client = repo %s, records %d, CSV rows %d" % (t, client == repo, cnt, len(have)))
        n += 1
    with open(s + "/set/layers.tsv", encoding="utf-8") as fh:
        if not set(fh.read().splitlines()) <= set(ch.read(LAYERS).decode("utf-8").splitlines()):
            bad.append("particle layer rows missing")
    ch.close()
    print("read back %d files and tables, faults %d" % (n, len(bad)), bad[:10])
    return 1 if bad else 0


def back(zone):
    with open(zone_stage(zone) + "/backups.json", encoding="utf-8") as fh:
        pairs = json.load(fh)
    print("Copy by hand, no client open, the shared lock taken. The newest write first; anything other sessions wrote into these files since is lost.")
    tags = defaultdict(list)
    for old, now in pairs:
        tags[old[old.index(".pre-legion"):]].append('copy /y "%s" "%s"' % (old.replace("/", "\\"), now.replace("/", "\\")))
    for t in sorted(tags, key=lambda t: re.sub(r"\D+", "", t).ljust(12, "0"), reverse=True):
        print("rem the write with the backups *%s: %d files" % (t, len(tags[t])))
        print("\n".join(tags[t]))
    return 0


if __name__ == "__main__":
    Z, STEP = int(sys.argv[1]), sys.argv[2]
    if STEP == "all":
        stage(Z)
        sys.exit(make_set(Z) or dry(Z) or write_client(Z))
    sys.exit({"stage": stage, "set": renew if Z == RENEW else make_set, "fix": fix, "dry": dry, "write": write_client, "verify": verify, "back": back}[STEP](Z))
