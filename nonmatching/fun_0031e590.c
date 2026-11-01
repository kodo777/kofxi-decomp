/* NON-MATCHING best attempt: best 99.6%: only inner bubble-sort loop counter j and pointer registers swapped (target j=t2, ptr=t3; ours j=t3, ptr=t2). Tried decl order of swapped/i/j, explicit pointer p++ (worse 98.2%), hoisted n1=g_1da29e0-1 (fixed size), compare operand order */
#include "symbols.h"

/* FUN_0031e590 0x31E590, 608 bytes */
void FUN_0031e590(void)
{
    int swapped, i, j;
    Ent1da *t;

    if (g_9e9738 == 0) {
        g_1da29e8 = g_1da29e0;
    } else {
        g_1da29e0 = g_1da29e8;
    }
    if (g_1da29e0 == 0) return;
    for (i = 0; i < g_1da29e0; i++) {
        g_1da47b0[i] = &g_1da4df0[i];
    }
    if (g_1da29e0 > 1) {
        int n1 = g_1da29e0 - 1;
        do {
            swapped = 0;
            for (j = 0; j < n1; j++) {
                Ent1da *n = g_1da47b0[j + 1];
                t = g_1da47b0[j];
                if ((unsigned)t->a > (unsigned)n->a) {
                    g_1da47b0[j] = n;
                    swapped = 1;
                    g_1da47b0[j + 1] = t;
                }
            }
        } while (swapped);
    }
    g_1da47a0 = 0;
    g_1da479c = 0;
    g_1da4798 = 0;
    g_1da4794 = 0;
    g_1da4790 = 0;
    g_1da4780 = 0;
    for (i = 0; i < g_1da29e0; i++) {
        g_1da47b0[i]->fn(g_1da47b0[i]);
    }
    g_1da29e0 = 0;
}
