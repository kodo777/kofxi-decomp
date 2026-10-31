#include "symbols.h"

/* FUN_00336e50 0x336E50, 80 bytes */
unsigned char FUN_00336e50(unsigned char *p, unsigned char c)
{
    unsigned char i = 0;
    while (*p != 0xFF) {
        if (*p == c) {
            return i;
        }
        p++;
        i++;
    }
    return 0;
}
