#include "symbols.h"
#include "challenge.h"
extern unsigned char pad_getHorizontalDirIndex(unsigned short a);
extern int actor_checkCommandList(void *o, int a, int b, int c);
extern int g_362cf4[];
extern int g_362d34[];
extern char s_362040[];
extern char s_361f50[];

/* actor_checkCommandsState4 0x169590, 336 bytes */
/* desc: Command check for state bit 4, using its own directional command list tables. */
unsigned short actor_checkCommandsState4(char *o)
{
    unsigned char idx;
    unsigned short s0;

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
    if (s0 & 1) {
        return actor_checkCommandList(o, g_362cf4[idx], g_362d34[idx], 0);
    } else if (s0 & 2) {
        return actor_checkCommandList(o, (int)s_362040, 5, 0);
    } else {
        return actor_checkCommandList(o, (int)s_361f50, 10, 0);
    }
}
