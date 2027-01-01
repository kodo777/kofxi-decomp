#include "symbols.h"
/* K&R-style declarations, as the original file had: the definition takes void * where the callers pass int (no one prototype fits both) */
extern void FUN_0020e230();

extern char g_3d9090[];

/* net_drawRoomRowFrame 0x34E1E0, 208 bytes */
/* desc: Draws the background sprites of one list row, brighter when selected. */
void net_drawRoomRowFrame(a, b, c)   /* K&R-style definition: no prototype for the callers (they pass int) */
    void *a;
    void *b;
    int c;
{
    if (c != 0) {
        FUN_0020e230(g_3d9090, 0x27, 0x38, b, 0x210, 0, a, 0, 0x80);
    } else {
        FUN_0020e230(g_3d9090, 0x24, 0x38, b, 0x210, 0, a, 0, 0x40);
    }
    FUN_0020e230(g_3d9090, 0x2a, 0x38, b, 0x210, 0, a, 0, 0x80);
}
