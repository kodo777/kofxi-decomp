#include "symbols.h"

/* opt_propagation off around the function (found by scripts/optsweep.py --parked, 2026-11-25): without it 24 words differ */
#pragma push
#pragma opt_propagation off

/* bullet_cmdSetHomingMode1 0x145CA0, 128 bytes */
/* desc: Script command that on the first frame sets the homing axis mode, speed and related fields with the byte at +0x70 set to
 * 1. */
int bullet_cmdSetHomingMode1(unsigned short *a, unsigned char *b)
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
#pragma pop
