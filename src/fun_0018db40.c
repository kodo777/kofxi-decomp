#include "symbols.h"


/* desc: Returns the indexed sub-script table from the character resource, chosen by the class flags. */
unsigned short *actor_getCharSubScriptTable(unsigned int flags, unsigned short idx, unsigned char sub) {
    unsigned char k = g_charSlot[idx];
    unsigned short *p;
    unsigned int v;
    if (flags & 0x8300) {
        p = (unsigned short *)g_charRes[k].f60;
    }
    if (flags & 0x600C00) {
        p = (unsigned short *)g_charRes[k].f64;
    }
    if (flags & 0x1803000) {
        return 0;
    } else if (p) {
        v = p[sub];
        if (v == 0xffff) {
            v = p[0];
        }
        return (unsigned short *)((char *)p + (v & 0xffff));
    } else {
        return 0;
    }
}
