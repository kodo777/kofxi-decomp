#include "symbols.h"

extern void FUN_001a0c00(void);
extern void FUN_00163c10(int);

void FUN_00163bd0(int p)
{
    FUN_001a0c00();
    scene_change(FUN_00163c10, p);
}
