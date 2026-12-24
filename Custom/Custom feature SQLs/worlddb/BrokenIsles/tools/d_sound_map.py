"""d_sound_map.py: the sound of every staged line against Legion's number put through the newest sounds/map.json (a number given in an older looks run would differ)"""
import json, os, re, sqlite3
D = "K:/tmp/legion_step3/dungeons/"
for f in sorted(os.listdir(D)):
    q = D + f + "/sql/" + f + "/07_gossip_texts_vendors.sql"
    if not os.path.exists(q): continue
    mp = {int(k): int(v) for k, v in json.load(open(D + f + "/sounds/map.json", encoding="utf-8")).get("SoundEntries", {}).items()}
    p = D + f + "/sounds/voice_lines.json"; vl = json.load(open(p, encoding="utf-8")) if os.path.exists(p) else []
    voice = {(v["creature"], v["group"], v["id"]): v["kit"] for v in vl} if isinstance(vl, list) else {}
    src = {(r[0], r[1], r[2]): r[3] for r in sqlite3.connect("file:%s/db/legion548.sqlite?mode=ro" % (D + f), uri=True).execute("SELECT entry, text_group, id, sound FROM creature_text")}
    t = open(q, encoding="utf-8").read(); bad, seen, none = [], 0, 0
    m = re.search(r"^INSERT INTO `creature_text` \(([^)]*)\)[^\n]*VALUES\s*\n(.*?);[ \t]*\r?$", t, re.S | re.M)
    if not m: print(f, "no texts"); continue
    c = [x.strip(" `") for x in m[1].split(",")]
    for r in re.finditer(r"^\((.*)\)[,;]?\s*$", m[2] + "\n", re.M):
        v = re.findall(r"'(?:[^'\\]|\\.|'')*'|[^,]+", r[1]); k = tuple(int(v[i]) for i in (0, 1, 2)); s = int(v[c.index("Sound")])
        want = int(src.get(k) or 0) or voice.get(k, 0); want = mp.get(want, want); seen += 1; none += not s
        if s != want: bad.append((k, s, want))
    print("%-26s lines %4d, without a sound %3d, number differs %d %s" % (f, seen, none, len(bad), bad[:4]))
