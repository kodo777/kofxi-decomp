#include "symbols.h"

extern int FUN_00164c60();

/* FUN_00189400 0x189400, 128 bytes */
int FUN_00189400(char *arg0)
{
    int v = *(int *)(arg0 + 0x48C);
    if (v & 0x380000) {
        return -1;
    }
    if (*(int *)(arg0 + 0x494) & 0x200) {
        return -1;
    }
    if (v & 1) {
        return -1;
    }
    if (*(short *)(arg0 + 0x4FE)) {
        return -1;
    }
    if (FUN_00164c60(arg0, 4, 0) != 0) {
        return 4;
    }
    return -1;
}
