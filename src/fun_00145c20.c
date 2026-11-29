#include "symbols.h"

/* opt_propagation off, same shape as the matched neighbour bullet_cmdSetHomingMode1 */
#pragma push
#pragma opt_propagation off

/* bullet_cmdSetHomingMode0 0x145C20, 128 bytes */
/* desc: Script command that on the first frame sets the homing axis mode, speed and related fields with the byte at +0x70 cleared. */
int bullet_cmdSetHomingMode0(unsigned short *a, unsigned char *b)
{
    if (b[0x438] & 2) {
        register float z = 0.0f;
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
            *(int *)(b + 0x78) = 0x43340000;
        }
    }
    return 3;
}
#pragma pop
