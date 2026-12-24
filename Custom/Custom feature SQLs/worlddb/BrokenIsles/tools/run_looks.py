#!/usr/bin/env python3
"""Broken Isles looks: Pandaria's looks tools (p2_looks_inv, p2_looks_assets, p2_bakes, p2_gear, p2_looks_gen) on Legion's
tables. Writes only below K:/tmp/legion_step1; the test client is only read (its file list), the retail client too.

    python run_looks.py db2                  Legion 7.3.5 tables in the column layout the tools expect
    python run_looks.py inv <zone> ...       which look needs what       -> out/looks/p2_looks_<zone>.json / .md
    python run_looks.py assets               file lists for the baker    -> looks/models/*.txt
    bash bake_looks.sh                       extract and downport the models (retail client 12.0.7, no network)
    python run_looks.py gear | gen           NPC gear, table rows (the NPC skins: legion_heads.py bakes)

Pandaria's files are not edited: their text is patched in memory. What differs for Legion:
  * the display list comes from the staged zone import (legion_looks.wanted), not from a second walk through the source;
  * CreatureGeosetData is one packed number in 7.3.5 and a table in MoP Classic: unpacked into rows;
  * fresh ids are the ones legion_looks.py gave (880,001 up, kept in p2_looks_map.json).
"""
import csv
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from legion_common import STAGE  # noqa: E402

LOOKS = STAGE + "/looks"
DB2 = LOOKS + "/db2"
OUT = LOOKS + "/out"
CLIENT_INV = LOOKS + "/client_inv.csv"
MODEL_IDS = os.path.join(HERE, "client_model_ids.json")         # model path -> its fresh CreatureModelData id, never changed again
RELEASED = os.path.join(HERE, "client_released.json")           # legion_client_release.py: zone -> table -> ids now in the shared tables
WAGO = "K:/tmp/legion_step0/wago_735"
TABLES = ("CreatureDisplayInfo", "CreatureModelData", "CreatureDisplayInfoExtra", "GameObjectDisplayInfo", "TextureFileData",
          "NPCModelItemSlotDisplayInfo", "ItemModifiedAppearance", "ItemAppearance", "ItemDisplayInfo", "ModelFileData",
          "ItemDisplayInfoMaterialRes", "SpellEffect")
MISSING = {"CreatureDisplayInfo": ["TextureVariationFileDataID[3]"], "GameObjectDisplayInfo": ["ModelName"],
           "ItemDisplayInfo": ["GeosetGroup[4]", "GeosetGroup[5]"]}
PATCH = [("K:/tmp/pandaria_step0/terrain_casc/db2", DB2), ("K:/tmp/pandaria_step2/client_inv_20261221.csv", CLIENT_INV),
         ("K:/tmp/pandaria_step2/models", LOOKS + "/models"), ("K:/tmp/pandaria_step2/bakes", LOOKS + "/bakes"),
         ("K:/tmp/pandaria_step2/gear", LOOKS + "/gear"), ("K:/tmp/pandaria_step2/dbc_rows", LOOKS + "/dbc_rows"),
         ('"wow_classic"', '"wow"'), ("FRESH = 870000 ", "FRESH = 880001 ")]


def db2():
    os.makedirs(DB2, exist_ok=True)
    for t in TABLES:
        with open("%s/%s.csv" % (WAGO, t), encoding="utf-8-sig", newline="") as src, \
                open("%s/%s.csv" % (DB2, t), "w", encoding="utf-8", newline="") as dst:
            rd, wr = csv.reader(src), csv.writer(dst)
            head = [re.sub(r"_(\d)$", r"[\1]", h) for h in next(rd)]
            more = MISSING.get(t, [])
            wr.writerow(head + more)
            blank = ["" if m == "ModelName" else "0" for m in more]
            n = 0
            for r in rd:
                wr.writerow(r + blank)
                n += 1
        print(t, n)
    with open(DB2 + "/CreatureDisplayInfo.csv", encoding="utf-8", newline="") as src, \
            open(DB2 + "/CreatureDisplayInfoGeosetData.csv", "w", encoding="utf-8", newline="") as dst:
        wr, n = csv.writer(dst), 0
        wr.writerow(["ID", "GeosetIndex", "GeosetValue", "CreatureDisplayInfoID"])
        for r in csv.DictReader(src):
            v = int(r["CreatureGeosetData"]) & 0xFFFFFFFF
            for g in range(8):
                if v >> (4 * g) & 0xF:
                    n += 1
                    wr.writerow([n, g, v >> (4 * g) & 0xF, r["ID"]])
        print("CreatureDisplayInfoGeosetData", n)


