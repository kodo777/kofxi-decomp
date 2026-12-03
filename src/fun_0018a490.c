#include "symbols.h"

/* side_getBattleWinnerType 0x18A490, 144 bytes */
/* desc: Returns 2 if no side has its b06 (winner) bit set, 1 if a CPU side has it, else 0. */
int side_getBattleWinnerType(void)
{
    unsigned char a = sides_getCpuMask() & 3;
    int b = sides_getB06Mask() & 3;

    if (b == 0) {
        return 2;
    }
    if ((a & 1) && ((unsigned char)b & 1)) {
        return 1;
    }
    if ((a & 2) && ((unsigned char)b & 2)) {
        return 1;
    }
    return 0;
}
