/* NON-MATCHING best attempt: best 98.2%: reg alloc only (target q=a1,x=a0,e=v1 = creation order q,x,e; ours q=v1,x=a1,e=a0 = q created LAST, breaks rule step 1: q's vreg is numbered after x/e despite being assigned first, so the && form must create it late). Key finding 2026-12-12: rewriting inner tests as separate 'if (*q < e) return 0; if (x < *q) return 0; return 1;' statements gives the EXACT target registers (no reg diffs) but CW folds the tail into slt/xori (83.4%); with shared final 'return 1' it uses beqzl/at for both tests (80.4%); 'return A && B' worse. Target = first test branch-compare (slt at), second test setcc (slt v0, bnez) with li 1 in delay slot of b. Also tried x assigned before if (90.1%), x as CSE'd *(short*)a (98.2% same). Next: separate-if form + something blocking the xori fold (int r result var, goto, opt_common_subs off) */
#include "symbols.h"

typedef struct { short *p; } Inner;
extern Inner *side_getOpponentPointTask(int);

/* FUN_00143500 0x143500, 288 bytes */
int FUN_00143500(char *a, char *b)
{
    short d = (short)(int)((float)(unsigned int)*(unsigned short *)(b + 2) * *(float *)(a + 0x90));
    short *q = *(short **)((char *)side_getOpponentPointTask(*(int *)(a + 0xdc)) + 0x10);
    short x;
    short e;
    if (*(unsigned char *)(a + 0x8c) & 2) {
        x = *(short *)a;
        e = x + d;
    } else {
        x = *(short *)a;
        e = x - d;
    }
    if (e < x) {
        if (*q >= e && x >= *q) return 1;
    } else {
        if (*q >= x && e >= *q) return 1;
    }
    return 0;
}
