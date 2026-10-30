#include "symbols.h"

/* FUN_00193f30 0x193F30, 64 bytes */
void FUN_00193f30(char *p)
{
    char *b = p + 0x314;
    char *a = p + 0x268;
    short n = *(short *)(p + 0x39a);
    if (n != 0 && !(*(int *)(a + 8) & 0xDB600)) {
        *(short *)(b + 0x86) = n - 1;
    }
}
