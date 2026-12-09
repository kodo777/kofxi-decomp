/* NON-MATCHING best attempt: best 99.6%: SOLVED e-index add order with e=(HEnt *)((char *)s->e + s->idx*(int)sizeof(HEnt)) (gives addu a1,a1,s1). Only diff left: before gfx_copySpriteWorkChecked ours hoists lw a0,0xdc(s2) above sw v0,0x40(s2) (target loads it after the 0x40/0x44 copies, after lhu a1,0xea). Tried with no change: temps h/w for args (both orders), ((int *)(q+0x40))[0/1] copies, int-cast first arg; 8-byte struct copy gives lwc1 (98.6%). Only one instruction misplaced: permuter candidate. Earlier: nested copy loop, (unsigned char) OR casts, for(i=0,c=p,d=q;...) as before. */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define gfx_nextObjDepth FUN_0012f9c0_shared_h
#define actor_initAnimWork FUN_0015ed70_shared_h
#define aft_ghostTask FUN_00162940_shared_h
#define FUN_00162b30 FUN_00162b30_shared_h
#define aft_ghostFadeTask FUN_00162c20_shared_h
#define aft_ghostTrailTask FUN_00162de0_shared_h
#define actor_copySpriteLayer FUN_00173b90_shared_h
#define gfx_setSpriteCornerColors FUN_00305060_shared_h
#define task_create task_create_shared_h
#include "symbols.h"
#undef gfx_nextObjDepth
#undef actor_initAnimWork
#undef aft_ghostTask
#undef FUN_00162b30
#undef aft_ghostFadeTask
#undef aft_ghostTrailTask
#undef actor_copySpriteLayer
#undef gfx_setSpriteCornerColors
#undef task_create

typedef struct HEnt {
    unsigned flags;
    short x, y;
    unsigned short z;
    unsigned char w;
    char pad;
} HEnt;

typedef struct HSt {
    char pad0[4];
    unsigned short mode;
    unsigned short h6;
    unsigned short cnt;
    unsigned short lim;
    unsigned short hc;
    unsigned short he;
    unsigned char flg;
    char pad11;
    short idx;
    unsigned short h14;
    HEnt e[74];
} HSt;

typedef struct B5{ unsigned char b[5]; } B5;
typedef struct HTask { char pad[16]; unsigned char *data; } HTask;

extern char s_3dd420[];
extern HTask *task_create(void (*fn)(void), char *name, int a, int b, void *c);
extern unsigned char *side_getMemberActor(int a);
extern void actor_initCommonWork(int a, int b, void *p);
extern void actor_initAnimWork(void *p);
extern float gfx_nextObjDepth(unsigned a, unsigned char b);
extern void gfx_copySpriteWorkChecked(unsigned a, unsigned short b, void *c, void *d);
extern void gfx_setSpriteCornerColors(void *a, int b, int c);
extern void array_setS16(short *arr, int idx, short val);
extern void actor_resetHitWork(void *p);
extern void actor_copySpriteLayer(void *a, void *b);
extern void actor_runVectorOp(int a, int b, int c, int d, void *out);
extern void aft_ghostTask(void);
extern void aft_ghostBlinkTask(void);
extern void FUN_00162b30(void);
extern void aft_ghostFadeTask(void);
extern void aft_ghostTrailTask(void);

/* FUN_00162070 0x162070, 2256 bytes
 * 99.6%. Solved: e = (HEnt *)((char *)s->e + s->idx * (int)sizeof(HEnt)) gives target addu a1,a1,s1.
 * Left: before gfx_copySpriteWorkChecked ours hoists lw a0,0xdc(s2) above sw v0,0x40(s2); target loads it after
 * the 0x40/0x44 copies (after lhu a1). Tried: temps for h/w (either order), 8-byte struct copy (lwc1, worse),
 * ((int *)(q+0x40))[0/1], int-cast first arg: no change. */
