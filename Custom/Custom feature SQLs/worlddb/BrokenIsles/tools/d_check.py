#!/usr/bin/env python3
"""Broken Isles five-mans, step 5: the staged SQL of one instance against the live database. Nothing is applied. After d_looks.py.

    .venv/Scripts/python.exe -B -X utf8 d_check.py 1456 [dryrun | load | undo ...] </dev/null        no step = all three

  dryrun   all files twice in session-only temporary tables: errors, second run, new and changed rows; writes the undo (sql/undo_step1.sql)
  undo     files + undo have to give the live tables again
  load     the worldserver's load checks (load_check.py). Rows of the zones and earlier instances count as there; a ScriptName has to be in
           the C++ of the stage (cpp/)
The dry run lock is shared with every other session; a held lock is waited for (10 minutes).
"""
import os
import subprocess
import sys
import time

import d_setup as D


def main():
    map_id, folder = int(sys.argv[1]), D.INFO[int(sys.argv[1])][0]
    steps, sim, bad = sys.argv[2:] or ["dryrun", "undo", "load"], D.stage_of(map_id) + "/sim", []
    os.makedirs(sim, exist_ok=True)
    for s in steps:
        tool = {"dryrun": ["sim_stage.py", "run", folder], "undo": ["sim_stage.py", "test"], "load": ["load_check.py", folder]}[s]
        t = time.time()
        while True:
            r = subprocess.run([sys.executable, "-B", "-X", "utf8", D.HERE + "/d_run.py", "--base", str(map_id), *tool], stdin=subprocess.DEVNULL,
                               stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, encoding="utf-8", errors="replace")
            if "dry run lock is held" not in r.stdout or time.time() - t > 600:
                break
            time.sleep(10)
        with open("%s/%s.log" % (sim, s), "w", encoding="utf-8", newline="\n") as fh:
            fh.write(r.stdout)
        print("== %s: exit %d, %.0f s" % (s, r.returncode, time.time() - t))
        print("\n".join("    " + x[:300] for x in r.stdout.splitlines() if not x.startswith("      "))[-3500:], flush=True)
        if r.returncode:
            bad.append(s)
    if bad:
        print("CHECK FAILED: " + ", ".join(bad))
        sys.exit(1)


if __name__ == "__main__":
    main()
