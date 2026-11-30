#include "symbols.h"

extern char s_3636e8[];
extern char g_3d0a18[];
extern void FUN_001a0560(void);
extern int charRes_get(int);

typedef struct {
    int f0;
    char *f4;
    int f8;
    int fC;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    int f24;
    int f28;
    int f2C;
    int f30;
    int f34;
    short f38;
    short f3A;
    unsigned char f3C;
    unsigned char f3D;
} S;

/* gfx_copySpriteWorkChecked 0x305090, 1088 bytes */
/* desc: Copies a sprite drawing work record, asserting that its resource pointers fit the type flags, and stamps a magic value. */
int gfx_copySpriteWorkChecked(int a, int b, S *d, S *s)
{
    int t = a & ~0xFF;
    int r;
    d->f0 = s->f0;
    d->f4 = s->f4;
    switch (t) {
    case 0x100: case 0x200: d->f8 = 0x2000; break;
    case 0x400: case 0x800: case 0x200000: case 0x400000: d->f8 = 0x2000; break;
    case 0x1000: case 0x2000: case 0x800000: case 0x1000000: d->f8 = 0x2000; break;
    case 0x4000: d->f8 = 0x2000; break;
    case 0x8000: case 0x10000: case 0x20000: case 0x40000: d->f8 = 0x2000; break;
    case 0x80000: d->f8 = 0x2000; break;
    case 0x100000: d->f8 = 0x2000; break;
    default:
        FUN_001a0560();
    }
    d->fC = s->fC;
    d->f18 = s->f18;
    d->f28 = s->f28;
    d->f1C = s->f1C;
    d->f2C = s->f2C;
    d->f20 = s->f20;
    d->f30 = s->f30;
    d->f24 = s->f24;
    d->f34 = s->f34;
    d->f10 = s->f10;
    d->f38 = s->f38;
    d->f3A = s->f3A;
    d->f3C = s->f3C;
    d->f3D = s->f3D;
    switch (t) {
    case 0x100: case 0x200: case 0x400: case 0x800: case 0x1000: case 0x2000:
    case 0x8000: case 0x200000: case 0x400000: case 0x800000: case 0x1000000:
    case 0x80000: case 0x100000:
        if (d->f4 != s_3636e8) FUN_001a0560();
        break;
    case 0x10000: case 0x20000: case 0x40000:
        if (d->f4 != g_3d0a18) FUN_001a0560();
        break;
    case 0x4000:
        break;
    default:
        FUN_001a0560();
    }
    switch (t) {
    case 0x100: case 0x200: case 0x400: case 0x800: case 0x1000: case 0x2000:
    case 0x8000: case 0x200000: case 0x400000: case 0x800000: case 0x1000000:
    case 0x80000: case 0x100000:
        r = charRes_get(b);
        if (d->f0 != r) FUN_001a0560();
        break;
    case 0x10000: case 0x20000: case 0x40000:
        if (d->f0 != 0) FUN_001a0560();
        break;
    case 0x4000:
        break;
    default:
        FUN_001a0560();
    }
    d->f14 = 0xA5A5F00F;
    return 0;
}
