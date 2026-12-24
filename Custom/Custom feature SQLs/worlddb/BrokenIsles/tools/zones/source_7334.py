"""Azsuna: rows of the sources that are wrong (build_legion548.py)."""
NO_CLICK = {91155: "Orbyth is an enemy of 42756; the click seats Ael'Yith on him"}
# rows of the sources that name the wrong thing: (statement, why)
SOURCE_SLIPS = (
    ("UPDATE quest_template SET RequestItemsText = 'We need those demon souls, $c.' WHERE Id = 37653",
     "Chinese in a wrong encoding in the source; this is what it says"),
    ("UPDATE smart_scripts SET action_param1 = 9040200 WHERE entryorguid = 90402 AND source_type = 0 AND action_type = 80 AND "
     "action_param1 = 8927600", "the Demon Soul 90402 runs the list of its twin 89276; its own answers with the other data value"),
    ("UPDATE smart_scripts SET action_param1 = 0 WHERE entryorguid = 8809100 AND source_type = 9 AND action_type = 1 AND "
     "action_param1 = 3", "88091 has no text group 3; group 0 'The Tidestone will be ours!' is the line of its retreat"),
    ("DELETE FROM smart_scripts WHERE entryorguid = 10796100 AND source_type = 9 AND id = 0 AND action_type = 1",
     "107961 has no text in any source"),
    ("UPDATE smart_scripts SET event_param1 = 5000, event_param2 = 5000 WHERE entryorguid = 10796100 AND source_type = 9 AND "
     "id = 1", "the credit keeps the 5 s wait of the row above"),
    ("UPDATE gossip_menu_option SET option_text = replace(option_text, 'wonderling', 'wondering') WHERE menu_id = 107963",
     "spelling"))

# ---- old spells the core multiplies by about 250 (attribute 0x80000 with a spell level of 20): two hits kill a player ------------
# All zones: the rows name them by spell. The new ones look alike and carry their final amount.
_SCALED = {38085: (217465, "Shadow Blast took 0.70 of a player's health: a Shadow Bolt"), 37054: (215870, "Water Bolt took 0.62 of it"),
           22665: (89846, "Shadow Bolt Volley took 0.93 of it from everybody around, every 3 s"), 39054: (187221, "Fel Fireball took 0.70 of it"),
           34969: (202245, "Poison took all of it in 30 s: a Poison Bite")}
SOURCE_SLIPS += tuple(("UPDATE smart_scripts SET action_param1 = %d WHERE action_type = 11 AND action_param1 = %d" % (new, old), why)
                      for old, (new, why) in _SCALED.items())
SOURCE_SLIPS += (
    ("DELETE FROM smart_scripts WHERE source_type = 0 AND entryorguid = 103089 AND action_type = 11 AND action_param1 = 169030",
     "Vorgos, an ordinary enemy: his Curse of Doom takes 1.39 of a player's health in 30 s"),
    ("DELETE FROM smart_scripts WHERE source_type = 0 AND entryorguid = 110024 AND action_type = 11 AND action_param1 = 219151",
     "Mal'Dreth: Siphon Fel Energy is meant for a fel crystal; on a player it takes 31 % of all health every 2 s"))
