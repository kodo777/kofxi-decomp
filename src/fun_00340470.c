#include "symbols.h"
#include "divcheck.h"

/* FUN_00340470 0x340470, 96 bytes */
unsigned char FUN_00340470(unsigned char a, unsigned char b, unsigned char c)
{
    if (b > a) {
        b = c - (c * (b - (a + 1))) / (a + 1);
    } else {
        b = (b * c) / a;
    }
    return b;
}
