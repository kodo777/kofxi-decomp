# Prior art, round 3 (2026-12-11)

Clones in `~/re/prior-art` (read-only). Nothing from these repos is copied into ours. The facts below (addresses, layouts,
behaviour) are summarised in our own words with credit; no prose, code or tables are taken over.

| Repo | Licence | What it is |
|---|---|---|
| ATG213/KOFXI-Mad-Gear-Edition (+ release `ps2-v1.7` PPF in `~/re/prior-art/madgear-release/`) | CC BY-NC-SA 4.0 | practice/tournament ROM hack of our exact ELF (JP SLPS-25660 v1.03), hack builders, RE notes |
| vans1belmont/kofxi-international | CC BY-NC-SA 4.0 (author's own parts) | English/Spanish patch, HOW TO PLAY restoration, HIT BOX drawer; `source/CHANGES.md` lists every patched word |
| Raikaru/Persona4-Decompilation | none found | matching decomp, MWCCPS2 3.0.1 **b210** (game) and b119 (RenderWare); `docs/matching.md` (13k lines) |

Credit where we use a fact below: ATG (Mad Gear), Vans (kofxi-international), Tortita (Atomiswave research both build on),
odabugs (kof-combo-hitboxes viewer). CC BY-NC-SA means any text we did copy would have to carry that licence; we keep to
facts and our own wording.

## Summary

1. **The Mad Gear PPF decodes cleanly against our ISO** (`/home/z/re/kofxips2/original/kofxi.iso`, the required 2,540,208,128
   bytes; ELF at LBA 1228545): 54,507 records. They make 173 changed ranges in the ELF and 333 outside it (graphics files).
   - In the ELF, 0x20ED00–0x2FC490 (972 KB) is the network library, cut and reused for trial and engine tables.
   - 0x3A2D72–0x3B34BC is an all-zero cave in file-backed data, used for the new code.
   - 0x1141C0 holds the HIT BOX drawer, written over unused Sony stdio functions.
   - The other 121 ranges are 114 hooks in 77 of our functions (60 matched, 15 parked/deferred, 2 not in our queue:
     the save build/read) and 7 edits to data tables.
2. **Names: two of ours are wrong, several confirmed, and the hacks suggest names for many unnamed functions.**
   - `actor_getSide` (0x189E50) returns the *opponent's* side (our own source shows `side_getOpponentIndex`).
   - `practice_overrideActivationLevel` (0x33A9B0) is the practice COUNTER: ON override (it forces the hit-record type).
3. **Missed game code:** the save/options pocket 0x2FD030–0x2FDE60 (17 functions, about 3.9 KB) is labelled library by
   our classifier, but it is game code: memory-card save build/read, checksums, GAME OPTION snapshot.
4. **Item 3 (hidden menu entries): yes.** Practice SELECT BUTTON's per-ACTION code lists hold codes 3, 4, 5 (COMMAND,
   COMMAND CLEAR, COMMAND EDIT) past their counts. The SELECT handler has no case for them, so this is a cut feature
   like the Atomiswave "Time Release" item. Also found:
   - HOW TO PLAY is present and gated by an operator bit (our `SETF_6`);
   - a debug flag word `g_9ba210` (per-character unlocks, same-character teams) that is cleared and never set;
   - two development scene labels ("DEBUG RANKING", "LEADER SEL DEBUG") that are written but never shown.
5. **Persona 4 / b210:** about ten measured CodeWarrior rules we don't have. The biggest are the argument-materialisation
   rule, the operand cost rule, the full `slt $at`/`$vN` grid, the commutative `addu` levers, `add.s` operand order, and the
   shared-tail recipe. Their "wrong function window" detector finds nothing in our tree.

## 1. Mad Gear Edition: the PPF, mapped

Method (scripts kept in the scratchpad only):
- parse PPF3: 60-byte header, no block check, no undo data, records of `u64 offset, u8 length, data`;
- find the ELF in the ISO by its bytes (LBA 1228545, intact);
- ELF file offset → EE address = offset − 0x100 + 0x100000 (one `PT_LOAD` at file offset 0x100);
- merge adjacent records, then look each range up in `docs/QUEUE.md` (functions) and `config/symbol_addrs.txt` (data).

