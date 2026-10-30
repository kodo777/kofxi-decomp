#include "symbols.h"

/* floatToFixed16 0x1A0610, 32 bytes */
int floatToFixed16(float x)
{
    return (int)(65536.0f * x);
}
