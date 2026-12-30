#include "symbols.h"
extern int side_getOpponentIndex(int);
extern unsigned char g_9b4148;

/* 0x9B4150: result-screen work, 40 bytes, cleared as a whole here */
typedef struct ResultWork {
    int           w00;      /* 0x9B4150 */
    int           w04;      /* 0x9B4154 side */
    int           w08;      /* 0x9B4158 */
    int           w0c;      /* 0x9B415C */
    int           w10;      /* 0x9B4160 */
    int           w14;      /* 0x9B4164 */
    int           w18;      /* 0x9B4168 total */
    int           w1c;      /* 0x9B416C */
    unsigned char b20, b21; /* 0x9B4170 */
    unsigned char own[3];   /* 0x9B4172 */
    unsigned char opp[3];   /* 0x9B4175 */
} ResultWork;
extern ResultWork g_9b4150;

/* FUN_0015E5D0 0x15E5D0, 1040 bytes */
/* desc: Fills the win quote result record for one side (members, opponents and bonus values) and adds the total to the side's
 * score. */
void scene_WinQuoteCalcSideBonus(int side)
{
    int mul = 0;
    float a = 0.0f;
    float b;
    int o;
    int i;
    unsigned char *ord;

    mem_setBytes((void *)&g_9b4150, 0, 40);
    g_9b4150.w00 = g_sides[side].b0a;
    ord = (unsigned char *)((char *)&g_sides[0].b28 + side * 0x248);
    for (i = 0; i < 3; i++) {
        g_9b4150.own[i] = g_sides[side].member[ord[i]].m01;
        a += g_sides[side].member[i].s08;
    }
    g_9b4150.b20 = g_sides[side].b05;
    if (g_9b4148 != 0) {
        side_incCounter(side & 0xff);
    }
    g_9b4150.w1c = g_sides[side].h14;
    if (g_gameMode == 13) {
        g_9b4150.w1c = g_9e9498;
    }
    g_9b4150.w04 = side;
    b = g_sides[side].b05 * 0x70;
    o = side_getOpponentIndex(side) & 0xff;
    ord = (unsigned char *)((char *)&g_sides[0].b28 + o * 0x248);
    for (i = 0; i < 3; i++) {
        g_9b4150.opp[i] = g_sides[o].member[ord[i]].m01;
    }
    if (g_settings.playStyle != 0) {
        g_9b4150.w08 = g_sides[side].i54;
        g_9b4150.w14 = g_sides[side].i5c;
        g_9b4150.w10 = g_sides[side].i58;
        g_9b4150.w0c = g_sides[side].i60;
    } else {
        g_9b4150.w08 = (int)(100.0f * (a / b)) * 300;
        if (a == b) {
            g_9b4150.w14 = 900000;
        } else {
            g_9b4150.w14 = 0;
        }
        g_9b4150.w10 = *((char *)&g_sides[0].pad1d0[0x72] + side * 0x248) * 100000;
        if (g_9bda60.seconds >= 90) {
            mul = 1000;
        } else if (g_9bda60.seconds >= 80) {
            mul = 600;
        } else if (g_9bda60.seconds >= 60) {
            mul = 400;
        } else if (g_9bda60.seconds >= 40) {
            mul = 300;
        } else if (g_9bda60.seconds >= 20) {
            mul = 2000;
        } else if (g_9bda60.seconds >= 0) {
            mul = 100;
        }
        g_9b4150.w0c = g_9bda60.seconds * mul;
    }
    g_9b4150.w18 = g_9b4150.w0c + (g_9b4150.w10 + (g_9b4150.w08 + g_9b4150.w14));
    if (g_9b4148 == 0) {
        *(int *)((char *)&g_sides[0].i4c + side * 0x248) += g_9b4150.w18;
    }
}
