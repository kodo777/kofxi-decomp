#include "symbols.h"

extern int g_9bd3a0;
extern char s_404590[], s_4045b0[];
extern int FUN_0011b970();
extern int FUN_0011c658();
extern void FUN_001284a8();
extern void file_findDiscEntry();
extern int FUN_0011c3a8();

typedef struct Obj {
    char pad0[4];
    char name[0x20];
    int *p24;
    int *p28;
    int pad2c;
    int v30;
    char pad34[4];
    unsigned short cnt;
} Obj;

/* file_LoadFileLoop 0x32C930, 272 bytes */
/* desc: State of the LoadFile task that waits for the disc read, retries on error and reports completion. */
void file_LoadFileLoop(int *a0)
{
    Obj *o = *(Obj **)((char *)a0 + 16);
    int sp3c, sp38, sp34;
    char sp30[4];

    o->cnt = o->cnt + 1;
    if (FUN_0011b970(1) == 0) {
        if (FUN_0011c658() != 0) {
            FUN_001284a8(s_404590, o->name);
            file_findDiscEntry(o->name, &sp3c, &sp38, &sp34);
            sp30[2] = 0;
            sp30[0] = 30;
            sp30[1] = 1;
            while (FUN_0011c3a8(sp3c, sp34, *(int *)o->p24, sp30) == 0) {
            }
        } else {
            if (o->p28 != 0) {
                *o->p28 = o->v30;
            }
            task_destroy(a0);
            if (g_9bd3a0 != 0) {
                g_9bd3a0 -= 1;
            }
            FUN_001284a8(s_4045b0, o->name, o->cnt);
        }
    }
}
