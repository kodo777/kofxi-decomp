#include "symbols.h"

extern char g_1ccf500[];
extern int g_1cb0c58;

/* gfx_initUiQuadBuffers 0x301890, 320 bytes */
/* desc: Sets up the image load packets and texture buffer addresses for the two texture slots and clears the quad queue. */
void gfx_initUiQuadBuffers(void)
{
    unsigned int i;
    char *p = g_1ccf500;
    int n = 13440;
    char *a;
    int m;
    char *b;
    g_1cb0c58 = 2;
    a = g_1cc2180;
    g_1cb0c80 = (int)p;
    m = 16000;
    b = g_1cc1e80;
    for (i = 0; i < g_1cb0c58; i++) {
        FUN_001014c8(a, n, 4, 19, 0, 0, 256, 512);
        FUN_001014c8(b, m, 1, 0, 0, 0, 16, 16);
        g_1cb0ce0[i] = (int)p;
        g_1cb0cb0[i] = (int)(p + 1024);
        n += 512;
        a += 96;
        p += 0x20400;
        m += 4;
        b += 96;
    }
    gfx_resetUiPacketPtr();
    gfx_clearUiQuadQueue();
}
