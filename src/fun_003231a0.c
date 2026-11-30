#include "symbols.h"

typedef struct { int a[4]; float f; int pad; } Ent3231a0;
extern Ent3231a0 g_1dc9410[]; /* 0x1DC9410 */
extern float g_1dc95e8, g_1dc9600, g_1dc9618, g_1dc9630, g_1dc9648;
extern float g_1dc9708, g_1dc9720, g_1dc9738, g_1dc9750, g_1dc9768;
extern float g_1dc97f8, g_1dc9810, g_1dc9828, g_1dc9840, g_1dc9858;
extern float g_1dc9870, g_1dc9888, g_1dc98a0, g_1dc98e8, g_1dc9900;
extern float g_1dc9918, g_1dc9930, g_1dc9948, g_1dc9960, g_1dc9978;
extern float g_1dc9990, g_1dc99a8, g_1dc99c0, g_1dc99d8;

/* director_setBattleDepthRamp 0x3231A0, 848 bytes */
/* desc: Writes a depth ramp over a sprite slot range and then copies chosen slot depths onto other slots, during battle init. */
void director_setBattleDepthRamp(unsigned short lo, unsigned short hi, float a, float b)
{
    int i;
    int k = 0;
    for (i = lo; i <= hi; i++, k++) {
        g_1dc9410[i].f = a + b * (float)k;
    }
    g_1dc9708 = g_1dc95e8;
    g_1dc9720 = g_1dc9600;
    g_1dc98e8 = g_1dc97f8;
    g_1dc9900 = g_1dc9810;
    g_1dc9918 = g_1dc9828;
    g_1dc9930 = g_1dc9840;
    g_1dc9948 = g_1dc9858;
    g_1dc9960 = g_1dc9870;
    g_1dc9978 = g_1dc9888;
    g_1dc9990 = g_1dc98a0;
    g_1dc9618 = g_1dc99a8;
    g_1dc9630 = g_1dc99c0;
    g_1dc9648 = g_1dc99d8;
    g_1dc9738 = g_1dc9618;
    g_1dc9750 = g_1dc9630;
    g_1dc9768 = g_1dc9648;
}
