#include "symbols.h"

extern int FUN_00164c60();

/* FUN_00189550 0x189550, 112 bytes */
int FUN_00189550(void *arg0)
{
    if (*(unsigned int *)((char *)arg0 + 0x48c) & 0x380000) {
        return -1;
    }
    if (*(unsigned int *)((char *)arg0 + 0x494) & 0x200) {
        return -1;
    }
    if (*(short *)((char *)arg0 + 0x4fe) != 0) {
        return -1;
    }
    if (FUN_00164c60(arg0, 2, 0) != 0) {
        return 2;
    } else {
        return -1;
    }
}
