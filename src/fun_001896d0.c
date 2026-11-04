#include "symbols.h"

extern int FUN_00164c60();

/* FUN_001896d0 0x1896D0, 128 bytes */
int FUN_001896d0(char *arg0)
{
    if (*(int *)(arg0 + 0x48C) & 0xFE0) {
        return -1;
    }
    if (*(int *)(arg0 + 0x490) & 0x2000) {
        return -1;
    }
    if (*(short *)(arg0 + 0x500)) {
        return -1;
    }
    if (*(short *)(arg0 + 0x4FE)) {
        return -1;
    }
    if (FUN_00164c60(arg0, 10, 0) != 0) {
        return 10;
    }
    return -1;
}
