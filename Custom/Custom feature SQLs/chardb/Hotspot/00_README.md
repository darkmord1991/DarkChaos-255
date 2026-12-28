# Hotspots (characters database)

Run these files against the characters database (`acore_chars`).

| File | Content |
|---|---|
| `02_places_level_160_255.sql` | 382 hotspot places on the maps 752, 753, 870 and 1220 (undo beside it) |

Number 01 was the move of both hotspot tables from the world database; it was run earlier and is no longer in this folder.

A new map needs three things: places in `dc_hotspot_spawn_points` (about 20 per zone; the server only searches places by itself for the zones
in `ZONE_BANDS` of `HotspotMgr.cpp`), the map in `Hotspots.EnabledMaps`, and its zones in `Hotspots.EnabledZones`.
