/* symbols.h declares FUN_0020db00 with a char * string; this unit keeps the real type */
#define FUN_0020db00 FUN_0020db00_symbols_h
#include "symbols.h"
#undef FUN_0020db00

/* FUN_0020db00 0x20DB00, 128 bytes */
/* desc: Draws a 0xFFFF-terminated 16-bit character string at (a, b), 32 pixels per character (0xFFFE: skipped). */
void FUN_0020db00(int a, int b, unsigned short *p)
{
    unsigned short v;

    for (v = *p; v != 0xffff; v = *p, a += 32) {
        if (v != 0xfffe) {
            FUN_0020da70(a, b, 128, 128, 128, v);
        }
        p++;
    }
}
