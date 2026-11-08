/* NON-MATCHING best attempt: best 65.5%: u16 tbl[i+0x203] += n*rand_unitFloat() with base=FUN_001559f0(c); regs match (i=s2,n=s1,base=s0) but target converts n to float (bltzl s1 block) before the andi/sll/addu index math and uses addu v0,s0 order; ours hoists sll earlier. tried ushort/uint locals, fn temp, int base, inline index, +0x406 folded */
#include "symbols.h"

extern int FUN_001559f0(int a);
extern float rand_unitFloat(void);

/* FUN_00148a60 0x148A60, 256 bytes */
int FUN_00148a60(unsigned short *a, int b, int c)
{
    unsigned int i = a[0];
    unsigned int n = a[1];
    int base = FUN_001559f0(c);
    float r = rand_unitFloat();
    float f = (float)n * r;
    unsigned short *p = (unsigned short *)(base + (unsigned short)i * 2);
    p[0x203] = (unsigned short)((float)p[0x203] + f);
    return 2;
}
