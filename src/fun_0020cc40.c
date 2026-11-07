#include "symbols.h"

extern char g_1c0a390[];
extern char g_1c0a3f0[];
extern char g_1ccf900[];
extern char g_1ccf500[];
void FUN_001017f0(void *, void *);
void FUN_00101150(int, int);

/* FUN_0020cc40 0x20CC40, 192 bytes */
void FUN_0020cc40(void)
{
    FUN_001014c8(g_1c0a390, 16000, 1, 0, 0, 0, 16, 16);
    FUN_0010cee0(0);
    FUN_001017f0(g_1c0a390, g_1ccf500);
    FUN_00101150(0, 0);
    FUN_001014c8(g_1c0a3f0, 13440, 4, 19, 0, 0, 256, 512);
    FUN_0010cee0(0);
    FUN_001017f0(g_1c0a3f0, g_1ccf900);
    FUN_00101150(0, 0);
}
