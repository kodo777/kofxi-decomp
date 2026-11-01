#include "symbols.h"

extern void scene_Id06(int p);

/* FUN_00175e70 0x175E70, 64 bytes */
void FUN_00175e70(void)
{
    if (g_sceneId != 6) {
        FUN_00156380((int)scene_Id06);
    }
}
