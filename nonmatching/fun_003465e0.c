/* NON-MATCHING best attempt: best 99.6%: only reg alloc differs (target holds consts 2 and 13 in a0, ours v0); tried if-chain, nested, switch, int v, K&R unprototyped FUN_001a48c0 */
#include "symbols.h"

/* 0x3465E0..0x3466F0: scene-style init stubs, 272 bytes */
extern void FUN_0010f948(char *s);
extern int  FUN_003430a0(void);
extern void FUN_001a48c0();
extern void FUN_002099d0(void *fn);
extern void task_setOrCreate(void *fn, int a);
extern void FUN_0020a1d0(void);
extern void FUN_00347280(void);
extern void D_343FF0(void);
extern void FUN_003466f0(void);
extern char s_405160[];

void FUN_00346600(void);

void s_3465e0(void)
{
    FUN_00156350((int)FUN_0020a1d0, (SceneFn)FUN_00346600);
}

void FUN_00346600(void)
{
    FUN_002099d0(FUN_00347280);
}

void FUN_00346610(void)
{
    unsigned short v;

    FUN_0010f948(s_405160);
    v = g_1dfbe90;
    if (FUN_003430a0() == 0) {
        v = 16;
    }
    if (v == 2) {
        FUN_001a48c0(3);
    } else {
        if (v == 15) {
            FUN_001a48c0();
        } else {
            if (v == 16) {
                FUN_001a48c0(59);
            } else if (v == 13) {
                FUN_001a48c0(1);
            } else {
                FUN_001a48c0();
            }
        }
    }
    task_setOrCreate(D_343FF0, 1);
    g_1dfbe90 = 120;
    FUN_002099d0(FUN_003466f0);
}
