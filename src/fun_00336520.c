#include "symbols.h"
extern unsigned short g_9bea26, g_9bea32;
extern void FUN_0014e3f0(int, int);

/* menu_stepSelectionVertical 0x336520, 192 bytes */
/* desc: Advances or reverses a wrapping selection index on pad bits 0x10/0x40 with a cursor sound. */
int menu_stepSelectionVertical(int a, int b)
{
    int m = (g_9bea26 | g_9bea32) & 0xffff;
    if (m & 0x50) {
        FUN_0014e3f0(0x125, 0);
        a = (signed char)(a + 1);
        if (m & 0x10) {
            a = (signed char)(a - 2);
        }
        if ((signed char)a < 0) {
            a = (signed char)((signed char)b - 1);
        } else if ((signed char)a >= (signed char)b) {
            a = 0;
        }
    }
    return a;
}
