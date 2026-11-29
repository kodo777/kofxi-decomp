#include "symbols.h"

/* obj_scriptGetData 0x32A810, 64 bytes */
/* desc: Returns the data pointer of a script by index from the script offset table. */
char *obj_scriptGetData(int idx)
{
    unsigned short n = *g_92ef78;
    unsigned short *tbl = g_92ef78 + 1;
    char *data = (char *)(tbl + n);
    char *r = data + 2;
    if (n >= idx) {
        r = data + tbl[idx];
    }
    return r;
}
