#include "symbols.h"
extern int FUN_00128ef8(void);
extern void stage_load(int a);

/* fun_00154680 0x154680, 128 bytes */
void FUN_00154680(void)
{
    int r;
    do {
        if (g_settings.opt0 == 1) {
            r = FUN_00128ef8() % 9;
        } else {
            r = FUN_00128ef8() % 17;
        }
    } while (r == g_stageId);
    stage_load(r);
    FUN_0014b510(g_stageId);
}
