#include "symbols.h"

typedef struct {
    int a;            /* 0 */
    int b;            /* 4 */
    int pad8;
    unsigned short w; /* 12 */
    unsigned short h; /* 14 */
    char pad10[4];
    short n;          /* 20 */
    char pad16[0x4a];
    int mode;         /* 96 */
    char pad64[4];
    float fx;         /* 104 */
    float fy;         /* 108 */
    unsigned char flags; /* 112 */
} Cell;

extern void FUN_0032e0f0();
extern void FUN_0032e360();
extern void FUN_0032e5e0();
extern void FUN_0032ea10();
extern void FUN_0032ee30();
extern void FUN_0032f250();

/* gfx_drawSpriteCell 0x32F4B0, 560 bytes */
/* desc: Computes a scaled, optionally flipped sprite rectangle and draws it with the routine for the current blend mode. */
void gfx_drawSpriteCell(Cell *p)
{
    int a = p->a;
    int b = p->b;
    int w = p->w * 8;
    int h = p->h * 8;
    int x = 0.0f + a + p->fx * w;
    int y = 0.0f + b + p->fy * h;
    int t0, t1, t2, t3, n;

    if (p->flags & 2) {
        t2 = 0;
        t0 = (w << 4) - 8;
    } else {
        t2 = w << 4;
        t0 = 8;
    }
    if (p->flags & 1) {
        t3 = 0;
        t1 = (h << 4) - 8;
    } else {
        t3 = h << 4;
        t1 = 8;
    }
    n = (p->n + 1) >> 1;
    if (p->mode == 8192) {
        if (n >= 128) {
            switch (g_9cb281) {
            case 0: FUN_0032e0f0(a, b, x, y, t0, t1, t2, t3, 128, 128, 128, n); break;
            case 1: FUN_0032e360(a, b, x, y, t0, t1, t2, t3, 128, 128, 128, n); break;
            case 2: FUN_0032e5e0(a, b, x, y, t0, t1, t2, t3, 128, 128, 128, n); break;
            case 3: FUN_0032ea10(a, b, x, y, t0, t1, t2, t3, 128, 128, 128, n); break;
            case 4: FUN_0032ee30(a, b, x, y, t0, t1, t2, t3, 128, 128, 128, n); break;
            case 5: FUN_0032f250(a, b, x, y, t0, t1, t2, t3, 128, 128, 128, n); break;
            }
        } else {
            FUN_0032e0f0(a, b, x, y, t0, t1, t2, t3, 128, 128, 128, n);
        }
    } else {
        FUN_0032f250(a, b, x, y, t0, t1, t2, t3, 128, 128, 128, n);
    }
}
