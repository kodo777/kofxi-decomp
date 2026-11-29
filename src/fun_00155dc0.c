#include "symbols.h"

/* scene_gotoNext 0x155DC0, 16 bytes */
/* desc: copies the pending next scene pointer into the current scene pointer */
void scene_gotoNext(int *p)
{
    p[2] = p[3];
}
