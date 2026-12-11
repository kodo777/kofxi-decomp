/* NON-MATCHING best attempt: best 97.5%: parked phase 2026-12-11 (6 tries, none better): volatile casts on ea68/820 stores (identical), store order ea78,ea68,820,ea60,818 (worse: stores follow statement order, so the original order ea78,ea60,818,ea68,820 is right), early q=&g_1ddea68/r=&g_1dde820 locals (identical, propagated), block-scoped i/p (identical), p[i] instead of p+=i (worse, 818 store hoisted), register on i/p (identical). Which rule part breaks: not the scheduler. Pre-RA order matches (luis ea68/820 sink last as class 4, rule 4); in ours the colouring then reuses v1 for those two luis, so post-RA they can't move. Target coloured them a0/a2 (free after the jal), and the post-RA pass hoisted them by height (rule 3). The leftover diff is colour choice (vreg numbering/coalescing), not schedule order: permuter only. */
#include "symbols.h"
extern void FUN_00340fb0(void);
extern void FUN_00301ae0(int, int);
extern void stage_stopCameraAnim(void);
extern void stage_playCameraAnimOnce(int);
extern void scene_MainMenu(void);
extern int menu_stepSelectionVertical(int, int);
extern void menu_createItemTask(int, char, char, short, int, int);
extern int g_3d3790[];
extern unsigned char g_3d37a0[];

/* FUN_0033e400 0x33E400, 912 bytes */
void FUN_0033e400(void)
{
    switch (g_1dde818) {
    case 0:
        menu_createBackdropTask();
        g_1dde808 = 0;
        g_1dde7f8 = 0;
        FUN_00340fb0();
        g_1dde818++;
        break;
    case 1:
        if (!(g_1dde7d0 & 3) && g_1dde7c8 < 4) {
            switch (g_1dde7c8) {
            case 0:
            case 1:
            case 2:
                menu_createItemTask((int)scene_GalleryItemTask, 0, g_1dde7c8, -0x120, g_1dde7c8 * 32 + 0xc0, 32);
                g_1dde7c8++;
                break;
            case 3:
                menu_createItemTask((int)scene_GalleryItemTask, 1, 3, 0x280, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818++;
        }
        if (g_1dde7d0 < 0x55) {
            if (++g_1dde7d0 == 0x55) {
                stage_stopCameraAnim();
            }
        }
        g_1dde7d0++;
        break;
    case 2:
        if (g_1dde7d0 < 0x55) {
            if (++g_1dde7d0 == 0x55) {
                stage_stopCameraAnim();
            }
        }
        g_1dde808 = g_1dde800 = (signed char)menu_stepSelectionVertical((signed char)g_1dde800, 4);
        if (menu_checkButtonWithSound(0x2000, 3)) {
            g_1dde818 = 3;
            if (g_1dde808 == 3) {
                g_1dde818 = 4;
            } else {
                FUN_00301ae0(g_1dde808, 12);
            }
            g_1dde810 = 0;
        } else if (menu_checkButtonWithSound(0x4000, 3)) {
            g_1dde818 = 4;
            g_1dde810 = 0;
        }
        break;
    case 3:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            scene_setCurrent(g_3d3790[g_1dde808]);
            {
                register int i = g_1dde808;
                register unsigned char *p = g_3d37a0;
                g_1ddea78 = i;
                g_1ddea60 = 1;
                g_1dde818 = 0;
                p += i;
                g_1ddea68 = 0;
                g_1dde820 = *p;
            }
        }
        break;
    case 4:
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            scene_setCurrent((int)scene_MainMenu);
            g_1dde820 = 0;
            g_1dde800 = 4;
            g_1dde7f8 = 1;
            g_1dde818 = 9;
            stage_playCameraAnimOnce(1);
        }
        break;
    }
}
