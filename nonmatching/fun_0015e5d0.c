/* NON-MATCHING best attempt: best 69.0%: volatile result globals (g_9b4150..) fixed reloads; remaining: g_sides member address setup order (lui/addiu per field with side*0x248 base, ours folds b28/b29 offsets), sum load order 4164,4158,415c,4160 and bnez-with-sw-delay-slot, playStyle branch field loads */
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
    float a;
    float b;
    int o;
    int n;

    FUN_0019f590((void *)&g_9b4150, 0, 40);
    g_9b4150 = g_sides[side].b0a;
    g_9b4173 = g_sides[side].member[g_sides[side].b29].m01;
    g_9b4172 = g_sides[side].member[g_sides[side].b28].m01;
    g_9b4174 = g_sides[side].member[g_sides[side].b2a].m01;
    g_9b4170 = g_sides[side].b05;
    a = 0.0f + g_sides[side].member[0].s08 + g_sides[side].member[1].s08 + g_sides[side].member[2].s08;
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
    g_9b4176 = g_sides[o].member[g_sides[o].b29].m01;
    g_9b4175 = g_sides[o].member[g_sides[o].b28].m01;
    g_9b4177 = g_sides[o].member[g_sides[o].b2a].m01;
    if (g_settings.playStyle != 0) {
        g_9b4158 = *(int *)((char *)&g_sides[0].b50 + 4 + side * 0x248);
        g_9b4164 = *(int *)((char *)&g_sides[0].b50 + 0xc + side * 0x248);
        g_9b4160 = *(int *)((char *)&g_sides[0].b50 + 8 + side * 0x248);
        g_9b415c = *(int *)((char *)&g_sides[0].b50 + 0x10 + side * 0x248);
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
    n = g_9b415c + (g_9b4160 + (g_9b4164 + g_9b4158));
    g_9b4168 = n;
    if (g_9b4148 == 0) {
        *(int *)((char *)&g_sides[0].pad48[4] + side * 0x248) += n;
    }
}
