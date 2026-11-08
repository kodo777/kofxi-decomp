/* NON-MATCHING best attempt: best 66.6%: u16 tbl[i+0x203] -= n*rand_unitFloat() (base=FUN_001559f0(c)); target converts n to float before the andi/sll/addu index math, ours hoists index math first; tried ushort/uint locals, temps, single expression, folded +0x406, operand order */
#include "symbols.h"

extern int FUN_001559f0(int a);
extern float rand_unitFloat(void);

/* FUN_00148b60 0x148B60, 256 bytes */
int FUN_00148b60(unsigned short *a, int b, int c)
{
    unsigned int i = a[0];
    unsigned int n = a[1];
    int base = FUN_001559f0(c);
    float r = rand_unitFloat();
    float f = (float)n * r;
    unsigned short *p = (unsigned short *)(base + (unsigned short)i * 2);
    float g = (float)p[0x203];
    p[0x203] = (unsigned short)(g - f);
    return 2;
}
