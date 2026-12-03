/* NON-MATCHING best attempt: best 99.1%: tail fixed (96->99.1%) by ordering the flag==0 branch as else if (mode) {n==0} else {n>=2} with unsigned short mode (no andi). Only reg alloc in the entry-compare loop left: target ex->v0 (reuses e's reg), ey->v1; ours ex->v1, ey->a0. Tried: short/int ex/ey locals in-block and at function scope, e as int vs short*, reusing e for ex, single && condition (worse). Group E levers n/a (no globals); permuter candidate. */
#include "symbols.h"

extern short *side_getPointActorByIndex(int i);
extern int obj_scriptRequest(char *obj, unsigned short v);

/* FUN_0032c490 0x32C490, 384 bytes */
int FUN_0032c490(unsigned short *p, char *obj)
{
    int i = 0;
    int n = 0;
    unsigned short id = p[0];
    unsigned long flag = p[1];
    short y0 = p[2];
    short y1 = p[3];
    short x0 = p[4];
    short x1 = p[5];
    unsigned short mode = p[6];
    short ex, ey;
    int e;
    do {
        e = (int)side_getPointActorByIndex(i);
        if (e) {
            ey = ((short *)e)[1];
            ex = ((short *)e)[0];
            if (ex >= x0 && ex <= x1) {
                if (ey >= y0 && ey <= y1) n++;
            }
        }
        i++;
    } while (i < 4);
    if (flag) {
        if (mode) {
            if (n < 2) obj_scriptRequest(obj, id);
        } else if (n > 0) obj_scriptRequest(obj, id);
    } else if (mode) {
        if (n == 0) obj_scriptRequest(obj, id);
    } else if (n >= 2) obj_scriptRequest(obj, id);
    return 7;
}
