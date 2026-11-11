#include "symbols.h"

extern int FUN_0013db70();
extern int FUN_0013e1d0();
extern int FUN_0013de30();
extern int FUN_0013d2d0();
extern int FUN_0013d360();
extern void FUN_0013faf0();

/* FUN_0013d150 0x13D150, 384 bytes */
int FUN_0013d150(char *o, void *p)
{
    int a = FUN_0013db70(o, p);
    int b = FUN_0013e1d0(o, p);
    if (*(int *)(o + 0x23c) & 0x800) {
        return 0;
    }
    if (!FUN_0013de30(o, p)) {
        return 0;
    }
    if (b < a) {
        return 0;
    }
    if (*(int *)(o + 0x490) & 0x2000) {
        if (*(short *)(o + 0x20c) == 0) {
            *(int *)(o + 0x23c) &= ~0x20;
            return 0;
        }
    }
    switch (*(short *)(o + 0x240)) {
    case 0:
        *(int *)(o + 0x23c) |= 0x200;
        FUN_0013faf0(2, o);
        *(int *)(o + 0x238) &= ~0x40;
        break;
    case 1:
        if (!FUN_0013d2d0(o, p)) {
            return 0;
        }
        break;
    case 2:
    case 3:
        if (!FUN_0013d360(o, p, *(short *)(o + 0x240) - 2)) {
            return 0;
        }
        break;
    case 4:
    case 5:
        if (!FUN_0013d360(o, p, *(short *)(o + 0x240) + 5)) {
            return 0;
        }
        break;
    }
    return 1;
}
