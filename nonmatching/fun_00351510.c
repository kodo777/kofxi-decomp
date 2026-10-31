/* NON-MATCHING best attempt: best 98.6%: only register allocation differs (target idx t0/b0 t0, a a3, b a2, j t1; ours a4/a3/a4/a5). Tried member-struct ptrs, decl order, do-while, extra index local */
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
        b = b0;
        for (j = 0; j < 3; j++) {
            if (a[0x150] == b[0x150] && a[0x151] < 12 && a[0x151] == b[0x151]) {
                a[0x151] ^= 1;
                a[0x152] ^= 1;
            }
            b += 0x20;
        }
        a += 0x20;
    }
}
