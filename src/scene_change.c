#include "symbols.h"

/* scene_change 0x155DA0, 32 bytes */
void scene_change(SceneFn fn, int p)
{
    if (p != 0) {
        ((SceneFn *)p)[2] = fn;
    }
}
