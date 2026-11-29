#include "symbols.h"
extern void FUN_001a0560(void);

void FUN_00173920(Actor *p)
{
    if (((int *)p) != 0) {
        if ((unsigned)g_9b6dc0 < 128) {
            if (FUN_001737a0(p->id) != 0) {
                FUN_001a0560();
            }
            g_9b6bc0[g_9b6dc0++] = (int)((int *)p);
        } else {
            FUN_001a0560();
        }
    } else {
        FUN_001a0560();
    }
}
