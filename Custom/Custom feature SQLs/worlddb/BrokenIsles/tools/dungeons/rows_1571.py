#!/usr/bin/env python3
"""Court of Stars (1571): 14_script_rows.sql, the rows the scripts need and no importer writes: the clues about the spy, three speakers'
lines, auras that belong to the district only, the quest. Texts: broadcast_text of the 7.3.5 hotfixes.

    .venv/Scripts/python.exe -B -X utf8 dungeons/rows_1571.py </dev/null
"""
import sqlite3

OUT = "K:/tmp/legion_step3/dungeons/CourtOfStars/sql/CourtOfStars/"
con = sqlite3.connect("file:K:/tmp/legion_step0/db/argus_hotfixes.sqlite?mode=ro", uri=True)
con.row_factory = sqlite3.Row
BT = {}
for r in con.execute("SELECT * FROM broadcast_text WHERE ID BETWEEN 111689 AND 111757"):
    BT[dict(r)["ID"]] = next((v for v in dict(r).values() if isinstance(v, str) and len(v) > 10), "")
# npc_text -> its lines. 29227 (female) comes with the import
INTRO = 29218
TEXTS = {29218: range(111690, 111698), 29228: (111689, 111698, 111699, 111700), 29236: range(111705, 111709), 29235: range(111709, 111713),
         29230: range(111713, 111717), 29229: range(111717, 111721), 29233: range(111745, 111749), 29234: range(111749, 111753),
         29231: (111753, 111754), 29232: (111756, 111757)}
# (menu the gossip opens with, menu of the clue, npc_text of the clue)
CLUES = [(19728, 19729, 29228), (19731, 19730, 29227), (19749, 19748, 29229), (19751, 19750, 29230), (19753, 19752, 29231),
         (19755, 19754, 29232), (19757, 19756, 29233), (19759, 19758, 29234), (19761, 19760, 29235), (19763, 19762, 29236)]
_ELISANDE = "Elisande before Melandrus' fight"
TALK = [(110443, 0, 0, "Random? Do you not find it striking that each body found is decorated with a dawn lily? The same flower adored by Thalyssra?",
         12, 0, _ELISANDE),
        (110443, 1, 0, "Do you expect me to waste time chattering with vapid nobles even as my enemies close in? Look there, you fool! "
         "We are not alone.", 12, 0, _ELISANDE),
        (110443, 2, 0, "Yet another failure, Melandrus. Consider this your chance to correct it. Dispose of these outsiders. "
         "I must return to the Nighthold.", 12, 0, _ELISANDE),
        (104694, 0, 0, "Hey, keep it down out there! We're trying to have a party!", 14, 25, "a citizen after Gerdo's death"),
        (106468, 1, 0, "Not like that, $n! Without your disguise the guards will know you at once. Come to me first.", 12, 0,
         "Ly'leth, to who walks into the hall without a mask (DC's own line)")]
ZONE = 8079
MASKS = (211081, 211084, 211093, 211102, 213213)
QUEST, THALYSSRA = 43314, 97140
REWARD = ("<Thalyssra closes her hand around the stone.>$b$bHe brought this upon himself.$b$bI will not dwell on the past. Without him "
          "Elisande is weaker, and we are one step closer to undoing the harm she has done to the shal'dorei.")


def q(s):
    return "'%s'" % s.replace("'", "''")


def ids(rows):
    return ",".join(str(x) for x in sorted(set(rows)))


def npc_text(i, lines):
    row, lines = [str(i)], list(lines)
    for n in range(8):
        t = BT[lines[n]] if n < len(lines) else None
        row += [q(t), q(t), "0", "0", "1"] if t else ["NULL", "NULL", "0", "0", "0"]
        row += ["0"] * 6
    return "(%s,26972)" % ",".join(row)


cols = ["ID"]
for n in range(8):
    cols += ["text%d_0" % n, "text%d_1" % n, "BroadcastTextID%d" % n, "lang%d" % n, "Probability%d" % n] + ["em%d_%d" % (n, k) for k in range(6)]
cols.append("VerifiedBuild")
menus = [(a, INTRO) for a, _, _ in CLUES] + [(b, t) for _, b, t in CLUES if b != 19730]
do, undo = [], []


