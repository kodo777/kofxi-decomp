#include "symbols.h"

extern void FUN_0010f948(int);
extern void FUN_002099d0(void *);
extern void FUN_00347010(void);
extern void FUN_00347260(void *);
extern void FUN_0020fe58(int, int, void *, int);
extern void *FUN_001272d8(void *, int, int);
extern char s_405300[];
extern int g_1ddead0;
extern int g_3d40a0;
extern char g_3d4310[];
extern char g_1de1158[];
extern char g_1ddff04[];
extern void FUN_0034d670(void);
extern void FUN_00350700(void);
extern void FUN_00350740(void);
extern void FUN_003507a0(void);

/* FUN_003506e0 0x3506E0 */
void FUN_003506e0(void)
{
    FUN_00156350((int)FUN_00347010, (SceneFn)FUN_00350700);
}

/* FUN_00350700 */
void FUN_00350700(void)
{
    g_1ddeab8 = (int)g_1ddff04;
    g_1ddead0 = (int)g_3d4310;
    g_3d40a0 = (int)g_1de1158;
    FUN_002099d0(FUN_0034d670);
}

/* FUN_00350740 */
void FUN_00350740(void)
{
    int buf;
    FUN_001272d8(&buf, 0, 4);
    buf = g_3d40b0;
    FUN_0020fe58(g_1ddeab8, 0x1150, &buf, 4);
    FUN_0010f948((int)s_405300);
    FUN_00347260(FUN_003507a0);
}
