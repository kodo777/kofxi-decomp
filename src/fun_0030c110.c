#include "symbols.h"

#define SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld) \
    ((unsigned long)(tbp) | ((unsigned long)(tbw) << 14) | ((unsigned long)(psm) << 20) | \
     ((unsigned long)(tw) << 26) | ((unsigned long)(th) << 30) | ((unsigned long)(tcc) << 34) | \
     ((unsigned long)(tfx) << 35) | ((unsigned long)(cbp) << 37) | ((unsigned long)(cpsm) << 51) | \
     ((unsigned long)(csm) << 55) | ((unsigned long)(csa) << 56) | ((unsigned long)(cld) << 61))

/* FUN_0030c110 0x30C110, 400 bytes */
void FUN_0030c110(void *obj, unsigned int i)
{
    char *p = *(char **)((char *)obj + 0x10);
    unsigned int cbp;
    unsigned int tbp;
    char *q;

    *(unsigned int *)(*(char **)(p + 0x17C) + 0x60) = i;
    if (i < 7) {
        tbp = (i << 16) / 4 / 64 + 0x3480;
    } else {
        tbp = 0x3B80;
    }
    if (i < 7) {
        cbp = (i << 10) / 4 / 64 + 0x3E80;
    } else {
        cbp = 0x3E9C;
    }
    q = *(char **)((char *)obj + 0xB4);
    if (*(int *)(p + 0x158) != 0) {
        if (g_1d33ba0[i] == 8) {
            *(unsigned long *)(q + 0x30) =
                SET_TEX0(tbp, 4, 0x13, 8, 8, 1, 0, cbp, 0, 0, 0, 1);
        } else {
            *(unsigned long *)(q + 0x30) =
                SET_TEX0(tbp, 4, 0x14, 8, 8, 1, 0, cbp, 0, 0, 0, 1);
        }
    } else {
        if (g_1d33ba0[i] == 8) {
            *(unsigned long *)(q + 0x30) =
                SET_TEX0(tbp, 4, 0x13, 8, 8, 1, 1, cbp, 0, 0, 0, 1);
        } else {
            *(unsigned long *)(q + 0x30) =
                SET_TEX0(tbp, 4, 0x14, 8, 8, 1, 1, cbp, 0, 0, 0, 1);
        }
    }
}
