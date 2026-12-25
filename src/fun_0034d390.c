#include "symbols.h"

extern char *g_3d4090;
extern char g_3d8e30[], g_3d8f60[], g_3d8fd0[], g_3d9050[];
extern void FUN_0020e370(int, int, int, char *, char *);
extern void FUN_0020de20(int, int, int, char *);
extern void FUN_0020dda0(int, int, char *);

/* FUN_0034d390 0x34D390, 244 bytes: draws the 20-row net list from the g_3d4090 records (as net_drawEntryTable) */
void FUN_0034d390(void)
{
    int i;
    int off, y;
    FUN_0020a460();
    FUN_0020e310(g_3d8e30, g_3d8f60);
    FUN_0020e910(g_1de4370, g_3d8e30, g_3d8fd0);
    FUN_0020e370(20, 0, 16, g_3d8e30, g_3d9050);
    FUN_0020a660(5, 0);
    i = 0;
    off = 0;
    y = 0x68;
    for (; i < 20; i++) {
        unsigned char *p = (unsigned char *)g_3d4090 + off;
        if (*p != 0) {
            FUN_0020dda0(0x60, y, (char *)p + 0x44);
            FUN_0020de20(9, 400, y, g_3d4090 + off + 0x86);
        }
        off += 200;
        y += 16;
    }
}
