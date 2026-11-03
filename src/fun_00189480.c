#include "symbols.h"

extern int FUN_00164c60();

/* FUN_00189480 0x189480, 112 bytes */
int FUN_00189480(void *arg0)
{
    if (*(unsigned int *)((char *)arg0 + 0x494) & 0x200) {
        return -1;
    }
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
