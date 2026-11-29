#include "symbols.h"

/* math_fixed16ToFloat 0x1A0630, 48 bytes */
/* desc: converts a 16.16 fixed-point integer to float */
float math_fixed16ToFloat(int a)
{
    return (float)a / 65536.0f;
}
