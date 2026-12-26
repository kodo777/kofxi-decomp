/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_1cc2180 g_1cc2180_shared_h
#define g_1cb0ce0 g_1cb0ce0_shared_h
#define g_1cb0c80 g_1cb0c80_shared_h
#define g_1cb0c90 g_1cb0c90_shared_h
#define g_1cb0cb0 g_1cb0cb0_shared_h
#define g_1cc1e80 g_1cc1e80_shared_h
#include "symbols.h"
#undef g_1cc2180
#undef g_1cb0ce0
#undef g_1cb0c80
#undef g_1cb0c90
#undef g_1cb0cb0
#undef g_1cc1e80

extern signed char *g_1cb0c80;
extern signed char *g_1cb0c88;
extern signed char *g_1cb0c90;
extern signed char *g_1cb0c98;
extern signed char *g_1cb0ca0;
extern signed char *g_1cb0cb0[];
extern signed char *g_1cb0cd0;
extern signed char *g_1cb0cd8;
extern signed char *g_1cb0ce0[];
extern signed char D_00E2D880[];
extern signed char g_1cc1d00[];
extern signed char g_1cc1d60[];
extern signed char g_1cc1dc0[];
extern signed char g_1cc1e20[];
extern signed char g_1cc1e80[][0x60];
extern signed char g_1cc2180[][0x60];
extern unsigned int g_1cb0c58;

/* FUN_00301600 0x301600, 656 bytes */
/* desc: Sets up n UI texture pages (GS texture headers at 0x3480 + 0x200 i with their CLUTs, the buffer pointers 0x20400 apart from
 * 0xE2D880) and the two full-screen 640x480 pages, then resets the UI packet and quad queues. */
void FUN_00301600(unsigned char n)
{
    signed char *p;
    unsigned int i;
    i = 0;
    FUN_001014c8(g_1cc2180[0], 0x3480, 4, 0x13, 0, 0, 0x100, 0x200);
    FUN_001014c8(g_1cc1e80[0], 0x3E80, 1, 0, 0, 0, 16, 16);
    p = (signed char *)(int)D_00E2D880;
    g_1cb0ce0[0] = p;
    g_1cb0cb0[0] = p + 0x400;
    g_1cb0c58 = n;
    p = g_1cb0c80;
    for (i = 1; i < g_1cb0c58; i++) {
        FUN_001014c8(g_1cc2180[i], i * 512 + 0x3480, 4, 0x13, 0, 0, 0x100, 0x200);
        FUN_001014c8(g_1cc1e80[i], i * 4 + 0x3E80, 1, 0, 0, 0, 16, 16);
        g_1cb0ce0[i] = p;
        g_1cb0cb0[i] = p + 0x400;
        p += 0x20400;
    }
    FUN_001014c8(g_1cc1e20, 0x3480, 10, 0x13, 0, 0, 0x280, 0x1E0);
    FUN_001014c8(g_1cc1dc0, 0x3E80, 1, 0, 0, 0, 16, 16);
    g_1cb0cd8 = g_1cb0c90;
    g_1cb0ca0 = g_1cb0cd8 + 0x400;
    FUN_001014c8(g_1cc1d60, 0x3480, 10, 0x13, 0, 0, 0x280, 0x1E0);
    FUN_001014c8(g_1cc1d00, 0x3E80, 1, 0, 0, 0, 16, 16);
    g_1cb0cd0 = g_1cb0c88;
    g_1cb0c98 = g_1cb0cd0 + 0x400;
    gfx_resetUiPacketPtr();
    gfx_clearUiQuadQueue();
}
