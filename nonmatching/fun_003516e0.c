/* NON-MATCHING best attempt: best 99.9%: only stack-slot layout differs (target idx 0x38, buf2 0x48, buf1 0x68, buf3 0x88; ours buf2 0x30, buf1 0x50, idx 0x78) plus one addu operand order; tried 4 local declaration orders, out folded into buf3[7] */
#include "symbols.h"

extern void FUN_00350dc0(void);
extern void FUN_00127120(void *dst, void *src, int n);
extern int FUN_002ed460(void *p, int n);
extern int FUN_002ed2f0(void *p, int n, void *a, unsigned char *b);
extern void FUN_002099d0(void (*fn)(int));
extern void scene_LeaderSelect(int);
extern int g_1dfbe80;
extern int g_1dfbe84;
extern int g_1dfbe88;
extern char D_9BF240[];
extern char D_9E7EE0[];

/* FUN_003516e0 0x3516E0, 608 bytes */
void FUN_003516e0(void)
{
    Side *a;
    Side *b;
    unsigned char buf3[8];
    char buf1[32];
    int idx[3];
    char buf2[32];
    int i, n, t;
    int sel;
    unsigned int pos;
    int k;
    SideMember *m;

    FUN_00350dc0();
    a = &g_sides[g_9e9490];
    b = &g_sides[g_9e9488];
    if (g_1dfbe80 != 0) {
        n = 0;
        for (i = 0; i < 3; i++) {
            if (a->member[i].m05 >= 12) {
                idx[n++] = i;
            }
        }
        m = &a->member[idx[(unsigned int)g_1dfbe84 >> 4]];
        t = (unsigned char)(m->m05 - 12);
        FUN_00127120(buf1, D_9BF240 + (m->charaId << 10) + ((t << 8) + ((g_1dfbe84 & 15) << 4)) * 2, 32);
        if (FUN_002ed460(buf1, 32) != 0) {
            g_1dfbe80 = g_1dfbe80 - 1;
            g_1dfbe84 = g_1dfbe84 + 1;
        }
    }
    if (g_1dfbe88 != 0) {
        n = 0;
        for (i = 0; i < 3; i++) {
            if (b->member[i].m05 >= 12) {
                idx[n++] = i;
            }
        }
        sel = idx[(unsigned int)*(int *)&g_1dfbe8c >> 4];
        k = *(int *)&g_1dfbe8c & 15;
        if (FUN_002ed2f0(buf2, 32, buf3, &buf3[7]) != 0 && buf3[7] != g_9e9490) {
            FUN_00127120(D_9E7EE0 + (sel << 10) + (k << 5), buf2, 32);
            g_1dfbe88 = g_1dfbe88 - 1;
            *(int *)&g_1dfbe8c = *(int *)&g_1dfbe8c + 1;
        }
    }
    if (g_1dfbe80 == 0 && g_1dfbe88 == 0) {
        FUN_002099d0(scene_LeaderSelect);
    }
}
