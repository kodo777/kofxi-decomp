#include "symbols.h"

typedef struct S3036f0 {
    int f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34;
    short f38, f3A;
    unsigned char f3C, f3D;
} S3036f0;

/* gfx_initSpriteWork 0x3036F0, 96 bytes */
/* desc: Resets a sprite drawing work record to default scale, flags and white colours. */
void gfx_initSpriteWork(S3036f0 *p)
{
    p->f3C = 0;
    p->f14 = 0;
    p->f38 = 0;
    p->f3A = 0;
    p->f10 = 0;
    p->f3D = 1;
    p->f8 = 0x2000;
    p->fC = 1;
    p->f0 = 0;
    p->f4 = 0;
    p->f18 = 0xFFFFFF;
    p->f28 = 0;
    p->f1C = 0xFFFFFF;
    p->f2C = 0;
    p->f20 = 0xFFFFFF;
    p->f30 = 0;
    p->f24 = 0xFFFFFF;
    p->f34 = 0;
}
