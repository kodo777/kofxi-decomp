#include "symbols.h"

extern int g_9bd3a0;
extern int FUN_0011c188();
extern int FUN_0011c3a8();
extern int FUN_001a4270();
extern void FUN_0032c930();

#pragma pack(1)
typedef struct { char pad; int v; } Unal;
#pragma pack()

typedef struct Obj {
    char pad0[4];
    char name[0x20];
    int *p24;
    int *p28;
    unsigned char t2c;
    char pad2d[3];
    int v30;
    int v34;
    short v38;
} Obj;

/* FUN_0032ca40 0x32CA40, 352 bytes */
void FUN_0032ca40(int *a0)
{
    Obj *o;
    int sp5c, sp58, sp54;
    char sp50[4];
    int sz, blk;

    if (g_9bd3a0 == 0) {
        if (FUN_0011c188(1) != 6) {
            o = *(Obj **)((char *)a0 + 16);
            if (FUN_001a4270(o->name, &sp5c, &sp58, &sp54) < 0) {
                ((Unal *)0)->v = 1;
            }
            o->v30 = sp54;
            o->v34 = 0;
            sz = o->v30 << 11;
            switch (o->t2c) {
            case 0:
                if (*o->p24 != 0) {
                    pool_freeBlockCoalesce(*o->p24);
                    *o->p24 = 0;
                }
                blk = heap_allocFirstFit64(sz);
                if (blk == 0) {
                    return;
                }
                break;
            case 1:
                blk = *o->p24;
                break;
            default:
                break;
            }
            g_9bd3a0 += 1;
            sp50[0] = 30;
            sp50[1] = 1;
            sp50[2] = 0;
            o->v38 = 0;
            *o->p24 = blk;
            while (FUN_0011c3a8(sp5c, sp54, blk, sp50) == 0) {
            }
            scene_change((SceneFn)FUN_0032c930, (int)a0);
        }
    }
}
