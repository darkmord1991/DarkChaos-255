#!/usr/bin/env python3
"""Broken Isles port: puts the hand-made repairs of every zone (zones/fixes_<zone>.py, helpers in legion_fix_tools.py) into the
empty repair tables of Pandaria's importer. Loaded by legion_setup.py. Here stands only what belongs to no single zone.
"""
import legion_zones as LZ
import pandaria_common as PC

# ---- world bosses -----------------------------------------------------------------------------------------------------
# The world bosses are part of the 255 endgame and come with DC's world boss system, not as fixed spawns of a leveling zone.
_WORLD_BOSS = "a world boss: comes with the 255 endgame, not with the zone"
PC.SKIP_SPAWN_ENTRIES.update({102075: "Withered J'im: " + _WORLD_BOSS, 111573: "Kosumoth the Hungering: " + _WORLD_BOSS,
                              108879: "Humongris: " + _WORLD_BOSS, 107544: "Nithogg: " + _WORLD_BOSS})
# All eleven and their other entries are staged in K:/tmp/legion_step3/worldbosses/stage (12_WORLD_BOSSES.md), 12-24:
PC.SKIP_SPAWN_ENTRIES.update({_e: "world boss or part of its fight: " + _WORLD_BOSS for _e in (
    110321, 108829, 109331, 108678, 99929, 110378, 107023, 106981, 106982, 106984, 109943)})

# ---- templates that two zones name and none spawns -------------------------------------------------------------------------
# The first zone's import writes them (gen_legion_import.spawn_counts). These belong to Suramar's story: Suramar writes them again.
LATER_OWNS = {7637: {100019, 100274, 111910, 114868, 114970, 114978, 114984, 114985, 115018, 115110, 115365, 115372, 115384, 115527,
                     115710, 115754, 115840, 116001, 116254}}

for _z, _p in LZ.files("fixes", "py"):
    LZ.module("fixes", _z)
