#include "symbols.h"
extern void menu_loadGraphics(int, int);
extern int g_9bda40;
extern unsigned char g_9e9730;
extern unsigned char g_9bd9f8;
extern int g_1dde8e0;
extern char D_403598[];
#define G_SEL (*(volatile int *)&g_1dde8e8)
typedef struct {
    unsigned short x, y;
    char text[40];
} MenuEnt;
extern MenuEnt D_403350[];
extern MenuEnt D_4032A0[];
extern MenuEnt D_403540[];
#include "challenge.h"
extern char D_4035A0[];
extern MenuEnt D_403430[6];
extern char pause_challengeRetryPage[];
extern char D_4035A8[];
extern int pad_readButtons(int, int, int);
extern void FUN_0014e3f0(int, int);
extern signed char menu_moveCursorUpDown(int, int, int);
extern void pause_setPage(void *);
extern void file_invalidateLoadCache(void);
extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);
void pause_runPage(void);
void FUN_00305a00(void);
void pause_defaultMenuPage(void);
void pause_challengeMenuPage(void);
void pause_challengeRetryPromptPage(void);
void pause_versusMenuPage(void);

/* pause_runPage 0x3059F0, 16 bytes */
/* desc: Calls the current pause menu page function each paused frame. */
void pause_runPage(void)
{
    ((void (*)(void))g_1d11d40)();
}

