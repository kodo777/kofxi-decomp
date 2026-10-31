#include "symbols.h"

extern unsigned short g_charTbl[];

/* input_updateEdges 0x344040, 144 bytes */
void input_updateEdges(unsigned short in, int idx)
{
    unsigned short *c = g_charTbl + idx * 279;
    c[1] = c[2];
    c[2] = in;
    c[3] = c[2] & (c[1] ^ c[2]);
    c[4] = c[1] & (c[1] ^ c[2]);
    if ((c[3] | c[4]) != 0) {
        c[0x110] = 0x10;
        c[0x111] = 0;
    }
    if (c[0x111] == 0)
        c[5] = c[2];
    else
        c[5] = 0;
}
