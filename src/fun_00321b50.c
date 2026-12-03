#include "symbols.h"

typedef struct { int pre[2]; int pad0[2]; int a[2]; int b[2]; char d[2]; char pad1[2]; int e[2]; int pad3; int f[2]; int pad2[2]; short g[2]; int h[2]; } T321b50;

/* desc: Script parameter loader that sets an axis velocity, acceleration and extra high-byte value with parameter mode 16 and
 * consumes 6 bytes. */
int obj_paramLoadVelAccelMode16(short *src, T321b50 *dst, unsigned char mode) {
    short x = src[0];
    short y = src[1];
    short z = src[2];
    switch (mode) {
    case 1:
        dst->pad0[0] = 0;
        dst->a[0] = x << 8;
        dst->b[0] = y * 16;
        dst->f[0] = 0;
        dst->e[0] = 0;
        dst->d[0] = 16;
        dst->g[0] = z >> 8;
        dst->h[0] = 0;
        break;
    case 2:
        dst->pad0[1] = 0;
        dst->a[1] = x << 8;
        dst->b[1] = y * 16;
        dst->f[1] = 0;
        dst->e[1] = 0;
        dst->d[1] = 16;
        dst->g[1] = z >> 8;
        dst->h[1] = 0;
        break;
    }
    return 6;
}
