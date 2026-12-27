#include "symbols.h"
#include "port.h"


/* actor_getCharMoveTable 0x18D890, 208 bytes */
/* desc: Returns the character's table at +0x28, +0x30 or +0x38 according to the class flags. */
int actor_getCharMoveTable(unsigned short idx, unsigned int flags)
{
    int r;
    unsigned char i = g_charSlot[idx];
    if (flags & 0x8300) {
        r = g_charRes[i].f28;
    } else if (flags & 0x600C00) {
        r = g_charRes[i].f30;
    } else if (flags & 0x1803000) {
        r = g_charRes[i].f38;
    } else {
        /* none of the three class masks: the PS2 returns the v0 its only caller left at 0x141EA0 (FUN_00141cf0: the
           sub-script id or the anim script pointer), which that caller then reads as a move table. The path cannot run on
           good data: actor_getAnimScript, called on the same object just before with the same masks, has already read
           through an undefined pointer for such flags. Never taken on the Practice and attract routes (248 calls,
           2026-12-27). */
        PORT_DEAD("actor_getCharMoveTable: flags with no class bit");
    }
    return r;
}
