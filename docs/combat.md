# Combat States Map

Where the actor controller's combat states are (0x800D93CC-0x800F9F88), which files they make, and the order to decompile them in (section 5). They are states of the controller in [`controller.md`](controller.md), and share its record, state table, flags and virtual slots (its section 4). This file doesn't repeat those.

See also:
- The per-function loop: [`workflow.md`](workflow.md).
- The controller record (4.1), the state table with every handler (4.2), the `+0x18` flags (4.3) and the virtual slots (4.4): [`controller.md`](controller.md).
- What the moves, hits, blocks and attack volumes do in play: [`characters.md`](characters.md) sections 3 and 4.
- The input object at `+0x1A4`: [`ai.md`](ai.md) section 2.
- The PLAYER and GLOBALS tuning fields: `tools/nvbtool.py`.

**This is a reference, not a narrative: read the section you need.** `configure.py` is the authority on which units are matched, and a matched function's source is the authority on what it does; this file records what the source can't say. **Names:** the state names are the DOL's.

---

## 1. Entry Points

- **States.** Melee (0x0B), DiveAttack (0x11), Block (0x15), SuperBlock (0x16), HitReaction (0x0C), HugeReaction (0x0D), Ranged (0x18), Strafe (0x0E), Prone (0x0F and 0x1D) and Dodge (0x1C) are in the first file; PickUpObject (0x13), MoveToPickUp (0x14) and ThrowObject (0x12) in the second. Their handlers are in [`controller.md`](controller.md) section 4.2, from the matched registration (`Game/fn_800B94E8.cpp`).
- **Shared handlers.** Melee, DiveAttack and Ranged share the event handler `Controller_AttackEvent`, which `fn_80058C94` also calls directly. Melee and DiveAttack share the contact handler `Controller_AttackContact`. Block and SuperBlock share the event handler `Controller_BlockEvent`.
- **Attacks and hits.** `Controller_StartAttack` starts an attack, `Controller_LandHit` lands a hit, `Controller_StartVolume` switches an attack volume on and `AttackVolume_Init` sets one up. Virtual slot `+0x130` (`Controller_StartReaction`) starts a reaction.

---

## 2. File Map

All of it is `-O0` game code. The `.ctors` entries 0x8048263C and 0x80482640 follow the more-states file's 0x80482638 with none between. `.rodata` jumps at 0x800F5CC8 (+0x24C) and at 0x800F9F88 (+0x30C). Before 0x800F5CC8 it rises in `.text` order without a jump; the only exceptions are two shared literals at the start.

| Range | Contents | Rows |
|---|---|---|
| 0x800D93CC-0x800F5CC8 | **Combat states**, one file (103 functions): the combat log, Melee, the jump attack and DiveAttack, Block and SuperBlock, hits and targeting, HitReaction, HugeReaction, Ranged, Strafe, the two Prones, Dodge and the attack volumes. Then static initializer `fn_800F5BDC` and `_GLOBAL_.I` 0x800F5C8C (`.ctors` 0x8048263C), with no inline functions between them. `.rodata` 0x8048D350-0x8048DED8: the font names, `"invalid"`, `"[MESHTYPEFLASH]"` and the debris names open it; the pools run 0x8048D5A0-0x8048DE6C; then the tail: the static block (1.2, 0.8, 2.0...) holding the pools of the tail inlines `fn_80447670` (0x8048DE6C) and `fn_80447830` (0x8048DEA8). `.sdata` 0x8066BA80-0x8066BAA4 and `.bss` 0x80552BE0-0x80553010 are read only from this file | 2-11 |
| 0x800F5CC8-0x800F9F88 | **Pickup and throw** (24 functions): four helpers (`fn_800F63DC` calls the other three), PickUpObject, MoveToPickUp, ThrowObject, then static initializer `fn_800F9ED8` (a `Vector` at `.bss` `lbl_80553010`) and `_GLOBAL_.I` 0x800F9F44 (`.ctors` 0x80482640). `.rodata` 0x8048DED8-0x8048E1C8: `"invalid"`, `"[MESHTYPEFLASH]"` and the debris names open it, the pools run 0x8048E09C-0x8048E154, and the tail follows. `.sdata` `lbl_8066BAA4` | 12 |

Neighbours: the more-states file's header tail, 0x8048D2E8-0x8048D350, is unclaimed (its unit claims up to 0x8048D2E8). The template registry file ([`versus.md`](versus.md) section 5) opens at 0x8048E1C8 with `"invalid"`, `"[MESHTYPEFLASH]"` and the font names, then the combo names from 0x8048E26C.

---

## 3. Data

