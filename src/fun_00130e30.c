#include "symbols.h"

extern void side_setReady(void);
extern void FUN_00130e70(int);

/* FUN_00130e30 0x130E30, 64 bytes */
void FUN_00130e30(int a)
{
    side_setReady();
    scene_change(FUN_00130e70, a);
}
