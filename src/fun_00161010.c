#include "symbols.h"

/* math_mulFixed16 0x161010, 48 bytes */
/* desc: Multiplies two values and shifts the product right by 16 using partial products. */
int math_mulFixed16(int a, int b)
{
    return ((unsigned)((a & 0xFF) * b) >> 16) + (((a >> 16) * b) + ((unsigned)(((a >> 8) & 0xFF) * b) >> 8));
}
