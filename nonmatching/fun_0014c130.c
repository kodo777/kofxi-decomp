/* NON-MATCHING best attempt: best 98.9%: retry tried static inline helper for the second table select: int-returning inline gives per-branch andi but merges the g_415d90 store (82.8%); void inline storing g_415d90 per branch with unsigned char param = 98.9% again (extra andi a0,a3,0xff param copy, then masks on a0); unsigned char t + void inline 83.3% (regalloc a0/a2 swap in first part). Untried: macro instead of inline, int param with (unsigned char) cast inside, g_9cb269 into a local */
#include "symbols.h"

extern int g_8fe4c0;
extern unsigned char g_35e058;
extern int g_35e0b0[];
extern int g_35e080[];
extern int g_415d90;
extern unsigned char g_415d98;
extern unsigned char g_415d88;
void FUN_001ba088(int a, int b);
void FUN_001bbb70(int a);

static inline void sel(unsigned char i)
{
    if (g_9cb269 != 0) {
        if (g_35e058 < 0x25) {
            g_415d90 = g_35e080[i];
        } else {
            g_415d90 = g_35e0b0[i];
        }
    } else {
        g_415d90 = g_35e0b0[i];
    }
}

/* FUN_0014c130 0x14C130, 432 bytes */
void FUN_0014c130(void)
{
    unsigned char t;

    if (g_9cb268 != g_415d98) {
        if (g_9cb268 == 0) {
            FUN_001bbb70(0);
        } else {
            FUN_001bbb70(1);
        }
        g_415d98 = g_9cb268;
    }
    if (g_9cb269 != 0) {
        if (g_35e058 < 0x25) {
            t = g_9cb26a & 7;
            g_415d90 = g_35e080[t];
        } else {
            t = g_9cb26a & 7;
            g_415d90 = g_35e0b0[t];
        }
    } else {
        t = g_9cb26a & 7;
        g_415d90 = g_35e0b0[t];
    }
    if (g_415d88 != t) {
        g_415d88 = t;
        sel(t);
        FUN_001ba088(g_8fe4c0, g_415d90);
    }
}
