#include "symbols.h"
extern void gfx_drawCircleCallback(void);

typedef struct { int col; float x; float y; float z; int s; char pad[0xfc]; int t; void (*fn)(void); } Ent118;

/* gfx_queueCircle 0x314430, 368 bytes */
/* desc: Culls against the screen and appends a depth-keyed circle entry (centre, radius, segment count, colour) to the draw queue. */
void gfx_queueCircle(float a, float x, float y, float b, float z, int col, short s)
{
    Ent118 *e;
    if (x + z < 0.0f) return;
    if (x - z > 640.0f) return;
    if (y + z < 0.0f) return;
    if (y - z > 480.0f) return;
    e = (Ent118 *)((char *)g_1da4df0 + (g_1da29e0++ * 7) * 0x28);
    e->t = (unsigned int)(1000.0f * b) + 0x80000000;
    e->col = (col & 0xffffff) | ((unsigned int)(255.0f * a) << 24);
    e->x = x;
    e->y = y;
    e->z = z;
    e->s = s;
    e->fn = gfx_drawCircleCallback;
}
