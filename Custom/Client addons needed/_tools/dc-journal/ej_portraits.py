"""Small round portraits (Portrait_model_<display>.blp) and boss banners for the journal, photographed in the test client.

A live model in the journal has no camera setting that suits every creature: many converted models have no head camera
or carry wrong size data. So every creature is photographed once with three settings and the best picture is kept. The
frames are DressUpModels with SetDisplayInfo: anything else shows an NPC of a player race plain white and a creature
with several shapes with all of them at once.

    python ej_portraits.py list      what is missing -> portraits/need.json, portraits/pages/NN.lua (for a look session)
    bash ej_portraits.sh             opens a look session of its own, runs the pages, saves portraits/shots/NN.png
    python ej_portraits.py pick      chooses a picture for each -> portraits/pick.json, portraits/sheet-*.png to look at
    python ej_portraits.py write     writes the .blp files into Custom/Client patches needed/Interface

The Model tab shows the creature itself, with the client's own camera. Where that one stands too close or sees nothing,
DarkChaos_ModelViews.lua names the display and the journal takes the camera fitted to the whole body:

    python ej_portraits.py list-models   pages with every creature of a Model tab, then ej_portraits.sh as above
    python ej_portraits.py views         judges the photographs at hand and brings DarkChaos_ModelViews.lua up to date

portraits-override.json beside this file overrules a choice ({"display": 0, 1, 2 or null}, "banner <display>" for the
banner alone): 0 head, 1 the client's own camera, 2 whole body fitted, null no picture (a model that shows nothing).
"""
import csv
import importlib.util
import json
import os
import re
import subprocess
import sys

from PIL import Image, ImageDraw

import ej_common as C

OUT = C.WORK + "portraits/"
OVERRIDE = os.path.join(os.path.dirname(os.path.abspath(__file__)), "portraits-override.json")
PORTRAITS, BANNERS = C.ART + "PORTRAITS/", C.ART + "EncounterJournal/"
SCREEN = (1920, 1080)
SMALL, LARGE = 128, 256                         # pixels of one picture in the screenshot
VARIANTS = 3

# Prints "kind, display, name, instance, encounter, icon" for every creature the journal shows.
LIST_LUA = r'''
bit = { band = function(a, b) return a & b end } UnitLevel = function() return 1 end
for _, f in ipairs({ "Custom_EncounterJournal_Data.lua", "DarkChaos_Content.lua", "DarkChaos_Instances.lua" }) do
    local h = assert(io.open(f, "rb")) local s = h:read("a") h:close()
    assert(load((s:gsub("^\239\187\191", ""):gsub("\\|", "|"):gsub("\\%$", "$")), "@" .. f))()
end
local name, shown = {}, {}
for inst, list in pairs(JOURNALENCOUNTER) do
    if JOURNALINSTANCE[inst] then for _, e in ipairs(list) do shown[e[1]], name[e[1]] = JOURNALINSTANCE[inst][1], e[2] end end
end
for _, s in pairs(JOURNALENCOUNTERSECTION) do
    if (s[4] or 0) > 0 and shown[s[7]] then print("head", s[4], s[2], shown[s[7]], name[s[7]], "") end
end
for enc, list in pairs(JOURNALENCOUNTERCREATURE) do
    if shown[enc] then
        local first for _, c in pairs(list) do if not first or c[6] < first[6] then first = c end end
        for _, c in pairs(list) do print(c == first and "boss" or "creature", c[3], c[1], shown[enc], name[enc], c[4]) end
    end
end
'''

PAGE_LUA = r'''
local IDS, SIZE, COLUMNS = {%s}, %d, %d
local f = DCJPortraits
if not f then
    f = CreateFrame("Frame", "DCJPortraits", UIParent)
    f:SetFrameStrata("TOOLTIP") f:SetFrameLevel(50) f:SetAllPoints(UIParent)
    local back = f:CreateTexture(nil, "BACKGROUND") back:SetAllPoints() back:SetTexture(0, 0, 0, 1)
    f.models = {}
end
GameTooltip:Hide()
for _, m in ipairs(f.models) do m:Hide() end
local pixel = 768 / (%d * UIParent:GetEffectiveScale())
local heads = {}
for i, id in ipairs(IDS) do
    for v = 0, 2 do
        local n = (i - 1) * 3 + v
        local m = f.models[n + 1]
        if not m then m = CreateFrame("DressUpModel", nil, f) m:SetFrameLevel(60) f.models[n + 1] = m end
        m:ClearAllPoints()
        m:SetPoint("TOPLEFT", f, "TOPLEFT", (n %% COLUMNS) * SIZE * pixel, -math.floor(n / COLUMNS) * SIZE * pixel)
        m:SetWidth((SIZE - 2) * pixel) m:SetHeight((SIZE - 2) * pixel) m:Show() m:ClearModel()
        m:SetDisplayInfo(id, v == 2)
        if v == 0 then heads[#heads + 1] = m end
    end
end
f.wait = 2.5
f:SetScript("OnUpdate", function(self, elapsed)
    self.wait = self.wait - elapsed
    if self.wait < 0 then self:SetScript("OnUpdate", nil) for _, m in ipairs(heads) do m:SetCamera(0) end end
end)
'''


