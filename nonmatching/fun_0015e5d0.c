/* NON-MATCHING best attempt: best 81.8%: (81.7->81.8) ord = (unsigned char *)((char *)&g_sides[0].b28 + side * 0x248) gives the target's &b28+s0 base with lbu 0/1/2 (both sides); pad4c->i4c after header update. Tried: inline (&g_sides[side].b28)[k] (76.0%, each index gets its own base), non-volatile g_9b4150..416c (77.2%, sum loses reloads, dsll32/dsra32). Remaining: scheduling of the first block (target computes s08 base a3 and member base t1 before the b0a sw; b05/s1 base after the m01 stores; s08 loads 0,0x40,0x20), the final volatile sum load order (ours 4160,4158,4164,415c; target 4164,4158,415c,4160, same add tree 415c+(4160+(4158+4164))), and target bnez+sw delay vs our bnezl at the i4c += n tail. Ours 1044 vs 1040 bytes. */
#include "symbols.h"

extern void *FUN_0019f590(void *p, int v, int n);
extern int FUN_00189e10(int);
extern void side_incCounter(int);
extern volatile unsigned char g_9b4148;
extern volatile int g_9b4150, g_9b4154, g_9b4158, g_9b415c, g_9b4160, g_9b4164, g_9b4168, g_9b416c;
extern volatile unsigned char g_9b4170, g_9b4172, g_9b4173, g_9b4174, g_9b4175, g_9b4176, g_9b4177;

/* FUN_0015E5D0 0x15E5D0, 1040 bytes */
void FUN_0015e5d0(int side)
{
    int mul = 0;
    float a = 0.0f;
    float b;
    int o;
    int n;
    int i;
    unsigned char *ord;

    FUN_0019f590((void *)&g_9b4150, 0, 40);
    g_9b4150 = g_sides[side].b0a;
    ord = (unsigned char *)((char *)&g_sides[0].b28 + side * 0x248);
    g_9b4173 = g_sides[side].member[ord[1]].m01;
    g_9b4172 = g_sides[side].member[ord[0]].m01;
    g_9b4174 = g_sides[side].member[ord[2]].m01;
    g_9b4170 = g_sides[side].b05;
    for (i = 0; i < 3; i++) {
        a += g_sides[side].member[i].s08;
    }
    if (g_9b4148 != 0) {
        side_incCounter(side & 0xff);
    }
    g_9b416c = g_sides[side].h14;
    if (g_gameMode == 13) {
        g_9b416c = g_9e9498;
    }
    g_9b4154 = side;
    b = g_sides[side].b05 * 0x70;
    o = FUN_00189e10(side) & 0xff;
    ord = (unsigned char *)((char *)&g_sides[0].b28 + o * 0x248);
    g_9b4176 = g_sides[o].member[ord[1]].m01;
    g_9b4175 = g_sides[o].member[ord[0]].m01;
    g_9b4177 = g_sides[o].member[ord[2]].m01;
    if (g_settings.playStyle != 0) {
        g_9b4158 = g_sides[side].i54;
        g_9b4164 = g_sides[side].i5c;
        g_9b4160 = g_sides[side].i58;
        g_9b415c = g_sides[side].i60;
    } else {
        g_9b4158 = (int)(100.0f * (a / b)) * 300;
        if (a == b) {
            g_9b4164 = 900000;
        } else {
            g_9b4164 = 0;
        }
        g_9b4160 = *((char *)&g_sides[0].pad1d0[0x72] + side * 0x248) * 100000;
        if (g_9bda60 >= 90) {
            mul = 1000;
        } else if (g_9bda60 >= 80) {
            mul = 600;
        } else if (g_9bda60 >= 60) {
            mul = 400;
        } else if (g_9bda60 >= 40) {
            mul = 300;
        } else if (g_9bda60 >= 20) {
            mul = 2000;
        } else if (g_9bda60 >= 0) {
            mul = 100;
        }
        g_9b415c = g_9bda60 * mul;
    }
    n = g_9b415c + (g_9b4160 + (g_9b4158 + g_9b4164));
    g_9b4168 = n;
    if (g_9b4148 == 0) {
        *(int *)((char *)&g_sides[0].i4c + side * 0x248) += n;
    }
}
