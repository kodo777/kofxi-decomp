#include "symbols.h"
/* Builds a static GS packet at 0x1BEFCC0: DMA tag, GIF tags, then a 10 x 14 grid of 64x32 sprites (two vertices each),
   closed by an end tag at 0x1BF31B0.
   p must be declared first to get v1 (declared after the other locals it gets t7). */
typedef unsigned long long u64;
typedef struct { int u, v, p0, p1, r, g, b, a, x, y, z, f; } Vtx1a7b70;
extern __int128 g_1befcc0, g_1bf31b0;
extern u64 g_1befcd0, g_1befcd8, g_1befce0, g_1befce8, g_1befcf0, g_1befcf8, g_1befd00, g_1befd08, g_1befd10, g_1befd18, g_1befd20, g_1befd28;
extern Vtx1a7b70 g_1befd30[];
#define VTX(p, U, V, X, Y) \
    (p)->u = U; (p)->v = V; (p)->p0 = 0; (p)->p1 = 0; \
    (p)->r = 0x80; (p)->g = 0x80; (p)->b = 0x80; (p)->a = 0x40; \
    (p)->x = X; (p)->y = Y; (p)->z = 0; (p)->f = 0;

void FUN_001a7b70(void)
{
    Vtx1a7b70 *p;
    int j, i, x, y;
    g_1befcc0 = 0;
    *(int *)&g_1befcc0 = 0x1000034E;
    g_1befcd0 = 0x1000000000000004ULL;
    g_1befcd8 = 0xE;
    g_1befce0 = 0;
    g_1befce8 = 0x3F;
    g_1befcf0 = 0x200000066802A300ULL;
    g_1befcf8 = 6;
    g_1befd00 = 0x60;
    g_1befd08 = 0x14;
    g_1befd10 = 5;
    g_1befd18 = 8;
    g_1befd20 = 0x60AB40000000808CULL;
    g_1befd28 = 0x513513;
    p = g_1befd30;
    for (y = 0, i = 0; i < 14; y += 32, i++) {
        for (x = 0, j = 0; j < 10; j++) {
            VTX(p, x * 16, y * 16, x * 16 + 0x6C00, y * 16 + 0x7200)
            VTX(p + 1, (x + 64) * 16 - 8, (y + 32) * 16 - 8, (x + 64) * 16 + 0x6C00, (y + 32) * 16 + 0x7200)
            x += 64;
            p += 2;
        }
    }
    g_1bf31b0 = 0;
    *(int *)&g_1bf31b0 = 0x70000000;
}
