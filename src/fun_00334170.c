#include "symbols.h"

typedef struct { unsigned short a, b, c, d; } Col;

extern void gfx_drawUiPartZ(unsigned short *, int, int, int);
extern void gfx_queueUiQuad(int, int, int, int, int, int, int, int, int, int, int, int);
extern unsigned short g_3d1cc0[];
extern unsigned short g_3d1cd8[];
extern Col g_3d1ccc;
extern unsigned short g_3d1e04[];
extern Col g_3d1e10;
extern unsigned short g_3d1e1c[];

/* scene_SoundSettingsCursorTask 0x334170, 352 bytes */
/* desc: Task that draws the selection cursor of the sound settings screen. */
void scene_SoundSettingsCursorTask(int a)
{
    int y = (g_1dde808 << 5) + 0x90;
    volatile Col *c;
    if (g_1dde808 == 5) {
        gfx_drawUiPartZ(g_3d1cc0, 480, 400, -22487);
        c = (volatile Col *)&g_3d1ccc;
        gfx_queueUiQuad(512, 384, -22487, 64, 32, c->a, c->b, c->c, c->d, 255, 0, 1);
        gfx_drawUiPartZ(g_3d1cd8, 576, 400, -22487);
    } else {
        gfx_drawUiPartZ(g_3d1e04, 128, y, -22487);
        c = (volatile Col *)&g_3d1e10;
        gfx_queueUiQuad(160, y - 16, -22487, 320, 32, c->a, c->b, c->c, c->d, 255, 0, 3);
        gfx_drawUiPartZ(g_3d1e1c, 480, y, -22487);
    }
    if (g_1dde818 >= 3) {
        task_destroy((void *)a);
    }
}
