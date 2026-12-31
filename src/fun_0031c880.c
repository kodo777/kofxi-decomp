#include "symbols.h"
void gfx_drawMesTextUpperPageCallback(void);
void gfx_drawMesTextLowerPageCallback(void);

#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()

typedef struct { int w[0x44]; unsigned int a; void (*fn)(void); } Blk28;

/* gfx_queueMesTextDraw 0x31C880, 336 bytes */
/* desc: Adds a pair of draw-queue entries at adjacent depths for the message script's text. */
void gfx_queueMesTextDraw(float f, int a0, int a1, int a2)
{
    Blk28 *b;
    unsigned int t;
    if (a1 > 0) {
        if (g_1da29e0 >= 400) {
            ((Unal *)0)->v = 1;
        }
        b = (Blk28 *)((char *)g_1da4df0 + (g_1da29e0++ * 7) * 0x28);
        t = (unsigned int)(f * 1000.0f);
        b->a = t + 0x80000000;
        b->w[0] = a0;
        b->w[1] = a1;
        b->w[2] = a2;
        b->fn = gfx_drawMesTextUpperPageCallback;
        if (g_1da29e0 >= 400) {
            ((Unal *)0)->v = 1;
        }
        b = (Blk28 *)((char *)g_1da4df0 + (g_1da29e0++ * 7) * 0x28);
        b->a = t + 0x7fffffff;
        b->w[0] = a0;
        b->w[1] = a1;
        b->w[2] = a2;
        b->fn = gfx_drawMesTextLowerPageCallback;
    }
}
