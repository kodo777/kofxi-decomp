#include "symbols.h"

extern void side_resetByMode(void);
extern void scene_titleReturnRelease(int);

void scene_titleReturnResetSides(int p)
{
    side_resetByMode();
    scene_change(scene_titleReturnRelease, p);
}
