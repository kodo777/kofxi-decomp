#include "symbols.h"
extern void pause_close(void);

/* FUN_0033a220 0x33A220, 112 bytes */
int FUN_0033a220(void)
{
    FUN_0033a790();
    practice_applyGaugeMode();
    FUN_0033a950();
    practice_changeStage();
    FUN_0033ba40();
    g_1dde8d8 = 0;
    g_1dde8d0 = 0;
    if (FUN_0033a750() != 0) {
        practice_reloadFight();
    }
    pause_close();
    return 1;
}
