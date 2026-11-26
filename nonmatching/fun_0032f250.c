/* NON-MATCHING best attempt: best 64.4%: static inline scaleY(v){if(g_9cb280) return ((v-0x8000)*448/480+0x8000)&-16; return v;} called as scaleY(b*16+0x7000) gives the target's separate addiu 0x7000/-0x8000 and the shared store after the join (56.5->64.4%). Left: base reg is v0 with %lo folded (target lui/addiu into t4, all temps in v0/v1), stack args i/j/k/l reloaded per use (target loads each once). register p = &g_1dde510 50.3% (per-store %hi/%lo); local copies ii/jj/kk/ll no change. Untried: opt_common_subs off pragma with the inline helper */
/* NON-MATCHING best attempt: best 56.5%: 12-arg DMA packet builder at 0x1dde510; target keeps base in t4 and emits stores in source order, ours schedules/reloads differently. Tried direct struct global (34%), &global pointer (37%), (struct*)0x1dde510 register ptr (56.5%), &g+0 (56%) */
#include "symbols.h"

struct Pkt32f250 {
    long l00, l08, l10, l18, l20, l28, l30, l38, l40, l48, l50, l58;
    int i60, i64, i68, i6c, i70, i74, i78, i7c;
    int i80, i84, i88, i8c, i90, i94, i98, i9c;
    int ia0, ia4, ia8, iac, ib0, ib4, ib8, ibc;
};
extern struct Pkt32f250 g_1dde510;
extern __int128 g_1dde500, g_1dde5d0;

static inline int scaleY(int v)
{
    if (g_9cb280) {
        return ((v - 0x8000) * 448 / 480 + 0x8000) & -16;
    }
    return v;
}

/* FUN_0032f250 0x32F250, 608 bytes */
void FUN_0032f250(int a, int b, int c, int d, int e, int f, int g, int h, int i, int j, int k, int l)
{
    struct Pkt32f250 *p = (struct Pkt32f250 *)&g_1dde510;
    int ii, jj, kk, ll;
    p = p + 0;
    ii = i;
    jj = j;
    kk = k;
    ll = l;
    p->i80 = a * 16 + 0x6c00;
    p->i60 = e;
    p->l00 = 0x1000000000000004L;
    p->l08 = 0xe;
    p->i64 = f;
    p->l18 = 0x3f;
    p->l10 = 0;
    p->l30 = 0;
    p->i68 = 0;
    p->i6c = 0;
    p->i70 = ii;
    p->l28 = 6;
    p->l20 = 0x2007d00665423480L;
    p->l38 = 0x14;
    p->l40 = 5;
    p->l48 = 8;
    p->l50 = 0x60ab400000008001L;
    p->l58 = 0x513513;
    p->i74 = jj;
    p->i78 = kk;
    p->i7c = ll;
    p->i84 = scaleY(b * 16 + 0x7000);
    p->iac = ll;
    p->i90 = g;
    p->i94 = h;
    p->i88 = -22477;
    p->ia0 = ii;
    p->ia4 = jj;
    p->ia8 = kk;
    p->ib0 = c * 16 + 0x6c00;
    p->i8c = 0;
    p->i98 = 0;
    p->i9c = 0;
    p->ib4 = scaleY(d * 16 + 0x7000);
    p->ib8 = -22477;
    p->ibc = 0;
    g_1dde500 = 0;
    *(int *)&g_1dde500 = 0x1000000c;
    g_1dde5d0 = 0;
    *(int *)&g_1dde5d0 = 0x70000000;
    FUN_0010cee0(0);
    FUN_00102810(g_9be688, &g_1dde500);
    while (g_1000a000 & 0x100) {
    }
}
