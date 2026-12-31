#include "symbols.h"

extern void FUN_0030c350(char *p, int shift);
extern void FUN_0030c3f0(char *p, int shift);
extern void FUN_0030c490(char *p, int row);
extern void FUN_0030c520(char *p, int row);
extern int g_1d339a0[];
extern char g_1d32da0[];

typedef struct Ctrl {
    int kind;
    unsigned int count;
    int shift;
    unsigned int slot;
    char pixels[1];
} Ctrl;

/* stage_scrollAnimTexture 0x30C5B0, 336 bytes */
/* desc: Scrolls a 256x256 stage texture with wrap-around in one of four directions and prepares its upload descriptor again. */
void stage_scrollAnimTexture(Ctrl *c)
{
    unsigned int slot;

    switch (c->kind) {
    case 1:
        FUN_0030c350(c->pixels, c->shift);
        break;
    case 2:
        FUN_0030c3f0(c->pixels, c->shift);
        break;
    case 3:
        FUN_0030c520(c->pixels, c->shift);
        break;
    case 4:
        FUN_0030c490(c->pixels, c->shift);
        break;
    }
    slot = c->slot;
    g_1d339a0[slot] = (int)c->pixels;
    if (slot < 7) {
        FUN_001014c8(g_1d32da0 + slot * 0x60, (slot * 0x10000) / 4 / 64 + 0x3480, 4, 0x13, 0, 0, 0x100, 0x100);
    } else {
        FUN_001014c8(g_1d32da0 + slot * 0x60, 0x3B80, 4, 0x13, 0, 0, 0x100, 0x100);
    }
}
