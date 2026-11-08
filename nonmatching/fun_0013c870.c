/* NON-MATCHING best attempt: best 96.2%: only regalloc differs (best/i swapped, t0=&side->b05 reloaded bound pointer, t1 iter ptr); tried struct ptr, do-while, volatile bound */
#include "symbols.h"

extern float rand_unitFloat(void);
extern unsigned char g_9bdb53[], g_9bdb55[], g_9bdb78[];

/* FUN_0013c870 0x13c870, 272 bytes */
void FUN_0013c870(char *arg0)
{
    if ((int)(4.0f * rand_unitFloat()) == 0) {
        int off = ((*(unsigned int *)(arg0 + 0xdc) & 0xc) >> 2) * 0x248;
        int best = 0;
        int sel = g_9bdb53[off];
        int i;
        for (i = 0; i < g_9bdb55[off]; i++) {
            int v = *(short *)((char *)g_sides + off + (((unsigned char *)g_sides)[off + 0x28 + i] << 5) + 0x154);
            if (best < v) {
                best = v;
                sel = i;
            }
        }
        *(unsigned char *)(arg0 + 0x25d) = g_9bdb78[off + sel];
        *(unsigned int *)(arg0 + 0x23c) |= 0x8000;
    }
}
