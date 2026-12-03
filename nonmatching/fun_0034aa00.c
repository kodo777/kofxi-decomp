/* NON-MATCHING best attempt: best 92.0%: *(char **)&g_3d4098 (non-volatile view at use) fixes the whole inner body (82.3->92.0, g_1dfbe80 now loaded first); optsweep hint opt_rotateloops off is wrong here (83.1%, target loops are rotated). Remaining: prologue only - target keeps root in s0 and tests lw 4(s0) (ours folds to %lo(g_1dedddc0+4)), and i/g/j/it regs s4/s2/s3/s1 vs ours s3/s4/s2/s1 plus a nop after move s1; volatile Grp *root/g gave no change (92.0). Untried: root as a separate function-scope temp assigned after i=0, while loops, g index form root[i] */
#include "symbols.h"

extern unsigned int g_1dfbe80;
extern void net_requestRecentList(void);
extern void net_recentListSelectLoop(void);
extern int net_isRecentEntryUnique(long);
extern unsigned char net_getNameListFlags(void *a);
extern void FUN_0020d6c0(void *dst, void *src);
extern void FUN_002099d0(void (*fn)(void));

typedef struct Grp {
    int pad0;
    int count;
    char pad8[0xdc];
    int n;
    char padE8[0x330 - 0xe8];
} Grp;
extern Grp g_1dedddc0;

#define E() (g_1dfbe80 * 0x22 + *(char **)&g_3d4098)

/* FUN_0034aa00 0x34AA00, 432 bytes */
void FUN_0034aa00(void)
{
    Grp *root = &g_1dedddc0;
    Grp *g;
    int i, j;
    char *it;
    for (i = 0, g = root; i < root->count; i++, g++) {
        it = (char *)g;
        for (j = 0; j < g->n; j++, it += 0x94) {
            FUN_0020d6c0(E() + 2, it + 0x110);
            if (net_isRecentEntryUnique(g_1dfbe80) != 0) {
                if (*(unsigned short *)(E() + 2) != 0xffff) {
                    *E() = 1;
                    *(E() + 1) = net_getNameListFlags(E() + 2);
                    g_1dfbe80++;
                }
            }
        }
    }
    if (g_1dfbe90 < 4) {
        g_1dfbe90++;
        FUN_002099d0(net_requestRecentList);
        return;
    }
    FUN_002099d0(net_recentListSelectLoop);
}
