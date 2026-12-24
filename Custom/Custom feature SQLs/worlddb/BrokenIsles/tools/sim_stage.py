#!/usr/bin/env python3
"""Dry run of the staged Broken Isles SQL and its exact undo, in session-only temporary tables on the game host.

    python sim_stage.py run  [zone folder ...]     files -> report (sim/report.txt) -> undo (sql/undo_step1.sql)
    python sim_stage.py test                       files + undo in temporary tables: must equal the live tables

Default folder: Azsuna. The work is Pandaria's p3_sim_apply.py and p3_make_revert.py, used as they are. What this adds:
  * the order: 03_creature_model_info (when the looks part has written it), 04, 05, then each zone's files by number;
  * one server session gives both the report and the keys for the undo (the tool pair would need two);
  * the shared lock of the dry runs (simlock.sh), freed also after an error;
  * a verdict per live row that disappears or changes: ours, or foreign.

acore_world is only read; the temporary tables live in the empty database pandaria548 and end with the session.
"""
import collections
import os
import re
import subprocess
import sys

from legion_common import STAGE

HERE = os.path.dirname(os.path.abspath(__file__))
P = os.path.abspath(os.path.join(HERE, "..", "..", "Pandaria", "tools"))
SQL, SIM = STAGE + "/sql", STAGE + "/sim"
LOCK = "/k/tmp/pandaria_step2/simlock.sh"
NAME = "legion_" + re.sub(r"\W", "_", STAGE.rsplit("/", 2)[-2] + "_" + STAGE.rsplit("/", 1)[-1])
HOST = ["ssh", "-C", "-o", "BatchMode=yes", "wowcore@192.168.178.175", "nice mysql -N -B --force pandaria548"]
UNDO = SQL + "/undo_step1.sql"


def tool(name, *args):
    r = subprocess.run([sys.executable, "-B", "-X", "utf8", os.path.join(P, name), *args], stdin=subprocess.DEVNULL,
                       stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, encoding="utf-8")
    if r.returncode:
        raise SystemExit("%s: %s" % (name, r.stdout[-3000:]))
    return r.stdout.strip()


def server(sql, out, lock=True):
    """one mysql session, under the lock of the dry runs"""
    if lock and subprocess.run(["bash", LOCK, "take", NAME], stdin=subprocess.DEVNULL).returncode:
        raise SystemExit("the dry run lock is held; try again later")
    try:
        with open(sql, "rb") as i, open(out, "wb") as o, open(out + ".err", "wb") as e:       # a new table stays in the session, too
            subprocess.run(HOST, input=re.sub(rb"(?m)^CREATE TABLE ", b"CREATE TEMPORARY TABLE ", i.read()), stdout=o, stderr=e)
    finally:
        if lock:
            subprocess.run(["bash", LOCK, "free", NAME], stdin=subprocess.DEVNULL)
    err = open(out + ".err", encoding="utf-8", errors="replace").read()
    return [x for x in err.split("\n") if x.strip()]


def order(zones):
    files = [f for f in ("03_creature_model_info.sql", "04_band_ladder.sql", "05_spell_dbc.sql") if os.path.exists(SQL + "/" + f)]
    for z in zones:
        files += ["%s/%s" % (z, f) for f in sorted(os.listdir(SQL + "/" + z)) if re.match(r"\d\d_.*(?<!_revert)\.sql$", f)]
    with open(SIM + "/order.txt", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(files) + "\n")
    return files


def near(lines, path):
    """MySQL error lines with the SQL line they name"""
    src = open(path, encoding="utf-8").read().split("\n")
    out = []
    for x in lines:
        m = re.search(r"at line (\d+)", x)
        out.append(x + ("\n      " + src[int(m.group(1)) - 1][:300] if m and int(m.group(1)) <= len(src) else ""))
    return out


