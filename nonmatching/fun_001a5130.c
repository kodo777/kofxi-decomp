/* NON-MATCHING best attempt: best 86.9%: one struct view ((Slot9{used,head}*)g_9eb8a0)[i] keeps &slot[i] in s2 across the call (target: two symbols, v1=g_9eb8a0+i*8 for used, s2=g_9eb8a4+i*8 before jal; ours 172 vs 184 bytes, i in a2 not a3, a1/size s-reg swap); split char-offset used + g_9eb8a4[i].head (with or without int **h temp before the store) = 70.7%, CSEs i*8 in s0 and computes the head address after the call */
#include "symbols.h"

typedef struct { int used; int *head; } Slot9;
#define SLOTS ((Slot9 *)g_9eb8a0)

/* FUN_001a5130 0x1A5130 */
void FUN_001a5130(int *id, int a1, unsigned size)
{
    int i = 0;
    int *p;

    if (size & 0x3f)
        size = (size + 0x40) & ~0x3f;
    for (; i < 10; i++) {
        if (SLOTS[i].used == 0) {
            SLOTS[i].used = 1;
            *id = i;
            p = SLOTS[i].head = pool_allocSlot9eb900();
            p[0] = 0;
            p[1] = 0;
            p[2] = a1;
            p[3] = 1;
            p[4] = size;
            return;
        }
    }
}
