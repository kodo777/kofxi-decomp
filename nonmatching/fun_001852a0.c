/* NON-MATCHING best attempt: best 98.5%: only s0/s1 swapped (target p=s0, idx=s1; ours reversed). Tried local decl order, inlined call in condition (worse, s2), r temp */
#include "symbols.h"

extern int FUN_00185330(unsigned char *p);
extern int FUN_0018a520(int v);
extern void FUN_001854f0(unsigned char *p, int v);

/* FUN_001852a0 0x1852A0, 144 bytes */
void FUN_001852a0(int *arg0)
{
    unsigned char *p = (unsigned char *)arg0[4];
    short idx = FUN_00185330(p);
    if (idx >= 0) {
        int r = FUN_0018a520(*p);
        if (r == g_9bdb55[*p * 0x248]) {
            FUN_001854f0(p, idx);
        }
    }
}
