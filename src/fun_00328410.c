#include "symbols.h"

/* director_spriteOpWait 0x328410, 48 bytes */
/* desc: Sprite opcode that holds the script for the given number of frames. */
int director_spriteOpWait(unsigned short *a, char *b)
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
