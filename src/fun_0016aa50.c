#include "symbols.h"

extern unsigned char g_9b4820;
typedef struct { int x, y, p, q; volatile int w, h, id; int d; } Box;
typedef struct { float x, y, a; int b; } V;

/* gfx_slideBoxTask 0x16AA50, 400 bytes */
/* desc: Task that draws a quad easing toward its target position and flags arrival, created by gfx_createSlideBoxTask. */
void gfx_slideBoxTask(int *arg)
{
    volatile V v[4];
    volatile V *p;
    Box *b;
    int r0, r1, px, py;
    float fx, fy;
    if (g_9b4820 & 2) {
        task_destroy(arg);
        return;
    }
    b = *(Box **)(arg + 4);
    if (g_9ba20c & 0x200) b->id = 0;
    p = v;
    px = b->x >> 16;
    py = b->y >> 16;
    fx = px;
    p[0].a = 16.0f;
    fy = py;
    p[0].x = fx;
    p[0].y = fy;
    p[0].b = b->id;
    p[1].x = fx;
    p[1].y = py + b->h;
    p[1].a = 16.0f;
    p[1].b = b->id;
    p[2].x = px + b->w;
    p[2].y = fy;
    p[2].a = 16.0f;
    p[2].b = b->id;
    p[3].x = px + b->w;
    p[3].y = py + b->h;
    p[3].a = 16.0f;
    p[3].b = b->id;
    gfx_queuePolygon((void *)v, 4);
    r0 = gfx_stepFixedToward(b->p, &b->x, b->d) & 0xff;
    r1 = gfx_stepFixedToward(b->q, &b->y, b->d) & 0xff;
    if (((r0 + r1) & 0xff) == 2) g_9b4820 |= 1;
}
