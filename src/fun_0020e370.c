#include "symbols.h"

extern void FUN_0020e050(int a, unsigned short *b, int c, int d);

/* FUN_0020e370 0x20E370, 208 bytes */
void FUN_0020e370(int n, int dx, int dy, int a, unsigned short *p)
{
    int i, y, x;
    while (*p != 0xffff) {
        i = 0;
        if (n > 0) {
            y = 0;
            x = 0;
            do {
                FUN_0020e050(a, p, x, y);
                i++;
                y += dy;
                x += dx;
            } while (i < n);
        }
        p += 8;
    }
}
