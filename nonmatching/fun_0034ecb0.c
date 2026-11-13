/* NON-MATCHING best attempt: best 97.2%: only init order of i/p/off (s4/s2/s1 inits) and a4/a5 vs t0/t1 temps + slti dest (at vs v0) differ; struct ptr base fixed load; tried decl order, n temp, int* vs struct */
#include "symbols.h"

extern void task_setOrCreate(void *, int);
extern void FUN_0020d6c0(void *dst, void *src);
extern void FUN_00343460(void *);
extern void clearBuf_1de4380(void);
extern int FUN_0034a4e0(void *);
extern void FUN_002099d0();
extern void FUN_0034e160(void);
extern void FUN_0034e790(void);
extern void FUN_0034e2b0(void);
extern void FUN_0034ef00(void);
extern int g_1de4368;
extern char *g_3d4088;
extern int g_1dedddc0[];

/* FUN_0034ecb0 0x34ECB0, 592 bytes */
void FUN_0034ecb0(void)
{
    int i;
    struct { int a; int n; } *b = (void *)g_1dedddc0;
    char *p;
    int off;
    unsigned int v;
    int a;
    int n;

    clearBuf_1de4380();
    a = b->a / 8;
    n = b->n;
    g_1de4368 = a;
    if (n != 0) {
        p = (char *)b;
        for (i = 0, off = 0; i < b->n; i++) {
            v = *(unsigned int *)(p + 0x98);
            FUN_0020d6c0(g_3d4088 + off, p + 0xC);
            FUN_00129f70(g_3d4088 + off + 0x20, p + 0xC);
            (g_3d4088 + off)[0x40] = *(int *)(p + 0x38);
            (g_3d4088 + off)[0x43] = v >> 16;
            (g_3d4088 + off)[0x41] = v >> 8;
            (g_3d4088 + off)[0x44] = v;
            *(int *)(g_3d4088 + off + 0x48) = *(int *)(p + 8);
            (g_3d4088 + off)[0x42] = FUN_0034a4e0(g_3d4088 + off);
            if (g_1dedd90 == 0) {
                (g_3d4088 + off)[0x41] = 0;
            }
            if (g_1dedd90 != 0) {
                unsigned char *q = (unsigned char *)(g_3d4088 + off) + 0x43;
                if (*q >= 100) {
                    *q = 99;
                }
            }
            p += 0xD8;
            off += 0x4C;
        }
    } else if (a < g_1de4370) {
        g_1de4370 = a;
        FUN_002099d0(FUN_0034e160, a);
        return;
    }
    g_1dfbe90 = 0;
    if (g_1de4378 < 0) {
        g_1de4378 = 0;
        if (g_1dedd90 == 0) {
            task_setOrCreate(FUN_0034e790, 1);
        } else {
            task_setOrCreate(FUN_0034e2b0, 1);
        }
        FUN_00343460(FUN_0034ef00);
    } else {
        FUN_002099d0(FUN_0034ef00);
    }
}
