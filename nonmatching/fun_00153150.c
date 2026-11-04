/* NON-MATCHING best attempt: best 98.4%: slt at/v0 + bnez vs bnezl. Retry 2 tried: early return with idx>tbl[0] (85.6%), struct {n; ent[]} early return (86.6%), ret=-1 default with idx<=tbl[0] (98.4%, same diff), body-first if/else ret=0 else ret=-1 (94.5%: gives bnezl but lhu into v0 and slt at). Next: combine if/else-ret with a separate tbl[0] local / goto fail label */
#include "symbols.h"

/* FUN_00153150 0x153150, 160 bytes */
int FUN_00153150(short *dst, int idx)
{
    unsigned short *tbl = (unsigned short *)FUN_00152ae0(8);
    unsigned short *src = tbl + 1;
    int ret = -1;

    if (idx <= tbl[0]) {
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
