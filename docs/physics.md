# Physics Map

Where the game's physics code is (0x80058C2C-0x8007608C), which files it makes, and the order to decompile them in (section 5). It is the game's side of Havok: the two worlds, every entity's rigid body, hit regions, constraints and ragdolls. Havok itself (0x802679C4 on) is middleware.

See also:
- The per-function loop: [`workflow.md`](workflow.md).
- The entity record the physics part belongs to: [`entity.md`](entity.md) section 4.2.
- The controller whose virtual slots and per-frame code call in here: [`controller.md`](controller.md) section 4.
- `PHYSMODEL` and the property table: [`characters.md`](characters.md) section 3.
- The tail inlines that read these files' pools: [`versus.md`](versus.md) section 5, row 8.

**This is a reference, not a narrative: read the section you need.** `configure.py` is the authority on which units are matched, and a matched function's source is the authority on what it does; this file records what the source can't say. **Names:** none of the function names are the DOL's. `config/GVLE69/renames.txt` lists them by address. What a function does is read from its disassembly and callers; guesses are marked.

---

## 1. Entry Points

- **Per frame**, from `fn_8002BD34`, in this order: `World_UpdateEntities` (first pass over the entities), `Physics_StepMain` (steps the main world), `World_MoveEntities` (second pass; moves each entity by its `MOVETYPE`, which for types 1-3 copies the body back to the entity), `Physics_StepSecond` (steps the second world).
- **Setup and teardown.** `Physics_Init` at boot, `Physics_CreateWorlds` from `World_Load` (makes both worlds), `Physics_DeleteWorlds` deletes them, from the teardown `fn_8002CD84`.
- **An entity's body.** `Physics_CreateBody(entity, flag)` makes it, `Physics_ReleaseBody` releases it. `Physics_ApplyProp` sets the `PHYSICS_*` properties. `Physics_CreateComponents(entity, PHYSMODEL)` makes the components (section 3).
- **The helpers matched code calls most.** Those that act on the body do nothing without one:

| Function | What |
|---|---|
| `Physics_SetVelocity`, `Physics_SetAngularVelocity` | set the linear, the angular velocity |
| `Physics_ZeroVelocity` | zeroes both |
| `Physics_GetVelocity`, `Physics_GetSpeed` | read the velocity, the speed |
| `Physics_SetKeyframed(e, on)` | makes the body keyframed (motion type 6) or gives back its own motion; `Physics_IsKeyframed` tests for it |
| `Physics_SetGravity(e, on, force)` | gravity. Off adds a force of mass x 20 up, against the world's (0, 0, -20). It returns early if nothing changes, unless `force` is set |
| `Physics_SetFriction(e, f)` | sets the friction |
| `Physics_SetActive(e, on)` | activates or deactivates the body's simulation island |
| `Physics_DisableCollision`, `Physics_EnableCollision` | stop and restore collision between two things, by a list of body pairs in the main world's filter (ThrowObject, throws and pickups use them) |
| `gameThing_FacePoint`, `gameThing_FaceDir`, `gameThing_FaceAway` | turn an entity to face a point, a direction, away from a direction |

- **Ragdolls.** `Ragdoll_Start` starts one (the controller's death slot `+0x70` and a dead actor's event 0x26 call it), `Ragdoll_End` ends it, and `Ragdoll_Find` finds an actor's. `Ragdoll_AttachToHand` attaches one to the hand that picked it up.

---

## 2. File Map

