#include "symbols.h"

extern void FUN_00175ee0(void);
extern unsigned short FUN_00171b30(int a, int b);
extern void scene_GamePlay(int p);

/* FUN_0013afc0 0x13AFC0, 80 bytes */
void FUN_0013afc0(int p)
{
    FUN_00175ee0();
    if (FUN_00171b30(0, 2) & 0x100) {
        scene_change(scene_GamePlay, p);
    }
}
