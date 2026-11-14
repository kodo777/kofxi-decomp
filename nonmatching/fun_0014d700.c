/* NON-MATCHING best attempt: best 96.1%: pass-4 retry (95.9% in today's objdiff, which now counts D_00419F10 vs g_slots+0x4150 names as arg mismatches): 'v > 15' gives the target's slti at/bnezl; left: register choice only (target v0/fv1 and in-place andi a0 for idx, ours v1/fv0/a1). Tried f*-15.0f, (idx & 0xff)*0x4180, decl order, != 0 test | earlier: only register naming differs (ours v1/fv0/a1 vs target v0/fv1/in-place a0); tried u8 vs int param, offset var, int return, in-place cast */
#include "symbols.h"
#include "slot.h"

typedef struct { int v; char pad[0x4180 - 4]; } VolEnt;
extern void FUN_001b9d68(int, int, int);

/* FUN_0014d700 0x14D700, 208 bytes */
void FUN_0014d700(int idx, float f)
{
    int v;
    int off;
    VolEnt *e;

    if (g_settings.flags & 0x10) {
        v = (int)(-15.0f * f);
        if (v > 15) {
            v = 15;
        } else if (v < -15) {
            v = -15;
        }
        idx = (unsigned char)idx;
        off = idx * 0x4180;
        e = (VolEnt *)((char *)&g_slots[0].f4150 + off);
        if (v != e->v) {
            FUN_001b9d68(*(int *)((char *)&g_slots[0].f4 + off), 0, v);
            e->v = v;
        }
    }
}
