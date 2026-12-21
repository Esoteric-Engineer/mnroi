# Core Layer Map

Where the engine's shared layer is (the memory manager, the file layer and `CLASH.BIG`, pad input, the system monitor, the containers, `stdVar`, the geometry helpers, and the shared classes' inline functions in the tail of `.text`), how it is laid out, and the order to decompile it in (section 6).

See also:
- The per-function loop: [`workflow.md`](workflow.md).
- Linkonce functions, `extern_pool` and why the tail is ordered as it is: [`prodg.md`](prodg.md#inline-functions-and-the-tail-of-text).
- The `.BIG`/`.BH` archive layout: the docstrings of `tools/bigtool.py` and `tools/nbig.py`.
- The tuning code between the Std files (`Misc/defaults.ndb`, the NVB registry): [`characters.md`](characters.md) section 4.

**This is a reference, not a narrative: read the section you need.** `configure.py` is the authority on which units are matched, and a matched function's source is the authority on what it does; this file records what the source can't say. **Names:** the `Std/` source paths and the allocator tags (`Game:KVList`, `MC:VM`...) are the DOL's; the stdio names (`fopen`, `fread`) and the class names below are this project's guesses. Row 20 renames symbols (section 6 has the rules); a symbol not in `config/GVLE69/renames.txt` keeps its `fn_` name.

---

## 1. Entry Points

- **Startup.** `fn_8002F070` calls the memory manager's init `Mem_Init`, the file layer's init `stdFile_Init` and the `stdVar` init `fn_801B8530`. `stdFile_Init` allocates the open-file table (section 4.1), fills the search folders (`stdFile_InitFolders`, section 4.2) and mounts `CLASH.BIG` (`stdFile_MountBig`).
- **Allocation.** `__builtin_new` (295 calling functions), `__builtin_delete` (158), `__builtin_vec_new`, `__builtin_vec_delete`, and the tagged allocator (section 4.3). `__builtin_new` and `__builtin_vec_new` also run the memory init lazily.
- **Files.** `stdFile_Open(path, mode)` opens, `stdFile_Close(handle)` closes (32 calling functions), `stdFile_Read(ptr, size, count, handle)` reads (46). Callers include the tuning init `fn_801B26DC` and the model loaders.
- **Pad.** `Pad_Init` (`PADInit`, `SISetSamplingRate`) is called from the video and GX init `fn_80219900`.
- **System monitor.** `fn_801AD6F0` registers `fn_801AD768` as its `CTask` callback (section 4.7), which polls the reset button (`fn_801AEAE8`) and the drive (`fn_801AD7BC`). `fn_801AEBFC` polls the reset button alone, for the memory-card manager (0x8011F270).

---

## 2. File Map

All of it is `-O0` game code except RealCore (0x8023D994-0x8024538C) and its glue (0x804114EC-0x8041408C), both `-O2`. A `.ctors` entry (`_GLOBAL_.I`) ends a file that has static constructors; edges marked "identify" are not settled yet (section 6 says which row settles each).

| Range | Contents | Row |
|---|---|---|
| 0x801A6390-0x801A7BF8 | Not core: graphics. Two `.ctors` files ending at 0x801A6904 and 0x801A6C40, then the `Graphics:Terrain` segment classes (vtables 0x804F67A0, 0x804F67B8, `__7Segment`). They call the model code before them and the render code at 0x8021xxxx-0x8023xxxx | |
| 0x801A7BF8-0x801A9974 | **File layer**. Start: the empty stubs `fn_801A7BF8` (startup calls it after the file layer's empty `fn_801A9564`) and `fn_801A7C14` (a per-frame hook), like the layer's other stubs `fn_801A9334`, `fn_801A953C`, `fn_801A9564`; the graphics file ends with the `Segment` destructor. `.rodata` 0x8049D6C4-0x8049D8C4 (`"bf:"` to `"."`); the `Memcard:*` header strings before it close the graphics file's. End: `fn_801A9748` (`DVDReadDir`); the card file's `"MemUnit:Buffer"` starts 0x8049D8C8, six bytes past `"."`, a section edge. Holds the stdio-style layer (section 4.1), the search folders (4.2), the `CLASH.BIG` mount and `stdFile:Find` over `DVDOpenDir`. The allocation line numbers run 475 to 2227 in `.text` order, then 87 in `fn_801A9584`: the three `stdFile:Find` functions are probably another source file included at the end (a guess) | 3 |
| 0x801A9974-0x801AA1E8 | **Memory-card device** (section 4.5). `.rodata` 0x8049D8C8-0x8049D8F0: `"MemUnit:Buffer"`, then the pools of the tail inlines `fn_80466694` (0x8049D8D8) and `fn_80466764` (0x8049D8E0, 512.0f), which round a size up to a sector. Ends at `_GLOBAL_.I` 0x801AA1AC | 4 |
| 0x801AA1E8-0x801ABA18 | **Pad manager**: init, read, reset, rumble (`PADControlMotor`), stick math (`__ieee754_sqrtf`). `.rodata` 0x8049D8F0-0x8049D960, ending with the button-bit table 0x8049D950 | 12 |
| 0x801ABA18-0x801AD588 | **Memory manager** (section 4.3). Starts at `fn_801ABA18`, the empty callback the init passes to `VMSetLogStatsCallback` and its only reference. `.rodata` 0x8049D960-0x8049DAF0, ending with `"new[]"`; the rest of the file reads none | 2 |
| 0x801AD588-0x801AF394 | **System monitor** (`CSysMon`, `Game/fn_801AD588.cpp`). `.rodata` 0x8049DAF0-0x8049E308: first 0x148 bytes of strings no code reads (`"cMoviePlayer:Instance"`, `"Memcard:Thread"`, font names; inline functions' tags, a guess), then the localized drive messages that `.data` 0x804D39AC (`[4 languages][6]`) points to, then the pools; 0x8049E304 is padding before the time file's 8-aligned pool. The memory manager's `.data` 0x804D398C (0x20) sits just before. `_GLOBAL_.I` 0x801AF358 | 13 |
| 0x801AF394-0x801AFEC0 | **Frame clock** `lbl_80593BE8` (section 4.8). One file: it starts after the system monitor's `_GLOBAL_.I` and ends with its own at 0x801AFE84, which runs the constructor `fn_801AF394`; no function-end pairs, since the constructor sets the flag. `.rodata` 0x8049E308-0x8049E3AC: its pools to 0x8049E350, then `Math_IntToFloat`'s pool copy and five `"Memcard:*"` tags that no code reads (left unclaimed: an 8-aligned 0xA4 section, which ngcas would pad to 0xA8) | 14 |
| 0x801AFEC0-0x801B0B40 | **File back end**, its own file: the open-file record's methods. No `.rodata`. Start: the time file's `_GLOBAL_.I` `fn_801AFE84` ends the file before. End: `Std/BufferAllocator.cpp` asserts at line 140 in its third function `fn_801B0C90`, which leaves no room for these 0xC80 bytes ahead of it; the back end reaches the allocator only through the `.sdata` pointer `lbl_8066C6B8` (set by `fn_801AFEC0`) with virtual calls | 5 |
| 0x801B0B40-0x801B104C | **`Std/BufferAllocator.cpp`** (the default allocation path in `fn_801B0C90`). `.rodata` 0x8049E3AC-0x8049E3F4. The object is `lbl_80593C58` (`.bss`, 0x18), which the file layer's init hands to the back end | 5 |
| 0x801B104C-0x801B2620 | **`Std/stdBigHashedVFS.cpp`** (assert paths in `fn_801B1270` and `fn_801B1D74`). `.rodata` 0x8049E3F4-0x8049E4DC, from its own `"bf:"` (the constructor's, emitted first) to `"Decompession Buffer"` | 6 |
| 0x801B2620-0x801B26DC | **`stdBitmap`** (`.rodata` 0x8049E4DC, the registry name; the DOL gives no path). Its class table `lbl_80593C70` (`.bss`, 32 slots, count `lbl_8066C6CC`) is filled by the tuning init `Game/fn_801B26DC.cpp`, which follows | 7 |
| 0x801B26DC-0x801B50BC | Tuning ([`characters.md`](characters.md) section 4), then two C files. **Path-string helpers** 0x801B3E6C-0x801B4284 are called game-wide and by neither neighbour; their only `.rodata` is the `"."` at 0x8049E55C, between the NVB loader's strings and the registry's tag, so they are taken as their own file. **`Game:Hashtables` registry** 0x801B4284-0x801B50BC, `.rodata` 0x8049E560-0x8049E620 (tag, two unread dump formats, the bucket-count primes) | 16 |
| 0x801B50BC-0x801B5BA8 | **`KVList` and `KSList`** (`Game:KVList` `fn_801B5400`, `Game:KSList` `fn_801B59F0`). `.rodata` 0x8049E620-0x8049E660. Starts at the `KVList` constructor: 0x801B4F40-0x801B50BC are registry C (`register` parameters, called only from the registry at 0x801B4764-0x801B4D7C) | 8 |
| 0x801B5BA8-0x801B6AF0 | **`Game:List`** (`List_SetCapacity`), a growable pointer array. `.rodata` 0x8049E660-0x8049E680 | 9 |
| 0x801B6AF0-0x801B6D8C | **Small-object allocator wrapper** over the tail's SOA class (0x80467494-0x8046859C, `Game/fn_80467494.cpp`), built only by the APT glue (0x8011D244-0x8011EDE0) from one of the two 13-bin tables `lbl_8049E680` and `lbl_8049E71C` (`{u32 size; u16 ?, count, ?}`). `.rodata` 0x8049E680-0x8049E8FC: the tables, then unread SOA stats formats, `"[CPUSPAM]"`, a 1.0f, and the recurring font-name header block (`"UI/eafont0"` to `"EAS SansCondensed"`), which closes a file's `.rodata`. So `CTask`'s pool at 0x8049E8FC starts the next file. The empty startup stub `fn_801B6D70` is pair-less on either side; it is put at this file's end (a guess) | 15 |
| 0x801B6D8C-0x801B738C | **`CTask`**, `CSysMon`'s base class (section 4.7). `.rodata` from 0x8049E8FC: its pools to 0x8049E920, then `"Utils:Strings"`, `"rb"` and floats to 0x8049E97C that no code reads | 15 |
| 0x801B738C-0x801B7A48 | **String helpers and the string hash table**: in-place lowercase `Str_ToLower` and the seeded djb2 hash `Str_Hash` (both called game-wide), then a table that only `stdVar` uses. No `.rodata`. The edge with `stdVar` is a guess from the code: before it, free functions over a table parameter; from it, `stdVar`'s singleton and methods, the first code to touch file data. `.rodata`, the pair map and the language (C++ on both sides) do not separate them | 10 |
| 0x801B7A48-0x801B8E78 | **`stdVar`**, a singleton of named int, float and string variables read from INI-style text (`[section]`, `key = value`, `//` comments, `"` quoting; keys become `PREFIX/SECTION/KEY`, uppercased). Init `fn_801B8530` loads a file under the tag `"Game:stdVar"`. `.rodata` 0x8049E97C-0x8049E9A8; the floats before it, to 0x8049E8FC, are row 15's (read from 0x801B7018-0x801B7308) | 10 |
| 0x801B8E78-0x801BA090 | **View frustum**, called from the renderer (0x8039xxxx-0x803Bxxxx). `.rodata` 0x8049E9A8-0x8049E9B8, its last two zero words unread | 11 |
| 0x801BA090-0x801BC9DC | **Geometry tests** on `Vector`, called from game code (0x8004xxxx, 0x8014xxxx); `_GLOBAL_.I` 0x801BC9A0. Starts a file: `fn_801BA090` opens a pair-carrying run right after `fn_801B9D78`, a pair-less function with no branches (so no `case` or label cleared the flag). `.rodata` 0x8049E9B8-0x8049EA68: its pool holds a double, so it starts 8-aligned, one word before the first literal. The unread words 0x8049EA68-0x8049EA8F are this file's or the trajectory file's, whose pool starts at 0x8049EA94 | 11 |
| 0x801BC9DC-0x801BEE2C | **Math**, C++ files whose `.rodata` stays with dtk (`extern_pool`). Edges from the pools: each file's pools are closed by words no code reads (its linkonce copies) or by the font-name header block: trajectory solves 0x801BC9DC (pool 0x8049EA94), quaternions 0x801BCE6C (0x8049EAC0), Euler and rotate 0x801BD38C (0x8049EAE8), vector packing 0x801BD7B4 (0x8049EB14), degree trig 0x801BD9C4-0x801BEA34 (0x8049EB30; runs of pool words with no code also sit between its functions). The last file starts at 0x801BEA34, where the function-end pairs start, and ends with `_GLOBAL_.I` 0x801BEDE8 and the font block before 0x8049ED7C. The pow helper, the angle stepper `fn_801BE840` and the vector helpers `fn_801BE948`/`fn_801BE9C8` read no pool, so their file is a guess (the trig one) | 17 |
| 0x8023D994-0x8023EBA4 | **RealCore system**: init `fn_8023D994` (a periodic alarm; the frame clock calls it), exit functions, threads, mutex wrappers, mutex-guarded linked lists, a 16-entry timer table, sync objects (a one-message queue). `.rodata` 0x804A3638-0x804A3660 (its pool, `"Gekko PowerPC"`), `.data` 0x804D7C3C-0x804D7D90, `.bss` 0x8062C2A0-0x8062D7C0. One file (a guess): `fn_8023D994` and `fn_8023EA8C` share `.sdata` 0x8066C884, and `fn_8023DAE0`'s `.data` comes after `fn_8023EA94`'s. The end is a guess: the sync objects from 0x8023EAF0 read no data | 23 |
| 0x8023EBA4-0x8023EF70 | **RealCore print channels**: `.data` 0x804D7D90-0x804D80F0 (tables pointing to the `"print_ch_*"` strings), `.rodata` 0x804A3660-0x804A3774; ends with `fn_8023EF44` (`OSReport` of `"%s"`). C++: its initializers' strings run in source order, which cc1 reverses | 23 |
| 0x8023EF70-0x80240214 | **RealCore heap** (`.bss` 0x8062D7C0), the one the memory manager sits on, and its dump (`"FIRST BLOCK"`, a CRC column through `fn_802456C8`). `.rodata` 0x804A3774-0x804A38C4, closed by the unread `"bad_alloc"`; `.sdata` 0x8066C8A4-0x8066C8B0 (pointers to `"SPACE"` and `"No name"`) | 23 |
| 0x80240214-0x802407A8 | **In-memory BIG reader** (header kinds: `tools/bigtool.py`); called by `stdBigHashedVFS` and game code. It reads no data, so whether it is its own file (taken here), the heap's end or `filesys.cpp`'s start is a guess | 23 |
| 0x802407A8-0x8024337C | **`filesys.cpp`** (assert path 0x804A38D0). Starts with the file-system base constructor `fn_802407A8` (vtable `.data` 0x804F6888, row 18). `.rodata` 0x804A38C4-0x804A3B30: `"File System"`, the path, `"dvd:"`, `"hd:"`, the request classes' vtables 0x804A3928-0x804A3AA8, `"null:"` and the null device's vtable 0x804A3AB0. Ends with the static initializer `fn_802428E0` (the null device, `.bss` 0x8062D8C0, 0x14 bytes), the inline virtuals 0x80242954-0x80243318 that its vtables name, and `_GLOBAL_.I`/`.D` 0x80243324/0x80243350. `.sbss` 0x8066F5E4 is the file system's instance, `.sdata` 0x8066C8B0-0x8066C8BC the block its init allocated and the init flag | 23 |
| 0x8024337C-0x802434A0 | **File-system config**: get and set of the 0x38-byte config `.data` 0x804D80F0 (the file layer's init calls both), a static object `.bss` 0x8062D8D4 (0xC), `_GLOBAL_.I` 0x80243474 and no `.D` | 23 |
| 0x802434A0-0x80244258 | **`hlafile.cpp`** (assert path 0x804A3B40), async files. `.rodata` 0x804A3B30-0x804A3B88 (`"ASYNCFILE BUF"`, the path, `"ASYNCFILE"`), `.bss` 0x8062D8E0, `.sdata` 0x8066C8BC, `.sbss` 0x8066F5E8-0x8066F5F8; `_GLOBAL_.I` 0x8024422C | 23 |
| 0x80244258-0x802445C8 | **`hlsfile.cpp`**: sync wrappers over the file system, called by the file layer, its back end, the VFS and Apt. Its `.rodata` 0x804A3B88-0x804A3BD8 (the path, `"BigFile Header (%s)"`) is read by no code: an uncalled inline's | 23 |
| 0x802445C8-0x80245058 | **DVD device** (`"dvd:"`): `.rodata` 0x804A3BD8-0x804A3C78 (`"DVD File Handles"`, vtable 0x804A3BF8), `.bss` 0x8062D900-0x80635A40; `_GLOBAL_.I`/`.D` 0x80245000/0x8024502C | 23 |
| 0x80245058-0x8024538C | **Host device** (`"hd:"`) over SN's host-I/O stubs 0x8016AAD0-0x8016AB00: `.rodata` 0x804A3C78-0x804A3D00 (vtable 0x804A3C80), `.bss` 0x80635A40 (0x14); `_GLOBAL_.I`/`.D` 0x80245334/0x80245360. RealCore's last file: `.sdata` 0x8066C8C0 (`{&DVD device, &host device}`, the mount's device list) follows `hlafile.cpp`'s `.sdata`, so a file after it was built with small data, not `-G0` | 23 |
| 0x8024538C-0x80245B74 | **C helpers** (`RealCore/fn_8024538C.c`): copy, fill, CRC-16 (`.data` table 0x804D8128), the reader for the localization files `loc/*.loc` (`LOCH`, `LOCI`, `LOCL`; called only by game code at 0x8012E560-0x8012E724), zero fill and overlap-safe copy. RealCore calls all but the reader. Whether they are one file, and RealCore's, is a guess: they read no small data, and every middleware flag set gives the same code. The CSIS block is proven from 0x80245B74 ([`prodg.md`](prodg.md), "Middleware") | 25 |
| 0x804114EC-0x8041408C | **RealCore glue**, C (no `.ctors`, `.data` or vtable calls), linked after the SDK: its data follows the SDK's (`.bss` 0x80669118-0x8066A12C, `.sdata` 0x8066CF04, `.sbss` 0x8066FB24, `.rodata` 0x804BF460-0x804BF48C). Four files; no data separates them, so the edges are guesses from the callers: 0x804114EC debug output (the heap dump calls its address check `fn_804116D0`); 0x8041173C forwarding calls from audio in the `-G0` block; 0x80411B7C the stream module (handles tagged `'MRTS'`, RealCore mutexes, `.sbss` 0x8066FB24), also called by the video code 0x802CDBF4-0x802CEE90; its end at 0x80413900 is confirmed, since every function up to it takes the stream handle; 0x80413900 audio wrappers over the `-G0` block and with its flags (a bank loader and channel queries; `.bss` 0x8066A118-0x8066A12C, `.rodata` 0x804BF474-0x804BF48C), ended by `fn_8041408C`, which uses `r13` | 24 |
| 0x8041408C-0x80426A2C | Not core: Havok shapes and GX display lists (Havok's `.sbss` 0x8066FB4C; `.rodata` from 0x804BF48C, starting with its `"TtRayCast"` timer tags). The `_GLOBAL_.I` functions 0x80414200, 0x804142F0, 0x80414F74, 0x80416BBC and 0x804261F4 end five C++ files | |
| 0x80426A2C-0x80431788 | **Linkonce tail, start.** Mixed: generic class inlines (`Color` 0x80426EC4, the localization singleton's getter `Loc_Instance` (`Loc:Instance`), five list-wrapper classes 0x80428314-0x80428F74 (section 4.4), `Vector` 0x80428F74, the vector and matrix operations), and inlines only the HUD or render code calls (section 5) | 1, 9, 19 |
| 0x80465F68-0x80468888 | **Std inline functions** in the linkonce tail, one run per first-emitting file in the rows above, from `fn_8046655C` (the file layer) to `fn_804687D8` (geometry). Before 0x8046655C every caller is the model, graphics or render code (0x8019F02C-0x801A7BF8, 0x8022xxxx, 0x803Bxxxx-0x803Dxxxx), so those are out of scope. 0x80466A44-0x80466BA0 and `fn_80467380` are the RealCore file system base's default virtuals (vtable 0x804F6888), and they keep the function-end pair | 18 |

Out of scope: the model code 0x8019F02C-0x801A6390 and the graphics files above; the render inlines 0x8046DCD4 on and 0x8047EED8-0x804825A0; the memory-card manager and APT glue 0x8011EDE0-0x8012D9F0 (including the getter `fn_80122228`); the gameplay inlines 0x80460334-0x80465C9C; middleware other than RealCore and its helpers (rows 22-25).

---

## 3. Layers

1. **Dolphin SDK** (matched): `DVD`, `CARD`, `PAD`, `SI`, `OS`, `VM`, `GX`.
2. **Middleware** (`-O2`; RealCore is rows 22-24): RealCore's heap and file system (section 2), which the memory manager and the file layer sit on ([`baseline.md`](baseline.md#memory-map) has which library each range is).
3. **Std** (this map): memory, files, pad, system monitor, containers, strings, `stdVar`, geometry.
4. **Shared classes** in the linkonce tail: `Vector`, `Color`, the matrix operations, the list wrappers.
5. Everything else calls down into 3 and 4.

---

## 4. Data

### 4.1 Open-file table (`lbl_8066F4EC`)

`Game/fn_801A7BF8.cpp`. An `.sbss` pointer to 12 records of 0x158 bytes (`new[]` with a cookie, constructor `fn_801AFEE8`). A handle is a record's index + 1, and 0 is failure. The back end `Game/fn_801AFEC0.cpp` declares the whole record; what the file layer reads:

| Offset | What |
|---|---|
| +0x00 | `int *` to the open flag +0x118; the slot is free when `*f0 == 0` |
| +0x04, +0x08 | `int *`, both to the device handle +0x14 that the RealCore calls take (`fn_80244538`, `fn_802444A8`); the formatted write `stdFile_Printf` writes only when `*f8 != 0` |
| +0x0C | `char *` to the path +0x18, with the root prefix (`stdFile_GetRoot`) stripped |
| +0x10 | `unsigned *` to the file size +0x128 |
| +0x12C | read position; the end test compares it with +0x128 |

The calls callers need: open `stdFile_Open(path, mode)`, open through the search folders `stdFile_OpenByType(name, mode, type)` (23 calling functions), close `stdFile_Close(handle)`, read `stdFile_Read(ptr, size, count, handle)`, line read `stdFile_Gets(buf, n, handle)`, formatted write `stdFile_Printf(handle, fmt, ...)`, exists `stdFile_Exists(path)`. The mode string sets 0x11 for `r` and 0x6 for `w` (`fn_801A7CD8`).

### 4.2 Search folders (`lbl_805864B0`)

35 entries of `{ int count; char *paths[64]; }` (0x104 bytes), indexed by file type; `stdFile_InitFolders` lists the folders of each type.

### 4.3 Memory manager

`Game/fn_801ABA18.cpp`. The argument order its callers need (the size comes first, then the tag string such as `"Graphics:Terrain"`):

| Entry | Arguments |
|---|---|
| `Mem_AllocEx` (26 calling functions) | `(size, tag, line, kind, align, ?)`; `line` is the caller's source line; `kind` 1 adds heap flag 0x100 |
| `Mem_Alloc` (48) | `(size, tag, line, kind)`, the above with `align` 0; `operator new` passes `(size, "new", 0, 2)` |
| `Mem_AllocVMAligned`, `Mem_AllocVM` | `(size, tag, line, align)` and `(size, tag, line)`: the VM heap (heap flag 0x400), ARAM the VM library pages in, so the CPU uses it directly (the DOL calls its classes `ARAM_CLASS`); falls back to `Mem_AllocEx` |
| `Mem_Realloc` | realloc: `(p, size, tag, kind)` |
| `Mem_Free` (67), `Mem_FreeVM` | free: `(p)`. Same body; `Mem_FreeVM` is named from its callers, which free VM blocks (a guess) |

The heap flags are RealCore's (`fn_8023EF88`): bits 0-5 the heap id (`lbl_8062D7C0[64]`), 0x100 allocate from the heap's top end, 0x400 align to the heap's own alignment (heap +0x2C, 0x80 for `MC:VM`) when the call gives none. A block's header flags are the allocation's flags; free blocks add 0x4000, 0x1000 marks a name stored after the data, 0x2000 a `"BEND"` word after it, and 0x8000 the heap's two edge blocks. Header magics: `BS` edge, `BF` free, `BM` in use, `BO` just unlinked from the free list. `lbl_8066C8AC` holds the last check failure (1 bad free-list link, 2 edge block without 0x8000, 3 `BEND` overwritten, 4 bad magic).

### 4.4 Vtables

| Vtable | Class | Constructor |
|---|---|---|
| 0x804F67D0 (`_vt.15BufferAllocator`) | BufferAllocator, a `Sink` (base vtable 0x804F5868, all four slots `__pure_virtual`). Slots: `+0x8` alloc(size, attrs), `+0x10` free(p, attrs), `+0x18` add a reference, `+0x20` release, `+0x28` destructor. The alloc attributes are RealCore `Attr` entries `{key, value, next}`: 1 tag, 2 alignment, 3 the alignment offset (`fn_8023F2D4`'s fourth argument), 4 heap flag 0x100 when positive, 5 file, 6 line, 7 a pointer to the caller's flags word (`hlafile.cpp`); key 0 stands for an entry a flag turned off (`flags & 0x400 ? 2 : 0`, a guess) | `fn_801B0B40` |
| 0x804F6808 (`_vt.15stdBigHashedVFS`, the class name a guess) | the VFS, a RealCore file system: base constructor `fn_802407A8(this, prefix)`, base vtable 0x804F6888, base destructor the tail inline `fn_80467100`; vptr at `+0x10`. Slots: `+0x20` open(path, mode, `int *dev`), `+0x28` close(h), `+0x30` read(h, buf, size, dev, devh), `+0x40` seek(h, `s64` off, whence, dev, devh), `+0x48` size(h), `+0x50` disc position(h); the rest are the base's tail inlines. `dev` is the file system that holds the archive | `fn_801B24A0` |
| 0x804F6978 | `KVList`, a `Game:List` of `{char *key, void *value}` nodes (vptr `+0x20`, object 0x24). Slots: `+0x10`-`+0x20` the List's, stubbed to return -1; `+0x28` set(key, value); `+0x30` remove(key) | `fn_801B50BC(this, n, grow)` |
| 0x804F6908 | `KSList` : `KVList`, string values. Adds `+0x38` set(key, string), then setters that format and call it: `+0x40` float, `+0x48` unsigned, `+0x50` int, `+0x58` vector (`"%f %f %f"`), `+0x60` bool (`"1"`/`"0"`). Its destructor is the tail inline `_._5Sub24` (0x80467428) | `fn_801B54E8(this, n, grow)` |
| 0x804F69B8 | `Game:List`, 0x24 bytes: items `+0x0`, growth factor `+0x4`, capacity `+0x8`, count `+0xC`, flags `+0x10` (bit 0 sorted), item callback `+0x14` (`(op, item)`, op 0 added, 1 removed), match `+0x18` (`(item, key)`), compare `+0x1C`, vptr `+0x20`. Slots: `+0x10` add(item), `+0x18` insert(i, item), `+0x20` remove(item) | `List_Init(this, capacity, grow)` |
| 0x804F2DE0-0x804F2E40 | Five callback handles `{Impl *impl; vptr}`, one virtual slot each (the destructor). Placeholder names, shared with the other units that build them: 0x804F2DE0 `HandleD`, 0x804F2DF8 `HandleG`, 0x804F2E10 `Cue`, 0x804F2E28 `HandleA`, 0x804F2E40 `HandleC`; destructors `_._7HandleD` etc. The 0x18-byte impl is built from (owner, a pointer to member `{0, 0xFFFF, fn}`); `+0x0` is a reference count (1 at construction; at 0 the impl deletes itself through the vtable's destructor), `+0x14` the key `(owner % 0x10000) << 16 | word0 % 0x10000`. Impl vtables 0x804F2E58-0x804F2F20: `+0x8` destructor, `+0x10` get (the list key), `+0x18` invoke, which calls the entry `{short delta; short index; fn}` at `+0xC` on `owner + delta` (`+0x8`) with no index check | 0x80428314, then every 0x108 bytes to 0x80428734; `fn_8042883C` is a second `HandleA` constructor |


### 4.5 Memory-card slots (`lbl_80589260`)

`Game/fn_801A9974.cpp`. A 0x40-byte object: two 0x18-byte slots, then 0x10 bytes nothing in the file touches. Its constructor is the tail inline `fn_804665F0`, the slot constructor `fn_80466664`, the slot accessor `fn_80431E9C`. Callers are the save code at 0x8002AC34-0x8002B490.

| Offset | What |
|---|---|
| +0x00 | channel |
| +0x04 | `u16` flags: 1 present (probe), 2 and 4 the mount results -6 and -13, 8 mounted |
| +0x08, +0x0C | memory size and sector size, from `CARDProbeEx` |
| +0x10 | 64-bit serial number |

### 4.6 Pad records (`lbl_805932A0`)

Four 0x19C-byte records, one per channel; game code reads them through the current-pad pointer `lbl_8066C63C`. The frame counter is `lbl_8066C638`, rumble is enabled by `lbl_8066C640`, and `lbl_8066C644`/`lbl_8066C648` are the disconnect and connect callbacks `(u16 chan)`.

| Offset | What |
|---|---|
| +0x00 | connected |
| +0x08 | `u32` frame time the motor runs until, 0 when stopped |
| +0x0C-+0x18 | stick x, y (y negated) over 56; C-stick x, y over 44 |
| +0x1C | 16 key slots of 0x18: value (0-1), press frame, press time, release frame, release time, held time. Keys: 1 A, 2 B, 3 X, 4 Y, 5 Z, 6 and 7 the analog L and R, 8 L, 9 R, 10 Start, 11-14 left, right, up, down |

### 4.7 `CTask`, the system monitor's base (row 15)

Only `CSysMon` (0xA0 bytes, `lbl_80593B48`) derives from it; the name is a guess. Layout of the base, 0x78 bytes:

| Offset | What |
|---|---|
| +0x00 | `u8` flags: 1 registered, 2 set on registering (read by the tail getter `fn_804685D0`); the monitor adds 4 reset pressed, 8 reset requested, 0x10 halted on a drive error |
| +0x04 | text object (0x48), built by `fn_800FE6AC(p, 0xC8)`, destroyed by `fn_800FE7E0(p, 2)`; font `fn_800FE284(3)` at size 26 |
| +0x4C | 0x28-byte line buffer for the text measure and draw |
| +0x74 | the callback, added to the list at `lbl_8062D680` by `fn_8023E850(cb, 0, 0, 0)` (callback, period, delay, argument) and removed by `fn_8023E930(cb)` |

The monitor uses the base's text measure and draw in place of its own font code when `lbl_8066BB0C` and the tail getter `fn_804668A4` are set.

### 4.8 Frame clock (`lbl_80593BE8`)

0x70 bytes, ticked once a frame by `fn_801AF790` from the ms counter `fn_8023EA4C` (the timer `fn_8023D994(1000)` starts). It has two counter blocks of 0x20, *real* at +0x20 and *game* at +0x40, each holding frames, `int` ms, `float` s, `unsigned` delta ms (clamped to 1-1000), `float` delta s, 1 / delta s, a `float` scale and an `int` pause count. The game block accumulates seconds rather than ms, and its scale ramps toward the target. Readers in the tail: `Clock_GetRealMs` +0x24, `Clock_GetRealDelta` +0x30, `Clock_GetGameMs` +0x44, `Clock_GetGameDeltaMs` +0x4C, `fn_8043B3B0` +0x54, `fn_804669A4` +0x38, `fn_80435650` +0x58; `fn_80466828`/`fn_80466850` write +0x3C and `fn_804325CC` writes +0x5C.

| Offset | What |
|---|---|
| +0x00 | started, set by `fn_801AF6C4` |
| +0x04 | frames ticked |
| +0x08 | `int` ms times the scale; `fn_8046697C` sets it |
| +0x0C | the real block's delta before the clamp |
| +0x10 | fixed step in ms, used instead of the measured delta when nonzero |
| +0x14 | `float` scale on the measured delta |
| +0x18 | `s64` last tick |
| +0x60, +0x64 | `float` target game scale and its ramp rate per second (`Clock_SetGameScale(scale, seconds)`) |
| +0x68, +0x6C | flag, `float` fixed delta in seconds that replaces the measured delta in both blocks |

### 4.9 RealCore file system (`lbl_8066F5E4`)

`RealCore/filesys.cpp` declares the records: a 0x9C-byte manager followed by its pools, sized by the config `lbl_804D80F0` (row 33): +0x8 files (0x28 bytes each), +0xC requests (0x48), +0x10 mount names, +0x14 bytes for the names, +0x18 devices (0x3D8, one thread each), +0x1C thread stack size, +0x28 the most bytes one 0x804A3988 read moves per pass, +0x30 1 to make `"dvd:"` the default device, else `"hd:"`; +0x2C the alignment of `hlafile.cpp`'s buffers when the caller's flags have 0x400 (0x80 at start), which the setter `fn_802433D0` also copies to word +4 of the 0xC-byte static object `lbl_8062D8D4` (`{2, 0x80, 0}`, no code reads it by name). An async call returns a request id, `(serial << 8) | device index`. A request's byte +0xD is its priority: the device queue is sorted on it, and the device thread serves only requests at or below the device's limit (+0x3CC, 0xFF at start). The 100 that the file layer and the VFS pass (`fn_80244404(path, 1, 100)`, which hands it to `fn_80241DD0(path, mode, priority, user)`) is that priority. An open's mode picks the access in its low three bits: 1 reads and 6 creates (the file layer's `r` 0x11 and `w` 0x6); the host device opens mode 0 with SN host flags 2, read-write if SN's flags are POSIX's (a guess).

| Record | Fields |
|---|---|
| Request (0x48) | +0x10 the `File *` it works on, +0x20 and +0x28 `s64` arguments, +0x30 the buffer, or a heap copy of the path, +0x38 `s64` bytes moved so far, vptr +0x40 (+0x10 run, +0x18 result, +0x20 cancel). One `.rodata` vtable per kind, set after the base constructor `fn_80240B68`: 0x804A3A48 exists (`fn_80241D54`), 0x804A3A18 open with mode (`fn_80241DD0`), 0x804A39E8 close, 0x804A3928 size, 0x804A39B8 and 0x804A3988 read (offset +0x20, count +0x28), 0x804A3958 write |
| File (0x28) | +0x4 the file that holds the device handle (its +0x8), +0xC its device, +0x10 the file system, +0x18 `s64` size, +0x20 `s64` the device position the reads and writes keep |
| File system (vptr +0x10, base vtable 0x804F6888) | besides the VFS slots (section 4.4): +0x38 write(h, buf, size, dev, devh), +0x70 the largest transfer, 0 for no limit |
| Manager +0x88, +0x8C | the mount search path: `char *names[]` into +0x8C, the `;`-separated list (`fn_802423E8`) split in place. A path with no `x:` prefix goes to the first mount's device if it starts with `/` or `\\`, else to device 0 |

---

## 5. Notes

- **The tail is ordered by the first file that emitted each inline** ([`prodg.md`](prodg.md#inline-functions-and-the-tail-of-text)), so a tail run is not one class. 0x80426A2C-0x80428FE0 has its pools in the first kilobyte of `.rodata` (the HUD files at 0x80003808 on): it holds HUD-only inlines (`fn_80426F94` and `fn_80427214` call `fn_800098CC`) next to `Color`, `Vector` and the list wrappers. Claim a tail function for this map only if its callers are spread across the game or are in the rows above; leave the rest for the branch that owns their callers.
- **Call counts in this file are calling functions, not call sites**, counted once per function. `build/GVLE69/asm/` holds stale copies of split files, so a raw `grep -c` over it double-counts. It also lacks the matched units, so count their callers in `src/` too.

---

## 6. Target Order

Work the rows in order and skip whatever is done; `configure.py` is the authority on unit status. Within a file, take the next function after the unit's current `.text` end, so that the unit grows as one contiguous range from the file's first function. If a function is stuck, record it in [`nonmatching.md`](nonmatching.md) and move on to the next row rather than leave a gap. Name a unit after its file's first function (`Game/fn_801ABA18.cpp`), or after its source path once it is known (`Std/BufferAllocator.cpp`). Rows are numbered once; unit headers cite them (`docs/core.md row N`), so don't renumber.

| # | Target | Range | Next action |
|---|---|---|---|
| 1 | Generic tail inlines, first run | `Vec2_Init`, `Vec2_Set`, `__5ColorUcUcUcUc`, `__6Vector`, `Vector_Set` | Done |
| 2 | Memory manager | 0x801ABA18-0x801AD588 | Done |
| 3 | File layer | 0x801A7BF8-0x801A9974 | Done |
| 4 | Memory-card device | 0x801A9974-0x801AA1E8 | Done |
| 5 | BufferAllocator and the file back end | 0x801B0B40-0x801B104C, then 0x801AFEC0-0x801B0B40 | Done |
| 6 | VFS | 0x801B104C-0x801B2620 | Done |
| 7 | `stdBitmap` | 0x801B2620-0x801B26DC | Done |
| 8 | `KVList` and `KSList` | 0x801B4F40-0x801B5BA8 | Done |
| 9 | `Game:List` and the list wrappers | 0x801B5BA8-0x801B6AF0, then the tail's 0x80428314-0x80428F74 | Done |
| 10 | String utilities and `stdVar` | 0x801B738C-0x801B8E78 | Done |
| 11 | Geometry | 0x801B8E78-0x801BC9DC | Done |
| 12 | Pad manager | 0x801AA1E8-0x801ABA18 | Done |
| 13 | System monitor | 0x801AD588-0x801AF394 | Done |
| 14 | Frame clock | 0x801AF394-0x801AFEC0 | Done |
| 15 | SOA wrapper and `CTask` | 0x801B6AF0-0x801B6D8C, then 0x801B6D8C-0x801B738C | Done |
| 16 | Tuning-area gaps | 0x801B3E6C-0x801B4F40, the unclaimed functions | Done |
| 17 | Math gaps | 0x801BC9DC-0x801BEE2C, the unclaimed functions | Done |
| 18 | Std inline functions | 0x8046655C-0x80468888 | Done; 0x80465F68-0x8046655C is the model's and graphics' (section 2) |
| 19 | Rest of the generic tail inlines | the unclaimed functions in 0x8042A7D8-0x80431788 | Done. What is left has callers in one game file (or only in tail functions or vtables), is HUD- or render-only, or is the loading-screen and APT-glue set in 0x8042A858-0x8042EA08. |
| 21 | Generic tail inlines before row 19's range | `Clock_GetGameDelta`, `fn_80426AB0`, `Image_GetWidth`, `Image_GetHeight`, `fn_80426D90`, `fn_80426DF0`, `fn_80426E50`, `Text_SetFont` (0x80426A84-0x80426EC4) | Done; the rest of 0x80426A2C-0x8042A7D8 is HUD-, render- or one-file-only |
| 20 | Rename pass | the functions sections 1 and 4 describe, then the shared tail inlines | Done for every described function with 5 or more calling functions, and the file layer's and pad's entry points; rules below. `config/GVLE69/renames.txt` is the record. The rest keeps `fn_` until a match or a caller gives a reason |
| 22 | RealCore: identify | 0x8023D994-0x8024538C | Done (section 2) |
| 23 | RealCore under Std | the files row 22 finds, in `.text` order | Done. `-O2` ([`prodg.md`](prodg.md), "Middleware"): units in `RealCore/` in the `Middleware` library, one per section 2 row, named after its first function or its DOL path (`RealCore/filesys.cpp`). C++ with `extern "C"` (section 2, print channels). `filesys.cpp` (`RealCore/filesys.cpp` + `RealCore/fn_80241888.cpp`) and the heap file's three units (`RealCore/fn_8023EF70.cpp`, `RealCore/fn_8023F2B0.cpp`, `RealCore/fn_8023F870.cpp`) are contiguous and can merge |
| 24 | RealCore wrappers | 0x804114EC-0x8041408C (section 2) | Done. As row 23, but C (`.c`): one unit per section 2 file. The stream module is matched, in three contiguous units. `RealCore/fn_8041301C.c` + `RealCore/fn_80413528.c` can merge; `RealCore/fn_80411B7C.c` can't share their struct yet, since `fn_804132E0` needs `rd`, `head` and `cur` `volatile` and `fn_80411EC0` needs them plain |
| 25 | C helpers under RealCore | 0x8024538C-0x80245B74 | Done |

**Row 20 rules:**

- **Form:** `<module>_<Verb>` with C linkage (`stdFile_Open`, `Vector_Copy`). That is the shape of the DOL's own names (`clashControl_GetLanguage` is in `control.cpp`), without their C++ mangling, which waits for real class names. A module the DOL names keeps that name (`stdFile`, `stdVar`, `stdBitmap`, `stdBigHashedVFS`); other prefixes are guesses (the memory manager's only tags are `MC:VM` and `MC:SMALL`).
- **Scope:** most calling functions first. Small accessors and the HUD- and render-only tail keep `fn_`, except getters of a documented field whose every call site passes the same object (the `Clock_Get*` readers of the frame clock). Names dtk gives stay, and units keep their names.
- **How:** add `old new` lines to `config/GVLE69/renames.txt`, run `python3 tools/rename.py`, then require `main.dol: OK` and the strict objdiff comparison ([`workflow.md`](workflow.md) section 3, "Reading the diff"). A branch merged after a rename reruns the tool; `--check` lists leftover old names.

---

## 7. Open Questions

None open.
