#include "symbols.h"

extern int side_getPointActor(int p);
extern void com_applyGuardInput(int a, char *o);

/* com_holdGuard 0x13D0C0, 144 bytes */
/* desc: Keeps applying the guard input in the mode matching the current guard state while an opponent exists. */
void com_holdGuard(char *o)
{
    if (side_getPointActor(*(int *)(o + 0xdc)) != 0) {
        if (*(int *)(o + 0x23c) & 0x80) {
            com_applyGuardInput(2, o);
        } else if (*(unsigned char *)(o + 0x21c) == 0xb) {
            com_applyGuardInput(1, o);
        } else {
            com_applyGuardInput(0, o);
        }
        *(int *)(o + 0x238) &= ~0x40;
    }
}
