#include "symbols.h"

extern unsigned short *actor_getCharSubScriptTable();

/* actor_setAnimSubScript 0x1899C0, 144 bytes */
/* desc: Points actor+0x200 at the per-character sub-script entry for the given index and loads its first byte as the count. */
void actor_setAnimSubScript(void *arg0, int arg1)
{
    char *p = (char *)arg0;
    unsigned short *t = actor_getCharSubScriptTable(*(int *)(p + 0xdc), *(unsigned short *)(p + 0xea), *(unsigned char *)(p + 0xf7));
    unsigned int idx;
    *(int *)(p + 0x200) = 0;
    *(unsigned char *)(p + 0x204) = 0;
    if (t != 0) {
        idx = arg1 & 0xffff;
        if ((int)idx < (int)*t) {
            unsigned char *e = (unsigned char *)t + t[idx + 1];
            *(unsigned char **)(p + 0x200) = e;
            *(unsigned char *)(p + 0x204) = *e;
        }
    } else {
        *(int *)(p + 0x200) = 0;
        *(unsigned char *)(p + 0x204) = 0;
    }
    *(unsigned int *)(p + 0x498) |= 0x80;
}
