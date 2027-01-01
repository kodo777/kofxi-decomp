#include "symbols.h"

/* hud_powerSkillGaugeBarsTask 0x190D20, 80 bytes */
/* desc: Per-side task that draws the side's power gauge bar and, when bit 4 of g_1d4d918 is set, its skill gauge bar. */
void hud_powerSkillGaugeBarsTask(Task *t)
{
    int s0 = *(int *)t->work & 1;
    hud_drawPowerGaugeBar(s0);
    if (g_1d4d918 & 4) {
        hud_drawSkillGaugeBar(s0);
    }
}