All of it is `-O0` game code. It is six files, not one: every file that includes a certain header writes the same data after its own pools, most often the static block 1.2, 0.8, 2.0... ([`prodg.md`](prodg.md#inline-functions-and-the-tail-of-text)), and each of these files ends with such a tail.

| Range | Contents | Rows |
|---|---|---|
| 0x80058C2C-0x8005A778 | **Event handlers.** Matched. `.rodata` 0x80486FC8-0x804871F8, `.sdata` `lbl_8066B82C`. The end: `fn_8005A778` lacks the [branch pair](prodg.md#the-function-end-branch-pair), though the `switch` in `fn_8005A6A8` before it clears the flag, so it most likely opens the next file | 2 |
| 0x8005A778-0x8005AD18 | **Turning and moving helpers.** Matched. `.rodata` 0x804871F8-0x80487230 | 3 |
| 0x8005AD18-0x80061678 | **Constraints.** Matched. `.rodata` 0x80487230-0x804873E8: the `constraint_*` names, pool to 0x80487380, tail with the pools of the tail inlines `fn_8043BC48` to `fn_8043CCAC`, `"invalid"` last. Vtables from 0x804F3388. No `.ctors` entry | 4-5 |
| 0x80061678-0x80070228 | **The physics core.** Matched. `.rodata` 0x804873E8-0x804877A8 from `"Havok:Stack"`, with `fn_8043CEE4`'s pool in the tail at 0x80487728. `.ctors` 0x804825F8, `.bss` 0x80544ED0-0x8054A130, `.sdata` 0x8066B830-0x8066B87C, vtables from 0x804F3FE8. An unread `"wb"` (0x804876E4) comes from a stripped function, probably the writer of the shape files `Shape_Read` reads | 6-12 |
| 0x80070228-0x80074814 | **Ragdolls.** Matched. `.rodata` 0x804877A8-0x804878F8, with `fn_80440FFC`'s pool in the tail at 0x80487888. `.ctors` 0x804825FC, `.bss` `lbl_8054A130`, vtables from 0x804F4558. Unread literals (0x804877D0-0x804877F8, 0x80487850) come from stripped functions | 13 |
| 0x80074814-0x8007608C | **Per-frame entity passes.** Matched. `.rodata` 0x804879A0-0x80487BF0, pool 0x80487B74-0x80487B9C between the unread debris names and the tail. `.sdata` 0x8066B87C-0x8066B888. No `.ctors` entry | 14 |

- **0x804878F8-0x804879A0 is read by no code** and falls between the last two files: a second static block, then `"Game:Steering"`. Probably files whose functions were all dead-stripped.
- **`"invalid"` just before the debris names** (0x80486FC0, 0x80487998) may belong to either neighbour.
- **Neighbours.** The cut file ends at 0x80058C2C and the script base file starts at 0x8007608C ([`story.md`](story.md) section 2). 0x803A2304-0x803A2B70, `-O0` code among Havok's, calls the entity's physics part and is out of scope.

---

## 3. Data

**The entity's physics fields.** The part itself starts at `+0x178`, constructor `PhysicsPart_Init`:

| Offset | What |
|---|---|
| +0x158 | head of the component list |
| +0x174 | `PHYSMODEL` |
| +0x178, +0x17C | `PHYSICS_FLAGS` and `PHYSICS_STATEFLAGS`. `+0x178` bit 0x2: gravity is off |
| +0x180 | Havok rigid body |
| +0x184 | mass (`PHYSICS_MASS`, at least 0; `fn_800B24D8` returns it) |
| +0x188 | how far the body sits from the position along the matrix's third axis |
| +0x18C | the action that cancels gravity while it is off |
| +0x190 | an actor's character object, constructor `CharacterBody_Init`, made by `Controller_CreateCharacterBody`; body at its `+0x8` |

**A component**: entity `+0x0`, next `+0x4`, type `+0xC`, vptr `+0x10`. `Physics_FindComponent(entity, type)` finds one. `Physics_CreateComponents` picks the class of each by a name in the physics model:

| Type | Name | Constructor | Vtable |
|---|---|---|---|
| 0 | `collide` | `CollideComponent_Init` | 0x804F4158 |
| 1 | `platform` | `PlatformComponent_Init` | 0x804F4110 |
| 2 | `hitRegion_*` | `HitRegions_Init`; found by `HitRegions_Find` | 0x804F40C8 |
| 3 | ragdoll | `Ragdoll_Init`, from `Ragdoll_Create` instead; found by `Ragdoll_Find` | 0x804F45A0 |
| 4 | constraints | `ConstraintComponent_Init`, then `ConstraintComponent_MakeBodies` | 0x804F3C90 |

**The ragdoll component** (`Ragdoll` in `Game/fn_80070228.cpp`, 0x324 bytes) has the same interface base at `+0x14` (vtable 0x804F4558), and up to 18 records like the constraint component's, 0x28 bytes each, at `+0x20`; their count is at `+0x2F0`:

| Offset | What |
|---|---|
| +0x18 | set while it drives the skeleton; events 3 and 1 or 4 turn it on and off |
| +0x2F4 | the record whose body gives the entity its position: the bone of type 11, else 1, else 12 |
| +0x2F8 | contact listener (vtable 0x804F45E8). It works out a contact's sound but nothing plays it |
| +0x2FC to +0x304 | who holds it: handle, bone (less than 0 for the entity's own matrix) and the `u16` index on it |
| +0x30C, +0x310 | the constraint and the body that tie it to the holder's hand |
| +0x314 | set until that body, at 6 units a second, has reached the hand |
| +0x31C | set while it blends back to the animation, which ends in clip 0x127 plus the `u16` at `+0x320`. No matched code sets it |

**The constraint component** (`Component` in `Game/fn_8005AD18.cpp`) has a second base at `+0x14`, the interface it passes to its constraints (vtable 0x804F3C48; the methods are 0x80060AC0-0x80060C48 and `fn_80060720`). It keeps up to 15 records of 0x24 bytes at `+0x60`, one per bone with a constraint: body `+0x0`, bone `+0x4`, Havok constraint `+0x8`, second body `+0xC`. The bone's first word is its constraint object, whose `u16` at `+0x60` holds flags:

| Bit | Accessor | What |
|---|---|---|
| 0x1 | `ConstraintDef_HasOwnAnchor` | it is tied to a body made for it (`+0xC`), not to another record's |
| 0x4 | `ConstraintDef_CanBreak` | it can break (slot +0x130, `ConstraintDef_Struck`, when something hits the body) |
| 0x10 | `ConstraintDef_IgnoresForces` | rays, impulses and blasts skip it |
| 0x20 | `ConstraintDef_IsRagdollOnly` | only the ragdoll uses it: the constraint component skips it, and the ragdoll shapes are made for no other |
| 0x80 | `ConstraintDef_HasNoBody` | a record without a body |
| 0x100 | `ConstraintDef_BreaksTied` | breaking it breaks the records tied to it instead |
| 0x200 | `ConstraintDef_IgnoresHits` | it breaks only that way, not from a hit |
| 0x800 | `ConstraintDef_BreaksNamed` | breaking it breaks the record named at `+0xA2` instead |
| 0x1000 | `ConstraintDef_IsAnimated` | the animation moves the body, not the other way round, unless `fn_8043C404` is set on the record |
| 0x2000, 0x4000 | `ConstraintDef_GetVelocityLimit` (0, 1; -1 for neither) | the body's velocity is kept within 1.25 of the one at the component's `+0x2D0`, `+0x2E0` |
| 0x8000 | `ConstraintDef_InSecondWorld` | the body lives in the second world |

**The constraint classes** are registered by name in `ConstraintDef_RegisterAll`. Their base constructor is `ConstraintDef_Init` (vtable 0x804F3B08), and each vtable is 0x140 bytes, of which the base (constructor `fn_80234C0C`) introduces slots +0x8 to +0xF0. The names at `+0x62` and `+0x82` are the record it is tied to and the one whose body stands in for its own:

| Name | Factory | Vtable |
|---|---|---|
| `constraint_fixed`, `constraint_detached` | `fn_8043C514` (tail) | |
| `constraint_deflector` | `ConstraintDef_NewDeflector` | 0x804F39C8 |
| `constraint_p2p` | `ConstraintDef_NewP2P` | 0x804F3888 |
| `constraint_ragdoll` | `ConstraintDef_NewRagdoll` | 0x804F3748 |
| `constraint_limitedp2p` | `fn_8043C5A4` (tail) | |
| `constraint_hinge` | `ConstraintDef_NewHinge` | 0x804F3608 |
| `constraint_limitedhinge` | `ConstraintDef_NewLimitedHinge` | 0x804F34C8 |
| `constraint_locked` | `ConstraintDef_NewLocked` | 0x804F3388 |

**Globals:**

| Object | What |
|---|---|
| `lbl_8066B834`, `lbl_8066B83C` (`.sdata`) | the main world and its collision filter. It steps on game time, at most 1/60 s (`lbl_8066B830`) at a time; less than 0.004 s waits for the next frame |
| `lbl_8066B840`, `lbl_8066B844` | the second world and its filter, for the bodies of constraints with flag 0x8000 (above). It steps on real time, but only while game time runs |
| `lbl_8066B848`, `lbl_8066B84C` | time not yet stepped, one per world |
| `lbl_8066B854`, `lbl_8066B858` | set while a world steps, and inside a contact callback. While either is set or the main world is locked, `Physics_IsLocked` returns nonzero and changes to a body must be queued |
| `lbl_80544F20`, `lbl_8066B850` | the queue: 128 records of 0x60 bytes (type, then body or handle) and their count. `PhysQueue_Add` adds one, dropping a repeat of the same type and body and anything past 128; `PhysQueue_Run` runs them before the main world's first step and after each one |
| `lbl_80547F20` (`.bss`) | gravity, (0, 0, -20) |
| `lbl_80544EE0`, `lbl_80544EF0` | the box of both worlds, min and max. A body that reaches a side of the main world's goes to its entity's virtual slot +0xC8, or is removed if it has none |
| `lbl_80544F00`, `lbl_80544F10` | `PHYSICS_VELOCITY` and `PHYSICS_ROTVEL` of the entity being built |
| `lbl_8066D5E8` to `lbl_8066D5F8` (`.sbss`) | the same for `MASS`, `FRICTION` (0.5 by default), `ELASTICITY` (0.2), `VELDRAG` and `ROTDRAG`. `Physics_ApplyProp` ignores `PHYSICS_THRUST` |
| `lbl_8054A130` (`.bss`) | a pose, 192 matrices: the ragdoll file copies the skeleton's here before it changes it |

**Body properties** (Havok's, by type): 0 is the owning entity's handle, or 0 (`fn_8043E254` sets it). 3 is an entity's handle too (`Body_SetEntity` sets it, `Body_GetEntity` gives the entity). 1 and 2 hold a pointer and 4 an int; what they are for is unknown.

---

## 4. Notes

- **Every unit's `.rodata` claim must end on an 8-byte boundary** ([`matching_notes.md`](matching_notes.md), the `.rodata` alignment entry), and header data that no code reads has to be written out. `Game/fn_800D93CC.cpp` shows how a unit writes the opening and the tail.
- **The inline virtuals follow the static initializer** in the core and ragdoll files, in vtable order ([`prodg.md`](prodg.md#inline-functions-and-the-tail-of-text)).
- **Havok calls** (0x802679C4-0x80411000) and most tail inlines are unmatched. Declare them; don't wait for them.

---

## 5. Target Order

Work the rows in order and skip whatever is done; `configure.py` is the authority on unit status. Within a row, take the next function after the unit's current `.text` end, so that the unit grows as one contiguous range from its file's first function. When the range reaches an already-matched unit, merge that unit in. If a function is stuck, record it in [`nonmatching.md`](nonmatching.md) and go on to the next file's first row, since its own file can't grow past it. Rows are numbered once; unit headers cite them (`docs/physics.md row N`), so don't renumber.

| # | Target | Range | Unit | Next action |
|---|---|---|---|---|
| 1 | Identify the edges | 0x80058C2C-0x8007608C | | Done (section 2) |
| 2 | Event handlers | 0x80058C2C-0x8005A778 | `Game/fn_80058C2C.cpp` | Done |
| 3 | Turning and moving helpers | 0x8005A778-0x8005AD18 | `Game/fn_8005A778.cpp` | Done |
| 4 | Constraint component | 0x8005AD18-0x8005E8B4 | `Game/fn_8005AD18.cpp` | Done |
| 5 | Constraint classes | 0x8005E8B4-0x80061678 | row 4's | Done |
| 6 | Worlds and stepping | 0x80061678-0x80061DF4 | `Game/fn_80061678.cpp` | Done |
| 7 | The controller's character object, contacts and ledge test | 0x80061DF4-0x800634C0 | row 6's | Done |
| 8 | The entity's physics part | 0x800634C0-0x800671B8 | row 6's | Done |
| 9 | Properties and components | 0x800671B8-0x800695B4 | row 6's | Done |
| 10 | Collision shapes (`"Physics:Objects"`, `.noc`) | 0x800695B4-0x8006B7DC | row 6's | Done |
| 11 | Body removal, the queue, contact callbacks | 0x8006B7DC-0x8006CFE8 | row 6's | Done |
| 12 | World creation, shape reader, the file's end | 0x8006CFE8-0x80070228 | row 6's | Done |
| 13 | Ragdolls | 0x80070228-0x80074814 | `Game/fn_80070228.cpp` | Done |
| 14 | Per-frame entity passes | 0x80074814-0x8007608C | `Game/fn_80074814.cpp` | Done |
| 15 | Rename pass | the functions sections 1 and 3 describe, and every physics function with 5 or more calling functions | | Done for those, except the ones whose meaning is open: `fn_8006348C` (always returns 1) and `fn_800654E4` (sets the flags a ray mask picks entities by, [`collision.md`](collision.md) section 3) (`config/GVLE69/renames.txt`) |

Out of scope: Havok, and the collision queries and the cut file's head ([`collision.md`](collision.md)).

---

## 6. Open Questions

- What do the bits of `PHYSICS_FLAGS` and `PHYSICS_STATEFLAGS` mean? The accessors are 0x800B2024-0x800B24AC; what ray casts make of them is in [`collision.md`](collision.md) section 3.
