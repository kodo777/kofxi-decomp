/* NON-MATCHING best attempt: best 93.8%: branch order and n compare ok; remaining diffs are temp reg allocation (a4-a7 vs t0-t3), lw of g_9bdc50[sa][b] scheduled before sw zero, else-branch hoisting; pointer-temp and **a3 variants were worse (69-85%) */
#include "symbols.h"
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
        g_9bdc10[sc][n] = g_9bdc10[sa][b];
        g_9bdc10[sa][b] = 0;
        g_9bdc50[sc][n] = g_9bdc50[sa][b];
        g_9bdc50[sa][b] = 0;
        q = (Actor *)g_9bdc50[sc][n][4];
        q->slot5e4 = n;
        v = q->id & ~0x3f;
        q->id = v;
        q->id = v | (c & 0x3f);
    } else {
        int sa = (a & 0xc) >> 2;
        Actor *q = (Actor *)g_9bdc50[sa][b][4];
        q->slot5e4 = 0xff;
        g_9bdc10[sa][b] = 0;
        g_9bdc50[sa][b] = 0;
    }
}
