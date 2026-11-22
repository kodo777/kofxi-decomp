/* NON-MATCHING best attempt: best 83.8%: FUN_00350400 67.6%, target loads g_9bdae0 (lbu a1) only after sw g_9e9478 and hoists lui a0,0x1 first. FUN_00301fd0 is void(void) in src/, but calling it with no args gives 62.9% (temp goes to v1, 14 to v1): a0=14/a1=t really look like call args, so keep FUN_00301fd0(14,t). Also tried: function-pointer cast (jalr, worse), volatile-cast load of g_9bdae0 (no change). Untried: volatile g_9e9478 in symbols.h, g_gameMode=14 as the arg expression, t as unsigned int */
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
    unsigned char t;

    g_1ddfe48 = 0;
    g_9e9478 = 0x10000;
    t = *(volatile unsigned char *)&g_9bdae0;
    g_1ddfe40 = 0;
    g_gameMode = 14;
    g_9bdae0 = t | 2;
    FUN_00301fd0(14, t);
    FUN_00301ae0(0, 9);
    FUN_00301890();
    FUN_00350360(0);
}
