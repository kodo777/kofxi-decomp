/* NON-MATCHING best attempt: best 96.0%: natural g_sides[sa].wc0[b]/w100[b] struct indexing gives 96.0% (old cast-array form same); then-branch diffs are only a4-a7 vs t0-t3 naming of the same regs; real remaining diff is else-branch only: target materialises lui a1 g_sides.w100 before andi a0,s2 (b) and puts li 255 in a0, ours computes b first and swaps a0/a1. Tried: slot5e4 = n (n==-1) in else 93.2% (loses li 255), inlined side index in else 96.0% same. Register-only: permuter candidate */
#include "symbols.h"
#include "scene.h"
#include "actor.h"

/* FUN_001645e0 0x1645E0, 352 bytes */
void FUN_001645e0(unsigned int a, unsigned short b, unsigned int c)
{
    int n = (unsigned short)FUN_00164550(c);
    if (n != -1) {
        int sa = (a & 0xc) >> 2;
        int sc = (c & 0xc) >> 2;
        Actor *q;
        unsigned int v;
        g_sides[sc].wc0[n] = g_sides[sa].wc0[b];
        g_sides[sa].wc0[b] = 0;
        g_sides[sc].w100[n] = g_sides[sa].w100[b];
        g_sides[sa].w100[b] = 0;
        q = (Actor *)((int *)g_sides[sc].w100[n])[4];
        q->slot5e4 = n;
        v = q->id & ~0x3f;
        q->id = v;
        q->id = v | (c & 0x3f);
    } else {
        ((Actor *)((int *)g_sides[(a & 0xc) >> 2].w100[b])[4])->slot5e4 = 0xff;
        g_sides[(a & 0xc) >> 2].wc0[b] = 0;
        g_sides[(a & 0xc) >> 2].w100[b] = 0;
    }
}