def load(name):
    path = OUT + name
    if not os.path.exists(path):
        raise SystemExit("missing " + path)
    with open(path, encoding="utf-8") as fh:
        return json.load(fh)


def overrides():
    with open(OVERRIDE, encoding="utf-8") as fh:
        return json.load(fh)


def save(name, data):
    with open(OUT + name, "w", encoding="utf-8", newline="\n") as fh:
        json.dump(data, fh, indent=1)


def blp_tool():
    spec = importlib.util.spec_from_file_location("make_portraits", C.REPO + "Custom/Client addons needed/DC-PortraitCapture/make-portraits.py")
    tool = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(tool)
    return tool


def journal_creatures():
    os.makedirs(OUT + "pages", exist_ok=True)
    script = OUT + "list.lua"
    with open(script, "w", encoding="utf-8") as fh:
        fh.write(LIST_LUA)
    run = subprocess.run(["lua", script], cwd=C.ADDON, stdin=subprocess.DEVNULL, capture_output=True, check=True)
    return run.stdout.decode("utf-8").splitlines()


def wanted():
    """({display: names} without a portrait, [(display, boss, instance)] without a banner)"""
    have = {int(m.group(1)) for f in os.listdir(PORTRAITS) for m in [re.match(r"Portrait_model_(\d+)\.blp$", f, re.I)] if m}
    have |= {int(d) for d, v in overrides().items() if v is None}
    known = {int(r["ID"]) for r in C.dbc("CreatureDisplayInfo")}
    small, banners, unknown = {}, [], set()
    for line in journal_creatures():
        kind, display, name, instance, _, icon = (line.split("\t") + [""] * 6)[:6]
        display = int(display) if display.isdigit() else 0
        if display and display not in known:
            unknown.add("%d %s (%s)" % (display, name, instance))
            continue
        if display and display not in have:
            small.setdefault(display, set()).add("%s (%s)" % (name, instance))
        if kind == "boss" and display and not os.path.exists(BANNERS + "UI-EJ-BOSS-DC-%d.blp" % display):
            file = re.sub(r"(?i)\.blp$", "", icon.split("\\")[-1])
            if file.lower() in ("", "nil", "ui-ej-boss-default") or not os.path.exists(BANNERS + file + ".blp"):
                banners.append((display, name, instance))
    return {d: sorted(v) for d, v in sorted(small.items())}, sorted(set(banners)), sorted(unknown)


def model_displays():
    """Every display a Model tab shows and the client knows."""
    known = {int(r["ID"]) for r in C.dbc("CreatureDisplayInfo")}
    out = {}
    for line in journal_creatures():
        kind, display, name, instance = line.split("\t")[:4]
        if kind != "head" and display.isdigit() and int(display) in known:
            out.setdefault(int(display), ["%s (%s)" % (name, instance)])
    return dict(sorted(out.items()))


def pages(displays, size):
    columns = SCREEN[0] // size // VARIANTS * VARIANTS
    each = columns // VARIANTS * (SCREEN[1] // size)
    return columns, [displays[i:i + each] for i in range(0, len(displays), each)]


def step_list_models():
    make_pages(model_displays(), [])


def step_list():
    small, banners, unknown = wanted()
    make_pages(small, banners)
    print("displays the client does not know (%d): %s" % (len(unknown), "; ".join(unknown)))


def make_pages(small, banners):
    for f in os.listdir(OUT + "pages"):
        os.remove(OUT + "pages/" + f)
    plan = []
    for displays, size in ((list(small), SMALL), (sorted({b[0] for b in banners}), LARGE)):
        columns, parts = pages(displays, size)
        for part in parts:
            name = "%03d" % (len(plan) + 1)
            with open(OUT + "pages/" + name + ".lua", "w", encoding="utf-8", newline="\n") as fh:
                fh.write(PAGE_LUA % (",".join(map(str, part)), size, columns, SCREEN[1]))
            plan.append({"page": name, "size": size, "columns": columns, "displays": part})
    save("need.json", {"small": small, "banners": banners, "plan": plan})
    print("%d creatures, %d banners, %d pages" % (len(small), len(banners), len(plan)))


