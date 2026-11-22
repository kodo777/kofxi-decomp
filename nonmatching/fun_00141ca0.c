/* NON-MATCHING best attempt: best 85.0%: u16 *q=p+1; return (char*)(q + *p) + q[idx]; gets the target instruction order (q[idx] load before n*2 shift) but n/q regs swapped (ours a0=n,a1=q; target a1=n,a0=q) and final addu operands swapped. Worse (more insns, folded 0x2 offset): n=*p++ then p+n/p[idx]; struct {u16 count; u16 ofs[]} with &t->ofs[t->count]. Register-only now: permuter candidate */
#include "symbols.h"

extern int FUN_0018d890(unsigned short idx, unsigned int flags);

/* FUN_00141ca0 0x141CA0, 80 bytes */
char *FUN_00141ca0(unsigned short a0, unsigned int a1, int idx)
{
    unsigned short *p = (unsigned short *)FUN_0018d890(a0, a1);
    unsigned short *q = p + 1;
    return (char *)(q + *p) + q[idx];
}
