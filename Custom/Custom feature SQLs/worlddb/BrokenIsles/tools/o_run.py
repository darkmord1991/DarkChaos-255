#!/usr/bin/env python3
"""World bosses of the Broken Isles: run one of the zone tools for their stage.

    .venv/Scripts/python.exe -B -X utf8 o_run.py sim_stage.py run WorldBosses </dev/null

load_check.py runs with the five-mans' changes (d_base.py): a ScriptName has to be in the C++ of the stage, rows of the zones count as there.
"""
import os
import sys

import o_setup as O


def only_new(ours, first):
    """Out with the files that the landing release ships as well."""
    out = left = 0
    for d, _x, names in os.walk(ours):
        for f in names:
            p = os.path.join(d, f)
            if os.path.exists(os.path.join(first, os.path.relpath(p, ours))):
                os.remove(p)
                out += 1
            else:
                left += 1
    print("files of the landing release taken out: %d, left to ship: %d" % (out, left))


def main():
    tool = sys.argv[1]
    S = O.activate(looks=tool == "legion_visuals.py")
    path, swap = os.path.join(O.HERE, tool), []
    if tool == "load_check.py":
        import d_base
        import legion_applied as LA
        LA.files = lambda _zone: [p for _z, p in O.zone_files()]
        swap = d_base.swaps(S)[tool]
    if tool == "legion_visuals_check.py":        # with the rows and files the landing release brings, as the builder has seen them
        v = O.D.JOINT + "/visuals/"
        swap = [('    T[name], head = table(OURS + name + ".csv")\n', '    T[name], head = table(OURS + name + ".csv")\n'
                 '    T[name] = {**table("%sdbc_rows/" + name + ".csv")[0], **T[name]}\n' % v),
                ("used_files = set()\n", "client.update((os.path.relpath(os.path.join(d, f), '%sclient').replace('/', '\\\\').lower(), 1)\n"
                 "              for d, _x, fs in os.walk('%sclient') for f in fs)\nused_files = set()\n" % (v, v))]
    sys.argv = [path] + sys.argv[2:]
    with open(path, encoding="utf-8") as fh:
        text = fh.read()
    for a, b in swap:
        assert text.count(a) == 1, ("d_base.swaps: %s changed" % tool, text.count(a), a)
        text = text.replace(a, b)
    try:
        exec(compile(text, path, "exec"), {"__name__": "__main__", "__file__": path, "__builtins__": __builtins__})
    finally:
        if tool == "legion_visuals_models.py":
            only_new(O.STAGE + "/visuals/client", O.D.JOINT + "/visuals/client")


if __name__ == "__main__":
    main()
