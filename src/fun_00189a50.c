#include "symbols.h"


/* desc: Advances the animation sub-script pointer set by actor_setAnimSubScript and loads the next byte. */
void actor_stepAnimSubScript(Actor *p) {
    unsigned char *c;
    if ((p->animFrameBits & 8) && (p->flags270 & 0x20)) {
        c = (unsigned char *)p->subScriptPtr;
        if (c != 0) {
            p->subScriptPtr = (int)(c + 1);
            p->subScriptValue = c[1];
        } else {
            p->subScriptValue = 0;
        }
        p->flags498 |= 0x80;
    }
}
