# Collision and Cutscene Map

Where the game's collision queries and its cutscene playback are (0x80048518-0x80058C2C), which files they make, and the order to decompile them in (section 5). The collision file is what the rest of the game asks about the world: ray casts, overlap tests, the entities near a point, the sector a point is in. The cutscene files stream and play the `.cut` files and the FMVs.

See also:
- The per-function loop: [`workflow.md`](workflow.md).
- The bodies the queries test, and the main world: [`physics.md`](physics.md) sections 1 and 3.
- The entity, world and sector records: [`entity.md`](entity.md) sections 4.2 and 4.4.
- The `.cut` format and the starter's flags: the docstring of `tools/cuttool.py`, and [`characters.md`](characters.md) section 4, "Cutscenes".
- The tail inlines that read these files' pools: [`versus.md`](versus.md) section 5, row 8.

**This is a reference, not a narrative: read the section you need.** `configure.py` is the authority on which units are matched, and a matched function's source is the authority on what it does; this file records what the source can't say. **Names:** the `Game/Sim/simCutPlayer.cpp` path, `cCutPlayer`, `cMoviePlayer` and `simCastList` are the DOL's; everything else is read from the disassembly and callers, and guesses are marked.

---

## 1. Entry Points

- **Ray casts** take `(from, dir, length, mask, hit out, body to skip, sector, handle to skip, unused)` and return whether anything was hit. All of them run `fn_80437AC0`, then `fn_8004A2FC`; they differ in what they do with a hit:

| Function | What |
|---|---|
| `fn_8004A758` | finds the nearest hit; `fn_8004A8A4` is the same from a ready-made ray |
| `fn_8004A9CC` | stops at the first hit, in no order: a line-of-sight test |
| `fn_8004AC84(from, to, unused, handle, mask)` | `fn_8004A9CC` between two points |
| `fn_8004AB18` | calls a callback for each hit. After the length it takes `(callback, its argument, stop flag, mask, hit out, sector, handle to skip, unused)`, with no body to skip |
| `fn_8004B60C(body, from, dir, length, hit out)` | the nearest hit on one body, with no mask |

