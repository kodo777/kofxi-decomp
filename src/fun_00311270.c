#include "symbols.h"

extern unsigned char D_361DF0[][4];
void FUN_0018f1f0(int a);

/* FUN_00311270 0x311270, 128 bytes */
void FUN_00311270(unsigned char *p)
{
    int i;
    unsigned short id = p[1];
    FUN_0018f1f0(id);
    for (i = 0; i < 2; i++) {
        unsigned char v = D_361DF0[id][i * 2];
        if (v != 0xFF) {
            FUN_0018f1f0(v);
        }
    }
}
