/* NON-MATCHING best attempt: best 96.0%: new-entry store block only (target stores 860,864,868 with addr regs a2,a1,a0; ours stores 864 before 860). Parked-tier 2026-12-15 tried: order 864,860,868 (same store order 864 first; 1st stmt gets a2); volatile casts on 860/864 stores and volatile externs for 864/868 (identical code, so volatile does not order these stores); #pragma opt_propagation off (worse, size changes); early q=&g_9bb864[i] with order 860,868,*q (q propagated: same as 860,868,864, right store order but 864/868 regs swapped); unsigned char index local (identical). Address temp regs follow use position. Untried: 868,860,864; permuter on this block; opt_common_subs off. */
#include "symbols.h"

typedef struct { char pad[0xdc]; int flags; } ObjDC;
typedef struct { char pad[0x518]; ObjDC *p518; ObjDC *p51c; } Owner;
typedef struct { int w; char pad[20]; } W24;
typedef struct { unsigned short w; char pad[22]; } H24;
typedef struct { Owner *w; char pad[20]; } O24;
typedef struct { ObjDC *w; char pad[20]; } P24;
extern W24 g_9bb864[];
extern W24 g_9bb868[];
extern W24 g_9bb86c[], g_9bb870[];
extern H24 g_9bb874[];
extern ObjDC *side_getMemberActor(int);
extern int actor_isTaskRefStale(ObjDC *);

/* FUN_0017f860 0x17F860, 512 bytes. Best 96.0%: only the new-entry store block differs.
 * Address temps get regs by statement position (1st a2, 2nd a1, 3rd a0); store order 864-before-860 whenever
 * 860,864 are 1st/2nd in either order. Tried with no change: volatile casts on the 860/864 stores, volatile
 * externs for 864/868, unsigned char index local. opt_propagation off: worse (size changes). Early pointer
 * q=&g_9bb864[i] with order 860,868,*q: q is propagated, giving the same result as order 860,868,864. */
void FUN_0017f860(Owner *o, unsigned short flag)
{
    signed char found = -1;
    ObjDC *a;
    ObjDC *b;
    int i;
    int n;
    Ent9bb860 *p;

    if (g_9bb858 < 32) {
        a = o->p518;
        if (a) {
            int fl = a->flags;
            if (fl & 0x100000) {
                a = side_getMemberActor(fl);
                o->p518 = a;
            }
            if (actor_isTaskRefStale(a))
                o->p518 = 0;
        }
        b = o->p51c ? o->p51c : 0;
        n = g_9bb858;
        for (i = 0; i < n; i++) {
            if ((Owner *)g_9bb860[i].b == o && (ObjDC *)g_9bb860[i].a == a && (ObjDC *)g_9bb860[i].c == b) {
                found = i;
                break;
            }
        }
        if (found == -1) {
            i = n & 0xff;
            g_9bb860[i].a = (int)a;
            g_9bb864[i].w = (int)o;
            g_9bb868[i].w = (int)b;
            if (a)
                g_9bb86c[i].w = a->flags;
            if (b)
                g_9bb870[i].w = b->flags;
            g_9bb874[i].w = flag;
            g_9bb858++;
        } else if (flag & 0x2000) {
            g_9bb874[found].w = flag;
        } else {
            g_9bb874[found].w |= flag;
        }
    }
}
