#include "symbols.h"

typedef struct { int a; char b; } S323b40;
extern S323b40 *director_getCtrlSlot(void);

/* director_isCtrlDone 0x323B40, 48 bytes */
/* desc: Returns true when a control slot is empty or its task has reported finished. */
int director_isCtrlDone(void)
{
    S323b40 *p = director_getCtrlSlot();
    return p->a ? p->b != 0 : 1;
}
