#include "symbols.h"

/* FUN_001565e0 0x1565E0, 48 bytes */
int FUN_001565e0(int a, unsigned char *p)
{
    if (*(int *)(p + 0x270) & 0x49200) {
        return 0x80;
    }
    return 0x81;
}
