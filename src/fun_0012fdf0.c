#include "symbols.h"

extern unsigned char g_4155a0[][3];
extern unsigned char g_4155b0[][3];
extern void gfx_setMemberDepthRank(unsigned x, int a, int b);

/* gfx_setDepthRankRaised 0x12FDF0, 160 bytes */
/* desc: Saves a member's draw depth rank and moves it two ranks towards 0, or with flag 0 moves it back to the saved rank. */
void gfx_setDepthRankRaised(unsigned x, int flag)
{
    if (flag) {
        unsigned c = (x & 0x30) >> 4;
        unsigned r = (x & 0xc) >> 2;
        unsigned char v = g_4155b0[r][c];
        g_4155a0[r][c] = v;
        gfx_setMemberDepthRank(x, v - 2, c);
    } else {
        unsigned r = (x & 0xc) >> 2;
        gfx_setMemberDepthRank(x, g_4155a0[r][(x & 0x30) >> 4], r);
    }
}
