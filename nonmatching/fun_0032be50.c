/* NON-MATCHING best attempt: best 97.5%: u32->float->u32 matches; target masks value (andi a0) in both branches then index andi v1,s0 after; ours masks index early and drops value mask. Tried u16/u32 locals, inline helper, array vs ptr index, explicit &0xffff */
#include "symbols.h"

extern float FUN_0019f230(void);

/* FUN_0032be50 0x32BE50, 192 bytes */
int FUN_0032be50(unsigned short *a, char *b)
{
    unsigned short i = a[0];
    unsigned int n = a[1];
    unsigned short v = (unsigned int)((float)n * FUN_0019f230());
    ((unsigned short *)(b + 578))[i] = v;
    return 2;
}
