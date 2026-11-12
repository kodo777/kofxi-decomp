/* NON-MATCHING best attempt: best ~95%: 4 stub fns + FUN_003461c0 match structurally; remaining diff: result r must live in s0 (target frame 0x20, sq s0, move s0,v0) but ours keeps r in v0 (frame 0x10). Tried switch/if-chain, case order, int* cnt pointer local; not tried: register r, forcing r live across call */
#include "symbols.h"

extern char func_00346050[];
extern char FUN_003462c0[];
extern char D_343FF0[];
extern char g_1de00e0[];
extern char g_1de1158[];
extern char g_1de21d0[];
extern char g_1de3248[];
extern char *g_3d40a0;
extern void FUN_00346130(void);
extern void FUN_00346160(void);
extern void FUN_00346190(void);
extern void FUN_003123d0(void);
extern int FUN_00225ed8(void);
extern void FUN_00225ee8(void);
extern void FUN_001a48c0(int);
extern void FUN_002099d0(void *);
extern void task_setOrCreate(void *, int);

/* FUN_00346100 0x346100 */
void FUN_00346100(void)
{
    g_3d40a0 = g_1de00e0;
    FUN_00156350((int)func_00346050, (SceneFn)FUN_00346130);
}

void FUN_00346130(void)
{
    g_3d40a0 = g_1de1158;
    FUN_00156350((int)func_00346050, (SceneFn)FUN_00346160);
}

void FUN_00346160(void)
{
    g_3d40a0 = g_1de21d0;
    FUN_00156350((int)func_00346050, (SceneFn)FUN_00346190);
}

void FUN_00346190(void)
{
    g_3d40a0 = g_1de3248;
    FUN_00156350((int)func_00346050, (SceneFn)FUN_003123d0);
}

void FUN_003461c0(void)
{
    int r;
    int *cnt;
    FUN_00225ee8();
    r = FUN_00225ed8();
    cnt = (int *)&g_1dfbe90;
    *cnt = *cnt + 1;
    if (r == 0 && (unsigned)*cnt < 60)
        return;
    switch (r) {
    case -20000:
    case -20001:
        FUN_001a48c0(8);
        break;
    case -20002:
        FUN_001a48c0(60);
        break;
    case -20003:
        FUN_001a48c0(58);
        break;
    case -20004:
        FUN_001a48c0(6);
        break;
    default:
        FUN_001a48c0(8);
        break;
    }
    task_setOrCreate(D_343FF0, 1);
    FUN_002099d0(FUN_003462c0);
}
