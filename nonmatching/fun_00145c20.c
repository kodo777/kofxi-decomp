/* NON-MATCHING best attempt: best 89.8%: retry 3 attempts: (1) static inline setter with float param 0.0f still folds to sw zero (89.8%); (2) r=0.0f; if(!(b[0x8c]&2)) r=180.0f; one store *(float*)(b+0x78)=r gives the target's hoisted mtc1 zero,f0 + swc1 but CW keeps 180 in f0 (lui/mtc1 v0/swc1, bnezl) instead of tail-duplicating sw v0 (89.3%, same size 120 B); (3) if/else assigning r then one store: mtc1 zero sinks into branch (88.0%). Next: variant 2 with other branch sense / goto / do-while(0) so the 180 arm keeps its own int store */
#include "symbols.h"

/* FUN_00145c20 0x145C20, 128 bytes */
int FUN_00145c20(unsigned short *a, unsigned char *b)
{
    float r;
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
            r = 0.0f;
        } else {
            r = 180.0f;
        }
        *(float *)(b + 0x78) = r;
    }
    return 3;
}
