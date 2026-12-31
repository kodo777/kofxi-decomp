#include "symbols.h"
extern void hud_drawPowerGaugeBar(int);
extern void hud_drawSkillGaugeBar(int);

/* FUN_00190d20 0x190D20, 80 bytes */
void FUN_00190d20(int *arg0)
{
    int s0 = **(int **)((char *)arg0 + 16) & 1;
    hud_drawPowerGaugeBar(s0);
    if (g_1d4d918 & 4) {
        hud_drawSkillGaugeBar(s0);
    }
}
