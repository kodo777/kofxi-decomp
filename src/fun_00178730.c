#include "symbols.h"
void FUN_0031a9d0(int a, int b, int c, int d, int e, int f, unsigned char g, int h, int i, int j, int k, int l, float x, float y, float z);

typedef struct { float f[10]; } V10;
void gfx_queueScaledSprite(unsigned int a, unsigned int b, int c, int d, int e, int f, unsigned char g, int h, int i, int j, int k, float x, float y, float z);

/* gfx_queueStringQuad 0x178730, 400 bytes */
/* desc: Queues one textured or scaled sprite quad for gfx_drawString using the quad parameter block. */
void gfx_queueStringQuad(short *a0, int **a1, float f0, int a2, float f1, int a3, float f2, int a4, int a5, V10 *p, float f3, float f4)
{
    V10 v;
    v = *p;
    if (*a1 != 0) {
        FUN_0031a9d0(*(int *)((char *)*a1 + 8), 0, a4, a5, (int)f0, (int)f1, a2, a0[0], a0[1], a0[2], a0[3], 0, f2, v.f[8], v.f[9]);
    } else {
        gfx_queueScaledSprite(f3, f4, a4, a5, (int)f0, (int)f1, a2, a0[0], a0[1], a0[2], a0[3], f2, v.f[8], v.f[9]);
    }
}
