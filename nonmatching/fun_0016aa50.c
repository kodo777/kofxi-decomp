/* NON-MATCHING best attempt: best 97.9%: volatile V v[4] (stack vertex array) + volatile w/h/id in Box + float a=16.0f fixed all v[1..3] store order (93.7->97.9); only v[0].a sw 0x41800000 is placed after swc1 0x30/0x34 in ours, target puts it before mtc1 a2 (right after first cvt). Non-volatile Box or writing via V *p=v reverts to CSE. Next: make only v[1..3] volatile / v[0] via separate statement order, or v[0].a assigned before v[0].x/y */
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
    fy = py;
    p[0].x = fx;
    p[0].y = fy;
    p[0].a = 16.0f;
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
