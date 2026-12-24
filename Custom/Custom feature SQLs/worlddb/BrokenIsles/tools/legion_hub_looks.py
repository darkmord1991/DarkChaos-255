#!/usr/bin/env python3
"""Small sets of looks that no zone import asks for, each a release of its own: the people, pets and pieces of Legion's Dalaran
that our city lacks (7502, right after Azsuna's), the creatures of the world quests (1220) and of the world bosses (122000), both
after the four zones.

    python legion_hub_looks.py build [1220]  the set's stage: ids, models, skins, layers (two minutes); a tool's name after it: from there on
    python legion_client_release.py 7502 set | dry | write | verify        (or 1220)
    python legion_hub_looks.py files      only the client's list of files anew, for the joint stage (legion_looks_all.sh)
    python legion_hub_looks.py publish [1220]  after the write: the ids into the joint stage, so that h_dalaran.py takes the looks

What is needed says h_looks.py (K:/tmp/legion_step3/dalaran/looks_needed.csv, state "needed"): SETS[7502] is that list of 12-23.
SETS[1220] is K:/tmp/legion_step3/worldquests/stage/looks_needed.csv of 12-24 (`look=` in q_<zone>.py, with the creature it is made from).
SETS[122000] is K:/tmp/legion_step3/worldbosses/stage/looks_needed.csv of 12-24, all 21: what a zone brought before is left out by `set`.
SETS[122003] is K:/tmp/legion_step3/assaults/stage/looks_needed.csv of 12-24, all 59 looks of the Legion Assaults (`a_build.py`).
GIVEN: a number that the list's own helper has given to a look already (its SQL names it).
Nothing of the joint stage changes before `publish`: heads, naga, hair and NPC tables are read there through links, the rest is a copy.
"""
import json
import os
import shutil
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
JOINT, BAKE = "K:/tmp/legion_step1", "K:/tmp/pandaria_step2/.bake_lock"
SETS = {7502: {39284: 56042, 39285: 56042, 39286: 56042, 43865: 65313, 46694: 68232, 46696: 68238, 46697: 68239, 53878: 80101, 56503: 86062,
          61986: 91823, 63050: 92458, 63051: 92464, 59303: 93541, 65207: 97435, 65229: 97491, 65230: 97492, 65244: 97514, 65250: 97515,
          69682: 106655, 69780: 106930, 69910: 107273, 70201: 107622, 70773: 108925, 74532: 117448, 78398: 125261},
        1220: {60399: 108940, 66181: 98014, 67129: 91202, 67541: 89097, 67881: 95937, 68613: 102123, 68615: 94986, 69849: 98014, 70058: 115665,
               70702: 107753, 70726: 100446, 70811: 93584, 73924: 115677},
        122000: {1995: 112128, 10812: 109948, 38845: 110549, 62703: 106982, 64808: 109948, 67466: 112350, 68225: 110378, 69803: 106984,
                 69816: 107023, 69849: 106981, 70163: 107569, 70164: 107569, 70165: 107569, 70659: 108678, 70775: 108880, 70946: 108829,
                 70975: 109331, 71277: 109943, 71534: 110321, 71550: 110417, 72025: 112313},
        122003: {14152: 116970, 16982: 116201, 20535: 117850, 55851: 119211, 62513: 116203, 62700: 117074, 62701: 117909, 62786: 117032,
                 63497: 119579, 64101: 117833, 64169: 116924, 64753: 117061, 64822: 115841, 65054: 116027, 65156: 117792, 65307: 115558,
                 65916: 118078, 66173: 118051, 66333: 119143, 67321: 119524, 68048: 118789, 68222: 118280, 68305: 117065, 68312: 117069,
                 68446: 120107, 68768: 115891, 68782: 116281, 68881: 116282, 68885: 116580, 69243: 119466, 71763: 118066, 73751: 115333,
                 73788: 115389, 73802: 115414, 73974: 118410, 74370: 116521, 74372: 115015, 74450: 119860, 74454: 118783, 74456: 119199,
                 74465: 119450, 74488: 120303, 74505: 117286, 74729: 118180, 74753: 118415, 74873: 118753, 74927: 117056, 75056: 119123,
                 75057: 119140, 75102: 119189, 75131: 118840, 75303: 119490, 75428: 118975, 75618: 120017, 75709: 116980, 75710: 116981,
                 75718: 120277, 76852: 117018, 80702: 116566}}
GIVEN = {122000: {"10812": 890401}}
ZONE = next((int(a) for a in sys.argv[2:] if a.isdigit() and int(a) in SETS), 7502) if __name__ == "__main__" else 7502
S = "K:/tmp/legion_step3/looks/rel_" + {1220: "worldquests", 122000: "worldbosses", 122003: "assaults"}.get(ZONE, str(ZONE))
WANTED = SETS[ZONE]
LINKED = ("db", "sounds/dl735", "looks/db2", "looks/heads", "looks/naga", "looks/chars")


def pull(zone=ZONE):
    """what the looks tools read of a zone's import"""
    return {"creature_template_model": [{"CreatureID": e, "CreatureDisplayID": d} for d, e in sorted(SETS[zone].items())],
            "creature": [], "creature_addon": [], "creature_template_addon": [], "gameobject_template": [], "creature_equip_template": []}


def step(*cmd):
    env = dict(os.environ, LEGION_STAGE=S, NODE_OPTIONS="--require K:/tmp/pandaria_step2/shadopan/tools/nocdn.js")      # no network
    print("==", " ".join(cmd), flush=True)
    r = subprocess.run(([shutil.which("bash")] if cmd[0].endswith(".sh") else [sys.executable, "-B", "-X", "utf8"]) + [os.path.join(HERE, cmd[0])] + list(cmd[1:]),
                       stdin=subprocess.DEVNULL, capture_output=True, text=True, encoding="utf-8", errors="replace", env=env, cwd=HERE, creationflags=0x4000)      # low priority
    text = r.stdout + r.stderr
    print("\n".join(text.splitlines()[-25:]), flush=True)
    return r.returncode


