#include "symbols.h"

/* side_getMemberField10 0x18A0A0, 64 bytes */
int side_getMemberField10(int side, int member)
{
    int *p = g_sides[side].memberPtr[member];
    return p != 0 ? p[4] : 0;
}
