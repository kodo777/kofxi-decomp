/* NON-MATCHING best attempt: best 96.0%: #pragma optimization_level 3 / reset around the function (92->95.6) plus declaring locals as 'int i, j; Grp *g; char *it;' (95.6->96.0) fixes every register (i/j/g/it = s4/s3/s2/s1; CW gives callee regs in reverse declaration order). Remaining: scheduling only - ours hoists i=0 above lw 4(s0) (target: i=0 in blez delay slot), and in the inner loop ours puts it=g before lw 0xe4 and j=0 after the blez (target: lw 0xe4(g), blez with j=0 in delay slot, then it=g + nop). for-init order (g=root,i=0 / it=g,j=0) made no change. Untried: while loops, it=g assigned inside the inner body guard, j declared in an inner block, root[i] index form */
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
#pragma optimization_level 3
void FUN_0034aa00(void)
{
    Grp *root = &g_1dedddc0;
    int i, j;
    Grp *g;
    char *it;
    for (g = root, i = 0; i < root->count; i++, g++) {
        for (it = (char *)g, j = 0; j < g->n; j++, it += 0x94) {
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
#pragma optimization_level reset
