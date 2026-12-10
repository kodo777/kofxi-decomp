# Float audit: which float code touches gameplay, and where PS2 FPU behaviour matters (2026-12-10)

Report only; nothing in src/ changed. Numbers from `scripts/fpu_census.py` (FPU instructions in the *original* code of every game
queue row, so unmatched rows count too; `build/floataudit/fpu_functions.tsv`) and `scripts/fpu_roundcheck.py`. Function bodies were
read in src/.

## Summary

- **Scope**: 314 of 3027 game functions use the FPU. Fight-state positions and velocities are **integer 16.16 fixed point**
  (`posX << 16 | posFracX`, `actor_stepMoveVector`), so movement itself is not float.
- **Floats do decide gameplay values** in:
  - **damage**;
  - **random rolls** (damage variance, AI decisions and wait frames, bullet and object script randomness);
  - **homing projectiles**;
  - **hitbox scaling**;
  - jump velocity and distance tests (both are exact).
- **Two numeric regimes live side by side**:
  1. **EE single-precision FPU** (`add.s mul.s div.s madd.s cvt.w.s`): not IEEE. It rounds toward zero, has no Inf/NaN/denormals, and clamps to ±max on overflow and divide-by-zero.
  2. **Software double from libgcc** (25 game functions; the double helpers at 0x1224c0-0x123140): plain IEEE double, round-to-nearest.

  `rand_unitFloat` itself is `(float)(rng % 1000000) / 1000000.0` through the software double. A PC reproduces regime 2 exactly but regime 1 only with care.
- **The main risk is rounding mode, not Inf/NaN.** With a PC's default round-to-nearest, **0.47% of damage calculations come out one point different** (modelled, below). The ×20 and ×30 random rolls differ on 6 and 2 of every 10⁶ RNG values. Running game single-float code with SSE in round-toward-zero mode removes this in the model. That mode must not leak into the soft-double paths.

## 1. Gameplay vs rendering, by subsystem

| Prefix | Funcs | Role of the floats | Gameplay? |
|---|---|---|---|
| `actor_` | 18 | damage (`actor_calcAttackDamage`, `getComboDamageScale`, `getHealthDamageScale`, `calcAttackParam9Loss`, `scaleDamage` soft-double), hitbox overlap scale (`testBoxOverlap`), jump velocity (`loadJumpVelocity` ×0.67/1.5/1.6), push (`applyPush`, `runPushChecks`), distance (`getOpponentDistanceX`, `isPastOpponentOffsetX`), cmd gauge cost (`payCmdGaugeCost`) | **yes** |
| `com_` | 15 | AI VM: every random decision (`rollDecision`, `pickWeightedChoice`, `rollGround/AirScriptClass`, `tryRandomDirection`, `chooseShiftPartner`, `checkRandomCond`, `startRandomOp`), wait frames (`getScriptWaitFrames` ×30), range bands (`getThreatRangeBand`, `updateRangeZone`, `checkRangeOpDone`) | **yes** |
| `bullet_` | 41 | projectile scripts: homing (`initHoming`, `updateHoming`, `cmd*Homing*`: angles, `sqrtf`, `madd`), random vars/jumps/spawns (`cmd*Random*`), offsets and box tests (`cmdJumpIfOpponentBoxOverlap`, `cmdJumpIfOffsetInRange`), edge branches | **yes** (projectiles hit) |
| `side_`, `rand_`, `challenge_`, `pause_`, `practice_` (soft double) | 8 | route event pick; RNG to float; challenge timer judge; training dummy actions | **yes** (side/rand/challenge); pause shows only |
| `obj_` | 14 | object/effect scripts: same random ops as bullets (`scriptOp*Random*`), spawn areas | mostly visual objects; **check** which obj tasks can hit |
| `cam_` | 3 | scroll step/priority, eye position | **check**: the camera bounds the fighters (screen edges) |
| `stage_` | 22 | parallax, node transforms, alpha animation, culling (`isBoxCulled`, 32 compares), weather particles, shake, panels | rendering (`stage_buildRandomOrder`: stage choice order) |
| `gfx_`, `fx_`, `director_`, `result_`, `hud_`, `aft_`, `spriteop_`, `menu_`, `scene_`, `snd_`, `math_` | 108 | sprites, depth, effects, cut-ins, results screen, HUD, sound pan; math helpers used by both | rendering/sound (math: depends on caller) |
| unnamed `FUN_` | 80 | 53 parked, 14 deferred, 8 matched; 48 below 0x1A0000 (actor/bullet/effect neighbourhood), 27 above 0x300000 (stage/director) | **unclassified**: needs naming before it can be judged |

## 2. Where PS2 FPU behaviour can change results

### Rounding (the real one)

The EE FPU rounds every single-precision operation toward zero. A PC rounds to nearest. With `(int)` truncation right behind a product, a result that lands just under an integer on the EE but rounds up to exactly that integer on a PC changes the integer by one.

