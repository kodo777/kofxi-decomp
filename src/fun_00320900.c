#include "symbols.h"

extern void FUN_00322030(void);
extern void FUN_00322b60(void);
extern void FUN_0017e850(void);
extern void FUN_0017dba0(void);
extern void FUN_00197ff0(void);
extern void FUN_00150940(void);
extern void FUN_003206c0(void);
extern int FUN_003206d0(void);
extern int FUN_00311250(unsigned short idx);
extern int FUN_00323860(int a, int b);
extern int FUN_00323b40(int a, int b);
extern void fillFloatRamp(float a, float b, int c, int d);
extern void side_resetByMode(void);
extern int FUN_00153830(void);
extern void FUN_00150cc0(void);
extern void cam_resetScroll(void);
extern int FUN_0032d0a0(void);
extern int FUN_0018f5f0(void);
extern int FUN_0018d6c0(void);
extern int FUN_0012edd0(void);
extern int FUN_0018d640(void);
extern int FUN_00320ef0(unsigned char *p);
extern void FUN_001a58d0(void);
extern int FUN_0014ba80(int a);
extern void FUN_001284a8(char *, ...);
extern char s_403e10[];
extern short g_1dcf370;
extern unsigned char g_9bced0;
extern unsigned char g_1dc03e8;
extern int g_1dc0380;
extern int g_1dc0388;
extern unsigned char g_9bd9a0;
extern int g_1dc03a0[6];
extern void *g_1dc03c0[6];

/* FUN_00320900 0x320900, 1120 bytes */
int FUN_00320900(void)
{
    int tbl[17] = { 5, 6, 7, 8, 9, 10, 11, 12, 13, 16, 17, 18, 19, 20, 21, 22, 23 };
    int i, j, base;
    Side *s;

    if ((FUN_00323860(0, 0) & 0xffff) != 0xffff) {
        FUN_00323890(tbl[g_stageId], 1, 0);
    }
    g_1dc0380++;
    switch (g_1dc03e0) {
    case 0:
        FUN_00322030();
        FUN_00322b60();
        FUN_0017e850();
        FUN_0017dba0();
        FUN_0015c2f0();
        FUN_00197ff0();
        charRes_resetAll();
        FUN_00150940();
        FUN_003206c0();
        g_1dcf370 = 0;
        g_9bced0 = 0;
        g_1dc03e8 = 0;
        g_9bd9a0 = 0;
        g_1dc0388 = 1;
        g_1dc0380 = 0;
        for (i = 0, base = 0, s = g_sides; i < 2; i++, base += 3, s = (Side *)((char *)s + 0x248)) {
            unsigned char *p;
            for (j = 0, p = (unsigned char *)s; j < 3; j++, p += 0x20) {
                int k = j + base;
                g_1dc03a0[k] = k;
                g_1dc03c0[k] = p + 0x14c;
                FUN_00311250(p[0x14d]);
            }
        }
        g_1dc03e0++;
        break;
    case 1:
        side_resetByMode();
        if (FUN_003206d0()) {
            fillFloatRamp(2.6f, 0.0001f, 256, 383);
            fillFloatRamp(15.0f, 0.01f, 384, 511);
            FUN_00323890(1, 1, 0);
            FUN_00323890(0, 1, 0);
            g_1dc03e0++;
        }
        break;
    case 2:
        if (FUN_00153830()) g_1dc03e0 = 13;
        break;
    case 3:
        FUN_00150cc0();
        cam_resetScroll();
        g_1dc03e0++;
        break;
    case 4:
        if (FUN_0032d0a0()) g_1dc03e0++;
        break;
    case 5:
        if (FUN_0018f5f0()) g_1dc03e0++;
        break;
    case 6:
        if (FUN_0018d6c0()) g_1dc03e0++;
        break;
    case 7:
        if (FUN_0012edd0()) g_1dc03e0++;
        break;
    case 8:
        if (FUN_0018d640()) g_1dc03e0++;
        break;
    case 9:
        if (FUN_00320ef0(&g_1dc03e8)) g_1dc03e0++;
        break;
    case 10:
        FUN_00323890(14, 1, 0);
        g_1dc03e0++;
        break;
    case 11:
        if (FUN_00323b40(14, 0)) g_1dc03e0++;
        break;
    case 12:
        g_1dc0388 = 0;
        FUN_001a58d0();
        FUN_001284a8(s_403e10, g_1dc0380);
        return 1;
    case 13:
        if (FUN_0014ba80(g_stageId)) g_1dc03e0 = 3;
        break;
    }
    return 0;
}
