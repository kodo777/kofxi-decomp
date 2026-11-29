#include "symbols.h"

/* cam_getScrollYModePriority 0x31FF10, 128 bytes */
/* desc: Maps a camera Y request mode to its priority rank. */
int cam_getScrollYModePriority(int x)
{
    int r = 0;
    int tbl[5] = { 0, 2, 1, 4, 3 };
    int i = 0;
    int *p = tbl;
    do {
        if (x == *p) {
            r = i;
            break;
        }
        i++;
        p++;
    } while (i < 5);
    return r;
}

/* start of the data blob at 0x3D0A18 (shared .data range 0x3D0A00-0x3D0A20) */
