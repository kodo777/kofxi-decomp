/* NON-MATCHING best attempt: best 94.7%: ptr loop with q=g_415be1 assigned AFTER the copy call (fixes the unfolded v0+5, 93.6%), decl order b,i,q,t (pointer regs a1/a2/a3 now match), m=g_9bec80 local hoisted (93.7%), c=0xFF local (94.7%). Remaining: li 0xFF scheduled after lhu g_9bec80 in ours (target: lui 9bec, li v1 0xff, lhu a0), so 0xFF takes v0 and the loop temps shift to v1/at; also li a3,5 placed after t's addiu. Untried: c/m statement order swaps, i=5 assigned before q/t, permuter (pointer setup now matches) */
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
    unsigned int i;
    unsigned char *q;
    unsigned short *t;
    unsigned short m;
    unsigned char c;

    FUN_00127120(b, s_35c4f0, 33);
    menu_shuffleBytes(b, 33);
    FUN_00127120(g_415be1, s_35c518, 12);
    q = g_415be1;
    q += 5;
    t = s_35c530 + 5;
    c = 0xFF;
    m = g_9bec80;
    for (i = 5; i <= 11; i++, q++, t++) {
        if (!(m & *t)) {
            *q = c;
        }
    }
    menu_shuffleBytes(b + 33, 12);
    FUN_00127120(b + 45, s_35c528, 2);
}
