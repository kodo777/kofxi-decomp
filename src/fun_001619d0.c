#include "symbols.h"

/* FUN_001619d0 0x1619D0, 112 bytes */
void FUN_001619d0(short *p, int mode)
{
    switch (mode) {
    case 0:
        p[0] = 20;
        p[1] = -1;
        p[2] = 0;
        break;
    case 1:
        p[0] = 20;
        p[1] = -1;
        p[2] = 0;
        break;
    case 2:
        p[0] = 20;
        p[1] = -2;
        p[2] = 0;
        break;
    }
    *(int *)(p + 4) = 0;
    *(int *)(p + 6) = 0;
}
