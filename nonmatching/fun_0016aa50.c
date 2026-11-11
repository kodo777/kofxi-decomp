/* NON-MATCHING best attempt: best 93.7%: 388 bytes same size; only store scheduling differs (const sw 0x41800000 placed earlier, v[2] x/y swc1 swapped). tried struct locals px/py, float temps fx/fy, volatile w/h/id in Box (needed to stop CSE), reordering v[2] stores */
#include "symbols.h"

extern unsigned char g_9b4820;
typedef struct { int x, y, p, q; volatile int w, h, id; int d; } Box;
typedef struct { float x, y; int a, b; } V;
void FUN_00312b40(void *src, int n);
int FUN_00178990(int a, int *p, int d);

/* FUN_0016aa50 0x16AA50, 400 bytes */
void FUN_0016aa50(int *arg)
{
    V v[4];
    Box *b;
    int r0, r1, px, py;
    float fx, fy;
    if (g_9b4820 & 2) {
        FUN_00155ca0();
        return;
    }
    b = *(Box **)(arg + 4);
    if (g_9ba20c & 0x200) b->id = 0;
    px = b->x >> 16;
    py = b->y >> 16;
    fx = px;
    fy = py;
    v[0].x = fx;
    v[0].y = fy;
    v[0].a = 0x41800000;
    v[0].b = b->id;
    v[1].x = fx;
    v[1].y = py + b->h;
    v[1].a = 0x41800000;
    v[1].b = b->id;
    v[2].x = px + b->w;
    v[2].y = fy;
    v[2].a = 0x41800000;
    v[2].b = b->id;
    v[3].x = px + b->w;
    v[3].y = py + b->h;
    v[3].a = 0x41800000;
    v[3].b = b->id;
    FUN_00312b40(v, 4);
    r0 = FUN_00178990(b->p, &b->x, b->d) & 0xff;
    r1 = FUN_00178990(b->q, &b->y, b->d) & 0xff;
    if (((r0 + r1) & 0xff) == 2) g_9b4820 |= 1;
}
