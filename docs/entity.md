# Entity Layer Map

Where the entity base class is (the object every actor, prop, projectile, region and sensor derives from), what its record holds, and the order to decompile it in (section 6).

See also:
- The per-function loop: [`workflow.md`](workflow.md).
- How a template's properties build an entity, and what the actor properties mean: [`characters.md`](characters.md) section 3.
- The scripts and messages attached to an entity: [`story.md`](story.md) sections 2 and 4.
- Virtual inlines after a file's static initializer, and what closes a file's `.rodata`: [`prodg.md`](prodg.md#inline-functions-and-the-tail-of-text).

**This is a reference, not a narrative: read the section you need.** `configure.py` is the authority on which units are matched, and a matched function's source is the authority on what it does; this file records what the source can't say. **Names:** the DOL calls the registry `"gameThing"` and the properties `THINGFLAGS`, `THING_FARZDIST`, so the class is probably `gameThing`; "entity" is this project's word for it. The `gameThing_*` function names are guesses too (`config/GVLE69/renames.txt`).

---

## 1. Entry Points

- **Create.** `gameThing_SpawnFrom` and `gameThing_SpawnAt` spawn an entity at run time. Among their callers are the script commands and the projectile release. They reach `gameThing_Create`, then `gameThing_CreateFromTemplate`, `gameThing_CreateFromProps` (finds the template) and the factory `gameThing_NewByKind(kind)` (section 4.1), and the properties are applied one by one through `gameThing_ApplyProp` ([`characters.md`](characters.md) section 3).
- **Handles.** `gameThing_GetHandle(entity)` gives an entity's handle and `gameThing_FromHandle(handle)` the entity, or 0 (180 calling functions). Section 4.3.
- **Remove.** `gameThing_Remove(entity, int, int)` (16 calling functions) sets thing flag 0x1000000, which `gameThing_IsRemoved` tests, and takes the entity off `lbl_805528F0`; the virtual release `gameThing_Release` (slot `+0x10`) does the teardown.
- **Disable.** `gameThing_Disable(entity, int)` asks its scripts, then sets render flag 0x2 (hidden, a guess) and thing flag 0x20000 (`gameThing_IsDisabled`); `gameThing_Enable` undoes it.
- **Kind tests.** `gameThing_IsActor` actor (191), `gameThing_IsProp` prop (114), `gameThing_HasModel` has a model (80). Section 4.1.
- **Init.** `gameThing_Init` creates the registry, called by `fn_8008A7EC` at startup.

Counts are calling functions, not call sites.

---

## 2. File Map

All of it is `-O0` game code. The range follows the scene reader's `_GLOBAL_.I` 0x800A90B0 and ends at the entity file's own `_GLOBAL_.D` 0x800B26E0; `Game:World` code follows at 0x800B271C.

| Range | Contents | Row |
|---|---|---|
| 0x800A90F4-0x800A9EE8 | **Scene sectors** (16 functions): sector methods, the `qsort` comparator `fn_800A9454`, the visible-sector list and its portal walk (`fn_800A98CC`, `fn_800A99EC`, recursive). `.rodata` is one string, 0x8048B688 (`"Game:Scene:Objects"`); the three words before it are `fn_80445590`'s pool, the scene reader's tail | 4 |
| 0x800A9EE8-0x800AA678 | **The sensor class** (9 functions, vtable `lbl_804F5170`). `.rodata` 0x8048B69C (0.5f), then the unread pools of the two float-reading inlines it calls, `__6Vector` (1.0f) and `Vector_NormalizeLen` (0.0f, 1.0f). Those close a file, so **0x800AA678 is an edge**. That 0x800A9EE8 is one is a guess: the class is its own subject, but nothing in the code or `.rodata` decides it | 4 |
| 0x800AA678-0x800AC114 | **Portal clippers** (5 functions): the same visibility test and clip for a portal (`fn_800AA678`, `fn_800AACC0`) and for a second class with its corners at `+0x0` and normal at `+0x40` (`fn_800AA99C`, `fn_800AB5BC`; a mirror, a guess). `.rodata` 0x8048B6B0-0x8048B718; the unread 1.0, -1.0, 0.01 and `double` 0.0 from 0x8048B700 close it (a header's constants, a guess) | 4 |
| 0x800AC114-0x800AC7F8 | **Template to entity**: spawn (`gameThing_CreateFromTemplate`, `gameThing_CreateFromProps`), the property dispatcher `gameThing_ApplyProp`, the property-list loop `fn_800AC6A8`, the `CASTID` handler. A file of its own: its `.rodata` is only the font-name block at 0x8048B718, which opens a file and comes again at 0x8048B7A8 for the entity file. Both edges are placed by subject, since none of the code around them reads `.rodata` | 5 |
| 0x800AC7F8-0x800B271C | **The entity class**, one file: constructor, registry, handles, factory, update, world and sector lists, then the static initializer `fn_800B0B6C` (`List_Init` on `lbl_805528F0`, `.bss`, 0x30 with padding), the accessors and virtuals 0x800B0BEC-0x800B26A4, and `_GLOBAL_.I`/`.D` 0x800B26A4/0x800B26E0 (`.ctors` 0x80482620, `.dtors` 0x80482880). `.rodata` runs in `.text` order from the constructor's 0.0f at 0x8048B9E8 to `gameThing_GetHeight`'s at 0x8048BA78. The font names, `"invalid"` and debris names from 0x8048B7A8 open it (the same three open a file elsewhere); the static block at 0x8048BA8C (1.2, 0.8, 2.0...) starts its tail | 2, 3 |

The function-end pair marks no edge in the first three rows: the `goto` label in `fn_800A9524` brings it back, and `fn_8042EA08`, first used in `fn_800A99EC`, would drop it if it is a class template's constructor (a guess; see [`prodg.md`](prodg.md#the-function-end-branch-pair)).

Next to it: the model class (kind 0xE, `Game/fn_800974B4.cpp`) and kind 0xF (`Game/fn_80097750.cpp`), the prop file `Game/fn_800A3588.cpp`, the region class `Game/fn_800A473C.cpp`, the scene reader `Game/fn_800A4DF8.cpp` and the actor class `Game/fn_80084030.cpp`.

---

## 3. Layers

```
World                                 three entity lists; fn_80430BA0(sector) returns it
  Sector                              its own entities (section 4.4)
    Entity                            kind 0xD, this file
      Model                           kind 0xE, __5Actor: model, motion set, sound type
        Region                        kind 3, fn_800A473C
        ActorK                        kind 0xF, __6ActorK
          Actor (0 and 7), prop (2 and 8), projectile (4), sensor (0xC)
```

---

## 4. Data

### 4.1 Kinds (`u8` at `+0x0`)

`gameThing_NewByKind(kind)` allocates and constructs; the kinds not listed give 0.

| Kind | Class | Size | Constructor | Test |
|---|---|---|---|---|
| 0, 7 | Actor (vtable `lbl_804F4A18`) | 0x400 | `fn_800840F8` | `gameThing_IsActor` either, `gameThing_IsPlayerChar` 7 only: the `TYPE` of the playable templates (`plr_*`) in `Global.not` |
| 2 | Prop (vtable 0x804F4F88) | 0x2F0 | `fn_800A1170` | `gameThing_IsProp`; `fn_800B0CFC` adds kind 0x10 |
| 8 | The prop class again; takes `DROPITEM`, as actors do | 0x2F0 | `fn_800A1170` | `fn_800B0DDC` |
| 3 | Region (`REGION_*`; vtable `lbl_804F5080`) | 0x290 | `fn_800A473C` | `gameThing_IsRegion` |
| 4 | Projectile (`PROJECT_*`, `WALLMARK`; vtable 0x804F4E90) | 0x300 | `fn_8009E818` | `gameThing_IsProjectile` |
| 0xC | Sensor (vtable `lbl_804F5170`) | 0x2B0 | `fn_800A9EE8` | `gameThing_IsSensor` |
| 0xD | the base constructor's value (vtable `lbl_804F5268`) | | `fn_800AC7F8` | |
| 0xE, 0xF | Model, ActorK (vtable `lbl_804F4CA8`): bases, never built by the factory | | `__5Actor`, `__6ActorK` | `gameThing_HasModel` any with a model, `gameThing_IsActorK` any `ActorK` |

The casts 0x800B1478-0x800B15E0 are identity functions, one per test: the `gameThing_As*` names, `fn_800B1518` sensor, `fn_800B1540` kind 8, `fn_800B15B8` region.

### 4.2 The entity record

0x19C bytes to the end of the vptr; the derived classes start there. From the constructor `fn_800AC7F8`, the property handler `fn_800AE534` and the accessors; property names are `Global.not`'s.

| Offset | What |
|---|---|
| +0x00 | `u8` kind (section 4.1) |
| +0x01 | `u8` move type, `MOVETYPE` 0-4 |
| +0x04 | world, 0 while the entity is in none |
| +0x08 | which of the world's three lists holds it: 1 live, 2 props at rest (`fn_800B0540`: static, no timer), 3 disabled (thing flag 0x20000) |
| +0x0C, +0x10 | next and previous in that list |
| +0x14 | sector (`SECTORID`) |
| +0x18, +0x1C | next and previous in the sector's list |
| +0x20 | next in the list at `lbl_8066BA08`; render flag 0x1000 is set while it is on it |
| +0x24 | handle (section 4.3) |
| +0x28 | timer: the `Clock_GetGameMs` tick it ends at, 0 when off (`TIMER`) |
| +0x2C, +0x30 | `THINGFLAGS`, `RENDERFLAGS`: one accessor per bit, 0x800B0F88-0x800B12E8, 0x800B13A8 and 0x800B1978-0x800B1A68. Thing flags without one: 0x20 set up (`fn_800AD480`), 0x10000000 started (`fn_800AD9A4`), so neither runs twice |
| +0x40 | `COLLIDETYPE`, 0-11 |
| +0x44, +0x48, +0x4C | `float` `RADIUS`, `PROXRADIUS`, `HEIGHT`; `gameThing_GetHeight` returns the height, or the radius when it is 0 |
| +0x50, +0x60 | bounds, min and max, copied from the model's (`+0xB0` of its resource) and then moved by the matrix |
| +0x70, +0x74 | a list whose `int` array at `+0x194` refers to this entity, and the index there; `fn_800AE46C` zeroes that entry |
| +0x78 | 4x4 matrix: axes `+0x78`, `+0x88`, `+0x98`, position `+0xA8` |
| +0xBC | `char[0x20]` template name, or the scene's name for it |
| +0xDC | `char[0x20]` `CASTID`, lowercased |
| +0xFC | `char[0x20]` `DESCRIPTIONID`; `fn_800AFF88` returns it, or the `+0xBC` name when empty |
| +0x11C | the regions it is in, one bit per entry of its sector's region array; `fn_800AFD00` carries the bits over to a new sector |
| +0x124, +0x134 | `int[4]` each, -1 at construction |
| +0x144, +0x148 | count and array of the scene's `tThingFrame`s, 0x30 bytes each, position at `+0x10`; a sensor aims at the second |
| +0x14C | script (`SCRIPT`), started by `fn_800AD9A4` |
| +0x154 | head of its effects (a guess), linked at `+0x78`, vptr at `+0xC8` |
| +0x158 | head of its physics components ([`physics.md`](physics.md) section 3) |
| +0x15C, +0x160 | `u8 *` to the indices of the sectors it touches, at most 15, and their `u8` count (`fn_800AF0C4`); only with thing flag 0x800000 (`gameThing_TracksSectors`). While the count is not 0 the entity is on the list `lbl_805528F0` |
| +0x164 | `float` `THING_FARZDIST`, 30 at construction |
| +0x16C, +0x170 | tuning record and slot ([`characters.md`](characters.md), "Tuning records") |
| +0x174 | `PHYSMODEL` |
| +0x178 | physics part, constructor `PhysicsPart_Init`: flags `+0x178` and `+0x17C` (accessors 0x800B2024-0x800B24AC), Havok rigid body `+0x180`, mass `+0x184`, and the rest to `+0x190` ([`physics.md`](physics.md) section 3) |
| +0x198 | vptr |

### 4.3 Handles

`gameThing_AssignHandle` gives an entity the next free id from the counter `lbl_8066B9FC` (0 is skipped on wrap) and enters it in the registry `lbl_8066B9F8` (an int-keyed `Game:Hashtables` table, size hint 0x400). `gameThing_FromHandle` tries the actor `fn_80432924` returns (the player, a guess) first, then the table. `lbl_8066BA00` counts live entities.

### 4.4 World and sector

What this range reads of them; `Game/fn_800A4DF8.cpp` fills them in from the scene file.

| Offset | What |
|---|---|
| World +0x0C, +0x12C | sector count and the sectors, 0x1C0 bytes each |
| World +0x130, +0x134, +0x138 | heads of the three entity lists |
| Sector +0x10, +0xF4 | `u16` count and 0x60-byte items, which `fn_800A9524` sorts live ones first (`+0x8` set, flag 0x4000000 clear) |
| Sector +0x12, +0x58 | `u16` region count and the region entities |
| Sector +0x14, +0x18 | `u16` count and 0x70-byte model records: sector, material (a guess), `u8` vertex table `+0x12`, bounds `+0x20`, first index `+0x4C`, first vertex `+0x50`, `u16` counts of strip indices `+0x58` and of the list indices after them `+0x5A` |
| Sector +0x2C, +0x38, +0x40, +0x54 | three vertex tables (8-byte entries: `u16` position, `u16` value at `+0x6`), the positions, the `int` values (colours, a guess), the `u16` indices |
| Sector +0x16, +0x1C | `u8` portal count and the portals, 0x70 bytes each: flags (1 closed), the matching portal at `+0x4` and the sector on the other side at `+0x8` (indices until `fn_800A9524`), stamp `+0xC`, corners `+0x10`, normal `+0x50` |
| Sector +0x24 | head of its entities |
| Sector +0xD8 | stamp of the last flood that reached it (`lbl_8066B7D0`) |
| Sector +0xEC, +0xF0 | stamp of the last visibility pass (`lbl_8066B9D0`) and its index in that pass's list |
| Visible list | count, then 0x34-byte entries: sector, screen rectangle `+0x20`, portal depth `+0x30` |
| Sector +0x110, +0x114 | two lists of 0xC-byte `"Game:Scene:Objects"` nodes `{object, previous, next}`; `fn_800B3FD4` and `fn_800B3E68` take an object out of every sector's |

### 4.5 Virtual slots (`lbl_804F5268`)

26 slots, `+0x8` to `+0xD0`. Known: `+0x8` destructor, `+0x10` release, `+0x20` called by `fn_800AD9A4` (only if `fn_804329E0`), `+0x38` and `+0x40` the position's address, `+0x80` copies the matrix out, `+0x88` fills two vectors with 0, 255, 0 (debug colour, a guess), `+0x98` called first by `fn_800AD480`, `+0xB0` the rigid body, `+0xD0` called by `fn_800AD9A4`. `ActorK` adds `+0xD8` to `+0xE8`.

### 4.6 Sensor

`+0x290` `SENSOR_FLAGS`: 0x1 on, 0x2 or 0x4 widen the ray's collision mask (by 0x10 or 0x1), 0x8 casts three parallel rays, half the `RADIUS` apart. `+0x294` handle of the entity it sees, `+0x2A0` where the ray ends. `fn_800AA45C` tells the scripts of the entity lost (`fn_8007E430`) and found (`fn_8007E2FC`).

---

## 5. Notes

- **The accessors come after the static initializer**, so they were inline in the class ([`prodg.md`](prodg.md#inline-functions-and-the-tail-of-text)). `Game/fn_8007608C.cpp` hand-writes the same order.
- **The tail is done.** Every tail inline that this range calls is in a matched unit.
- **Accessors are easy to count wrong.** The virtuals among them have no direct callers; look in the vtables above before calling one dead.

---

## 6. Target Order

Work the rows in order and skip whatever is done; `configure.py` is the authority on unit status. Within a file, take the next function after the unit's current `.text` end, so that the unit grows as one contiguous range from the row's first function. If a function is stuck, record it in [`nonmatching.md`](nonmatching.md) and move on to the next row rather than leave a gap. Rows are numbered once; unit headers cite them (`docs/entity.md row N`), so don't renumber.

| # | Target | Range | Unit | Next action |
|---|---|---|---|---|
| 1 | Identify the front edges | 0x800A90F4-0x800AC7F8 | | Done (section 2); the edge at 0x800A9EE8 is still a guess |
| 2 | Static initializer, accessors and virtuals | 0x800B0B6C-0x800B271C | `Game/fn_800AC7F8.cpp` | Done |
| 3 | Entity methods | 0x800AC7F8-0x800B0B6C | `Game/fn_800AC7F8.cpp` | Done |
| 4 | Scene sectors, sensor and portal clippers | 0x800A90F4-0x800AC114 | `Game/fn_800A90F4.cpp`, `Game/fn_800A9EE8.cpp`, `Game/fn_800AA678.cpp` | Done |
| 5 | Template to entity | 0x800AC114-0x800AC7F8 | `Game/fn_800AC114.cpp` | Done |
| 6 | Last tail inline | `fn_80430858`, 0x80430858-0x804308AC | `Game/fn_804306D8.c` | Done |
| 7 | Rename pass | the functions sections 1 and 4 describe | | Done for section 1's entry points and every described function of this range with 5 or more calling functions, except `fn_800B0DDC` (what sets kind 8 apart is unknown), by [`core.md`](core.md) row 20's rules; the rest keeps `fn_` |

Out of scope: the derived classes above, the `Game:World` file from 0x800B271C and the actor controller and its states ([`controller.md`](controller.md)), and the physics part's own code ([`physics.md`](physics.md)).

---

## 7. Open Questions

- What are `+0x124` and `+0x134`?
- What do the `THINGFLAGS` and `RENDERFLAGS` bits mean? The accessors' callers would say.
