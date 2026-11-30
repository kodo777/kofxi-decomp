#include "symbols.h"

extern unsigned char g_415510[6][11][2];
extern unsigned char g_4155b0[][3];
extern float g_35c320[][11];
extern float FUN_001a0560(void);

/* gfx_nextLayerDepth 0x12FB50, 672 bytes */
/* desc: Returns the draw depth for a layer, nudged by 0.001 per earlier use this frame, keeping the input depth for class 0x4000. */
float gfx_nextLayerDepth(float x, unsigned int a, unsigned char b)
{
    unsigned int side, r, c;
    unsigned char set, idx;
    unsigned char *p;
    unsigned int cnt;
    float f;

    idx = b & 0x7f;
    side = (b >> 7) & 1;
    switch (a & ~0xff) {
    case 0x100:
    case 0x200:
    case 0x400:
    case 0x800:
    case 0x1000:
    case 0x2000:
    case 0x8000:
    case 0x200000:
    case 0x400000:
    case 0x800000:
    case 0x1000000:
    case 0x80000:
    case 0x100000:
    case 0x10000:
    case 0x20000:
    case 0x40000:
        if (idx == 10) {
            set = 0;
        } else if (idx == 9) {
            set = 0;
        } else {
            r = (a & 0xc) >> 2;
            c = (a & 0x30) >> 4;
            set = g_4155b0[r][c];
        }
        p = &g_415510[set][idx][(unsigned char)side];
        cnt = *p;
        *p = cnt + 1;
        if (side) {
            f = g_35c320[set][idx] - 0.001f * cnt;
        } else {
            f = g_35c320[set][idx] + 0.001f * cnt;
        }
        break;
    case 0x4000:
        return x;
    default:
        f = FUN_001a0560();
        break;
    }
    return f;
}
