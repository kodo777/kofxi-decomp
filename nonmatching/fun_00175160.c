/* NON-MATCHING best attempt: best 76.6%: target keeps s0=a<<4 live across both calls and hoists the tens-call float loads (fa0/fa1) above the div; ours defers the loads into the if or uses a different saved-reg layout. Also extra andi 0xffff after 0x1f00 mask missing. Tried struct, float[] with a*4, char-offset with i=a*16, preloaded x,y locals */
#include "symbols.h"

extern int FUN_0019f6d0(int a);
extern void FUN_001a0be0(unsigned char idx);
extern unsigned short FUN_00171cb0(int a, int b);

/* FUN_00175160 0x175160, 896 bytes */
void FUN_00175160(int a)
{
    int i, tens, ones;
    float x, y;
    unsigned short in;

    FUN_001788c0(g_363760[a], -4.0f, 17.0f, 512.0f, s_366158, g_9bd538, 0, 1, -1, 0);
    if (g_9b9e58 == 1) {
        if (FUN_0019f6d0(a) == 1) {
            g_9bda80 = 20;
            g_9bda82 = 60;
        }
    } else if (g_9b9e58 == 2) {
        if (FUN_0019f6d0(a) == 1) {
            g_9bda80 = 20;
            g_9bda82 = 60;
        }
    }
    i = a * 16;
    x = *(float *)((char *)g_363770 + i);
    y = *(float *)((char *)g_363770 + i + 4);
    tens = g_9bda80 / 10;
    ones = g_9bda80 % 10;
    if (tens != 0) {
        FUN_001788c0(x, y, 17.0f, 512.0f, g_3660c0[tens + 20], g_9bd538, 0, 1, -1, 0);
    }
    FUN_001788c0(*(float *)((char *)g_363770 + i + 8), *(float *)((char *)g_363770 + i + 12), 17.0f, 512.0f, g_3660c0[ones + 20], g_9bd538, 0, 1, -1, 0);
    if (--g_9bda82 < 0) {
        g_9bda82 = 59;
        if (--g_9bda80 < 0) {
            g_9bda80 = 0;
            g_9bdaf0 &= ~(1 << a);
            g_9bdaf0 |= (1 << a) * 4;
            FUN_001a0be0(a & 0xff);
            g_9bda78 = 0;
            g_9bda7a = 59;
        }
    }
    in = FUN_00171cb0(a, 2);
    if (g_9bda80 < 18 && (in & 0x1f00)) {
        if (--g_9bda80 < 0) {
            g_9bda80 = 0;
            g_9bda82 = 0;
            g_9bdaf0 &= ~(1 << a);
            g_9bdaf0 |= (1 << a) * 4;
            FUN_001a0be0(a & 0xff);
            g_9bda78 = 0;
            g_9bda7a = 59;
        } else {
            g_9bda82 = 59;
        }
    }
}
