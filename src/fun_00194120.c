#include "symbols.h"

/* FUN_00194120 0x194120, 64 bytes */
int FUN_00194120(int a0, char *a1)
{
    if ((unsigned)*(unsigned char *)(a1 + 0x354) < 2U && !(*(int *)(a1 + 0x494) & 0x18)) {
        return 1;
    }
    return 0;
}