- **Reading a hit** (section 3): `fn_800489BC` gives the handle of the entity hit, `fn_80048A74` the entity, `fn_80048C14` its `SOUNDTYPE`. The first two read body property 0; `fn_80048B44` gives the entity from property 3 ([`physics.md`](physics.md) section 3).
- **Overlap.** `fn_80048EBC(body, position, flags, skip, skip, tolerance, hit out)` moves a query body there and tests it; the controller uses it before it moves an actor. `fn_80048DD0` does it with a temporary copy of an entity's body. `fn_800497CC` pushes a body out of what it overlaps.
- **Sectors along a line.** `fn_8004AFC8` returns 1 when no chain of open portals leads along a segment to the sector its end is in.
- **Ground.** `fn_8004D8AC` casts down for a surface whose normal is upright enough.
- **Entities near a point.** `fn_8004E9C8` constructs a query, `fn_8004E4B4(query, position, radius, sector)` fills it, `fn_8004E334` returns the next result, nearest first, and `fn_8004E430` the same one without moving on. `fn_8004E75C` gathers only the sectors.
- **The sector a point is in.** `fn_8004DCA0(sector, position)` tries that sector, then its world's others, and falls back on the sector it was given; `fn_8004DD38(world, position)` tries them all and returns 0 if none holds it.
- **Blasts.** `fn_8004BF80` (called by the effect code, `fn_803E2E74`) damages and pushes what is in its radius and line of sight, and shakes the camera (a guess: `fn_8003DBF0` on `fn_8043289C`'s camera).
- **`simCastList`**, the map from a lowercased `CASTID` to an entity: `fn_80048628` finds, `fn_800486C4` adds, `fn_80048814` fills it from a world's entities.
- **Projectiles.** `fn_800503B8` creates one from a template and launches it.
- **Cutscenes.** `fn_800527C8` sets the players up, `fn_80052820` tears them down and `fn_80052924` runs them each frame.

| Function | What |
|---|---|
| `fn_800578E4` | starts a cutscene; fails if one is playing |
| `fn_80057894` | preloads one |
| `fn_800528EC` | ends the one playing |
| `fn_8005287C` | true when none is playing |
| `fn_800531AC`, `fn_80052974` | the playing cutscene's record, the movie player |
| `fn_80052C88` | plays the FMV `Video/<name>.vp6` |

---

## 2. File Map

All of it is `-O0` C++ game code, in four files.

| Range | Contents | Rows |
|---|---|---|
| 0x80048518-0x800503B8 | **Collision.** One unit, `Game/fn_80048518.cpp`, with all its sections but the vtables 0x804F3240 and 0x804F3260, which lie among other files'. Its `.sdata` ends at 0x8066B7EC; 0x8066B7EC-0x8066B804 belongs to the next two files | 2-10 |
| 0x800503B8-0x80050BC4 | **Projectile launch**, five functions, no `.ctors` entry. `.rodata` 0x804868B8-0x80486B20: the font and debris names open it, pool 0x80486AF4-0x80486B00 | 11 |
| 0x80050BC4-0x800520CC | **`Game/Sim/simCutPlayer.cpp`**, the `cCutPlayer` streamer. `.rodata` 0x80486B20-0x80486CD0 from `"Loc:Instance"`, with the pools of the tail inlines `fn_80438FAC` to `fn_8043A20C` and the allocator tags, `"invalid"` last. Static initializer `fn_8005201C`, `_GLOBAL_.I` 0x80052088 (`.ctors` 0x804825F0). `.bss` 0x805431D0-0x80543260 | 12 |
| 0x800520CC-0x80058C2C | **Cut file.** `.rodata` 0x80486CD0-0x80486FC8, also from `"Loc:Instance"`, pool from 0x80486DBC, tail with the pools of `__4Vec4` to `clearX__7Actor60`. `.sdata` 0x8066B804-0x8066B82C. `Game/fn_80057AE8.cpp` holds 0x80057AE8 to the end and already claims the file's `.ctors`, `.dtors` and `.bss` | 13-15 |

- **The start** is certain: `_GLOBAL_.I` 0x800484DC ends the file before.
- **The cast list is taken as part of the collision file.** Its `.rodata`, `.sdata` and `.bss` run straight into the collision code's with no header data between.
- **The edge at 0x80050BC4** comes from `.rodata`: no code reads 0x80486B00-0x80486B33, which lies between the pools of `fn_80050A88` and `fn_80050BC4`, and the cut file opens with the same `"Loc:Instance"`. `fn_80050BC4` is a constructor, which explains why the functions after it have no [branch pair](prodg.md#the-function-end-branch-pair).
- **Neighbours.** The throw and replay code ends at 0x80048518; the event handlers start at 0x80058C2C ([`physics.md`](physics.md) section 2).

---

## 3. Data

**The ray mask.** `fn_80049984(entity, mask)` decides whether a ray can hit an entity, by the entity's `PHYSICS_FLAGS` (`+0x178`), `PHYSICS_STATEFLAGS` (`+0x17C`) and `THINGFLAGS`. The first rule that applies decides:

| Rule | Result |
|---|---|
| state flag 0x4 | never hit |
| physics flag 0x20000000 | hit only with mask 0x80000 |
| mask 0x2000, a player character for which `fn_80085AF0` holds | hit |
| mask 0x1000, the same, if it is the one `fn_800945E4` returns | hit |
| mask 0x10000, thing flag 0x4000 | not hit |
| mask 0x20000, physics flag 0x2000000 | hit |
| mask 0x800000, state flag 0x40 | not hit |
| any of mask 0x5F | hit if the entity has one of the physics flags `(mask & 0x5F) << 20` |
| none of them | hit if it has physics flag 0x40000 |

The kinds mask 0x5F picks are the physics flags `fn_800654E4` sets when a body is made:

| Mask | Physics flag | Entities |
|---|---|---|
| 0x1 | 0x100000 | those with physics flag 0x20000 |
| 0x2 | 0x200000 | those with physics flag 0x400 |
| 0x4 | 0x400000 | props |
| 0x8 | 0x800000 | props with thing flag 0x2000 |
| 0x10 | 0x1000000 | actors |
| 0x40 | 0x4000000 | those with physics flag 0x8000, which get none of the others but 0x200000 |

The rest of the mask changes how the cast works:

| Mask | What |
|---|---|
| 0x4000 | tests an entity's body with `fn_80437E50` instead of `fn_80437B60` |
| 0x8000 | the sector passed is only a guess at where the ray starts: `fn_8004DCA0` looks for the right one. With no sector passed, all are searched |
| 0x40000 | asks each of the entity's physics components (vtable slot +0x20) before its body |
| 0x100000 | asks only its hit regions |
| 0x3000000 | meant to record near misses in `lbl_8053F840`; does nothing, since `fn_80437A94` always returns 0 |

**What a ray tests.** `fn_80049ED0` starts in one sector and follows the portals the ray crosses. In each it tests the entities, the sector's own body and up to four bodies shared between sectors. The mask applies only to entities. `fn_8004A2FC` then tests one body of the world's, the entities on the list `lbl_805528F0` (those that touch more than one sector) and the bodies on `lbl_8053F8C0`.

**Sector fields** beside the ones in [`entity.md`](entity.md) section 4.4: flags 0x1000000, 0x2000000, 0x4000000 and 0x8000000 at `+0x4` say which of the four shared bodies (the table at world `+0x14C`) it has, `+0xDC` is a second stamp (`lbl_8066B7D4`), `+0xE0` a frame number compared with `lbl_8066C7D8` (when the sector was last seen, a guess) and `+0x118` its own body. World `+0x150` is the body every ray tests.

**A hit** is 0x40 bytes (`Placement` in the matched units):

| Offset | What |
|---|---|
| +0x04 | distance |
| +0x20 | normal |
| +0x30 | the Havok object hit |
| +0x34 | triangle, when the object is a mesh |
| +0x38 | the last argument of the test that found it |
| +0x3C | `SOUNDTYPE`, or -1 for `fn_80048C14` to look it up |

**A query** is 0x1850 bytes:

| Offset | What |
|---|---|
| +0x00, +0x24 | centre and radius |
| +0x28 | flags, read by the filter `fn_8043810C` (`Game/fn_80438044.cpp`). 0x80000000: sorted. 0x40: `fn_8004E75C` leaves out sectors whose `+0xE0` isn't this frame's |
| +0x2C | sector |
| +0x30 | an entity to leave out |
| +0x38 | the next result `fn_8004E334` returns |
| +0x40 | 128 results of 0x30 bytes: kind (1 sector, 2 entity), the object at `+0x4`, distance at `+0x20`. Past 128 the farthest is overwritten |
| +0x1840 | count |
| +0x1848 | kinds of entity to leave out, one bit per kind ([`entity.md`](entity.md) section 4.1) |

**Globals:**

| Object | What |
|---|---|
| `lbl_8066B7C8`, `lbl_8066B7CC`, `lbl_8053F3E0` | `simCastList`'s table, its count and its 128 records `{name, handle}` |
| `lbl_8066B7D0` | the stamp a cast or query leaves on each sector it visits; `fn_804378CC` steps it. `lbl_8066B7DC` is set while it is in use |
| `lbl_8066B7D4`, `lbl_8066B7E0` | the same pair for `fn_8004AFC8`'s second mode, which no caller uses; nothing steps the stamp |
| `lbl_8053F7E0` | the ray collector for mesh shapes (vtable 0x804F3260) |
| `lbl_8053F840`, `lbl_8066B7E6` | four near-miss records of 0x20 bytes, the entity's handle and a point at `+0x10`, and their count |
| `lbl_8053F8C0` | bodies outside any sector that every ray tests. `CollideComponent_Init` adds one, `Body_Destroy` removes it |
| `lbl_8053F8F0` | the overlap collector, `Shape` in `Game/fn_80048518.cpp` (vtable 0x804F3240) |
| `lbl_8053F960` | 600 vertices of 0x18 bytes, three to a triangle: position, the sector's value for the vertex at `+0xC` (its colour, a guess), texture coordinates at `+0x10`. `fn_8004EA94` fills it with the sector triangles in front of a point and within a radius of it, and projects a square around the point onto them |
| `lbl_805431A0`, `lbl_8066B7E8` | the handles a blast has already dealt with, and their count |
| `lbl_805432E0` | the playing cutscene: its file `+0x78`, playing `+0x9C`, ended `+0xA0`, target `+0x14B0`, owner `+0x14B4`, camera name `+0x14B8` |
| `lbl_8054482C` | the `cCutPlayer` streamer, with the `"CutTable"` name table |
| `lbl_80544864` | ten 0x8C-byte entries of cutscenes waiting for `fn_80057894` |
| `lbl_80544E40` | the movie player; its first word is set while one plays |

---

## 4. Notes

- **The tail inlines' pools lie inside these files' `.rodata`**: 0x80486C18-0x80486CAC and 0x80486F70-0x80486F84, read by matched units through `extern_pool`. The unit that claims the range has to write those words in place, as `Game/fn_8005AD18.cpp` does.
- **Every unit's `.rodata` claim must end on an 8-byte boundary**, or `main.dol` comes out 32 bytes long with every function at 100%. The four ranges in section 2 do.
- **`fn_8004DA08` and `fn_8004DB38` are virtuals of other files' classes**: slot +0x20 of the constraint component and of the ragdoll ([`physics.md`](physics.md) section 3). `fn_8004B528` is the mesh collector's.
- **Havok calls** (0x802679C4-0x80411000) and most tail inlines are unmatched. Declare them; don't wait for them.

---

## 5. Target Order

Work the rows in order and skip whatever is done; `configure.py` is the authority on unit status. Within a row, take the next function after the unit's current `.text` end, so that the unit grows as one contiguous range from its file's first function. When the range reaches an already-matched unit, merge that unit in. If a function is stuck, record it in [`nonmatching.md`](nonmatching.md) and go on to the next file's first row, since its own file can't grow past it. Rows are numbered once; unit headers cite them (`docs/collision.md row N`), so don't renumber.

| # | Target | Range | Unit | Next action |
|---|---|---|---|---|
| 1 | Identify the edges | 0x80048518-0x80058C2C | | Done (section 2) |
| 2 | `simCastList` | 0x80048518-0x80048958 | `Game/fn_80048518.cpp` | Done |
| 3 | Reading a hit, the temporary body | 0x80048958-0x80048EBC | row 2's | Done |
| 4 | Overlap, pushing out, the ray mask | 0x80048EBC-0x80049B54 | row 2's | Done |
| 5 | Ray casts | 0x80049B54-0x8004AE10 | row 2's | Done |
| 6 | Portal walk, tests on one body, impulses, the blast's handles | 0x8004AE10-0x8004BF80 | row 2's | Done |
| 7 | Blasts | 0x8004BF80-0x8004D224 | row 2's | Done |
| 8 | Sectors, planes and shapes | 0x8004D224-0x8004E234 | row 2's | Done |
| 9 | Entities and sectors near a point | 0x8004E234-0x8004EA94 | row 2's | Done |
| 10 | `fn_8004EA94`, the file's end | 0x8004EA94-0x800503B8 | row 2's | Done |
| 11 | Projectile launch | 0x800503B8-0x80050BC4 | `Game/fn_800503B8.cpp` | 5 functions; `fn_80050568` is 0x520 |
| 12 | The cutscene streamer | 0x80050BC4-0x800520CC | `Game/Sim/simCutPlayer.cpp` | 31 functions |
| 13 | Cut file: preloads, movies, the playing cutscene's accessors | 0x800520CC-0x800531D4 | `Game/fn_800520CC.cpp` | 32 functions |
| 14 | Cut file: start, end and per-frame | 0x800531D4-0x800562E0 | row 13's | 9 functions; `fn_800531D4` is 0xEB4, `fn_800542A8` 0xA60, `fn_80054F00` 0x8C8 |
| 15 | Cut file: the rest | 0x800562E0-0x80058C2C | row 13's | 12 functions; `fn_800568E4` is 0xA88. Then merge `Game/fn_80057AE8.cpp` (12 functions) |
| 16 | Rename pass | the functions sections 1 and 3 describe, and every function here with 5 or more calling functions | | After row 15 |

Out of scope: Havok, the throw and replay code before 0x80048518, and the `cCutPlayer` inlines in the tail (matched).

---

## 6. Open Questions

- Are the triangles `fn_8004EA94` collects for decals (a guess from the texture coordinates)? Its one caller, `fn_8038BEE8` in the effect code, copies them into a record with the position and the time.
- What do `fn_80085AF0`, and the physics flags 0x400, 0x8000 and 0x20000 that the ray mask's kinds come from, stand for?
