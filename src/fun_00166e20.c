#include "symbols.h"
extern int FUN_00167020(int a, int b, int c);

/* actor_checkCmdDirection 0x166E20, 144 bytes */
/* desc: Command check for the entry's required direction, either held now or found in the input history. */
int actor_checkCmdDirection(int a, unsigned short *b)
{
    int r;
    int f = 0;
    r = actor_getPadSlot(*(int *)(a + 0xdc));
    if (b[2] < 35) {
        if (b[7] & 0x100) {
            f = 1;
        }
        if (pad_checkSlotDirCode(r, *(unsigned char *)((char *)b + 10), f) != 0) {
            return 1;
        }
        return 0;
    }
    return FUN_00167020(r, (b[2] - 35) & 0xff, *(unsigned char *)((char *)b + 10));
}
