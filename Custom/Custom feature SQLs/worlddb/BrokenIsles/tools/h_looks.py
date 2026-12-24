#!/usr/bin/env python3
"""People of Legion's Dalaran that have no spawn on map 1413: their looks for the looks part.

    python h_looks.py          writes K:/tmp/legion_step3/dalaran/looks_needed.csv

One line per creature and display id. `state`: ready = our look exists (no work); needed = the hub shows a stand-in or
leaves the creature out until the look is there; not wanted = the hub does not place it, whatever its look.
When a needed look is in looks/ (out/p2_looks_map.json), run h_dalaran.py again: it takes the look and drops the stand-in.
"""
import collections
import csv
import os

import h_dalaran_data as D
import legion_common as lc

OUT = "K:/tmp/legion_step3/dalaran/looks_needed.csv"
LIVE = "K:/tmp/legion_step3/foundations/out/d1413.tsv"      # names on map 1413 (dalaran_overlap.py)
CITY = 7502
RACE = {1: "human", 2: "orc", 3: "dwarf", 4: "night elf", 5: "undead", 6: "tauren", 7: "gnome", 8: "troll", 9: "goblin", 10: "blood elf",
        11: "draenei", 22: "worgen", 24: "pandaren", 27: "nightborne"}
WHY = {40441: "a teleporter stands in this place", 93538: "no archaeology on DC", 97012: "her neighbour Abra Cadabra sells wands", 97212: "invisible helper",
       86183: "hunter's beast of a class hall quest", 94141: "class hall", 105908: "class hall", 99501: "class hall", 96183: "story", 119226: "story",
       115264: "Blood of Sargeras trader, no such currency", 116408: "clickable gem, nothing here uses it", 116419: "clickable gem, nothing here uses it",
       116420: "clickable gem, nothing here uses it"}
PVP = {119272, 119484, 119486, 119487, 120687, 120906}


def table(name):
    with open("%s/%s.csv" % (lc.CSV_DIR, name), encoding="utf-8-sig", newline="") as fh:
        return {int(r["ID"]) for r in csv.DictReader(fh)}


def main():
    with open(LIVE, encoding="utf-8", errors="replace") as fh:
        live = {p[4] for p in (x.rstrip("\n").split("\t") for x in fh) if p[0].isdigit()}
    db = lc.Db("bfa")
    names = {r["entry"]: dict(r) for r in db.q("SELECT * FROM creature_template")}
    spawns = collections.defaultdict(list)
    for s in db.spawns("creature", lc.MAP):
        if CITY in (s["zone"], s["area"]) and s["y"] > 4000 and s["z"] > 500 and names[s["id"]]["name"] not in live:
            spawns[s["id"]].append(s)
    shows = db.displays(spawns)
    info = {int(r["ID"]): r for r in lc.wago("CreatureDisplayInfo")}
    extra = {int(r["ID"]): r for r in lc.wago("CreatureDisplayInfoExtra")}
    ours, have = table("CreatureDisplayInfo"), D.Hub.looks()
    stand = {e: p.look for e, p in D.NEW.items() if p.look} | {D.SURTEES: D.SURTEES_LOOK[0]}
    placed = set(D.NEW) | set(D.PETS) | {D.SURTEES, 96813}
    rows = []
    for e, at in sorted(spawns.items()):
        t, s = names[e], at[0]
        for d in sorted(shows[e]):
            i = info.get(d)
            x = extra.get(int(i["ExtendedDisplayInfoID"])) if i else None
            ready = d in ours or d in have
            if e in placed:
                state = "ready" if ready else "needed"
            else:
                state = "not wanted"
            rows.append({
                "display_id": d, "state": state, "creature": e, "name": t["name"], "subname": t.get("subname") or "", "spawns": len(at),
                "x": round(s["x"], 1), "y": round(s["y"], 1), "z": round(s["z"], 1),
                "race": RACE.get(int(x["DisplayRaceID"]), x["DisplayRaceID"]) if x else "", "sex": ("male", "female")[int(x["DisplaySexID"])] if x else "",
                "model_id": i["ModelID"] if i else "", "look_in_client": "yes" if ready else "no", "our_display": have.get(d, d if d in ours else ""),
                "stand_in": "" if ready or e not in placed else stand.get(e, "none: not placed yet"),
                "why_not": "" if e in placed else WHY.get(e, "PvP season vendor or gladiator" if e in PVP else "")})
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    with open(OUT, "w", encoding="utf-8", newline="") as fh:
        w = csv.DictWriter(fh, list(rows[0]), lineterminator="\n")
        w.writeheader()
        w.writerows(rows)
    n = collections.Counter(r["state"] for r in rows)
    print("%d creatures, %d spawns, %d displays: %s" % (len(spawns), sum(map(len, spawns.values())), len(rows), dict(n)))
    print("needed:", " ".join(str(r["display_id"]) for r in rows if r["state"] == "needed"))
    print("no reason given:", [r["creature"] for r in rows if r["state"] == "not wanted" and not r["why_not"]])
    print("wrote", OUT)


if __name__ == "__main__":
    main()
