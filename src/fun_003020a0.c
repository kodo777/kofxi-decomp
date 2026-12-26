/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_1cc2180 g_1cc2180_shared_h
#define g_1cc1e80 g_1cc1e80_shared_h
#define g_1cb0ce0 g_1cb0ce0_shared_h
#define g_1cb0cb0 g_1cb0cb0_shared_h
#include "symbols.h"
#undef g_1cc2180
#undef g_1cc1e80
#undef g_1cb0ce0
#undef g_1cb0cb0

/* one quadword of the GIF packet, or its four words */
typedef union {
    __int128 q;
    int w[4];
} Qw3020a0;

extern Qw3020a0 g_1cc2490[];
extern int g_1cb0c60;
extern unsigned int g_1cb0c58;
extern char g_1cc2180[][0x60];
extern char g_1cc1e80[][0x60];
extern char *g_1cb0ce0[];
extern char *g_1cb0cb0[];
void FUN_00101150(int, int);
void FUN_001017f0(void *, void *);

/* gfx_sendTextureSlots 0x3020A0, 304 bytes */
/* desc: Sends the g_1cb0c58 texture slots (two transfers each), then closes the packet at g_1cc2490 (18 quadwords per entry) and
 * kicks it. */
void gfx_sendTextureSlots(void)
{
    unsigned int i;

    for (i = 0; i < g_1cb0c58; i++) {
        FUN_0010cee0(0);
        FUN_001017f0(g_1cc2180[i], g_1cb0cb0[i]);
        FUN_00101150(0, 0);
        FUN_001017f0(g_1cc1e80[i], g_1cb0ce0[i]);
        FUN_00101150(0, 0);
    }
    g_1cc2490[0].q = 0;
    g_1cc2490[0].w[0] = (g_1cb0c60 * 18) + 0x10000000;
    g_1cc2490[(g_1cb0c60 * 18) + 1].q = 0;
    g_1cc2490[(g_1cb0c60 * 18) + 1].w[0] = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, g_1cc2490);
}
