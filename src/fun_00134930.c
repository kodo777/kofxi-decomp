#include "symbols.h"

extern char g_4158b8;
extern void FUN_00134960(int);
extern void FUN_00139440(int);

/* FUN_00134930 0x134930, 64 bytes */
void FUN_00134930(int a)
{
    if (g_4158b8) {
        scene_change(FUN_00134960, a);
    }
}

void FUN_00134960(int a)
{
    scene_change(FUN_00139440, a);
}
