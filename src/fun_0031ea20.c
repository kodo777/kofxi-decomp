#include "symbols.h"

/* gfx_getPrintGlyphIndex 0x31EA20, 80 bytes */
/* desc: Returns the index of a character within the print font's 64-character table. */
int gfx_getPrintGlyphIndex(char c)
{
    int i = 0;
    char *p = s_3d0950;

    do {
        if (c == *p++)
            return i;
        i = (unsigned short)(i + 1);
    } while (i < 64);
    return 0;
}
