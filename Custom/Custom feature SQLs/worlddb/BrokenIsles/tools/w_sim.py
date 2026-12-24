#!/usr/bin/env python3
"""Broken Isles: dry run of the world layer's SQL (W03 ... W08) with sim_stage.py's method, and the test of its undo.

    python w_sim.py

Copies the W files and every zone's 05_quests.sql (W08 changes their rows) into K:/tmp/legion_step3/world/simstage and lets
sim_stage.py run them in session-only temporary tables on the game host, under the shared lock. Nothing is applied.
"""
import glob
import os
import shutil
import sys

STAGE = "K:/tmp/legion_step3/world/simstage"
os.environ["LEGION_STAGE"] = STAGE
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import sim_stage as S  # noqa: E402

ZONES = ("Azsuna", "Valsharah", "Highmountain", "Stormheim", "Suramar", "Dalaran", "Dalaran_Valsharah", "Dalaran_Highmountain", "Dalaran_Stormheim", "Dalaran_Suramar")


def main():
    assert os.path.abspath(S.STAGE) == os.path.abspath(STAGE), S.STAGE
    shutil.rmtree(STAGE, ignore_errors=True)
    folders = []
    for z in ZONES:
        for f in glob.glob("K:/tmp/legion_step1/sql/%s/05_quests.sql" % z):
            os.makedirs("%s/sql/%s" % (STAGE, z), exist_ok=True)
            shutil.copyfile(f, "%s/sql/%s/05_quests.sql" % (STAGE, z))
            folders.append(z)
    os.makedirs(STAGE + "/sql/World", exist_ok=True)
    os.makedirs(STAGE + "/sim", exist_ok=True)
    for f in sorted(glob.glob("K:/tmp/legion_step3/world/sql/W0*.sql")):
        if "_revert" not in f:
            shutil.copyfile(f, STAGE + "/sql/World/" + os.path.basename(f)[1:])
    ok = S.run(folders + ["World"])
    print("run:", "clean" if ok else "FAULTS")
    ok2 = S.test()
    print("undo:", "exact" if ok2 else "FAULTS")
    sys.exit(not (ok and ok2))


if __name__ == "__main__":
    main()
