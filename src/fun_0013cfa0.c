#include "symbols.h"
#include "actor.h"

extern int com_canShiftToPartner(void *o, int a);
extern void com_startComboOp(int a, void *o);

/* com_doShiftChange 0x13CFA0, 288 bytes */
/* desc: Issues the switch-member input for the chosen partner when that slot is available. */
void com_doShiftChange(Actor *o)
{
    int r;
    int i;
    int n;

    r = 0;
    i = (o->id & 0xc) >> 2;
    for (n = 0; n < g_sides[i].b05; n++) {
        if (*((unsigned char *)o + 0x25d) == (&g_sides[i].b28)[n]) {
            r = n;
            break;
        }
    }
    switch (r) {
    case 0:
        return;
    case 1:
        if (com_canShiftToPartner(o, 0)) {
            o->comOpFirstStep = 1;
            com_startComboOp(9, o);
        }
        return;
    case 2:
        if (com_canShiftToPartner(o, 1)) {
            o->comOpFirstStep = 1;
            com_startComboOp(10, o);
        }
        return;
    }
}
