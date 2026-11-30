#include "symbols.h"

/* stage_setEnabled 0x1527B0, 96 bytes */
/* desc: Clears (argument 1) or sets (argument 0) the stage-suppressed flag used during screen dim and marks the stage state dirty. */
void stage_setEnabled(int a)
{
    switch (a) {
    case 1:
        g_92f348 &= ~2;
        break;
    case 0:
        g_92f348 |= 2;
        break;
    }
    g_92f348 |= 1;
}
