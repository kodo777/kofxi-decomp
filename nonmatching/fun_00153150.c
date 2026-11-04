/* NON-MATCHING best attempt: best 98.4%: only slt dest (v0 vs v1) and bnezl+li -1 delay slot vs bnez differ; tried early return, ret var if/else, hoisted src, n local, ret=-1 default with >= */
#include "symbols.h"

/* FUN_00153150 0x153150, 160 bytes */
int FUN_00153150(short *dst, int idx)
{
    unsigned short *tbl = (unsigned short *)FUN_00152ae0(8);
    unsigned short *src = tbl + 1;
    int ret = -1;

    if (tbl[0] >= idx) {
        src += idx * 5;
        dst[0] = src[0];
        dst[1] = src[1];
        dst[2] = src[2];
        dst[3] = src[3];
        dst[4] = src[4];
        dst[5] = (dst[0] & 0x8000) >> 15;
        dst[0] = dst[0] & 0x7fff;
        ret = 0;
    }
    return ret;
}
