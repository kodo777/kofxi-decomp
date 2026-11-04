/* NON-MATCHING best attempt: best 83.8%: FUN_003503f0 tail-call matches 100% but FUN_00350400 (67.6%) differs in lui/lbu scheduling: target hoists lui a0,0x1 and lui v0 g_9bdae0 earlier; tried temp t (u8/int), statement order, FUN_00301fd0(14,t) args */
#include "symbols.h"

extern void FUN_00343630(void (*)(void));
extern void FUN_00301fd0(int, int);
extern void FUN_00301ae0(int, int);
extern void FUN_00301890(void);
extern void FUN_00350360(int);
void FUN_00350400(void);

/* FUN_003503f0 0x3503F0, 128 bytes */
void FUN_003503f0(void)
{
    FUN_00343630(FUN_00350400);
}

void FUN_00350400(void)
{
    int t;

    g_1ddfe48 = 0;
    g_9e9478 = 0x10000;
    t = g_9bdae0;
    g_1ddfe40 = 0;
    g_gameMode = 14;
    g_9bdae0 = t | 2;
    FUN_00301fd0(14, t);
    FUN_00301ae0(0, 9);
    FUN_00301890();
    FUN_00350360(0);
}
