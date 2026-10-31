/* NON-MATCHING best attempt: best 68.0%: ours 212 vs 208 bytes; target hoists a2/g_sides addr and the lbu 0x4f0 load before the andi chain and folds +0x14c after the add (a3 = sum+0x14c in bnez delay slot); tried raw offsets, unsigned v, local step temp, typed Mem/Tmr structs, SideMember indexing */
#include "symbols.h"

typedef struct { char pad[0xC]; short s0c; } Mem;
typedef struct { short cnt, reload, step; } Tmr;
typedef struct {
    char pad0[0xDC];
    unsigned int sel;
    char pad1[0x4A6 - 0xE0];
    char tmr[0x4F0 - 0x4A6 - 0x18];
    short pad2[12];
    Tmr t;
} Obj;

/* FUN_00187b50 0x187B50, 208 bytes */
void FUN_00187b50(char *arg0)
{
    unsigned int v = *(unsigned int *)(arg0 + 0xDC);
    Tmr *a2 = (Tmr *)(arg0 + 0x4A6 + 0x18);
    Mem *a3 = (Mem *)&g_sides[(v & 0xC) >> 2].member[(v & 0x30) >> 4];
    unsigned char fl = *(unsigned char *)(arg0 + 0x4F0);

    if (!(fl & 0x80) && !(g_1d4d918 & 0x10100) && a3->s0c < 0x70) {
        short t = a2->cnt - 1;
        a2->cnt = t;
        if (t < 0) {
            a2->cnt = a2->reload;
            a3->s0c = a3->s0c + a2->step;
            if (a3->s0c > 0x70) {
                a3->s0c = 0x70;
            }
        }
    }
}
