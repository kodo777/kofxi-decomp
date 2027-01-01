#include "symbols.h"
#include "challenge.h"
extern unsigned char pad_getHorizontalDirIndex(unsigned short a);
extern int actor_checkCommandList(void *o, int a, int b, int c);
extern int g_362cd0[];
extern int g_362d10[];
extern char s_362040[];
extern char s_361f50[];

/* actor_checkCommandsState380000 0x1696E0, 368 bytes */
/* desc: Command check for state bits 0x380000, skipped on bit 0x80000, which needs input bits 1 and 8 together for the directional
 * list. */
unsigned short actor_checkCommandsState380000(char *o)
{
    unsigned char idx;
    unsigned short s0;

    if (*(unsigned int *)(o + 0x48c) & 0x80000) {
        return 0xffff;
    }
    s0 = pad_getSlotButtonsAndDir(actor_getPadSlot(*(int *)(o + 0xdc)));

    if (g_gameMode == 7) {
        if (((*(unsigned int *)(o + 0xdc) & 0xc) >> 2) == g_9e9720) {
            if ((*(volatile unsigned char *)&g_challenge.b0b) != 0) {
                s0 = 0;
            }
            if ((*(volatile unsigned int *)&g_challenge.flags) & 0x40000000) {
                if (s0 & 1) {
                    s0 &= 0xfffe;
                }
            }
        }
    }
    idx = pad_getHorizontalDirIndex(s0);
    if ((s0 & 9) == 9) {
        return actor_checkCommandList(o, g_362cd0[idx], g_362d10[idx], 0);
    } else if (s0 & 2) {
        return actor_checkCommandList(o, (int)s_362040, 5, 0);
    } else {
        return actor_checkCommandList(o, (int)s_361f50, 10, 0);
    }
}
