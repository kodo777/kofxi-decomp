/* NON-MATCHING best attempt: best 97.0%: case 0 fixed (92.1->97.0) by sibling FUN_00354d30 shape: unsigned char s = g_challenge.step; switch(s); plain (non-volatile) g_challenge.flags |= 0x80; |= 0x20000; |= 0x2000000 as three statements AFTER w18=6, step = s + 1 last. Remaining: p==NULL path, target beqzl v0 -> epilogue+4 with ld ra in delay (returns p's own zero, no move v0,zero) while ours branches to a move v0,zero block and emits an extra b/ld ra at the end (+8 bytes). Tried if(p==0) return (int)p; early return (92.4%, worse). Next: else return (int)p; int p (FUN_0018a040 returning int); default before case 0 */
#include "symbols.h"
#include "challenge.h"

extern int FUN_003114d0(void);
extern char *FUN_0018a040(int i);
extern void array_setS16(short *arr, int idx, short val);

/* FUN_00356ec0 0x356EC0, 368 bytes */
int FUN_00356ec0(void)
{
    unsigned char s = g_challenge.step;
    switch (s) {
    case 0:
        g_challenge.w18 = 6;
        g_challenge.flags |= 0x80;
        g_challenge.flags |= 0x20000;
        g_challenge.flags |= 0x02000000;
        g_challenge.step = s + 1;
        break;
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
                    (*(short *)&g_challenge.h32) = 0x2000;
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
