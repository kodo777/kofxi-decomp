/* NON-MATCHING best attempt: best 98.5%: only s0/s1 swap (obj ptr vs size local); decl order, register, unsigned, if/else order tried */
#include "symbols.h"

extern int g_9bd3a0;
extern char s_4045b0[];
extern int FUN_0011b970();
extern int FUN_0011c658();
extern int FUN_0011c3a8();
extern int FUN_001a4270();
extern void FUN_001284a8();
extern void FUN_001a58d0();
extern void FUN_0032cba0();

typedef struct Obj {
    char pad0[4];
    char name[0x20];
    int *p24;
    int *p28;
    unsigned char t2c;
    char pad2d[3];
    int v30;
    int v34;
    unsigned short v38;
    int *p3c;
    int *p40;
    int v44;
    char v48;
} Obj;

/* FUN_0032cc50 0x32CC50, 384 bytes */
void FUN_0032cc50(int *a0)
{
    int sp4c, sp48, sp44;
    char sp40[4];
    Obj *o;
    unsigned s0;

    o = *(Obj **)((char *)a0 + 16);
    o->v38 = o->v38 + 1;
    if (FUN_0011b970(1) == 0) {
        if (FUN_0011c658() != 0) {
            FUN_001a4270(o->name, &sp4c, &sp48, &sp44);
            sp40[0] = 30;
            sp40[1] = 1;
            sp40[2] = 0;
            while (FUN_0011c3a8(sp4c, sp44, o->p3c, sp40) == 0) {
            }
            return;
        }
        if (g_9bd3a0 != 0) {
            g_9bd3a0 -= 1;
        }
        FUN_001284a8(s_4045b0, o->name, o->v38);
        s0 = *o->p3c;
        if ((s0 & 0x7ff) != 0) {
            s0 = (s0 & ~0x7ff) + 0x800;
        }
        switch (o->t2c) {
        case 0:
            *o->p24 = heap_allocFirstFit64(s0);
            break;
        case 1:
            break;
        }
        if (*o->p24 == 0) {
            FUN_001a58d0();
        } else {
            o->p40 = o->p3c;
            o->p40 = o->p40 + 1;
            o->v44 = *o->p24;
            o->v48 = 0;
            o->v30 = s0;
            o->v38 = 0;
            scene_change((SceneFn)FUN_0032cba0, (int)a0);
        }
    }
}
