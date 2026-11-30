#include "symbols.h"

extern unsigned short g_9bea26, g_9bea32;
extern void FUN_0014e3f0(int, int);

/* menu_stepSelectionHorizontal 0x3367C0, 192 bytes */
/* desc: Advances or reverses a wrapping selection index on pad bits 0x20/0x80 with a cursor sound. */
int menu_stepSelectionHorizontal(int a, signed char b)
{
    int m = (unsigned short)(g_9bea26 | g_9bea32);
    if (m & 0xa0) {
        FUN_0014e3f0(0x125, 0);
        a = (signed char)(a + 1);
        if (m & 0x80) {
            a = (signed char)(a - 2);
        }
        if ((signed char)a < 0) {
            a = (signed char)(b - 1);
        } else if ((signed char)a >= b) {
            a = 0;
        }
    }
    return a;
}
