#include "symbols.h"

void gfx_setTextureInfoStub(char *a, char *b, int c, int d, int e);
void gfx_loadTextureStub(char *a, char *b, char *c, int d);

#define F(s, m) ((unsigned short)g_charRes[s].m)

/* file_loadCharResTextures 0x18EFC0, 560 bytes */
/* desc: Sets up the texture descriptors and loads for the image tiles of a loaded character resource and stores their count. */
void file_loadCharResTextures(unsigned short id, int *out, char *p5, char *p4, char *p7)
{
    int slot = g_charSlot[id];
    int i, j, k = 0;
    char *src;

    g_charRes[slot].f6e = (unsigned int)F(slot, f6e) >> 4;
    g_charRes[slot].f70 = (unsigned int)F(slot, f70) >> 4;
    g_charRes[slot].f72 = F(slot, f72) << 4;
    g_charRes[slot].f10 <<= 4;
    for (i = 0; i < F(slot, f6c); i++) {
        src = (char *)g_charRes[slot].f00 + ((i * (F(slot, f6e) * 16)) << 5);
        for (j = 0; j < F(slot, f6e); j++) {
            if (F(slot, f70) <= j + i * F(slot, f6e))
                break;
            gfx_setTextureInfoStub(p4, src, 0x500, g_charRes[slot].f0c, g_charRes[slot].f10);
            gfx_loadTextureStub(p5, p4, p7 + k, 0x40800000);
            p4 += 36;
            p5 += 12;
            src += F(slot, f72);
            k++;
        }
    }
    out[1] = F(slot, f70);
}
