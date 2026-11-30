#include "symbols.h"

/* fun_0014d7d0 0x14D7D0, 96 bytes */
/* desc: Returns one minus the absolute pan value, clamped to the range 0 to 1, used to scale a slot's volume. */
float snd_calcPanGain(float x)
{
    float r = 1.0f - math_fabsf(x);
    if (r < 0.0f) {
        r = 0.0f;
    }
    if (!(r <= 1.0f)) {
        r = 1.0f;
    }
    return r;
}
