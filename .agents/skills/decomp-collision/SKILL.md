---
name: decomp-collision
description: Run decomp-next aimed at the game's collision queries and cutscene playback in this GameCube decomp (mnroi, GVLE69). It picks the next open target in docs/collision.md's target order (the cast list, reading a hit, overlap tests, ray casts, the portal walk, blasts, sectors and planes, the queries for entities near a point, projectile launch, the cutscene streamer, then the cut file) and byte-matches it, merging the small units matched earlier as it reaches them. Use when asked to run "/decomp-collision" or to decompile collision, ray cast, line-of-sight, overlap, sector query, explosion, cutscene, simCutPlayer or FMV code.
---

# decomp-collision: decomp-next, aimed at collision and cutscenes

This is a wrapper. Read `.agents/skills/decomp-next/SKILL.md` and follow it exactly: its
preconditions, loop, rules, notes and report all apply. Only the steps below change.

## Changes to decomp-next

- **Before step 1, read `docs/collision.md` section 5 (Target Order) only**: the table and the row
  you land on. That is enough to pick a target. Read the other sections *on demand*, once you know
  what you are working on: section 1 for the entry points, section 2 for the file map and its
  `.rodata`, `.sdata` and `.bss`, section 3 for the ray mask, the records and the globals, section 4
  for the notes. The bodies and the main world are in `docs/physics.md` section 3, the entity, world
  and sector records in `docs/entity.md` section 4, and the `.cut` format in the docstring of
  `tools/cuttool.py`; read the part you need. Don't read any of these files end to end.
- **Step 1 (Choose):** if the user named a function or unit, work that one. Otherwise take the
  first row of `docs/collision.md` section 5 that is not done (check `configure.py`), and in it the
  next function after the unit's current `.text` end, so that the unit grows as one contiguous range
  from its file's first function. This replaces decomp-next's "next to an already-matched unit"
  rule. The region is four source files, so the rows have these shapes:
  - **Rows 2 to 10 grow one unit**, `Game/fn_80048518.cpp`. Row 10 ends it: the static initializer,
    `_GLOBAL_.I` and `_GLOBAL_.D`, and the claims on `.ctors`, `.dtors`, `.data`, `.sdata`, `.bss`
    and the `.rodata` tail that section 2 gives.
  - **Rows 11 and 12 are one file each**, and one unit each. Row 11's has no static initializer.
  - **Rows 13 to 15 grow one unit**, `Game/fn_800520CC.cpp`.
  - **Rows 4 and 15 reach an already-matched unit.** Merging it is a step of its own (step 3 below);
    when the next function is the start of such a unit, merge it rather than rematch it.

  Still skip anything in `docs/nonmatching.md`. If the target is stuck, record it there and take the
  first row of the next file, instead of leaving a gap in a unit. The two likeliest to stick are row
  7's `fn_8004BF80` and row 10's `fn_8004EA94`, each over 0x1200 bytes; the next file is row 11.
- **Step 3 (Claim):** name a unit after its first function, as section 5 lists. If the unit already
  exists, extend its range rather than starting a new one. **When the range reaches an
  already-matched unit, merge it in:**
  - Move that unit's source into this one, delete its `splits.txt` block, its `configure.py` entry
    and its source file.
  - Its pools then come from this unit's own `.rodata`, so drop its `extern_pool`.
  - Repoint the docs and tool docstrings that cite it (`grep -rn` its path in `docs/` and `tools/`).
  - Require `main.dol: OK`, as for any match.

  `.rodata`: three of the files open with header data that no code reads, and three end with the
  pools of tail inlines that other matched units read through `extern_pool`. Write both in place, as
  `Game/fn_8005AD18.cpp` does.
- **Havok stays outside.** Its functions, and most of the tail inlines these files call, are
  unmatched. Declare what you call; don't stop to match it.
- **One record type per unit.** Follow `docs/collision.md` section 3 for the hit and the query, and
  `docs/entity.md` section 4 for the entity and the sector. Declare the structs locally: don't add a
  shared header, whose inline functions would emit linkonce copies into every unit that includes it.
- **Names:** keep `fn_XXXXXXXX` and `extern "C"` until row 16, except in `Game/Sim/simCutPlayer.cpp`,
  where a name the DOL gives is used from the start. Rename only through
  `config/GVLE69/renames.txt` and `tools/rename.py`, by `docs/core.md` row 20's rules, and then
  compare the strict report (`docs/workflow.md` section 3): the queries have callers in many matched
  units.

## Recording what you learn

`docs/matching_notes.md` and `docs/nonmatching.md` rules from decomp-next still apply. In addition:

- Facts about these four files, their records, globals and edges go in `docs/collision.md`. When a
  match confirms something marked there as a guess, drop the mark; when it proves it wrong, fix it.
  When it settles a question in section 6, remove the question.
- Facts about the entity, world and sector records go in `docs/entity.md`, about bodies and the
  Havok worlds in `docs/physics.md`, and about the `.cut` format in the docstring of
  `tools/cuttool.py`.

Keep entries factual and short; mark guesses as guesses.

**`docs/collision.md` is a reference, not a log, and every line you add is a line every future run
pays for.** Write only what is expensive to re-derive from the DOL: field meanings, confirmed file
edges and why, which blocker stops a row, facts about code that is still unmatched. Don't record
what a matched function does (its source says that) or how the work went (git log says that). When a
match makes a passage redundant, delete it. Keep each row's status to one line.

**The notes go in `docs/`, not at the top of the unit.** Cap a source file's header comment at three
lines: what the file holds, and which doc holds the rest (`docs/collision.md row N`). A merged
unit's old header goes; don't stack them. Comments inside are one-liners: a function symbol, a
struct offset that takes thought (`// +0xNN`), a literal's text. Before the report, reread every
comment the run added and cut the ones that repeat a declaration, say what the code does, or explain
why the source is shaped as it is (`docs/matching_notes.md` does).

## Report

Use decomp-next's report. Add one line on what the work taught about the collision or cutscene code,
if anything, and one line naming the section 5 row you worked and the next open target. If every row
is done, or every open one is stuck, say that the target order needs a planning session. Then give
the commit message as decomp-next specifies.
