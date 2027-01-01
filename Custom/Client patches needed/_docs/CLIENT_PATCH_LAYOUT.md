# DarkChaos client patch layout

Canonical map of which asset lives in which `Data\patch-*.MPQ`. Rebuilt 2026-08-04 from the
previous 17-archive layout, which had grown to 32.4 GB with roles smeared across archives.

The machine-readable source of truth is `K:\Dark-Chaos\retroport_tools\dc_mpq_layout.py`.
**Deploy pipelines should call `dest_for(path)` from that module instead of hardcoding a letter.**

## The archives

| Patch | Role | Contents | Files | On disk |
|---|---|---|---|---|
| `patch-4` | CORE | `DBFilesClient\`, `World\Maps\`, `textures\Minimap\` (incl. `md5translate.trs`) | 10,922 | 1.40 GB |
| `patch-5` | UI + ICONS | `Interface\`, including `Interface\Icons\` | 22,463 | 0.25 GB |
| `patch-6` | MISC | `Sound\`, `tileset\`, `xtextures\`, `wxlheight\`, `models\`, `spells\`, `dungeons\`, `environments\`, unclassified | 9,806 | 0.93 GB |
| `patch-7` | CHARACTER | `character\`, `textures\BakedNpcTextures\` | 41,646 | 1.40 GB |
| `patch-8` | WORLD 1/2 | `World\` — WMO, doodads, `expansionNN`, continents, environment | 38,394 | 1.42 GB |
| `patch-9` | WORLD 2/2 | (continues alphabetically from `world\lordaeron\lordaeron_stat01.blp`) | 11,752 | 1.36 GB |
| `patch-A` | PREVIEW | `mountpreview\`, `petpreview\` | 6,895 | 2.68 GB |
| `patch-B` | ITEMOBJ 1/4 | `Item\ObjectComponents\` | 49,777 | 2.76 GB |
| `patch-C` | ITEMOBJ 2/4 | (from `…\collections\collections_cloth_revendreth_d_01_hu_m00.skin`) | 73,410 | 2.90 GB |
| `patch-D` | ITEMOBJ 3/4 | (from `…\head\helm_cloth_nzothraid_d_01_go_m00.skin` up to `…\shield\`) | 110,174 | 3.32 GB |
| `patch-E` | ITEMTEX | `Item\TextureComponents\` + other `Item\` / `items\` leftovers | 62,540 | 1.51 GB |
| ~~`patch-F`~~ | — | retired 2026-09-19, icons merged into `patch-5` — **delete it from client installs** | — | — |
| `patch-G` | CREATURE 1/2 | `creature\` | 13,891 | 2.51 GB |
| `patch-H` | CREATURE 2/2 | (from `creature\kalecgos2\kalecgos200.skin`) | 13,420 | 2.52 GB |
| `patch-I` | ITEMOBJ 4/4 | (from `…\shoulder\`: `Shoulder\`, `Waist\`, `Weapon\`) | — | — |
| `patch-X` | NPCSKIN overlay | NPC skins with a front-view face, `textures\BakedNpcTextures\`, stored uncompressed | 15,262 | 2.51 GB |
| `patch-Y` | HDTEX overlay 1/2 | WoW Forever 4x textures, paths before `world\expansion03` — **test client only**, stored uncompressed | 3,380 | 2.94 GB |
| `patch-Z` | HDTEX overlay 2/2 | (from `world\expansion03`) — **test client only**, stored uncompressed | 2,234 | 2.64 GB |
| | | **total** | **464,844** | **24.99 GB** |

Counts and sizes verified 2026-09-03 (patch-5 row 2026-09-19). `patch-D` at 3.32 GB is still the
closest to the 4 GB MPQ cap — watch it when adding item models.

**2026-11-29: `wxl-collections.tsv` is packed** at the root of `patch-6` (MISC, where `dest_for()` sends a root
path). The native client's collection loader (`CollectionComponents.cpp`) reads the archive copy first and the loose
file beside the exe only as a fallback, so the loose copy was retired (`wxl-collections.tsv.packed-20261129.bak`).
The source is `Custom/Client patches needed/_native/wxl-collections.tsv` (underscore folder: `dc_mpq_deploy.py`
skips it, and it skips stage-root files anyway). Re-pack after an edit with
`mpq_stormlib_patch.py --mpq <Data>\patch-6.MPQ --set "<that file>=wxl-collections.tsv"`.
`wxl-item-textures.tsv` is still a loose file beside the exe.

**2026-11-29: patch-I, the 4th ITEMOBJ shard.** The Ascension item-appearance import (14,876 items,
`retroport_tools/_asc_items/`) would have taken patch-D past the 4 GB cap (3.60 GB on disk +
~0.76 GB of new models). patch-D was split at the folder boundary `item\objectcomponents\shoulder`:
patch-D keeps the head tail, quiver, scroll and shield (93,491 files, 2.01 GB on the test client) and
the new patch-I holds shoulder, waist and weapon (39,409 files, 2.36 GB). E..H were taken, so the 4th
shard is the next free letter; rule 1 below no longer holds for ITEMOBJ, which is harmless because load
order inside the custom layer does not matter. **Every client install needs the new patch-D *and*
patch-I** - an install that has only the new patch-D loses every shoulder, belt and weapon model, and
an old patch-D next to a new patch-I just holds those paths twice. Only `K:\WoWDecompDark` has the
split so far; `K:\WoW_3.3.5a_ 255 Fun` still has the 3-shard layout, so a deploy there must split its
patch-D the same way first (or `dc_mpq_deploy.py` routes shoulder/waist/weapon files to a patch-I it
does not have).

**2026-12-23: patch-X, the NPC skin overlay (test client, and the live client since 22:10 CET that day; the same file in both).** The ten stock races use HD models whose face area is a
front view; the skins of NPCs still had the old side view, so more than 15,000 of them had a broken face. The overlay holds new skins
under the same names, no table changes. Same rules as patch-Y/Z below: it outranks patch-7, so **a later edit of one of
these skins in patch-7 is hidden** until it is changed or dropped here too. Undo: take the file out of `Data`. Details and
tool: `Custom feature SQLs/worlddb/BrokenIsles/02_NPC_FACES.md`.

**2026-11-29: patch-Y + patch-Z, the HD texture overlay (test client only).** WoW Forever ships the classic
world's textures at 4x resolution under the same paths. The overlay carries 5,614 of them, the textures drawn on
maps 750/751, map 37 (18 added later the same day, `map37/m37_gate.tsv`) and in the leveling dungeons (Scholomance, Stratholme, Shadowfang Keep, Blackfathom Deeps, plus the
Turtle maps that reuse Blizzard art). Each one passed a gate against the copy the client served before: a
3.3.5-loadable BLP (DXT1/3/5), strictly larger at the same aspect ratio, alpha kept where ours had alpha, and the
same picture when shrunk (RGB correlation >= 0.85, mean difference <= 20). 207 failed and were left out, among them
DarkChaos's own waterfall texture; the list is `hd_gate.tsv` in
`retroport_tools/_forever_port/hd_survey/`, with the scripts that rebuild the overlay.
- **2026-12-24: map data in `patch-Y` (test client only).** 526 files, 260 MB: 402 ground textures at the size retail has
  them (`tileset\`; `patch-5` and `patch-6` keep the 256-pixel DXT1 versions the old client needs, without the shine),
  71 height pictures (`wxlheight\`), 31 `_lgt.wdt` with Blizzard's placed lights, 22 colour pictures
  (`environments\colorgrading\`). **A later change of one of these textures has to go into `patch-Y` too.**
- **It breaks rule 3 on purpose.** The overlay re-ships paths that patch-6/8/9 or the Blizzard base already hold,
  and takes the LAST letters so it outranks all of them. `dest_for()` never returns Y or Z, and role shards must
  not take those letters (`OVERLAY_LETTERS` in `dc_mpq_layout.py`).
- **A later edit to a path the overlay holds is shadowed by it.** Change that path in the overlay, or drop it from
  the overlay, as well as in its role archive.
- **Never deploy it to the old 32-bit client** (`K:\WoW_3.3.5a_ 255 Fun`): 16x the texture memory. A player
  package of the native client needs both Y and Z, or neither.
- The texture paths are shared, so maps 0/1 and other dungeons that use the same textures get sharper too.
- **Stored uncompressed** (`mpq_stormlib_pack.py --no-compress`). The client reads every file on ONE async thread,
  and inflating zlib there ran at ~240 MB/s against ~2,450 MB/s for raw reads: DXT barely compresses (5.55 -> 3.6 GB),
  so the compressed overlay made zone loads hang 7-13 s in `AsyncFileReadWaitAll`.

**2026-09-19 changes:**
- **patch-F merged into patch-5.** `dest_for()` now sends `Interface\Icons\` to patch-5. patch-F
  loads *after* patch-5, so a stale patch-F left on a player's client would override the icons in
  patch-5. The client distribution has to delete `Data\patch-F.MPQ`.
- **All custom archives are now MPQ format 2** (44-byte header), like Blizzard's own. StormLib 9.x,
  and so Ladik's MPQ Editor, treats a format-1 archive whose tables sit past 2 GB as malformed and
  ignores its `(listfile)`, which is why patch-A/B/C/D/G/H showed `File0000xxxx` names.
  `retroport_tools/dc_mpq_to_v2.py` converts; the pack/rebuild tools now create format 2.

Every archive carries a `(listfile)`, so any MPQ reader shows real paths rather than
`File00xxxxx.xxx` placeholders.

## Rules that keep it this way

1. **One role, one contiguous letter run.** A role spans more than one letter only because of the
   4 GB MPQ v1 archive cap, never because of content. `patch-8`/`patch-9` are one WORLD set;
   `patch-B`/`C`/`D` are one ITEMOBJ set; `patch-G`/`H` are one CREATURE set.
2. **Multi-letter roles split alphabetically, at boundaries recorded in `SHARD_BOUNDS`.** That makes
   the destination a pure function of the path — a pipeline re-emitting an asset lands in the archive
   that already holds its neighbours, with no manifest lookup and no drift.
3. **No path exists twice in the custom layer.** Root load order is therefore irrelevant to
   correctness within the custom patches. (It still matters against the Blizzard base chain: every
   custom patch outranks every base archive.) The only exception is the HD overlay `patch-Y`/`patch-Z`,
   which exists to override (see 2026-11-29 above).
4. **Nothing byte-identical to Blizzard stock is shipped.** The base chain already supplies it.
5. **Never edit an archive in place.** `SFileRemoveFile` marks a file gone but does not reclaim its
   bytes — that is how the old `patch-4` came to occupy 5.03 GB while holding 2.49 GB of live files.
   Always rebuild the archive from a staging tree.

## The enGB chain — the root chain outranks it (corrected 2026-08-06)

`Data\enGB\locale-enGB.MPQ` + `patch-enGB`/`-2`/`-3` sit **below** the custom root patches. This file
previously claimed the opposite ("the enGB chain outranks all of this"), and that was wrong.

**The evidence.** 307 paths exist in both `patch-5.MPQ` and the enGB chain, 217 of them with different
content — so one side is dead. Two of those decide it:

* `Interface\GlueXML\CharacterSelect.lua` — patch-5 has 29,361 bytes carrying the expanded character
  list (`CharacterSelect_HasExpandedCharacterList`, `EnsurePaginationControls`, `GetMaxScrollOffset`,
  `ChangeScroll`). `patch-enGB-3`'s copy is 17,840 bytes and has none of them. The live client shows
  "Characters: 21/25" with a working scrollbar; stock WotLK caps at 10 and has no scroll.
* `Interface\GlueXML\GlueParent.xml` — only patch-5's copy calls `DCBreakingNews_OnUpdate`.

So `dest_for()` sending `Interface\` to `patch-5` is correct **even for locale-resident paths** such as
`Interface\GlueXML\` and `Interface\Glues\`. A custom root patch beats `locale-enGB.MPQ` and every
`patch-enGB-N`. Note the enGB chain still outranks the Blizzard *base* archives, which is why a file
placed only in `patch-enGB-3` (with no root copy) does take effect — that is what made the old rule
look true for so long.

Practical consequence: **put Interface overrides in `patch-5` only.** Copies in the enGB chain are at
best redundant and at worst stale shadows that quietly diverge — several of the 217 differing paths are
exactly that. The enGB chain was not touched by the 2026-08-04 rebuild.

## Tooling

All in `K:\Dark-Chaos\retroport_tools\`:

| Script | Purpose |
|---|---|
| `dc_mpq_layout.py` | **The layout itself.** `role_of(path)`, `dest_for(path)`, shard bounds, size caps. |
| `dc_mpq_inventory.py` | Path-level inventory of a set of archives (listfile + sizes). |
| `dc_mpq_analyze.py` | Duplicate / base-overlap / category report from an inventory. |
| `dc_mpq_base_identical.py` | MD5s custom files against the stock copy to find droppable redundancy. |
| `dc_mpq_plan_rebuild.py` | Emits `build_plan.csv` — every surviving file's source and destination. |
| `dc_mpq_rebuild.py` | Executes the plan: extract → pack → byte-verify, into a staging output dir. |
| `dc_mpq_verify_rebuild.py` | Proves the result complete, non-overlapping, and layout-conformant. |

Rebuild from scratch:

```sh
python dc_mpq_inventory.py       --data "<Data>" --out inv.csv --summary inv_sum.csv
python dc_mpq_analyze.py         --inv inv.csv --out-dir report/
python dc_mpq_base_identical.py  --overlap report/base_overlap.csv --data "<Data>" --out report/base_identical.csv
python dc_mpq_plan_rebuild.py    --inv inv.csv --identical report/base_identical.csv --out-dir plan/
python dc_mpq_rebuild.py         --plan plan/build_plan.csv --data "<Data>" --stage "<scratch>" --out-dir "<built>"
python dc_mpq_verify_rebuild.py  --plan plan/build_plan.csv --built "<built>" --data "<Data>"
```

`dc_mpq_rebuild.py` never writes into the live `Data\` directory — it reads the old archives and
writes new ones elsewhere, so deployment stays an explicit, reversible copy step.

## 2026-08-04 rebuild result

| | Before | After |
|---|---|---|
| Archives | 18 | 14 |
| File entries | 476,311 | 423,837 |
| On disk | 32.46 GB | 21.24 GB (**−11.22 GB, −35%**) |
| Shadowed duplicates | 24,611 files / 4.30 GB | **0** |
| Archives without a listfile | 0 | 0 |

Removed: 24,611 shadowed duplicate files (4.30 GB) whose copy the client never read, 27,863 files
byte-identical to Blizzard stock (0.93 GB), and the unreclaimed dead space left by in-place removes
(old `patch-4` alone held 2.49 GB of live files in a 5.03 GB archive). Four archives disappeared
entirely, their content absorbed into the role layout: `patch-I`, `patch-J`, `patch-secretpets`, and
the 0-file `patch-empty - Kopie`.

Also deleted `Data\backup\` and `Data\backup2\` — 59.3 GB of stale snapshots sitting inside the client
directory (inert; the client never scans `Data\` subdirectories).

Verified after publish: all 423,837 files present exactly once, correctly sized, each in the archive
`dest_for()` predicts, 600 randomly sampled files byte-identical to their pre-rebuild originals, and
every archive carrying a complete `(listfile)`.

Rollback point: `K:\WoW_3.3.5a_ 255 Fun - Kopie`. A second copy of the rebuilt set is in
`K:\tmp\dc_mpq_built` (21 GB) — deletable once the client has been confirmed in-game.

## 2026-09-03 audit

Full re-check of the custom chain (`patch-4` … `patch-H`) against this document.

**Listfiles.** All 14 custom archives (plus the three enGB patches) carry a complete internal
`(listfile)` — 464,844 named entries, **0 unknown**. No repair was needed; an MPQ editor shows real
paths for every file in every archive.

**Layout conformance.** 1,049 files had drifted into the wrong archive since the 2026-08-04 rebuild,
and 45 paths existed in two archives at once (44 byte-identical, 1 differing —
`world\skillactivated\containers\treasurechest01hd.m2`, where the higher-priority `patch-9` copy was
already the correct one). Drift by source:

| From | To | Files | What |
|---|---|---|---|
| `patch-4` | `patch-9` / `patch-8` | 804 | `world\` doodad textures written into CORE |
| `patch-4` | `patch-6` | 102 | `dungeons\textures\`, `xtextures\` |
| `patch-D` | `patch-B` / `patch-C` | 60 | `Item\ObjectComponents\cape\`, `…\collections\` — before the shard bound |
| `patch-D` | `patch-8` / `patch-9` / `patch-6` | 64 | `world\`, `spells\` swept in with an item batch |
| `patch-8` | `patch-9` / `patch-6` | 17 | across the WORLD shard bound |
| `patch-G` | `patch-8` | 1 | a `world\` doodad in CREATURE |

Repaired by extracting each file, re-deploying through `dc_mpq_deploy.py` (which routes on
`dest_for()`), then removing the old copy. Result: **0 misplaced, 0 duplicate paths.**

**Compaction.** The chain was already close to compact — replace-writes had stranded only 0.19 GB.
`patch-4` (−120 MB), `patch-6` (−5 MB), `patch-D` (−10 MB) and `enGB\patch-enGB-3` (−61 MB) were
compacted and verified in a fresh process (300 sampled SHA-1s each).

**Why the counts grew.** Everything above the 2026-08-04 numbers is real content added since:
`patch-7` +34,673 (character/HD model work), `patch-F` +7,300 (pet icon backfill), `patch-4` +3,296
(DBC and map work), `patch-A` +2,088 (mount/pet previews). `patch-D` is 11,931 *lower* — item object
components pruned. Role purity is exact: every archive now holds files of one role only.

**Left alone.** 15.86 GB of `*.pre-*.bak` rollback copies sit in `Data\` and `Data\enGB\`. They are
inert (the client only loads `patch-*.MPQ`), but they are stale snapshots, not part of the layout —
delete once the client has been confirmed in-game.
