#include "symbols.h"

extern char g_4121f0[];
extern char D_9BF240[];
extern char D_9E7EE0[];
extern void *gfx_copyPaletteColors(void *p, char *v, int n);

/* gfx_loadCharaPalettePair 0x12E9C0, 624 bytes */
/* desc: copies two 256-colour palettes selected by chara and colour indices into the g_4121f0 slots and overwrites every 16th
 * entry */
void gfx_loadCharaPalettePair(int src, int a, int b, int c, int d)
{
    int i, j;
    short *p;
    char *q;
    unsigned char ia = a;

    q = g_4121f0 + (ia << 9);
    if ((unsigned char)c < 12) {
        gfx_copyPaletteColors(q, (char *)src + ((unsigned char)c << 9), 256);
    } else if (g_gameMode == 13) {
        if (g_9e9490 == 0) {
            if ((unsigned char)a < 3) {
                gfx_copyPaletteColors(q, D_9BF240 + ((unsigned char)b << 10) + (((unsigned char)c - 12) << 9), 256);
            } else {
                gfx_copyPaletteColors(q, D_9E7EE0 + (((unsigned char)a - 3) << 10), 256);
            }
        } else {
            if ((unsigned char)a < 3) {
                gfx_copyPaletteColors(q, D_9E7EE0 + ((unsigned char)a << 10), 256);
            } else {
                gfx_copyPaletteColors(q, D_9BF240 + ((unsigned char)b << 10) + (((unsigned char)c - 12) << 9), 256);
            }
        }
    } else {
        gfx_copyPaletteColors(q, D_9BF240 + ((unsigned char)b << 10) + (((unsigned char)c - 12) << 9), 256);
    }
    p = (short *)q;
    i = 0;
    do {
        p[0] = 0x3DEF;
        i += 8;
        p[16] = 0x3DEF;
        p[32] = 0x3DEF;
        p[48] = 0x3DEF;
        p[64] = 0x3DEF;
        p[80] = 0x3DEF;
        p[96] = 0x3DEF;
        p[112] = 0x3DEF;
        p += 128;
    } while (i < 16);
    q = g_4121f0 + ((ia << 8) + 0xC00) * 2;
    if ((unsigned char)d < 12) {
        gfx_copyPaletteColors(q, (char *)src + ((unsigned char)d << 9), 256);
    } else {
        gfx_copyPaletteColors(q, D_9BF240 + ((a & 0xff) << 10) + (((unsigned char)d - 12) << 9), 256);
    }
    p = (short *)q;
    j = 0;
    do {
        p[0] = 0x3DEF;
        j += 8;
        p[16] = 0x3DEF;
        p[32] = 0x3DEF;
        p[48] = 0x3DEF;
        p[64] = 0x3DEF;
        p[80] = 0x3DEF;
        p[96] = 0x3DEF;
        p[112] = 0x3DEF;
        p += 128;
    } while (j < 16);
}