The patched ELF can be rebuilt from our ELF plus the PPF in a few lines (never committed).

### Big blocks

| Range | What |
|---|---|
| 0x20ED00–0x2FC490 | Network libraries (DNAS/gss/ent/libnet and friends) cut; 73% zeroed, the rest holds trial data and engine tables. Our queue already excludes this as library |
| 0x3A2D72–0x3B34BC | zero cave in file-backed `.data`; all new code and data (0x3AB000–0x3B1FFF used) |
| 0x1141C0–0x1147B0 | HIT BOX drawer (Vans), over 16 dead Sony stdio functions (`FUN_00114160` area: library, unreferenced; Vans' language block also lives in 0x113408–0x114138) |

### Hooks by hack (address → our function; `[p]` parked/deferred, `[-]` not in our queue)

| Hack | Sites (our functions) |
|---|---|
| Same characters on a team | 0x13210C `menu_isCharaUnavailable` (skip the duplicate loop: the branch gated by debug bit `g_9ba210 & 0x80`); 0x12ED4C/68 `gfx_tryLoadCharaPalettes_2` (always load the palette) |
| Unlock all | 0x336DBC `opts_resetAllDefaults` (new save) and 0x2FD8F8 `FUN_002fd760` [-] (save load) call stubs forcing mask `g_9bec80` = 0x3FFF |
| Quick rematch | 0x19DD5C `scene_dispatchNext` (victory → character select, now a wrapper); 0x1348A8/0x134904 `scene_LeaderSelect` (save order/leader); 0x30D818 `scene_GamePlayShowsNowLoading` (forces SIMPLE load after a rematch; NORMAL ran the heap dry) |
| Skip logos | 0x307898 `gfx_playLogoSequence` (start at LOGO04) |
| Combo damage / stun display | 0x30FD80–0x30FDAC `FUN_0030f970` [p] (callback address of the HitCombo task `FUN_00192710` [p]); DISPLAY option in OPTIONS > GRAPHIC: `scene_DisplaySettings`, `…ItemTask`, `…CursorTask` (row counts 7→8, 0xB→0xC), save hooks 0x2FD6F4 `FUN_002fd4a0` [-] / 0x2FD9BC `FUN_002fd760` [-] |
| Better practice menu | `pause_practiceSettingsPage`, `pause_practiceSettingsTask`, `practice_settingsItemTask`, `practice_drawSettingsCursor`, `practice_initSettingsMenu`, `practice_reopenSettingsMenu`, `practice_resetOpts` (row and cursor counts +1/+2, memset 11→13), `practice_optsChanged` / `practice_needsFightReload` (ignore the new bytes), confirm screens 0x339AD0/0x339C20; tables `g_3d264c` (+0x7C), `g_3d2834` (row y positions), `g_3d2dd0` (+0x3C = SELECT code 3 name), `g_3d2f20` (SELECT counts +1) |
| COUNTER: ON fixes | 0x33AA74 `practice_overrideActivationLevel` (type 1 → 3); 0x33AAF4–0x33AB04 `FUN_0033aaa0` [p] (read the *attacker's* combo counter: `side ^ 1`) |
| Practice HP/stun refill | 0x1871B8 `actor_applyHealthDelta` (regen delay 0xB4 → 1 s); 0x187414/0x1874F8/0x18756C `actor_refillPracticeHealth` (skip while dizzy: mask 0x80 → 0xC0) |
| Gauge "max+skill", leader DM for all | 0x18D080/0x18D1E4/0x18D248 `side_clampStockGauge`; 0x33A8D0 `practice_applyGaugeMode`; 0x165678 `actor_checkCmdStateConditions` |
| Guard ALL / RANDOM, ukemi | 0x140274 `com_applyGuardInput`, 0x13B97C `com_update`, 0x337374 / 0x33764C `practice_applyDummyAction`, 0x180674 `actor_getActivationMove` (calls the guard check `FUN_00180190`), 0x16A220 `pad_feedSlotCommand` (forward-tech filter), 0x184D84 `com_updateMemberControl` |
| Command record/playback incl. shifts | 0x18586A `side_takeShiftRequest`; shift gates 0x18A67C `side_getShiftMember`, 0x18A7E0 `side_getCommandShiftTarget`, 0x18A900 `FUN_0018a8c0` [p], 0x18AA30 `side_getShiftTarget`, 0x18AB90 `FUN_0018ab50`; 0x33CD20–0x33CF38 `FUN_0033cc90` [p] (record/playback states) |
| Quick reset / HIT BOX SELECT functions | 0x33B41C `FUN_0033b1a0` [p] (SELECT handler's "other code" exit); 0x1A1A6C `sys_main` (last per-frame call goes through the box drawer) |
| INPUT display, N HITS | 0x33B970 `FUN_0033b4f0` [p]; 0x323668 `FUN_003235f0` [p] (Director sprite registration: register counter sprites invisible); 0x328138 `director_spriteTask`; 0x323890 `director_createCtrlTask` |
| 2P can use the practice menu | 0x31F3C8 `sys_updateFrame` (Start wrapper), 0x3055A4 `pause_open`, 0x338444/0x3388F8 in `pause_practiceSettingsTask` |
| Pad polling | `jal 0x1A21D0` (the pad poll `FUN_001a21d0` [p]) wrapped at 0x1A1910/0x1A1970 `sys_main`, 0x1A2D08/0x1A2D74 `sys_pollProgressiveCombo`; 0x1A29AC `pad_mapKeyConfigButtons` [p]; KEY SETTING value 13 → 14 in `scene_KeyConfig` / `pause_keyConfigPage`, draw at `scene_KeyConfigItemTask` |
| Combo trials | character select: 0x1312E4 `FUN_00131170` [p] (done mask), 0x131788 `scene_CharaSelectDirectorLoop`, cursor task `FUN_001325d0` [p] (0x1329E0, 0x132BC4.., 0x133108, 0x13315C, 0x1332E0), `scene_CharaSelectPickedTeamTask` (x 260 → 258); command-match sites 0x165E24/30 `actor_tryCommandMoves`, 0x168A9C `FUN_001684e0` [p], 0x169D50/0x169E10 `FUN_00169cd0`; intro skip 0x17DFBC `FUN_0017df70` [p]; READY/GO 0x1917D8/0x191898 `scene_GamePlayStartCtrlTask`; main menu 0x3308F4/0x330950 `scene_MainMenu`, draw task 0x330D40 `FUN_00330d40` [p]; NETWORK row → practice: byte 0x404661 (main menu mode table, our `s_404658` +9: mode 0x0C → 8) |
| Network cut | 0x1A1918 per-frame network poll, 0x1A3C78 `sys_powerOffThread` (gssMatchClose/gssCRSTerminate), 0x300B94 `net_kddiReadFile` (KDDI card helper), 0x3432C4 `net_initState` |
| Graphics / look | 0x3033B8 `gfx_renderUiQuads` (tint), 0x331406 `FUN_00331180` [p] (menu clock spin off) |

Unexplained by their sources (all in ranges the practice/trials code owns): 0x33CEA0 and 0x33CF11 in `FUN_0033cc90`,
`g_3923d0`+0x6D38 (6 bytes), `g_3d264c`+0x7C, `g_3d2834`+8.

### Names: confirmed, contradicted, and new

**Contradicted (fix with `fn.py rename` outside a batch):**
- **`actor_getSide` (0x189E50) → opponent side.** The body is `side_getOpponentIndex((id & 0xC) >> 2)`. Its caller is
  `bullet_cmdJumpIfOpponentRemainingMembers`, and Mad Gear's COUNTER fix relies on it returning the opponent too.
  Suggested: `actor_getOpponentSide`; every caller should be read again with that meaning.
- **`practice_overrideActivationLevel` (0x33A9B0) → the practice COUNTER: ON hit-type override.**
  - It runs in practice with COUNTER: ON (`g_practice.o3 == 1`) while the side's combo counter `g_sides[].b07` is 0.
  - It forces hit-record type 4 (or 6 when the type is above 4).
  - Mad Gear shows a real counter hit of a type-1 record is type 3, so the forcing is a bug.
  - Suggested: `practice_forceCounterHitType`.
  - Its sibling `FUN_0033aaa0` [p] is the per-hit version, which reads the defender's own side counter (also a bug).
- **`s_404658` is not a string:** +9 is the NETWORK row's mode byte (0x0C) in the main-menu row/column mode table.

**Confirmed:**
- `gfx_playLogoSequence` (LOGO00–04), `gfx_tryLoadCharaPalettes_2` (per-slot palette, skipped for duplicates).
- `menu_isCharaUnavailable` (availability plus "already in team").
- `scene_LeaderSelect` (VS order/leader select; arcade 0x8C0699BC), `scene_GamePlay` (match start callback, 0x30D750).
- `scene_GamePlayShowsNowLoading` (returns "load type ≠ normal").
- `actor_refillPracticeHealth` (practice regen; dizzy is bit 0x40 of char +0x4F0, bit 0x80 already skipped).
- `opts_resetAllDefaults` (new-save init), `practice_optsChanged` / `practice_needsFightReload` (the "settings changed"
  compares), `scene_DisplaySettings*` (GRAPHIC SETTING page), `scene_dispatchNext` (post-scene router),
  `task_create` (0x155B50), `setSceneId` / `g_sceneId` (0x9BDAB0), `scene_HowTo` (0x329840).
- `gfx_drawString` is their "text printer" (0x1788C0): f12/f13 x/y, f14 x scale, a0 glyph rect, a1 context 0x9BD538.
- `g_sides` (0x9BDB50, stride 0x248), with `b07` as the combo counter (their team +7).
- `g_settings.b07` (0x92F35F) is the **language byte** (0 Japanese, 1 English, 2 Spanish), per Vans; it's saved at 0x9BEC46.
- `SETF_6` (0x40 of `g_settings.flags`) is the operator's HOW TO PLAY bit (never set by the defaults).

**Names for unnamed functions (candidates for the naming tier):**

| Address | Role (from their notes) |
|---|---|
| 0x192710 | HitCombo task (one per side; arcade 0x8C0A8B88) |
| 0x154AB0 | scene dispatcher (arcade 0x8C0DA0DC) |
| 0x1A21D0 | per-frame pad poll |
| 0x1A3420 | pad button read (side, kind, mask) |
| 0x3019D0 | texture-slot loader (slot, page pointer) |
| 0x3020A0 | send the first N texture slots to VRAM (N at `g_1cb0c58`) |
| 0x3235F0 | register a Director Sprite actor (sets the visible byte) |
| 0x321F90 | Director slot lookup (id, group) |
| 0x330D40 | main-menu draw task (scene 0x202) |
| 0x33B1A0 | practice SELECT BUTTON handler |
| 0x33CC90 | practice command record/playback states |
| 0x33B4F0 | practice INPUT/command display |
| 0x1325D0 | character-select cursor task |
| 0x17DF70 | intro (entrance) controller |
| 0x2FD4A0 / 0x2FD760 | memory-card save build / read |
| 0x2FD2C0 / 0x2FD3A0 | save checksums |
| 0x180190 | guard check (low/high) |

### RAM map facts we can use (JP addresses; credit ATG/Vans)

- **Character struct** (team + 0x78 + n×4 → object, char data at object + 0x10):
  - +0xEC action (+0xEE previous, +0xF0 request);
  - +0x27E pose (0 stand, 1 crouch, 2 air);
  - +0x39E/+0x39F box validity bits, +0x3A4 pushbox bits;
  - +0x48C..+0x4A0 flags, +0x494 bit 27 freeze, +0x4A6 regen timer, +0x4F0 bit 0x40 dizzy;
  - +0x530 bit 0x400 guard stun, +0x57D/+0x57E freeze kind.
- **Collision boxes** (the HIT BOX drawer):
  - the player table `g_9b6bc0` lists live objects;
  - each has up to 7 box slots from char +0x314, 10 bytes each (s16 x, s16 y, +4 id, +7 w, +8 h);
  - +0x90/+0x94 are float scales, +0x8C bit 1 is facing;
  - box kind comes from an id → kind table, ids 0x70–0x7F remapped;
  - camera at 0x9CDB20/22.
- **Team (our `g_sides`):**
  - +0x07 combo counter (+0x08/+0x09 copies), +0x0A side state;
  - +0x28..+0x2A order, +0x50 flags (bit 0 selected, bit 1 leader chosen);
  - members at +0x14C + n×0x20 (+4 char id, +5 colour, +0x10 bit 7 leader), HP u16 at +0x154 + n×0x20 (0x70 full),
    visible HP +0x156, stun +0x158;
  - per-combo value at +0x48.
- **Pads:** `g_9bea20` + side×0xC: +0 held, +2 press edge, +4 previous, +6 repeat (Start 0x8, △ 0x1000, ○ 0x2000,
  × 0x4000, □ 0x8000).
- **Globals:**
  - game mode `g_gameMode` 0x9E9780; human/play-sides mask 0x9BDB10;
  - task list 0x9AFFD0 + prio×8 (task +8 fn, +0x10 data, +0x22 name);
  - practice options from 0x9CB240 (CONTROL at +0, owner pad 0x9E9748, edited side 0x9E9730);
  - unlock mask `g_9bec80` (ids 0x21–0x27 → bits 0–6, 0x29–0x2F → bits 7–13), challenge flags 0x9BEC50.
- **Director (scripted HUD):**
  - slots at 0x1DCC410 + (base + id)×20, base from 0x1DCF028 + group×4;
  - slot +0xA is a *pause* flag;
  - sprites are registered in 0x1DC9410 (0x200 × 0x18, +0xC visible byte).
- **Save file** (169,400 bytes):
  - built by 0x2FD4A0, read by 0x2FD760;
  - the block map runs to RAM 0x9BF240 / 0x9BEF90 / 0x9BECE0 / 0x9CB288 / 0x9CB290 (2 × 49 replay records of 0x4B2) /
    0x9BEC50 / 0x9BEC80 / 0x9BEC40;
  - four quarter byte-sums at the start.
- **Files:** `\DATA\LOGO\LOGO0x.DAT` are raw 640×512 RGBA8888 in 5×4 tiles of 128×128, alpha 0x80 = opaque.

These go into struct work (`include/*.h` member comments) as `likely`, citing the source. They come from runtime observation
and should be confirmed against our code before a field is named `confirmed`.

## 2. kofxi-international: formats it touched

- **File table in the executable:** a static table of (path, first sector, sector count). The game finds every file through
  it; no ISO9660 lookup. Slots 873–890 named network IRX modules that nothing asks for, so the patch reuses them for new
  files. This is worth recovering as a struct (each entry is a fixed-size path plus two numbers).
- **Message files `.MES`:**
  - win quotes: 611 entries, picked per language;
  - text is 16-bit words with 0x2000 as a line break; the message buffer is at `g_9bd510`;
  - the picker asks for `MESWINS.MES` (Spanish, language 2) and `MESWINE.MES` (English, language 1), which the JP disc
    lacks; the Japanese file is the only one present.
- **Fonts:**
  - an LZ-packed Latin font page (`font24s.lz`) with a separate cut table (`FONTC24S.BIN`, one glyph rect per code);
  - the texture entry is `g_9bd530`, the buffer handle `g_9bd520`;
  - the Latin path freed its buffer too early (a real game bug, fixed by the patch);
  - the `.lz` packing was first decoded by Melody-Yoshi's KOF XI converter.
- **Menus:**
  - label art lives in `SPR00.GRC` pages (labels drawn as rects from texture slots);
  - GAME OPTION's row count and EXIT index are immediates in the 0x3317FC–0x331B04 code;
  - its launch, params and labels tables are `g_3d1850`, `g_3d1e78`, `g_3d1a60` (8 entries each).
- **Cutscenes:** `\DATA\DEMO\*\*.BIN` carry subtitles in three language blocks (Japanese, English, Spanish) with offsets in
  a header. The disc holds an abandoned Latin-American Spanish script from the Atomiswave release.
- **Stages:** `BG\ST_xx_DT.PK`, `BG\BGxx.BIN/.BCC` layout data and `BG_BIN\KOF_xx.BIN` textures. Stage 7/8 mirror-half
  x rules live at 0x151748–0x1517F4.
- **HOW TO PLAY:**
  - present in code, switched off by the operator bit (our `SETF_6`);
  - `scene_HowTo` (0x329840) loads `HOW_*.LZ` and `.Mdp` movies the PS2 disc lacks;
  - `gfx_loadTextureStub` (0x19F360) is an empty `jr ra` in the port (the arcade's texture register).

## 3. Hidden menu entries and debug leftovers (our own search)

**Practice SELECT BUTTON: cut entries past the count (the "Time Release" pattern).**
- The menu input (`src/fun_003383d0.c`, case 10) offers `g_3d2f20[ACTION]` entries from the code list `g_3d2ef0[ACTION]`.
- The names are `g_3d2dd0` (20-byte entries): 0 APPROACH, 1 RESTART, 2 SKILL LIST, 3 COMMAND, 4 COMMAND CLEAR,
  5 COMMAND EDIT.

| ACTION | code list | count | offered | hidden past the count |
|---|---|---|---|---|
| 0 | 0,1,2,3,4,5 | 3 | APPROACH, RESTART, SKILL LIST | COMMAND, COMMAND CLEAR, COMMAND EDIT |
| 1–10 | 1,2,3,4,5 | 2 | RESTART, SKILL LIST | COMMAND, COMMAND CLEAR, COMMAND EDIT |
| 11 (COMMAND) | 1,2 | 2 | RESTART, SKILL LIST | — (oA 0 is special-cased to 1/2) |

- The SELECT handler (`FUN_0033b1a0`, parked) has cases for codes 0–2 only. Codes 3–5 fall to its common exit, so the
  feature behind them is gone; only the names and list slots remain.
- Vans and ATG both reuse slot 3 by raising the counts by one.
- The command editor's confirm prompts ("COMMAND SORT?", "COMMAND ALL CLEAR?", "CHANGE DEFAULT COMMAND?", …) are *not* dead.
  `practice_menuOverlayTask` indexes `g_3d2f90[cursor]` in 32-byte entries; rows 0–3 are a "0" placeholder.
- The other per-ACTION lists (`g_3d2e90`/`g_3d2ec0`, `g_3d2f40`/`g_3d2f78`) and the fixed counts (CONTROL 3, ACTION 12,
  GAUGE 4, STAGE 18, …) offer every entry.

**Other disabled features:**
- **HOW TO PLAY** (above): reachable only with `g_settings.flags & SETF_6`, which the defaults never set.
- **`g_9ba210` is a debug flag word:**
  - bits 0–6 make single locked characters available (`menu_isCharaUnavailable`, and the "any unlocked" test
    `FUN_00131cd0`);
  - bit 0x80 allows the same character twice in a team (Mad Gear calls it "PS SAME");
  - our code only clears it (`side_resetDamageState`) and nothing sets it, so it's a removed debug menu's switch.
  - Suggested name: `g_debugFlags`, with the bits as defines.
- **Scene labels:** `scene_setLabel` copies 15 characters into `g_92f7a2` and nothing we've decompiled reads it back.
  "DEBUG RANKING" (`scene_AttractRanking`) and "LEADER SEL DEBUG" (`scene_AttractLeaderSel`; the normal path uses
  "LEADER SELECT") are development scene names, never displayed.
- **Unused data:**
  - `PACK\FIGHTA.BCC` and `\NF\CONFIG.INI` are only reachable through tables;
  - LOGO05.DAT is on the disc and unused (Mad Gear).

Method: every ASCII string ≥ 4 bytes in the data was checked for `lui`/`addiu` and pointer references
(3,957 strings, 419 with no direct reference). Most of those are array members indexed from a base, network-library
messages, or SDK leftovers.

## 4. Persona 4 (b210): CodeWarrior techniques we lack

Their compiler is b210, ours b198. Each item needs a test on b198 (scratch file or a parked row) before it goes into
MATCHING-TIPS.md as ours. "Read from b210" items can be checked against the b198 native source (`~/re/prior-art/mwcc-decomp`,
e.g. `FunctionCalls.c`).

| # | Technique (their evidence) | Ours today | Use |
|---|---|---|---|
| P1 | **Argument materialisation** (read from b210 `FunctionCalls.c`, 22 probes):<br>- arguments load left to right in *parameter* order;<br>- arguments containing a call (or an inline helper with a body) are evaluated first and parked in saved registers;<br>- a memory argument emits only its base early, the load at its slot;<br>- a narrowing lvalue is hoisted unless the parameter has the same narrow type;<br>- stack args (slot 9+) are stored first.<br>Wrong load order means the *prototype* order or type is wrong. | group L only has examples | group L rows; check against b198 `FunctionCalls.c` |
| P2 | **Operand cost rule** (`SelectBinaryOperandsForPCode`): the left child is evaluated first unless right cost > left cost + 2. Swapping operands moves register fields, not evaluation order; to move order, make one side heavier (e.g. an extra `(u8)` cast) | not known | A/E rows where load order inside one expression is wrong |
| P3 | **`slt $at` vs `$vN` grid**:<br>- `<`/`>=` use `$vN` exactly when the branch is `bnez`; `<=`/`>` always use `$at`;<br>- `x >= K` ↔ `x > K-1`, plus operand swap (`a < b` → `b > a`);<br>- per comparison, never global. | one section ("Byte range check uses at") | group J (slti destination) |
| P4 | **Commutative `addu` levers**: a named temp for the scaled index; a pointer-typed base with an array index; an inline pointer copy `(m = p)->a[i]`; the comma copy `(0, p[i].u).m` for load order | partly (operand order group A) | group A |
| P5 | **`add.s` operand order**: `x += c` puts the variable first; assigning to a *different* (even dead, same-register) variable puts the constant first | not known | float rows (group H/F) |
| P6 | **Scalar-copy macro for float aggregates**: four temporaries declared `w, z, y, x`. It suppresses `lq`/`sq` on globals and rotates the load order through pointers | not known | GS/vector copies (group B) |
| P7 | **Shared-tail recipe**: a separate work variable, `result = work` at the end of every arm, one `return`. The tell: a `return` inside an arm fixes targets but adds `move` + `b`. The converse (duplicated suffixes) is also physical | partial ("Control-flow idioms") | group D (ties in with the delay-slot rule: one join block = one predecessor count) |
| P8 | **Redundant signed guard before a bounded switch** (`if (x >= 0) switch (x)`) keeps a retail `bltz` | not known | group D |
| P9 | **Native signed `/` and `%`** instead of hand-written rounding sequences; `-v` vs `(-1 * v)` changes the multiply operand order | already in round 2 (R08/S08), untested | float/int division rows |
| P10 | **Signature census**: before permuting, search the matched corpus for the residual's normalised instruction signature; a hit is a sibling whose source shape transfers | we have fnstat/siblings by structure, not by residual | a cheap tool on our 2,783 matches |
| P11 | **Permuter seeding**: the permuter is limited by its seeds more than by time. Reseed from every compiling attempt; the AST engine needs `pycparser` (it never ran for them until installed); 1,200 s per seed found what 200–300 s missed | our parked permuter: 30 min / 2 h turns | check that our permuter's AST mode is actually active |
| P12 | **A MATCH can name the wrong global** (relocations masked per function) | covered: we verify the linked image | — |
| P13 | **Wrong function window** (a function starting with `b` into an unreferenced entry) | ran their detector on our queue: **0 candidates** | — |
| P14 | **`lw` before `sd $ra` prologue**: they found no MWCC version or flag that produces it; treat as a floor | — | if a parked row shows it, park it as a floor |

## Plan

1. **Renames** (human or naming tier, outside a batch; `fn.py rename` refuses during one):
   - `actor_getSide` → `actor_getOpponentSide`, then re-read its callers;
   - `practice_overrideActivationLevel` → `practice_forceCounterHitType`;
   - `g_9ba210` → `g_debugFlags`; `s_404658` → a mode-table name;
   - the unnamed functions in §1 as `likely`.
2. **Queue the save/options pocket** 0x2FD030–0x2FDE60 (17 functions now labelled library). That means a `classify.py`
   override plus a re-split, so it waits until no batch runs.
3. **Struct work:** feed the character-struct, collision-box, team, pad, Director and save-file facts into `include/*.h`
   comments (`likely`, credited). Recover the file table as a struct.
4. **b198 checks** of P1–P8 on scratch files, then on the matching group's parked rows (CPU first, like round 2). P1 and
   P2 can be read straight from the b198 native source.
5. **Docs:** MATCHING-TIPS gets the techniques that hold on b198. PARKED-GROUPS J gets the slt grid and A the `addu` levers,
   after testing.
