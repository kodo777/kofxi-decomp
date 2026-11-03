#include "symbols.h"

extern int FUN_00168e60(void);

/* fun_001883c0 0x1883C0, 112 bytes */
short FUN_001883c0(char *a)
{
    unsigned short r;
    if (*(int *)(a + 1180) & 0x08000100) {
        return -1;
    }
    if (*(int *)(a + 1172) & 1) {
        return -1;
    }
    r = FUN_00168e60();
    if (r == 0xffff) {
        return -1;
    }
    return r;
}
