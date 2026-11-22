/* NON-MATCHING best attempt: best 81.6%: same insn count; direct g_x[a1].f indexing (no pointer locals) and volatile on all five per-field arrays both give byte-identical output to the pointer-local version (ours stores 9418,9414 then lw old+9410 store; target lw old first then stores in source order, t2/t1/t0 regs). Ordering not from statement order or volatility; try permuter or a different call/arg shape (e.g. old read in a helper/inline, arg order of FUN_00321f90) */
#include "symbols.h"

typedef struct { char pad[0xD4]; unsigned short fD4; } In3235f0;
typedef struct { char pad[0x10]; In3235f0 *f10; } Obj3235f0;
typedef struct { Obj3235f0 *f; char pad[20]; } A3235f0;
typedef struct { int f; char pad[20]; } B3235f0;
typedef struct { char f; char pad[23]; } C3235f0;
typedef struct { short f; char pad[22]; } D3235f0;
typedef struct { char pad[0x12]; unsigned short f12; } R3235f0;
extern volatile A3235f0 g_1dc9410[];
extern volatile B3235f0 g_1dc9414[];
extern volatile B3235f0 g_1dc9418[];
extern volatile C3235f0 g_1dc941c[];
extern volatile D3235f0 g_1dc9424[];
extern R3235f0 *FUN_00321f90(int a, int b);

/* FUN_003235f0 0x3235F0, 224 bytes */
int FUN_003235f0(int a0, int a1, Obj3235f0 *a2, int a3)
{
    R3235f0 *r = FUN_00321f90(a0, a3);
    Obj3235f0 *old = g_1dc9410[a1].f;
    g_1dc9410[a1].f = a2;
    g_1dc9414[a1].f = a3;
    g_1dc9418[a1].f = a0;
    g_1dc941c[a1].f = 1;
    g_1dc9424[a1].f = r->f12 - 1;
    if (old != 0) {
        old->f10->fD4 |= 0x40;
        return -1;
    }
    return 0;
}
