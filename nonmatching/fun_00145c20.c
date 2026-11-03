/* NON-MATCHING best attempt: best 89.8%: 3 lhu hoisted via locals ok; target keeps float 0 in f0 (mtc1 zero; swc1 f0,0x78) but CW folds to sw zero; tried float local z, ternary, branch order, z inside block */
#include "symbols.h"

/* FUN_00145c20 0x145C20, 128 bytes */
int FUN_00145c20(unsigned short *a, unsigned char *b)
{
    float z = 0.0f;
    if (b[0x438] & 2) {
        unsigned int x = a[1];
        unsigned int y = a[2];
        *(unsigned char *)(b + 0x64) = a[0];
        *(unsigned char *)(b + 0x65) = 0;
        *(int *)(b + 0x68) = x << 8;
        *(int *)(b + 0x6c) = y << 4;
        *(int *)(b + 0x74) = 0;
        *(unsigned char *)(b + 0x70) = 0;
        *(int *)(b + 0x7c) = 0;
        *(int *)(b + 0x80) = 0;
        *(short *)(b + 0x84) = 0;
        *(short *)(b + 0x86) = 0;
        if (b[0x8c] & 2) {
            *(float *)(b + 0x78) = z;
        } else {
            *(float *)(b + 0x78) = 180.0f;
        }
    }
    return 3;
}
