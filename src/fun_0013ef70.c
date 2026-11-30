#include "symbols.h"

extern char *side_getPointActor(int p);
extern short actor_getHealth(int p);

/* com_checkHealthCond 0x13EF70, 432 bytes */
/* desc: Script condition comparing own and opponent health against each other or fixed thresholds. */
int com_checkHealthCond(int kind, char *b)
{
    char *o;
    int x;
    int y;

    o = side_getPointActor(*(int *)(b + 220));
    if (o == 0) {
        return 0;
    }
    x = actor_getHealth(*(int *)(b + 220));
    y = actor_getHealth(*(int *)(o + 220));
    switch (kind) {
    case 0:
        if (y < x) {
            *(unsigned short *)(b + 564) |= 8;
            return 0;
        }
        break;
    case 1:
        if (x < y) {
            *(unsigned short *)(b + 564) |= 8;
            return 0;
        }
        break;
    case 2:
        if (x < 84) {
            *(unsigned short *)(b + 564) |= 8;
            return 0;
        }
        break;
    case 3:
        if (x < 56) {
            *(unsigned short *)(b + 564) |= 8;
            return 0;
        }
        break;
    case 4:
        if (x < 28) {
            *(unsigned short *)(b + 564) |= 8;
            return 0;
        }
        break;
    case 5:
        if (x >= 84) {
            *(unsigned short *)(b + 564) |= 8;
            return 0;
        }
        break;
    case 6:
        if (x >= 56) {
            *(unsigned short *)(b + 564) |= 8;
            return 0;
        }
        break;
    case 7:
        if (x >= 28) {
            *(unsigned short *)(b + 564) |= 8;
            return 0;
        }
        break;
    }
    *(unsigned short *)(b + 564) &= ~8;
    return 1;
}
