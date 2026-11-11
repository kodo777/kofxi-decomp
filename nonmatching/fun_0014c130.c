/* NON-MATCHING best attempt: best 98.9%: int t = g_9cb26a&7 with (unsigned char)t indices; remaining diff: ours emits one extra 'andi a0,a3,0xff' (CSE'd mask) after the sb to g_415d88 and uses a0 instead of target's a3 in the three index masks (target repeats andi v0,a3,0xff per branch). Tried unsigned char/unsigned int/short t, t&0xFF */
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

/* FUN_0014c130 0x14C130, 432 bytes */
void FUN_0014c130(void)
{
    int t;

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
        if (g_9cb269 != 0) {
            if (g_35e058 < 0x25) {
                g_415d90 = g_35e080[(unsigned char)t];
            } else {
                g_415d90 = g_35e0b0[(unsigned char)t];
            }
        } else {
            g_415d90 = g_35e0b0[(unsigned char)t];
        }
        FUN_001ba088(g_8fe4c0, g_415d90);
    }
}
