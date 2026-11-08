/* NON-MATCHING best attempt: best 81.6%: same insn count; split per-field symbols g_1dc9414/18/1c/24 right, but CW schedules the old-value lw after the 9418 store and picks different regs (a4/a2 vs t2/t0); tried single struct (74.7%), pointer locals, e-pointer */
#include "symbols.h"

typedef struct { char pad[0xD4]; unsigned short fD4; } In3235f0;
typedef struct { char pad[0x10]; In3235f0 *f10; } Obj3235f0;
typedef struct { Obj3235f0 *f; char pad[20]; } A3235f0;
typedef struct { int f; char pad[20]; } B3235f0;
typedef struct { char f; char pad[23]; } C3235f0;
typedef struct { short f; char pad[22]; } D3235f0;
typedef struct { char pad[0x12]; unsigned short f12; } R3235f0;
extern A3235f0 g_1dc9410[];
extern B3235f0 g_1dc9414[];
extern B3235f0 g_1dc9418[];
extern C3235f0 g_1dc941c[];
extern D3235f0 g_1dc9424[];
extern R3235f0 *FUN_00321f90(int a, int b);

/* FUN_003235f0 0x3235F0, 224 bytes */
int FUN_003235f0(int a0, int a1, Obj3235f0 *a2, int a3)
{
    R3235f0 *r = FUN_00321f90(a0, a3);
    A3235f0 *e = &g_1dc9410[a1];
    Obj3235f0 *old = e->f;
    B3235f0 *p4 = &g_1dc9414[a1];
    B3235f0 *p8 = &g_1dc9418[a1];
    C3235f0 *pc = &g_1dc941c[a1];
    D3235f0 *p14 = &g_1dc9424[a1];
    e->f = a2;
    p4->f = a3;
    p8->f = a0;
    pc->f = 1;
    p14->f = r->f12 - 1;
    if (old != 0) {
        old->f10->fD4 |= 0x40;
        return -1;
    }
    return 0;
}
