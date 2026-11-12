/* NON-MATCHING best attempt: best 98.0%: only reg alloc/order of the final call's offset (target keeps idx*12 in a0, computes s0+a0 after lhu; ours folds s0+o first); tried hoisted base ptr, reassociation, temp, 2D array, all-inline call args (98.0), 12-byte struct array index (97.5, sra), direct global no local p (loses s0 hoist) */
#include "symbols.h"

extern int FUN_00341640(int);
extern void FUN_00302ae0(char *, int, int);
extern unsigned short D_3D3834[][6];

/* FUN_00340680 0x340680, 496 bytes */
void FUN_00340680(int a, int b, int i)
{
    char *p = g_3d3830;

    if (g_1ddea78 == 0) {
        if (i + g_1ddea64 * 18 < 40) {
            if (FUN_00341640(i)) {
                FUN_00302ae0(p + (i + (g_1ddea64 * 18 + 46)) * 12, a, b);
            } else {
                FUN_00302ae0(p + 144, a, b);
            }
        }
    } else if (g_1ddea78 == 1) {
        if (i + g_1ddea64 * 18 < 36) {
            FUN_00302ae0(p + (i + (g_1ddea64 * 18 + 46)) * 12, a, b);
        }
    } else if (i + g_1ddea64 * 9 < 34) {
        int o, k;
        if (FUN_00341640(i)) {
            FUN_00302ae0(p + (i + 92) * 12, a, b);
        } else {
            FUN_00302ae0(p + 1092, a, b);
        }
        k = (i + (g_1ddea64 * 9 + 102)) * 12;
        o = a + 64 - ((unsigned)*(unsigned short *)((char *)D_3D3834 + k) >> 1);
        FUN_00302ae0(p + k, o, b + 56);
    }
}
