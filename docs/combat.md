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
- **Shared handlers.** Melee, DiveAttack and Ranged share the event handler `fn_800E1788`, which `fn_80058C94` also calls directly. Melee and DiveAttack share the contact handler `fn_800E2788`. Block and SuperBlock share the event handler `fn_800E4FCC`.
- **Attacks and hits.** `fn_800DDCB4` starts an attack, `fn_800E7A4C` lands a hit, `fn_800E8768` switches the attack volumes and `fn_800F43D4` sets them up. Virtual slot `+0x130` (`fn_800EADC0`) starts a reaction.

---

## 2. File Map

All of it is `-O0` game code. The `.ctors` entries 0x8048263C and 0x80482640 follow the more-states file's 0x80482638 with none between. `.rodata` jumps at 0x800F5CC8 (+0x24C) and at 0x800F9F88 (+0x30C). Before 0x800F5CC8 it rises in `.text` order without a jump; the only exceptions are two shared literals at the start.

| Range | Contents | Rows |
|---|---|---|
| 0x800D93CC-0x800F5CC8 | **Combat states**, one file (103 functions): the combat log, Melee, the dash attack and DiveAttack, Block and SuperBlock, hits and targeting, HitReaction, HugeReaction, Ranged, Strafe, the two Prones, Dodge and the attack volumes. Then static initializer `fn_800F5BDC` and `_GLOBAL_.I` 0x800F5C8C (`.ctors` 0x8048263C), with no inline functions between them. `.rodata` 0x8048D350-0x8048DED8: the font names, `"invalid"`, `"[MESHTYPEFLASH]"` and the debris names open it; the pools run 0x8048D5A0-0x8048DE6C; then the tail: the static block (1.2, 0.8, 2.0...) holding the pools of the tail inlines `fn_80447670` (0x8048DE6C) and `fn_80447830` (0x8048DEA8). `.sdata` 0x8066BA80-0x8066BAA4 and `.bss` 0x80552BE0-0x80553010 are read only from this file | 2-11 |
| 0x800F5CC8-0x800F9F88 | **Pickup and throw** (24 functions): four helpers (`fn_800F63DC` calls the other three), PickUpObject, MoveToPickUp, ThrowObject, then static initializer `fn_800F9ED8` (a `Vector` at `.bss` `lbl_80553010`) and `_GLOBAL_.I` 0x800F9F44 (`.ctors` 0x80482640). `.rodata` 0x8048DED8-0x8048E1C8: `"invalid"`, `"[MESHTYPEFLASH]"` and the debris names open it, the pools run 0x8048E09C-0x8048E154, and the tail follows. `.sdata` `lbl_8066BAA4` | 12 |

Neighbours: the more-states file's header tail, 0x8048D2E8-0x8048D350, is unclaimed (its unit claims up to 0x8048D2E8). The template registry file ([`versus.md`](versus.md) section 5) opens at 0x8048E1C8 with `"invalid"`, `"[MESHTYPEFLASH]"` and the font names, then the combo names from 0x8048E26C.

---

## 3. Data

