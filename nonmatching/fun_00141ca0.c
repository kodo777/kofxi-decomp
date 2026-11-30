/* NON-MATCHING best attempt: best 96.8%: #pragma push/opt_common_subs off/pop around the original q=p+1; return (char*)(q+*p)+q[idx]; takes 85% -> 96.8% (7 register-only words: ours a0=n,a1=q,v0/v1 swapped in tail; target a1=n,a0=q, final addu v0,v0,v1). With the pragma, n=*p as a separate first local and char *base=(char*)(q+*p); return base+q[idx]; give identical code (no gain). Register-only: permuter candidate with the pragma kept */
#include "symbols.h"

extern int actor_getCharMoveTable(unsigned short idx, unsigned int flags);

#pragma push
#pragma opt_common_subs off
/* FUN_00141ca0 0x141CA0, 80 bytes */
char *FUN_00141ca0(unsigned short a0, unsigned int a1, int idx)
{
    unsigned short *p = (unsigned short *)actor_getCharMoveTable(a0, a1);
    unsigned short *q = p + 1;
    char *base = (char *)(q + *p);
    return base + q[idx];
}
#pragma pop
