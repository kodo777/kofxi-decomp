#include "symbols.h"

extern void FUN_0010f948(char *s);
extern void FUN_002099d0(void (*fn)(void));
extern char s_405340[];
extern int g_1ddead0;
extern char g_1ddff04[];
extern char g_1de1158[];
extern int g_3d40a0;
extern int g_3d4410;
extern int g_3d4630;
extern char g_3d4310[];
extern char g_3d4530[];
struct SV { int a; int b[16]; int c; int d; int e[16]; int f; };
extern struct SV g_1dedddc0;
extern void FUN_00350810(void);
extern void FUN_00350850(void);
extern void FUN_003508e0(void);
extern void FUN_00347010(void);
extern void FUN_00348680(void);

/* FUN_003507e0 0x3507E0 */
void FUN_003507e0(void)
{
    FUN_00347260(FUN_00350850);
}

/* 0x3507F0 */
void FUN_003507f0(void)
{
    FUN_00156350((int)FUN_00347010, (SceneFn)FUN_00350810);
}

/* 0x350810 */
void FUN_00350810(void)
{
    g_1ddeab8 = (int)g_1ddff04;
    g_1ddead0 = (int)g_3d4310;
    g_3d40a0 = (int)g_1de1158;
    FUN_002099d0(FUN_00348680);
}

/* 0x350850 */
void FUN_00350850(void)
{
    int *p;

    FUN_0010f948(s_405340);
    p = (int *)&g_1dedddc0 + 0x44 / 4 - 0x44 / 4;
    g_3d40b0 = p[0];
    FUN_00129f70(g_3d4530, &p[1]);
    g_3d4630 = p[0x44 / 4];
    g_1dedd80 = p[0x48 / 4];
    FUN_00129f70(g_3d4310, &p[0x4c / 4]);
    g_3d4410 = p[0x8c / 4];
    FUN_002099d0(FUN_003508e0);
}
