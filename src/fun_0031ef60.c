#include "symbols.h"
extern int FUN_0012e610(char *buf, int fmt, char *ap);
extern short gfx_getPrintGlyphIndex(int c);

/* gfx_queuePrintf 0x31EF60, 320 bytes */
/* desc: Formats a string and appends its upper-cased glyphs with positions to the print queue. */
void gfx_queuePrintf(int x, unsigned short y, int fmt, ...)
{
    char buf[0x100];
    char *ap = (char *)__builtin_next_arg(fmt) - (__builtin_args_info(2) >= 8 ? 0 : (8 - __builtin_args_info(2)) * 8);
    char *s;
    short g;

    FUN_0012e610(buf, fmt, ap);
    x = (unsigned short)(x * 16);
    s = buf;
    if (buf[0] != 0) {
        do {
            if (g_1da2a10 >= 32) {
                *(int *)1 = 1;
            }
            {
                int c2 = (unsigned short)*s++;
                if (c2 >= 97 && c2 < 123) {
                    c2 = (unsigned short)(c2 - 32);
                }
                g = gfx_getPrintGlyphIndex(c2);
            }
            g_1da42c0[g_1da2a10 * 3] = x;
            g_1da42c0[g_1da2a10 * 3 + 1] = y * 16;
            g_1da42c0[g_1da2a10 * 3 + 2] = g;
            x = (unsigned short)(x + 16);
            g_1da2a10++;
        } while (*s != 0);
    }
}
