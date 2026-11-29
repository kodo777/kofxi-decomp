#include "symbols.h"

extern int side_getPointActor(int p);

/* com_checkSituationFlagCond 0x13EB50, 448 bytes */
/* desc: Script condition that tests the collected situation flags, directly or inverted, and records the result. */
int com_checkSituationFlagCond(int n, char *p)
{
    if (!side_getPointActor(*(int *)(p + 0xdc))) {
        return 0;
    }
    switch (n) {
    case 0:
        if (*(int *)(p + 0x238) & 1) {
            *(unsigned short *)(p + 0x234) &= ~1;
            return 1;
        }
        break;
    case 1:
        if (*(int *)(p + 0x238) & 2) {
            *(unsigned short *)(p + 0x234) &= ~1;
            return 1;
        }
        break;
    case 2:
        if (*(int *)(p + 0x238) & 4) {
            *(unsigned short *)(p + 0x234) &= ~1;
            return 1;
        }
        break;
    case 3:
        if (*(int *)(p + 0x238) & 0x10) {
            *(unsigned short *)(p + 0x234) &= ~1;
            return 1;
        }
        break;
    case 4:
        if (*(int *)(p + 0x238) & 1) {
            *(unsigned short *)(p + 0x234) |= 1;
            return 0;
        }
        break;
    case 5:
        if (*(int *)(p + 0x238) & 2) {
            *(unsigned short *)(p + 0x234) |= 1;
            return 0;
        }
        break;
    case 6:
        if (*(int *)(p + 0x238) & 4) {
            *(unsigned short *)(p + 0x234) |= 1;
            return 0;
        }
        break;
    case 7:
        if (*(int *)(p + 0x238) & 0x10) {
            *(unsigned short *)(p + 0x234) |= 1;
            return 0;
        }
        break;
    }
    if (n < 4) {
        *(unsigned short *)(p + 0x234) |= 1;
        return 0;
    } else {
        *(unsigned short *)(p + 0x234) &= ~1;
        return 0;
    }
}
