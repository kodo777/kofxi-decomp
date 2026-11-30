/* NON-MATCHING best attempt: best 93.1% (saved attempt, no pragma). With #pragma opt_dead_code off the length matches (420 bytes) but objdiff is 87.8%: same 2 issues remain: (1) idx<n exit still slt at/beqzl (target slt v1/bnez/nop/b epilogue+4) - nesting as if(idx>=-1){if(idx>=n)return; if(!F()||g>=0)return;...} made it 428 bytes and 85.9%; (2) after the loop ours copies idx into a second reg (bgezl s1 + dsll32 s0 in delay, then dsll32/dsra32 s0,s1 again) where target keeps idx in s1 throughout; this also swaps v0/v1 in the FUN_001985d0 arg setup. short vs long param: identical output. Untried: write idx = arg only on the break path (idx = (short)i; arg = idx), goto-based retry instead of re-assign, temp for g_9ba380[idx], unsigned cast for idx<n */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define result_onUnpackDone FUN_001774e0_shared_h
#define file_isUnpackDone FUN_00198390_shared_h
#include "symbols.h"
#undef result_onUnpackDone
#undef file_isUnpackDone

extern short g_3637d8;
extern char g_9bad80[];
extern unsigned char g_9bacf0[];
extern unsigned char g_9bac60[];
extern int g_9ba380[];
extern char g_9bad78[];
extern void *g_9ba7d8;
extern int file_isUnpackDone(void *p);
extern int FUN_001985d0(int a, void *b, void *c, void *d);
extern void result_onUnpackDone(void);

/* FUN_001775a0 0x1775A0, 432 bytes */
void FUN_001775a0(long arg)
{
    short idx = arg;
    int n = *(unsigned short *)(g_9baf68 + 4);
    int i;
    int *p;

    if (idx >= -1 && idx < n && file_isUnpackDone(g_9baf68) != 0 && g_3637d8 < 0) {
        if (idx < 0) {
            i = 0;
            if (n > 0) {
                int *a = g_9ba380;
                char *b = g_9bad80;
                do {
                    if (*a != 0 && *b == 0) {
                        arg = (short)i;
                        break;
                    }
                    i++;
                    a++;
                    b++;
                } while (i < n);
            }
            idx = arg;
            if (idx < 0) return;
        }
        p = &g_9ba580[idx];
        if (*p == 0) {
            *p = FUN_001985d0(g_9ba380[idx], g_9ba7d8, g_9bad78, result_onUnpackDone);
            if (*p != 0) {
                g_9bacf0[idx] = 1;
                g_9bac60[idx] |= 0x10;
                g_3637d8 = arg;
            } else {
                g_9bacf0[idx] = 0;
                g_9bac60[idx] &= 0xef;
                g_3637d8 = -1;
            }
        }
    }
}
