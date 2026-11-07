#include "symbols.h"

extern void FUN_0020e990(int a, unsigned short *p, int c, int d, int e);

/* FUN_0020eaa0 0x20EAA0, 224 bytes */
void FUN_0020eaa0(unsigned a0, unsigned a1, int a2, int a3, int a4, unsigned short *p)
{
    unsigned i;
    int y, x;
    if (*p != 0xffff) {
        do {
            i = 0;
            if (a1 != 0) {
                y = 0;
                x = 0;
                do {
                    FUN_0020e990(a4, p, i == a0, x, y);
                    i++;
                    y += a3;
                    x += a2;
                } while (i < a1);
            }
            p += 10;
        } while (*p != 0xffff);
    }
}
