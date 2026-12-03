#include "symbols.h"

extern unsigned char D_361DF0[][4];

/* side_releaseMemberCharRes 0x311270, 128 bytes */
/* desc: Frees the character resources of a side member's character id and of the up to two extra ids listed for it in D_361DF0. */
void side_releaseMemberCharRes(unsigned char *p)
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
