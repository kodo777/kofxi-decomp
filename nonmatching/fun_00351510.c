/* NON-MATCHING best attempt: best 99.0%: 'for (j = 0, b = b0; ...)' (j=0 before b=b0) fixed the move order (98.6->99.0); only a/b0 swapped: target b0 in t0, a in a3, ours b0 a3, a t0. Tried: b0 hoisted from inner init (76.7), a in outer for-init (80.2), a before b0 (98.0, a still t0), block-scoped b/j (98.0), g_sides[x].member[i].charaId index form either operand order (~80) */
#include "symbols.h"

/* FUN_00351510 0x351510, 192 bytes */
void FUN_00351510(void)
{
    int i;
    int j;
    int k;
    unsigned char *a;
    unsigned char *b;
    unsigned char *b0;

    k = g_9e9490;
    b0 = (unsigned char *)&g_sides[k];
    a = (unsigned char *)&g_sides[g_9e9488];
    for (i = 0; i < 3; i++) {
        for (j = 0, b = b0; j < 3; j++) {
            if (a[0x150] == b[0x150] && a[0x151] < 12 && a[0x151] == b[0x151]) {
                a[0x151] ^= 1;
                a[0x152] ^= 1;
            }
            b += 0x20;
        }
        a += 0x20;
    }
}
