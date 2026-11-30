#include "symbols.h"

/* 0x3465E0..0x3466F0: scene-style init stubs, 272 bytes */
extern void FUN_0010f948(char *s);
extern void net_loadMessageFile();
extern void FUN_002099d0(void *fn);
extern void FUN_00347280(void);
extern void D_343FF0(void);
extern char s_405160[];

void s_3465e0(void)
{
    scene_setCurrentAndNext((int)FUN_0020a1d0, (SceneFn)FUN_00346600);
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
    if (net_isInterfaceUp() == 0) {
        v = 16;
    }
    if (v == 2) {
        net_loadMessageFile(3);
    } else {
        if (v == 15) {
            net_loadMessageFile(2);
        } else {
            if (v == 16) {
                net_loadMessageFile(59);
            } else if (v == 13) {
                net_loadMessageFile(1);
            } else {
                net_loadMessageFile(13);
            }
        }
    }
    task_setOrCreate(D_343FF0, 1);
    g_1dfbe90 = 120;
    FUN_002099d0(net_errorConfirmLoop);
}
