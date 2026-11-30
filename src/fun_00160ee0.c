#include "symbols.h"

/* actor_vecLoadSwingAccel 0x160EE0, 160 bytes */
/* desc: Movement-vector loader for oscillating motion with speed, acceleration and amplitude on one axis. */
int actor_vecLoadSwingAccel(short *a, char *b, unsigned char mode)
{
    int x = a[0];
    int y = a[1];
    int z = a[2];

    switch (mode) {
    case 1:
        *(int *)(b + 0x28) = 0;
        *(int *)(b + 0x18) = x << 8;
        *(int *)(b + 0x20) = y << 4;
        *(int *)(b + 0x40) = 0;
        *(int *)(b + 0x34) = 0;
        *(unsigned char *)(b + 0x30) = 0x10;
        *(short *)(b + 0x58) = z >> 8;
        *(int *)(b + 0x5c) = 0;
        break;
    case 2:
        *(int *)(b + 0x2c) = 0;
        *(int *)(b + 0x1c) = x << 8;
        *(int *)(b + 0x24) = y << 4;
        *(int *)(b + 0x44) = 0;
        *(int *)(b + 0x38) = 0;
        *(unsigned char *)(b + 0x31) = 0x10;
        *(short *)(b + 0x5a) = z >> 8;
        *(int *)(b + 0x60) = 0;
        break;
    }
    return 6;
}