void FUN_00162070(char *a0)
{
    HSt *s = *(HSt **)(a0 + 16);
    unsigned char *p;
    HTask *t = 0;
    unsigned char *q;
    unsigned char *r;
    int i;
    int k;
    short v;

    p = side_getMemberActor(*(int *)s);
    if (!p)
        return;
    if (*(unsigned *)(p + 0x498) & 0x20000000)
        s->flg &= 0xfe;
    for (i = 0; i < 74; i++) {
        s->e[i].x += g_9b4510;
        s->e[i].y += g_9b4508;
    }
    if (!(*(unsigned *)(p + 0x270) & 0x3000)) {
        HEnt *e = (HEnt *)((char *)s->e + s->idx * (int)sizeof(HEnt));
        v = s->idx + 1;
        e->x = *(short *)p;
        e->y = *(short *)(p + 2);
        e->z = *(unsigned short *)(p + 0x274);
        e->w = *(unsigned char *)(p + 0x8c);
        e->flags = *(unsigned *)(p + 0x270);
        if (v == 37) {
            for (i = 37; i < 74; i++)
                s->e[i].z = 0xffff;
        } else if (v >= 74) {
            v = 0;
            for (i = 0; i < 37; i++)
                s->e[i].z = 0xffff;
        }
        s->idx = v;
        s->hc++;
    }
    if (!(*(unsigned *)(p + 0x498) & 0x200) && !(*(unsigned *)(p + 0x498) & 0x20000000))
        return;
    if (*(unsigned *)(p + 0x270) & 0x3000)
        return;
    if (s->cnt == 0) {
        switch (s->mode) {
        case 0: t = task_create(aft_ghostTask, s_3dd420, 54, 1548, a0); break;
        case 1: t = task_create(aft_ghostBlinkTask, s_3dd420, 54, 1548, a0); break;
        case 2: t = task_create(FUN_00162b30, s_3dd420, 54, 1548, a0); break;
        case 3: t = task_create(aft_ghostFadeTask, s_3dd420, 54, 1548, a0); break;
        case 4:
            if (s->h14 < 2)
                t = task_create(aft_ghostTrailTask, s_3dd420, 54, 1548, a0);
            break;
        }
        if (t) {
            s->h14++;
            q = t->data;
            *(HTask **)(q + 0x5dc) = t;
            actor_initCommonWork((*(unsigned *)(p + 0xdc) & 0x3f) | 0x100000, *(unsigned short *)(p + 0xea), q);
            r = q + 0x268;
            actor_initAnimWork(r);
            for (i = 0; i < 10; i += 5) {
                for (k = 0; k < 5; k++)
                    r[22 + i + k] = p[0x27e + i + k];
            }
            *(float *)(q + 0x90) = *(float *)(p + 0x90);
            *(float *)(q + 0x94) = *(float *)(p + 0x94);
            *(unsigned char *)(q + 0x8c) = *(unsigned char *)(p + 0x8c);
            k = *(unsigned *)(p + 0xe4) & 0x3f;
            *(unsigned *)(q + 0xe4) = k;
            *(unsigned *)(q + 0xe4) = k | 0x100000;
            *(short *)q = *(short *)p;
            *(short *)(q + 2) = *(short *)(p + 2);
            *(int *)(q + 0x48) = 0;
            *(int *)(q + 0x4c) = 0;
            switch (s->mode) {
            case 0:
            case 1:
            case 2:
            case 3: *(unsigned char *)(q + 8) = 7; break;
            case 4: *(unsigned char *)(q + 8) = 1; break;
            }
            *(float *)(q + 4) = gfx_nextObjDepth(*(unsigned *)(q + 0xdc), *(unsigned char *)(q + 8));
            *(int *)(q + 0x40) = *(int *)(p + 0x40);
            *(int *)(q + 0x44) = *(int *)(p + 0x44);
            gfx_copySpriteWorkChecked(*(unsigned *)(q + 0xdc), *(unsigned short *)(q + 0xea), q + 0x9c, p + 0x9c);
            gfx_setSpriteCornerColors(q + 0x9c, -1, 0);
            *(unsigned char *)(q + 0x298) = *(unsigned char *)(p + 0x298);
            if (s->mode == 1)
                *(unsigned char *)(q + 0x298) += 4;
            switch (s->he) {
            case 0: array_setS16((short *)(q + 0x28c), 1, 0); break;
            case 1: array_setS16((short *)(q + 0x28c), 1, 1); break;
            case 2: array_setS16((short *)(q + 0x28c), 1, 30); break;
            }
            actor_resetHitWork(q);
            if (s->flg & 2) {
                unsigned char *c;
                unsigned char *d;
                for (i = 0, c = p, d = q; i < 4; i++) {
                    d[0x318] = c[0x318];
                    d[0x319] = c[0x319];
                    d[0x31a] = c[0x31a];
                    d[0x319] = c[0x319];
                    *(short *)(d + 0x314) = *(short *)(c + 0x314);
                    *(short *)(d + 0x316) = *(short *)(c + 0x316);
                    d[0x31b] = c[0x31b];
                    d[0x31c] = c[0x31c];
                    c += 10;
                    d += 10;
                }
                q[0x39e] = r[0x1d] & 0x3f;
                q[0x39e] = q[0x39e] | (unsigned char)(r[0x1b] & 0xc0);
                q[0x3a1] = (r[0x1b] >> 6) & 3;
                q[0x3a1] = q[0x3a1] | (unsigned char)((r[0x1e] >> 4) & 0xc);
                q[0x3a0] = r[0x18];
                q[0x3a2] = r[0x1b] & 0xf;
                *(unsigned short *)(q + 0x3a4) |= 8;
                q[0x39f] |= 0x3f;
            }
            *(unsigned short *)(q + 0x266) = s->h6;
            for (i = 0; i < 3; i++) {
                actor_copySpriteLayer(q + 0x29c + i * 40, p + 0x29c + i * 40);
                switch (s->mode) {
                case 0: actor_runVectorOp(1, 0, 0, 0, q + 0x2b4 + i * 40); break;
                case 1: actor_runVectorOp(2, 0, 0, 0, q + 0x2b4 + i * 40); break;
                case 2: actor_runVectorOp(3, 0, 0, 0, q + 0x2b4 + i * 40); break;
                case 3: actor_runVectorOp(9, 0xffff, 0x1000, 0, q + 0x2b4 + i * 40); break;
                case 4: actor_runVectorOp(3, 0, 0, 0, q + 0x2b4 + i * 40); break;
                }
            }
            *(short *)(q + 0x608) = 0;
        }
    }
    s->cnt++;
    if (s->cnt >= s->lim)
        s->cnt = 0;
}
