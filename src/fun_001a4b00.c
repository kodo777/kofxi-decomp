#include "symbols.h"

/* FUN_001a4b00 0x1A4B00, 128 bytes */
void FUN_001a4b00(void)
{
    int *p;

    FUN_001272d8(g_9eb900, 0, 8000);
    FUN_001272d8(g_9eb8a0, 0, 80);
    p = pool_allocSlot9eb900();
    g_9eb8f0 = p;
    p[0] = 0;
    p[1] = 0;
    p[2] = (int)g_9ed840;
    p[3] = 1;
    p[4] = 0x01200000;
    FUN_001a5870(1, g_9ed840);
}
