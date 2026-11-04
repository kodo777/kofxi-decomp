/* Practice-mode options, 11 bytes at 0x9CB240 (g_gameMode == GM_PRACTICE), and a saved copy at 0x9E8AE0.
 * practice_resetOpts clears all 11 (memset ..., 11) and sets oA = 2; practice_optsChanged compares the 11 bytes one by one with
 * g_practiceSaved (returns 1 when any differs: "options changed"); practice_clampOpts clamps o2/o4 depending on o0/o1.
 * Byte layout confirmed (memset size, lbu offsets); member meanings are guesses from the readers:
 *   o4 == 3: the side not controlled by g_9e9748 gets member[b03].s0e = -1 (FUN_0033ab40/FUN_0033ac10), o4 == 2: g_1dde8d8 = 60
 *   o6: 1 -> skill gauges (Side.i3c) = 224, 2/3 -> power gauges = 560 and skill = 224 (practice_applyGaugeMode)
 *   o0 == 0 && o1 != 11: dummy-action condition used with o4 == 3 (FUN_00187ce0) */
#ifndef PRACTICE_H
#define PRACTICE_H
typedef struct PracticeOpts {
    unsigned char o0;   /* 0x0 */
    unsigned char o1;   /* 0x1 compared with 11 (0xB) */
    unsigned char o2;   /* 0x2 clamped/reset by practice_clampOpts; == 7 tested by FUN_0033a790 */
    unsigned char o3;   /* 0x3 */
    unsigned char o4;   /* 0x4 cases 2, 3 (see above) */
    unsigned char o5;   /* 0x5 == 0 tested in FUN_001873f0 */
    unsigned char o6;   /* 0x6 gauge mode (guess) */
    unsigned char o7;   /* 0x7 */
    unsigned char o8;   /* 0x8 */
    unsigned char o9;   /* 0x9 */
    unsigned char oA;   /* 0xA = 2 after reset */
} PracticeOpts;

typedef char PracticeOpts_size_check[sizeof(PracticeOpts) == 11 ? 1 : -1];

extern PracticeOpts g_practice;       /* 0x9CB240 (guess) */
extern PracticeOpts g_practiceSaved;  /* 0x9E8AE0 (guess) */
#endif
