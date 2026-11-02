#include "symbols.h"

extern char *FUN_0018dad0(int unused, unsigned short a, unsigned char b);

/* FUN_0018dc80 0x18DC80, 64 bytes */
char *FUN_0018dc80(int a0, unsigned short a1, unsigned char a2, unsigned char a3)
{
    char *p = FUN_0018dad0(a0, a1, a2);
    char *r;
    if (p != 0) {
        r = p + ((unsigned short *)p)[a3];
    } else {
        r = 0;
    }
    return r;
}
