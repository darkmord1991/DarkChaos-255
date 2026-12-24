#!/usr/bin/env python3
"""Legion Assaults: dry run and undo with sim_stage.py (session tables on the game host, shared lock).

    python a_sim.py        files 01 to 05 twice, the undo out of the live rows, the undo tried out

sim_stage.py makes its undo out of primary keys; creature_summon_groups has none, so its line is added here. File 06 writes into the
world quests' own table, which the host does not have yet: a_check.py table looks after it. The undo that leaves this tool takes both back:
<stage>/sql/undo_step1.sql, to be run BEFORE the undo of the world quests (that one drops the table).
"""
import glob
import os
import shutil
import sys

import a_common as A
import sim_stage as S

DRY = A.CHECK + "/dry"
S.SQL, S.SIM, S.UNDO = DRY + "/sql", DRY + "/sim", DRY + "/sql/undo_step1.sql"
GROUPS = "DELETE FROM `creature_summon_groups` WHERE `summonerId` BETWEEN %d AND %d;\n" % (A.ENTRY, A.ENTRY_END)


def main():
    src, to = "%s/sql/%s" % (A.STAGE, A.FOLDER), "%s/sql/%s" % (DRY, A.FOLDER)
    shutil.rmtree(DRY, ignore_errors=True)
    os.makedirs(to)
    os.makedirs(S.SIM)
    for f in sorted(glob.glob(src + "/0[1-5]_*.sql")):
        shutil.copy(f, to)
    if not S.run([A.FOLDER]):
        print("SIM: broken")
        return 1
    with open(S.UNDO, "a", encoding="utf-8", newline="\n") as fh:
        fh.write("\n" + GROUPS)
    if not S.test():
        print("SIM: the undo is not exact")
        return 1
    fields = open(src + "/06_assault_fields_revert.sql", encoding="utf-8").read()
    with open(A.STAGE + "/sql/undo_step1.sql", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("-- Legion Assaults: run this BEFORE the undo of the world quests.\n" + fields + "\n" + open(S.UNDO, encoding="utf-8").read())
    print("SIM: ok, undo in %s/sql/undo_step1.sql" % A.STAGE)
    return 0


if __name__ == "__main__":
    sys.exit(main())
