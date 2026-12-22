#include "symbols.h"

extern int g_3d4420;
extern int g_3d4520;
extern int g_1ddff88;
extern int g_1de21d0;
extern int g_1ddead0;
extern int g_3d40a0;
extern struct { char pad0[12]; char name[0x40]; int unk4C; } g_1dedddc0;
extern char g_405200[];
extern void FUN_002099d0(void *);
extern void *FUN_00127120(void *d, const void *s, int n);
extern void FUN_0034cdf0(void);
extern void FUN_0034ce40(int);
extern void FUN_0034cec0(void);

/* FUN_0034cda0 0x34CDA0 */
void FUN_0034cda0(void)
{
    char *p = (char *)&g_1dedddc0;
    FUN_00129f70(&g_3d4420, p + 12);
    g_3d4520 = *(int *)(p + 0x4c);
    FUN_002099d0(FUN_0034cdf0);
}

/* 0x34CDF0 */
void FUN_0034cdf0(void)
{
    g_9e9478 = 0x100;
    g_1ddeab8 = (int)&g_1ddff88;
    g_1ddead0 = (int)&g_3d4420;
    g_3d40a0 = (int)&g_1de21d0;
    scene_setCurrentAndNext((int)func_00346F30, FUN_0034ce40);
}

/* 0x34CE40 */
void FUN_0034ce40(int unused)
{
    int buf[11];
    FUN_001272d8(buf, 0, 44);
    buf[0] = g_1dedd80;
    FUN_00127120(&buf[1], g_1dedda0, 32);
    FUN_00129f70(&buf[9], g_405200);
    FUN_0020fe58(g_1ddeab8, 0x1010, buf, 44);
    net_setAwaitReplyNext((void *)FUN_0034cec0);
}
