/* NON-MATCHING best attempt: best 76.9%: scheduling differs (target hoists li t2,16 and p-offset math before arg setup, ours interleaves; sz local, expr order, split statements tried) */
#include "symbols.h"

extern char g_1c0a390[];
extern char g_1c0a3f0[];
extern char *g_9eb7e8;
extern short g_39a850[][2];
extern short g_39a860[][2];
void FUN_001017f0(void *, void *);
void FUN_00101150(int, int);

/* FUN_0020c440 0x20C440, 272 bytes */
void FUN_0020c440(int a, int b)
{
    char *p;
    int sz = 16;
    if (b != 0) {
        p = g_9eb7e8 + 0x4B400 + (b - 1) * 0x20400;
        FUN_001014c8(g_1c0a390, g_39a860[a][0], 1, 0, 0, 0, sz, sz);
        FUN_0010cee0(0);
        FUN_001017f0(g_1c0a390, p);
        FUN_00101150(0, 0);
        sz = 256;
        FUN_001014c8(g_1c0a3f0, g_39a850[a][0], 4, 19, 0, 0, sz, sz * 2);
        FUN_0010cee0(0);
        FUN_001017f0(g_1c0a3f0, p + 0x400);
        FUN_00101150(0, 0);
        return;
        FUN_001014c8(g_1c0a390, g_39a860[a][0], 1, 0, 0, 0, sz, sz);
        FUN_0010cee0(0);
        FUN_001017f0(g_1c0a390, p);
        FUN_00101150(0, 0);
        FUN_001014c8(g_1c0a3f0, g_39a850[a][0], 4, 19, 0, 0, 256, 512);
        FUN_0010cee0(0);
        FUN_001017f0(g_1c0a3f0, p + 0x400);
        FUN_00101150(0, 0);
    }
}