/* FUN_00305a00 0x305A00 */
void FUN_00305a00(void)
{
    short i;
    short pad;
    char *q;
    MenuEnt *p;

    if (g_9bda40 > 0) {
        g_9bda40 = 300;
    }
    if (pad_readButtons(g_9e9730, 0, 8) != 0) {
        pause_close();
        return;
    }
    for (i = 0, q = (char *)D_403350, p = D_403350; i < 5; i++, q += 44, p++) {
        g_1dde8e0 = (g_1dde8f0 != i);
        menu_drawText(p->x, p->y, q + 4, g_1dde8e0);
        if (g_1dde8f0 == i) {
            menu_drawText(p->x - 18, p->y, D_403598, 0);
        }
    }
    pad = pad_readButtons(g_9e9730, 0, 0);
    if (g_1dde818 == 0) {
        if (pad_readButtons(g_9e9730, 1, 0x6000) == 0) {
            g_1dde8f0 = menu_moveCursorUpDown((signed char)g_1dde8f0, 5, (signed char)(g_9e9730 + 1));
        }
        if (menu_isButtonPressedNoDir(0x2000, (signed char)(g_9e9730 + 1)) != 0 && g_1dde8f0 == 0) {
            pause_close();
        } else if (menu_isButtonPressedNoDir(0x4000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x13e, 0);
            pause_close();
        } else if (menu_isButtonPressedNoDir(0x2000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x126, 0);
            switch (g_1dde8f0) {
            case 1:
                pause_close();
                task_initPool();
                slots_releaseAll();
                side_resetRecord(0);
                side_resetRecord(1);
                g_9bd9f8 = 0;
                scene_setCurrent((int)scene_CharaSelect);
                break;
            case 2:
                pause_setPage(pause_openCommandList);
                break;
            case 3:
                g_1dde808 = 0;
                g_1dde818 = 0;
                pause_setPage(pause_keyConfigPage);
                break;
            case 4:
                g_1dde818 = 1;
                G_SEL = 0;
                break;
            }
        }
    } else {
        if ((short)pad & 0xa0) {
            FUN_0014e3f0(0x125, 0);
            G_SEL = (G_SEL != 0) ^ 1;
        } else if (menu_isButtonPressedNoDir(0x2000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x126, 0);
            if (G_SEL == 1) {
                pause_setPage(pause_quitToMainMenu);
            } else {
                g_1dde818 = 0;
            }
        } else if (menu_isButtonPressedNoDir(0x4000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x13e, 0);
            g_1dde818 = 0;
        }
        pause_drawYesNo();
    }
}
/* pause_defaultMenuPage 0x305DF0, 1024 bytes */
/* desc: Four-item pause menu used by the default game modes, with a quit confirmation. */
void pause_defaultMenuPage(void)
{
    short i;
    short pad;
    char *q;
    MenuEnt *p;
    MenuEnt *r;

    if (g_9bda40 > 0) {
        g_9bda40 = 300;
    }
    if (pad_readButtons(g_9e9730, 0, 8) != 0) {
        pause_close();
        return;
    }
    for (i = 0, q = (char *)D_4032A0, p = D_4032A0, r = D_403350; i < 4; i++, q += 44, p++, r++) {
        g_1dde8e0 = (g_1dde8f0 != i);
        menu_drawText(p->x, p->y, q + 4, g_1dde8e0);
        if (g_1dde8f0 == i) {
            menu_drawText(r->x - 18, r->y, D_403598, 0);
        }
    }
    menu_drawText(D_403540[g_9e9730].x, D_403540[g_9e9730].y, D_403540[g_9e9730].text, 2);
    pad = pad_readButtons(g_9e9730, 0, 0);
    if (g_1dde818 == 0) {
        if (pad_readButtons(g_9e9730, 1, 0x6000) == 0) {
            g_1dde8f0 = menu_moveCursorUpDown((signed char)g_1dde8f0, 4, (signed char)(g_9e9730 + 1));
        }
        if (menu_isButtonPressedNoDir(0x2000, (signed char)(g_9e9730 + 1)) != 0 && g_1dde8f0 == 0) {
            pause_close();
        } else if (menu_isButtonPressedNoDir(0x4000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x13e, 0);
            pause_close();
        } else if (menu_isButtonPressedNoDir(0x2000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x126, 0);
            switch (g_1dde8f0) {
            case 1:
                pause_setPage(pause_openCommandList);
                break;
            case 2:
                g_1dde808 = 0;
                g_1dde818 = 0;
                pause_setPage(pause_keyConfigPage);
                break;
            case 3:
                g_1dde818 = 1;
                G_SEL = 0;
                break;
            }
        }
    } else {
        if ((short)pad & 0xa0) {
            FUN_0014e3f0(0x125, 0);
            G_SEL = (G_SEL != 0) ^ 1;
        } else if (menu_isButtonPressedNoDir(0x2000, (signed char)(g_9e9730 + 1)) != 0) {
            if (G_SEL == 1) {
                FUN_0014e3f0(0x126, 0);
                pause_setPage(scene_MainMenu_A);
            } else {
                FUN_0014e3f0(0x13e, 0);
                g_1dde818 = 0;
            }
        } else if (menu_isButtonPressedNoDir(0x4000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x13e, 0);
            g_1dde818 = 0;
        }
        menu_drawYesNo();
    }
}
/* desc: Six-item pause menu for challenge mode (game mode 7). */
void pause_challengeMenuPage(void)
{
    short i;
    short pad;
    MenuEnt *q, *p;

    if (g_9bda40 > 0) {
        g_9bda40 = 300;
    }
    if (pad_readButtons(g_9e9730, 0, 8) != 0) {
        menu_loadGraphics(0, 9);
        pause_close();
        return;
    }
    pad = pad_readButtons(g_9e9730, 0, 0);
    if (g_1dde818 == 0) {
        if (pad_readButtons(g_9e9730, 1, 0x6000) == 0) {
            g_1dde8f0 = menu_moveCursorUpDown(*(signed char *)&g_1dde8f0, 6, (signed char)(g_9e9730 + 1));
        }
        if (menu_isButtonPressedNoDir(0x2000, (signed char)(g_9e9730 + 1)) != 0 && g_1dde8f0 == 0) {
            pause_close();
        } else if (menu_isButtonPressedNoDir(0x4000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x13E, 0);
            pause_close();
        } else if (menu_isButtonPressedNoDir(0x2000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x126, 0);
            switch (g_1dde8f0) {
            case 1:
                pause_setPage(pause_openCommandList);
                break;
            case 2:
                g_1dde808 = 0;
                g_1dde818 = 0;
                pause_setPage(pause_keyConfigPage);
                break;
            case 3:
                file_invalidateLoadCache();
                menu_loadGraphics(g_challenge.b00, 0xB);
                task_create(pause_challengeDetailTask, D_4035A0, 0, 0, 0);
                g_1dde810 = 0;
                g_1dfbf28 = 0.95f;
                g_1dde818 = 1;
                return;
            case 4:
            case 5:
                g_1dde818 = 2;
                G_SEL = 0;
                break;
            }
        }
    } else if (g_1dde818 == 1) {
        if (g_1dde810 & 2) {
            if (menu_isButtonPressedNoDir(0x2000, (signed char)(g_9e9730 + 1)) != 0 || menu_isButtonPressedNoDir(0x4000, (signed char)(g_9e9730 + 1)) != 0) {
                file_invalidateLoadCache();
                menu_loadGraphics(0, 9);
                g_1dde818 = 0;
            }
        }
        return;
    } else {
        if (pad & 0xA0) {
            FUN_0014e3f0(0x125, 0);
            G_SEL = (G_SEL != 0) ^ 1;
        } else if (menu_isButtonPressedNoDir(0x2000, (signed char)(g_9e9730 + 1)) != 0) {
            if (G_SEL == 1) {
                if (g_1dde8f0 == 4) {
                    FUN_0014e3f0(0x126, 0);
                    pause_setPage(pause_challengeRestartPage);
                } else {
                    FUN_0014e3f0(0x126, 0);
                    pause_setPage(scene_MainMenu_B);
                }
            } else {
                FUN_0014e3f0(0x13E, 0);
                g_1dde818 = 0;
            }
        } else if (menu_isButtonPressedNoDir(0x4000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x13E, 0);
            g_1dde818 = 0;
        }
        menu_drawYesNoAt(0xF8, 0x110, G_SEL);
    }
    q = D_403430;
    p = D_403430;
    for (i = 0; i < 6; i++, q++, p++) {
        g_1dde8e0 = g_1dde8f0 != i;
        menu_drawText(p->x, p->y, q->text, g_1dde8e0);
        if (g_1dde8f0 == i) {
            menu_drawText(p->x - 18, p->y, D_403598, 0);
        }
    }
}
/* pause_challengeRetryPromptPage 0x3066E0, 336 bytes */
/* desc: Pause page with a Yes/No prompt that opens the challenge retry page on Yes. */
void pause_challengeRetryPromptPage(void)
{
    if (g_9bda40 > 0) {
        g_9bda40 = 300;
    }
    if ((short)pad_readButtons(g_9e9730, 0, 0) & 0xA0) {
        FUN_0014e3f0(0x125, 0);
        G_SEL = (G_SEL != 0) ^ 1;
    } else if (menu_isButtonPressedNoDir(0x2000, (signed char)(g_9e9730 + 1)) != 0) {
        FUN_0014e3f0(0x126, 0);
        if (G_SEL == 1) {
            pause_setPage(pause_challengeRetryPage);
        } else {
            pause_setPage(scene_MainMenu_B);
        }
    }
    gfx_queueUiQuad(-96, -96, -2, 768, 576, 0, 0, 32, 32, 255, 0, 1);
    menu_drawTextCentered(320, 164, D_4035A8, 0);
    menu_drawYesNoCentered(320, 200, G_SEL);
}
/* pause_versusMenuPage 0x306830, 1120 bytes */
/* desc: Five-item pause menu for the versus modes, including return to character select. */
void pause_versusMenuPage(void)
{
    short i;
    short pad;
    char *q;
    MenuEnt *p;

    if (g_9bda40 > 0) {
        g_9bda40 = 300;
    }
    if (pad_readButtons(g_9e9730, 0, 8) != 0) {
        pause_close();
        return;
    }
    for (i = 0, q = (char *)D_403350, p = D_403350; i < 5; i++, q += 44, p++) {
        g_1dde8e0 = (g_1dde8f0 != i);
        menu_drawText(p->x, p->y, q + 4, g_1dde8e0);
        if (g_1dde8f0 == i) {
            menu_drawText(p->x - 18, p->y, D_403598, 0);
        }
    }
    menu_drawText(D_403540[g_9e9730].x, D_403540[g_9e9730].y, D_403540[g_9e9730].text, 2);
    pad = pad_readButtons(g_9e9730, 0, 0);
    if (g_1dde818 == 0) {
        if (pad_readButtons(g_9e9730, 1, 0x6000) == 0) {
            g_1dde8f0 = menu_moveCursorUpDown((signed char)g_1dde8f0, 5, (signed char)(g_9e9730 + 1));
        }
        if (menu_isButtonPressedNoDir(0x2000, (signed char)(g_9e9730 + 1)) != 0 && g_1dde8f0 == 0) {
            pause_close();
        } else if (menu_isButtonPressedNoDir(0x4000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x13e, 0);
            pause_close();
        } else if (menu_isButtonPressedNoDir(0x2000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x126, 0);
            switch (g_1dde8f0) {
            case 1:
                G_SEL = 0;
                g_1dde818 = 1;
                break;
            case 2:
                pause_setPage(pause_openCommandList);
                break;
            case 3:
                g_1dde808 = 0;
                g_1dde818 = 0;
                pause_setPage(pause_keyConfigPage);
                break;
            case 4:
                g_1dde818 = 1;
                G_SEL = 0;
                break;
            }
        }
    } else {
        if ((short)pad & 0xa0) {
            FUN_0014e3f0(0x125, 0);
            G_SEL = (G_SEL != 0) ^ 1;
        } else if (menu_isButtonPressedNoDir(0x2000, (signed char)(g_9e9730 + 1)) != 0) {
            if (G_SEL == 1) {
                FUN_0014e3f0(0x126, 0);
                if (g_1dde8f0 == 1) {
                    pause_close();
                    task_initPool();
                    slots_releaseAll();
                    side_resetSlot(0);
                    side_resetSlot(1);
                    g_9bd9f8 = 0;
                    scene_setCurrent((int)scene_CharaSelect);
                } else {
                    pause_setPage(scene_MainMenu_A);
                }
            } else {
                FUN_0014e3f0(0x13e, 0);
                g_1dde818 = 0;
            }
        } else if (menu_isButtonPressedNoDir(0x4000, (signed char)(g_9e9730 + 1)) != 0) {
            FUN_0014e3f0(0x13e, 0);
            g_1dde818 = 0;
        }
        pause_drawYesNo();
    }
}
