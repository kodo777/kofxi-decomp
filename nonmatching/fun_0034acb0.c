/* NON-MATCHING best attempt: best 98.2%: tail memset base/offset regalloc (base in a0 vs v1, idx in v1 vs a0) and g_3d4098+s1 operand order (addu v0,s1,v0); tried branch order, off/base order, hoisting call out of branch */
#include "symbols.h"

extern unsigned short FUN_0034a8a0(void *a, void *b, int c);
extern void FUN_001a48c0(int a);
extern void FUN_002099d0(void *p);
extern void task_setOrCreate(void *, int);
extern void D_343FF0(void);
extern void D_344000(void);
extern void FUN_0034b030(void);
extern void FUN_0034aec0(void);
extern volatile unsigned short g_1dfbe94;
extern unsigned short g_1dfbe96;

/* FUN_0034acb0 0x34ACB0, 528 bytes */
void FUN_0034acb0(void)
{
    int s0, idx, s1;
    unsigned char *p;
    char *base;
    int off;
    s0 = (g_1de4378 + 20) / 20;
    g_1dfbe96 = 0;
    idx = g_1de4378 % 20;
    if (s0 == 2) {
        s1 = idx * 34;
        g_1dfbe94 = FUN_0034a8a0(g_9bece0, g_3d4098 + s1 + 2, g_1de4378);
    } else {
        s1 = idx * 34;
        g_1dfbe94 = FUN_0034a8a0(g_9bef90, g_3d4098 + s1 + 2, g_1de4378);
    }
    if (g_1dfbe94 == 0xFF) {
        if (s0 == 2) {
            FUN_001a48c0(0x43);
        } else {
            FUN_001a48c0(0x42);
        }
        task_setOrCreate(D_343FF0, 1);
        FUN_002099d0(FUN_0034b030);
        return;
    }
    p = (unsigned char *)(g_3d4098 + s1) + 1;
    if (s0 & p[0]) {
        p[0] ^= s0;
        if (s0 == 2) {
            base = (char *)g_9bece0;
            off = g_1dfbe94 * 34;
        } else {
            base = (char *)g_9bef90;
            off = g_1dfbe94 * 34;
        }
        FUN_001272d8(base + off, 0xFF, 0x20);
    } else {
        if (s0 == 2) {
            FUN_001a48c0(0x41);
        } else {
            FUN_001a48c0(0x40);
        }
        g_1dfbe96 = g_1de4378;
        g_1de4378 = 1;
        task_setOrCreate(D_344000, 1);
        FUN_002099d0(FUN_0034aec0);
    }
}
