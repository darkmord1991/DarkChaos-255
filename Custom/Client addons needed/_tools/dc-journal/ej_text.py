"""Turns the journal texts of the 8.3.7 client into plain text for our journal.

Amounts of damage, healing and absorption are left out: retail's numbers do not hold on this server. Percentages,
durations, radii, periods and stacks stay, with our own spell's value where we have that spell.
"""
import collections
import csv
import re

import ej_common as C

AMOUNT, NONE = "\x02", "\x01"                   # an amount that is left out / a value nobody knows
OPEN, CLOSE = "\x03", "\x04"                    # around the name of a spell
AMOUNT_EFFECTS = {"2", "7", "9", "10", "62"}
AURA_EFFECTS = {"6", "27", "35", "65", "119", "128", "143", "202"}
AMOUNT_AURAS = {"3", "8", "15", "53", "69", "84", "300", "301"}
SCHOOL = (r"(?:(?:additional|Physical|Fire|Frost|Nature|Shadow|Holy|Arcane|Shadowflame|Shadowfrost|Frostfire|Froststorm|"
          r"Stormstrike|Spellstorm|Firestorm|Chaos|Fel|Magic|magical|physical|melee|fall|falling|total|Radiant|Plague|"
          r"Astral|Volcanic|Holystrike|Shadowstrike|Elemental|Cosmic|Spellshadow|Spellfire|Felfire|and|or) )*")
WORTH = SCHOOL + r"(?:damage|healing|health|absorb)"
UNKNOWN = []                                    # texts with a value nobody knows, for a look by eye
COLOUR = "|cff20407a"                           # names of spells inside a text


def table(name, wanted=None, key="ID"):
    """Rows of a big table whose key is wanted; plain csv rows, much faster than DictReader."""
    with open(C.WORK + "bfa/" + name + ".csv", encoding="utf-8-sig", newline="") as fh:
        read = csv.reader(fh)
        head = next(read)
        k = head.index(key)
        for row in read:
            if wanted is None or row[k] in wanted:
                yield dict(zip(head, row))


