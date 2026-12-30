#include "symbols.h"
#include "challenge.h"

extern unsigned char g_9e9730;

void practice_inputPaletteOpenTask(void), pause_practiceSettingsPage(void), pause_practiceMenuPage(void), pause_openCommandListDirect(void), pause_versusMenuPage(void), pause_challengeMenuPage(void), pause_defaultMenuPage(void);
#define D_33BA50 ((void *)practice_inputPaletteOpenTask)
#define D_337E70 ((void *)pause_practiceSettingsPage)
#define D_33C510 ((void *)pause_practiceMenuPage)
#define D_3070A0 ((void *)pause_openCommandListDirect)
#define D_306830 ((void *)pause_versusMenuPage)
#define D_3061F0 ((void *)pause_challengeMenuPage)
#define D_305DF0 ((void *)pause_defaultMenuPage)
extern char D_00403298[];
int pad_readButtons(int a, int b, int c);
void practice_initSettingsMenu(int a);
void pause_setPage(void *a);

/* pause_open 0x3054D0, 1040 bytes */
/* desc: Sets the pause flag and picks the first pause page from the game mode and pause type. */
void pause_open(void)
{
    if (g_gameMode != 8) {
        slots_releaseForPause();
    }
    if (g_9bd590 == 0 && g_9e9738 == 0) {
        g_9e9738 = 1;
        if (g_gameMode == 8) {
            if (g_9e95c8 != 0) {
                g_9e9738 = 0;
            }
            switch (g_9e95c0) {
            case 0:
                if (pad_readButtons(g_9e9748, 0, 8) == 0 && g_1d11d40 != 0) {
                    g_9e9738 = 0;
                }
                practice_initSettingsMenu(0);
                pause_setPage(D_337E70);
                break;
            case 9:
                pause_setPage(D_33C510);
                g_1dde818 = 0;
                break;
            case 1:
                slots_releaseForPause();
                g_9e9730 = 0;
                pause_setPage(D_3070A0);
                break;
            case 2:
                slots_releaseForPause();
                g_9e9730 = 1;
                pause_setPage(D_3070A0);
                break;
            case 7:
                g_9e9730 = 0;
                *(int *)&g_1dde8e8 = 0;
                g_9e9738 = 0;
                task_create(D_33BA50, D_00403298, 0, 0, 0);
                g_9bd590 = 1;
                break;
            case 8:
                g_9e9730 = 1;
                *(int *)&g_1dde8e8 = 0;
                g_9e9738 = 0;
                task_create(D_33BA50, D_00403298, 0, 0, 0);
                g_9bd590 = 1;
                break;
            default:
                practice_initSettingsMenu(0);
                pause_setPage(D_337E70);
                break;
            }
            goto clear;
        } else {
            switch (g_9e95c0) {
            case 1:
                g_9e9730 = 0;
                pause_setPage(D_3070A0);
                return;
            case 2:
                g_9e9730 = 1;
                pause_setPage(D_3070A0);
                return;
            default:
                g_9e9730 = 0;
                switch (g_gameMode) {
                case 14:
                    if (g_9bea2e == 8) {
                        g_9e9730 = 1;
                    }
                    pause_setPage((void *)FUN_00305a00);
                    break;
                case 1:
                case 3:
                case 5:
                    if (pad_readButtons(1, 0, 8) != 0) {
                        g_9e9730 = 1;
                    }
                    pause_setPage(D_306830);
                    break;
                case 7:
                    if (g_challenge.b0b != 0) {
                        g_9e9738 = 0;
                        return;
                    }
                    if (pad_readButtons(1, 0, 8) != 0) {
                        g_9e9730 = 1;
                    }
                    pause_setPage(D_3061F0);
                    break;
                default:
                    if (pad_readButtons(1, 0, 8) != 0 &&(g_9bdb10 & 2)) {
                        g_9e9730 = 1;
                    }
                    pause_setPage(D_305DF0);
                    break;
                }
                *(int *)&g_1dde8e8 = 0;
                g_1dde8f0 = 0;
                g_1dde818 = 0;
                pause_createOverlayTask();
            clear:
                g_9bea22 &= 0xFFF7;
                g_9bea2e &= 0xFFF7;
                break;
            }
        }
    }
}
