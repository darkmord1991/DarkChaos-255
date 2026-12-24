"""d_map_rows_check.py <map>...: makes the client rows of d_map_rows.py again in a work folder, compares them with the staged ones and asks whether somebody else
has an id meanwhile. The staged files stay as they are."""
import csv, os, shutil, subprocess, sys
T = "K:/Dark-Chaos/DarkChaos-255-Master/Custom/Custom feature SQLs/worlddb/BrokenIsles/tools"
if len(sys.argv) == 2:
    sys.path[:0] = [T]
    import d_map_rows as R
    m = int(sys.argv[1]); R.T.setup(m); old = R.M.R; new = "K:/tmp/legion_step3/dungeons/tools/runs/map_rows_%d" % m
    shutil.rmtree(new, ignore_errors=True); shutil.copytree(old, new)
    R.M.R = R.MR.OUT = new
    notes, held = [], {"other bits": set()}
    b = R.build(notes, held); diff = []
    for t, r in b.items():
        p = "%s/%s.csv" % (old, t)
        have = {x[0]: x for x in R.MR.read(p)[2]} if os.path.exists(p) else {}
        want = {str(x[0]): x for x in r}
        ch = [i for i in want if i not in have or len(have[i]) != len(want[i]) or not all(R.MR.same(a, c) for a, c in zip(have[i], want[i]))]
        gone = [i for i in have if i not in want]
        if ch or gone: diff.append("%s: new or changed %s, gone %s" % (t, ch[:5], gone[:5]))
    lost = [f for f in os.listdir(old) if f.endswith(".csv") and f != "sounds_later.csv" and f[:-4] not in b]
    print(m, R.M.d.NAME, "| tables", len(b), "| clash", R.taken(b, False) or "none", "| differs:", diff or "nothing", "| no longer made:", lost or "none")
else:
    for m in sys.argv[1:]:
        r = subprocess.run([sys.executable, "-B", "-X", "utf8", __file__, m], stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, encoding="utf-8", errors="replace")
        print((r.stdout.strip().splitlines() or ["?"])[-1][:900], flush=True)
