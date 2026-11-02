#include "symbols.h"

extern char FUN_0019c100(void);
extern void FUN_00176370(int);

/* FUN_001764f0 0x1764F0, 80 bytes */
void FUN_001764f0(int a)
{
    if (FUN_0019c100() == 1) {
        scene_change(FUN_00176370, a);
    }
}
