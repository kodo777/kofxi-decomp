#include "symbols.h"
extern void pause_close(void);

/* practice_applySettings 0x33A220, 112 bytes */
/* desc: Applies the practice settings (control, gauges, health, stage), reloads the fight if needed and closes the pause menu. */
int practice_applySettings(void)
{
    practice_applySideControl();
    practice_applyGaugeMode();
    practice_resetMemberHealth();
    practice_changeStage();
    practice_applySettingsStub();
    g_1dde8d8 = 0;
    g_1dde8d0 = 0;
    if (practice_needsFightReload() != 0) {
        practice_reloadFight();
    }
    pause_close();
    return 1;
}
