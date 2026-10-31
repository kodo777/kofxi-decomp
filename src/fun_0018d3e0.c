#include "symbols.h"

extern unsigned char g_9bdb10;
extern struct { int v; char pad[0x244]; } g_9bdb94[]; /* 0x9BDB94 = g_sides[].i44, stride 0x248 */

void side_addI44(int side, int n)
{
    if ((g_9bdb10 & 3) != 3) {
        g_9bdb94[side].v += n;
    }
}