class Spells:
    def __init__(self, first):
        """first: every spell id a section names. Spells named inside texts are followed."""
        self.name = {r["ID"]: r["Name_lang"] for r in table("SpellName")}
        self.desc = {r["ID"]: r["Description_lang"] for r in table("Spell")}
        ids, todo = set(), {i for i in first if i in self.name}
        while todo:
            ids |= todo
            todo = {i for t in todo for i in re.findall(r"\d{4,}", self.desc.get(t, "")) if i in self.name} - ids
        self.effect = collections.defaultdict(dict)
        for r in table("SpellEffect", ids, "SpellID"):
            old = self.effect[r["SpellID"]].get(int(r["EffectIndex"]))
            if old is None or (old["DifficultyID"] != "0" and r["DifficultyID"] == "0"):
                self.effect[r["SpellID"]][int(r["EffectIndex"])] = r
        length = {r["ID"]: int(r["Duration"]) for r in table("SpellDuration")}
        self.radius = {r["ID"]: float(r["RadiusMax"] or 0) or float(r["Radius"] or 0) for r in table("SpellRadius")}
        reach = {r["ID"]: float(r["RangeMax[0]"]) for r in table("SpellRange")}
        self.duration, self.range = {}, {}
        for r in table("SpellMisc", ids, "SpellID"):
            if r["SpellID"] not in self.duration or r["DifficultyID"] == "0":
                self.duration[r["SpellID"]] = length.get(r["DurationIndex"], 0)
                self.range[r["SpellID"]] = reach.get(r["RangeIndex"], 0)
        self.aura = {r["SpellID"]: r for r in table("SpellAuraOptions", ids, "SpellID")}
        self.limit = {r["SpellID"]: r for r in table("SpellTargetRestrictions", ids, "SpellID")}
        self.ours, self.ours_by_name = {}, collections.defaultdict(list)
        for r in C.dbc("Spell"):
            i = r["ID"]
            self.ours[i] = r["Name_Lang_enUS"]
            self.ours_by_name[r["Name_Lang_enUS"].lower()].append(int(i))
            if i in ids and r["Name_Lang_enUS"] == self.name[i]:
                self.effect[i] = self.merged(self.effect[i], r)
        self.open = collections.Counter()       # tokens nobody could resolve

    @staticmethod
    def merged(effects, ours):
        """Our own spell's base points, where its effect is the same one."""
        out = {}
        for k, e in effects.items():
            e = dict(e)
            n = str(k + 1)
            if k < 3 and ours["Effect_" + n] == e["Effect"] and ours["EffectAura_" + n] == e["EffectAura"]:
                points = int(ours["EffectBasePoints_" + n]) + int(ours["EffectDieSides_" + n])
                if points:
                    e["EffectBasePointsF"] = str(points)
            out[k] = e
        return out

    def raw(self, spell, kind, index):
        """The number behind one token, or None."""
        e, k = self.effect.get(spell, {}).get(index - 1), kind.lower()
        every = [e] + list(self.effect.get(spell, {}).values())
        if k in "smwo":
            return abs(float(e["EffectBasePointsF"])) if e else None
        if k == "e":
            return abs(float(e["EffectAmplitude"])) if e else None
        if k == "x":
            return float(e["EffectChainTargets"]) if e else None
        if k == "t":
            return next((int(x["EffectAuraPeriod"]) / 1000.0 for x in every if x and int(x["EffectAuraPeriod"])), None)
        if k == "a":
            return next((self.radius[x[f]] for x in every if x for f in ("EffectRadiusIndex[1]", "EffectRadiusIndex[0]")
                         if self.radius.get(x[f])), None)
        if k == "d":
            ms = self.duration.get(spell, 0)
            return ms / 1000.0 if ms > 0 else None
        if k in "uhn":
            got = self.aura.get(spell)
            return float(got[{"u": "CumulativeAura", "h": "ProcChance", "n": "ProcCharges"}[k]]) or None if got else None
        if k == "i":
            got = self.limit.get(spell)
            return float(got["MaxTargets"]) or None if got else None
        return self.range.get(spell) or None if k == "r" else None

    def is_amount(self, spell, index):
        e = self.effect.get(spell, {}).get(index - 1)
        return bool(e) and (e["Effect"] in AMOUNT_EFFECTS or (e["Effect"] in AURA_EFFECTS and e["EffectAura"] in AMOUNT_AURAS))

    def seconds(self, spell):
        got = self.raw(spell, "d", 1)
        if got is None:
            return NONE
        return "%s min" % number(got / 60) if got == 60 or got >= 120 else "%s sec" % number(got)


def number(v):
    v = round(v, 1)
    return str(int(v)) if v == int(v) else str(v)


def split_brackets(text, at):
    """text[at] is '[': the inside and the position behind the matching ']'."""
    depth = 0
    for i in range(at, len(text)):
        depth += {"[": 1, "]": -1}.get(text[i], 0)
        if depth == 0:
            return text[at + 1:i], i + 1
    return text[at + 1:], len(text)


def conditions(text):
    """$?cond[a]?cond2[b][c]: the part that holds here (never Mythic, no talents)."""
    while True:
        at = text.find("$?")
        if at < 0:
            return text
        pos, chosen, done = at + 1, "", False
        while pos < len(text) and text[pos] in "?[":
            holds = True
            if text[pos] == "?":
                end = text.find("[", pos)
                if end < 0:
                    return text[:at]
                holds = bool({int(x) for x in re.findall(r"diff(\d+)", text[pos:end])} & {1, 2, 3, 4, 5, 6, 14, 15})
                pos = end
            part, pos = split_brackets(text, pos)
            if holds and not done:
                chosen, done = part, True
        text = text[:at] + chosen + text[pos:]


