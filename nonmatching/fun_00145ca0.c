/* NON-MATCHING best attempt: best 90.2%: only diff is float 0 kept in f0 (mtc1 zero early; swc1 f0,0x78) but CW folds to sw zero; tried float local z (top/in block), volatile z (worse 81%), literal 0.0f. Same blocker as 0x145c20 */
#include "symbols.h"

/* FUN_00145ca0 0x145CA0, 128 bytes */
int FUN_00145ca0(unsigned short *a, unsigned char *b)
{
    if (b[0x438] & 2) {
        float z = 0.0f;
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
        if (b[0x8c] & 2) {
            *(float *)(b + 0x78) = z;
        } else {
            *(float *)(b + 0x78) = 180.0f;
        }
    }
    return 3;
}
