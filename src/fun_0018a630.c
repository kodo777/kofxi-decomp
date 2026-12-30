#include "symbols.h"
#include "scene.h"

extern int side_countRemainingMembers(int);

/* side_getShiftMember 0x18A630, 368 bytes */
/* desc: Returns the member slot (b29 or b2a, chosen by the second argument) that a side can shift to, or 0xFF if shifting is
 * unavailable. */
/* permclean: removed new_var (0xFF), the two volatile pads and the 8 * (73 * x) spelling of the stride; new_var2 is now member;
 * kept: off and member with the raw g_sides[0] addressing (plain g_sides[i] indexing moves the registers, 98.8%; without member
 * 98.5%), one member shared by both cases (one per case: 98.8%) and its unsigned char * cast (without it 0x2a/0x29 fold into the
 * lbu offset, 99.8%) */
int side_getShiftMember(int a0, int a1)
{
    unsigned char *member; /* the side's member order byte (b2a or b29); one variable for both cases keeps the registers */

    if (g_settings.playStyle != 0)
        return 0xFF;
    if (g_gameMode == 8 && g_9e95c0 == 9)
        return 0xFF;
    if (side_countRemainingMembers(a0) < 2)
        return 0xFF;
    switch ((unsigned char)a1) {
    case 1: {
        int off = (a0 & 0xFF) * sizeof(Side);
        member = (unsigned char *)&g_sides[0].b2a + off; /* the cast keeps 0x2a in the address */
        if (!(*(unsigned char *)(((int **)((char *)g_sides[0].memberPtr + off))[*member][4] + 0x4f0) & 0x80))
            return 1;
    }
        /* fall through */
    case 0: {
        int off = (a0 & 0xFF) * sizeof(Side);
        member = (unsigned char *)&g_sides[0].b29 + off; /* same */
        if (!(*(unsigned char *)(((int **)((char *)g_sides[0].memberPtr + off))[*member][4] + 0x4f0) & 0x80))
            return 0;
        break;
    }
    }
    return 0xFF;
}
