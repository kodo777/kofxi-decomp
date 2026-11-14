#include "symbols.h"

extern void FUN_00155dc0(int a);
extern void FUN_00163e00(void);
extern void FUN_00322a70(void);
extern void FUN_0017e940(void);
extern void FUN_0017dbb0(void);
extern void FUN_0015c450(void);
extern void FUN_0018f1f0(int a);
extern void FUN_0018f420(void *p);
extern void FUN_00311270(void *p, int a);
extern void FUN_0032d1d0(void);
extern void FUN_0018f3e0(void);
extern void FUN_00153870(void);
extern void FUN_00173890(void);
extern void FUN_0019f300(void *p);
extern void FUN_0018f880(void);
extern void FUN_003208a0(void);
extern char D_1D11508[], g_3d0a18[];
extern int g_1d4d910;
extern char g_9bd9d8;

/* FUN_00310dd0 0x310DD0, 704 bytes */
void FUN_00310dd0(int arg0)
{
    int i, j;
    int *p;
    int *q;

    g_9bd9d0 = 0xFF;
    gfx_setFadeColors(0, 0, 0);
    switch (g_1d4d910) {
    case 0:
        FUN_00155940();
        FUN_00163e00();
        g_1d4d910 += 1;
        break;
    case 1:
        FUN_00322a70();
        FUN_0017e940();
        FUN_0017dbb0();
        FUN_0015c450();
        FUN_0018f1f0(0x30);
        FUN_0018f420(&g_411d10);
        FUN_0018f420(D_1D11508);
        g_1d4d910 += 1;
        break;
    case 2:
        FUN_00311270(&g_sides[0].member[0], 0);
        FUN_00311270(&g_sides[0].member[1], 1);
        FUN_00311270(&g_sides[0].member[2], 2);
        FUN_00311270(&g_sides[1].member[0], 3);
        FUN_00311270(&g_sides[1].member[1], 4);
        FUN_00311270(&g_sides[1].member[2], 5);
        FUN_0032d1d0();
        FUN_0018f3e0();
        FUN_0018f1f0(0x31);
        g_1d4d910 += 1;
        break;
    case 3:
        FUN_00153870();
        FUN_00173890();
        FUN_0019f300(g_3d0a18);
        FUN_0018f5a0();
        FUN_0018f880();
        FUN_003208a0();
        p = (int *)g_sides;
        for (i = 0; i < 4; i++) {
            p[25] = 0;
            p[26] = 0;
            p[27] = 0;
            p[30] = 0;
            p[80] = 0;
            p[28] = 0;
            p[31] = 0;
            p[81] = 0;
            p[29] = 0;
            p[32] = 0;
            p[82] = 0;
            p[36] = 0;
            p[42] = 0;
            p[37] = 0;
            p[43] = 0;
            p[38] = 0;
            p[44] = 0;
            p[39] = 0;
            p[45] = 0;
            p[40] = 0;
            p[46] = 0;
            p[41] = 0;
            p[47] = 0;
            j = 0;
            q = p;
            for (; j < 16; j += 8) {
                q[48] = 0;
                q[64] = 0;
                q[49] = 0;
                q[65] = 0;
                q[50] = 0;
                q[66] = 0;
                q[51] = 0;
                q[67] = 0;
                q[52] = 0;
                q[68] = 0;
                q[53] = 0;
                q[69] = 0;
                q[54] = 0;
                q[70] = 0;
                q[55] = 0;
                q[71] = 0;
                q += 8;
            }
            p += 146;
        }
        g_9bd9d8 = 0;
        g_1d4d910 += 1;
        break;
    case 4:
        FUN_00155dc0(arg0);
        break;
    }
}
