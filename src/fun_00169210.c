#include "symbols.h"
extern unsigned char pad_getHorizontalDirIndex(int a);
extern int actor_checkCommandList(char *a, int b, int c, int d);

extern int g_362cd0[];
extern int g_362d10[];
extern char s_362040[];
extern char s_361f50[];

/* actor_checkCommandsState1000 0x169210, 224 bytes */
/* desc: Command check for state bit 0x1000 that picks the command list from the held input and direction. */
unsigned short actor_checkCommandsState1000(char *a)
{
    unsigned int f;
    unsigned int g;
    unsigned int i;
    f = pad_getSlotButtonsAndDir(actor_getPadSlot(*(int *)(a + 0xDC))) & 0xFFFF;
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
