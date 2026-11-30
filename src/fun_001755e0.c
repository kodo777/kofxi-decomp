#include "symbols.h"

/* hud_updateCredits 0x1755E0, 192 bytes */
/* desc: Chooses, by scene and settings, whether to run one of the two credit display routines. */
void hud_updateCredits(unsigned char *a, void *b)
{
    if (!(g_9bdae0 & 1)) {
        if (g_sceneId & 0xFF00) {
            if (a[0] == 0) {
                if (a[1] == 0) {
                    hud_drawCreditsStub(b);
                } else {
                    hud_drawCredits(b);
                }
            }
        } else if (g_sceneId == 8 && g_settings.b08 != 1) {
            if (a[0] == 0) {
                if (a[1] == 0) {
                    hud_drawCreditsStub(b);
                } else {
                    hud_drawCredits(b);
                }
            }
        }
    }
}
