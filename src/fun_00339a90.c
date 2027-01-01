#include "symbols.h"

extern int pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern void pause_drawPracticeConfirm();   /* K&R-style, as its definition (0x339D30) */
extern char s_404b90[];
#define G_SEL (*(int *)&g_1dde8e8)

/* pause_practiceSettingsConfirmCharaSelect 0x339A90, 336 bytes */
/* desc: Yes/no confirmation state that on yes leaves practice through the mode setup scene, otherwise returns to the settings
 * task. */
void pause_practiceSettingsConfirmCharaSelect(int arg0)
{
    int v;
    if (g_practice.o0 == 1) {
        v = pad_readButtons(2, 2, 0) & 0xffff;
    } else {
        v = pad_readButtons(g_9e9748, 0, 0) & 0xffff;
    }
    if (v & 0x2000) {
        if (G_SEL == 0) {
            FUN_0014e3f0(0x126, 0);
            scene_change(pause_practiceSettingsTask, arg0);
        } else {
            FUN_0014e3f0(0x126, 0);
            slots_resetGlobals();
            task_create(menu_closeBarsTask, s_404b90, 0, 0, 0);
            task_destroy((void *)arg0);
            g_1dde818 = 4;
        }
    } else if (v & 0x4000) {
        FUN_0014e3f0(0x13e, 0);
        scene_change(pause_practiceSettingsTask, arg0);
    } else if (v & 0xa0) {
        FUN_0014e3f0(0x125, 0);
        G_SEL = !(G_SEL != 0);
    }
    practice_drawSettingsCursor();
    pause_drawPracticeConfirm(0);
}
