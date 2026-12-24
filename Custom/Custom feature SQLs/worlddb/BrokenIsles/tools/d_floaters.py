"""Broken Isles five-mans and raids: d_floaters.py <Folder>...: creatures whose script switches levitation on although their movement row allows
no flight and flags_extra lacks 0x200. The core takes it off again at their next step (Creature::UpdateMovementFlags). Read only; a list to look at."""
import csv, glob, re, sys
sys.path.append("K:/Dark-Chaos/DarkChaos-255-Master/Custom/Custom feature SQLs/worlddb/Uldum/tools")
from sqlrows_lite import table_rows
for f in sys.argv[1:]:
    d = "K:/tmp/legion_step3/dungeons/%s/" % f
    t = "".join(open(p, encoding="utf-8").read() for p in glob.glob(d + "sql/%s/02_templates.sql" % f))
    tpl = {int(r["entry"]): r for r in table_rows(t, "creature_template")}
    mov = {int(r["CreatureId"]): r for r in table_rows(t, "creature_template_movement")}
    for p in glob.glob(d + "cpp/BrokenIsles/*/*.cpp"):
        x = open(p, encoding="utf-8").read()
        for cls, body in re.findall(r"^struct (\w+)[^\n]*\n\{(.*?)^\};", x, re.S | re.M):
            if not re.search(r"\bme->SetDisableGravity\((?!false)|\bme->SetCanFly\((?!false)", body):
                continue
            m = re.search(r"^ \*   %s\s+creature ([\d, ]+)" % cls, x, re.M)
            for e in [int(i) for i in re.findall(r"\d+", m.group(1))] if m else []:
                r, fl = tpl.get(e), mov.get(e, {}).get("Flight")
                if str(fl) in ("0", "None") and r is not None and not int(r["flags_extra"]) & 0x200:
                    print(f, e, r["name"], "| script", cls, "| Flight", fl, "| flags_extra", hex(int(r["flags_extra"])))
            if not m:
                print(f, "?", cls, "no script line with entries")
