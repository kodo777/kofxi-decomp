/* NON-MATCHING best attempt: best 99.8%: only addu v0,a1,v0 (base,idx*160) vs target addu v0,v0,a1. Tried (this run) __int128* view like FUN_0020d030: p+=idx*10, idx*10+p, (int) cast sum, idx temp; all canonicalize to base,idx. LEAD: p[g_1c0a080*10+1]=0 (index folded with +1) gave the TARGET order scaled,base for the sq, but the following *(int*)&p[..+1] store recomputed the address (+16 bytes). Next: union {__int128 q; int w[4];} *p; p[i*10+1].q=0; p[i*10+1].w[0]=0x70000000 so both stores CSE */
#include "symbols.h"

#define g_1c0a490p (*(__int128 **)&g_1c0a490)
void FUN_0020c0f0(void);

/* FUN_0020d380 0x20D380, 176 bytes */
void FUN_0020d380(void)
{
    __int128 *p;
    p = g_1c0a490p;
    *p = 0;
    *(int *)p = g_1c0a080 * 10 + 0x10000000;
    p = g_1c0a490p;
    p += g_1c0a080 * 10;
    p[1] = 0;
    *(int *)&p[1] = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, g_1c0a490p);
    while (*(volatile unsigned int *)0x1000a000 & 0x100) {
    }
    FUN_0020c0f0();
}
