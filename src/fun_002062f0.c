/* shared declarations renamed out of the way: this unit keeps its own (docs/TOOLS.md, check-nonmatching) */
#define g_39a2a0 g_39a2a0_shared_h
#include "symbols.h"
#undef g_39a2a0

/* a character's palette set: up to 3 colour slots (0xFF = none), 3 colour triples each */
typedef struct {
    signed char id[3];
    signed char col[3][9];
} Set2062f0;

extern Set2062f0 *g_39a2a0[];
extern unsigned short D_9BF240[][512];

/* FUN_002062f0 0x2062F0, 416 bytes */
/* desc: Recolours side n's palette (both halves of its 512 entries): the set's slots, then the 4 fixed slots of g_39a240. */
void FUN_002062f0(int n)
{
    signed char *id;
    unsigned short *q2;
    int i;
    unsigned short *r2;
    unsigned short *r;
    Set2062f0 *p;
    int k;
    signed char *c;
    unsigned short *q;

    if (FUN_002062c0(n)) {
        p = g_39a2a0[n];
        if (p) {
            q = D_9BF240[n];
            r = q + 256;
            for (i = 0; i < 3; i++) {
                if (p->id[i] != 0xFF) {
                    c = p->col[i];
                    FUN_00206190(q, &q[p->id[i] * 16], c[0], c[0] + 1, c[0] + 2);
                    FUN_00206190(r, &q[(p->id[i] * 16) + 256], c[0], c[0] + 1, c[0] + 2);
                }
            }
        }
        q2 = D_9BF240[n];
        r2 = q2 + 256;
        id = g_39a240;
        c = g_39a248;
        for (i = 0; i < 4; i++, id++, c += 3) {
            FUN_00206190(q2, &q2[(*id) * 16], k = c[0], k + 1, k + 2);
            FUN_00206190(r2, &q2[((*id) * 16) + 256], c[0], c[0] + 1, c[0] + 2);
        }
    }
}
