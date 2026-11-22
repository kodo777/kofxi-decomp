/* NON-MATCHING best attempt: best 90.2%: target keeps float 0 in f0 (mtc1 zero hoisted, swc1) but stores 180.0f as lui+sw. Tried: ternary (88.4%), phi z=0;if(!f)z=180;store z (89.7%, 180 via fpr), register float z + int 180 store (90.2%, folded to sw zero), static inline setf(float*,0.0f) helper (90.2%, still folded), dead phi z=0;if(!f){z=180;int store}else store z (85.2%, folded and branch inverted). Untried: float zero from a float-typed struct member read/global const, -O pragma around the function */
#include "symbols.h"

/* FUN_00145ca0 0x145CA0, 128 bytes */
int FUN_00145ca0(unsigned short *a, unsigned char *b)
{
    if (b[0x438] & 2) {
        float z;
        unsigned int p = a[2];
        unsigned int q = a[1];
        unsigned int r = a[0];
        *(unsigned char *)(b + 0x64) = r;
        *(unsigned char *)(b + 0x65) = 0;
        *(int *)(b + 0x68) = q << 8;
        *(int *)(b + 0x6c) = 0;
        *(int *)(b + 0x74) = p * 2;
        *(unsigned char *)(b + 0x70) = 1;
        *(int *)(b + 0x7c) = 0;
        *(int *)(b + 0x80) = 0;
        *(short *)(b + 0x84) = 0;
        *(short *)(b + 0x86) = 0;
        z = 0.0f;
        if (!(b[0x8c] & 2)) {
            z = 180.0f;
            *(int *)(b + 0x78) = 0x43340000;
        } else {
            *(float *)(b + 0x78) = z;
        }
    }
    return 3;
}
