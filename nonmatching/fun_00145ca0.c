/* NON-MATCHING best attempt: best 90.2%: target keeps float 0 in f0 (mtc1 zero hoisted, swc1) but stores 180.0f as lui+sw. Retry tried: ternary (88.4%, both via fpr), phi form z=0;if(!(b8c&2))z=180;store z (89.7%: mtc1 zero placed right, but 180 also via mtc1/swc1), register float z + int 0x43340000 else-store (90.2%, z folded to sw zero). Untried: phi plus separate direct 180 store, z coming from another float field/inline helper */
#include "symbols.h"

/* FUN_00145ca0 0x145CA0, 128 bytes */
int FUN_00145ca0(unsigned short *a, unsigned char *b)
{
    if (b[0x438] & 2) {
        register float z = 0.0f;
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
            *(int *)(b + 0x78) = 0x43340000;
        }
    }
    return 3;
}
