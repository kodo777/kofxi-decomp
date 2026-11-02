/* NON-MATCHING best attempt: best 85.0%: 6 variants (operand order, locals, char* base) all compile to same code; target keeps count in a1/base in a0 and loads q[idx] before n*2 shift, ours swaps regs and schedules shift first */
#include "symbols.h"

extern int FUN_0018d890(unsigned short idx, unsigned int flags);

/* FUN_00141ca0 0x141CA0, 80 bytes */
char *FUN_00141ca0(unsigned short a0, unsigned int a1, int idx)
{
    unsigned short *p = (unsigned short *)FUN_0018d890(a0, a1);
    char *b = (char *)p + 2;
    unsigned int n = *p;
    return b + n * 2 + *(unsigned short *)(b + idx * 2);
}
