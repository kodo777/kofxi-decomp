/* NON-MATCHING best attempt: best 92.1%: switch(g_1dfbed2) w/ volatile g_1dfbee4 and temp f; remaining diffs: case 0 constants not hoisted (target keeps 0x20000/0x2000000 in a2/a1 as separate or ops, ours folds to lui 0x202), default return 0 emits extra b/ld ra vs target sharing epilogue. Tried if/else chain (worse), non-volatile, single expression (86.5%) */
#include "symbols.h"

extern unsigned char g_1dfbed2;
extern int g_1dfbee8;
extern short g_1dfbf02;
extern volatile unsigned int g_1dfbee4;
extern int FUN_003114d0(void);
extern char *FUN_0018a040(int i);
extern void array_setS16(short *arr, int idx, short val);

/* FUN_00356ec0 0x356EC0, 368 bytes */
int FUN_00356ec0(void)
{
    switch (g_1dfbed2) {
    case 0:
    {
        unsigned int f = g_1dfbee4;
        g_1dfbee8 = 6;
        g_1dfbed2 = g_1dfbed2 + 1;
        f |= 0x80;
        f |= 0x20000;
        f |= 0x02000000;
        g_1dfbee4 = f;
        break;
    }
    case 1: {
        char *p;
        g_sides[g_9e9720].i38 = 560;
        g_sides[g_9e9720].i3c = 224;
        g_sides[g_9e9720 ^ 1].i38 = 560;
        g_sides[g_9e9720 ^ 1].i3c = 224;
        p = FUN_0018a040(g_9e9720);
        if (p != 0) {
            *(unsigned int *)(p + 0x49c) |= 0x80;
            array_setS16((short *)(p + 652), 0, 40);
            if (g_1d4d918 & 0x80) {
                if (g_9e9720 == FUN_003114d0()) {
                    g_1dfbf02 = 0x2000;
                    return 1;
                }
                return 2;
            }
            if (g_1d4d918 & 0x40000) {
                return 2;
            }
        }
        break;
    }
    default:
        return 0;
    }
    return 0;
}