def tool(name):
    """the tool's text with Legion's folders; its `pc` is legion_setup's patched pandaria_common"""
    import legion_setup as LS
    LS.PC.OUT_DIR = OUT
    os.makedirs(OUT, exist_ok=True)
    text = open(os.path.join(LS.PANDARIA_TOOLS, name), encoding="utf-8").read()
    for a, b in PATCH:
        text = text.replace(a, b)
    assert "pandaria_step" not in text, (name, re.findall(r".*pandaria_step.*", text)[:3])
    return LS, text


def swap(text, *pairs):
    for a, b in pairs:
        assert text.count(a) == 1, (text.count(a), a)
        text = text.replace(a, b)
    return text


# a display whose number we use for another model: a character NPC is still one, a model may still be missing here
INV_FIX = [("""else "collision"
        return out
    if out["extra"]:""", """else "collision"
        if out["verdict"] == "have" or not out["extra"]:
            return out
        out["was"] = "collision"
    if out["extra"]:""")]
ASSETS_FIX = [("""        if v["verdict"] == "model":
            models.add(v["model"])
        if v["verdict"] in ("model", "textures", "row"):""", """        if v["verdict"] == "model" or (v["verdict"] == "collision" and v["model"] not in client):
            models.add(v["model"])
        if v["verdict"] in ("model", "textures", "row", "collision"):""")]
# the ids are the ones the importer already uses; an object whose model we have under another number gets its own row
GEN_FIX = [("""dc_sound = {I(r["ID"]) for r in DC["CreatureSoundData"]}""",
            """dc_sound = {I(r["ID"]) for r in DC["CreatureSoundData"]} | set(LEGION_SOUNDS["CreatureSoundData"].values())"""),
           ("""dc_npcsound = {I(r["ID"]) for r in DC["NPCSounds"]}""",
            """dc_npcsound = {I(r["ID"]) for r in DC["NPCSounds"]} | set(LEGION_SOUNDS["NPCSounds"].values())"""),
           ("""dc_pcolor = {I(r["ID"]) for r in DC["ParticleColor"]}""", """dc_pcolor = {I(r["ID"]) for r in DC["ParticleColor"]} | LEGION_COLOURS"""),
           ("""src_cmi = {r["modelid"]: r for r in pc.in_chunks(db, """, """src_cmi = {r["modelid"]: r for r in LEGION_ROWS("""),
           ("FROM `world`.creature_model_info", "FROM creature_model_info"),
           ("""        did = fresh(used_cdi)""", """        did = LEGION_MAP["creature_display"][str(d)]
        assert did not in used_cdi, (d, did)
        used_cdi.add(did)"""),
           ("""        gid = fresh(used_godi) if d in used_godi else d""", """        gid = LEGION_MAP["gameobject_display"][str(d)]
        if gid in LEGION_RELEASED.get("GameObjectDisplayInfo", ()):
            gmap[d] = gid
            continue
        assert gid not in used_godi, (d, gid)"""),
           # rows an earlier zone brought into the shared tables (legion_client_release.py) are taken as they are
           ("""for k, v in gear["rows"].items()}""", """for k, v in gear["rows"].items()
           if int(k) not in dc_idi or int(k) not in LEGION_RELEASED.get("ItemDisplayInfo", ())}"""),
           ("""                 and d in dc_cdi)""", """                 and d in dc_cdi and not v.get("was") and d not in LEGION_RELEASED.get("CreatureDisplayInfo", ()))"""),
           ("""    r = mcdi[d]
    snd, nsnd""", """    if LEGION_MAP["creature_display"].get(str(d)) in LEGION_RELEASED.get("CreatureDisplayInfo", ()):
        cmap[d] = LEGION_MAP["creature_display"][str(d)]
        continue
    r = mcdi[d]
    snd, nsnd"""),
           # retail's vrykul and nightborne are own models (legion_char_models.py); Highmountain tauren are our tauren
           ("""RETAIL_TO_DC_RACE = {22: 12,""", """RETAIL_TO_DC_RACE = {28: 6, 22: 12,"""),
           ("""            sex = I(x["DisplaySexID"])
""", """            sex = I(x["DisplaySexID"])
            race, sex = LEGION_CHARS["race"].get(str(e), (race, sex))
"""),
           # skin colours of NPCs that have another number with us, and the rows legion_npc_custom.py stages for them
           ("""         for r in DC["CharSections"]}""", """         for r in DC["CharSections"] + read_csv("%s/looks/custom/CharSections.csv" % LEGION_STAGE)[1]}"""),
           ("""            if (race, sex, 0, 0, skin) not in skins:""", """            if str(e) not in LEGION_CHARS["race"]:
                skin = LEGION_CUSTOM["skin"].get("%d,%d,%d" % (race, sex, skin), skin)
            hair, hcol = LEGION_CHARS["hair"].get(str(e), (hair, hcol))
            if (race, sex, 0, 0, skin) not in skins:"""),
           # a fresh model number stays the same in every run
           ("""        mid = fresh(used_cmd)
""", """        mid = LEGION_MODEL_IDS.get(mp) or max([FRESH - 1] + list(LEGION_MODEL_IDS.values()) + [k for k in used_cmd if k < 900000]) + 1
        LEGION_MODEL_IDS[mp] = mid
        assert mid not in used_cmd, (mp, mid)
        used_cmd.add(mid)
"""),
           ("""    elif verdict == "remap":
        gmap[d] = v["dc_ids"][0]
    elif verdict in ("row", "model", "collision")""", """    elif verdict in ("row", "model", "collision", "remap")"""),
           ("""SQL = os.path.join(PANDARIA, "03_creature_model_info.sql")""",
            """SQL = "%s/sql/03_creature_model_info.sql" % LEGION_STAGE"""),
           ("""SQL_REVERT = os.path.join(PANDARIA, "03_creature_model_info_revert.sql")""",
            """SQL_REVERT = "%s/sql/03_creature_model_info_revert.sql" % LEGION_STAGE"""),
           ("""APPLY_CSV = "--apply-csv" in sys.argv""", """APPLY_CSV = False          # shared tables are written at the gate, not by this step"""),
           ("-- Pandaria looks L7: creature_model_info for %d display ids of the Pandaria looks (made by\\n",
            "-- Broken Isles looks: creature_model_info for %d display ids (made by BrokenIsles/tools/run_looks.py gen with\\n"),
           ("from the 5.4.8 dump's creature_model_info). Needs the DBC rows of\\n", "from bfa_world's creature_model_info). Needs the staged DBC rows of\\n"),
           ("-- 02_LOOKS.md in the server's", "-- looks/dbc_rows in the server's"),
           # the naga, vrykul and nightborne of Legion are other models than ours (own UV layout, own skins): their own model rows
           ("""        mid = race_model.get((race, sex))
""", """        mid = race_model.get((race, sex))
        if str(e) in LEGION_CHARS["model"] and e not in dc_extra:
            mid = model_id_for(I(r["ModelID"]), LEGION_CHARS["model"][str(e)])
""")]


