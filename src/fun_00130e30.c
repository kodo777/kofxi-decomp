#include "symbols.h"

extern void FUN_001a0cc0(void);
extern void FUN_00130e70(int);

/* FUN_00130e30 0x130E30, 64 bytes */
void FUN_00130e30(int a)
{
    FUN_001a0cc0();
    scene_change(FUN_00130e70, a);
}
