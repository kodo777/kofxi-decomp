#include "symbols.h"

/* math_angleQuadrant 0x142A70, 128 bytes */
/* desc: Returns the quadrant index 0-3 of an angle in degrees. */
int math_angleQuadrant(float a)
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
