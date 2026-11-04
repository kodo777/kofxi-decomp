#include "symbols.h"

extern float FUN_001a0580(unsigned short a);

/* FUN_00161d40 0x161D40, 112 bytes */
int FUN_00161d40(unsigned short *a, float *b, unsigned char c)
{
    float f = FUN_001a0580(*a);
    switch (c) {
    case 1:
        b[0] = f;
        b[2] = 0;
        b[4] = 0;
        break;
    case 2:
        b[1] = f;
        b[3] = 0;
        b[5] = 0;
        break;
    }
    return 2;
}
