/* NON-MATCHING best attempt: best 81.7%: (69->73.5) Side.i54/i58/i5c/i60 members added to include/scene.h (distinct members get their own lui/addiu+s0, so the playStyle branch matches); (73.5->81.7) a=0.0f init + for(i<3) a+=member[i].s08 loop gives f21=0 before the call and one s08 base with 0/0x20/0x40. Remaining: ord=&g_sides[side].b28 pointer becomes &g_sides+s0 with 0x28/0x29 offsets (target: &b28+s0 base, lbu 0/1/2), b05/s1 setup order, and the final sum load order (ours 4160,4158,4164,415c; target 4164,4158,415c,4160). Ours 1044 vs 1040 bytes. 3 attempts */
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
    ord = &g_sides[side].b28;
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
    ord = &g_sides[o].b28;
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
        *(int *)((char *)&g_sides[0].pad4c[0] + side * 0x248) += n;
    }
}
