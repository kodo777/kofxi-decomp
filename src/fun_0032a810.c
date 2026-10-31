#include "symbols.h"

/* FUN_0032a810 0x32A810, 64 bytes */
char *FUN_0032a810(int idx)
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
