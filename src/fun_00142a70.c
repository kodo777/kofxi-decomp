#include "symbols.h"

/* FUN_00142a70 0x142A70, 128 bytes */
int FUN_00142a70(float a)
{
    int r = 0;
    if (a <= 90.0f) {
        r = 0;
    } else if (a <= 180.0f) {
        r = 1;
    } else if (a <= 270.0f) {
        r = 2;
    } else if (a <= 320.0f) {
        r = 3;
    }
    return r;
}
