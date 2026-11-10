/* NON-MATCHING best attempt: best 93.8%: branch order and n compare ok; remaining diffs are temp reg allocation (a4-a7 vs t0-t3), lw of ((int *(*)[146])g_sides[0].w100)[sa][b] scheduled before sw zero, else-branch hoisting; pointer-temp and **a3 variants were worse (69-85%) */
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
        ((int (*)[146])g_sides[0].wc0)[sc][n] = ((int (*)[146])g_sides[0].wc0)[sa][b];
        ((int (*)[146])g_sides[0].wc0)[sa][b] = 0;
        ((int *(*)[146])g_sides[0].w100)[sc][n] = ((int *(*)[146])g_sides[0].w100)[sa][b];
        ((int *(*)[146])g_sides[0].w100)[sa][b] = 0;
        q = (Actor *)((int *(*)[146])g_sides[0].w100)[sc][n][4];
        q->slot5e4 = n;
        v = q->id & ~0x3f;
        q->id = v;
        q->id = v | (c & 0x3f);
    } else {
        int sa = (a & 0xc) >> 2;
        Actor *q = (Actor *)((int *(*)[146])g_sides[0].w100)[sa][b][4];
        q->slot5e4 = 0xff;
        ((int (*)[146])g_sides[0].wc0)[sa][b] = 0;
        ((int *(*)[146])g_sides[0].w100)[sa][b] = 0;
    }
}
