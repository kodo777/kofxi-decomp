#include "symbols.h"
extern void FUN_0020b020(int a, int b, int c, int d, int e, int f, int g, int h, int i, int j);

typedef unsigned short u16;

/* FUN_0020b8e0 0x20B8E0, 208 bytes */
void FUN_0020b8e0(int x, int y, u16 *p)
{
    int f;
    FUN_0020b020(x, y, p[3], p[4], 128, p[0], p[1], p[2], p[3], p[4]);
    f = p[5];
    if (f != 0) {
        do {
            if (((u16)f) & 1) {
                x += p[3];
            } else {
                y += p[4];
            }
            p += 6;
            FUN_0020b020(x, y, p[3], p[4], 128, p[0], p[1], p[2], p[3], p[4]);
            f = p[5];
        } while (f != 0);
    }
}
