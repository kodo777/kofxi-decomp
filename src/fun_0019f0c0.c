#include "symbols.h"
extern float FUN_0011ad70(float f);

/* desc: Returns the sine of an integer angle scaled so that 65536 is a full turn. */
float math_sinAngle16(int x)
{
    return FUN_0011ad70(13176076.0 / 137438953472.0 * x);
}
