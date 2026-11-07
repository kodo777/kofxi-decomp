/* NON-MATCHING best attempt: best 94.5%: only s0/s1 swapped (target s1=p(a3), s0=z(a2); ours reverse) and lhu v0 order; tried local copies of z/p, while vs do-while, decl order. Sibling FUN_0020b8e0 same shape */
#include "symbols.h"

typedef unsigned short u16;
extern void FUN_0020b020(int a, int b, int c, int d, int e, int f, int g, int h, int i, int j);

/* FUN_0020b9b0 0x20B9B0, 224 bytes */
void FUN_0020b9b0(int x, int y, int z, u16 *p)
{
    int f;
    FUN_0020b020(x, y, p[3], p[4], z, p[0], p[1], p[2], p[3], p[4]);
    f = p[5];
    if (f != 0) {
        do {
            if (((u16)f) & 1) {
                x += p[3];
            } else {
                y += p[4];
            }
            p += 6;
            FUN_0020b020(x, y, p[3], p[4], z, p[0], p[1], p[2], p[3], p[4]);
            f = p[5];
        } while (f != 0);
    }
}
