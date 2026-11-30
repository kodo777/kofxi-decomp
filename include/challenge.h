/* Challenge/lesson state at 0x1DFBED0 (third struct pass, 2026-11-06). Bytes 0xED0/0xED1/0xED2 and 0xED8..0xEDB and 0xF14..0xF16 sit
 * 1 apart, which only an aggregate gives (separate CW globals are 8-aligned), and two parked lesson functions matched only when the
 * store to 0xF0C[i] was written through the 0xED2 symbol (one object, docs/MATCHING-TIPS.md). Read by the GM_CHALLENGE (7) code:
 * the 0x3541D0..0x357AE0 state machines, actor_refillPracticeHealth/actor_applyGaugeS0cDelta (side == g_9e9720 tests). 0x1DFBE80..0x1DFBEC3 (callbacks
 * 0x80/0x84/0x88, timers 0x90/0x92) is a separate group used by the screen-transition code (0x2FDxxx..0x300xxx) and stays scalars.
 * Types confirmed from matched code (lbu/lb/lhu/lw/sw), meanings mostly unknown: members are offset-named. */
#ifndef CHALLENGE_H
#define CHALLENGE_H
typedef struct Challenge {
    signed char   b00;          /* 0xED0 lb (confirmed s8) */
    unsigned char b01;          /* 0xED1 */
    volatile unsigned char step;/* 0xED2 switch index of the lesson state machines, ++ to go to the next step (likely) */
    unsigned char pad03;
    unsigned int  w04;          /* 0xED4 */
    unsigned char b08, b09, b0a, b0b; /* 0xED8..0xEDB */
    unsigned int  w0c;          /* 0xEDC */
    unsigned int  w10;          /* 0xEE0 */
    unsigned int  flags;        /* 0xEE4 condition bits (0x40, 0x200..0x1000, 0x80000, 0x100000 tested/set by the lesson steps) (likely) */
    unsigned int  w18;          /* 0xEE8 = 9 etc. */
    unsigned int  w1c;          /* 0xEEC */
    unsigned int  w20;          /* 0xEF0 */
    unsigned int  w24;          /* 0xEF4 */
    unsigned int  w28;          /* 0xEF8 */
    unsigned char b2c;          /* 0xEFC sb, = g_3d986b by FUN_00356000 */
    unsigned char b2d[3];       /* 0xEFD..0xEFF = menu_pickRandomPoolChara() x3, or 0/4/2, 30/31/32 by FUN_00352240 */
    unsigned char b30;          /* 0xF00 = 1 by the lesson steps (was the separate symbol g_1dfbf00) */
    unsigned char pad31;
    unsigned short h32;         /* 0xF02 */
    unsigned char b34, b35, b36, b37, b38, b39; /* 0xF04..0xF09 copied to g_sides[0/1].b28.. by challenge_resetForRestart */
    short         h3a;          /* 0xF0A = 2/8/30, = -1 by challenge_judgeWinNoTimeLimit (li -1: signed short, confirmed) */
    unsigned short perSide[2];  /* 0xF0C indexed by g_9e9720 (side), cleared/set by the lesson steps (confirmed u16 array) */
    unsigned short h40, h42;    /* 0xF10, 0xF12 = 112 with perSide[] by FUN_00352240 */
    unsigned char b44, b45, b46;/* 0xF14..0xF16 */
} Challenge;

extern Challenge g_challenge;   /* 0x1DFBED0 (guess) */
#endif
