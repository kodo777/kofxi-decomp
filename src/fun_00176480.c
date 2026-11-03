#include "symbols.h"

extern int FUN_00176da0(int);
extern void FUN_0019b970(void);
extern void FUN_00176370(int);
extern void FUN_001764f0(int);

/* FUN_00176480 0x176480, 112 bytes */
void FUN_00176480(int a)
{
    int id = *(volatile unsigned char *)(*(int *)(a + 16) + 188);
    if (FUN_00176da0((short)id) != 0) {
        FUN_0019b970();
        scene_change(FUN_001764f0, a);
        return;
    }
    scene_change(FUN_00176370, a);
}
