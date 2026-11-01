#include "symbols.h"

extern unsigned char g_415510[6][11][2];
extern unsigned char g_4155b0[][3];
extern float g_35c320[][11];

/* FUN_0012f9c0 0x12F9C0, 400 bytes */
float FUN_0012f9c0(unsigned int a, unsigned char b)
{
    unsigned int idx, side, r, c;
    unsigned char set, i2;
    unsigned char *p;
    unsigned int cnt;
    float f;

    idx = b & 0x7f;
    side = (b >> 7) & 1;
    if (idx == 10) {
        set = 0;
    } else if (idx == 9) {
        set = 0;
    } else {
        r = (a & 0xc) >> 2;
        c = (a & 0x30) >> 4;
        set = g_4155b0[r][c];
    }
    i2 = idx;
    p = &g_415510[set][i2][(unsigned char)side];
    cnt = *p;
    *p = cnt + 1;
    if (side) {
        f = 0.001f * (float)cnt;
        return g_35c320[set][i2] - f;
    }
    f = 0.001f * (float)cnt;
    return f + g_35c320[set][i2];
}
