#include "symbols.h"

typedef struct S322eb0a { int a[4]; float f; int pad; } S322eb0a;
typedef struct S322eb0b { unsigned short f0; unsigned short f2; unsigned short f4; unsigned short f6; } S322eb0b;
extern S322eb0a g_1dc9410[]; /* 0x1DC9410 */
extern S322eb0b **director_getSpriteSlot(int a, int b);

/* director_setScriptDepthRamp 0x322EB0, 752 bytes */
/* desc: Writes a linear depth ramp over the sprite slot range belonging to one director script. */
void director_setScriptDepthRamp(unsigned short a, int u, int c, float x, float y)
{
    int k = 0;
    int i;
    S322eb0b *r = *director_getSpriteSlot(a, c);
    unsigned short lo = r->f4;
    unsigned short hi = r->f6;
    int row = director_getBankSpriteBase(c);
    for (i = lo; i <= hi; i++, k++) {
        g_1dc9410[row + i].f = 0.0f + x + y * (float)k;
    }
}
