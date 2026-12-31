#include "symbols.h"

/* desc: Builds and sends packets for all queued print characters in groups of 32. */
void gfx_flushPrintQueue(void)
{
    short *p;
    if (g_1da2a10 != 0) {
        gfx_resetPrintPacket();
        p = g_1da42c0;
        if (g_1da2a10 != 0) {
            do {
                gfx_appendPrintGlyph(p);
                p += 3;
                if (g_1da2a90 >= 32) {
                    gfx_flushPrintPacket();
                    gfx_resetPrintPacket();
                }
            } while (--g_1da2a10 != 0);
        }
        if (g_1da2a90 != 0) {
            gfx_flushPrintPacket();
        }
    }
}
