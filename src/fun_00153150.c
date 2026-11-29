#include "symbols.h"

/* FUN_00153150 0x153150, 160 bytes */
int FUN_00153150(short *dst, int idx)
{
    unsigned short *tbl = (unsigned short *)stage_getParamSection(8);
    int n = *tbl++;
    int bad = n < idx;
    int ret;

    if (!bad) {
        tbl += idx * 5;
        dst[0] = tbl[0];
        dst[1] = tbl[1];
        dst[2] = tbl[2];
        dst[3] = tbl[3];
        dst[4] = tbl[4];
        dst[5] = (dst[0] & 0x8000) >> 15;
        dst[0] = dst[0] & 0x7fff;
        ret = 0;
    } else {
        ret = -1;
    }
    return ret;
}
