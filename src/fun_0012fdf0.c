#include "symbols.h"

extern unsigned char g_4155a0[][3];
extern unsigned char g_4155b0[][3];
extern void FUN_0012fe90(unsigned x, int a, int b);

/* FUN_0012fdf0 0x12FDF0, 160 bytes */
void FUN_0012fdf0(unsigned x, int flag)
{
    if (flag) {
        unsigned c = (x & 0x30) >> 4;
        unsigned r = (x & 0xc) >> 2;
        unsigned char v = g_4155b0[r][c];
        g_4155a0[r][c] = v;
        FUN_0012fe90(x, v - 2, c);
    } else {
        unsigned r = (x & 0xc) >> 2;
        FUN_0012fe90(x, g_4155a0[r][(x & 0x30) >> 4], r);
    }
}
