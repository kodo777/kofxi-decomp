/* NON-MATCHING best attempt: best 95.1%: only prologue move order/temp regs differ (target move s1,a0 first, lh/sh use a3; ours move s0,a1 first, a2). Tried: temp for mask, volatile a, if/else form */
#include "symbols.h"

extern void FUN_00161040(void *p);

/* FUN_001614a0 0x1614A0, 208 bytes */
void FUN_001614a0(volatile short *a, char *b)
{
    a[5] = a[0];
    a[6] = a[1];
    if (*(int *)(b + 8) & 0x92400) {
    } else {
        FUN_00161040((void *)a);
    }
    a[7] = a[0];
    a[8] = a[1];
    if (*(unsigned char *)((char *)a + 0x30) & 3) {
        a[0x1e] = a[0];
    }
    if (*(unsigned char *)((char *)a + 0x31) & 3) {
        a[0x1f] = a[1];
    }
    if ((*(unsigned char *)(b + 0x1f) & 0x80) == 0) {
        a[9] = a[0];
    }
    if ((*(unsigned char *)(b + 0x1f) & 0x40) == 0) {
        a[10] = a[1];
    }
}
