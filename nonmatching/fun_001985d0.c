/* NON-MATCHING best attempt: best 99.9%: registers FIXED: under '#pragma opt_propagation off' copy all params at the top in order 'int b=a1; int d=a3; H *h=a0;' and use only the copies -> s4=a1,s3=a3,s2=a0 exactly (a coalesced copy takes the copy's creation number, so h created last gets the lowest reg; b/d alone or h alone did nothing). Remaining: beqzl delay 'move v0,zero' (target) vs 'move v0,s1' = the return shape, not colouring (rule not broken). Next: keep this code and try 'if (v) {...; return v;} return 0;' or a result var r=0. No effect: register on a0, opt_common_subs off, early 'if(v==0) return 0' (89.1%). */
/* NON-MATCHING best attempt: best 99.4%: lead: 'char *d = a0->data;' hoisted to the top gives target s4=a1,s3=a3 (then d=s1,v=s2 and an early addiu, 93.3%), so a0's live range decides the colouring. No gain: late copy 'H *h = a0' (also under opt_propagation off), static inline helper for the task setup, a0->data store last, 'if (v==0) return 0;' (89.1%). Register-only: permuter */
#include "symbols.h"


extern char s_3de988[];
extern void *heap_arenaAlloc(void *, unsigned);
extern void file_unpackLzTask(void);
extern void *mem_setBlocks32(void *p, int v, int n);

/* FUN_001985d0 0x1985D0, 224 bytes */
typedef struct H1985d0 { int sz; char data[1]; } H1985d0;
#pragma push
#pragma opt_propagation off
void *FUN_001985d0(H1985d0 *a0, int a1, void *a2, int a3)
{
    int b = a1;
    int d = a3;
    H1985d0 *h = a0;
    int s0 = h->sz;
    unsigned n = (s0 + 32) & ~31;
    void *v = heap_arenaAlloc(a2, n);
    if (v) {
        char *p;
        g_9bd4b0 = 0;
        mem_setBlocks32(v, 0, n >> 5);
        p = task_create(file_unpackLzTask, s_3de988, 255, 28, 0)->work;
        p[0] = 0;
        *(int *)(p + 4) = s0;
        *(char **)(p + 8) = h->data;
        *(void **)(p + 12) = v;
        *(int *)(p + 16) = b;
        *(int *)(p + 24) = d;
        g_9baf65 = 0;
    }
    return v;
}
#pragma pop
