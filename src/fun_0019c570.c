#include "symbols.h"

extern void array_setS16(short *arr, int idx, short val);

/* actor_setVisible28CTo23Flag4000000 0x19C570, 96 bytes */
/* desc: Sets byte 0xF7 to 1 and flag 0x40 at 0x498, sets element 0 of the halfword array at 0x28C to 23 and ORs 0x04000000 into
 * the word at 0x49C. */
void actor_setVisible28CTo23Flag4000000(char *a0)
{
    *(unsigned char *)(a0 + 0xF7) = 1;
    *(int *)(a0 + 0x498) |= 0x40;
    array_setS16((short *)(a0 + 652), 0, 23);
    *(int *)(a0 + 0x49C) |= 0x4000000;
}