def cut(plan, size):
    """{display: [three pictures]} out of the screenshots with this picture size"""
    out = {}
    for page in plan:
        if page["size"] != size:
            continue
        shot = Image.open(OUT + "shots/" + page["page"] + ".png").convert("RGB")
        if shot.size != SCREEN:
            raise SystemExit("%s is %s, not %s" % (page["page"], shot.size, SCREEN))
        for i, display in enumerate(page["displays"]):
            cells = []
            for v in range(VARIANTS):
                n = i * VARIANTS + v
                x, y = n % page["columns"] * size, n // page["columns"] * size
                cells.append(shot.crop((x + 1, y + 1, x + size - 3, y + size - 3)))
            out[display] = cells
    return out


def facts(picture):
    """(share of the middle disc that is not black, share of it that is white, number of clearly different colours)"""
    small = picture.resize((32, 32), Image.BOX)
    seen = [small.getpixel((x, y)) for x in range(32) for y in range(32) if (x - 15.5) ** 2 + (y - 15.5) ** 2 < 240]
    lit = [p for p in seen if max(p) > 14]
    white = [p for p in lit if min(p) > 95 and max(p) - min(p) < 14]
    return len(lit) / len(seen), len(white) / max(1, len(lit)), len({(r >> 4, g >> 4, b >> 4) for r, g, b in lit})


def choose(cells):
    """The head if it is there, else the client's own view, else the whole body; None when nothing is worth showing."""
    got = [facts(c) for c in cells]
    for v, least in ((0, 0.22), (1, 0.14), (2, 0.08), (0, 0.1), (1, 0.06)):
        share, white, colours = got[v]
        if share >= least and colours >= 5 and white < 0.75:
            return v
    return None