class Texts:
    def __init__(self, spells):
        self.S = spells

    def spell_text(self, spell, seen=()):
        if spell in seen or not self.S.desc.get(spell):
            return ""
        return self.tokens(self.S.desc[spell], spell, seen + (spell,))

    def tokens(self, text, own="0", seen=()):
        """Every token with a number or a name in it; amounts and unknown values become marks for clean()."""
        S = self.S
        text = conditions(text.replace("\r", ""))
        text = re.sub(r"\$@spelldesc(\d+)", lambda m: self.spell_text(m.group(1), seen), text)
        text = re.sub(r"\$@spellname(\d+)", lambda m: OPEN + S.name.get(m.group(1), "") + CLOSE, text)
        text = re.sub(r"\$@spell[a-z]+\d+", "", text)
        text = re.sub(r"(?:\|c[0-9a-fA-F]{8})?\|Hspell:\s*\d+[^|]*\|h\[?([^|]*?)\]?\|h(?:\|r)?", OPEN + r"\1" + CLOSE, text)
        text = re.sub(r"\|c[0-9a-fA-F]{8}|\|r|\|T[^|]*\|t", "", text)

        def expression(m):
            bad = []

            def value(t):
                got = S.raw(t.group(1) or own, t.group(2), int(t.group(3) or 1))
                if got is None:
                    bad.append(1)
                return repr(got or 0)
            inner = re.sub(r"\$(\d*)([A-Za-z])(\d?)", value, m.group(1))
            if bad or not re.fullmatch(r"[\d.+\-*/() ]+", inner):
                return NONE
            try:
                got = abs(eval(inner, {"__builtins__": {}}))        # digits and operators only, checked above
            except (SyntaxError, ZeroDivisionError):
                return NONE
            return number(got) if m.string[m.end():m.end() + 1] == "%" else AMOUNT
        text = re.sub(r"\$\{([^}]*)\}(?:\.\d)?", expression, text)

        def token(m):
            divide, times, spell, kind, index = m.groups()
            spell, i, k = spell or own, int(index or 1), kind.lower()
            after = m.string[m.end():m.end() + 80]
            if k == "d":
                return S.seconds(spell)
            if k in "smwo" and not after.startswith("%"):
                if k == "o" or S.is_amount(spell, i) or re.match(r"\s*" + WORTH, after):
                    return AMOUNT
            got = S.raw(spell, kind, i)
            if not got:
                return NONE
            shown = number(got / float(divide or 1) * float(times or 1))
            return NONE if shown == "0" else shown
        text = re.sub(r"\$(?:/(\d+);)?(?:\*(\d+);)?(\d*)([sSmMwWoOdDtTaAuUhHnNxXiIrReE])(\d?)(?![A-Za-z])", token, text)
        text = re.sub(r"\$(\d+)d(?=[A-Za-z])", lambda m: S.seconds(m.group(1)) + " ", text)

        def plural(m):
            before = re.findall(r"\d+(?:\.\d)?", m.string[max(0, m.start() - 25):m.start()])
            return m.group(1) if before and before[-1] == "1" else m.group(2)
        text = re.sub(r"\$[lL]([^:;]*):([^;]*);", plural, text)
        return re.sub(r"\$[gG]([^:;]*):([^;]*);", r"\1", text)

    @staticmethod
    def clean(t):
        """Takes out what the left-out amounts leave behind."""
        if NONE in t:
            UNKNOWN.append(t)
        t = re.sub(r"\d[\d,]{3,}(?= " + WORTH + ")", AMOUNT, t)
        t = re.sub(r"(?<= for )\d{4,}(?= (?:per|every|each) )", AMOUNT, t)
        t = re.sub(r"([Hh]eal\w*\b[^.]*?) for \x02 (?:health|healing)\b", r"\1", t)
        t = re.sub(r" with \x02 (?:health|absorb)\b", "", t)
        t = t.replace(AMOUNT + "%", NONE + "%")
        t = re.sub("\x02(?: ?(?:to|-|and) ?\x02)+", AMOUNT, t)
        t = re.sub(r" (?:by|for) \d{4,}(?![\d%]| (?:sec|yards))|\b\d{4,} (?=mana)", "", t)
        t = re.sub(r"\x01% of (?=(?:the|their|its|his|her|each|all|maximum|total|max|current)\b)", "part of ", t)
        t = re.sub(r"\b(?:up to|a total of|equal to|roughly|approximately|about|over) \x02 (?=" + WORTH + ")", "", t)
        t = re.sub(r"\ban? (?:additional|extra) \x02 ?", "additional ", t)
        t = re.sub(r"\ba \x02 (?=" + WORTH + ")", "", t)
        t = re.sub(r"\x02 of (?=their|its|his|her|the)", "some of ", t)
        t = re.sub(r" (?:for|by|of|up to|with)(?: an additional| up to| a total of)? \x02(?= (?:every|each|per|over|on|and|to|when|while"
                   r"|in|if|until|at|as|for|within)\b|[.,;:)\n]|$)", "", t)
        t = re.sub("\x02 ?", "", t)
        t = re.sub(r"\ban additional (?=" + WORTH + ")", "additional ", t)
        t = re.sub(r",? (?:for|every|within|over|of|by|lasting|lasts|after|in|up to|to|once every|stacking up to)(?: an?| the| up to)? \x01"
                   r"(?:[ -]?(?:yards?|yds?|seconds?|sec|minutes?|min|times|%)(?:\.(?= [a-z]))?)?(?: of (?=[Tt]he))?(?: radius| area)?", "", t)
        t = re.sub("\x01%? ?", "", re.sub(r" *\bLasts \x01\.?", "", t))
        t = re.sub(r"less than \d{4,} current health", "little health left", t)
        t = re.sub(r"\(\s*\)", "", t)
        t = re.sub(r"\b(sec|min) (?:sec(?:ond)?s?|min(?:ute)?s?)\b\.?", r"\1", t)
        t = re.sub(r"[ \t]{2,}", " ", t)
        t = re.sub(r" +([.,;:])", r"\1", t)
        t = re.sub(r"\.\.(?!\.)", ".", t)
        t = re.sub(r"\b(the|by|for|to|and|this|of|in|together) \1\b", r"\1", t)
        t = re.sub(r"\b(?:Normal and Raid Finder|Raid Finder and Normal) [Dd]ifficult(?:ies|y)", "Normal difficulty", t)
        t = re.sub(r" *\n *", "\n", t)
        t = re.sub(r"\n{3,}", "\n\n", t)
        return t.strip().strip(",;").strip()

    @staticmethod
    def macros(text, own_modes, to_modes):
        """$[!16 text$] with our own difficulty numbers; a text for every difficulty stays bare, one for none goes."""
        text = text.replace("\r", "").replace("\xa0", " ")

        def one(m):
            bang, ids, inner = m.groups()
            modes = 0
            for x in re.findall(r"\d+", ids):
                modes |= to_modes(int(x))
            modes &= own_modes
            if not modes:
                return ""
            if bang and text[:m.start()].rstrip(" ")[-1:] not in ("", "\n") and inner[:1] != "\n":
                inner = "\n" + inner           # a warning starts a line of its own
            if modes == own_modes:
                return inner
            return "$[%s%s %s$]" % (bang, ",".join(str(k + 1) for k in range(4) if modes >> k & 1), inner)
        return re.sub(r"\$\[\s*(!?)((?:\d+\s*,\s*)*\d+),?[ \n]?(.*?)\$\]", one, text, flags=re.S)

    def finish(self, text, bullets):
        """Names in colour, bullets only where the page can draw them."""
        parts = re.split(r"(\$\[!?[\d,]+[ \n].*?\$\])", text, flags=re.S)
        for i in range(0, len(parts), 2):
            loose = parts[i].replace("$]", "")          # retail has a few loose ends
            parts[i] = loose.replace(OPEN + CLOSE, "").replace(OPEN, COLOUR).replace(CLOSE, "|r")
        text = re.sub("[\x03\x04]", "", "".join(parts))
        if not bullets:
            text = re.sub(r"\s*\$bullet;\s*", "\n- ", text).strip()
        for left in re.findall(r"\$(?!\[!?\d|\]|bullet;).{0,12}", text):
            self.S.open[left] += 1
        return re.sub(r"(\$\[!?[\d,]+)\n", r"\1 \n", text)      # the first blank only ends the numbers
