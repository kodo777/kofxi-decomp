/* NON-MATCHING best attempt: best 99.9% (seed; saved code is 98.6% objdiff but structurally closer): int *p = w.idx; n = 0; for (i = 0, p = w.idx; ...) p[n++] = i; fixes the idx base (addiu sp,0x38 + sw 0(v1)) and loop 2 is now exact. Remaining: loop 1 schedules addiu v1,sp,0x38 before move a0,t0 (target after), and addu v0,a4,v0 operand order at &a->member[idx]. Tried: *p++ form (right base, wrong regs), m pointer walk (98.1%), p decl before i (worse), p=w.idx before n=0 (97.3%). Next: different init order only in loop 1 (p = w.idx after loop-1 setup of a, e.g. compute a after p), or m = a->member + w.idx[..] with a temp for a->member */
#include "symbols.h"

extern void net_tickTimeout(void);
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
    struct {
        int pad[2];
        int idx[4];
        char buf2[32];
        char buf1[32];
        unsigned char buf3[8];
    } w;
    int *p;
    int i, n, t;
    int sel;
    int k;
    SideMember *m;

    net_tickTimeout();
    a = &g_sides[g_9e9490];
    b = &g_sides[g_9e9488];
    if (g_1dfbe80 != 0) {
        n = 0;
        for (i = 0, p = w.idx; i < 3; i++) {
            if (a->member[i].m05 >= 12) {
                p[n++] = i;
            }
        }
        m = &a->member[w.idx[(unsigned int)g_1dfbe84 >> 4]];
        t = (unsigned char)(m->m05 - 12);
        FUN_00127120(w.buf1, D_9BF240 + (m->charaId << 10) + ((t << 8) + ((g_1dfbe84 & 15) << 4)) * 2, 32);
        if (FUN_002ed460(w.buf1, 32) != 0) {
            g_1dfbe80 = g_1dfbe80 - 1;
            g_1dfbe84 = g_1dfbe84 + 1;
        }
    }
    if (g_1dfbe88 != 0) {
        n = 0;
        for (i = 0, p = w.idx; i < 3; i++) {
            if (b->member[i].m05 >= 12) {
                p[n++] = i;
            }
        }
        sel = w.idx[(unsigned int)*(int *)&g_1dfbe8c >> 4];
        k = *(int *)&g_1dfbe8c & 15;
        if (FUN_002ed2f0(w.buf2, 32, w.buf3, &w.buf3[7]) != 0 && w.buf3[7] != g_9e9490) {
            FUN_00127120(D_9E7EE0 + (sel << 10) + (k << 5), w.buf2, 32);
            g_1dfbe88 = g_1dfbe88 - 1;
            *(int *)&g_1dfbe8c = *(int *)&g_1dfbe8c + 1;
        }
    }
    if (g_1dfbe80 == 0 && g_1dfbe88 == 0) {
        FUN_002099d0(scene_LeaderSelect);
    }
}
