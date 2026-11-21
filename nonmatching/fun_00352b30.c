/* NON-MATCHING best attempt: best 99.2%: 12-byte element type E{u16 s[6]} for g_3d9700 (&g_3d9700[i+17], &g_3d9700[idx]) fixed x/y lh order and case4 +204 add (94.3->99.2); case5 should use named g_3d9778/g_3d970c/g_3d9718 externs (in saved attempt, not checked). Left: case0-3 ym s3/k s4 swap; case4 else loop regs (target s2 off, s0 i, s3 x). Worse: inline y-16 (no hoist), k without temp (no CSE), block-scoped j/xx in else (regs still wrong). Register-only: permuter candidate */
#include "symbols.h"

typedef struct { int pad[4]; unsigned char *p; } S352b30;
typedef struct { unsigned short s[6]; } E352b30;
extern E352b30 g_3d9700[];
extern E352b30 g_3d970c, g_3d9718, g_3d9778;
extern int g_3d9800[];
extern void FUN_00330220(void);
extern void FUN_00302ae0(E352b30 *, int, int);
extern void FUN_00302b40(E352b30 *, int, int, int, int, int, int);
extern void FUN_00302cb0(E352b30 *, int, int, int, int);
extern void FUN_00302ea0(int, int, int, int, int, int, int, int, int, int, int, int);

/* FUN_00352b30 0x352B30, 656 bytes */
void FUN_00352b30(S352b30 *a)
{
    signed char *q;
    int y, x, i, ym;
    if (g_1dde818 == 10) {
        FUN_00155ca0();
        return;
    }
    FUN_00330220();
    q = (signed char *)a->p;
    x = *(short *)(q + 2);
    y = *(short *)(q + 4);
    switch (q[0]) {
    case 0: case 1: case 2: case 3:
        i = 0;
        ym = y - 16;
        for (; i < 10; i++) {
            int k = q[0] * 10 + i;
            FUN_00302ae0(&g_3d9700[g_3d9800[g_9bec50[k]]], x, y);
            FUN_00302ea0(x, ym, -22477, 32, 32, (k % 8) * 32, (k / 8) * 32 + 192, 32, 32, 255, 0, 1);
            x += 48;
        }
        break;
    case 4:
        if (g_1dde818 == 3) {
            for (i = 0; i < 4; i++) {
                FUN_00302ae0(&g_3d9700[i + 17], x, y);
                x += 64;
            }
        } else {
            x += 128;
            for (i = 2; i < 4; i++) {
                FUN_00302ae0(&g_3d9700[i + 17], x, y);
                x += 64;
            }
        }
        break;
    case 5:
        FUN_00302ae0(&g_3d9778, x, y);
        FUN_00302cb0(g_3d9700, x, y, -22488, 160);
        FUN_00302b40(&g_3d970c, x + 32, y, -22488, 64, 32, 160);
        FUN_00302cb0(&g_3d9718, x + 96, y, -22488, 160);
        break;
    }
}
