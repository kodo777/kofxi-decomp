#include "symbols.h"

#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()

typedef struct { char pad[0x110]; int a; void (*fn)(void); } Blk28;

/* gfx_queueStillDraw 0x31E4E0, 112 bytes */
/* desc: Adds the still-image redraw callback to the draw queue at depth zero. */
void gfx_queueStillDraw(void)
{
    Blk28 *b;
    if (g_1da29e0 >= 400) {
        ((Unal *)0)->v = 1;
    }
    b = (Blk28 *)((char *)g_1da4df0 + (g_1da29e0++ * 7) * 0x28);
    b->a = 0;
    b->fn = gfx_drawStillCallback;
}
