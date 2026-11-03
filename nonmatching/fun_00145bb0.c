/* NON-MATCHING best attempt: best 88.0%: target hoists mtc1 zero,f0 before the stores and uses swc1 in the true branch (int 0x43340000 in else); CW folds float 0.0f to sw zero (tried local/register float z, ternary, float literals) */
#include "symbols.h"

/* FUN_00145bb0 0x145BB0, 112 bytes */
int FUN_00145bb0(unsigned short *a, char *b)
{
    register float z = 0.0f;
    if (*(unsigned char *)(b + 1080) & 2) {
        int t = a[1] << 8;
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
            *(int *)(b + 120) = 0x43340000;
        }
    }
    return 2;
}
