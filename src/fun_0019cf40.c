#include "symbols.h"

extern void array_setS16(short *arr, int idx, short val);
extern void actor_getMoveCancelClass(unsigned short a, unsigned char b, unsigned short c, unsigned short d, int e);

/* FUN_0019cf40 0x19cf40, 176 bytes */
void FUN_0019cf40(char *p)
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
