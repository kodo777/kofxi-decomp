#include "symbols.h"

/* FUN_00193f70 0x193F70, 64 bytes */
void FUN_00193f70(Actor *p)
{
    char *b = ((char *)p) + 0x314;
    char *a = ((char *)p) + 0x268;
    short n = p->s39c;
    if (n != 0 && !(*(int *)(a + 8) & 0xDB600)) {
        *(short *)(b + 0x88) = n - 1;
    }
}
