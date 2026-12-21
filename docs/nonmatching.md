# Confirmed Non-Matches

Functions claimed as `NonMatching`, with what has already been tried. Don't re-guess these. When a unit flips to `Matching`, delete its entry and move any general lesson to [`matching_notes.md`](matching_notes.md).

No registered unit is `NonMatching`. One compiler behaviour used to park whole files, then the functions that stop a unit:

## The C++ function-end branch pair

`cc1plus` ends a C++ function with two unreachable branches to the epilogue (`b .L5` / `b .L4` / `.L5:` /
`.L4:`) unless an earlier function in the same translation unit set `current_function_return_value`. A
constructor sets it, and so does a top-level `return` of a parameter, local, global or `this`, even
inside an unused inline function. Only a `case`/`default` or a user label clears it. No option changes it.

**Fix:** put `inline int sn_return_decl(int a) { return a; }` ahead of the unit's first function when the
original's flag was already set there (`Game/fn_80087040.cpp`, `Game/handlers/characterselect.cpp` and
`Game/fn_8002623C.cpp` do). [`prodg.md`](prodg.md#the-function-end-branch-pair) has the code, the evidence
and the ordering rules, and `python3 tools/pair_map.py <address>` says which state a function was in. There
is no build-side workaround: the build used to have a per-unit `strip_fn_end_pair` that deleted the pair from
the assembly, and it was removed because it can't model a file where a `switch` brings the pair back.

## Unclaimed functions

- **`fn_8023E090`** (RealCore system file, [`core.md`](core.md) row 23) stops `RealCore/fn_8023D994.c` at 0x8023E090. It stores the CPU clock (0x800000FC) to `.data` 0x804D7C3C, copies `"Gekko PowerPC"` (`.rodata` 0x804A3650) to 0x804D7C40, and returns the clock. Best shape: `unsigned int clock = ((LowMem *)0x80000000)->cpuClock; info.clock = clock; strcpy(info.name, "Gekko PowerPC"); return clock;`, with `CpuInfo { unsigned int clock; char name[0x10]; }`. Registers and stores match; the scheduler issues the clock `lwz` after the second and third string words where the DOL has it right after the `lhz`. Tried without effect: every order of the read, the store and the copy, through a `CpuInfo *`, a `char *` or `&info + 4`; `int` clock; `memcpy`; a `volatile` struct, field or destination; strict-aliasing on and off; cc1plus. A `volatile unsigned int *` read gets the order but folds the address into `ori r9, r9, 0xfc`. Layout: the string sits 4 bytes past `fn_8023D994`'s pool, and a dead `if (0) strcpy(info.name, "");` placed before it reproduces that (a guess at the original). `fn_8023E0D8`, next, matches with the second loop written `for (...) { if (!tbl[i]) { tbl[i] = fn; break; } }`. **Update (2026-12-20):** `-dS -dR` dumps (ngccc passes `-d` letters; dumps land in the cwd) show sched1 already puts the clock load early. sched2 then ranks the clock `lwz` below the string `lwz`s at cycle 4, so it's a sched2 priority or tie-break difference (registers and insns are identical). A plain `*(unsigned int *)0x800000FC` read (non-struct MEM) gets the DOL order but `lis`/`ori` addressing. No `-O`/`-mcpu`/`-fno-schedule-insns*` flag reproduces it. A decomp-permuter run from the best shape (2026-12-20, about 5.5 hours, sharing 10 workers with two other jobs) found nothing better than its starting score.
- **`fn_8023EF88`** (RealCore heap allocator, [`core.md`](core.md) row 23, 92.8%) splits the heap file between `RealCore/fn_8023EF70.cpp` and `RealCore/fn_8023F2B0.cpp`. The best shape matches the control flow, the frame (a local `Block save` whose `next`/`prev` are assigned one by one gives the 0x68 frame and the stack copy), the `switch` (`case 0: default:` first) and `need >= 8 ? need : 8`. It writes every `flags & 0x100` out with no variable, so each extended block recomputes it and loop hoists it into `r18`/`cr4`. Left: register numbers (the DOL ranks `p` `r22` over `&pad` `r21`, size `r20`, align `r19`; the best shape gives `p` `r19`), and the DOL copies the new header (`addi r31, r22, -16` / `mr r29, r31`) and passes `r29` to the last `fn_8023F358` while loading `prev`/`next` through `r31`. Tried without effect on that copy: `hdr = blk` both ways, `hdr` at function or loop scope, `(Block *)(p - 0x10)` as the argument (88%). A `high` variable for `flags & 0x100`, inside or before the loop, costs a register (`stmw r15`).
