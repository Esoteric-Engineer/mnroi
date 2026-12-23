---
name: decomp-physics
description: Run decomp-next aimed at the game's physics code in this GameCube decomp (mnroi, GVLE69). It picks the next open target in docs/physics.md's target order (the event handlers, the turning helpers, constraints, the Havok worlds, the controller's character object, the entity's physics part, components and hit regions, collision shapes, the body queue, ragdolls, then the per-frame entity passes) and byte-matches it, merging the small units matched earlier as it reaches them. Use when asked to run "/decomp-physics" or to decompile physics, Havok glue, rigid body, collision, hit region, constraint or ragdoll code.
---

# decomp-physics: decomp-next, aimed at the physics code

This is a wrapper. Read `.agents/skills/decomp-next/SKILL.md` and follow it exactly: its
preconditions, loop, rules, notes and report all apply. Only the steps below change.

## Changes to decomp-next

- **Before step 1, read `docs/physics.md` section 5 (Target Order) only**: the table and the row
  you land on. That is enough to pick a target. Read the other sections *on demand*, once you know
  what you are working on: section 1 for the entry points, section 2 for the file map and its
  `.rodata`, `.sdata` and `.bss`, section 3 for the records and globals, section 4 for the notes.
  The entity record is in `docs/entity.md` section 4.2 and the controller's in `docs/controller.md`
  section 4; read the table you need. Don't read any of these files end to end.
- **Step 1 (Choose):** if the user named a function or unit, work that one. Otherwise take the
  first row of `docs/physics.md` section 5 that is not done (check `configure.py`), and in it the
  next function after the unit's current `.text` end, so that the unit grows as one contiguous range
  from its file's first function. This replaces decomp-next's "next to an already-matched unit"
  rule. The region is six source files, so the rows have these shapes:
  - **Rows 2, 3, 13 and 14 are one file each**, and one unit each.
  - **Rows 4 and 5 grow one unit**, `Game/fn_8005AD18.cpp`. Row 5 is mostly small accessors that
    repeat one shape: match one, then take the rest in batches.
  - **Rows 6 to 12 grow one unit**, `Game/fn_80061678.cpp`, across the largest file. Row 12 ends it:
    the static initializer, the inline virtuals after it, `_GLOBAL_.I`, and the claims on `.ctors`,
    `.sdata`, `.bss` and the `.rodata` tail that section 2 gives. Row 13 ends its file the same way.
  - **Rows 2 and 8 reach an already-matched unit.** Merging it is a step of its own (step 3 below);
    when the next function is the start of such a unit, merge it rather than rematch it.

  Still skip anything in `docs/nonmatching.md`. If the target is stuck, record it there and take the
  first row of the next file, instead of leaving a gap in a unit.
- **Step 3 (Claim):** name a unit after its first function, as section 5 lists. If the unit already
  exists, extend its range rather than starting a new one. **When the range reaches an
  already-matched unit, merge it in:**
  - Move that unit's source into this one, delete its `splits.txt` block, its `configure.py` entry
    and its source file.
  - Its pools then come from this unit's own `.rodata`, so drop its `extern_pool`.
  - Repoint the docs and tool docstrings that cite it (`grep -rn` its path in `docs/` and `tools/`).
  - Require `main.dol: OK`, as for any match.

  `.rodata`: most of the files open or end with header data that no code reads. Write it as
  `Game/fn_800D93CC.cpp` does.
- **Havok stays outside.** Its functions, and most of the tail inlines these files call, are
  unmatched. Declare what you call; don't stop to match it.
- **One record type per unit.** Follow `docs/physics.md` section 3 and `docs/entity.md` section 4.2
  for the entity's fields and the components. Declare the structs locally: don't add a shared
  header, whose inline functions would emit linkonce copies into every unit that includes it.
- **Names:** keep `fn_XXXXXXXX` and `extern "C"` until row 15. Rename only through
  `config/GVLE69/renames.txt` and `tools/rename.py`, by `docs/core.md` row 20's rules, and then
  compare the strict report (`docs/workflow.md` section 3): the physics helpers have callers in many
  matched units.

## Recording what you learn

`docs/matching_notes.md` and `docs/nonmatching.md` rules from decomp-next still apply. In addition:

- Facts about the physics files, their records, globals and edges go in `docs/physics.md`. When a
  match confirms something marked there as a guess, drop the mark; when it proves it wrong, fix it.
  When it settles a question in section 6, remove the question.
- Facts about the rest of the entity record go in `docs/entity.md`, about the controller in
  `docs/controller.md` section 4, and about what a move or a character does in play in
  `docs/characters.md`.

Keep entries factual and short; mark guesses as guesses.

**`docs/physics.md` is a reference, not a log, and every line you add is a line every future run
pays for.** Write only what is expensive to re-derive from the DOL: field meanings, confirmed file
edges and why, which blocker stops a row, facts about code that is still unmatched. Don't record
what a matched function does (its source says that) or how the work went (git log says that). When a
match makes a passage redundant, delete it. Keep each row's status to one line.

**The notes go in `docs/`, not at the top of the unit.** Cap a source file's header comment at three
lines: what the file holds, and which doc holds the rest (`docs/physics.md row N`). A merged unit's
old header goes; don't stack them. Comments inside are one-liners: a function symbol, a struct
offset that takes thought (`// +0xNN`), a literal's text. Before the report, reread every comment
the run added and cut the ones that repeat a declaration, say what the code does, or explain why the
source is shaped as it is (`docs/matching_notes.md` does).

## Report

Use decomp-next's report. Add one line on what the work taught about the physics code, if anything,
and one line naming the section 5 row you worked and the next open target. If every row is done, or
every open one is stuck, say that the target order needs a planning session. Then give the commit
message as decomp-next specifies.
