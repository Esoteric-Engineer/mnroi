---
name: decomp-entity
description: Run decomp-next aimed at the entity layer in this GameCube decomp (mnroi, GVLE69). It picks the next open target in docs/entity.md's target order (the entity base class's accessors and virtuals, its methods, the handle registry, the factory, the scene sectors and visibility code, the sensor class, the template code) and byte-matches it. Use when asked to run "/decomp-entity" or to decompile entity, gameThing, handle or scene-sector code.
---

# decomp-entity: decomp-next, aimed at the entity layer

This is a wrapper. Read `.agents/skills/decomp-next/SKILL.md` and follow it exactly: its
preconditions, loop, rules, notes and report all apply. Only the steps below change.

## Changes to decomp-next

- **Before step 1, read `docs/entity.md` section 6 (Target Order) only**: the table and the row you
  land on. That is enough to pick a target. Read the other sections *on demand*, once you know what
  you are working on: section 2 for the file map and edges, section 4 for the kinds, the record,
  handles, sectors and vtables. Don't read the file end to end.
- **Step 1 (Choose):** if the user named a function or unit, work that one. Otherwise take the
  first row of `docs/entity.md` section 6 that is not done (check `configure.py`), and in it the next
  function after the unit's current `.text` end, so that the unit grows as one contiguous range
  from the row's first function. This replaces decomp-next's "next to an already-matched unit"
  rule. Some rows have a different shape:
  - **Row 1 (identify):** settle the edges from the code, the `.rodata` (a file's pools are one run,
    in `.text` order), the function-end pair (`tools/pair_map.py`) and the callers. Write each edge
    and its evidence into section 2, and update row 4's unit. If the evidence runs out, say what is
    still a guess and go on to row 2: it doesn't block the others.
  - **Row 2 (accessors):** mostly 0x20-0x50 bytes each, so match a run of them per session, not
    one. The unit starts with the static initializer; `Game/fn_8007608C.cpp` shows how a unit
    writes the virtuals after it, and its last lines the `.ctors`/`.dtors` words by hand.
  - **Row 6 (the tail inline):** extend `Game/fn_804306D8.c`, and keep its language.

  Still skip anything in `docs/nonmatching.md`. If the target is stuck, record it there and take the
  next function, then the next row, instead of leaving a gap in a unit.
- **Step 3 (Claim):** name a unit after its first function, as section 6 lists. If the unit already
  exists, extend its range rather than starting a new one. **When the range reaches an
  already-matched unit, merge it in:** move that unit's source into this one, delete its
  `splits.txt` block, its `configure.py` entry and its source file, repoint the docs and tool
  docstrings that cite it (`grep -rn` its path in `docs/` and `tools/`), and require
  `main.dol: OK` as for any match. The rows name the units they absorb.
- **One record type per unit.** The matched units each declare a partial `Ent`, `Obj` or `Actor`.
  When you merge them, fold those into one struct that follows section 4.2. Declare it locally:
  don't add a shared header, whose inline functions would emit linkonce copies into every unit
  that includes it.
- **Names:** keep `fn_XXXXXXXX` and `extern "C"` until row 7. Rename only through
  `config/GVLE69/renames.txt` and `tools/rename.py`, by `docs/core.md` row 20's rules, and then
  compare the strict report (`docs/workflow.md` section 3): these functions have hundreds of
  callers in matched units.

## Recording what you learn

`docs/matching_notes.md` and `docs/nonmatching.md` rules from decomp-next still apply. In addition:

- When matching a function tells you what a record field, kind, list, flag bit or virtual slot does,
  update the tables in `docs/entity.md` section 4, and remove the item from section 7 if it is
  settled.
- Facts about properties and actors go in `docs/characters.md`, about scripts in `docs/story.md`,
  about the AI in `docs/ai.md`.

Keep entries factual and short; mark guesses as guesses.

**`docs/entity.md` is a reference, not a log, and every line you add is a line every future run
pays for.** Write only what is expensive to re-derive from the DOL: field meanings, confirmed file
edges and why, which blocker stops a row, facts about code that is still unmatched. Don't record
what a matched function does (its source says that) or how the work went (git log says that). When a
match makes a passage redundant, delete it. Keep each row's status to one line.

**The notes go in `docs/`, not at the top of the unit.** Cap a source file's header comment at three
lines: what the file holds, and which doc holds the rest (`docs/entity.md row N`). Comments inside
are one-liners: a function symbol, a struct offset that takes thought (`// +0xNN`), a literal's text.
Before the report, reread every comment the run added and cut the ones that repeat a declaration,
say what the code does, or explain why the source is shaped as it is (`docs/matching_notes.md` does).

## Report

Use decomp-next's report. Add one line on what the work taught about entities, if anything, and one
line naming the section 6 row you worked and the next open target. If every row is done, or every
open one is stuck, say that the target order needs a planning session. Then give the commit message
as decomp-next specifies.
