#include "symbols.h"

extern void side_resetByMode(void);
extern void FUN_00163c10(int);

void FUN_00163bd0(int p)
{
    side_resetByMode();
    scene_change(FUN_00163c10, p);
}
