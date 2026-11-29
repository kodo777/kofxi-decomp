/* NON-MATCHING best attempt: best 98.8%: #pragma push/opt_common_subs off/pop around the function (83.2->95.1), then idx=b[0] before c=b[8] in the flag==0 branch plus a copy m = n tested and passed instead of n (95.1->98.8). Left: target loads n (sp+0x4c) once into a3 and tests a3 (beqz a3, nop slot); ours tests a v1 load and reloads a3 in the delay slot, so ba90 branch gets lw a2 instead of move a2,a3. register int m: no change. Next: try if ((m = n) != 0), m as the a3 param via a different call shape, or opt_propagation off as well */
/* NON-MATCHING best attempt: best 98.8% with #pragma opt_common_subs off + idx before c in flag==0 branch + m = n copy; left: target loads n (sp+0x4c) once into a3 and tests a3, ours tests a v1 load and reloads a3 in the delay slot (register int m: no change). Earlier: best 83.2%: target keeps idx raw lhu in s0 and re-masks (andi) at each use, ours masks once into s0 after lhu v1; a2 ushort proto helped; tried int idx+casts, early return, decl order; retry 3 more: static inline helper with ushort idx/c params (called once after if/else: 83.2% identical; called in each branch: duplicates body), short idx + (unsigned short) casts at uses (79.0%, gives lh) */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define FUN_0020a510 FUN_0020a510_shared_h
#include "symbols.h"
#undef FUN_0020a510

extern void FUN_0020a510(unsigned int mode, int a1, unsigned short a2, int *o1, int *o2, int *o3);
extern void FUN_0020b7d0(int a0, int a1, unsigned short a2, int a3, int a4, unsigned short *p);
extern void FUN_0020ba90(int a0, int a1, int a2, int a3, unsigned short *p);

/* FUN_0020e820 0x20E820, 240 bytes */
#pragma push
#pragma opt_common_subs off
void FUN_0020e820(int a, unsigned short *b, int flag)
{
    int n, x, y, m;
    unsigned short c, idx;

    if (flag == 0) {
        idx = b[0];
        c = b[8];
    } else {
        idx = b[1];
        c = b[9];
    }
    if (idx == 0xfffe)
        return;
    FUN_0020a510(b[6], b[7], c, &x, &y, &n);
    m = n;
    if (m != 0) {
        int px = b[2] + x;
        int py = b[3] + y;
        int w = b[4];
        if (w != 0) {
            FUN_0020b7d0(px, py, w, m, b[5], (unsigned short *)(a + idx * 12));
        } else {
            FUN_0020ba90(px, py, m, b[5], (unsigned short *)(a + idx * 12));
        }
    }
}
#pragma pop
