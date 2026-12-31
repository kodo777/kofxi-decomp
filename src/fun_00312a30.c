#include "symbols.h"
void gfx_drawImageTilesCallback(void);
void gfx_drawImageTilesRotatedCallback(void);

#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()

typedef struct { int w[0x44]; unsigned int a; void (*fn)(void); } Blk28;

/* gfx_queueSprite 0x312A30, 272 bytes */
/* desc: Appends a depth-keyed sprite entry to the draw queue, choosing the plain or rotated sprite drawer. */
void gfx_queueSprite(float f, int a0, int a1, int a2, int a3, int t0, int t1, int t2, int t3, int s0, int s1, int s2, int s3)
{
    Blk28 *b;
    if (g_1da29e0 >= 400) {
        ((Unal *)0)->v = 1;
    }
    b = (Blk28 *)((char *)g_1da4df0 + (g_1da29e0++ * 7) * 0x28);
    b->a = (unsigned int)(f * 1000.0f) + 0x80000000;
    b->w[0] = a0;
    b->w[3] = a2;
    b->w[4] = a3;
    b->w[5] = t0;
    b->w[6] = t1;
    b->w[7] = t2;
    b->w[1] = a1;
    b->w[2] = 0;
    b->w[8] = t3;
    b->w[9] = s0;
    b->w[10] = s1;
    b->w[11] = s2;
    b->w[12] = s3;
    if (s1 == 0) {
        b->fn = gfx_drawImageTilesCallback;
    } else {
        b->fn = gfx_drawImageTilesRotatedCallback;
    }
}
