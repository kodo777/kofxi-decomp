#include "symbols.h"

extern unsigned short *actor_getCharSubScriptTable();

/* actor_setAnimSubScript 0x1899C0, 144 bytes */
/* desc: Points actor+0x200 at the per-character sub-script entry for the given index and loads its first byte as the count. */
void actor_setAnimSubScript(Actor *p, int arg1)
{
    unsigned short *t = actor_getCharSubScriptTable(p->id, p->charId, p->animScriptSet);
    unsigned int idx;
    p->subScriptPtr = 0;
    p->subScriptValue = 0;
    if (t != 0) {
        idx = arg1 & 0xffff;
        if ((int)idx < (int)*t) {
            unsigned char *e = (unsigned char *)t + t[idx + 1];
            p->subScriptPtr = e;
            p->subScriptValue = *e;
        }
    } else {
        p->subScriptPtr = 0;
        p->subScriptValue = 0;
    }
    p->flags498 |= 0x80;
}
