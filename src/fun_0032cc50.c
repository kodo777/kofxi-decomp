#include "symbols.h"

extern int g_9bd3a0;
extern char s_4045b0[];
extern int FUN_0011b970();
extern int FUN_0011c658();
extern int FUN_0011c3a8();
extern int file_findDiscEntry();
extern void FUN_001284a8();
extern void debug_printHeapFree();
extern void file_LoadBcccFileDecodeLoop();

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

/* file_LoadBcccFileReadLoop 0x32CC50, 384 bytes */
/* desc: State of the LoadBCCCFile task that waits for the read, allocates the output from the header size and starts decoding. */
void file_LoadBcccFileReadLoop(int *a0)
{
    int sp4c, sp48, sp44;
    char sp40[4];
    Obj *o;
    unsigned s0;

    o = *(Obj **)((char *)a0 + 16);
    o->v38 = o->v38 + 1;
    if (FUN_0011b970(1) == 0) {
        if (FUN_0011c658() != 0) {
            file_findDiscEntry(o->name, &sp4c, &sp48, &sp44);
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
            debug_printHeapFree();
        } else {
            o->p40 = o->p3c;
            o->p40 = o->p40 + 1;
            o->v44 = *o->p24;
            o->v48 = 0;
            o->v30 = s0;
            o->v38 = 0;
            scene_change((SceneFn)file_LoadBcccFileDecodeLoop, (int)a0);
        }
    }
}
