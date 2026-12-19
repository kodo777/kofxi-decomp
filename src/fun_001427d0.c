#include "symbols.h"
#include "port.h"
extern float FUN_0011a828(float x);

/* math_vectorAngleDeg 0x1427D0, 528 bytes */
/* desc: Returns the angle of the vector (x, y) in degrees from 0 to 360. */
float math_vectorAngleDeg(float x, float y)
{
    int q = 0;
    if (x < 0.0f && !(y < 0.0f)) {
        q = 1;
    } else if (x < 0.0f && y < 0.0f) {
        q = 2;
    } else if (!(x < 0.0f) && y < 0.0f) {
        q = 3;
    }
    switch (q) {
    case 0:
        return 57.295791f * FUN_0011a828(math_fabsf(y) / math_fabsf(x));
    case 1:
        return 180.0f - 57.295791f * FUN_0011a828(math_fabsf(y) / math_fabsf(x));
    case 2:
        return 180.0f + 57.295791f * FUN_0011a828(math_fabsf(y) / math_fabsf(x));
    case 3:
        return 360.0f - 57.295791f * FUN_0011a828(math_fabsf(y) / math_fabsf(x));
    }
    /* port: unreachable, q is always 0..3 */
    PORT_FIX(__builtin_trap();)
}
