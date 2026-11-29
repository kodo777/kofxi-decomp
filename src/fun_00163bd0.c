#include "symbols.h"

extern void side_resetByMode(void);
extern void scene_ReturnToTitleExit(int);

/* desc: follow-up state of scene_ReturnToTitle: resets sides then changes to the release step */
void scene_ReturnToTitleResetSides(int p)
{
    side_resetByMode();
    scene_change(scene_ReturnToTitleExit, p);
}
