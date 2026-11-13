/* NON-MATCHING best attempt: best 94.3%: switch/jump table ok; case0-3 loop has ym(s3)/k(s4) s-reg swap (ym hoist), x/y lh load order (+4 first) not reproduced, case4 loop s-reg/strength-reduction differs (target s2 offset, s0 i, s3 x); tried decl orders, i=0 split, block-scoped k */
#include "symbols.h"

typedef struct { int pad[4]; unsigned char *p; } S352b30;
extern unsigned short g_3d9700[];
extern unsigned short g_3d970c[];
extern unsigned short g_3d9718[];
extern unsigned short g_3d9778[];
extern int g_3d9800[];
extern void FUN_00330220(void);
extern void FUN_00302ae0(unsigned short *, int, int);
extern void FUN_00302b40(unsigned short *, int, int, int, int, int, int);
extern void FUN_00302cb0(unsigned short *, int, int, int, int);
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
    y = *(short *)(q + 4);
    x = *(short *)(q + 2);
    switch (q[0]) {
    case 0: case 1: case 2: case 3:
        i = 0;
        ym = y - 16;
        for (; i < 10; i++) {
            int k = q[0] * 10 + i;
            FUN_00302ae0((unsigned short *)((char *)g_3d9700 + g_3d9800[g_9bec50[k]] * 12), x, y);
            FUN_00302ea0(x, ym, -22477, 32, 32, (k % 8) * 32, (k / 8) * 32 + 192, 32, 32, 255, 0, 1);
            x += 48;
        }
        break;
    case 4:
        if (g_1dde818 == 3) {
            for (i = 0; i < 4; i++) {
                FUN_00302ae0((unsigned short *)((char *)g_3d9700 + (i * 12 + 204)), x, y);
                x += 64;
            }
        } else {
            x += 128;
            for (i = 2; i < 4; i++) {
                FUN_00302ae0((unsigned short *)((char *)g_3d9700 + (i * 12 + 204)), x, y);
                x += 64;
            }
        }
        break;
    case 5:
        FUN_00302ae0(g_3d9778, x, y);
        FUN_00302cb0(g_3d9700, x, y, -22488, 160);
        FUN_00302b40(g_3d970c, x + 32, y, -22488, 64, 32, 160);
        FUN_00302cb0(g_3d9718, x + 96, y, -22488, 160);
        break;
    }
}
