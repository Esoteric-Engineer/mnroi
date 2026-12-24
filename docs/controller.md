# Actor Controller Map

Where the actor controller is (the state machine that moves a playable character, an enemy or a boss), what its record holds, and the order to decompile it in (section 6). It also covers the `Game:World` file, which sits between the entity and `GameFlow` files.

See also:
- The per-function loop: [`workflow.md`](workflow.md).
- What the states do in play, the `ACTOR_ABILITIES` bits and the clip events: [`characters.md`](characters.md) sections 3 and 4.
- The input object at `+0x1A4` (pad and AI): [`ai.md`](ai.md) section 2, "Actor controller input".
- The actor it drives, and world and sector fields: [`entity.md`](entity.md) section 4.
- The tuning fields the states read: `tools/nvbtool.py`.

**This is a reference, not a narrative: read the section you need.** `configure.py` is the authority on which units are matched, and a matched function's source is the authority on what it does; this file records what the source can't say. **Names:** the state names are the DOL's. `Controller` and `ActorController` are this project's.

---

## 1. Entry Points

- **Create.** `fn_800AD480` (the entity's set-up) constructs the controller with `ActorController_Init(self, actor)`, which runs the base constructor `Controller_Init` and clears the state table.
- **Actor and controller.** `Controller_GetActor(controller)` returns `+0xE4` (248 calling functions). `Actor_GetController(actor)` returns the controller.
- **State.** `Controller_GetState` returns the current state (53). A state is entered through virtual slot `+0x30` (`Controller_ChangeState`).
- **Register.** `Controller_RegisterStates` fills the state table, one `Controller_RegisterState` call per state, through slot `+0x28`.
- **Per frame.** Slot `+0x40` (`Controller_Update`) updates the input, then calls the state's update.
- **Events.** Slot `+0x20` (`Controller_HandleEvent`) passes a clip event to the state's handler, then to the fallback `Controller_DefaultEvent`.
- **World.** `World_Load` loads a world, called by `fn_8002CE78`.

Counts are calling functions, not call sites.

---

## 2. File Map

All of it is `-O0` game code. Each file's `.rodata` is one run in `.text` order, and a jump between runs marks an edge.

| Range | Contents | Row |
|---|---|---|
| 0x800B271C-0x800B43F0 | **`Game:World`** (16 functions): load, sector and shader set-up, per-frame passes, teardown. `.rodata` 0x8048BAEC-0x8048BBA0, `.ctors` 0x80482624 | 2 |
| 0x800B869C-0x800B94E8 | **On-screen text and screen quads** (10 functions): a text object at `.sbss` `lbl_8066D6DC`, `fn_800B91D0` and `fn_800B92DC` print, `fn_800B87DC` draws a quad with a given texture or, without one, `fn_8021A9EC`'s (the grabbed screen, a guess), `fn_800B8F24` draws it in fading steps (a blur, a guess). `.rodata` 0x8048C010-0x8048C088. Static initializer `fn_800B9380`, `_GLOBAL_.I`/`.D` 0x800B9470/0x800B94AC (`.ctors` 0x80482630, `.dtors` 0x80482888) | 4 |
| 0x800B94E8-0x800CE67C | **The controller**, one file: constructors, registration, per-frame code, the ground and air states, then the static initializer `fn_800CBFE8`, the in-class accessors and virtuals 0x800CC0BC-0x800CE638, and `_GLOBAL_.I` 0x800CE638 (`.ctors` 0x80482634). `.rodata` of the ordinary functions 0x8048C31C-0x8048CCE8; the accessors' pools follow at 0x8048CD58-0x8048CD78 | 3, 5-8 |
| 0x800CE67C-0x800D93CC | **More states** (61 functions): ledge, walls, flight, swing, zipline, wire pickup, hover. `.rodata` 0x8048CD78-0x8048D2E8 without a jump, so one file; it opens with 0x21C unreferenced bytes (floats, then `"[MESHTYPEFLASH]"` and debris model names) before the pools from 0x8048CF94, and its doubles need that 8-aligned start. Static initializer `fn_800D9250`, one inline function `fn_800D9308`, `_GLOBAL_.I` 0x800D9388 (`.ctors` 0x80482638) | 9 |

`GameFlow` (0x800B43F0-0x800B869C, [`versus.md`](versus.md) section 6) sits between the first two and is matched. The combat states follow from 0x800D93CC ([`combat.md`](combat.md)).

---

## 3. Classes

```
Controller         0x3B0 bytes, vtable lbl_804F54B0, slots +0x8 to +0x128
  ActorController  0x960 bytes, vtable lbl_804F5348, slots +0x8 to +0x158
```

---

## 4. Data

### 4.1 The controller record

From the constructors, the reset `fn_800BCF64` and the accessors.

| Offset | What |
|---|---|
| +0x00 | `int` class: 0 `Controller`, 1 `ActorController` |
| +0x05 | `u8` copy of `+0x08` taken by the Jump enter (`fn_800C4CA4`) |
| +0x06, +0x07 | two `u8` set together by `fn_800CC578`; slot `+0x8` returns the first |
| +0x08 | `u8` current state (section 4.2) |
| +0x0C | tick `fn_800CC498` measures from (when the state was entered) |
| +0x10 | the air states' flag word, cleared by the Jump and LedgeHang enters; LedgeHang sets 0x4 when `fn_80085F4C(actor)` holds, else calls `fn_80086410`, and its exit calls `fn_8008643C` unless 0x4 is set; 0x1, 0x10, 0x20, 0x40 are set and cleared by events 0xE-0x33 (`fn_800C5618`); 0x100 is set by action 9 in Jump and gates the swing, 0x80 when action 2's `Controller_TryJumpAttack` refuses there, which retries it each frame (`fn_800C509C`); Fall sets 0x40 on action 2 (`fn_800C5A84`); WallRunHoriz's enter stores 1 in it when `fn_800B17A8(actor)` points along `+0x920`, else 0, and its update picks the run direction from it (`fn_800D199C`, `fn_800D1BEC`); in Melee, 0x4 is the window for the next move (events 0x2C-0x30), 0x800, 0x8 and 0x20000 hold an attack, jump or grab pressed before it, 0x400 carries the target along (event 0x59) and 0x1000 means the energy is paid; in PickUpObject, 0x2 is the grab event, 0x1 means it was handled and 0x4 that the thing is blending into the hand (`fn_800F6960`); Swing and Zipline use 0x1, 0x2, 0x4 and 0x80 ([`characters.md`](characters.md)) |
| +0x14, +0x18 | the state's `+0x50` from the table, copied on entry; the flag word (section 4.3). `fn_800CC4E8` and `Controller_GetFlags` return them |
| +0x20, +0x30, +0x34, +0x38 | a timed move with flag 0x8: the offset to the target, progress from 0 to 1, its rate (1 / the time) and a turn rate; `Controller_StartTimedMove` and `fn_800C82A8` start it, `Controller_StepTimedMove` and `fn_800C8358` step it, and a blocked step ends it |
| +0xB0, +0xB4 | a value and the tick it ends at (`Controller_SetTimedValue`); the per-frame update clears it then |
| +0xB8, +0xBC, +0xC0 | ticks tested against the clock by `Controller_IsTimerActive`, `fn_800CC338`, `fn_800CC440`; `Controller_StartTimer` and `Controller_StartTimer2` set the first two from a duration in ms over the actor's speed (`fn_80085A04`); `fn_800C7F98` pushes all three back by a duration |
| +0xCC | tick HitReaction was entered at; its exit clears it |
| +0xD0 | handle of what caused the reaction, slot `+0x130`'s sixth argument (`Controller_StartReaction`) |
| +0xD4 | tick before which `fn_800E4048` refuses to dodge; the Dodge exit sets it from tuning field 60 (`fn_800F3AE0`) |
| +0xD8, +0xDC | height at take-off (Jump enter) and vertical speed (the Fall and Flail enters copy the actor's); in the air `+0xDC` drops by 20 x delta x speed squared, to -64 (`fn_800C5818`, `fn_800C60A4`), and the landing `Controller_Land` measures the fall from `+0xD8` |
| +0xE4 | the actor |
| +0xE8, +0xEC | handle of the thing to pick up and a flag, set by `fn_800CD894`; `fn_800CD930` resolves the handle. The flag takes an actor `fn_80085EBC` accepts instead of a prop (`fn_800F61B4`), but `fn_800F64F0` always passes 0 and refuses such an actor |
| +0xF0, +0xF4 | handle of a linked entity and a second value (`Controller_SetHeld`). `Controller_IsHolding` tests the handle and clears it when dead, `Controller_GetHeld` resolves it |
| +0xF8 | 4x4 matrix, identity at construction |
| +0x138, +0x13C | how the held object (`+0xF0`) sits in the hand: the index of the attachment on its model it is held by, and the yaw used when the model has none (`fn_800BA730`) |
| +0x140, +0x150 | the angles and position of the thing when PickUpObject's grab event took it (`fn_800F6960`) |
| +0x170-+0x184 | start and end ticks of its three blends into the hand: height (`+0x170`, `+0x174`), x and y (`+0x178`, `+0x17C`) and angles (`+0x180`, `+0x184`). They come from the clip's events 0x2C and 0x2D, 0x2F and 0x30, 0x32 and 0x33 |
| +0x188 | set by the PickUpObject enter; cleared when the lift will miss (motions 0xE6 and 0xE8) |
| +0x18C | set by `fn_800CD754`, tested by `fn_800CC338` |
| +0x1A4 | the input object: AI subclass (0x5D0 bytes allocated) or pad subclass (0x8F0), by `Controller_IsAI` (`fn_800BAB70`) |
| +0x190, +0x194 | the actor's Havok body and phantom (`Controller_CreateCharacterBody`) |
| +0x1B0 | what the actor touches, constructor `fn_8006D418`: 10 records of 0x30 bytes, free while `+0x4` is 0; contact id `+0x0`, normal `+0x10`, the other body `+0x20`. `fn_8006D494` adds one, `fn_8006D648` removes it |
| +0x3A0 | an effect handle ([`characters.md`](characters.md)); the Flying enter creates it from the actor's effect 0x65 (`fn_800D2DA8`); the Flying exit and the update's action 1 stop it (`fn_80393B28`, then its virtual `+0x1B8`) and clear it |
| +0x3A4 | SuperBlock's effect handle, tuning field 203 (`fn_800E50AC`); its exit stops it |
| +0x3AC | vptr |
| +0x3B4 | `int[9]`, filled by `fn_800B9C28`; `fn_800CE25C` returns an entry |
| +0x3F0 | handle from `Physics_DisableCollision`, set with flag 0x800000 (`fn_800CBE1C`); `fn_800CBE8C` releases it with `Physics_EnableCollision` and clears both |
| +0x3F4-+0x418 | the hit the current motion deals, set by `Controller_SetupHit` and changed by events 0x4C, 0x4D, 0x1A-0x1C, 0x4B, 0x64 and 6: flags `+0x3F4`, strength `+0x3F8`, reaction `+0x3FC`, the combo's next motion `+0x400`, `+0x404` (0.2 to 10), energy cost `+0x414`, rage points `+0x418` |
| +0x409-+0x40C, +0x410 | `u8`s set by animation events in `fn_800D4970`: 0x4E sets `+0x409` and 0x50 `+0x40A` to the value less 1, at most 3; 0x4F sets `+0x40B` to the value and `+0x40C` to the extra, or 0x15. The Flying update's action 1 resets them to 0, 0, 1, 0x15 and `+0x410` to 0xCA (`fn_800D3DC0`). What they control is not known |
| +0x420 | target handle: `Controller_SetTarget` sets it, `Controller_GetTarget` resolves it (36). `fn_800CA034` picks it: the current target while it stays within the state's distance, facing and height limits (`fn_800C9968`, wider for a thing `fn_80095608` accepts), else the best fit in a query of 1.5 x that distance |
| +0x424 | stored target handle, the object to pick up: `fn_800CE158` sets it, `fn_800CE0FC` resolves it |
| +0x428 | handle of the entity the head and torso turn to (guess: clips 0x12A-0x12D, blended by yaw and pitch over 45 degrees, `fn_800C0784`). Its only writer found, `fn_800C949C`, zeroes it just before that call each frame, so the turn looks disabled |
| +0x430 | the point DiveAttack dives to: the target, or 40 ahead and 40 down (`fn_800E339C`) |
| +0x440 | vector copied from the actor by `fn_800CA8A0` |
| +0x470 | direction `Controller_TurnTo` turns, and measures from, instead of the actor's while flag 0x1000000 is set |
| +0x4E8 | in HitReaction, 1 once the actor has damaged a prop it was thrown into (`fn_800ECE1C`); both reaction enters clear it |
| +0x4EC | pointer to member: when set, slot `+0x50` runs it instead of the state's shared handler |
| +0x480, +0x520 | the entity attached with `fn_800A3CC8` and its position (`Controller_Attach`, which detaches the old one) |
| +0x500, +0x510 | the flat direction and speed of the velocity at take-off (`Controller_SaveTakeoff`); `fn_800C9108` keeps the air velocity along it and within it |
| +0x514 | the actor's speed (`fn_80086D54`), stored by the Fall and Flail enters; `Controller_TryJump` replaces it with tuning field 0x9D, 0x6D, 0x69 or 0x6B, and the Flying enter with 0xC9 |
| +0x534 | a handle, `fn_80114950(actor's handle, 0x34)`, from the Flying enter; the Flying update sets it to 1000 x the effect level (`fn_80114D70`). SuperBlock stores 0x35's here, sets it to 1000 and its exit to 0 |
| +0x540 | velocity of the spinning prop underfoot, added to the actor's own (`fn_800C02FC`) |
| +0x558 | tick of the last pad rumble; `fn_800BFC60` rumbles only past it |
| +0x55C | in DiveAttack, the tick the actor stopped moving at, or 0; after 3 s the update drops to Flail (`fn_800E3934`) |
| +0x560, +0x564 | two flags (`fn_800CE334`, `fn_800CE360`) that `fn_800CA578` passes to `fn_801A57F4` as ids 1 and 2; `fn_800CA754` and `fn_800CA7C4` set and clear `+0x564` and switch slot 9 of the actor's `HitRegions_Find` object the other way |
| +0x580 | the seven attack volumes, 0x80 bytes each, constructor `fn_80446E10`; `AttackVolume_Init` sets them up ([`characters.md`](characters.md) section 4) |
| +0x900 | an object the destructor releases with `fn_802368C4` |
| +0x904, +0x910 | Wallflip's mode and the direction it left the wall along (`Controller_StartWallflip`); its exit turns the actor to `+0x910` in mode 0 |
| +0x920, +0x930 | the wall's normal (flattened while wall running) and the point the wall ray hit (`fn_800CF584`, `Controller_FindRunWall`) |
| +0x940-+0x94C | wall run, set by both enters: start height, start time (`fn_8042FBB8` of the game clock), speed (the flat speed coming in, at least 10), and speed x sin 60 (WallRunHoriz only). WallRunVert rises at `+0x948` less 9 a second (`fn_800D25CC`) |
| +0x950 | Flying: the height above ground `fn_80085300` found, or -1 |

### 4.2 The state table

`lbl_8066A160`, 38 entries of 0x54 bytes (0xC78 in all). Pointers to member: shared handler `+0x0`, update `+0x8`, enter `+0x10`, exit `+0x18`, events `+0x20`, contact `+0x28`; then `char[0x20]` name `+0x30`, `u8` `+0x4F` cleared, and `int` `+0x50`, which `fn_800CDF4C` sets to 2 for 19 states (0x01-0x04, 0x0B-0x0F, 0x12-0x16, 0x18, 0x1C, 0x1D, 0x22, 0x23): bit 2 marks a ground state, and `Controller_IsAirborne` reads it. Enter and exit take the other state's ID (enter takes its own) and return whether they accept: an exit that returns 0 blocks the change, an enter that returns 0 makes `Controller_ChangeState` re-enter the old state. The shared handler is `fn_800C72B0` unless noted. State 0x10 is never registered.

| ID | Name | Enter | Update | Exit | Events | Contact |
|---|---|---|---|---|---|---|
| 0x00 | Invalid | | | | | |
| 0x01 | Dead | `fn_800BFF08` | `fn_800BFFC8` | `fn_800C00AC` | `fn_800C0114` | |
| 0x02 | Stand | `fn_800C40A8` | `fn_800C0F48` | `fn_800C440C` | `fn_800C3658` | |
| 0x03 | Walk | `fn_800C3E74` | `fn_800C0F48` | | | `fn_800C8C8C` |
| 0x04 | Run | `fn_800C3B44` | `fn_800C0F48` | `fn_800C3D9C` | | `fn_800C8C8C` |
| 0x05 | Fall | `fn_800C6FF8` | `fn_800C5A84` | | | |
| 0x06 | Flail | `fn_800C5F18` | `fn_800C60A4` | | | |
| 0x07 | Jump | `fn_800C4CA4` | `fn_800C509C` | `fn_800C57B8` | `fn_800C5618` | |
| 0x08 | WallClimb | `fn_800D0454` | `fn_800D05BC` | `fn_800D0544` | `fn_800D10D0` | |
| 0x09 | LedgeHang | `fn_800CED68` | `fn_800CF058` | `fn_800CEF80` | `fn_800CF4FC` | |
| 0x0A | PullUp | `fn_800CF27C` | `fn_800CF3CC` | `fn_800CF378` | | |
| 0x0B | Melee | `fn_800DA5F8` | `fn_800DBF1C` | `fn_800E1570` | `Controller_AttackEvent` | `Controller_AttackContact` |
| 0x0C | HitReaction | `fn_800EA2F8` | `fn_800EB3DC` | `fn_800ECD1C` | `fn_800EA408` | `fn_800ECE1C` |
| 0x0D | HugeReaction | `fn_800ED448` | `fn_800ED808` | `fn_800F02E8` | `fn_800EE060` | `fn_800EEE48` |
| 0x0E | Strafe | `fn_800F1D8C` | `fn_800F21C0` | `fn_800F218C` | `fn_800F257C` | |
| 0x0F | Prone | `fn_800F25D8` | `fn_800F2780` | `fn_800F30E8` | `fn_800F31BC` | |
| 0x11 | DiveAttack | `fn_800E3720` | `fn_800E3934` | `fn_800E3FC8` | `Controller_AttackEvent` | `Controller_AttackContact` |
| 0x12 | ThrowObject | `fn_800F8C34` | `fn_800F90CC` | `fn_800F924C` | `fn_800F97F4` | |
| 0x13 | PickUpObject | `fn_800F66C8` | `fn_800F6960` | `fn_800F7E90` | `fn_800F7F88` | |
| 0x14 | MoveToPickUp | `fn_800F8334` | `fn_800F8710` | `fn_800F8798` | `fn_800F87CC` | |
| 0x15 | Block | `fn_800E4268` | `fn_800E44DC` | `fn_800E4F3C` | `Controller_BlockEvent` | |
| 0x16 | SuperBlock | `fn_800E50AC` | `fn_800E5308` | `fn_800E592C` | `Controller_BlockEvent` | |
| 0x17 | Flying | `fn_800D2DA8` | `fn_800D3DC0` | `fn_800D4870` | `fn_800D4970` | |
| 0x18 | Ranged | `fn_800F0780` | `fn_800F095C` | `fn_800F0A3C` | `Controller_AttackEvent` | |
| 0x19 | WallRunHoriz | `fn_800D199C` | `fn_800D1BEC` | `fn_800D23E0` | | |
| 0x1A | WallRunVert | `fn_800D244C` | `fn_800D25CC` | `fn_800D2C98` | | |
| 0x1B | Wallflip | `fn_800CFBDC` | `fn_800CFD2C` | `fn_800CFC54` | `fn_800D0020` | |
| 0x1C | Dodge | `fn_800F3254` | `fn_800F3384` | `fn_800F3AE0` | `fn_800F3C2C` | |
| 0x1D | Prone | `fn_800F4030` | `fn_800F4110` | `fn_800F4338` | `fn_800F436C` | |
| 0x1E | Swing | `fn_800D4DCC` | `fn_800D4F20` | `fn_800D569C` | `fn_800D532C` | `fn_800D5C54` |
| 0x1F | Animtest | `fn_800CB25C` | `fn_800CB324` | | | `fn_800C8C8C` |
| 0x20 | Animscrub | `fn_800CB454` | `fn_800CB534` | | | `fn_800C8C8C` |
| 0x21 | Zipline | `fn_800D579C` | `fn_800D58B0` | `fn_800D5BC0` | `fn_800D5DC8` | `fn_800D5C54` |
| 0x22 | WirePickup | `fn_800D6974` | `fn_800D6AFC` | `fn_800D7370` | `fn_800D73F0` | `fn_800D73B0` |
| 0x23 | Replay | `fn_800CA8F8` | `fn_800CAA6C` | `fn_800CA9E8` | `fn_800CACCC` | |
| 0x24 | PlayAnim | `fn_800CB664` | `fn_800CB6F8` | `fn_800CB6C4` | | |
| 0x25 | Hover | `fn_800D7CDC` | `fn_800D875C` | `fn_800D8D00` | `fn_800D8DF8` | |

Shared handler: `fn_800C753C` for WallClimb, WallRunHoriz, WallRunVert and Wallflip; `fn_800C76B8` for LedgeHang.

### 4.3 Flags at `+0x18`

"Inline" means the code reads or writes the bit itself. A dash means none was found in matched code.

| Bit | Meaning | Test | Set |
|---|---|---|---|
| 0x1 | the motion is in its ending: a throw past its impact, or a wall run after the button is let go (event 0x54) | `Controller_IsMotionEnding` | `Controller_SetMotionEnding` |
| 0x2 | in Melee or DiveAttack | - | `Controller_SetAttacking`, by their enters and exits |
| 0x4 | the motion has already skipped to its impact, event 0x53 (`Controller_SkipToImpact`) | `Controller_HasSkippedToImpact` | inline: `Controller_SkipToImpact`; `Controller_SetSkippedToImpact` only restores it in a replay |
| 0x8 | a timed move is running (section 4.1) | `Controller_IsTimedMove` | `Controller_StartTimedMove`; cleared by `fn_800CC540` |
| 0x10 | moving, for the camera: Walk, Run, Hover, and Flying under the stick | `Controller_IsMoving` | `Controller_SetMoving` |
| 0x20 | stops the camera acting on 0x10 and 0x2000 | `fn_800CC7CC` | - |
| 0x40 | with bit 0x1 of the state's `+0x50`, picks camera flags 0x9004 (`fn_800C72B0`) | inline | - |
| 0x80 | the air attack is spent: the jump attack and dive refuse until the actor is back on the ground | inline: `Controller_TryJumpAttack`, `fn_800E339C` | inline: `Controller_TryJumpAttack`, `fn_800E3934` |
| 0x100 | blocking | `Controller_IsBlocking` | `Controller_SetBlocking` |
| 0x200 | in Flying or Hover | `Controller_IsFlying` | `Controller_SetFlying` |
| 0x400 | powered: action 7 held, between motions `PowerOn` and `PowerOff`; attacks use their super versions | `Controller_IsPowered` | `Controller_SetPowered` (`fn_800BED04`) |
| 0x1000 | the `IKClaws` clip (0x137) is out | inline | inline: `fn_800C05BC`; events 0x40 and 0x41 |
| 0x2000 | LedgeHang's camera only, cleared by the camera stick | `fn_800CC7FC` | `fn_800CD43C`, only ever called to clear it |
| 0x4000 | the motion can be cancelled into another action, from event 0x12 | `Controller_CanCancel` | `Controller_AllowCancel`, cleared by `Controller_DenyCancel` |
| 0x8000 | knocked down | `Controller_IsDown`, or clips 0x7D and 0x7E | `Controller_SetDown` |
| 0x10000 | suspended: an AI's update stops, and clip events go straight to `Controller_AttackEvent` | `Controller_IsSuspended` | `Controller_Suspend`, cleared by `Controller_Resume` |
| 0x20000 | the block was broken: HitReaction refuses to block or walk out until action 0 (block) passes `fn_800CC0BC` (a guess: a new press, where `fn_800CC148` is the hold) (`fn_800EB3DC`) | inline | inline: `fn_800E8628` |
| 0x40000 | the thing picked up is blending into the hand | `fn_800CD804` | inline: `fn_800F6960`; cleared when it arrives and by the PickUpObject exit |
| 0x80000 | invulnerable: hits and explosions do nothing. A thrower has it, and event 0x51 sets it | `Controller_IsInvulnerable` | `Controller_SetInvulnerable` |
| 0x100000 | rooted: Melee, Ranged and ThrowObject hold the actor still. Scripts set it on bosses, and Melee on touching a prop it targets | `Controller_IsRooted` | `Controller_SetRooted` |
| 0x200000 | uninterruptible: refuses reactions and throws. Both sides of a throw have it | `Controller_IsUninterruptible` | `Controller_SetUninterruptible` |
| 0x400000 | a throw can no longer be reversed | inline: `fn_800EB3DC` | HitReaction event 0x60, cleared by its enter |
| 0x800000 | `+0x3F0` holds a handle | - | `fn_800CBE1C`, cleared by `fn_800CBE8C` |
| 0x1000000 | the heading at `+0x470` replaces the actor's facing | inline: `Controller_TurnTo` | inline: `fn_800C0F48`, when a run starts to the side or back; cleared by `fn_800CA8A0` |
| 0x2000000 | HugeReaction hit the world or a thing `fn_800B2054` accepts | inline | inline: its contact handler `fn_800EEE48`; cleared by its enter |
| 0x4000000 | the surface it hit is a wall (normal z below 0.7) | inline | the same handler; cleared by a floor hit and the enter |
| 0x8000000 | entered WirePickup from the ground (`fn_800BD52C`) | `fn_800CCF60` | inline: `fn_800BD52C` |
| 0x10000000 | one mode 1 move list may start (`fn_80042378`), which clears it. `fn_8009DF60` sets it as the actor powers on | `fn_800CD2B8` | `fn_800CD67C` |
| 0x20000000 | in Replay | `Controller_IsReplaying` | `Controller_SetReplaying` |
| 0x40000000 | in the `PowerStand` clip (0x1D) with action 7 held | `Controller_IsPowerStanding` | inline: `fn_800BEB28`, cleared by `fn_800BEC14` |
| 0x80000000 | in the air although the state is a ground one (section 4.2): air attacks and throws, HugeReaction | `Controller_IsAirborne`, true in any state that is not a ground one | inline: the updates of Melee, HitReaction and HugeReaction |

### 4.4 Virtual slots

`Controller` and `ActorController` share `+0x8` to `+0x128`; the second adds `+0x130` to `+0x158`. Known, with the `ActorController` function:

| Slot | Function | What |
|---|---|---|
| +0x18 | `fn_800B9B24` | destructor |
| +0x20 | `Controller_HandleEvent` | event to the state |
| +0x28 | `fn_800CE428` | registers the states |
| +0x30 | `Controller_ChangeState` | enters a state; returns 0 when its exit or enter refuses |
| +0x38 | `fn_800BDDC8` | sets a state without running its exit or enter |
| +0x40 | `Controller_Update` | per-frame update |
| +0x50 | `fn_800BF7FC` | runs `+0x4EC` or the shared handler |
| +0x58 | `fn_800BCF64` | reset; the base's `fn_800BAB70` creates the input object |
| +0x68 | `fn_800BD298` | teardown through the base's `fn_800BAC68` |
| +0x70 | `fn_800BFA78` | death: drops the held object, enters Dead |
| +0x78 | `fn_800BFC60` | pad rumble when hit (a guess) |
| +0x80 | `fn_800BFE1C` | enters Stand, or Hover for an actor `fn_800861EC` accepts |
| +0xA0, +0xA8 | `fn_80062C14`, `fn_80062E44` | a contact begins (the state's contact handler runs first and can take it), ends |
| +0xE8 | `fn_800C01C4` | the same, or Fall off the ground |
| +0xF0 | `fn_800CDC30` | the state is not HugeReaction |
| +0x130 | `Controller_StartReaction` | starts a reaction: kind 0x6C (`fn_800C88E0`), 0x6F (`fn_800C89BC`) or 0x7F (`fn_800C8A94`, `fn_800C8B94`), two arguments and 1.0; those refuse while `Controller_GetState` is 1. They also test `fn_8006348C`, which always returns 1 |
| +0x158 | `fn_800CE45C` | the state is Melee, Ranged, DiveAttack or ThrowObject |

### 4.5 World

The rest of the world and sector record is in [`entity.md`](entity.md) section 4.4. The world is 0x170 bytes (`"Game:World"`).

| Offset | What |
|---|---|
| +0x04 | bytes allocated so far |
| +0x08, +0x128 | shader count, and an array of pointers (`"Game:WorldShader"`) |
| +0x0C, +0x12C | sector count and the sectors, 0x1C0 bytes each (`"Game:WorldSector"`, `fn_800B3B1C`) |
| +0x10, +0x13C | count and the scene's player starts, 0x50 bytes each, id at `+0x8`; `fn_800B3A74` finds one by id, or returns the last |
| +0x14, +0x140 | count and the interest spots, 0x54 bytes each |
| +0x18, +0x144 | count and more 0x50-byte records tagged `tPlayerStart` |
| +0x1C, +0x148 | `u16` environment map count, and an array of pointers (`"Game:WorldEnvMap"`) |
| +0x1E, +0x14C | `u16` count, and an array of pointers to objects with a vtable at `+0x6C` |
| +0x2C, +0x15C | count, and 0x80-byte transforms: matrix, two vectors, and the sector at `+0x60` (an index on disk) |
| +0x30 | path, 0x80 bytes |
| +0x120, +0x124 | scenes, freed by `fn_800A6B28`; `fn_800B2FA0` reads the first |

---

## 5. Notes

- **The accessors come after the static initializer**, so they were inline in the class ([`prodg.md`](prodg.md#inline-functions-and-the-tail-of-text)). `Game/fn_800AC7F8.cpp` is the same shape and shows how a unit writes it.
- **The file's `.rodata` is claimed only to 0x8048CCD8**: 0x8048CD14-0x8048CD74 is in a link-order cycle ([`versus.md`](versus.md) section 5, row 4), so the static initializer's and the accessors' floats are read through `extern_pool` with `extern_pool_claimed` ([`prodg.md`](prodg.md)).
- **Physics helpers** (`Physics_SetFriction`, `Physics_SetGravity`, `Physics_ZeroVelocity`, `Physics_SetVelocity`, `Physics_SetKeyframed`) are the most common outside calls. [`physics.md`](physics.md) section 1 says what each does.

---

## 6. Target Order

Work the rows in order and skip whatever is done; `configure.py` is the authority on unit status. Within a row, take the next function after the unit's current `.text` end, so that the unit grows as one contiguous range from the row's first function. If a function is stuck, record it in [`nonmatching.md`](nonmatching.md) and move on to the next row rather than leave a gap. Rows are numbered once; unit headers cite them (`docs/controller.md row N`), so don't renumber.

| # | Target | Range | Unit | Next action |
|---|---|---|---|---|
| 1 | Identify the edges | 0x800B271C-0x800D93CC | | Done (section 2) |
| 2 | `Game:World` | 0x800B271C-0x800B43F0 | `Game/fn_800B271C.cpp` | Done |
| 3 | Static initializer, accessors and virtuals | 0x800CBFE8-0x800CE67C | row 5's | Done |
| 4 | On-screen text and screen quads | 0x800B869C-0x800B94E8 | `Game/fn_800B869C.cpp` | Done |
| 5 | Constructors to registration | 0x800B94E8-0x800BD86C | `Game/fn_800B94E8.cpp` | Done |
| 6 | Per-frame code | 0x800BD86C-0x800C0F48 | row 5's | Done |
| 7 | Ground and air states | 0x800C0F48-0x800C98BC | row 5's | Done |
| 8 | Targets, replay and test states | 0x800C98BC-0x800CBFE8 | row 5's | Done |
| 9 | More states | 0x800CE67C-0x800D93CC | `Game/fn_800CE67C.cpp` | Done |
| 10 | Rename pass | the functions sections 1 and 4 describe | | Done for the entry points and every controller function with 5 or more calling functions and a known meaning (`config/GVLE69/renames.txt`). The `+0x18` flag accessors followed in [`combat.md`](combat.md) row 13 |

Out of scope: the combat states from 0x800D93CC ([`combat.md`](combat.md)), the controller input (matched), and the physics code ([`physics.md`](physics.md)).

---

## 7. Open Questions

The one left, what sets three camera bits of `+0x18`, is in [`combat.md`](combat.md) section 6.
