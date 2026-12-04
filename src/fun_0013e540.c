#include "symbols.h"

extern int com_getOpponentMoveId(char *p);
extern int actor_isAnimEnd(void *p);
extern char *g_415ca8;

/* com_getReactionScriptId 0x13E540, 160 bytes */
/* desc: Chooses the id used to select a script from the opponent's move, returning 0xFF when none applies. */
unsigned char com_getReactionScriptId(char *a)
{
    int r;
    if (*(unsigned int *)(a + 0x23c) & 0x10) {
        r = ((unsigned char *)g_415ca8)[0x204];
        if (r >= 0x97 && r < 0x99) {
            r = (unsigned char)com_getOpponentMoveId(a);
        }
    } else {
        r = (unsigned char)com_getOpponentMoveId(a);
    }
    if (r == 0xF5 && actor_isAnimEnd(a + 0x268) == 0) {
        r = 0xFF;
    }
    return r;
}
