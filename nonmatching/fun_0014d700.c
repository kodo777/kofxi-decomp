/* NON-MATCHING best attempt: best 96.1%: only register naming differs (ours v1/fv0/a1 vs target v0/fv1/in-place a0); tried u8 vs int param, offset var, int return, in-place cast */
#include "symbols.h"

typedef struct { int v; char pad[0x4180 - 4]; } VolEnt;
extern VolEnt g_419f10[];
extern VolEnt g_415dc4[];
extern void FUN_001b9d68(int, int, int);

/* FUN_0014d700 0x14D700, 208 bytes */
void FUN_0014d700(int idx, float f)
{
    int v;
    int off;
    VolEnt *e;

    if (g_92f364 & 0x10) {
        v = (int)(-15.0f * f);
        if (v >= 16) {
            v = 15;
        } else if (v < -15) {
            v = -15;
        }
        idx = (unsigned char)idx;
        off = idx * 0x4180;
        e = (VolEnt *)((char *)g_419f10 + off);
        if (v != e->v) {
            FUN_001b9d68(*(int *)((char *)g_415dc4 + off), 0, v);
            e->v = v;
        }
    }
}
