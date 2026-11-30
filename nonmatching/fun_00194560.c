/* NON-MATCHING best attempt: best 93.8% (saved, pre-pragma); pragma path: optsweep opt_returnloopdepthinstatementvalue on + no_branch_likely on around the saved code gives same length (1000 bytes) at 87.7% objdiff (no beqzl left; remaining: a+0x350 hoisted into s1 instead of addiu a1,s3,0x350 per call, frame 0x190 vs 0x180 = one extra saved reg, lhu g_9bd198 reload slot, g_sides/lui scheduling in 3rd loop). Adding opt_loop_invariants off + explicit Rec *r=&rec[sa][sl] in outer loop: worse 83.5%, 984 bytes. Next: the two pragmas plus a non-hoistable spelling of a+0x350 (struct member, via g_9bd0c0), or permuter on the pragma version */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define actor_tryRecordCatch FUN_001941f0_shared_h
#define actor_resolveMutualCatch FUN_001944e0_shared_h
#define actor_testBoxOverlap FUN_00196ae0_shared_h
#define Task Task_shared_h
#include "symbols.h"
#undef actor_tryRecordCatch
#undef actor_resolveMutualCatch
#undef actor_testBoxOverlap
#undef Task

typedef struct Rec {
    unsigned char f0, f1, p2[2];
    unsigned char b4, b5, b6, b7;
    int i8;
    int pc;
    unsigned char b10, b11, p12[2];
    unsigned char b14, b15, b16, b17;
    int i18;
    int p1c;
    unsigned char b20, b21, p22[4];
    unsigned char side, slot;
} Rec;

typedef struct Act {
    char pad0[0x8c];
    unsigned char b8c;
    float f90;
    float f94;
    char pad98[0x44];
    unsigned int idDC;
    char padE0[0x2ae];
    unsigned char b38e[0x10];
    unsigned char b39e, b39f;
} Act;

typedef struct Dst {
    char pad[0x35c];
    unsigned char b35c, b35d, b35e, b35f;
    int i360;
    void *p364;
    unsigned char b368, b369;
    char pad36a[2];
    unsigned char b36c, b36d, b36e, b36f;
    int i370;
    void *p374;
    unsigned char b378, b379;
} Dst;

typedef struct Task { char pad[0x10]; Dst *data; } Task;

extern void *g_9bd0c0;
extern float g_9bd0d0;
extern float g_9bd0d8;
extern unsigned char g_9bd0e8;
extern void *g_9bd140;
extern unsigned char *g_9bd148;
extern float g_9bd150;
extern float g_9bd158;
extern unsigned char g_9bd168;

extern int actor_tryRecordCatch(void *a, void *b, Rec *c, int d);
extern int actor_resolveMutualCatch(Rec *a, Rec *b, Rec *c);
extern int actor_testBoxOverlap(void *a, void *b, int c);

#define N ((unsigned short)g_9bd198)

#pragma push
#pragma opt_returnloopdepthinstatementvalue on
#pragma no_branch_likely on
/* FUN_00194560 0x194560, 1008 bytes */
void FUN_00194560(void)
{
    Rec rec[2][3];
    int i, j, k;
    Rec *p;
    Rec *q;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            rec[i][j].f0 = 0;
            rec[i][j].side = 0;
            rec[i][j].slot = 0;
        }
    }
    for (i = 0; i < N; i++) {
        Act *a = (Act *)g_9bd1a0[i * 2];
        unsigned char sa, sl;
        sa = (a->idDC & 0xc) >> 2;
        sl = (a->idDC & 0x30) >> 4;
        g_9bd0c8 = (void *)((char *)a + 0x314);
        g_9bd0c0 = a;
        g_9bd0e8 = a->b8c;
        g_9bd0d8 = a->f90;
        g_9bd0d0 = a->f94;
        for (j = 0; j < N; j++) {
            Act *b = (Act *)g_9bd1a0[j * 2];
            unsigned char sb = (b->idDC & 0xc) >> 2;
            if (sb != sa) {
                g_9bd148 = (unsigned char *)b + 0x314;
                g_9bd140 = b;
                g_9bd168 = b->b8c;
                g_9bd158 = b->f90;
                g_9bd150 = b->f94;
                if (b->b39f & b->b39e & 0x10) {
                    if (actor_testBoxOverlap((char *)b + 0x33c, (char *)a + 0x350, *(short *)((char *)g_9bd0c8 + 0x88)) == 0)
                        actor_tryRecordCatch(b, a, &rec[sa][sl], 4);
                }
                if (g_9bd148[0x8b] & g_9bd148[0x8a] & 0x20) {
                    if (actor_testBoxOverlap((char *)b + 0x346, (char *)a + 0x350, *(short *)((char *)g_9bd0c8 + 0x88)) == 0)
                        actor_tryRecordCatch(b, a, &rec[sa][sl], 5);
                }
            }
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            p = &rec[i][j];
            if (p->f0) {
                q = &rec[p->side][p->slot];
                if (q->f0) {
                    if (actor_resolveMutualCatch(p, q, &rec[q->side][q->slot]))
                        break;
                }
                {
                    Dst *d = ((Task *)g_sides[i].memberPtr[j])->data;
                    Dst *e = ((Task *)g_sides[p->side].memberPtr[p->slot])->data;
                    d->b36c = p->b14;
                    d->b36d = p->b15;
                    d->b36e = p->b16;
                    d->b36f = p->b17;
                    d->i370 = p->i18;
                    d->p374 = e;
                    d->b378 = p->b20;
                    d->b379 = p->b21;
                    e->b35c = p->b4;
                    e->b35d = p->b5;
                    e->b35e = p->b6;
                    e->b35f = p->b7;
                    e->i360 = p->i8;
                    e->p364 = d;
                    e->b368 = p->b10;
                    e->b369 = p->b11;
                    g_9bd198 = 0;
                }
            }
        }
    }
}
#pragma pop
