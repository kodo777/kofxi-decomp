#include "symbols.h"

void FUN_00357ec0(unsigned short a);

/* FUN_00353c40 0x353C40, 160 bytes */
void FUN_00353c40(void)
{
    if (g_9bec78 >= 100) {
        FUN_00357ec0(0x2000);
    }
    if (g_9bec78 >= 150) {
        FUN_00357ec0(0x80);
    }
    if (g_9bec78 >= 200) {
        FUN_00357ec0(0x20);
        FUN_00357ec0(0x40);
        FUN_00357ec0(0x100);
        FUN_00357ec0(0x800);
        FUN_00357ec0(0x1000);
        FUN_00357ec0(0x200);
        FUN_00357ec0(0x400);
    }
}
