/* NON-MATCHING best attempt: best 95.2%: same size; callee-saved regs allocated differently (i/j/k/offset order s0-s4 swapped) and second loop init order (v1=0 vs lui a1). Tried decl orders, indexed vs pointer walk for loop1/loop2, init order */
#include "symbols.h"

extern int g_1de42f8;
extern int g_1de42fc;
extern int g_1de4300;
extern int g_1de42e0[];
extern char *g_3d3fc0;
extern char *g_3d4000;
extern char *g_3d4040;
extern int FUN_00129e28(char *a, char *b);
extern void FUN_002099d0(void *fn, int *p);
extern void FUN_00344f50(void);
extern void FUN_003457e0(void);
extern void FUN_00344380(void);

/* FUN_00344d70 0x344D70, 480 bytes */
void FUN_00344d70(void)
{
    int j, k;
    int *p;
    int i;

    for (i = 0; i < g_1de42f8; i++) {
        g_1de42e0[i] = 2;
        for (j = 0; j < g_1de42fc; j++) {
            if (!FUN_00129e28(g_3d3fc0 + j * 0x240 + 8, g_3d4040 + i * 0x1340))
                break;
        }
        if (j < g_1de42fc)
            g_1de42e0[i]--;
        for (k = 0; k < g_1de4300; k++) {
            if (!FUN_00129e28(g_3d4000 + k * 0x240 + 8, g_3d4040 + i * 0x1340 + 0x100))
                break;
        }
        if (k < g_1de4300)
            g_1de42e0[i]--;
    }
    i = 0;
    for (p = g_1de42e0; i < g_1de42f8; i++, p++) {
        if (*p == 0) {
            FUN_002099d0((void *)FUN_00344f50, p);
            return;
        }
    }
    g_1dfbe90 = 0x36;
    FUN_00156350((int)FUN_003457e0, (SceneFn)FUN_00344380);
}
