#include "symbols.h"

extern void FUN_0020a6f0(int, int, int, int, int, int, int, int, int, int, int);

typedef struct {
    unsigned short f0, f1, f2, w, h, f5;
} Slice;

/* FUN_0020b7d0 0x20B7D0, 264 bytes */
void FUN_0020b7d0(int a, int b, int w, int d0, int e, Slice *p)
{
    unsigned int d = d0;
    int r;
    FUN_0020a6f0(a, b, p[0].w, p[0].h, d, p[0].f0, p[0].f1, p[0].f2, p[0].w, p[0].h, e);
    FUN_0020a6f0(a + w - p[2].w, b, p[2].w, p[2].h, d, p[2].f0, p[2].f1, p[2].f2, p[2].w, p[2].h, e);
    r = w - p[0].w - p[2].w;
    if (r > 0) {
        FUN_0020a6f0(a + p[0].w, b, r, p[1].h, d, p[1].f0, p[1].f1, p[1].f2, p[1].w, p[1].h, e);
    }
}
