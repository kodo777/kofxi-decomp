#include "symbols.h"
#include "challenge.h"
extern unsigned char pad_getHorizontalDirIndex(int a);
extern int actor_checkCommandList(char *a, int b, int c, int d);

extern int g_362cd0[];
extern int g_362d10[];
extern char s_362040[];
extern char s_361f50[];

/* actor_checkCommandsState10 0x1692F0, 336 bytes */
/* desc: Command check for state bit 0x10 that picks the list from held input, with the challenge-mode input overrides. */
unsigned short actor_checkCommandsState10(char *a)
{
    unsigned int f;
    unsigned int g;
    unsigned int i;
    f = pad_getSlotButtonsAndDir(actor_getPadSlot(*(int *)(a + 0xDC))) & 0xFFFF;
    if (g_gameMode == 7 && ((*(unsigned int *)(a + 0xDC) & 0xC) >> 2) == g_9e9720) {
        if ((*(volatile unsigned char *)&g_challenge.b0b) != 0) {
            f = 0;
        }
        if (((*(volatile unsigned int *)&g_challenge.flags) & 0x40000000) && ((unsigned short)f & 1)) {
            f = (unsigned short)(f & 0xFFFE);
        }
    }
    i = pad_getHorizontalDirIndex(f) & 0xFF;
    g = f & 0xFFFF;
    if (g & 1) {
        return actor_checkCommandList(a, g_362cd0[i & 0xFF], g_362d10[i & 0xFF], 0);
    } else if (g & 2) {
        return actor_checkCommandList(a, (int)s_362040, 5, 0);
    } else {
        return actor_checkCommandList(a, (int)s_361f50, 10, 0);
    }
}
