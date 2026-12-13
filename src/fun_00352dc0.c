#include "symbols.h"

extern unsigned short g_3d9724[];
extern unsigned short g_3d9730[];
extern unsigned short g_3d973c[];
extern unsigned short g_3d976c[];
extern void gfx_drawUiPartZ(unsigned short *, int, int, int);
extern void gfx_drawUiPartSizedZAlpha(unsigned short *, int, int, int, int, int, int);
extern void gfx_drawUiPart(unsigned short *, int, int);

/* scene_ChallengeSelectCursorTask 0x352DC0, 288 bytes */
/* desc: task that draws the challenge grid cursor, or the extra entry past number 40 */
void scene_ChallengeSelectCursorTask(Task *task)
{
    int x, y, z;
    if (4 < g_1dde818 && g_1dde818 != 5) {
        task_destroy(task);
        return;
    }
    if (g_1dde808 >= 40) {
        gfx_drawUiPartZ(g_3d9724, 480, 400, -22487);
        gfx_drawUiPartSizedZAlpha(g_3d9730, 512, 400, -22487, 64, 32, 255);
        gfx_drawUiPartZ(g_3d973c, 576, 400, -22487);
    } else {
        x = (g_1dde808 % 10) * 48 + 64;
        y = g_1dde808 / 10;
        z = y * 64 + 112;
        if (y == 1 || y == 3)
            x += 16;
        gfx_drawUiPart(g_3d976c, x, z);
    }
}
