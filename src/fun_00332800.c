#include "symbols.h"

typedef struct { unsigned short a, b, c, d; } Col;

extern void gfx_drawUiPartZ(void *, int, int, int);
extern void gfx_queueUiQuad(int, int, int, int, int, unsigned short, unsigned short, unsigned short, unsigned short, int, int, int);
extern Col g_3d1ccc;
extern Col g_3d1e10;
extern char g_3d1cc0[], g_3d1cd8[], g_3d1e04[], g_3d1e1c[];
extern int g_3d1e90[][2];

/* scene_GameSettingsCursorTask 0x332800, 384 bytes */
/* desc: Task created by the game settings screen that draws the highlight bar on the selected row. */
void scene_GameSettingsCursorTask(int a0)
{
    volatile Col *c;
    int x = g_3d1e90[g_1dde808][0];
    int y = g_3d1e90[g_1dde808][1];
    if (g_1dde808 == 11) {
        gfx_drawUiPartZ(g_3d1cc0, x, y, -22487);
        c = (volatile Col *)&g_3d1ccc;
        gfx_queueUiQuad(x + 32, y - 16, -22487, 64, 32, c->a, c->b, c->c, c->d, 255, 0, 1);
        gfx_drawUiPartZ(g_3d1cd8, x + 96, y, -22487);
    } else {
        gfx_drawUiPartZ(g_3d1e04, x, y, -22487);
        c = (volatile Col *)&g_3d1e10;
        gfx_queueUiQuad(x + 32, y - 16, -22487, 448, 32, c->a, c->b, c->c, c->d, 255, 0, 3);
        gfx_drawUiPartZ(g_3d1e1c, x + 480, y, -22487);
    }
    if (g_1dde818 >= 3)
        task_destroy((void *)a0);
}
