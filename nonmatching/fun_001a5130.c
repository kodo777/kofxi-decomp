/* NON-MATCHING best attempt: best 95.3%: whole function under #pragma opt_propagation off + do{}while(i<10) (no pre-test) + block-local int **h=&g_9eb8a4[i].head before *id=i: all registers and the found branch match (colouring rule satisfied). Only the strength-reduced loop pointer's start breaks: ours a1=g_9eb8a0+(i<<3) (sll+addu, 192 vs 184 bytes) because propagation off hides i==0; target a1=&g_9eb8a0. This is not a colouring difference; it is induction-variable init under propagation off. Tried: pragma only on a static inline helper = 70.7% (not applied to the inlined copy); i=0 just before do = 91.0%. Next: a source shape that keeps h unsubstituted with propagation ON (e.g. volatile/asm-free h tricks, opt_dead_assignments/opt_lifetimes off), or a pointer loop var initialised to g_9eb8a0 alongside i. */
/* NON-MATCHING best attempt: best 95.3%: whole function under opt_propagation off + do/while (no pre-test) + block-local int **h = &g_9eb8a4[i].head before *id=i. Every register and the found branch match; only the loop pointer start differs: ours a1 = g_9eb8a0 + (i<<3) (sll+addu, +8 bytes) because propagation off hides i==0 from strength reduction; target a1 = &g_9eb8a0. Tried: branch in a static inline helper with the pragma only there = 70.7% (the pragma does not apply to the inlined copy); i = 0 just before the do = 91.0% (i's li moves down as well). */
#include "symbols.h"

typedef struct { int *head; int pad; } Head9;
typedef struct { int used; int pad; } Used9;
extern Head9 g_9eb8a4[];

#pragma push
#pragma opt_propagation off
/* FUN_001a5130 0x1A5130 */
void FUN_001a5130(int *id, int a1, unsigned size)
{
    int i = 0;
    int *p;

    if (size & 0x3f)
        size = (size + 0x40) & ~0x3f;
    do {
        if (((Used9 *)g_9eb8a0)[i].used == 0) {
            int **h;
            ((Used9 *)g_9eb8a0)[i].used = 1;
            h = &g_9eb8a4[i].head;
            *id = i;
            p = *h = pool_allocSlot9eb900();
            p[0] = 0;
            p[1] = 0;
            p[2] = a1;
            p[3] = 1;
            p[4] = size;
            return;
        }
        i++;
    } while (i < 10);
}
#pragma pop
