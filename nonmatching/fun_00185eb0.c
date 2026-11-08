/* NON-MATCHING best attempt: best 87.9%: same size/instrs; target hoists lui %hi(g_9bdcac) after the stride sll and puts ord base in r8 / slot base in a3, ours uses r10 for slot. Tried: &g_sides[side].b28 + member m10 (82.7%), char* arith, separate symbols g_9bdb78/g_9bdcac (87.9%), shared off local, swapped decl order (worse), struct-of-0x248 indexing (anon struct fails to compile in CW; try named struct) */
#include "symbols.h"

void FUN_00185eb0(int side, int a, int b) {
    int off = side * 0x248;
    unsigned char *ord = (unsigned char *)((char *)&g_sides[0].b28 + off);
    unsigned char *slot = (unsigned char *)((char *)&g_sides[0].member[0].m10 + off);
    unsigned char x = ord[a];
    unsigned char y = ord[b];
    ord[a] = y;
    ord[b] = x;
    slot[x << 5] = b;
    slot[y << 5] = a;
}
