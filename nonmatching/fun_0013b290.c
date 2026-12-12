/* NON-MATCHING best attempt: declsweep 2026-12-11: declaration order swap2 gives 93.22% (was 92.73% as saved); best 92.9% (saved ptr-loop code, current objdiff; 2 words short): target q=(&g_415be1 in v0)+5 unfolded, t folded D_35C53A, 0xFF in v1 loaded after pointer setup, nop after sb. Parked attempt 2026-11-26: peephole off (optsweep hint) 92.9->89.0% (adds andi 0xffff x2, length ok); static inline mask_entries(unsigned char *p) with p[i]/s_35c530[i] 86.7% (fixes v1=0xFF,a3=i but still folds +5, hoists g_9bec80 lhu before pointer setup); same with the copy call inside the helper: identical 86.7%. Untried: char/short induction, while/do-while, 2D view of g_415be1, permuter */
#include "symbols.h"

extern unsigned char g_415bc0[];
extern unsigned char g_415be1[];
extern char s_35c4f0[];
extern char s_35c518[];
extern char s_35c528[];
extern unsigned short s_35c530[];
void FUN_00127120(void *dst, void *src, int n);

/* FUN_0013b290 0x13B290, 208 bytes */
void FUN_0013b290(void)
{
    unsigned char *b = g_415bc0;
    unsigned short *t;
    unsigned int i;
    unsigned char *q;

    FUN_00127120(b, s_35c4f0, 33);
    menu_shuffleBytes(b, 33);
    FUN_00127120(g_415be1, s_35c518, 12);
    q = g_415be1 + 5;
    t = s_35c530 + 5;
    for (i = 5; i <= 11; i++, q++, t++) {
        if (!(*(volatile unsigned short *)&g_9bec80 & *t)) {
            *q = 0xFF;
        }
    }
    menu_shuffleBytes(b + 33, 12);
    FUN_00127120(b + 45, s_35c528, 2);
}

