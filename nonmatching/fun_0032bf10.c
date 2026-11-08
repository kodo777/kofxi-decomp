/* NON-MATCHING best attempt: best 62.4%: saved regs reversed (target i=s2,n=s1,b=s0; ours i=s1,n=s0,b=s2) and n u32->float conversion placed after p/i address calc in ours (target converts n first). Tried inline call, float f/x temps, decl order swap, u16* b with 289 index */
#include "symbols.h"

extern float FUN_0019f230(void);

/* FUN_0032bf10 0x32BF10, 256 bytes */
int FUN_0032bf10(unsigned short *a, unsigned short *b)
{
    unsigned short i = a[0];
    unsigned int n = a[1];
    float f = FUN_0019f230();
    float x = (float)n * f;
    b[289 + i] = (unsigned short)((float)b[289 + i] + x);
    return 2;
}