def put(table, columns, rows, gone):
    do.append("DELETE FROM `%s` WHERE %s;\nINSERT INTO `%s` (%s) VALUES\n%s;\n" % (
        table, gone, table, ", ".join("`%s`" % c for c in columns), ",\n".join(rows)))
    undo.append("DELETE FROM `%s` WHERE %s;" % (table, gone))


def say(text):
    do.append("-- " + text)


say("the clues about the spy: a gossip opens with one of ten menus, its option leads to what they know")
put("npc_text", cols, [npc_text(i, TEXTS[i]) for i in sorted(TEXTS)], "`ID` IN (%s)" % ids(TEXTS))
put("gossip_menu", ("MenuID", "TextID"), ["(%d,%d)" % m for m in sorted(menus)], "`MenuID` IN (%s)" % ids(m[0] for m in menus))
put("gossip_menu_option", ("MenuID", "OptionID", "OptionIcon", "OptionText", "OptionBroadcastTextID", "OptionType", "OptionNpcFlag", "ActionMenuID",
                           "ActionPoiID", "BoxCoded", "BoxMoney", "BoxText", "BoxBroadcastTextID", "VerifiedBuild"),
    ["(%d,0,0,'Go on...',0,1,1,%d,0,0,0,NULL,0,26972)" % (a, b) for a, b, _ in sorted(CLUES)], "`MenuID` IN (%s)" % ids(a for a, _, _ in CLUES))
say("lines the scripts say one by one")
put("creature_text", ("CreatureID", "GroupID", "ID", "Text", "Type", "Language", "Probability", "Emote", "Duration", "Sound", "BroadcastTextId",
                      "TextRange", "comment"),
    ["(%d,%d,%d,%s,%d,0,100,%d,0,0,0,0,%s)" % (c, g, i, q(t), k, e, q(w)) for c, g, i, t, k, e, w in sorted(TALK)],
    "(`CreatureID`, `GroupID`) IN (%s)" % ",".join("(%d,%d)" % x for x in sorted({(t[0], t[1]) for t in TALK})))
say("what the flask and Ly'leth's mask give stays in the Court: the auras end outside")
put("spell_area", ("spell", "area", "quest_start", "quest_end", "aura_spell", "racemask", "gender", "autocast", "quest_start_status",
                   "quest_end_status"),
    ["(%d,%d,0,0,0,0,2,0,64,11)" % (s, ZONE) for s in MASKS], "`spell` IN (%s) AND `area` = %d" % (ids(MASKS), ZONE))
say("the scripts give these two their looks: a costume for every guest, none for Ly'leth")
do.append("UPDATE `creature_template_addon` SET `auras` = NULL WHERE `entry` IN (106468,107435);\n")
say("Court of Stars: Beware the Fury of a Patient Elf: from and to First Arcanist Thalyssra (Suramar's import has her)")
for t in ("creature_queststarter", "creature_questender"):
    put(t, ("id", "quest"), ["(%d,%d)" % (THALYSSRA, QUEST)], "`id` = %d AND `quest` = %d" % (THALYSSRA, QUEST))
do.append("UPDATE `quest_offer_reward` SET `RewardText` = %s WHERE `ID` = %d;\n" % (q(REWARD), QUEST))

HEAD = ("-- Court of Stars (map 1571): rows that belong to the scripts and that no importer writes.\n"
        "-- Generated by BrokenIsles/tools/dungeons/rows_1571.py; re-run it, do not hand-edit.\n")
for name, text in (("14_script_rows.sql", HEAD + "-- Needs 02_, 05_ and 07_, and Suramar's 02_ for Thalyssra. Undo: 14_script_rows_revert.sql.\n\n"
                    + "\n".join(do)),
                   ("14_script_rows_revert.sql", HEAD + "-- Undo of 14_script_rows.sql. The rows it changes (UPDATE) go with 02_ and 05_.\n\n"
                    + "\n".join(reversed(undo)) + "\n")):
    with open(OUT + name, "w", encoding="utf-8", newline="\n") as fh:
        fh.write(text)
print("npc_text %d, menus %d, texts %d" % (len(TEXTS), len(menus), len(TALK)))
