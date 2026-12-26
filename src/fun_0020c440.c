#include "symbols.h"

extern int g_39a850[];
extern int g_39a860[];
extern char *g_9eb7e8;
extern char g_1c0a390[];
extern char g_1c0a3f0[];
void FUN_00101150(int, int);
void FUN_001017f0(void *, void *);

/* FUN_0020c440 0x20C440, 272 bytes */
/* desc: Uploads picture n (1-based; 0 = none) of style k: its palette (0x400 bytes) and its 256x512 image, from 0x4B400 past g_9eb7e8
 * in steps of 0x20400. */
void FUN_0020c440(int k, int n)
{
    char *p;

    if (n == 0) {
        return;
    }
    n--;
    p = (char *)((unsigned int)g_9eb7e8 + 0x4B400u + n * 0x20400);
    FUN_001014c8(g_1c0a390, g_39a860[k], 1, 0, 0, 0, 16, 16);
    FUN_0010cee0(0);
    FUN_001017f0(g_1c0a390, p);
    FUN_00101150(0, 0);
    FUN_001014c8(g_1c0a3f0, g_39a850[k], 4, 0x13, 0, 0, 0x100, 0x200);
    FUN_0010cee0(0);
    FUN_001017f0(g_1c0a3f0, p + 0x400);
    FUN_00101150(0, 0);
}
