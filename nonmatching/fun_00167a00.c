/* NON-MATCHING best attempt: best 88.1%: target has extra andi 0xff on x/y at use and y in a2 (live across x range); u8/int locals, casts, inline helpers, early y load tried; none gave both */
#include "symbols.h"

/* FUN_00167a00 0x167A00, 176 bytes */
int FUN_00167a00(unsigned char *a, unsigned char *b)
{
    unsigned char x = b[30];
    unsigned char y;
    if (x != 0) {
        if (*(unsigned short *)(b + 14) & 0x80) {
            if (x == (x & a[1001])) return 0;
        } else {
            if (x & a[1001]) return 0;
        }
    }
    y = b[31];
    if (y != 0) {
        if (*(unsigned short *)(b + 14) & 0x200) {
            if (y != (y & a[1001])) return 0;
        } else {
            if (!(y & a[1001])) return 0;
        }
    }
    return 1;
}
