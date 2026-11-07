#include "symbols.h"

extern int g_3d4420;
extern int g_1ddff88;
extern int g_1de21d0;
extern int g_1ddead0;
extern int g_3d40a0;
extern void func_00346F30(void);
extern void func_0034E060(int);
extern void FUN_0034e0e0(void);
extern void *FUN_00127120(void *d, const void *s, int n);
extern char g_405200[];
extern char g_1dedda0[];

/* FUN_0034e010 0x34E010, 80 bytes */
void FUN_0034e010(void)
{
    g_9e9478 = 0x100;
    g_1ddeab8 = (int)&g_1ddff88;
    g_1ddead0 = (int)&g_3d4420;
    g_3d40a0 = (int)&g_1de21d0;
    FUN_00156350((int)func_00346F30, func_0034E060);
}

/* FUN_0034e060 0x34E060 */
void func_0034E060(int unused)
{
    int buf[11];
    FUN_001272d8(buf, 0, 44);
    buf[0] = g_1dedd80;
    FUN_00127120(&buf[1], g_1dedda0, 32);
    FUN_00129f70(&buf[9], g_405200);
    FUN_0020fe58(g_1ddeab8, 0x1010, buf, 44);
    FUN_00347260((void *)FUN_0034e0e0);
}
