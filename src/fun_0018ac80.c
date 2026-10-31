#include "symbols.h"

/* FUN_0018ac80 0x18AC80, 80 bytes */
int FUN_0018ac80(char *p)
{
    if ((*(unsigned *)(p + 0x498) & 0x2000) && (*(unsigned *)(p + 0x490) & 0x2000)
        && *(int *)(p + 0x1c) < 0 && *(short *)(p + 2) >= 0x220) {
        return 1;
    }
    return 0;
}
