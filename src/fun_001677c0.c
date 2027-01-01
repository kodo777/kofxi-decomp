#include "symbols.h"

typedef struct { unsigned short a; char pad[0x18]; unsigned short b; } S1677c0;
extern unsigned short actor_getMoveCancelCondition(int, int, int);

/* actor_checkCmdCancel 0x1677C0, 64 bytes */
/* desc: Command check that looks up the cancel condition for the entry's move, stores it in the entry and fails if there is none. */
int actor_checkCmdCancel(int a0, S1677c0 *p)
{
    p->b = actor_getMoveCancelCondition(a0, p->a, 0);
    return p->b != 0;
}
