/* Actor (fighter) object, third struct pass (2026-11-06). Heap/task data, not a global: the per-state entry handlers
 * FUN_0016b8d0..FUN_0016fbf0 get it as `((int *)task)[4]` (task record +0x10 = data pointer).
 * Only the members below are modelled; everything else is padding and the total size is unknown.
 * Confidence words as in include/scene.h: confirmed = type and offset seen in matched code and asm, likely = from usage,
 * guess = meaning inferred from call context. */
#ifndef ACTOR_H
#define ACTOR_H

typedef struct Actor {
    char          pad000[0x18];
    int           s18;         /* 0x018 lw; sign gives the facing-like result 1/2 of FUN_00168ce0 when no state bit decides (confirmed int, meaning guess) */
    char          pad01c[0x8c - 0x1c];
    unsigned char b8c;         /* 0x08C lbu/sb; |= 0x3C by FUN_0016f320/FUN_00170150, ^= 2 by FUN_0018b580 (confirmed u8, meaning unknown) */
    char          pad08d[0xdc - 0x8d];
    unsigned int  id;          /* 0x0DC lw; actor_getSide maps (id & 0xC) >> 2 through FUN_00189e10 to the g_sides index (type confirmed, meaning likely) */
    char          pad0e0[0xea - 0xe0];
    unsigned short hea;        /* 0x0EA lhu; first argument of FUN_0018cc50 in the state entries (confirmed u16, meaning unknown) */
    char          pad0ec[0x20c - 0xec];
    short         s20c;        /* 0x20C lh; == 0 starts the counter b260 in FUN_00141280 (confirmed short) */
    char          pad20e[0x214 - 0x20e];
    int           i214;        /* 0x214 sw 1 by FUN_00141280 (confirmed int, meaning unknown) */
    char          pad218[0x260 - 0x218];
    unsigned char b260;        /* 0x260 counter 0..4, reset to 0 by FUN_00141280 (confirmed u8) */
    char          pad261[0x264 - 0x261];
    unsigned char b264;        /* 0x264 sb 0 at the end of some state entries (confirmed u8, meaning unknown) */
    char          pad265[0x270 - 0x265];
    unsigned int  flags270;    /* 0x270 &= 0x600 by every state entry (confirmed u32, meaning unknown) */
    char          pad274[0x3a4 - 0x274];
    unsigned short h3a4;       /* 0x3A4 lhu/sh; |= 0x80 by FUN_0016f320 (confirmed u16, meaning unknown) */
    char          pad3a6[0x48c - 0x3a6];
    unsigned int  state;       /* 0x48C state bit word: each state entry masks it and sets its own bit(s); tested by FUN_001890a0 etc. (confirmed u32, meaning likely) */
    unsigned int  flags490;    /* 0x490 bits 3 / 0x2000 block state changes in FUN_00188f90, FUN_001895c0 (confirmed u32, meaning unknown) */
    unsigned int  flags494;    /* 0x494 bits 0x200 / 0x08000400 block state changes in FUN_00189480, FUN_00188f90 (confirmed u32, meaning unknown) */
    unsigned int  flags498;    /* 0x498 |= 0x10000000 by FUN_00170890 (confirmed u32, meaning unknown) */
    char          pad49c[0x4a0 - 0x49c];
    unsigned int  w4a0;        /* 0x4A0 low 5 bits tested by FUN_0018acd0 (confirmed u32, meaning unknown) */
    unsigned char b4a4;        /* 0x4A4 bits 0x80 / 0x40 tested by FUN_00188f90 / FUN_00188ce0 (confirmed u8) */
    char          pad4a5[0x4fc - 0x4a5];
    short         t4fc;        /* 0x4FC sh (confirmed short) */
    short         timer;       /* 0x4FE counted down to 0 by actor_tickTimer, set to 60 by FUN_0016ba10 (confirmed short, meaning likely) */
    short         t500;        /* 0x500 sh/lh (confirmed short) */
    short         t502;        /* 0x502 sh (confirmed short) */
    char          pad504[0x5e0 - 0x504];
    unsigned short h5e0;       /* 0x5E0 lhu/sh; |= 0x8000 by FUN_00164a20 when the actor is released (confirmed u16, meaning guess) */
    char          pad5e2[0x5e4 - 0x5e2];
    unsigned char slot5e4;     /* 0x5E4 lbu; index into Side.w100[] (FUN_00164a20), passed to FUN_001645e0 by FUN_00146490 (confirmed u8, meaning likely) */
} Actor;

/* Layout check of the modelled prefix (0x000..0x5E4); the real object is larger. */
typedef char Actor_offset_check[(sizeof(((Actor *)0)->pad000) == 0x18 && sizeof(Actor) == 0x5e8) ? 1 : -1];

#endif
