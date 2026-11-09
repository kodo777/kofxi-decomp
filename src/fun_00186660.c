#include "symbols.h"

extern void FUN_0016abf0(void *p);
extern void FUN_00186e70(void *p);
extern void FUN_00185fb0(void *p);
extern short FUN_001601a0(void *p);
extern short FUN_0018b0f0(void *p);

/* FUN_00186660 0x186660, 320 bytes */
void FUN_00186660(void *arg0)
{
    char *s0;
    unsigned short st;
    short r;

    s0 = *(char **)((char *)FUN_00189f20(*(unsigned *)(*(char **)((char *)arg0 + 0x10) + 0xdc)) + 0x10);
    FUN_00186e70(s0);
    st = *(unsigned short *)(s0 + 0xec);
    if (st == 0x41) {
        if (FUN_001601a0(s0 + 0x268) > 0)
            s0[0xf6] = 2;
    } else if (st == 0x45) {
        if (FUN_001601a0(s0 + 0x268) > 0)
            s0[0xf6] = 2;
    } else if (st == 0x4d) {
        if (FUN_001601a0(s0 + 0x268) > 0)
            s0[0xf6] = 2;
    } else if (st == 0) {
        s0[0xf6] = 2;
    } else if (st == 5) {
        s0[0xf6] = 2;
    } else {
        if (*(int *)(s0 + 0x494) & 0x200)
            s0[0xf6] = 2;
    }
    r = FUN_0018b0f0(s0);
    if (r != -1) {
        *(short *)(s0 + 0xf0) = r;
        FUN_0016abf0(s0);
    }
    FUN_00185fb0(s0);
}
