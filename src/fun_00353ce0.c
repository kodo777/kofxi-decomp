#include "symbols.h"
extern void menu_loadGraphics(int, int);
#include "challenge.h"

extern unsigned char g_9e9730;
extern void challenge_queuePlayCountUnlocks(int, int);
extern void pause_setPage(void *);
extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);
/* caller-side view: the original call site sign-extends (short), the callee matches as unsigned short */
void unlock_queueFlag(short a);

/* challenge_closeBarsTask 0x353CE0, 480 bytes */
/* desc: closes black bars from top and bottom, then returns to the main menu on a clear or opens the retry prompt */
void challenge_closeBarsTask(int a)
{
    g_1dde7e0 += 2;
    if (g_1dde7e0 > 32 && !(g_1dde810 & 8)) {
        int t =g_1dde810 | 8;
        g_1dde7e0 = 32;
        g_1dde810 = t;
        g_9bec78++;
        challenge_queuePlayCountUnlocks(t, 32);
        slots_releaseAll();
        gfx_setFadeColors(0, 0, 0);
        if ((*(volatile unsigned char *)&g_challenge.b0b) & 1) {
            int s = (*(short *)&g_challenge.h32);
            if (s != 0) {
                unlock_queueFlag(s);
            }
            if (challenge_isAllCleared() != 0) {
                unlock_queueAllRemaining();
                scene_GalleryUnlockAll();
            }
            scene_setCurrent((int)scene_MainMenu_F);
        } else {
            g_9e9738 = 1;
            g_9e9730 = g_9e9720;
            *(int *)&g_1dde8e8 = 1;
            menu_loadGraphics(0, 9);
            pause_setPage((void *)pause_challengeRetryPromptPage);
        }
    }
    if (g_1dde7e0 > 32) {
        g_1dde7e0 = 32;
    }
    gfx_queueUiQuad(0, -16, -2, 640, g_1dde7e0 * 8, 0, 0, 32, 32, 255, 0, 1);
    gfx_queueUiQuad(0, 464 - g_1dde7e0 * 8, -2, 640, g_1dde7e0 * 8, 0, 0, 32, 32, 255, 0, 1);
}
