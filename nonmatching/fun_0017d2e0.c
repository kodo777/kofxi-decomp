/* NON-MATCHING best attempt: best 82.5%: loop/regalloc differs (target: s1=counter, s0=counter&0xff copy, s2=a; short-array index via 'move v1,s0'; b6b0/b6c0 ptrs hoisted, b6b8/b6a8 recomputed). Tried int counter+copy, k=i temp, pointer locals, register k. 14 trailing vtable stubs (0x17d4f0-0x17d790) match 100% in same unit */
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
void FUN_0017d2e0(void)
{
    unsigned char i;
    for (i = 0; i < g_9bdaa0; i++) {
        unsigned short a = FUN_00171b30(i, 1);
        unsigned short b = FUN_00171b30(i, 2);
        g_9bb6b0[i] = 0;
        if (g_9bb6c0[i] > 0)
            g_9bb6c0[i]--;
        if (g_9bb6c0[i] <= 0) {
            unsigned short t = b & 0xf;
            if (t != 0) {
                g_9bb6b0[i] = t;
                g_9bb6a8[i] = 0;
                g_9bb6b8[i] = g_repeatDelayTbl[(g_9bb6a8[i] & 0x30) >> 4];
            }
        }
        if ((a & 0xf) != 0) {
            g_9bb6a8[i]++;
            if (g_9bb6a8[i] >= 64)
                g_9bb6a8[i] = 63;
        } else {
            g_9bb6a8[i] = 0;
        }
        if (--g_9bb6b8[i] <= 0) {
            g_9bb6b0[i] |= a & 0xf;
            g_9bb6b8[i] = g_repeatDelayTbl[(g_9bb6a8[i] & 0x30) >> 4];
            if (a & 0xf)
                g_9bb6c0[i] = 1;
        }
        g_9bb6b0[i] |= b & 0xf00;
        g_9bb6b0[i] |= a & 0x3000;
    }
}

void func_0017D4F0(Obj17d *o) { o->f494 |= 0x8000000; }

#define VA(n) void func_0017D##n(Obj17d *o) { o->f494 &= ~0x8000000; o->f270 &= ~0x600; FUN_001619b0(o->sub); }
#define VB(n) void func_0017D##n(Obj17d *o) { o->f494 &= ~0x8000000; FUN_001619b0(o->sub); }
VA(510)
VA(540)
VA(570)
VA(5A0)
VB(5D0)
VA(5F0)
VA(620)
VA(650)
VA(680)
VA(6B0)
VA(6E0)
VA(710)
VA(740)
VB(770)
