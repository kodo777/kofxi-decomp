#include "symbols.h"

extern unsigned char g_1dcf360;

/* FUN_00139560 0x139560, 80 bytes */
void FUN_00139560(int a)
{
    if (g_415d28 == 0 && g_1dcf360 == 0xFF) {
        scene_change(FUN_001395b0, a);
    }
}
