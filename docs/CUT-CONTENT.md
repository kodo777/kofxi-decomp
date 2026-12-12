# Cut and disabled content (JP SLPS-25660 v1.03)

What the shipped executable still contains but never offers. Found while comparing with the community patches (Mad Gear
Edition by ATG, kofxi-international by Vans; docs/PRIOR-ART-3.md) and by our own search of the menu tables and strings.
Every item is backed by our matched code (file named) or by the ELF bytes; "their" findings are marked and credited.

## 1. Practice SELECT BUTTON: COMMAND, COMMAND CLEAR, COMMAND EDIT

The practice menu's SELECT BUTTON row works like this:
- it offers `g_3d2f20[ACTION]` entries from the code list `g_3d2ef0[ACTION]` (menu input `src/fun_003383d0.c`, case 10;
  ACTION is `g_practice.o1`, the chosen code `g_practice.oA`);
- the names are `g_3d2dd0`, 20-byte entries: 0 APPROACH, 1 RESTART, 2 SKILL LIST, 3 COMMAND, 4 COMMAND CLEAR,
  5 COMMAND EDIT.

| ACTION | code list | count | offered | in the list but past the count |
|---|---|---|---|---|
| 0 | 0 1 2 3 4 5 | 3 | APPROACH, RESTART, SKILL LIST | COMMAND, COMMAND CLEAR, COMMAND EDIT |
| 1–10 | 1 2 3 4 5 | 2 | RESTART, SKILL LIST | COMMAND, COMMAND CLEAR, COMMAND EDIT |
| 11 (COMMAND) | 1 2 | 2 | RESTART, SKILL LIST | — (code 0 is special-cased to 1 or 2) |

- The SELECT handler `practice_handleSelectButton` (0x33B1A0, parked; `nonmatching/fun_0033b1a0.c`) has cases for 0, 1
  and 2 only. Codes 3–5 fall through to its common exit, so nothing runs for them.
- The command record/edit feature survives elsewhere: the COMMAND row of the menu, and the command editor overlay with its
  confirm prompts ("COMMAND SORT?", "COMMAND ALL CLEAR?", "CHANGE DEFAULT COMMAND?", "COMMAND CHANGE?", "COMMAND NO
  CHANGE?").
  - The prompts are `g_3d2f90`, 32-byte entries indexed by the editor's cursor in `practice_menuOverlayTask` (0x33C9C0);
    rows 0–3 are a "0" placeholder.
  - They are live, not cut.
- So what was cut is the *SELECT button shortcut* to those functions, the same pattern as the Atomiswave "Time Release"
  menu item past its declared count.
- Both community patches reuse slot 3 by raising the counts at 0x3D2F20 by one: Vans for HIT BOX (renaming "COMMAND"),
  ATG for QUICK RESET.

Checked and *not* hiding anything: the GUARD-style lists (`g_3d2e90` / counts `g_3d2ec0`), the `g_3d2f40` / `g_3d2f78`
lists, and the fixed counts (CONTROL 3: CPU/PLAYER/WATCH, ACTION 12, GAUGE 4, STAGE 18).

## 2. HOW TO PLAY (the arcade's pre-select demonstration)

- The scene is in the port: `scene_HowTo` (0x329840).
- It's gated by bit 0x40 of `g_settings.flags` (`SETF_6`, include/settings.h): the operator's How-to-Play switch, tested by
  the scene 0x300 callback.
- The default settings never set it, so arcade mode always goes straight to `scene_CharaSelect`.
- It can't simply be switched on (Vans, kofxi-international):
  - the disc lacks the `HOW_*.LZ` pictures and the `HowToPlay_?_Movie.Mdp` movies;
  - the texture register `gfx_loadTextureStub` (0x19F360) is an empty `jr ra` in the port;
  - one director state frees the load buffers the arcade had copied to texture memory.

## 3. Debug flag word `g_debugFlags` (0x9BA210)

- **Bits 0–6:** each makes one locked character available. `menu_isCharaUnavailable` clears "unavailable" when the bit
  is set; `FUN_00131cd0` counts them as unlocked.
- **Bit 0x80:** skips the "already in this team" check, so the same character can be picked twice (Mad Gear calls the
  bit "PS SAME").
- **Writes:** only `side_resetDamageState` (0x175EB0) writes it, and only to clear it. No code sets a bit.
- So the switches survive and the debug menu that set them was removed (or set them by memory poke).

## 4. Development scene labels

`scene_setLabel` copies up to 15 characters into `g_92f7a2`, and nothing we have decompiled reads that buffer. Two scene
names are plainly debug:

| Label | Set by | Note |
|---|---|---|
| `DEBUG RANKING` | `scene_AttractRanking` (0x130000) | the attract-mode ranking scene's name |
| `LEADER SEL DEBUG` | `scene_AttractLeaderSel` (0x1346C0) | the attract demo's leader select; the normal path uses "LEADER SELECT" |

They were probably shown by a debug overlay in the development build.

## 5. Smaller leftovers

- **File table:** `\NF\MODULES\*.IRX` and `\NF\CONFIG.INI` entries for the cut network mode (the network library itself
  is at 0x20ED00–0x2FC490).
  - Vans reuses 18 of these slots, which nothing looks up any more, for new files.
- **Spanish script:** a Latin-American Spanish script from the Atomiswave release is on the disc, switched off (Vans).
  - The message-file picker still asks for an English (language 1) and a Spanish (language 2) win-quote file that the JP
    disc doesn't have.
  - The language byte is `g_settings.b07` (0x92F35F).
- **Logos:** `\DATA\LOGO\LOGO05.DAT` is on the disc; the logo player `gfx_playLogoSequence` stops at LOGO04 (ATG).
- **Strings:** 419 of the 3,957 data strings have no direct reference. Most are entries of arrays indexed from a base,
  network-library or SDK messages; none else names a game feature.

## How to look for more

- Practice-style menus keep (list pointer, count) pairs: compare each list's length with its count.
- `menu_moveCursorLeftRight` / `menu_moveCursorUpDown` / `menu_moveCursorByTable` calls show the count each menu uses.
- For strings, a reference count of zero means nothing unless the string is not inside an indexed array.
  The scan used here (lui/addiu pairs and pointer words per string) is described in docs/PRIOR-ART-3.md §3.
