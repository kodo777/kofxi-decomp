#include "symbols.h"

/* FUN_00193a30 0x193A30, 80 bytes */
void FUN_00193a30(int p)
{
    if (g_9bcf20 != 0) {
        side_setReady();
        scene_change(FUN_00193a80, p);
    }
}
