#include "symbols.h"

extern unsigned char g_9b4820;
typedef struct { int x, y, p, q; volatile int w, h, id; int d; } Box;
typedef struct { float x, y, a; int b; } V;
void FUN_00312b40(void *src, int n);
int FUN_00178990(int a, int *p, int d);

/* FUN_0016aa50 0x16AA50, 400 bytes */
void FUN_0016aa50(int *arg)
{
    volatile V v[4];
    volatile V *p;
    Box *b;
    int r0, r1, px, py;
    float fx, fy;
    if (g_9b4820 & 2) {
        FUN_00155ca0();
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
    FUN_00312b40((void *)v, 4);
    r0 = FUN_00178990(b->p, &b->x, b->d) & 0xff;
    r1 = FUN_00178990(b->q, &b->y, b->d) & 0xff;
    if (((r0 + r1) & 0xff) == 2) g_9b4820 |= 1;
}
