#include "symbols.h"

typedef struct { unsigned short a, b, c, d; } Col;

extern void gfx_drawUiPartZ(void *, int, int, int);
extern void gfx_queueUiQuad(int, int, int, int, int, unsigned short, unsigned short, unsigned short, unsigned short, int, int, int);
extern Col g_3d1ccc;
extern Col g_3d1e10;
extern char g_3d1cc0[], g_3d1cd8[], g_3d1e04[], g_3d1e1c[];

/* scene_DisplaySettingsCursorTask 0x334E00, 352 bytes */
/* desc: Task that draws the selection cursor of the display settings screen. */
void scene_DisplaySettingsCursorTask(int arg0)
{
    volatile Col *c;
    int y = (g_1dde808 << 5) + 160;
    if (g_1dde808 == 7) {
        gfx_drawUiPartZ(g_3d1cc0, 480, 400, -22487);
        c = (volatile Col *)&g_3d1ccc;
        gfx_queueUiQuad(512, 384, -22487, 64, 32, c->a, c->b, c->c, c->d, 255, 0, 1);
        gfx_drawUiPartZ(g_3d1cd8, 576, 400, -22487);
    } else {
        gfx_drawUiPartZ(g_3d1e04, 48, y, -22487);
        c = (volatile Col *)&g_3d1e10;
        gfx_queueUiQuad(80, y - 16, -22487, 232, 32, c->a, c->b, c->c, c->d, 255, 0, 3);
        gfx_drawUiPartZ(g_3d1e1c, 312, y, -22487);
    }
    if (g_1dde818 >= 3)
        task_destroy((void *)arg0);
}
