---
name: decomp-combat
description: Run decomp-next aimed at the actor controller's combat states in this GameCube decomp (mnroi, GVLE69). It picks the next open target in docs/combat.md's target order (the combat log, Melee, the dash attack and DiveAttack, Block and SuperBlock, hits and targeting, HitReaction, HugeReaction, Ranged, Strafe, Prone, Dodge, the attack volumes, then the pickup and throw file) and byte-matches it, merging the small units matched earlier as it reaches them. Use when asked to run "/decomp-combat" or to decompile combat, attack, hit, block, reaction, pickup or throw code.
---

# decomp-combat: decomp-next, aimed at the combat states

This is a wrapper. Read `.agents/skills/decomp-next/SKILL.md` and follow it exactly: its
preconditions, loop, rules, notes and report all apply. Only the steps below change.

## Changes to decomp-next

- **Before step 1, read `docs/combat.md` section 5 (Target Order) only**: the table and the row
  you land on. That is enough to pick a target. Read the other sections *on demand*, once you know
  what you are working on: section 2 for the file map and its `.rodata`, `.sdata` and `.bss`,
  section 3 for the globals, section 4 for the notes. The controller record, state table, flags and
  virtual slots are in `docs/controller.md` section 4; read the table you need. Don't read either
  file end to end.
- **Step 1 (Choose):** if the user named a function or unit, work that one. Otherwise take the
  first row of `docs/combat.md` section 5 that is not done (check `configure.py`), and in it the
  next function after the unit's current `.text` end, so that the unit grows as one contiguous range
  from the row's first function. This replaces decomp-next's "next to an already-matched unit"
  rule. The rows have these shapes:
  - **Rows 2 to 11 grow one unit**, `Game/fn_800D93CC.cpp`, across the whole first file. Most of
    them reach already-matched units, which the row lists. Merging one is a step of its own (step 3
    below); when the next function is the start of such a unit, merge it rather than rematch it.
  - **Row 11 ends the file**: the static initializer, `_GLOBAL_.I`, and the claims on `.ctors`,
    `.sdata`, `.bss` and the `.rodata` tail that section 2 gives.
  - **Row 12** is the second file, `Game/fn_800F5CC8.cpp`, built the same way.

  Still skip anything in `docs/nonmatching.md`. If the target is stuck, record it there and take the
  next function, then the next row, instead of leaving a gap in a unit.
- **Step 3 (Claim):** name a unit after its first function, as section 5 lists. If the unit already
  exists, extend its range rather than starting a new one. **When the range reaches an
  already-matched unit, merge it in:**
  - Move that unit's source into this one, delete its `splits.txt` block, its `configure.py` entry
    and its source file.
  - Its pools then come from this unit's own `.rodata`, so drop its `extern_pool`.
  - Repoint the docs and tool docstrings that cite it (`grep -rn` its path in `docs/` and `tools/`).
  - Require `main.dol: OK`, as for any match.

  `.rodata`: the first file's opens at 0x8048D350 with header strings that no code reads but
  `"invalid"`. Write them as `Game/fn_800CE67C.cpp` does.
- **One record type per unit.** The matched units each declare a partial controller struct
  (`Obj`, `Melee : Obj` and others). When you merge them, fold those into one struct that follows
  `docs/controller.md` section 4.1. Declare it locally: don't add a shared header, whose inline
  functions would emit linkonce copies into every unit that includes it.
- **Names:** keep `fn_XXXXXXXX` and `extern "C"` until row 13. Rename only through
  `config/GVLE69/renames.txt` and `tools/rename.py`, by `docs/core.md` row 20's rules, and then
  compare the strict report (`docs/workflow.md` section 3): the controller's accessors and these
  states have callers in many matched units.

## Recording what you learn

`docs/matching_notes.md` and `docs/nonmatching.md` rules from decomp-next still apply. In addition:

- When matching tells you what a controller record field, `+0x18` flag bit, state handler or
  virtual slot does, update the tables in `docs/controller.md` section 4. When it settles a question
  in `docs/combat.md` section 6, remove the question.
- Facts about the combat files, their globals and their edges go in `docs/combat.md`. Facts about
  what a move, hit or reaction does in play go in `docs/characters.md`. Facts about the input object
  or the AI go in `docs/ai.md`.

Keep entries factual and short; mark guesses as guesses.

**`docs/combat.md` is a reference, not a log, and every line you add is a line every future run
pays for.** Write only what is expensive to re-derive from the DOL: field meanings, confirmed file
edges and why, which blocker stops a row, facts about code that is still unmatched. Don't record
what a matched function does (its source says that) or how the work went (git log says that). When a
match makes a passage redundant, delete it. Keep each row's status to one line.

**The notes go in `docs/`, not at the top of the unit.** Cap a source file's header comment at three
lines: what the file holds, and which doc holds the rest (`docs/combat.md row N`). A merged unit's
old header goes; don't stack them. Comments inside are one-liners: a function symbol, a struct
offset that takes thought (`// +0xNN`), a literal's text. Before the report, reread every comment
the run added and cut the ones that repeat a declaration, say what the code does, or explain why the
source is shaped as it is (`docs/matching_notes.md` does).

## Report

Use decomp-next's report. Add one line on what the work taught about the combat states, if anything,
and one line naming the section 5 row you worked and the next open target. If every row is done, or
every open one is stuck, say that the target order needs a planning session. Then give the commit
message as decomp-next specifies.
