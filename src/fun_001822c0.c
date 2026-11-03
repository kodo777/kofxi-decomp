#include "symbols.h"

extern unsigned char *FUN_00189f60(void *p);

/* fun_001822c0 0x1822C0, 112 bytes */
int FUN_001822c0(unsigned char *p)
{
    unsigned char *q;
    *(unsigned int *)(p + 0x530) |= 0x20000;
    q = *(unsigned char **)(FUN_00189f60(*(void **)(p + 0xDC)) + 0x10);
    if (q == 0) {
        return 1;
    }
    return (*(unsigned int *)(q + 0x494) & 1) != 0;
}

int func_00182310(void)
{
    return 1;
}

int func_00182320(void)
{
    return 1;
}