| Object | What |
|---|---|
| `lbl_80552C00` (`.bss`, 0x410) | The combat log's ring of 10 lines (`LogLine` in `Game/fn_800D93CC.cpp`) |
| 0x8066BA88-0x8066BA9C (`.sdata`) | The log's file, next slot, oldest slot, count and enable flag. All start at 0, and nothing in the DOL sets the flag or opens the file, so the retail log never records or prints. The unread `"log"` and `"wa"` at 0x8048D8CC are the strings of an uncalled inline, which presumably opened it |
| `lbl_8066BA84` (`.sdata`) | 1, and nothing writes it: the attack volumes (`AttackVolume_Test`) then test a target's body directly instead of calling its virtual sweep |
| 0x8066BAA0 (`.sdata`) | 0x33826, unread; 0x8066BA7C, just before the file's `.sdata`, holds the same word, so it may be header data that ends each file's `.sdata` (a guess) |
| `lbl_80552BE0`, `lbl_80552BF0` (`.bss`, 0x10 each) | Two `Float4`s that the static initializer `fn_800F5BDC` sets to (0, 0, 0, 1) |

---

## 4. Notes

- **The unit's `.rodata` claim must end on an 8-byte boundary**, or `main.dol` comes out 32 bytes long with every function at 100% ([`matching_notes.md`](matching_notes.md), the `.rodata` alignment entry). A run can only stop at a function whose pool ends on one.
- **The `.rodata` opening and tail are header data that no code reads**, except `"invalid"` at 0x8048D3DC, which `fn_800D9538`, `fn_800D96A0`, `fn_800D99AC` and `fn_800D9D68` read. `Game/fn_800D93CC.cpp` shows how a unit writes the opening, the tail (after a hand-written static initializer, since cc1plus emits a generated one after every top-level `__asm__`) and the `.sdata` and `.bss`.
- **The tail inlines `fn_80447670`** (accessors of the object `fn_80446E10` resets, the attack volume) **and `fn_80447830`** (`unpack__6Packed`) are matched, and read their pools from the first file's tail at 0x8048DE6C and 0x8048DEA8. The unit exports `lbl_8048DE6C`, `lbl_8048DEA8` and `lbl_8048DEB0` for them.
- **Physics helpers** (`Physics_SetKeyframed`, `Physics_ZeroVelocity`, `Physics_DisableCollision`, `Physics_SetVelocity`) are again the most common outside calls. [`physics.md`](physics.md) section 1 says what each does.

---

## 5. Target Order

Work the rows in order and skip whatever is done; `configure.py` is the authority on unit status. Within a row, take the next function after the unit's current `.text` end, so that the unit grows as one contiguous range from the row's first function. When the range reaches an already-matched unit, merge that unit in. If a function is stuck, record it in [`nonmatching.md`](nonmatching.md) and move on to the next row rather than leave a gap. Rows are numbered once; unit headers cite them (`docs/combat.md row N`), so don't renumber.

| # | Target | Range | Unit | Next action |
|---|---|---|---|---|
| 1 | Identify the edges | 0x800D93CC-0x800F9F88 | | Done (section 2) |
| 2 | Combat log | 0x800D93CC-0x800DA254 | `Game/fn_800D93CC.cpp` | Done |
| 3 | Melee | 0x800DA254-0x800E2970 | row 2's | Done |
| 4 | Jump attack and DiveAttack | 0x800E2970-0x800E4048 | row 2's | Done |
| 5 | Block and SuperBlock | 0x800E4048-0x800E5B2C | row 2's | Done |
| 6 | Hits and targeting | 0x800E5B2C-0x800EA2F8 | row 2's | Done |
| 7 | HitReaction | 0x800EA2F8-0x800ED448 | row 2's | Done |
| 8 | HugeReaction | 0x800ED448-0x800F0780 | row 2's | Done |
| 9 | Ranged | 0x800F0780-0x800F1D8C | row 2's | Done |
| 10 | Strafe, Prone, Dodge, Prone | 0x800F1D8C-0x800F43D4 | row 2's | Done |
| 11 | Attack volumes and the file's end | 0x800F43D4-0x800F5CC8 | row 2's | Done |
| 12 | Pickup and throw | 0x800F5CC8-0x800F9F88 | `Game/fn_800F5CC8.cpp` | Done |
| 13 | Rename pass | the functions sections 1 and 3 describe | | Done for those, every combat function with 5 or more calling functions, and the `+0x18` flag accessors whose bits are settled (`config/GVLE69/renames.txt`). The state handlers keep `fn_` |

Out of scope: the template registry file from 0x800F9F88 ([`versus.md`](versus.md) section 5), the controller and its other states ([`controller.md`](controller.md)), and the physics code ([`physics.md`](physics.md)).

---

## 6. Open Questions

- What sets the `+0x18` bits 0x20, 0x40 and 0x2000 ([`controller.md`](controller.md) section 4.3)? They only change the camera, and no matched code sets them.