def rows(sql, ids):
    """a query with one id list, on the converted Legion database"""
    import legion_setup as LS
    ids = sorted(ids)
    return [r for k in range(0, len(ids), 500)
            for r in LS._lite.execute(sql % ",".join(map(str, ids[k:k + 500]))).fetchall()]


def load(path, empty):
    if not os.path.exists(path):
        return empty
    with open(path, encoding="utf-8") as fh:
        return json.load(fh)


def colours():
    """retail's particle colours {id: row in our column order}; 7.3.5's own table is not here, the ids mean the same"""
    with open("K:/Dark-Chaos/retailextracts/_dbc_creature/ParticleColor.csv", encoding="utf-8-sig", newline="") as fh:
        return {int(r[0]): r for r in list(csv.reader(fh))[1:] if r}


def colour_rows():
    """dbc_rows/ParticleColor.csv: the rows the new displays name and our table lacks"""
    import legion_common as LC
    with open(LC.CSV_DIR + "/ParticleColor.csv", encoding="utf-8-sig", newline="") as fh:
        head, *have = [r for r in csv.reader(fh) if r]
    with open(STAGE + "/looks/dbc_rows/CreatureDisplayInfo.csv", encoding="utf-8", newline="") as fh:
        want = {int(r["ParticleColorID"]) for r in csv.DictReader(fh)} - {0} - {int(r[0]) for r in have}
    path, all_ = STAGE + "/looks/dbc_rows/ParticleColor.csv", colours()
    if os.path.exists(path):
        os.remove(path)
    if want:
        with open(path, "w", encoding="utf-8", newline="") as fh:
            w = csv.writer(fh, quoting=csv.QUOTE_ALL, lineterminator="\n")
            w.writerow(head)
            w.writerows(all_[k] for k in sorted(want))
    print("ParticleColor rows", len(want))


def released():
    out = {}
    for tables in load(RELEASED, {}).values():
        for t, ids in tables.items():
            out.setdefault(t, set()).update(ids)
    return out


def run(name, text, argv, extra=None):
    sys.argv = [name] + argv
    ns = {"__name__": "__main__", "__file__": os.path.join(HERE, name)}
    ns.update(extra or {})
    exec(compile(text, name, "exec"), ns)
    return ns


