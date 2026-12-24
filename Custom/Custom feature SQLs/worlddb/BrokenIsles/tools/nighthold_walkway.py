#!/usr/bin/env python3
"""The Nighthold (1530): what Krosus' walkway needs besides the usual steps of an instance. STAGE ONLY.

    .venv/Scripts/python.exe -B -X utf8 nighthold_walkway.py </dev/null

The walkway is four objects of type 33 (247970-247973). When they crack and break, server and client take another look out of
DestructibleModelData. No map places these looks, so downport-map.js never sees their buildings.

1. converts the four cracked and the four empty buildings out of the local retail client (downport-wmo.js, no network, one bake at a time)
2. links them into terrain/casc_extra/out, from where "d_map.py 1530 client" takes what the bake does not have
3. writes map_rows/DestructibleModelData.csv: Legion's rows 189-192 in our columns
4. writes map_rows/GameObjectDisplayInfo.csv: looks 34930, the light of the Nightwell (object 8149909), and 34945, the grates (251397, 251398, 252348,
   252349). Their models come with the map; the rows stood only among Suramar's looks, where nothing uses them any more

Then: work/navmesh.sh, d_looks.py. Run it again after d_map_rows.py (that step may empty map_rows) and after every d_looks.py (step 4 adds
the looks to client_rows; work/final3.sh does that)."""
import csv
import os
import subprocess
import time

STAGE = "K:/tmp/legion_step3/dungeons/TheNighthold"
OUT = STAGE + "/work/pieces"
LOCK = "K:/tmp/pandaria_step2/.bake_lock"
CSV_DIR = "K:/Dark-Chaos/DarkChaos-255-Master/Custom/CSV DBC/"
OURS = CSV_DIR + "DestructibleModelData.csv"
PIECES = ["bridge%02d_damaged" % k for k in range(1, 5)] + ["bridge_empty", "bridge_empty_02", "bridge_empty_03", "bridge_empty_04"]
# id: cracked look, broken look (GameObjectDisplayInfo); the object of piece 1 names row 190, 2: 191, 3: 192, 4: 189
ROWS = {189: (32501, 35271), 190: (32498, 32471), 191: (32499, 35269), 192: (32500, 35270)}
LOOKS = [["34930", "world\\expansion06\\doodads\\suramar\\7sr_suramar_nightwellfx03.m2"] + ["0"] * 10 + [
             "-41.871674", "-37.909912", "2.046051", "42.892139", "37.644947", "55.315498", "0"],
         ["34945", "world\\expansion06\\doodads\\dungeon\\doodads\\7du_suramarcatacombs_portcullis02.m2"] + ["0"] * 10 + [
             "-0.500021", "-4.56688", "4.819326", "0.370052", "4.587143", "25.229593", "0"]]


def convert():
    env = dict(os.environ, NODE_OPTIONS="--require K:/tmp/legion_step1/terrain/tools/nocdn.js")
    todo = [p for p in PIECES if not os.path.exists("%s/out/%s.done" % (OUT, p))]
    if not todo:
        return print("buildings: all converted before")
    while True:
        try:
            os.mkdir(LOCK)
            break
        except FileExistsError:
            time.sleep(3)
    try:
        for p in todo:
            with open("%s/%s.log" % (OUT, p), "w", encoding="utf-8") as fh:
                subprocess.run(["node", "K:/Dark-Chaos/wow.export-main/tools/downport-wmo.js", "world/wmo/dungeon/suramarraid/7du_suramarraid_doomlord%s.wmo" % p,
                                "--data-root", OUT, "--work", "%s/work_%s" % (OUT, p), "--out", OUT + "/out"],
                               env=env, stdin=subprocess.DEVNULL, stdout=fh, stderr=subprocess.STDOUT, check=True, timeout=600)
            open("%s/out/%s.done" % (OUT, p), "w").close()
    finally:
        os.rmdir(LOCK)
    print("buildings converted: %d" % len(todo))


def link():
    n = [0, 0]
    for dp, _dn, fn in os.walk(OUT + "/out"):
        for f in fn:
            if f.endswith(".done"):
                continue
            src = os.path.join(dp, f)
            rel = os.path.relpath(src, OUT + "/out").replace("\\", "/")
            dst = "%s/terrain/casc_extra/out/%s" % (STAGE, rel)
            if os.path.exists("%s/terrain/bake/map/%s" % (STAGE, rel)):
                n[1] += 1                # the bake has it: that copy went through all steps of the map
                continue
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            if os.path.exists(dst):
                os.remove(dst)
            os.link(src, dst)
            n[0] += 1
    print("files linked %d, in the bake already %d" % tuple(n))


def rows():
    with open(OURS, encoding="utf-8-sig", newline="") as fh:
        data = list(csv.reader(fh))
    head, taken = data[0], {int(r[0]) for r in data[1:]} & set(ROWS)
    assert len(head) == 19 and not taken, (len(head), taken)
    path = STAGE + "/map_rows/DestructibleModelData.csv"
    with open(path, "w", encoding="utf-8-sig", newline="") as fh:
        w = csv.writer(fh, quoting=csv.QUOTE_ALL, lineterminator="\n")
        w.writerow(head)
        for i, (cracked, broken) in sorted(ROWS.items()):
            w.writerow([i, 0, 0, cracked, 0, 0, 0, broken, 1, 0, 0, 0, 0, 0, 8, 0, 1, 4, 0])
    print("wrote", path)



def looks():
    with open(CSV_DIR + "GameObjectDisplayInfo.csv", encoding="utf-8-sig", newline="") as fh:
        data = csv.reader(fh)
        head = next(data)
        shared = {r[0]: r for r in data if r}
    for r in LOOKS:
        model = STAGE + "/terrain/client/" + r[1].replace("\\", "/")
        assert len(head) == len(r) and os.path.exists(model), (len(head), model)
        assert r[0] not in shared or shared[r[0]][1].lower() == r[1], shared[r[0]]
    path = STAGE + "/map_rows/GameObjectDisplayInfo.csv"
    with open(path, "w", encoding="utf-8-sig", newline="") as fh:
        w = csv.writer(fh, quoting=csv.QUOTE_ALL, lineterminator="\n")
        w.writerows([head] + LOOKS)
    print("wrote", path)
    # legion_client_rows.py leaves these rows out, because the zones' stage has them still: they go into the finished table by hand
    path = STAGE + "/client_rows/GameObjectDisplayInfo.csv"
    with open(path, encoding="utf-8-sig", newline="") as fh:
        have = list(csv.reader(fh))
    assert have[0] == head, "client_rows/GameObjectDisplayInfo.csv has other columns"
    new = [r for r in LOOKS if r[0] not in shared and r[0] not in {x[0] for x in have if x}]
    if new:
        with open(path, encoding="utf-8", newline="") as fh:
            text = fh.read()
        quoted, end = text.splitlines()[1].startswith('"'), "\r\n" if "\r\n" in text else "\n"
        with open(path, "a", encoding="utf-8", newline="") as fh:
            fh.write("" if text.endswith("\n") else end)
            for r in new:
                fh.write(",".join('"%s"' % x if quoted else x for x in r) + end)
    print("looks added to client_rows: %s" % (", ".join(r[0] for r in new) or "none, all there"))


if __name__ == "__main__":
    convert()
    link()
    rows()
    looks()
