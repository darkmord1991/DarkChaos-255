#!/usr/bin/env python3
"""Broken Isles five-mans: run one of the zone tools for an instance.

    .venv/Scripts/python.exe -B -X utf8 d_run.py 1456 sim_stage.py run EyeOfAzshara </dev/null
    .venv/Scripts/python.exe -B -X utf8 d_run.py --base 1456 legion_client_rows.py </dev/null

d_setup.activate() first, then the tool as if it had been started by itself. Arguments go to the tool as they are.
--base: our tables are read with the rows of the zones and earlier instances in them (d_base.py; d_looks.py uses it for every step).
"""
import os
import runpy
import sys

import d_setup as D


def main():
    base = sys.argv[1] == "--base"
    if base:
        del sys.argv[1]
    S = D.activate(int(sys.argv[1]))
    path, swap = os.path.join(D.HERE, sys.argv[2]), []
    if base:
        import d_base
        d_base.install(S)
        swap = d_base.swaps(S).get(sys.argv[2], [])
    sys.argv = [path] + sys.argv[3:]
    if not swap:
        runpy.run_path(path, run_name="__main__")
        return
    with open(path, encoding="utf-8") as fh:
        text = fh.read()
    for a, b in swap:
        assert text.count(a) == 1, ("d_base.swaps: %s changed" % os.path.basename(path), text.count(a), a)
        text = text.replace(a, b)
    exec(compile(text, path, "exec"), {"__name__": "__main__", "__file__": path, "__builtins__": __builtins__})


if __name__ == "__main__":
    main()
