/* NON-MATCHING best attempt: best 97.5%: only the entry branch differs (target beqzl v1 to epilogue with ld ra in delay slot, ours beqz+nop); regs fixed via int idx=(short)call; tried early-return, while(1)/break, p local, cond flips */
#include "symbols.h"

extern int g_9bad78;
extern int g_9ba380[];
extern short FUN_00177350(int);
extern void FUN_001775a0(int);
extern void FUN_001a51f0(int *, int *, unsigned *);

/* FUN_00177420 0x177420, 192 bytes */
void FUN_00177420(void)
{
    int a;
    unsigned b;
    int idx;
    int s0;

    if (g_9baf68 == 0) return;
    s0 = *(short *)(g_9baf68 + 4);
    while (1) {
        idx = (short)FUN_00177350(s0);
        if (idx < 0) return;
        g_9ba380[idx] = FUN_0032c8b0(0, idx + 1);
        FUN_001a51f0(&g_9bad78, &a, &b);
        if (**(unsigned **)&g_9ba380[idx] > b) {
            g_9ba380[idx] = 0;
            return;
        }
        FUN_001775a0(idx);
    }
}
