#include "symbols.h"

/* math_truncFloat 0x19F4D0, 16 bytes */
/* desc: Truncates a float toward zero by casting to int and back to float. */
float math_truncFloat(float x)
{
    return (float)(int)x;
}
