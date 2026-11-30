#include "symbols.h"
extern void FUN_00196410(void *a, void *b);

extern char *g_9bd148;
extern unsigned char D_365BC0[];
extern short actor_dispatchAttackCheck(int a, int b, int c);

/* actor_checkBoxPair 0x194C00, 240 bytes */
/* desc: Checks one box against one box through the two handler tables and then the overlap routine. */
int actor_checkBoxPair(unsigned short a, unsigned short b)
{
    int t1;
    unsigned char *p;
    unsigned char *q;
    int t0;
    unsigned char t2;

    p = (unsigned char *) g_9bd148 + a * 10;
    t0 = p[4];
    q = (unsigned char *) g_9bd0c8 + b * 10;
    t1 = q[4];
    t2 = D_365BC0[t0];

    if (actor_dispatchAttackCheck(t2, t0, p[6]) == -1) {
        return -1;
    }
    if (actor_dispatchDefenseCheck(t2, t0, t1) == -1) {
        return -1;
    }
    FUN_00196410(p, q);
    return -1;
}
