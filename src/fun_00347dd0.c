#include "symbols.h"

extern char g_3d4310[];
extern int g_3d4410;
struct SV { int a; int b[16]; int c; int d; int e[16]; int f; };
extern struct SV g_1dedddc0;
extern void FUN_00347010(void);
extern void FUN_00348550(void);

/* FUN_00347dd0 0x347DD0, 96 bytes */
void FUN_00347dd0(void)
{
    int *p;

    p = (int *)&g_1dedddc0 + 0x40 / 4 - 0x40 / 4;
    FUN_00129f70(g_3d4310, &p[0x40 / 4]);
    g_3d4410 = p[0x80 / 4];
    FUN_00156350((int)FUN_00347010, (SceneFn)FUN_00348550);
}
