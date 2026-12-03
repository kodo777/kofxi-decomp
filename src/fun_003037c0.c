#include "symbols.h"

/* desc: Appends a primitive and a short value to the 256-entry draw queue used by gfx_drawPrimQueue and returns 1, or returns 0 if
 * the queue is full or the range check fails. */
int gfx_queuePrim(char *a, short b) {
    unsigned short n = (unsigned short)g_1d11530;
    if ((int)n < 256) {
        unsigned lim = *(unsigned *)(*(char **)(a + 4) + 4);
        if (lim > (unsigned)*(short *)(a + 0x80)) {
            g_1d11540[n].a = (int)a;
            g_1d11540[n].b = b;
            g_1d11530 = n + 1;
            return 1;
        }
    }
    return 0;
}