| Object | What |
|---|---|
| `lbl_80552C00` (`.bss`, 0x410) | The combat log: a ring of 10 lines, 0x68 bytes each (text to `+0x5F`, the caller's second argument at `+0x64`). Eight formatters 0x800D9408-0x800D9D68 (`"%s->%s: %s (%s)"`, `"ATTACK %s: %s, dmg=%d, dmgFlags=0x%x, react=%s"`, `"*nobody*"`) `sprintf` a line and pass it to `fn_800D9E7C`, which stores it while `lbl_8066BA98` is set, and also prints it to the file at `lbl_8066BA88` when there is one (`stdFile_Printf`). `fn_800D9F74` draws the ring with `fn_800B91D0`, the on-screen text printer ([`controller.md`](controller.md) section 2) |
| 0x8066BA88-0x8066BAA4 (`.sdata`) | The log's file `+0x88`, next slot `+0x8C` (wraps after 9), oldest slot `+0x90`, count `+0x94` and enable flag `+0x98`; `fn_800D93CC` zeroes the last four |
| `lbl_80552BE0`, `lbl_80552BF0` (`.bss`, 0x10 each) | Two `Float4`s that the static initializer `fn_800F5BDC` sets to (0, 0, 0, 1) |

---

## 4. Notes

- **34 small units cover 55% of this range** (33 in the first file, `Game/fn_800F97F4.cpp` in the second), all matched in Oct-Nov 2026 before files were mapped. Most read their pools through `extern_pool`; three claim a slice of `.rodata` (`fn_800E6B44`, `fn_800EE060`, `fn_800F30E8`). Merging them into the file's unit replaces both with the unit's own `.rodata`.
- **Some unit headers misname their function.** The registration (`Game/fn_800B94E8.cpp`, the `Controller_RegisterState` calls) is the authority: `fn_800F30E8` is Prone's exit, `fn_800F3AE0` Dodge's exit, and `fn_800F97F4` ThrowObject's event handler.
- **The `.rodata` opening and tail are header data that no code reads**, except `"invalid"` at 0x8048D3DC, which `fn_800D9538`, `fn_800D96A0`, `fn_800D99AC` and `fn_800D9D68` read. `Game/fn_800CE67C.cpp` shows how a unit writes such a block.
- **The tail inlines `fn_80447670`** (accessors of the object `fn_80446E10` resets, the attack volume) **and `fn_80447830`** (`unpack__6Packed`) are matched, and read their pools from the first file's tail at 0x8048DE6C and 0x8048DEA8. So that tail must keep those bytes where they are.
- **Unmatched physics helpers** (`fn_8006645C`, `fn_80066604`, `fn_8006683C`, `fn_80065CB0`) are again the most common outside calls. Declare them; don't wait for them.

---

## 5. Target Order

Work the rows in order and skip whatever is done; `configure.py` is the authority on unit status. Within a row, take the next function after the unit's current `.text` end, so that the unit grows as one contiguous range from the row's first function. When the range reaches an already-matched unit, merge that unit in. If a function is stuck, record it in [`nonmatching.md`](nonmatching.md) and move on to the next row rather than leave a gap. Rows are numbered once; unit headers cite them (`docs/combat.md row N`), so don't renumber.

| # | Target | Range | Unit | Next action |
|---|---|---|---|---|
| 1 | Identify the edges | 0x800D93CC-0x800F9F88 | | Done (section 2) |
| 2 | Combat log | 0x800D93CC-0x800DA254 | `Game/fn_800D93CC.cpp` | Match 12 functions, none matched yet |
| 3 | Melee | 0x800DA254-0x800E2970 | row 2's | Merge `fn_800DA254`, `fn_800DA5F8`, `fn_800DBC90`, `fn_800DBF1C`, `fn_800DEDB4`, `fn_800E0458`, `fn_800E1570`, `fn_800E1788` and `fn_800E2788`; match `fn_800DD3F8` |
| 4 | Dash attack and DiveAttack | 0x800E2970-0x800E4048 | row 2's | Merge `fn_800E2970`, `fn_800E339C`, `fn_800E3720` and `fn_800E3934`; match `fn_800E3FC8` |
| 5 | Block and SuperBlock | 0x800E4048-0x800E5B2C | row 2's | Match `fn_800E4048`, `fn_800E4268`, `fn_800E44DC` and `fn_800E4F3C`; merge `fn_800E4FCC`, `fn_800E50AC` and `fn_800E592C` |
| 6 | Hits and targeting | 0x800E5B2C-0x800EA2F8 | row 2's | Merge `fn_800E5B2C`, `fn_800E6094`, `fn_800E6B44`, `fn_800E7A4C`, `fn_800E8768` and `fn_800E906C`; match `fn_800E5F04`, `fn_800E82C0`, `fn_800E8474`, `fn_800E8508`, `fn_800E8628`, `fn_800E9630` and `fn_800E9AF8` |
| 7 | HitReaction | 0x800EA2F8-0x800ED448 | row 2's | Match `fn_800EA2F8`, `fn_800EA408`, `fn_800EADC0`, `fn_800EB3DC` (0x1658), `fn_800ECD1C` and `fn_800ECE1C`; merge `fn_800ECA34` |
| 8 | HugeReaction | 0x800ED448-0x800F0780 | row 2's | Merge `fn_800ED448`, `fn_800EE060` and `fn_800F0328`; match `fn_800ED808`, `fn_800EE970`, `fn_800EEE48` (0x14A0) and `fn_800F02E8` |
| 9 | Ranged | 0x800F0780-0x800F1D8C | row 2's | Match `fn_800F0780`, `fn_800F095C` and `fn_800F0A3C`; merge `fn_800F0AA0` and `fn_800F1644` |
| 10 | Strafe, Prone, Dodge, Prone | 0x800F1D8C-0x800F43D4 | row 2's | Match 13 functions; merge `fn_800F257C`, `fn_800F30E8`, `fn_800F31BC` and `fn_800F3AE0` |
| 11 | Attack volumes and the file's end | 0x800F43D4-0x800F5CC8 | row 2's | Merge `fn_800F43D4`; match `fn_800F5BDC` and `fn_800F5C8C`; claim the `.ctors`, `.sdata`, `.bss` and `.rodata` tail (section 2) |
| 12 | Pickup and throw | 0x800F5CC8-0x800F9F88 | `Game/fn_800F5CC8.cpp` | Match 23 functions; merge `fn_800F97F4` |
| 13 | Rename pass | the functions sections 1 and 3 describe | | After rows 2-12. It includes the `+0x18` flag accessors that [`controller.md`](controller.md) row 10 left as `fn_`, once section 6 settles their bits |

Out of scope: the template registry file from 0x800F9F88 ([`versus.md`](versus.md) section 5), the controller and its other states ([`controller.md`](controller.md)), and the physics part's own code (0x8005A534-0x80067148).

---

## 6. Open Questions

- What do the `+0x18` flag bits mean ([`controller.md`](controller.md) section 4.3)? The setters' callers would say, and most of them are in these states.
- What does the 2 at `+0x50` of a state's entry mean? Every combat state but DiveAttack has it, and so do Dead, Stand, Walk, Run, WirePickup and Replay; no air, wall or flight state does (a guess: the actor is on the ground).
