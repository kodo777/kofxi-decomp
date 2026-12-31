#include "symbols.h"

typedef struct { unsigned short a, b, c, d; } Col;
typedef struct { int pad[4]; struct { int pad[7]; int f1c; } *p; } Obj;

extern void gfx_drawUiPartZ(void *, int, int, int);
extern void gfx_queueUiQuad(int, int, int, int, int, unsigned short, unsigned short, unsigned short, unsigned short, int, int, int);
extern Col g_3d2058;
extern Col g_3d20ac;
extern char g_3d204c[], g_3d2064[], g_3d20a0[], g_3d20b8[];
extern int g_1dde7f0[];

/* scene_KeyConfigCursorTask 0x333180, 384 bytes */
/* desc: Per-player task that draws the key config cursor bar on the selected row. */
void scene_KeyConfigCursorTask(int a0)
{
    volatile Col *c;
    int i = ((Obj *)a0)->p->f1c;
    int x = i ? 340 : 84;
    int s = g_1dde7f0[i];
    int y = s * 32 + 111;
    if (s == 9) {
        gfx_drawUiPartZ(g_3d204c, 480, 400, -22487);
        c = (volatile Col *)&g_3d2058;
        gfx_queueUiQuad(512, 384, -22487, 64, 32, c->a, c->b, c->c, c->d, 255, 0, 1);
        gfx_drawUiPartZ(g_3d2064, 576, 400, -22487);
    } else {
        gfx_drawUiPartZ(g_3d20a0, x, y, -22487);
        c = (volatile Col *)&g_3d20ac;
        gfx_queueUiQuad(x + 32, y - 16, -22487, 176, 32, c->a, c->b, c->c, c->d, 255, 0, 1);
        gfx_drawUiPartZ(g_3d20b8, x + 208, y, -22487);
    }
    if (g_1dde818 >= 3)
        task_destroy((void *)a0);
}
