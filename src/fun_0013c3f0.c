#include "symbols.h"

extern int side_getPointActor(int);
extern void com_updateRangeZone(void *);
extern void com_applyGuardInput(int, void *);

/* fun_0013c3f0 0x13C3F0, 128 bytes */
/* desc: When an opponent exists, updates the range zone and applies the guard input, used by the practice dummy. */
void com_forceGuard(int *p)
{
    if (side_getPointActor(p[55]) != 0) {
        g_415cb8 = 0;
        g_415cb0 = 0;
        com_updateRangeZone(p);
        if (g_gameMode == 8) {
            com_applyGuardInput(0, p);
        } else {
            com_applyGuardInput(2, p);
        }
    }
}
