/* Character resource slots at 0x9BBD50: 19 records of 0x98 bytes (docs/PASS-PLAN.md, second pass).
 * charRes_resetAll clears g_charSlot[128] / g_9bbc40[128] to 0xFF, calls charRes_clear on each of the 19 records and zeroes
 * g_charResCount; file_loadCharResStep (todo) fills a record and bumps the count. The accessors actor_getCharFrameAttrTable..com_getCharDecisionData take a
 * character/resource id, map it through g_charSlot[id] and return one member.
 * Layout confirmed by charRes_clear (27 ints, 6 shorts, 7 ints, 1 byte; 0x98 stride from charRes_resetAll/charRes_get).
 * Meanings are guesses: 0x28/0x30/0x38 (int) + 0x2C/0x34/0x3C (offset tables) are picked by the object flag classes
 * 0x8300 / 0x600C00 / 0x1803000 in actor_getCharMoveTable/actor_getAnimScript; the offset tables are u16 offsets from the table start,
 * 0xFFFF = use entry 0. Member names stay offset-based until the loader is matched. */
#ifndef CHARRES_H
#define CHARRES_H
typedef struct CharRes {
    int f00, f04, f08, f0c, f10, f14;
    int f18;                   /* 0x18 returned by actor_getCharScriptBase (confirmed int) */
    int f1c;                   /* 0x1C returned by actor_getCharSpriteTable (confirmed int) */
    int f20;                   /* 0x20 returned by actor_getCharParamTableBase (confirmed int) */
    int f24;                   /* 0x24 returned by actor_getCharAnimAttrTable (confirmed int) */
    int f28;                   /* 0x28 class 0x8300 value, actor_getCharMoveTable (confirmed int; was symbol g_moveTbl) */
    unsigned short *f2c;       /* 0x2C class 0x8300 offset table, actor_getAnimScript (confirmed) */
    int f30;                   /* 0x30 class 0x600C00 value (g_moveTblB) */
    unsigned short *f34;       /* 0x34 class 0x600C00 offset table */
    int f38;                   /* 0x38 class 0x1803000 value (g_moveTblC) */
    unsigned short *f3c;       /* 0x3C class 0x1803000 offset table */
    char *f40;                 /* 0x40 offset table, actor_getCharHitTable returns p + ((u16 *)p)[b] (confirmed) */
    int f44;                   /* 0x44 returned by actor_getCharBattleTableBase (confirmed int) */
    int f48, f4c, f50, f54;
    int f58;                   /* 0x58 returned by actor_getCharFrameAttrTable (confirmed int) */
    unsigned short *f5c;       /* 0x5C optional offset table (NULL checked), com_getCharRangeData (confirmed) */
    int f60;                   /* 0x60 class 0x8300 table pointer, actor_getCharSubScriptTable (confirmed int) */
    int f64;                   /* 0x64 class 0x600C00 table pointer, actor_getCharSubScriptTable (confirmed int) */
    int f68;                   /* 0x68 returned by com_getCharDecisionData (confirmed int) */
    short f6c, f6e, f70, f72, f74, f76;
    int f78, f7c, f80, f84, f88, f8c, f90;
    char f94;
    char pad95[3];
} CharRes;

typedef char CharRes_size_check[sizeof(CharRes) == 0x98 ? 1 : -1];

extern CharRes g_charRes[19];       /* 0x9BBD50 (name guess) */
extern unsigned char g_charSlot[];  /* 0x9BBCC0, 128 entries: id -> index into g_charRes, 0xFF = none (likely) */
extern unsigned char g_charResCount;/* 0x9BBD40 (guess) */
#endif
