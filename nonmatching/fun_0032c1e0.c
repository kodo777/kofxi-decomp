/* NON-MATCHING best attempt: best ~90%: with arr=(u16*)(FUN_001559f0(c)+0x242), float fb=(float)b before the load, ordering matches; remaining diff is 0x242 not folded into lhu/sh imm (ours addiu then lhu 0(a0)); s[a+0x121] form folds imm but sinks b conversion after address */
#include "symbols.h"

extern char *FUN_001559f0(int c);
extern float FUN_0019f230(void);

/* FUN_0032c1e0 0x32C1E0, 256 bytes */
int FUN_0032c1e0(unsigned short *p, int unused, int c)
{
    unsigned short a = p[0];
    unsigned int b = p[1];
    unsigned short *arr = (unsigned short *)(FUN_001559f0(c) + 0x242);
    float f = FUN_0019f230();
    float fb = (float)b;
    unsigned int d = arr[a];
    arr[a] = (unsigned short)((float)d + fb * f);
    return 2;
}
