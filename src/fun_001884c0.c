#include "symbols.h"
#include "challenge.h"

extern unsigned short actor_checkRunStopCommands(void *a0);
extern unsigned short pad_getSlotInput(int a, int b);
extern int actor_getMoveCancelCondition(void *a, int b, int c);

/* actor_checkRunStop 0x1884c0, 448 bytes */
/* desc: State check that tries a command list, then returns move 31 once the held run direction is released. */
short actor_checkRunStop(void *arg0)
{
    unsigned short r;
    unsigned short s1;
    int s0 = 0;
    char *p = (char *)arg0;

    if (!(*(unsigned int *)(p + 0x49c) & 0x08000100)) {
        r = actor_checkRunStopCommands(arg0);
        if (r != 0xffff) {
            return r;
        }
    }
    if (g_gameMode == 7 && (*(volatile unsigned char *)&g_challenge.b0b)) {
        s1 = 0;
    } else if (*(unsigned int *)(p + 0x49c) & 0x08000100) {
        s1 = 0;
    } else {
        s1 = pad_getSlotInput(actor_getPadSlot(*(int *)(p + 0xdc)), 1);
    }
    if (actor_isRunStopBlocked(arg0)) {
        return -1;
    }
    if (*(unsigned int *)(p + 0x48c) & 0x100000) {
        if (*(short *)(p + 0x4fc) >= 0) {
            *(short *)(p + 0x4fc) -= 1;
        }
        if (*(short *)(p + 0x4fc) < 0) {
            if (!(pad_getSlotInput(actor_getPadSlot(*(int *)(p + 0xdc)), 4) & 1)) {
                s0 = 2;
            }
            if ((*(unsigned char *)(p + 0x8c) ^ s0) & 2) {
                if (!(s1 & 4) && actor_getMoveCancelCondition(arg0, 31, 0)) {
                    return 31;
                }
            } else {
                if (!(s1 & 8) && actor_getMoveCancelCondition(arg0, 31, 0)) {
                    return 31;
                }
            }
        }
    }
    return -1;
}
