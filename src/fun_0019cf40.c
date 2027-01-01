#include "symbols.h"

extern void array_setS16(short *arr, int idx, short val);
extern void actor_getMoveCancelClass(unsigned short a, unsigned char b, unsigned short c, unsigned short d, int e);

/* actor_setVisibleCutTimersOnCancel 0x19cf40, 176 bytes */
/* desc: Per-frame flag handler 23: keeps byte 0xF7 at 1 with flag 0x40 at 0x498, sets element 0 of the array at 0x28C to 23,
 * clears bit 0x80000 at 0x49C, and takes 50 frames off the timers of flag entries 23, 24 and 27 while bit 0x80000000 at 0x498 (set
 * by actor_applyCmdStartEffects for cancel class 4) is on. */
void actor_setVisibleCutTimersOnCancel(char *p)
{
    *(unsigned int *)(p + 0x49c) &= 0xFFF7FFFF;
    *(unsigned char *)(p + 0xf7) = 1;
    *(unsigned int *)(p + 0x498) |= 0x40;
    array_setS16((short *)(p + 652), 0, 23);
    actor_getMoveCancelClass(*(unsigned short *)(p + 0xea), *(unsigned char *)(p + 0xf7),
                 *(unsigned short *)(p + 0xee), *(unsigned short *)(p + 0xec),
                 *(int *)(p + 0xf8));
    if (*(unsigned int *)(p + 0x498) & 0x80000000) {
        *(short *)(p + 0x1bc) -= 50;
        *(short *)(p + 0x1c4) -= 50;
        *(short *)(p + 0x1dc) -= 50;
    }
}
