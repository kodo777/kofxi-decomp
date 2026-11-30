#include "symbols.h"

extern char *com_getCharRangeList(int p, int a, int b, int c);
extern void com_startComboOp(int a, char *o);
extern void com_startCommandOp(int a, char *o);

/* com_startRandomOp 0x140DD0, 368 bytes */
/* desc: Script op setup that picks one of four weighted entries from the character's list at random and starts the matching move,
 * combo, button or command op. */
void com_startRandomOp(int idx, char *o)
{
    char *t;

    if (*(int *)(o + 0x220) != 0) {
        *(int *)(o + 0x238) = 0;
        *(int *)(o + 0x220) = 0;
    }
    if (*(int *)(o + 0x214) != 0) {
        t = com_getCharRangeList(*(int *)(o + 0xdc), *(unsigned short *)(o + 0xea), *(unsigned char *)(o + 0xf7), 2);
        if (t != 0) {
            unsigned char *p;
            int sum, i, r, id;
            p = (unsigned char *)t + idx * 8;
            r = 256.0f * rand_unitFloat();
            sum = 0;
            i = 0;
            for (; i < 4; i++, p += 2) {
                sum += *p;
                if (sum >= r)
                    break;
            }
            id = *(unsigned short *)p >> 8;
            *(int *)(o + 0x238) = 0;
            if (id < 2) {
                com_startMoveOp(id * 5 + 10, o);
            } else if (id < 8) {
                com_startComboOp(id - 2, o);
            } else if (id < 10) {
                com_startComboOp(id + 1, o);
            } else if (id < 20) {
                com_startButtonOp(id - 9, o);
            } else {
                com_startCommandOp(id - 20, o);
            }
            *(unsigned char *)(o + 0x254) = id;
            *(int *)(o + 0x214) = 0;
            *(short *)(o + 0x20c) = 1;
        }
    } else {
        unsigned char c = *(unsigned char *)(o + 0x254);
        if (c >= 20)
            com_startCommandOp(c - 20, o);
    }
}
