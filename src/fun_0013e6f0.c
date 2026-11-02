#include "symbols.h"

extern int FUN_0018dd20(int idx);

/* fun_0013e6f0 0x13E6F0, 96 bytes */
unsigned char FUN_0013e6f0(char *a, char *b)
{
    unsigned char *base = (unsigned char *)FUN_0018dd20(6);
    if (base == 0) {
        return 0;
    }
    {
        int x = *(unsigned short *)(a + 0xEA);
        int y = *(unsigned short *)(b + 0xEA);
        return (base + x * 0x30)[y];
    }
}
