#include "symbols.h"
float math_sinDeg(int a);

/* math_sinDeg 0x3128D0, 48 bytes */
/* desc: Returns the sine of an angle in degrees from the 360-entry sine table. */
float math_sinDeg(int a)
{
    return g_trigTable360[(a + 0x7FFF + 0xCA1) % 360];
}
/* math_cosDeg 0x312900, 48 bytes */
/* desc: Returns the cosine of an angle in degrees from the 360-entry table (math_sinDeg offset by 90 degrees). */
float math_cosDeg(int a)
{
    return g_trigTable360[(a + 0x7FFF + 0xCFB) % 360];
}
