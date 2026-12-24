#!/usr/bin/env python3
"""Broken Isles looks: the skeleton files (.skel) of the extracted models, a step between extracting and downporting.

    python legion_skeletons.py <folder with the extracted models> [--listfile csv]

A newer model can keep its bones and sequences in a file of its own (chunk SKID, and SKPD inside that file for a parent). The
baker reads such a file when it lies there, but does not ask for one that is missing: the model then comes out with 0 bones
(first seen on creature/sylvanas/sylvanas.m2). Reads the local retail client only; needs NODE_OPTIONS with nocdn.js."""
import os
import struct
import subprocess
import sys

WE = "K:/Dark-Chaos/wow.export-main"
INSTALL = "K:/UntouchedClients/World of Warcraft 12.07"


def chunks(data):
    at = 0
    while at + 8 <= len(data):
        size = struct.unpack_from("<I", data, at + 4)[0]
        yield data[at:at + 4], data[at + 8:at + 8 + size]
        at += 8 + size


def parents(path):
    """file numbers this model or skeleton needs"""
    with open(path, "rb") as fh:
        data = fh.read()
    if path.endswith(".m2") and data[:4] != b"MD21":
        return []
    out = []
    for name, body in chunks(data):
        if name == b"SKID":
            out.append(struct.unpack_from("<I", body)[0])
        elif name == b"SKPD":
            out.append(struct.unpack_from("<I", body, 8)[0])
    return [i for i in out if i]


def main():
    root = os.path.abspath(sys.argv[1]).replace("\\", "/")
    listfile = sys.argv[sys.argv.index("--listfile") + 1] if "--listfile" in sys.argv else WE + "/tools/.casc-cache/community-listfile.csv"
    look = [os.path.join(d, f) for d, _s, files in os.walk(root) for f in files if f.endswith(".m2")]
    names, done = {}, set()
    for turn in range(4):
        need = {i for p in look for i in parents(p)} - done
        if not need:
            break
        with open(listfile, encoding="utf-8", errors="replace") as fh:
            for line in fh:
                k, _, p = line.partition(";")
                if k.isdigit() and int(k) in need:
                    names[int(k)] = p.strip().lower()
        lost = sorted(need - set(names))
        if lost:
            raise SystemExit("skeletons without a name: %s" % lost)
        lst = root + "/skeletons.txt"
        with open(lst, "w", encoding="utf-8", newline="\n") as fh:
            fh.write("".join(names[i] + "\n" for i in sorted(need)))
        subprocess.run(["node", "tools/casc-extract.js", "extract", "--install", INSTALL, "--product", "wow", "--names-file", lst,
                        "--out", root], cwd=WE, check=True, stdout=subprocess.DEVNULL)
        os.remove(lst)
        look = [root + "/" + names[i] for i in need]
        gone = [p for p in look if not os.path.exists(p)]
        if gone:
            raise SystemExit("not in the local client: %s" % gone)
        done |= need
    print("skeletons:", len(done), sorted(names[i] for i in done))


if __name__ == "__main__":
    main()
