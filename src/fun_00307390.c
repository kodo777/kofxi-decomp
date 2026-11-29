#include "symbols.h"

#define P64(o) (*(long long *)((char *)g_1d11dc0 + (o)))
#define P32(o) (*(int *)((char *)g_1d11dc0 + (o)))

/* gfx_drawStillTile 0x307390, 640 bytes */
/* desc: Builds the GS packet that draws one 128x128 tile of a full-screen still image with the current fade alpha. */
void gfx_drawStillTile(int a, int b)
{
    int x0 = (a << 11) + 27648;
    int x1 = ((a + 1) << 11) + 27648;
    int y0 = (b << 11) + 29184;
    int y1 = ((b + 1) << 11) + 29184;
    P64(0) = 0x1000000000000004LL;
    P64(8) = 14;
    P64(16) = 0;
    P64(24) = 63;
    P64(32) = (long long)(int)((g_1d11db0 << 9) + 13440) | 0x20000005DC010000LL;
    P64(40) = 6;
    P64(48) = 0;
    P64(56) = 20;
    P64(64) = 5;
    P64(72) = 8;
    P64(80) = 0x60AB400000008001LL;
    P64(88) = 0x413413;
    P32(96) = 0;
    P32(100) = 0;
    P32(104) = 0;
    P32(108) = 0;
    P32(112) = 128;
    P32(116) = 128;
    P32(120) = 128;
    P32(124) = g_1d11d48;
    P32(128) = x0;
    P32(132) = y0;
    P32(136) = 256;
    P32(140) = 0;
    P32(144) = 2048;
    P32(148) = 2048;
    P32(152) = 0;
    P32(156) = 0;
    P32(160) = 128;
    P32(164) = 128;
    P32(168) = 128;
    P32(172) = g_1d11d48;
    P32(176) = x1;
    P32(180) = y1;
    P32(184) = 256;
    P32(188) = 0;
    g_1d11dc0 = (char *)g_1d11dc0 + 192;
}
