#include "symbols.h"

extern unsigned char g_1dcf060;
extern short g_1dcf068;
void FUN_00328f10(int a);

/* fun_00328eb0 0x328EB0, 96 bytes */
void FUN_00328eb0(int a)
{
    if (g_1dcf060 != 0) {
        side_setReady();
        scene_change(FUN_00328f10, a);
    }
    g_1dcf068 = g_1dcf068 + 1;
}
