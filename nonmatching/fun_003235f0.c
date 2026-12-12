/* NON-MATCHING best attempt: best 81.6%: parked retry 3 attempts, all byte-identical to before: char-typed bases with shared byte offset (*(T*)(g+off)); volatile pointer casts at every access (so CW volatility does not order these); locals declared old-first with a pointer local. Ours always keeps the a4 (r8) offset and sinks lw old after the 9418/9414 stores; target uses t2/t1/t0 (r14..r12) and loads old first. The r8-r11 avoidance hints at a different function/call shape (more params, or an inline helper), not access form; optsweep pragmas gave no gain earlier. Next: permuter */
#include "symbols.h"

typedef struct { char pad[0xD4]; unsigned short fD4; } In3235f0;
typedef struct { char pad[0x10]; In3235f0 *f10; } Obj3235f0;
typedef struct { char pad[0x12]; unsigned short f12; } R3235f0;
extern char g_1dc9410[];
extern char g_1dc9414[];
extern char g_1dc9418[];
extern char g_1dc941c[];
extern char g_1dc9424[];
extern R3235f0 *director_getCtrlSlot(int a, int b);

/* director_registerSprite 0x3235F0, 224 bytes */
int director_registerSprite(int a0, int a1, Obj3235f0 *a2, int a3)
{
    Obj3235f0 *old;
    Obj3235f0 **p;
    int off;
    R3235f0 *r;
    r = director_getCtrlSlot(a0, a3);
    off = a1 * 24;
    p = (Obj3235f0 **)(g_1dc9410 + off);
    old = *p;
    *p = a2;
    *(int *)(g_1dc9414 + off) = a3;
    *(int *)(g_1dc9418 + off) = a0;
    *(char *)(g_1dc941c + off) = 1;
    *(short *)(g_1dc9424 + off) = r->f12 - 1;
    if (old != 0) {
        old->f10->fD4 |= 0x40;
        return -1;
    }
    return 0;
}
