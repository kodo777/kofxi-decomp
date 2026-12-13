#include "divcheck.h"
#include "symbols.h"

extern int g_1ddea6c;
extern int g_3d3ee8[];
extern int pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern int menu_stepSelectionHorizontal(signed char, signed char);
extern int menu_stepSelectionVertical(signed char, signed char);
extern char s_404f08[];

/* scene_GalleryCursorTask 0x340870, 1440 bytes */
/* desc: Gallery list input task that moves the cursor, changes pages and opens the selected unlocked entry. */
void scene_GalleryCursorTask(int arg)
{
    unsigned v = pad_readButtons(2, 2, 0) & 0xffff;
    int go = 0;
    if (v & 0x200) {
        FUN_0014e3f0(0x126, 0);
        g_1ddea6c = 1;
        g_1dde818 = 3;
        g_1dde810 = 0;
        task_destroy((void *)arg);
        return;
    } else if (v & 0x100) {
        FUN_0014e3f0(0x126, 0);
        g_1ddea6c = -1;
        g_1dde818 = 3;
        g_1dde810 = 0;
        task_destroy((void *)arg);
        return;
    } else if (v & 0x2000) {
        if (g_1ddea7c) {
            FUN_0014e3f0(0x126, 0);
            g_1dde818 = 10;
            g_1dde810 = 0;
            task_destroy((void *)arg);
            return;
        }
        switch (g_1dde820) {
        case 15:
        case 16:
            if (scene_GalleryIsPageSlotUnlocked(g_1ddea68)) {
                FUN_0014e3f0(0x126, 0);
                g_1dde7e8 = 0;
                g_1dde818 = 9;
                g_1dde810 = 0;
                task_destroy((void *)arg);
                task_create(menu_fadeOutTask, s_404f08, 0, 0, 0);
                return;
            }
            break;
        case 17:
            if (g_1ddea68 + g_1ddea64 * 9 < 16) {
                if (scene_GalleryIsPageSlotUnlocked(g_1ddea68)) {
                    FUN_0014e3f0(0x126, 0);
                    scene_GalleryPlayDemo();
                    stage_releaseResources();
                }
            } else if (scene_GalleryIsPageSlotUnlocked(g_1ddea68)) {
                FUN_0014e3f0(0x126, 0);
                g_1dde7e8 = 0;
                g_1dde818 = 9;
                g_1dde810 = 0;
                task_destroy((void *)arg);
                task_create(menu_fadeOutTask, s_404f08, 0, 0, 0);
                return;
            }
            break;
        }
    } else if (v & 0x4000) {
        FUN_0014e3f0(0x13e, 0);
        g_1dde818 = 10;
        g_1dde810 = 0;
        task_destroy((void *)arg);
        return;
    }
    {
        unsigned t = g_1ddea78;
        unsigned a = g_3d3ee8[t];
        unsigned b = g_3d3ee8[t + 4];
        int x, s3, s2, s1, s0;
        if ((g_1ddea64 + 1) * a >= b) {
            a = b % a;
        }
        if (g_1ddea78 == 2) {
            if (a == 0) {
                s3 = 3;
                s2 = 3;
            } else {
                s3 = (int)a % 3;
                s2 = (int)a / 3;
            }
            x = g_1ddea68 % 3;
            s1 = g_1ddea68 / 3;
            if (s1 >= s2) {
                s0 = (signed char)menu_stepSelectionHorizontal(x, s3);
            } else {
                s0 = (signed char)menu_stepSelectionHorizontal(x, 3);
            }
            if (s0 >= s3) {
                s1 = (signed char)menu_stepSelectionVertical(s1, s2 + 1);
                g_1ddea7c = s1 == s2;
            } else {
                if (s2 > 0) {
                    s1 = (signed char)menu_stepSelectionVertical(s1, 4);
                }
                g_1ddea7c = s1 == 3;
            }
            g_1ddea68 = s0 + s1 * 3;
        } else {
            if (a == 0) {
                s2 = 6;
                s1 = 3;
            } else {
                s2 = (int)a % 6;
                s1 = (int)a / 6;
            }
            x = g_1ddea68 % 6;
            s3 = g_1ddea68 / 6;
            if (s3 >= s1) {
                s0 = (signed char)menu_stepSelectionHorizontal(x, s2);
            } else {
                s0 = (signed char)menu_stepSelectionHorizontal(x, 6);
            }
            if (s0 >= s2) {
                s3 = (signed char)menu_stepSelectionVertical(s3, s1 + 1);
                g_1ddea7c = s3 == s1;
            } else if (s1 > 0) {
                s3 = (signed char)menu_stepSelectionVertical(s3, 4);
                g_1ddea7c = s3 == 3;
            } else {
                s3 = (signed char)menu_stepSelectionVertical(s3, 2);
                g_1ddea7c = s3 == 1;
            }
            g_1ddea68 = s0 + s3 * 6;
        }
    }
}
