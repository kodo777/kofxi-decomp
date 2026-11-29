/* NON-MATCHING best attempt: best 96.0%: new-entry store block only. Store order is independent of store expression form (int-typed members, unsigned char index, char* + off byte offsets, Ent9bb860 *p temp all give identical code). Finding: source order 860,868,864 makes the emitted store order match the target (sw s0, sw s3, sw v1) but the address regs then follow source order (a1=2nd stmt, a2=1st, a0=3rd), so 864/868 regs swap; source 860,864,868 gives right regs but stores 864 before 860. Untried: other permutations (864,860,868 / 868,860,864), copying o into a local (vreg order), permuter on this block. */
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

/* FUN_0017f860 0x17F860, 512 bytes */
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
