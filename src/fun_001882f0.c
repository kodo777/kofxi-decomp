#include "symbols.h"

extern int FUN_001699c0(void);

/* fun_001882f0 0x1882F0, 112 bytes */
short FUN_001882f0(char *a)
{
    unsigned short r;
    if (*(int *)(a + 1180) & 0x08000100) {
        return -1;
    }
    r = FUN_001699c0();
    if (r == 0xffff) {
        return -1;
    }
    *(unsigned char *)(a + 246) = 2;
    *(unsigned char *)(a + 1405) = 0;
    return r;
}
