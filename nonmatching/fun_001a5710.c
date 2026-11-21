/* NON-MATCHING best attempt: best 96.0%: 'if (cnt > 1)' (not >= 2) fixes sltiu at (95.8->96.0). Remaining: target decrements s0 in place (addiu s0,s0,-1; beqz s0) but ours keeps cnt and rematerialises cnt-1 into v1 in the loop test (+1 insn, +nop). cnt-=1 before/after n=n->next, i<cnt-1 and cnt-- give identical code; i=1..cnt is not normalised (92.4%); while(--cnt) down-counts (worse). Untried: separate block-scoped bound var, struct for p (count + offs[]), register keyword */
#include "symbols.h"

typedef struct SN { int a; struct SN *next; unsigned *key; } SN;
typedef struct SH { SN *head; int pad; } SH;

extern SH g_9eb8a4[];
void FUN_001a56a0(SN *a, int n);

/* FUN_001a5710 0x1A5710, 224 bytes */
void FUN_001a5710(int *id, unsigned *p)
{
    unsigned *q;
    unsigned i;
    SN *n;
    unsigned cnt;
    n = g_9eb8a4[*id].head;
    if (n != 0) {
        do {
            if (n->key == p) {
                cnt = p[0];
                q = p + 1;
                FUN_001a56a0(n, cnt * 4 + 4);
                if (cnt > 1) {
                    n = n->next;
                    for (i = 0; i < cnt - 1; i++) {
                        unsigned v = q[0];
                        q++;
                        FUN_001a56a0(n, q[0] - v);
                        n = n->next;
                    }
                }
            }
            n = n->next;
        } while (n != 0);
    }
}
