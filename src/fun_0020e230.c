#include "symbols.h"

extern void FUN_0020a510(unsigned int mode, int a1, int a2, int *o1, int *o2, int *o3);
extern void FUN_0020b7d0(int a0, int a1, int a2, int a3, int a4, unsigned short *p);
extern void FUN_0020ba90(int a0, int a1, int a2, int a3, unsigned short *p);

/* FUN_0020e230 0x20E230, 224 bytes */
void FUN_0020e230(char *base, int idx, int x, int y, int w, int c, unsigned int mode, int a1, int a2)
{
    int n, ox, oy;
    FUN_0020a510(mode, a1, a2, &ox, &oy, &n);
    if (n != 0) {
        int px = x + ox;
        int py = y + oy;
        if (w != 0) {
            FUN_0020b7d0(px, py, w, n, c, (unsigned short *)(base + idx * 12));
        } else {
            FUN_0020ba90(px, py, n, c, (unsigned short *)(base + idx * 12));
        }
    }
}
