#include "symbols.h"

extern char s_3d2730[], s_3d273c[], s_3d2748[], s_3d2754[], s_3d2760[], s_3d276c[];
extern int g_3d2830[];
extern int g_3d2834[];
extern void gfx_drawUiPartSizedZAlpha(char *, int, int, int, int, int, int);

/* practice_drawSettingsCursor 0x3392E0, 480 bytes */
#pragma push
#pragma opt_propagation off
/* desc: Draws the highlight bar behind the selected row of the practice settings menu. */
void practice_drawSettingsCursor(void)
{
    int i, p;
    int x = g_3d2830[g_1dde8f0 * 2];
    register int y = g_3d2834[g_1dde8f0 * 2];
    if (g_1dde8f0 == 0) {
        gfx_drawUiPartSizedZAlpha(s_3d2730, x, y, -22487, 32, 32, 255);
        gfx_drawUiPartSizedZAlpha(s_3d273c, x + 32, y, -22487, 128, 32, 255);
        gfx_drawUiPartSizedZAlpha(s_3d2748, x + 160, y, -22487, 32, 32, 255);
    } else if (g_1dde8f0 == 14) {
            y -= 24;
            gfx_drawUiPartSizedZAlpha(s_3d2730, x, y, -22487, 32, 32, 255);
            gfx_drawUiPartSizedZAlpha(s_3d273c, x + 32, y, -22487, 128, 32, 255);
            gfx_drawUiPartSizedZAlpha(s_3d2748, x + 160, y, -22487, 32, 32, 255);
        } else {
            y -= 24;
            gfx_drawUiPartSizedZAlpha(s_3d2754, x, y, -22487, 32, 32, 255);
            i = 0;
            p = x + 32;
            do {
                gfx_drawUiPartSizedZAlpha(s_3d2760, p, y, -22487, 32, 32, 255);
                i++;
                p += 32;
            } while (i < 16);
            gfx_drawUiPartSizedZAlpha(s_3d276c, x + 544, y, -22487, 32, 32, 255);
    }
}
#pragma pop