def inv(zone):
    LS, text = tool("p2_looks_inv.py")
    import legion_looks as LL
    import legion_hub_looks
    if zone in legion_hub_looks.SETS:                # Dalaran, world quests: a list of its own, not a zone import
        pull = legion_hub_looks.pull(zone)
    else:
        pull = LS.PS.pull(LS.PS.Scope(zones=[zone]))
    want_c, want_g = LL.wanted(pull)
    a = text.index("# ------------------------------------------------------------------ 5.4.8 source")
    b = text.index("# ------------------------------------------------------------------ MoP Classic tables")
    need = ('db = pc.connect()\nneed_c, need_g, equip, zc = LEGION_NEED\ncore_display, core_gdisplay = set(need_c), set(need_g)\n'
            'creatures = core_c = set().union(*need_c.values()) - {0}\ngobjects = core_g = set().union(*need_g.values())\n'
            'ctpl, gtpl, done_s = {e: 1 for e in creatures}, {e: 1 for e in gobjects}, set()\n\n\n'
            'def INQ(sql, ids):\n    return pc.in_chunks(db, sql, ids)\n\n\n')
    equip = {}
    for r in pull["creature_equip_template"]:
        for k in (1, 2, 3):
            i = LL.I(r.get("ItemID%d" % k) or r.get("itemEntry%d" % k))
            if i:
                equip.setdefault(i, set()).add(r.get("CreatureID") or r.get("entry"))
    ids = {k: {e for e in v if isinstance(e, int)} or {0} for k, v in want_c.items()}
    zc = [{"id": r["id"], "phaseMask": 1} for r in pull["creature"]]
    run("p2_looks_inv.py", swap(text[:a] + need + text[b:], *INV_FIX), ["--zone", str(zone)],
        {"LEGION_NEED": (ids, {k: set(v) for k, v in want_g.items()}, equip, zc)})


# pictures a row of ours names and no model or row of Legion's asks for (FILL in legion_client_release.py)
STATUE = "world/khazmodan/uldaman/passivedoodads/statues/uldamanstonegiantstatue"
MORE = ("creature/bioworm/bioworm2.blp", STATUE + ".blp", STATUE + "01.blp")


def statue():
    """the stone giant of Uldaman as an object (Stormheim's champions of Morheim): the stock model waits for a creature's pictures, an
    object has none and would be white. A copy under a name of its own names Legion's two pictures; FILL gives it to the row"""
    import struct
    import legion_client_release as R
    ch, to = R.chain(), LOOKS + "/models/baked/" + STATUE + "2"
    m, skin = (ch.read((STATUE + e).replace("/", "\\")) for e in (".m2", "00.skin"))
    ch.close()
    m = bytearray(m)
    n, o = struct.unpack_from("<II", m, 0x50)
    for i in range(n):
        kind = struct.unpack_from("<I", m, o + 16 * i)[0]
        if kind in (11, 12):
            name = (STATUE + {11: "01", 12: ""}[kind] + ".blp").replace("/", "\\").encode() + b"\0"
            m += b"\0" * (-len(m) % 16)
            struct.pack_into("<4I", m, o + 16 * i, 0, struct.unpack_from("<I", m, o + 16 * i + 4)[0], len(name), len(m))
            m += name
    for e, b in ((".m2", m), ("00.skin", skin)):
        with open(to + e, "wb") as fh:
            fh.write(b)


