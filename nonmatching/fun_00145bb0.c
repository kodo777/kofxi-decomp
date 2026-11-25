/* NON-MATCHING best attempt: best 98.9%: #pragma push/opt_dead_assignments off/pop around the function (88 -> 98.9%), float z=0.0f + 180.0f else now match; only left: target loads a[1] into v0 and a[0] into v1, ours swaps them (5 words). Tried: declaring int t before float z (same 98.9%), writing a[1]<<8 inline with no t (85.5%, the a[0] store moves first). Next: a u16/u8 temp for a[0], t as unsigned/short, or the permuter (register-only diff) */
#include "symbols.h"

/* FUN_00145bb0 0x145BB0, 112 bytes */
#pragma push
#pragma opt_dead_assignments off
int FUN_00145bb0(unsigned short *a, char *b)
{
    if (*(unsigned char *)(b + 1080) & 2) {
        float z;
        int t = a[1] << 8;
        z = 0.0f;
        *(unsigned char *)(b + 100) = a[0];
        *(unsigned char *)(b + 101) = 0;
        *(int *)(b + 104) = t;
        *(int *)(b + 108) = 0;
        *(int *)(b + 116) = 0;
        *(unsigned char *)(b + 112) = 0;
        *(int *)(b + 124) = 0;
        *(int *)(b + 128) = 0;
        *(short *)(b + 132) = 0;
        *(short *)(b + 134) = 0;
        if (*(unsigned char *)(b + 140) & 2) {
            *(float *)(b + 120) = z;
        } else {
            *(float *)(b + 120) = 180.0f;
        }
    }
    return 2;
}
#pragma pop
