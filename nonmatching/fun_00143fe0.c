/* NON-MATCHING best attempt: interrupted run, never verified */
#include "symbols.h"

typedef struct { short x; short y; char pad[0x88]; unsigned char flags; } FA;
extern FA *FUN_00142270(void *);

/* FUN_00143fe0 0x143FE0, 400 bytes */
int FUN_00143fe0(unsigned short *arg0, char *arg1)
{
    short s1; short s0; FA *a;
    s1 = arg0[0] * *(float *)(arg1 + 0x90);
    s0 = arg0[1] * *(float *)(arg1 + 0x94);
    a = FUN_00142270(arg1);
    if (a->flags & 2) {
        *(short *)arg1 = a->x + (*(int *)(arg1 + 0x3f0) + s1);
    } else {
        *(short *)arg1 = a->x - (*(int *)(arg1 + 0x3f0) + s1);
    }
    *(int *)(arg1 + 0x48) = 0;
    if (a->flags & 1) {
        *(short *)(arg1 + 2) = a->y + (*(int *)(arg1 + 0x3f4) + s0);
    } else {
        *(short *)(arg1 + 2) = a->y - (*(int *)(arg1 + 0x3f4) + s0);
    }
    *(int *)(arg1 + 0x4c) = 0;
    *(short *)(arg1 + 0x3c) = *(short *)arg1;
    *(short *)(arg1 + 0x3e) = *(short *)(arg1 + 2);
    arg1[0x438] |= 0x80;
    return 2;
}
