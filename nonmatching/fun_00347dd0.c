/* NON-MATCHING best attempt: best 59.2%: target keeps &g_1dedddc0 in s0 (32-byte frame, sq s0); ours folds base into lui/addiu, 16-byte frame. Tried struct/int* /literal-addr pointer, reassigned p; same as 0x34b300 */
#include "symbols.h"

extern char g_3d4310[];
extern int g_3d4410;
extern int g_1dedddc0[];
extern void FUN_00347010(int);
extern void FUN_00348550(int);

/* fun_00347dd0 0x347DD0, 96 bytes */
void FUN_00347dd0(void)
{
    int *p;
    p = g_1dedddc0;
    FUN_00129f70(g_3d4310, (int)(p + 16));
    g_3d4410 = *(int *)((char *)p + 0x80);
    p = 0;
    FUN_00156350((int)FUN_00347010, FUN_00348550);
}
