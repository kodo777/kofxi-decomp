#include "symbols.h"

extern int actor_isAnimEnd(unsigned short *p);

/* FUN_00156640 0x156640, 80 bytes */
int FUN_00156640(int unused, char *p)
{
    if (*(int *)(p + 0x270) & 0x49200) {
        return 0x80;
    }
    if (actor_isAnimEnd((unsigned short *)(p + 0x268)) != 0) {
        return 1;
    }
    return 0x80;
}
