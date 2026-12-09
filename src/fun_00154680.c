#include "symbols.h"
extern int FUN_00128ef8(void);
extern void stage_load(int a);

/* fun_00154680 0x154680, 128 bytes */
/* desc: Picks a random stage different from the current one, loads it and loads its sound file. */
void stage_loadRandomOther(void)
{
    int r;
    do {
        if (g_settings.arcadeMode == 1) {
            r = FUN_00128ef8() % 9;
        } else {
            r = FUN_00128ef8() % 17;
        }
    } while (r == g_stageId);
    stage_load(r);
    snd_loadStageBankSync(g_stageId);
}
