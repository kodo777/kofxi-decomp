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
  2. **Software double** (25 game functions; the double helpers at 0x1224c0-0x123140, fp-bit style: `fptodp`, `dpdiv`, `dptofp`).
     **Corrected 2026-12-13:** these round toward zero too and flush denormals to zero (section 4). They are not IEEE round to
     nearest, as this audit first said.

  `rand_unitFloat` itself is `(float)(rng % 1000000) / 1000000.0` through the software double.
- **The main risk is rounding mode, not Inf/NaN.** With a PC's default round-to-nearest, **0.47% of damage calculations come out one point different** (modelled, below). The ×20 and ×30 random rolls differ on 6 and 2 of every 10⁶ RNG values. Running the game's float code with SSE in round-toward-zero mode removes this in the model. Since 2026-12-13 that means the
  soft-double paths too: they round toward zero as well (section 4).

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
- **Random rolls** `(int)(K * rand_unitFloat())`, checked exhaustively over all 10⁶ RNG values (`fpu_roundcheck.py`). The
  table was recomputed on 2026-12-13 with `rand_unitFloat` truncating, as the PS2 does (section 4). The first version modelled it
  rounding to nearest and gave 6 and 2 for K = 20 and 30.

  | K | RN host (a naive PC port) | Old port rule (single float RZ, soft double RN) |
  |---|---|---|
  | 2, 9, 11, 16, 48, 256 | 0 | 0 |
  | 5 | 4 (n = 200000: PC 1, PS2 0) | 4 |
  | 20 | 16 (n = 50000: PC 1, PS2 0) | 10 |
  | 30 (`com_getScriptWaitFrames`) | 8 (n = 100000: PC 3, PS2 2) | 6 |
  | 255 | 6 (n = 200000: PC 51, PS2 50) | 6 |

  The cases are the round fractions. For example, n = 200000 gives x = 0.19999999 on the PS2 (0.2 truncated), so 5x < 1. A host
  that rounds toward zero everywhere gives the PS2's value for all n (the product and both helpers are correctly rounded RZ).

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
- **Exponent 255** (2026-12-22): on the EE an operand with exponent 255 is an ordinary number up to (2-2^-23)*2^128, and
  Fmax is 0x7FFFFFFF; on x86 the same bits are Inf/NaN. scripts/mipsdiff/ee.py now models it (docs/PORT.md 'Verifying
  attempts'). A site where real game state holds such a value needs a PORT_ mark in the port; mipsdiff found 0xFFFFFFFF at
  0x3142C0 (FUN_00314180) and 0x31468C/0x3148F8/0x314910 (FUN_003145A0) only on a state that did not belong to the call: on
  call-time state neither function reads one. No PORT_ mark needed so far.

### Library maths and accumulator ops

- `atanf` (FUN_0011a828, SDK libm, GCC-built), the sin/cos tables and `sqrtf` are the PS2's own code. A PC's libm gives different last bits. The port must use the PS2 algorithms, decompiled or reimplemented, not the host libm.
- `madd.s`/`msub.s` (EE multiply-accumulate through ACC) appear in homing, parallax and node transforms, and 170 times in unnamed functions. A PC fused multiply-add rounds once, separate ops round twice; which one the EE matches needs a PCSX2 or hardware check per site. Only homing is gameplay.

## 3. What this means for a port (and for the statcheck)

1. (Superseded 2026-12-28: the port builds all game C with PS2-exact floats, port/ps2rt/eefloat.c; docs/PORT.md 'Exact floats'.)
   **Compile game C with SSE scalar float** (`-msse2 -mfpmath=sse` on i386; never x87, which uses extended precision). Run with MXCSR set to round-toward-zero plus FTZ/DAZ. In the model this makes the single-precision results equal the EE's (damage 0 differences instead of 0.47%).
2. **The 25 software-double functions round toward zero too** (corrected 2026-12-13; section 4). They are the callers of the
   helpers at 0x1215e8-0x123140: FUN_0019c130, FUN_0019f060, FUN_00205960, FUN_0020aa20, FUN_0020ebb0, FUN_00302f50,
   FUN_003034b0, FUN_00304290, FUN_003046e0, FUN_003112f0, FUN_00313590, FUN_00353890, actor_flushDrawQueue,
   actor_scaleDamage, challenge_updateDummy, gfx_drawPrimCircle, gfx_drawPrimQueue, gfx_queueScaledSprite, math_sinAngle16,
   practice_applyDummyAction, rand_unitFloat, scene_GalleryPlayDemo, stage_selectForFight, sys_getFrameElapsedMs and
   sys_getTimeMicros.
   - The same MXCSR setting as item 1 (round toward zero, FTZ, DAZ) covers them, and needs no switching around them.
   - Plain host doubles reproduce divide, multiply and the conversions this way.
   - Add and subtract match only if fp-bit keeps a sticky bit when it aligns the operands. That is not checked in this
     build's code yet.
   - The earlier advice (round to nearest inside these functions) was wrong. It would have put `rand_unitFloat` 1 ulp high
     whenever rounding goes up, which is about half the time.
3. **EE edge semantics**: divide (x/0 → ±max), `cvt.w.s` saturation and min/max clamping go in a few inline helpers used at the sites above, starting with `math_vectorAngleDeg`.
4. **Reference settings**: PCSX2's EE rounding defaults to "chop" (toward zero) with normal clamping. Use those for statcheck recordings. PCSX2 is itself an emulation of the EE FPU, so any mismatch statcheck finds in the sites above should be checked on hardware before the port is "fixed" to match the emulator.
5. **Statcheck fields for floats**: HP after each hit (catches the damage rounding), AI wait counters and decision results, bullet positions and velocities, hitbox overlap results.

## 4. The soft double rounds toward zero (2026-12-13)

**What was seen.** fnstat batch 20261213-134712 captured `rand_unitFloat` five times. In all five, PCSX2 returned the value our `rz`
run gives. The `rn` run, and the old port rule (`mx`), came out 1 ulp higher every time. That contradicted the offline "exact model"
(rn and mx 200 of 200), which had assumed the soft double is IEEE round to nearest.

**Where they diverge: the library, not PCSX2.**
- `rand_unitFloat` (0x19F120) runs `mfhi` (the remainder), then `cvt.s.w` on the FPU. That is exact, since the value is below 2^24.
- Then three software helpers, all integer code:
  - `fptodp` (0x1224C0): float to double, exact;
  - `dpdiv` (0x122C28): the divide;
  - `dptofp` (0x123048): double to float.
- They are gcc's fp-bit shape: unpack to a fraction with guard bits, operate, pack. The packers decide the rounding:
  - **`pack_f` (0x122380)** shifts the guard bits away (`srl $t5, $t5, 7`) and never adds a rounding constant;
  - **`pack_d` (0x122598)** does the same (`dsrl $t4, $t4, 8`);
  - both flush an underflowing result to zero (exponent below the normal range: fraction 0).

  So divide and narrowing both **round toward zero**, with **denormals flushed**. This looks like fp-bit built with its
  round-toward-zero option, matching the EE FPU, but which configuration it was is a guess.
- **Checked by hand on all five captures.** From the RNG state in the before-image, x = rng % 10⁶. Round-toward-zero of x/10⁶ to
  float gives exactly PCSX2's result, and round to nearest gives 1 ulp more:

  | x | PCSX2 | RZ | RN |
  |---|---|---|---|
  | 247572 | 3E7D8383 | 3E7D8383 | 3E7D8384 |
  | 457033 | 3EEA003A | 3EEA003A | 3EEA003B |
  | 804669 | 3F4DFEC9 | 3F4DFEC9 | 3F4DFECA |
  | 795726 | 3F4BB4B2 | 3F4BB4B2 | 3F4BB4B3 |
  | 921566 | 3F6BEBBF | 3F6BEBBF | 3F6BEBC0 |

**Real PS2 or PCSX2?** The port should follow the real PS2. On this path the two cannot differ: the helpers are integer
instructions, which PCSX2 runs bit-exactly, and the only FPU step is an exact conversion. So PCSX2 is a faithful witness here, and
the PS2 rounds toward zero. It is different for code on the EE FPU (`add.s`, `mul.s`, `div.s`, `madd.s`, clamping). There PCSX2
emulates the FPU with its own rounding and clamp settings, so a disagreement with our model should be checked on hardware before the
port follows PCSX2 (section 3, item 4).

**Consequences.**
- **The port rule is simpler:** round toward zero with FTZ/DAZ for all game float code, single and double.
- **fnstat's verdict mode is now `rz`.** `mx` stays in the report as "old rule", to show where it would have gone wrong.
- **The random-roll table above** was recomputed with this model.
- **The damage model's 0.47%** is unchanged: it does not depend on how `rand_unitFloat` rounds, since the variance is an integer
  from `(int)(9.0f * x)`, and K = 9 has no differing n either way.

**The other two DIFFERENTs of that batch were not FPU effects.**
- `actor_getOpponentDistanceX`, a0 = 0x215 (side 1, member 1): own X 479, the opponent's point actor 576, so PCSX2 gave 97. The
  harness gave 0.
- `actor_getHealthDamageScale`, a0 = 0x225 (side 1, member 2): HP 42, so 100·(42/112) = 37.5 is below 40 and PCSX2 gave 0.75.
  The harness gave 1.0.
- Both callees are matched C that leans on MIPS register pass-through. `side_getOpponentPointTask(void)` and
  `actor_getHealthDamageScale(void)` use the a0 their caller left, and `actor_getOpponentSide` is declared void although its caller
  uses v0. In the i386 harness those values were garbage, so it measured an actor against itself and read a full-health member.
- With the values passed explicitly (scripts/fnstat/passthrough.tsv), both match. Every float step in them is exact (37.5 and
  |dx| = 97), with no denormals or Inf, and `math_fabsf`'s -0 for 0 converts to 0. So no FPU quirk is involved. Details:
  docs/PORT-STATCHECK.md.

## 5. Real hardware (2026-12-28)

The real-hardware harness (docs/PORT.md 'Real-hardware float test harness'; SCPH-50000) ran every FPU op on edge values and
sweeps. What it shows for the rules above, each **hardware-confirmed** or **corrected**:

- **cvt.w.s, cvt.s.w** (truncation, saturation) and **the soft double** (all 2012 records): hardware-confirmed.
- **Exponent 255 is an ordinary number; results >= 2^129 saturate to +-0x7FFFFFFF; denormal operands read as signed zero;
  x/0 gives +-Fmax:** hardware-confirmed (PCSX2 differs: it clamps to 0x7F7FFFFF).
- **"Every single-precision operation rounds toward zero": corrected.** Only in part:
  - add/sub (and the add of madd/msub): the smaller operand keeps **one guard bit** after alignment, the rest is dropped (no
    sticky bit), then the sum is truncated. When opposite signs lose bits in alignment, the result is one ulp larger in
    magnitude than the exact sum truncated: 27% of random VU lanes; a host in round-toward-zero gives the exact-sum result,
    so it is one ulp off there.
  - mul: the truncated exact product, or **one lower**, the latter only when the bits below the result's last bit are under
    about 2^-8.5 ulp, exact products included (145 of 101292 lanes). Not commutative (`1.0 * x` can lose a bit, `x * 1.0`
    cannot). No exact model.
  - div, sqrt: the truncated exact result, or **one higher** (div 250 of 1184 edge records, sqrt 260); rsqrt one lower or
    higher. Neither truncation nor round-to-nearest fits. No exact model.
- **-0 + -0 = -0** (and for negative denormals read as -0): corrected (the earlier model gave +0).
- **min.s/max.s** compare the raw bits as sign-magnitude integers (a denormal beats 0, +0 beats -0): corrected; the "min/max
  clamping" helper of section 3 item 3 must do that.
- **madd.s/msub.s**: the product rounded first (two roundings), then the guard-bit add; a product that overflows gives the
  saturated product whatever ACC holds. The question of section 2 'Library maths and accumulator ops' is answered: two
  roundings, not a fused multiply-add.
- **FCR31** reads bits 24 and 0 as 1.

What this means for the conclusions above: section 3 item 1 (SSE in round-toward-zero with FTZ/DAZ reproduces the EE) holds for
the conversions and for products that are not near-exact, but **not exactly** for add/sub (guard bit), mul (one lower near exact
products), div and sqrt (one higher). The damage model (section 2) divides `(float)(tbl + rnd) / 100.0f` and multiplies: its
0.47% figure assumed truncating division and exact-product truncation, so it is open again for the cases where the PS2 divider
would round up; the random-roll table is open for products whose truncated value is an exact integer (`(int)` then drops by
one when the multiplier comes out one lower). Next: a harness v2 with the gameplay operands themselves (every (tbl + rnd) / 100,
the combo and health factors, K * x for the table's K at the round fractions), which settles them on hardware directly.

## 6. Harness v2 on the hardware (2026-12-28)

The gameplay operands themselves, on the SCPH-50000 (docs/PORT.md 'Hardware run v2'):
- **Damage:** the final `(int)((float)s1 * gfq)` is the exact floor of s1 * gfq in all 3.4 million products, so the
  multiplier's low results never move a damage integer there. The factors do:
  - the divider rounds `(float)n / 100` up in about a third of the cases;
  - the damage then differs from a truncating model in 21 of 8484 (tsum, factor, scale) rows, 663 of 3.4 million values,
    by one point, where the hardware's product lands exactly on an integer multiple (e.g. 0.6 * 1.25 * 0.5 = 0.25 exactly).
  So the 0.47% estimate of section 2 is obsolete: the hardware has its own answer, and a port matches it only with a model of
  the divider, which is not known (the `div_round` rule).
- **Health scale:** the threshold class (40, 15) is the same for every h = 0..4095.
- **Random rolls:** `(int)(K * x)` is the same for every K and x tested (76000 products), although `K * x` with K in fs is
  often one ulp low.
- **Rounding rules, settled as far as the run reaches:**
  - mul: truncation, or one lower for (near-)exact products, depending on ft's Booth digits (99.55% fit, no exact model);
  - div and sqrt: truncation or one higher (no model);
  - add/sub: the guard-bit adder of section 5.

## 7. Divider census and the float table (2026-12-28)

Every FPU div.s/sqrt.s/rsqrt.s and VU0 VDIV/VSQRT/VRSQRT of the original, with its operands (scripts/fdivcensus.py,
config/fdiv_census.tsv): 194 sites.
- Gameplay code divides by a constant non-power-of-two only in the damage chain (actor_getComboDamageScale /100,
  actor_getHealthDamageScale /112, actor_calcAttackDamage /100, actor_calcAttackParam9Loss /100). The dividends are integers
  bounded by the source: 127 combo rates, a short, -4..259, a byte.
- Its other divisions are exact (by 2, 4 or 65536) or float / float (bullet homing), which a table cannot cover.
- Outside gameplay: the gauge's health / 112, the camera's / 896, 999 / 255; the remaining /255 sites are colours with float
  operands.
- So the finite set is small. The float table (docs/PORT.md 'Float table') measures it on the console, with the products of
  section 6's damage chain, because the hardware's low products and high quotients cancel: with hardware quotients but model
  products, damage differs in 1080 of 8484 rows instead of 21. Everything else stays on ee.py's model; the port counts what
  is at risk there (PORT_EEFLOAT_MISS, reported by `make native-fight`).
- The console's table (2026-12-28) makes ee.py reproduce the v2 run's damage exactly (8484 of 8484 rows). After it, the
  gameplay misses of the two native-fight routes are only random rolls with a variable multiplier (4 and 249 products), see
  docs/PORT.md 'Float table'.

