#include "symbols.h"

typedef unsigned short u16;

/* FUN_0020b9b0 0x20B9B0, 224 bytes */
void FUN_0020b9b0(int x, int y, unsigned int z, u16 *p)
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
