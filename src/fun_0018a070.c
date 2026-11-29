#include "symbols.h"

extern int side_getOpponentIndex(void);
extern int *side_getPointTaskByIndex(int);

/* side_getOpponentActor 0x18A070, 48 bytes */
/* desc: Returns the current actor of the opposing side. */
int side_getOpponentActor(void)
{
    int *p = side_getPointTaskByIndex(side_getOpponentIndex() & 0xFF);
    if (p == 0) {
        return 0;
    }
    return p[4];
}
