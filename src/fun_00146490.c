#include "symbols.h"

extern int *side_getOpponentPointTask(int a);
extern void bullet_transferToSide(int a, int b, int c);

/* fun_00146490 0x146490, 112 bytes */
/* desc: Script command that gives the object the opponent's side bits, transferring it to that side if it is a side object. */
int bullet_cmdSwitchToOpponentSide(int unused, char *p)
{
    int *q = (int *)side_getOpponentPointTask(*(int *)(p + 0xdc))[4];
    int f = *(int *)(p + 0xdc);
    if (f & 0x600c00) {
        bullet_transferToSide(f, *(unsigned char *)(p + 0x5e4), *(int *)((char *)q + 0xdc));
    } else {
        *(int *)(p + 0xdc) = (f & ~0xc) | (*(int *)((char *)q + 0xdc) & 0xc);
    }
    return 0;
}
