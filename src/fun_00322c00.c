#include "symbols.h"

typedef struct { int a[4]; float f; int pad; } Ent322c00;
extern Ent322c00 g_1dc9410[]; /* 0x1DC9410 */

/* fillFloatRamp 0x322C00, 608 bytes */
void fillFloatRamp(unsigned short lo, unsigned short hi, float a, float b)
{
    int i;
    int k = 0;
    for (i = lo; i <= hi; i++, k++) {
        g_1dc9410[i].f = a + b * (float)k;
    }
}
