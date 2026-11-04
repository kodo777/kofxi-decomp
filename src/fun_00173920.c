#include "symbols.h"

extern int FUN_001737a0(int a);
extern void FUN_001a0560(void);

void FUN_00173920(int *p)
{
    if (p != 0) {
        if ((unsigned)g_9b6dc0 < 128) {
            if (FUN_001737a0(p[55]) != 0) {
                FUN_001a0560();
            }
            g_9b6bc0[g_9b6dc0++] = (int)p;
        } else {
            FUN_001a0560();
        }
    } else {
        FUN_001a0560();
    }
}
