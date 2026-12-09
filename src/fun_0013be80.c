#include "symbols.h"

typedef struct TA {
    char p0[0xdc];
    unsigned int id;
    char p1[0x204 - 0xe0];
    unsigned char b204;
    char p2[0x208 - 0x205];
    unsigned int w208;
    char p3[0x23c - 0x20c];
    unsigned int f23c;
    char p4[0x494 - 0x240];
    unsigned int f494;
    unsigned int f498;
} TA;

extern int side_getPointActor(int p);
extern int com_checkAttackThreat(int a, void *obj, int v, int *out);
extern int com_isMemberAttackInRange(void *obj, int side);
extern int com_rollProjectileReaction(void *obj);
extern int com_rollProjectileRetry(void *obj);
extern int com_chooseGuardCancel(void *obj);
extern void com_doGuardCancel(void *obj);
extern void com_holdGuard(void *obj);
extern void com_startProjectileResponse(void *obj);
extern int com_rechooseBlockResponse(void *obj);

/* fun_0013be80 0x13BE80, 864 bytes */
/* desc: Checks opposing objects and partner state for things the computer player should react to, returning 1 when a reaction
 * takes over. */
int com_checkReactions(TA *a)
{
    int side;
    TA *t;
    int i;
    int *q;
    int *p;
    int j;
    int n;
    int out;
    Side *sp;

    t = (TA *)side_getPointActor(a->id);
    if (t == 0) {
        return 1;
    }
    i = 0;
    side = (t->id & 0xc) >> 2;
    out = 0;
    sp = &g_sides[side];
    q = (int *)sp;
    p = q;
    do {
        if (!(com_checkAttackThreat(1, a, p[0xa8 / 4], &out) != 0) == 0) {
            return 1;
        }
        i++;
        p++;
    } while (i < 6);
    for (j = 0; j < (g_settings.arcadeMode == 1 ? 8 : 16); j++) {
        if (com_checkAttackThreat(0, a, q[0x100 / 4], &out) != 0) {
            return 1;
        }
        q++;
    }
    if (out == 0) {
        a->f23c &= ~0x10;
        a->f23c &= ~0x20;
        a->f23c &= ~0x40;
    }
    n = t->b204;
    if ((n >= 120 && n <= 127) || (n >= 140 && n <= 150) || (n >= 176 && n <= 181) || (n >= 216 && n <= 221)) {
        a->f23c |= 0x800;
    } else {
        a->f23c &= ~0x800;
    }
    if (com_isMemberAttackInRange(a, side) != 0) {
        if ((a->f494 & 0x200) == 0) {
            int r = 0;
            if ((a->f23c & 0x100) == 0) {
                a->f23c |= 0x100;
                r = com_rollProjectileReaction(a);
            } else if (t->f498 & 0x80) {
                r = com_rollProjectileRetry(a);
            }
            if (r != 0) {
                com_startProjectileResponse(a);
                return 1;
            }
        }
    } else {
        a->f23c &= ~0x200;
        a->f23c &= ~0x400;
        a->f23c &= ~0x100;
    }
    if (a->f494 & 0x400) {
        if ((a->f23c & 4) == 0) {
            a->f23c |= 4;
            if (com_chooseGuardCancel(a) != 0) {
                a->f23c |= 8;
            }
        }
        if (a->f23c & 8) {
            com_doGuardCancel(a);
        }
        a->w208 = 0;
    } else {
        a->f23c &= ~4;
        a->f23c &= ~8;
    }
    if (a->f23c & 0x400) {
        com_holdGuard(a);
    }
    if (a->f494 & 0x200) {
        a->f23c |= 0x200;
        if ((t->f498 & 0x80) && com_rechooseBlockResponse(a) != 0) {
            a->w208 = 0;
        }
        return 1;
    }
    return 0;
}