def client_files(stage=S):
    """the client's own list of files, as it is now"""
    import legion_client_release as R
    ch, n = R.chain(), 0
    with open(stage + "/looks/client_inv.new", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("archive;path;size\n")
        for label, _p, _h in ch.archives:
            for x in ch.listfile(label):
                fh.write("%s;%s;0\n" % (label, x.replace("/", "\\")))
                n += 1
    ch.close()
    os.replace(stage + "/looks/client_inv.new", stage + "/looks/client_inv.csv")       # other stages hold links to the old one: it stays theirs
    print("files in the client", n)
    return 0


def build(first=""):
    import _winapi
    if os.path.exists(S + "/set/rows"):
        import legion_client_release as R
        assert str(ZONE) not in R.released(), "in the client already"
    for d in ("out", "sql", "looks/out", "looks/gear", "looks/models", "looks/bakes", "looks/particles", "sounds/dbc_rows", "visuals/dbc_rows",
              "visuals/client", "spells/stage/csv"):
        os.makedirs(S + "/" + d, exist_ok=True)
    for d in LINKED:
        if not os.path.exists(S + "/" + d):
            _winapi.CreateJunction((JOINT + "/" + d).replace("/", "\\"), (S + "/" + d).replace("/", "\\"))
    if not os.path.exists(S + "/looks/custom"):
        shutil.copytree(JOINT + "/looks/custom", S + "/looks/custom")
    for a in ("out/p2_looks_map.json", "out/staged_ids.json", "sounds/map.json"):
        shutil.copyfile(JOINT + "/" + a, S + "/" + a)
    if ZONE in GIVEN:
        with open(S + "/out/p2_looks_map.json", encoding="utf-8") as fh:
            ids = json.load(fh)
        for d, i in GIVEN[ZONE].items():
            assert ids["creature_display"].setdefault(d, i) == i and list(ids["creature_display"].values()).count(i) == 1, (d, i)
        with open(S + "/out/p2_looks_map.json", "w", encoding="utf-8", newline="\n") as fh:
            json.dump(ids, fh, indent=0, sort_keys=True)
    for a in ("spell_ids.txt", "visuals/layer_rows.tsv", "looks/particles/wxl-particle-layers.azsuna.tsv"):
        open(S + "/" + a, "a").close()
    with open(S + "/visuals/visuals_report.md", "w", encoding="utf-8") as fh:
        fh.write("## Sound kits we do not hold\n\nnone\n")          # no spells here; legion_sounds.py reads this page
    client_files()
    os.environ["LEGION_STAGE"] = S
    import legion_looks
    got = legion_looks.assign(pull())["c"]
    for d, (v, path, new, _u) in sorted(got.items()):
        print(d, v, path, "" if new == d else "-> %s" % new)
    for cmd in (("run_looks.py", "inv", str(ZONE)), ("run_looks.py", "assets"), ("bake_looks.sh",), ("legion_heads.py", "bakes"),
                ("legion_npc_custom.py", "make"), ("legion_npc_custom.py", "check"), ("legion_particles.py",), ("run_looks.py", "gear"),
                ("run_looks.py", "gen", "--write"),
                ("legion_sounds.py", "plan"), ("legion_sounds.py", "files"), ("legion_sounds.py", "rows"), ("run_looks.py", "gen", "--write"),
                ("legion_model_check.py",)):
        if first and first not in cmd:
            continue
        first = ""
        if cmd[0] == "bake_looks.sh":                   # one bake at a time on this PC
            while True:
                try:
                    os.mkdir(BAKE)
                    break
                except FileExistsError:
                    time.sleep(20)
            try:
                code = step(*cmd)
            finally:
                os.rmdir(BAKE)
        else:
            code = step(*cmd)
        if code and cmd[0] != "legion_model_check.py":
            return code
    return 0


def publish():
    import legion_client_release as R
    rel = R.read(R.CSVS + "/CreatureDisplayInfo.csv")[1]         # the client's table: a look may have come with a zone
    with open(S + "/out/p2_looks_map.json", encoding="utf-8") as fh:
        ours = json.load(fh)["creature_display"]
    mine = {str(d): ours[str(d)] for d in WANTED if str(d) in ours}
    lack = [d for d, i in mine.items() if str(i) not in rel]
    assert not lack, ("not in the client yet", lack)
    for name, key in (("p2_looks_map.json", "creature_display"), ("staged_ids.json", "creature_displays")):
        p = JOINT + "/out/" + name
        with open(p, encoding="utf-8") as fh:
            obj = json.load(fh)
        if key == "creature_display":
            for d, i in mine.items():
                assert obj[key].get(d, i) == i, (d, i, obj[key][d])
                obj[key][d] = i
        else:
            obj[key] = sorted(set(obj[key]) | set(mine.values()))
        with open(p + ".tmp", "w", encoding="utf-8", newline="\n") as fh:
            json.dump(obj, fh, indent=0, sort_keys=True)
        os.replace(p + ".tmp", p)
    for e in ("json", "md"):
        shutil.copyfile("%s/looks/out/p2_looks_%d.%s" % (S, ZONE, e), "%s/looks/out/p2_looks_%d.%s" % (JOINT, ZONE, e))
    print("in the joint stage now:", len(mine), "looks")
    return 0


if __name__ == "__main__":
    sys.exit({"build": build, "publish": publish, "files": lambda: client_files(JOINT)}[sys.argv[1]](*[a for a in sys.argv[2:] if not a.isdigit()]))
