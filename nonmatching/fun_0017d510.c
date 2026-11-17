/* NON-MATCHING best attempt: split from the 0x17D2E0 row 2026-11-17 (re-scored after the split); attempt notes of the old row: best 82.5 pct: loop/regalloc differs (target: s1=counter, s0=counter&0xff copy, s2=a; short-array index via 'move v1,s0'; b6b0/b6c0 ptrs hoisted, b6b8/b6a8 recomputed). Tried int counter+copy, k=i temp, pointer locals, register k. 14 trailing vtable stubs (0x17d4f0-0x17d790) match 100 pct in same unit */
#include "symbols.h"

typedef struct Obj17d {
    char pad0[0x270];
    unsigned f270;
    char pad1[0x494 - 0x274];
    unsigned f494;
    char pad2[0x5f8 - 0x498];
    char sub[1];
} Obj17d;
extern void FUN_001619b0(char *p);

extern unsigned short FUN_00171b30(int a, int b);
extern unsigned short g_9bb6b0[];
extern short g_9bb6b8[];
extern short g_9bb6c0[];
extern unsigned char g_9bb6a8[];
extern unsigned short g_repeatDelayTbl[];

/* FUN_0017d2e0 0x17D2E0 */
void FUN_0017d510(Obj17d *o) { o->f494 &= ~0x8000000; o->f270 &= ~0x600; FUN_001619b0(o->sub); }
