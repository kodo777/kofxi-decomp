/* Actor (fighter) object, third struct pass (2026-11-06). Heap/task data, not a global: the per-state entry handlers
 * FUN_0016b8d0..FUN_0016fbf0 get it as `((int *)task)[4]` (task record +0x10 = data pointer).
 * Only the members below are modelled; everything else is padding and the total size is unknown.
 * Confidence words as in include/scene.h: confirmed = type and offset seen in matched code and asm, likely = from usage,
 * guess = meaning inferred from call context. */
#ifndef ACTOR_H
#define ACTOR_H

typedef struct Actor {
    char          pad000[0xdc];
    unsigned int  id;          /* 0x0DC lw; actor_getSide maps (id & 0xC) >> 2 through FUN_00189e10 to the g_sides index (type confirmed, meaning likely) */
    char          pad0e0[0x264 - 0xe0];
    unsigned char b264;        /* 0x264 sb 0 at the end of some state entries (confirmed u8, meaning unknown) */
    char          pad265[0x270 - 0x265];
    unsigned int  flags270;    /* 0x270 &= 0x600 by every state entry (confirmed u32, meaning unknown) */
    char          pad274[0x48c - 0x274];
    unsigned int  state;       /* 0x48C state bit word: each state entry masks it and sets its own bit(s); tested by FUN_001890a0 etc. (confirmed u32, meaning likely) */
    unsigned int  flags490;    /* 0x490 bits 3 / 0x2000 block state changes in FUN_00188f90, FUN_001895c0 (confirmed u32, meaning unknown) */
    unsigned int  flags494;    /* 0x494 bits 0x200 / 0x08000400 block state changes in FUN_00189480, FUN_00188f90 (confirmed u32, meaning unknown) */
    char          pad498[0x4a4 - 0x498];
    unsigned char b4a4;        /* 0x4A4 bit 0x80 tested by FUN_00188f90 (confirmed u8) */
    char          pad4a5[0x4fc - 0x4a5];
    short         t4fc;        /* 0x4FC sh (confirmed short) */
    short         timer;       /* 0x4FE counted down to 0 by actor_tickTimer, set to 60 by FUN_0016ba10 (confirmed short, meaning likely) */
    short         t500;        /* 0x500 sh/lh (confirmed short) */
    short         t502;        /* 0x502 sh (confirmed short) */
} Actor;

#endif
