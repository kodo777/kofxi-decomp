#include "symbols.h"

/* FUN_0020dee0 0x20DEE0, 160 bytes */
/* desc: Draws at most n characters of a 0xFFFF-terminated 16-bit string at (a, b), 16 pixels apart (0xFFFE: skipped). */
void FUN_0020dee0(int a, int b, unsigned short *p, int n)
{
    while (*p != 0xffff && n > 0) {
        if (*p != 0xfffe) {
            FUN_0020dcf0(a, b, 128, 128, 128, *p);
        }
        a += 16;
        p++;
        n--;
    }
}
