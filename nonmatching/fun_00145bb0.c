/* NON-MATCHING best attempt: best 88.0%: same as before; also tried double 0.0 literal (folds to sw zero), ternary 0.0f:180.0f (77.6%, both branches go through mtc1/swc1, lui+mtc1 in else), block-local float z set after int t (folds). Also: target loads a[1] (v0) before a[0] (v1); ours allocates v1 to a[1] */
#include "symbols.h"

/* FUN_00145bb0 0x145BB0, 112 bytes */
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
