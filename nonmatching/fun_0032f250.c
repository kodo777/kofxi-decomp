/* NON-MATCHING best attempt: best 64.4%: kept scaleY inline helper + &g_1dde510 pointer; wait loop is a literal *(volatile int *)0x1000a000 (target has no reloc there, but %hi/%lo reloc on g_1dde510). Still left: base in t4 vs ours v0 (explain: our base made after colouring), temps in v0/v1, stack args i/j/k/l loaded once in target vs reloaded per use. Tried this round: (struct*)0x1dde510 literal base 55.3%, opt_common_subs off pragma 63.6%, direct struct global with scaleY 36.5%. Untried: params i..l passed through a struct/array view, register on p, opt_propagation off */
/* NON-MATCHING best attempt: best 64.4%: 12-arg DMA packet builder at 0x1dde510 (static inline scaleY helper). Target keeps base in t4 (lui/addiu with %hi/%lo reloc of g_1dde510), temps in v0/v1, stack args i/j/k/l loaded once; ours folds base into v0 and reloads args per use.
 * The final wait loop reads a literal 0x1000a000 in the target (no reloc), so it is written as *(volatile int *)0x1000a000.
 * Tried: direct struct global (34%, 36.5% with scaleY), (struct*)0x1dde510 literal base (55.3%: target has the reloc), opt_common_subs off (63.6%), local copies ii..ll (no change). */
#include "symbols.h"
#include "ee_hw.h"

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
    while (EE_HW_R32(D2_CHCR) & 0x100) {
    }
}
