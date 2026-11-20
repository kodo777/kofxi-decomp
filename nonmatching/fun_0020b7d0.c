/* NON-MATCHING best attempt: best 97.6%: declaring d as 'short d' (or passing int d to a 'long' callee param) gives the target saved-reg order e->s2,p->s1,d->s0 and the extra move a3,v0, so d's vreg is created by a conversion; only diff left is the dsll32/dsra32 sign-extend replacing 'move s0,a3' - need a conversion that compiles to a plain move. Tried: no locals (96.0), Slice struct for p (12-byte entries, 96.0), void* d (96.0), long d to int callee (87.9). Try next: unsigned/typedef'd int d, int d cast to short-typed callee param, d through a union/enum type; same fix likely applies to 0x20ba90 */
#include "symbols.h"

extern void FUN_0020a6f0(int, int, int, int, int, int, int, int, int, int, int);

typedef struct {
    unsigned short f0, f1, f2, w, h, f5;
} Slice;

/* FUN_0020b7d0 0x20B7D0, 264 bytes */
void FUN_0020b7d0(int a, int b, int w, short d, int e, Slice *p)
{
    int r;
    FUN_0020a6f0(a, b, p[0].w, p[0].h, d, p[0].f0, p[0].f1, p[0].f2, p[0].w, p[0].h, e);
    FUN_0020a6f0(a + w - p[2].w, b, p[2].w, p[2].h, d, p[2].f0, p[2].f1, p[2].f2, p[2].w, p[2].h, e);
    r = w - p[0].w - p[2].w;
    if (r > 0) {
        FUN_0020a6f0(a + p[0].w, b, r, p[1].h, d, p[1].f0, p[1].f1, p[1].f2, p[1].w, p[1].h, e);
    }
}
