/* NON-MATCHING best attempt: best ~?%: only saved-register numbering differs (target z=s1,p2=s2,p1=s3,y=s4,i=s5; ours z=s5,i=s4,y=s3), plus a missing b/nop layout; tried decl order, split i/j loops, explicit pointers, branch order */
#include "symbols.h"

extern void FUN_00302ae0(void *, int, int);

/* FUN_003404d0 0x3404D0, 432 bytes */
void FUN_003404d0(unsigned char a, unsigned char n, int y, int z)
{
    int i;
    int j;
    if (g_1ddea78 != 2) {
        for (j = 0; j < n; j++) {
            if (j == a)
                FUN_00302ae0(g_3d3830 + g_3d3e98[j] * 12, y + j * 32, z);
            else
                FUN_00302ae0(g_3d3830 + g_3d3ea0[j] * 12, y + j * 32, z);
        }
    } else {
        for (i = 0; i < n; i++) {
            if (i == a)
                FUN_00302ae0(g_3d3830 + g_3d3e98[i] * 12, y + i * 32 - 32, z);
            else
                FUN_00302ae0(g_3d3830 + g_3d3ea0[i] * 12, y + i * 32 - 32, z);
        }
    }
}
