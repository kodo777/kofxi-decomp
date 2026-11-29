#include "symbols.h"

typedef struct { char pad0[0x124]; char f124[0x150]; unsigned char f274; char pad275[0x47]; unsigned char f2BC; } S32ac30;

extern void obj_animRequest(unsigned short a, void *p);

/* desc: Script opcode that requests an animation and marks that one was set. */
int obj_scriptOpSetAnim(unsigned short *a, S32ac30 *p)
{
    if (p->f274 & 2) {
        obj_animRequest(*a, p->f124);
    }
    p->f2BC = 1;
    return 1;
}
