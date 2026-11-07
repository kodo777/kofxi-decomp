/* NON-MATCHING best attempt: best 96.0%: only addiu a0,v0,2 (base=tbl+1) is scheduled before lhu in ours vs after in target (v0/v1 regs differ); tried base local, int n, p+2, ptr arithmetic, if-inverted forms */
#include "symbols.h"

int FUN_00152f20(short *dst, int idx)
{
    unsigned short *tbl = (unsigned short *)FUN_00152ae0(10);
    unsigned short *base = tbl + 1;
    unsigned short *e;
    unsigned short a, b, c;
    if (*tbl >= idx) {
        e = (unsigned short *)((char *)base + idx * 14);
        a = e[0];
        dst[0] = a & 0x1f;
        ((char *)dst)[12] = (a >> 12) & 0xf;
        dst[1] = ((short *)e)[1];
        dst[2] = ((short *)e)[2];
        b = e[3];
        dst[3] = b & 0xff;
        ((char *)dst)[16] = (b >> 8) & 3;
        ((char *)dst)[15] = (b >> 10) & 0x3f;
        dst[4] = e[4];
        dst[5] = e[5];
        c = e[6];
        ((char *)dst)[13] = c;
        ((char *)dst)[14] = (c >> 8) & 0x80;
        ((char *)dst)[17] = (c >> 8) & 0x7f;
        return 0;
    }
    return -1;
}
