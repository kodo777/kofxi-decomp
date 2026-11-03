#include "symbols.h"

/* FUN_00328410 0x328410, 48 bytes */
int FUN_00328410(unsigned short *a, char *b)
{
    int r;
    (*(volatile unsigned short *)(b + 0xD6))++;
    if (!(*(volatile unsigned short *)(b + 0xD6) < *a)) {
        *(unsigned short *)(b + 0xD6) = 0;
        r = 0x401;
    } else {
        r = 0x101;
    }
    return r;
}
