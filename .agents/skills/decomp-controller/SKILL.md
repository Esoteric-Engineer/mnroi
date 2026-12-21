---
name: decomp-controller
description: Run decomp-next aimed at the actor controller in this GameCube decomp (mnroi, GVLE69). It picks the next open target in docs/controller.md's target order (the Game:World file, the controller's accessors and virtuals, its constructors and state registration, the per-frame code, the ground, air, wall, ledge, flight, swing and pickup states) and byte-matches it. Use when asked to run "/decomp-controller" or to decompile controller, actor state or world-loading code.
---

# decomp-controller: decomp-next, aimed at the actor controller

This is a wrapper. Read `.agents/skills/decomp-next/SKILL.md` and follow it exactly: its
preconditions, loop, rules, notes and report all apply. Only the steps below change.

## Changes to decomp-next

- **Before step 1, read `docs/controller.md` section 6 (Target Order) only**: the table and the row
  you land on. That is enough to pick a target. Read the other sections *on demand*, once you know
  what you are working on: section 2 for the file map, section 4 for the record, the state table,
  the flags, the virtual slots and the world. Don't read the file end to end.
- **Step 1 (Choose):** if the user named a function or unit, work that one. Otherwise take the
  first row of `docs/controller.md` section 6 that is not done (check `configure.py`), and in it the
  next function after the unit's current `.text` end, so that the unit grows as one contiguous range
  from the row's first function. This replaces decomp-next's "next to an already-matched unit"
  rule. Some rows have a different shape:
  - **Row 3 (accessors):** mostly 0x28-0x50 bytes each, so match a run of them per session, not
    one. The unit starts with the static initializer; `Game/fn_800AC7F8.cpp` shows how a unit writes
    the accessors and virtuals after it.
  - **Rows 5 to 8** grow one unit. Row 8 ends where row 3's unit starts, so merge that one in too.

  Still skip anything in `docs/nonmatching.md`. If the target is stuck, record it there and take the
  next function, then the next row, instead of leaving a gap in a unit.
- **Step 3 (Claim):** name a unit after its first function, as section 6 lists. If the unit already
  exists, extend its range rather than starting a new one. **When the range reaches an
  already-matched unit, merge it in:** move that unit's source into this one, delete its
  `splits.txt` block, its `configure.py` entry and its source file, repoint the docs and tool
  docstrings that cite it (`grep -rn` its path in `docs/` and `tools/`), and require
  `main.dol: OK` as for any match.
- **One record type per unit.** The matched units each declare a partial `Obj`, `EObj` or `Entity`
  for the controller. When you merge them, fold those into one struct that follows section 4.1.
  Declare it locally: don't add a shared header, whose inline functions would emit linkonce copies
  into every unit that includes it.
- **Names:** keep `fn_XXXXXXXX` and `extern "C"` until row 10. Rename only through
  `config/GVLE69/renames.txt` and `tools/rename.py`, by `docs/core.md` row 20's rules, and then
  compare the strict report (`docs/workflow.md` section 3): the accessors have callers in many
  matched units.

## Recording what you learn

`docs/matching_notes.md` and `docs/nonmatching.md` rules from decomp-next still apply. In addition:

- When matching a function tells you what a record field, flag bit, state handler or virtual slot
  does, update the tables in `docs/controller.md` section 4, and remove the item from section 7 if
  it is settled.
- Facts about what a state does in play go in `docs/characters.md`, about the input object or the
  AI in `docs/ai.md`, about the entity, world or sector record in `docs/entity.md`.

Keep entries factual and short; mark guesses as guesses.

**`docs/controller.md` is a reference, not a log, and every line you add is a line every future run
pays for.** Write only what is expensive to re-derive from the DOL: field meanings, confirmed file
edges and why, which blocker stops a row, facts about code that is still unmatched. Don't record
what a matched function does (its source says that) or how the work went (git log says that). When a
match makes a passage redundant, delete it. Keep each row's status to one line.

**The notes go in `docs/`, not at the top of the unit.** Cap a source file's header comment at three
lines: what the file holds, and which doc holds the rest (`docs/controller.md row N`). Comments
inside are one-liners: a function symbol, a struct offset that takes thought (`// +0xNN`), a
literal's text. Before the report, reread every comment the run added and cut the ones that repeat a
declaration, say what the code does, or explain why the source is shaped as it is
(`docs/matching_notes.md` does).

## Report

Use decomp-next's report. Add one line on what the work taught about the controller, if anything,
and one line naming the section 6 row you worked and the next open target. If every row is done, or
every open one is stuck, say that the target order needs a planning session. Then give the commit
message as decomp-next specifies.
