#include "symbols.h"
extern int pad_getSlotBufferedInput(int a, int b, int c);
extern int pad_matchInputMask(int a, unsigned short b, unsigned short c, unsigned short d);

/* actor_checkCmdButtons 0x166C40, 288 bytes */
/* desc: Command check that matches the actor's button input, in the entry's press or release mode, against the entry's button
 * mask. */
int actor_checkCmdButtons(int obj, unsigned short *b)
{
    int v;
    int h = actor_getPadSlot(*(int *)(obj + 0xDC));
    unsigned char *p = (unsigned char *)b;

    if ((b[0xE] & 0x100) && p[0x28] != 0)
        return 0;
    switch (b[6]) {
    case 0:
        v = (unsigned short)((unsigned short)pad_getSlotBufferedInput(h, 2, p[0x28]) & 0x3F00);
        break;
    case 1:
        v = (unsigned short)((unsigned short)pad_getSlotBufferedInput(h, 3, p[0x28]) & 0x3F00);
        break;
    case 2:
        v = (unsigned short)((unsigned short)pad_getSlotBufferedInput(h, 1, p[0x28]) & 0x3F00);
        break;
    case 3:
        v = (unsigned short)(~(unsigned short)pad_getSlotBufferedInput(h, 1, p[0x28]) & 0x3F00);
        break;
    }
    return pad_matchInputMask(v, b[4], b[3], b[7] & 2);
}
