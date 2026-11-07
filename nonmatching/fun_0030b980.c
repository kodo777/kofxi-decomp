/* NON-MATCHING best attempt: best 99.4%: assignment-in-condition 'if ((t = p[0x12C+i]) != 0)' with u8 t and src computed before the if-chain fixes the andi/v1 ordering; only a0/a1 swapped for the idx (lw 0xb0, sll) vs base (lw 0x140) temps. Tried: switch (80%), swapping addend order, float(*)[4] indexing - all identical a0/a1 swap. Next: separate idx temp declared before src, permuter */
#include "symbols.h"

extern void sceVu0CopyVector(float *v0, float *v1);

/* FUN_0030b980 0x30B980, 208 bytes */
void FUN_0030b980(void *unused, char *arg)
{
    unsigned char *p = *(unsigned char **)(arg + 0x10);
    unsigned int i;
    int *q;
    if (p[0x12F] != 0) {
        for (i = 0, q = (int *)p; i < 3; i++, q++) {
            unsigned char t;
            if ((t = p[0x12C + i]) != 0) {
                float *src;
                src = ((float (*)[4])q[0x140 / 4])[*(int *)(arg + 0xB0)];
                if (t == 1) {
                    sceVu0CopyVector((float *)(p + 0xD0), src);
                } else if (t == 2) {
                    sceVu0CopyVector((float *)(p + 0xC0), src);
                } else {
                    sceVu0CopyVector((float *)(p + 0xB0), src);
                }
            }
        }
    }
}
