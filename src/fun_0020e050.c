#include "symbols.h"

extern void FUN_0020a510(unsigned int mode, int a1, int a2, int *o1, int *o2, int *o3);
extern void FUN_0020b7d0(int a0, int a1, unsigned short a2, int a3, int a4, unsigned short *p);
extern void FUN_0020ba90(int a0, int a1, int a2, int a3, unsigned short *p);

/* FUN_0020e050 0x20E050, 240 bytes */
void FUN_0020e050(int a, unsigned short *b, int dx, int dy)
{
    int n, x, y;

    FUN_0020a510(b[5], b[6], b[7], &x, &y, &n);
    if (n != 0) {
        int px = x + (b[1] + dx);
        int py = y + (b[2] + dy);
        int w = b[3];
        if (w != 0) {
            FUN_0020b7d0(px, py, w, n, b[4], (unsigned short *)((char *)a + b[0] * 12));
        } else {
            FUN_0020ba90(px, py, n, b[4], (unsigned short *)((char *)a + b[0] * 12));
        }
    }
}
