#include "symbols.h"
extern void menu_loadGraphics(int, int);
extern void scene_ChallengeSelectItemTask();
#include "challenge.h"

extern char s_405580[];
extern unsigned char g_1dfbf18;
extern signed char g_3d9810[][2];
extern unsigned char (*g_3d9870[])(void);
extern unsigned char (*g_1dfbf20)(void);
extern void menu_createItemTask(void (*fn)(), int a, signed char b, int c, int d, int e);
extern void menu_createLastItemTask(void (*fn)(), int a, signed char b, int c, int d, int e);
extern int menu_stepSelectionVertical(signed char a, int b);
extern int menu_stepSelectionHorizontal(signed char a, int b);
extern int pad_readButtons(int a, int b, int c);
extern void FUN_0014e3f0(int a, int b);
extern void scene_MainMenuStartMode(unsigned char p);
extern void stage_playCameraAnimOnce(void);
extern void scene_MainMenu(void);

/* FUN_00352240 0x352240, 2288 bytes */
void s_352240(void)
{
    short s0, s1;
    short i;
    unsigned char *p;

    switch (g_1dde818) {
    case 0:
        menu_createBackdropTask();
        g_1dde808 = g_challenge.b00;
        g_1dde800 = g_1dde808 % 10;
        g_1dde7f8 = g_1dde808 / 10;
        g_1dde818++;
        g_1dfbf18 = 0;
        break;
    case 1:
        if (!(g_1dde7d0 & 3) && g_1dde7c8 < 6) {
            switch (g_1dde7c8) {
            case 0:
            case 2:
                menu_createItemTask(scene_ChallengeSelectItemTask, 0, g_1dde7c8, -640, g_1dde7c8 * 64 + 128, 80);
                g_1dde7c8++;
                break;
            case 1:
                menu_createItemTask(scene_ChallengeSelectItemTask, 1, g_1dde7c8, 640, g_1dde7c8 * 64 + 128, 96);
                g_1dde7c8++;
                break;
            case 3:
                menu_createLastItemTask(scene_ChallengeSelectItemTask, 1, g_1dde7c8, 640, g_1dde7c8 * 64 + 128, 96);
                g_1dde7c8++;
                break;
            case 4:
                menu_createItemTask(scene_ChallengeSelectItemTask, 0, 4, -288, 400, 96);
                g_1dde7c8++;
            case 5:
                menu_createItemTask(scene_ChallengeSelectItemTask, 1, 5, 640, 400, 480);
                g_1dde7c8++;
                break;
            }
        }
        g_1dde7d0++;
        if ((g_1dde810 & 1) && (g_1dde810 & 2)) {
            g_1dde818++;
            challenge_resetUiState();
            task_create(scene_ChallengeSelectCursorTask, s_405580, 0, 0, 0);
        }
        break;
    case 2:
        s0 = pad_readButtons(2, 0, 0);
        s1 = g_1dde800;
        if (g_1dde7f8 < 4)
            g_1dde800 = (signed char)menu_stepSelectionHorizontal(g_1dde800, 10);
        if (s1 == g_1dde800)
            g_1dde7f8 = (signed char)menu_stepSelectionVertical(g_1dde7f8, 5);
        g_1dde808 = g_1dde800 + g_1dde7f8 * 10;
        if (((s0 & 0x2000) && g_1dde808 >= 40) || (s0 & 0x4000)) {
            if (s0 & 0x2000)
                FUN_0014e3f0(294, 0);
            else
                FUN_0014e3f0(318, 0);
            g_1dde818 = 9;
            g_1dde810 = 0;
        } else if (s0 & 0x2000) {
            FUN_0014e3f0(294, 0);
            menu_loadGraphics(g_1dde808, 10);
            task_create(scene_ChallengeSelectDetailTask, s_405580, 0, 0, 0);
            g_1dfbf28 = 0.95f;
            g_1dde818 = 3;
        }
        break;
    case 3:
        s0 = pad_readButtons(2, 0, 0);
        if (s0 & 0x2000) {
            FUN_0014e3f0(294, 0);
            g_9e9720 = (pad_readButtons(0, 0, 0x2000) != 0) ^ 1;
            task_create(menu_closeBarsTask, s_405580, 0, 0, 0);
            g_1dde7e0 = 0;
            g_1dde810 = 0;
            g_1dde818 = 4;
        } else if (s0 & 0x4000) {
            FUN_0014e3f0(318, 0);
            g_1dde818 = 2;
        } else if (s0 & 0x200) {
            FUN_0014e3f0(294, 0);
            g_1dde818 = 5;
            if (++g_1dde808 >= 40)
                g_1dde808 = 0;
        } else if (s0 & 0x100) {
            FUN_0014e3f0(294, 0);
            g_1dde818 = 5;
            if (--g_1dde808 < 0)
                g_1dde808 = 39;
        }
        break;
    case 4:
        if (g_1dde810 & 8) {
            challenge_resetState();
            g_challenge.b00 = g_1dde808;
            g_settings.arcadeMode = 1;
            g_settings.opt3 = 0;
            g_challenge.h3a = 99;
            g_challenge.b45 = 5;
            g_challenge.b46 = 5;
            g_1dde808 = 2;
            g_settings.playStyle = g_3d9810[g_challenge.b00][1];
            g_challenge.b2c = g_3d9810[g_challenge.b00][0];
            if (g_challenge.b2c == 253) {
                p = g_1dde830;
                for (i = 0; i < 48; i++) {
                    if (i >= 33 && i <= 37)
                        *p = 0;
                    else
                        *p = 255;
                    p++;
                }
                for (i = 0; i < 3; i++)
                    g_challenge.b2d[i] = menu_pickRandomPoolChara();
                g_challenge.b2c = 0;
            }
            if (g_challenge.b2c == 252) {
                g_challenge.b2d[0] = 0;
                g_challenge.b2d[1] = 4;
                g_challenge.b2d[2] = 2;
                g_challenge.b2c = 0;
            }
            if (g_challenge.b2c == 241) {
                g_challenge.b2d[0] = 30;
                g_challenge.b2d[1] = 31;
                g_challenge.b2d[2] = 32;
                g_challenge.b2c = 0;
            }
            g_1dde808 = 0;
            g_challenge.b30 = 3;
            if (g_settings.playStyle == 1) {
                g_1dde808 = 2;
                g_challenge.b30 = 1;
            }
            g_challenge.perSide[0] = 112;
            g_challenge.perSide[1] = 112;
            g_challenge.h40 = 112;
            g_challenge.h42 = 112;
            g_1d4d918 = 0;
            g_1dfbf20 = g_3d9870[g_challenge.b00];
            g_1dfbf20();
            scene_MainMenuStartMode(g_9e9720);
            challenge_resetUiState();
            g_1dde818 = 10;
        }
        break;
    case 5:
        g_1dde800 = g_1dde808 % 10;
        g_1dde7f8 = g_1dde808 / 10;
        menu_loadGraphics(g_1dde808, 10);
        task_create(scene_ChallengeSelectDetailTask, s_405580, 0, 0, 0);
        g_1dfbf28 = 0.95f;
        g_1dde818 = 3;
        break;
    case 9:
        g_1dde7d0++;
        if (g_1dde7d0 > 30) {
            scene_setCurrent((int)scene_MainMenu);
            g_1dde820 = 0;
            g_1dde818 = 9;
            g_1dde800 = 4;
            g_1dde7f8 = 0;
            g_gameMode = 0;
            stage_playCameraAnimOnce();
            scene_setCurrent((unsigned int)scene_MainMenu);
        }
        break;
    }
}
