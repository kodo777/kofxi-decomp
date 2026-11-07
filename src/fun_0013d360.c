#include "symbols.h"

extern int FUN_0013db70(void);
extern void FUN_00140580(void *a, void *b);

int FUN_0013d360(char *self, int unused, void *p) {
    int a;
    int b;
    if (FUN_0013db70() <= 0) {
        a = *(int *)(self + 0x23c) & ~0x10;
        b = a & ~0x20;
        *(int *)(self + 0x23c) = a;
        *(int *)(self + 0x23c) = b;
        *(int *)(self + 0x23c) = b | 0x2000;
        return 0;
    }
    if (!(*(int *)(self + 0x23c) & 0x40)) {
        *(int *)(self + 0x23c) |= 0x40;
        *(short *)(self + 0x20c) = 5;
        *(int *)(self + 0x214) = 1;
    }
    if (*(short *)(self + 0x20c) > 0) {
        *(short *)(self + 0x20c) = *(short *)(self + 0x20c) - 1;
    } else {
        *(short *)(self + 0x20c) = 0;
    }
    FUN_00140580(p, self);
    if (*(short *)(self + 0x20c) == 0) {
        *(int *)(self + 0x214) = 1;
    }
    return 1;
}