- **Damage**:
  - The formula: `v = (short)(int)((float)s1 * (g * (f * ((float)(tbl + rnd) / 100.0f))))` (actor_calcAttackDamage).
    - `g` is the health scale (1.0 / 0.75 / 0.5 at 40% / 15% health; table g_c1f0_*).
    - `f` is the combo scale `(100 - (25 + 5·(hits/2))) / 100` from the 3rd hit on.
    - `rnd` = `(int)(9.0f * rand_unitFloat()) - 4`.
  - The model computes every step in both modes, for s1 1..399, tbl+rnd 56..144, 28 combo factors and 3 health scales: **14,043 of 2,982,924 cases (0.47%) differ by one point**. Example: s1 = 100, tbl+rnd = 56, no scaling: PC 56, PS2 55 (0.56f is just below 0.56).
- **Random rolls** `(int)(K * rand_unitFloat())`, checked exhaustively over all 10⁶ RNG values (`fpu_roundcheck.py`):

  | K | Different RNG values (of 10⁶) |
  |---|---|
  | 2, 5, 9, 11, 16, 48, 255, 256 | 0 |
  | 20 | 6 (n = 350000: PC 7, PS2 6) |
  | 30 (`com_getScriptWaitFrames`) | 2 |

  Script ops multiply by `(float)(hi - lo)` from the data (bullet/obj `*Random*`, `practice_`), so K is arbitrary there.
- **Jump velocity**: `short × 0.67f / 1.5f / 1.6f` differs for **no** 16-bit input. A constant such as `0.7f` would differ for 10% of inputs, so each constant needs its own check.
- **Exact under any rounding**: the gauge cost (`112 × quarters`), the AI decision roll (`256.0f × x`, a power of two), and distances (`fabsf` of a short difference).
- **Depends on data**: hitbox overlap multiplies box offsets and sizes by per-actor float scales (`g_9bd0d8`, `g_9bd158`, `g_9bd0d0`, `g_9bd150`; Actor `scaleX`) and truncates to short. Exact while the scales are 1.0 or powers of two; the values in play are to be read in PCSX2.

### Divide by zero, Inf, NaN

- The EE gives ±max-float for x/0 (and sets a flag), never Inf or NaN. `cvt.w.s` of a huge value saturates on the EE but gives 0x80000000 on x86.
- **Found**: `math_vectorAngleDeg(x, y)` divides `|y| / |x|` unguarded. A homing bullet exactly above or below its target (dx = 0) gives max-float on the EE and Inf on a PC; dx = dy = 0 gives NaN on a PC. The angle then feeds `atanf` and the homing compares. `bullet_updateHoming` guards its own `dx / w` against w == 0.
- Other `div.s` sites in gameplay (`payCmdGaugeCost` /4, `getComboDamageScale` /100, `calcAttackParam9Loss`, `math_wrapDegrees`) divide by constants.
- **Denormals**: no gameplay magnitude comes near them.
- **Overflow clamping**: none expected.

### Library maths and accumulator ops

- `atanf` (FUN_0011a828, SDK libm, GCC-built), the sin/cos tables and `sqrtf` are the PS2's own code. A PC's libm gives different last bits. The port must use the PS2 algorithms, decompiled or reimplemented, not the host libm.
- `madd.s`/`msub.s` (EE multiply-accumulate through ACC) appear in homing, parallax and node transforms, and 170 times in unnamed functions. A PC fused multiply-add rounds once, separate ops round twice; which one the EE matches needs a PCSX2 or hardware check per site. Only homing is gameplay.

## 3. What this means for a port (and for the statcheck)

1. **Compile game C with SSE scalar float** (`-msse2 -mfpmath=sse` on i386; never x87, which uses extended precision). Run with MXCSR set to round-toward-zero plus FTZ/DAZ. In the model this makes the single-precision results equal the EE's (damage 0 differences instead of 0.47%).
2. **Keep IEEE round-to-nearest for the 25 software-double functions** (callers of the helpers at 0x1215e8-0x123140: FUN_0019c130, FUN_0019f060, FUN_00205960, FUN_0020aa20, FUN_0020ebb0, FUN_00302f50, FUN_003034b0, FUN_00304290, FUN_003046e0, FUN_003112f0, FUN_00313590, FUN_00353890, actor_flushDrawQueue, actor_scaleDamage, challenge_updateDummy, gfx_drawPrimCircle, gfx_drawPrimQueue, gfx_queueScaledSprite, math_sinAngle16, practice_applyDummyAction, rand_unitFloat, scene_GalleryPlayDemo, stage_selectForFight, sys_getFrameElapsedMs, sys_getTimeMicros). Either switch MXCSR around them, or implement the libgcc double helpers with a soft-float library. In RZ mode the PC's double ops would round toward zero too, and `rand_unitFloat` would drift.
3. **EE edge semantics**: divide (x/0 → ±max), `cvt.w.s` saturation and min/max clamping go in a few inline helpers used at the sites above, starting with `math_vectorAngleDeg`.
4. **Reference settings**: PCSX2's EE rounding defaults to "chop" (toward zero) with normal clamping. Use those for statcheck recordings. PCSX2 is itself an emulation of the EE FPU, so any mismatch statcheck finds in the sites above should be checked on hardware before the port is "fixed" to match the emulator.
5. **Statcheck fields for floats**: HP after each hit (catches the damage rounding), AI wait counters and decision results, bullet positions and velocities, hitbox overlap results.
