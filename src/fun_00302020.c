#include "symbols.h"

typedef struct {
    int f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30, f34, f38;
    char f3C, f3D;
    unsigned char f3E;
    char pad3F;
    int f40;
} Slot44;

extern Slot44 g_1cb0d00[];
extern int g_1cb0c68;

/* gfx_clearUiQuadQueue 0x302020, 128 bytes */
/* desc: Zeroes all 185 queued quad entries and the entry count. */
void gfx_clearUiQuadQueue(void)
{
    unsigned i;
    Slot44 *p = g_1cb0d00;
    for (i = 0; i < 185; i++, p++) {
        p->f0 = 0;
        p->f10 = 0;
        p->f4 = 0;
        p->f14 = 0;
        p->f8 = 0;
        p->f18 = 0;
        p->fC = 0;
        p->f1C = 0;
        p->f20 = 0;
        p->f24 = 0;
        p->f28 = 0;
        p->f2C = 0;
        p->f30 = 0;
        p->f34 = 0;
        p->f3D = 0;
        p->f3C = 0;
        p->f38 = 0;
        p->f40 = 0;
        p->f3E = 0xFF;
    }
    g_1cb0c68 = 0;
}
