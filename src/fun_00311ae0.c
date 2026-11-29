#include "symbols.h"

void FUN_001017f0(void *, void *);
void FUN_00101150(int, int);

/* pause_uploadCommandListFont 0x311AE0, 288 bytes */
/* desc: Uploads the command list palette and eight font texture pages to video memory. */
void pause_uploadCommandListFont(void)
{
    char spA0[96];
    char sp40[96];
    int i;
    int h;

    FUN_001014c8(sp40, 0x3880, 1, 0, 0, 0, 8, 2);
    FUN_0010cee0(0);
    FUN_001017f0(sp40, g_1d50980);
    FUN_00101150(0, 0);
    for (i = 0; i < 8; i++) {
        h = (i << 16) / 2;
        FUN_001014c8(spA0, h / 4 / 64 + 0x3480, 4, 0x14, 0, 0, 256, 256);
        FUN_0010cee0(0);
        FUN_001017f0(spA0, (char *)g_1d50988 + h);
        FUN_00101150(0, 0);
    }
}
