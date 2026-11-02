#include "symbols.h"

extern int FUN_00164c60();

/* FUN_001893a0 0x1893a0, 96 bytes */
int FUN_001893a0(void *arg0)
{
    if (*(unsigned int *)((char *)arg0 + 0x48c) & 1) {
        return -1;
    }
    if (*(short *)((char *)arg0 + 0x4fe) != 0) {
        return -1;
    }
    if (FUN_00164c60(arg0, 4, 0) != 0) {
        return 4;
    } else {
        return -1;
    }
}
