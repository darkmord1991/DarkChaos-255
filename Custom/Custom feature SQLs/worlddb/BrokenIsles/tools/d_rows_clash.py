"""d_rows_clash.py: one id with two different rows between the client rows of the joint stage and the instances (all tables); read only"""
import csv, glob, os, sys, collections
csv.field_size_limit(10**9); sys.path[:0] = ["K:/Dark-Chaos/DarkChaos-255-Master/Custom/Custom feature SQLs/worlddb/BrokenIsles/tools"]
import d_setup as D
st = [("joint", "K:/tmp/legion_step1/client_rows")] + [(str(m), D.stage_of(m) + "/client_rows") for m in D.ORDER if os.path.isdir(D.stage_of(m) + "/client_rows")]
def norm(x):
    try: return "%.4g" % float(x)
    except ValueError: return x.lower()
seen, bad, n = {}, collections.defaultdict(list), collections.Counter()
for s, d in st:
    for p in glob.glob(d + "/*.csv"):
        t = os.path.basename(p)[:-4]
        if t == "released_changed": continue
        with open(p, encoding="utf-8-sig", newline="") as fh:
            r = csv.reader(fh); h = next(r)
            for x in r:
                if not x: continue
                k, v = (t, x[0]), tuple(norm(y) for y in x); n[s] += 1
                if k not in seen: seen[k] = (s, v)
                elif seen[k][1] != v and len(v) == len(seen[k][1]):
                    bad[t, seen[k][0], s].append((x[0], [h[i] for i in range(len(v)) if v[i] != seen[k][1][i]][:4]))
print("rows", dict(n)); print("different rows for one id:", sum(map(len, bad.values())))
for k, v in sorted(bad.items()): print(" ", *k, len(v), v[:3])
