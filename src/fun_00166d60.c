#include "symbols.h"

/* actor_checkCmdMashOrCharge 0x166D60, 192 bytes */
/* desc: Command check for a button-mash rate or a hold (charge) time in the entry. */
int actor_checkCmdMashOrCharge(char *a, char *b)
{
    int r = actor_getPadSlot(*(int *)(a + 0xdc));
    int c = *(unsigned char *)(b + 0x24);
    int ret = 1;
    if (c != 0) {
        if (*(unsigned short *)(b + 0xe) & 2) {
            ret = pad_checkSlotMash(r, *(unsigned short *)(b + 8), c & 0xff, 1);
        } else {
            ret = pad_checkSlotMash(r, *(unsigned short *)(b + 8), c & 0xff, 0);
        }
        return ret;
    } else {
        unsigned short d = *(unsigned short *)(b + 0x12);
        if (d != 0) {
            if (*(unsigned short *)(b + 0xe) & 2) {
                return pad_checkSlotHoldTimes(r, *(unsigned short *)(b + 8), d, 1);
            } else {
                return pad_checkSlotHoldTimes(r, *(unsigned short *)(b + 8), d, 0);
            }
        }
    }
    return 1;
}
