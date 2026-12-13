#include "symbols.h"

typedef struct { int a; char b; } S323b40;
extern S323b40 *director_getCtrlSlot(int a, int b);

/* director_isCtrlDone 0x323B40, 48 bytes */
/* desc: Returns true when a control slot is empty or its task has reported finished. */
int director_isCtrlDone(int a, int b)
{
    S323b40 *p = director_getCtrlSlot(a, b);
    return p->a ? p->b != 0 : 1;
}
