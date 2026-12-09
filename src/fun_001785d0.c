#include "symbols.h"

typedef struct {
    char *p;
    short a;
    short b;
    short c;
    short d;
} Tmp785d0;

/* gfx_loadImagePalette 0x1785D0, 160 bytes */
/* desc: Passes an image's palette data and a palette slot to the stubbed palette upload calls. */
void gfx_loadImagePalette(char *obj, int b, short c)
{
    Tmp785d0 t;
    Tmp785d0 *q = &t;

    if (*(unsigned short *)(obj + 0x16) != 0) {
        gfx_setPaletteFormatStub(*(unsigned char *)(obj + 0x18));
        q->p = obj + *(int *)(obj + 8);
        q->a = *(unsigned char *)(obj + 0x18);
        q->b = (unsigned char)b;
        q->c = c;
        q->d = *(unsigned short *)(obj + 0x16);
        gfx_uploadPaletteStub(q->b << 4, q->d, q->p);
    }
}
