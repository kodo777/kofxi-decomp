#include "symbols.h"

/* side_swapMemberOrder 0x185EB0, 96 bytes: swaps two member order bytes of a side and the members' back-indices */
/* desc: Swaps two entries of a side's member order and updates each member's position index. */
void side_swapMemberOrder(int side, int a, int b) {
    int off = side * 0x248;
    unsigned char *ord = (unsigned char *)((char *)&g_sides[0].b28 + off);
    unsigned char x = ord[a];
    unsigned char y = ord[b];
    unsigned char *slot = (unsigned char *)((char *)&g_sides[0].member[0].m10 + off);
    ord[a] = y;
    ord[b] = x;
    slot[x << 5] = b;
    slot[y << 5] = a;
}