def copies():
    """a display's picture that lies in another model's folder: the client looks beside the display's own model"""
    import shutil
    for to, src in load(LOOKS + "/models/texcopy.json", {}).items():
        got = [d for d in (LOOKS + "/models/baked/", LOOKS + "/models/modern/") if os.path.exists(d + src)]
        print(to, "<-", src, "" if got else "NOT HERE")
        if got:
            os.makedirs(os.path.dirname(LOOKS + "/models/baked/" + to), exist_ok=True)
            shutil.copyfile(got[0] + src, LOOKS + "/models/baked/" + to)
    lack = [p for p in MORE if not os.path.exists(LOOKS + "/models/modern/" + p)]
    if lack:
        import subprocess
        with open(LOOKS + "/models/more.txt", "w", encoding="utf-8", newline="\n") as fh:
            fh.writelines(p + "\n" for p in lack)
        subprocess.run(["node", "tools/casc-extract.js", "extract", "--install", "K:/UntouchedClients/World of Warcraft 12.07", "--product", "wow",
                        "--names-file", LOOKS + "/models/more.txt", "--out", LOOKS + "/models/modern"], cwd="K:/Dark-Chaos/wow.export-main",
                       env=dict(os.environ, NODE_OPTIONS="--require K:/tmp/pandaria_step2/shadopan/tools/nocdn.js"), stdin=subprocess.DEVNULL, check=True)
    for p in MORE:
        os.makedirs(os.path.dirname(LOOKS + "/models/baked/" + p), exist_ok=True)
        shutil.copyfile(LOOKS + "/models/modern/" + p, LOOKS + "/models/baked/" + p)
    statue()
    sys.path.insert(0, "K:/Dark-Chaos/retroport_tools")
    import dc_m2_sequence_hash_fix as F                 # an animation the client cannot look up (harpy2): a new table for it
    for d, _s, fs in os.walk(LOOKS + "/models/baked"):
        n = 0
        for p in (d + "/" + f for f in fs if f.endswith(".anim")):
            with open(p, "rb") as fh:                   # a model with a skeleton file (sylvanas): the bones' part alone, our clients read no other
                b, at = fh.read(), 0
            while at + 8 <= len(b) and b[at:at + 3] in (b"AFM", b"AFS"):
                size = int.from_bytes(b[at + 4:at + 8], "little")
                if b[at:at + 4] == b"AFSB":
                    with open(p, "wb") as fh:
                        fh.write(b[at + 8:at + 8 + size])
                    n += 1
                    break
                at += 8 + size
        if n:
            print(os.path.basename(d), "animation files of a skeleton opened:", n)
        for p in (d + "/" + f for f in fs if f.endswith(".m2")):
            if F.fix(p, True).startswith("BROKEN"):
                print(os.path.basename(p), F.fix(p))
                os.remove(p + ".pre-hashfix.bak")
            with open(p, "rb") as fh:
                b = bytearray(fh.read())
            m, o = (int.from_bytes(b[k:k + 4], "little") for k in (0x1C, 0x20))
            flags = [int.from_bytes(b[o + 64 * k + 12:o + 64 * k + 16], "little") for k in range(m)]
            lost = [k for k in range(1, m) if not flags[k] & 0x60 and not os.path.exists("%s%04d-%02d.anim" % (
                p[:-3], int.from_bytes(b[o + 64 * k:o + 64 * k + 2], "little"), int.from_bytes(b[o + 64 * k + 2:o + 64 * k + 4], "little")))]
            if lost and flags[0] & 0x60 == 0x20:        # an animation nobody has the file of (athissa 62): the standing pose
                for k in lost:
                    b[o + 64 * k + 4:o + 64 * k + 8] = b[o + 4:o + 8]
                    b[o + 64 * k + 12:o + 64 * k + 16] = (flags[k] | 0x40).to_bytes(4, "little")
                    b[o + 64 * k + 62:o + 64 * k + 64] = b"\0\0"
                with open(p, "wb") as fh:
                    fh.write(b)
                print(os.path.basename(p), "animations without a file, the standing pose instead:", len(lost))


if __name__ == "__main__":
    step = sys.argv[1]
    if step == "db2":
        db2()
    elif step == "inv":
        inv(int(sys.argv[2]))
    elif step == "copies":
        copies()
    else:
        name = {"assets": "p2_looks_assets.py", "bakes": "p2_bakes.py", "gear": "p2_gear.py", "gen": "p2_looks_gen.py"}[step]
        text = swap(tool(name)[1], *{"assets": ASSETS_FIX, "gen": GEN_FIX}.get(step, []))
        with open(STAGE + "/out/p2_looks_map.json", encoding="utf-8") as fh:
            ids = json.load(fh)
        with open(STAGE + "/sounds/map.json", encoding="utf-8") as fh:  # legion_sounds.py: Legion's sound id -> ours
            sounds = json.load(fh)
        chars = load(LOOKS + "/chars/chars.json", {"race": {}, "model": {}, "hair": {}})        # legion_char_models.py
        custom, models = load(LOOKS + "/custom/custom.json", {"skin": {}}), load(MODEL_IDS, {})
        run(name, text, sys.argv[2:], {"LEGION_MAP": ids, "LEGION_SOUNDS": sounds, "LEGION_STAGE": STAGE, "LEGION_ROWS": rows, "LEGION_CHARS": chars,
                                       "LEGION_CUSTOM": custom, "LEGION_MODEL_IDS": models, "LEGION_RELEASED": released(), "LEGION_COLOURS": set(colours())})
        if step == "gen":
            if "--write" in sys.argv:
                colour_rows()
            with open(MODEL_IDS, "w", encoding="utf-8", newline="\n") as fh:
                json.dump(models, fh, indent=1, sort_keys=True)
