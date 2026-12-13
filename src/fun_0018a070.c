#include "symbols.h"

extern int side_getOpponentIndex(int a);
extern int *side_getPointTaskByIndex(int);

/* side_getOpponentActor 0x18A070, 48 bytes */
/* desc: Returns the current actor of the opposing side. */
int side_getOpponentActor(int a)
{
    int *p = side_getPointTaskByIndex(side_getOpponentIndex(a) & 0xFF);
    if (p == 0) {
        return 0;
    }
    return p[4];
}
