#include "symbols.h"

extern char *g_415ca8;
extern short FUN_0013e4f0(void);
extern void FUN_0013c980(void *a, void *b);
extern int FUN_0013d150(void *a, void *b);

/* FUN_0013c2a0 0x13C2A0, 336 bytes */
int FUN_0013c2a0(char *a, char *b)
{
    unsigned char t;
    *(short *)(a + 0x246) -= 1;
    t = *(unsigned char *)(b + 0x204);
    if ((t >= 0x78 && t <= 0x7F) || (t >= 0x8C && t <= 0x98) || (t >= 0xD8 && t <= 0xDD) || t == 0xBF) {
        *(int *)(a + 0x23C) |= 0x800;
    } else {
        *(int *)(a + 0x23C) &= ~0x800;
    }
    g_415ca8 = b;
    if (!(*(int *)(a + 0x23C) & 0x20)) {
        if (*(short *)(a + 0x246) <= 0) {
            *(int *)(a + 0x23C) &= ~0x10;
        }
        if (!(*(int *)(a + 0x23C) & 0x10)) {
            *(int *)(a + 0x23C) |= 0x10;
            *(short *)(a + 0x246) = FUN_0013e4f0();
            FUN_0013c980(a, b);
        }
    }
    if (*(int *)(a + 0x23C) & 0x20) {
        if (*(short *)(a + 0x246) <= 0) {
            *(int *)(a + 0x23C) &= ~0x20;
        }
        if (FUN_0013d150(a, b) != 0) {
            return 1;
        }
    }
    return 0;
}
