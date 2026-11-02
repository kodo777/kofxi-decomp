#include "symbols.h"

extern int FUN_00164c60();

/* FUN_001894f0 0x1894f0, 96 bytes */
int FUN_001894f0(void *arg0)
{
    if (*(unsigned int *)((char *)arg0 + 0x48c) & 0x380000) {
        return -1;
    }
    if (*(short *)((char *)arg0 + 0x4fe) != 0) {
        return -1;
    }
    if (FUN_00164c60(arg0, 1, 0) != 0) {
        return 1;
    } else {
        return -1;
    }
}