def framed(picture):
    """The creature fills the picture: cut to it, a tall figure to its upper part; a dark one is brightened."""
    grey = picture.convert("L").point(lambda p: 255 if p > 14 else 0)
    box = grey.getbbox()
    if not box:
        return picture
    left, top, right, bottom = box
    width, height, full = right - left, bottom - top, picture.size[0]
    tall = height > width * 1.4
    side = max(width * 1.05, height * 0.55) if tall else max(width, height) * 1.12
    side = int(min(full, max(side, full * 0.3)))
    x = (left + right - side) // 2
    y = top - side // 16 if tall else (top + bottom - side) // 2
    x, y = (min(max(0, k), full - side) for k in (x, y))
    picture = picture.crop((x, y, x + side, y + side))
    light = sorted(p for p in picture.convert("L").getdata() if p > 14)
    bright = light[len(light) * 95 // 100] if light else 255
    gain = min(1.7, 150 / bright)
    return picture.point(lambda p: min(255, int(p * gain))) if gain > 1.05 else picture


def sheet(name, cells, picked, names):
    """Contact sheets: the three pictures of each display, the chosen one framed, and what comes out of it."""
    ids = list(cells)
    for part in range(0, len(ids), 84):
        img = Image.new("RGB", (6 * 313, 14 * 92), (40, 40, 60))
        draw = ImageDraw.Draw(img)
        for k, d in enumerate(ids[part:part + 84]):
            x, y = k % 6 * 313, k // 6 * 92
            if picked.get(str(d)) is not None:
                img.paste(framed(cells[d][picked[str(d)]]).resize((74, 74), Image.LANCZOS), (x + 233, y + 2))
            for v, c in enumerate(cells[d]):
                img.paste(c.resize((74, 74), Image.LANCZOS), (x + 2 + v * 77, y + 2))
                if picked.get(str(d)) == v:
                    draw.rectangle((x + 1 + v * 77, y + 1, x + 76 + v * 77, y + 76), outline=(255, 200, 0), width=2)
            draw.text((x + 3, y + 78), ("%d %s" % (d, names(d)))[:50], fill=(255, 255, 255) if picked.get(str(d)) is not None else (255, 90, 90))
        img.save(OUT + "sheet-%s-%02d.png" % (name, part // 84 + 1))


def step_pick():
    need, override = load("need.json"), overrides()
    for f in os.listdir(OUT):
        if f.startswith("sheet-"):
            os.remove(OUT + f)
    result = {}
    names = {int(d): v[0] for d, v in need["small"].items()}
    names.update({b[0]: b[1] for b in need["banners"]})
    for kind, size in (("small", SMALL), ("banner", LARGE)):
        cells = cut(need["plan"], size)
        picked = {str(d): override.get("%s %d" % (kind, d), override.get(str(d), choose(c))) for d, c in cells.items()}
        result[kind] = picked
        sheet(kind, cells, picked, lambda d: names.get(d, ""))
        count = [sum(1 for v in picked.values() if v == k) for k in (0, 1, 2, None)]
        print("%s: head %d, own view %d, whole body %d, none %d" % ((kind,) + tuple(count)))
    save("pick.json", result)


def cut_off(picture):
    """(share of the upper edge that is lit, share of the picture that is lit, extent of the creature)"""
    grey = picture.convert("L").point(lambda p: 255 if p > 14 else 0)
    width, height = grey.size
    box = grey.getbbox() or (0, 0, 0, 0)
    top = sum(1 for x in range(width) if max(picture.getpixel((x, 1))) > 40)
    lit = grey.histogram()[255]
    return top / width, lit / (width * height), max((box[2] - box[0]) / width, (box[3] - box[1]) / height)


def step_views():
    """The fitted camera, where the client's own one cuts the creature off or misses it and the fitted one does not."""
    path = C.ADDON + "DarkChaos_ModelViews.lua"
    fitted = set()
    if os.path.exists(path):
        with open(path, encoding="utf-8") as fh:
            fitted = {int(n) for n in re.findall(r"\[(\d+)\]", fh.read())}
    need = load("need.json")
    names = {int(d): v[0] for d, v in need["small"].items()}
    cells = cut(need["plan"], SMALL)
    for display, (_, own, whole) in cells.items():
        top, lit, _ = cut_off(own)
        whole_top, whole_lit, extent = cut_off(whole)
        fitted.discard(display)
        tiny = whole_lit < 0.045 and lit > 0.5    # green dragons: a dot in the distance is worse than head and chest
        if (lit < 0.02 or top > 0.12) and whole_lit > 0.03 and whole_top < 0.05 and extent > 0.35 and not tiny:
            fitted.add(display)
    with open(path, "w", encoding="utf-8", newline="\n") as fh:
        fh.write("-- Generated by _tools/dc-journal/ej_portraits.py views; do not edit by hand.\n"
                 "-- Displays which the client's own camera cuts off or misses: the Model tab fits its camera to the body\n"
                 "-- (C_Creature:ShowDisplay). Only our own client can do that.\n"
                 "DCJournal_FittedModels = {\n")
        ids = sorted(fitted)
        for i in range(0, len(ids), 10):
            fh.write("    " + " ".join("[%d] = true," % d for d in ids[i:i + 10]) + "\n")
        fh.write("}\n")
    print("%d photographed, %d of all fitted" % (len(cells), len(fitted)))
    sheet("views", cells, {str(d): 2 if d in fitted else 1 for d in cells}, lambda d: names.get(d, ""))


def disc(size):
    big = Image.new("L", (size * 4, size * 4), 0)
    ImageDraw.Draw(big).ellipse((2, 2, size * 4 - 3, size * 4 - 3), fill=255)
    return big.resize((size, size), Image.LANCZOS)


def step_write():
    need, pick, tool = load("need.json"), load("pick.json"), blp_tool()
    done = [0, 0]
    round_mask = disc(64)
    for d, c in cut(need["plan"], SMALL).items():
        v = pick["small"][str(d)]
        if v is not None:
            img = framed(c[v]).resize((64, 64), Image.LANCZOS).convert("RGBA")
            img.putalpha(round_mask)
            tool.write_blp(img, PORTRAITS + "Portrait_model_%d.blp" % d)
            done[0] += 1
    mask = tool.read_blp(tool.DEFAULT_MASK)
    large = cut(need["plan"], LARGE)
    for d, name, _ in need["banners"]:
        v = pick["banner"][str(d)]
        if v is not None:
            tool.write_blp(tool.build_banner(framed(large[d][v]).convert("RGBA"), mask), BANNERS + "UI-EJ-BOSS-DC-%d.blp" % d)
            done[1] += 1
    print("written: %d portraits, %d banners" % tuple(done))


if __name__ == "__main__":
    steps = {"list": step_list, "pick": step_pick, "write": step_write, "list-models": step_list_models, "views": step_views}
    if len(sys.argv) != 2 or sys.argv[1] not in steps:
        raise SystemExit(__doc__)
    steps[sys.argv[1]]()
