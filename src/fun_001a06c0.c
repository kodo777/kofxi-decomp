#include "symbols.h"

extern void FUN_0019f730(void);
extern void FUN_00154800(void);
extern void FUN_0019d740(int);

/* FUN_001a06c0 0x1A06C0, 64 bytes */
void FUN_001a06c0(int a)
{
    FUN_0019f730();
    FUN_00154800();
    scene_change(FUN_0019d740, a);
}
