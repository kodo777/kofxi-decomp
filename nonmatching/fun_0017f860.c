/* NON-MATCHING best attempt: best 96.0%: search compares fixed by casting the loaded field instead of the param ((Owner *)g_9bb860[i].b == o; swapping == operands or continue-chains did nothing). Remaining: new-entry store block, ours stores o (g_9bb864) before a (g_9bb860) and hoists lui/addiu g_9bb868 two slots early, whatever the source order; tried store reorder, pointer-typed members for 864/868, (ObjDC **) view of g_9bb860[i].a. Untried: separate 860 store via temp pointer, i as unsigned char, computing &g_9bb860[i] once */
#include "symbols.h"

typedef struct { char pad[0xdc]; int flags; } ObjDC;
typedef struct { char pad[0x518]; ObjDC *p518; ObjDC *p51c; } Owner;
typedef struct { int w; char pad[20]; } W24;
typedef struct { unsigned short w; char pad[22]; } H24;
typedef struct { Owner *w; char pad[20]; } O24;
typedef struct { ObjDC *w; char pad[20]; } P24;
extern O24 g_9bb864[];
extern P24 g_9bb868[];
extern W24 g_9bb86c[], g_9bb870[];
extern H24 g_9bb874[];
extern ObjDC *FUN_00189fe0(int);
extern int FUN_0017f730(ObjDC *);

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
                a = FUN_00189fe0(fl);
                o->p518 = a;
            }
            if (FUN_0017f730(a))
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
            *(ObjDC **)&g_9bb860[i].a = a;
            g_9bb864[i].w = o;
            g_9bb868[i].w = b;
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