def run(zones):
    files = order(zones)
    q = tool("p3_sim_apply.py", SQL, SIM + "/order.txt", SIM + "/sim.sql")
    open(SIM + "/cols.sql", "w", encoding="utf-8", newline="\n").write(q + "\n")
    bad = server(SIM + "/cols.sql", SIM + "/cols.tsv", lock=False)
    assert not bad, bad
    print(tool("p3_sim_apply.py", SQL, SIM + "/order.txt", SIM + "/sim.sql", SIM + "/cols.tsv"))
    tool("p3_make_revert.py", "keys", SIM + "/cols.tsv", SIM + "/sim.sql", SIM + "/keys.sql")
    sim, keys = (open("%s/%s.sql" % (SIM, n), encoding="utf-8").read() for n in ("sim", "keys"))
    m = re.search(r"^SELECT '(?:GONE|NOPK)', ", sim, re.M)
    assert keys.startswith(sim[:m.start()])
    cut = sim.index("SELECT 'CK1', '';")
    with open(SIM + "/both.sql", "w", encoding="utf-8", newline="\n") as fh:
        fh.write(sim[:cut] + "SELECT 'KEYS', '';\n" + keys[m.start():] + "SELECT 'KEYSEND', '';\n" + sim[cut:])
    err = server(SIM + "/both.sql", SIM + "/both.out")
    text = open(SIM + "/both.out", encoding="utf-8", errors="replace").read()
    a, _s, rest = text.partition("KEYS\t\n")
    k, _s, b = rest.partition("KEYSEND\t\n")
    open(SIM + "/sim.out", "w", encoding="utf-8", newline="\n").write(a + b)
    open(SIM + "/keys.out", "w", encoding="utf-8", newline="\n").write(k)
    ok = report(files, near(err, SIM + "/both.sql"))
    title = "Undo of step 1 of the Broken Isles port (%s).|Made by BrokenIsles/tools/sim_stage.py from the live rows BEFORE the " \
            "apply: make it again right before applying.|Rows the files add go, rows they change or remove come back." % ", ".join(zones)
    print(tool("p3_make_revert.py", "sql", SIM + "/cols.tsv", SIM + "/keys.out", UNDO, title))
    return ok


def report(files, err):
    live, new, ck, part, files_seen = collections.defaultdict(list), {}, {"CK1": {}, "CK2": {}}, None, 0
    for l in open(SIM + "/sim.out", encoding="utf-8"):
        f = l.rstrip("\n").split("\t")
        if f[0] == "FILE":
            files_seen += 1
        elif f[0] in ("GONE", "CHANGED"):
            live[f[0], f[1]].append(f[2:])
        elif f[0] == "NEW":
            new[f[1]] = int(f[2])
        elif f[0] in ck:
            part = f[0]
        elif part and len(f) == 2 and "." in f[0]:
            ck[part][f[0]] = f[1]
    diff = [t for t in ck["CK1"] if ck["CK1"][t] != ck["CK2"].get(t)]
    o = ["files %d of %d run, MySQL errors %d" % (files_seen, len(files), len(err))] + ["  " + x for x in err]
    o.append("second run: %d tables compared, changed: %s" % (len(ck["CK1"]), diff or "none"))
    o.append("new rows: %d in %d tables: %s" % (sum(new.values()), sum(1 for v in new.values() if v),
                                                  ", ".join("%s %d" % kv for kv in sorted(new.items()) if kv[1])))
    for (k, t), rows in sorted(live.items()):
        o.append("%s %s: %d live rows" % (k, t, len(rows)))
        o += ["    " + " | ".join(r)[:400] for r in rows]
    with open(SIM + "/report.txt", "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(o) + "\n")
    print("\n".join(x for x in o if not x.startswith("    ")))
    return not err and not diff and files_seen == len(files) and len(ck["CK1"]) > 0


def test():
    tool("p3_make_revert.py", "test", SIM + "/sim.sql", UNDO, SIM + "/test.sql")
    err = server(SIM + "/test.sql", SIM + "/test.out")
    text = open(SIM + "/test.out", encoding="utf-8", errors="replace").read()
    after = text.partition("AFTER\t\n")[2].strip("\n")
    sums = [x for x in after.split("\n") if x and not x.startswith(("GONE", "NEW", "CHANGED"))]
    left = [x for x in after.split("\n") if x.startswith(("GONE", "NEW", "CHANGED"))]
    nopk = [(a, b) for a, b in zip(sums[::2], sums[1::2]) if a.split("\t")[1] != b.split("\t")[1]]
    print("undo test: MySQL errors %d, rows that differ from live afterwards %d, tables without a key that differ %d of %d" % (
        len(err), len(left), len(nopk), len(sums) // 2))
    print("\n".join(near(err, SIM + "/test.sql")[:20] + left[:40] + [str(x) for x in nopk]))
    return "AFTER\t\n" in text and not err and not left and not nopk


if __name__ == "__main__":
    os.makedirs(SIM, exist_ok=True)
    done = test() if sys.argv[1:2] == ["test"] else run(sys.argv[2:] or ["Azsuna"])
    print("RESULT", "ok" if done else "LOOK AT THE LIST ABOVE")
    sys.exit(0 if done else 1)
