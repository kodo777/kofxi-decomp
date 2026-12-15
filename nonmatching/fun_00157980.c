/* NON-MATCHING best attempt: best 98.3%: only diff is loop FUN_0015c870(ent[i].a,.b,.c,.d) arg load order (target d,a,b + c in jal slot; ours c,d,b + a in slot). The order is invariant (explain shows identical findings) under: arg temps in target order d,a,b,c (propagated away), int temp for d, (int)(short) cast on d, short field a + (unsigned short) cast, casted fn-pointer prototype (jalr, 97.8%), local variadic prototype void FUN_0015c870(int, ...) (no change), E157980 *e = &s1->ent[i] in loop, pointer-walk loop e++ (same order, worse regs), short cd[2] array for c/d. #pragma opt_propagation off: worse (370 words); #pragma scheduling off: no change. Conclusion: order comes from call lowering, not source shape; untried: per-unit GAP pad (scripts/padscan.py, human) since stack residue may steer the tie, permuter with arg-type/prototype mutations. */
/* shared declarations renamed out of the way: this attempt keeps its own (docs/TOOLS.md, check-nonmatching) */
#define fx_scriptTask FUN_0015c600_shared_h
#include "symbols.h"
#undef fx_scriptTask
#include "scene.h"

typedef struct E157980 { unsigned short a; short pad; int b; short c; short d; } E157980;
typedef struct S157980 {
    short x;
    short y;
    char pad4[0x8c - 4];
    unsigned char b8c;
    char pad8d[0xdc - 0x8d];
    unsigned dc;
    char pade0[0xf2 - 0xe0];
    unsigned short f2;
    char padf4[0x268 - 0xf4];
    char w268[0x59c - 0x268];
    unsigned char b59c;
    char pad59d[0x5a0 - 0x59d];
    int w5a0;
    char pad5a4[0x5a8 - 0x5a4];
    unsigned char b5a8;
    char pad5a9[0x5ac - 0x5a9];
    E157980 ent[1];
    char pad5b8[0x5e0 - 0x5b8];
    short s5e0;
    char pad5e2[0x5e8 - 0x5e2];
    void *p5e8;
} S157980;
typedef struct R157980 { char pad[0x10]; S157980 *p; } R157980;

extern R157980 *fx_createEffectTask(void *, int, void *, int, int, int);
extern void fx_scriptTask(void);
extern void actor_requestSpriteAnim(unsigned short, void *);
extern int side_getPointActor(unsigned);
extern char D_35E918[];

typedef struct E9b4088 { int v; int pad[8]; } E9b4088;
extern E9b4088 g_9b4088[];

/* FUN_00157980 0x157980, 1472 bytes */
R157980 *FUN_00157980(int a0, R157980 *obj, long long *a2)
{
    S157980 *s1 = 0;
    int i;
    S157980 *s0;
    R157980 *r;
    short x, y;
    unsigned char c, t2, t1;
    int v;
    int ev;
    unsigned t;

    if (obj) {
        s1 = obj->p;
        side_getPointActor(s1->dc);
        s1->w5a0 = -1;
        if (s1->b59c & 1) {
            for (i = 0; i < s1->b5a8; i++)
                FUN_0015c870(s1->ent[i].a, s1->ent[i].b, s1->ent[i].c, s1->ent[i].d);
        }
        FUN_0015c870(0x105, side_getMemberTask(s1->dc), 0);
    }
    r = fx_createEffectTask(obj, 0, fx_scriptTask, 0, 0, 0);
    if (!r) goto end;
    s0 = r->p;
    x = a2[0];
    y = a2[1];
    c = a2[2];
    t2 = a2[3];
    t1 = a2[4];
    s0->b8c &= ~2;
    s0->b8c |= s1->b8c & 2;
    switch (g_sides[(s1->dc & 0xc) >> 2].b07 % 4) {
    case 1:
        break;
    case 2:
        s0->b8c ^= 2;
        s0->b8c ^= 1;
        break;
    case 3:
        s0->b8c ^= 1;
        break;
    case 0:
        s0->b8c ^= 2;
        break;
    }
    switch (t1) {
    case 1:
    case 2:
    case 3:
        v = c & 3;
        if (v == 3)
            actor_requestSpriteAnim(2, s0->w268);
        else
            actor_requestSpriteAnim(v, s0->w268);
        g_9b4088[(s1->dc & 0xc) >> 2].v = 0x112;
        FUN_0015c870(0x106, obj, 0, 0x10d);
        break;
    case 4:
        actor_requestSpriteAnim(8, s0->w268);
        g_9b4088[(s1->dc & 0xc) >> 2].v = 0x10f;
        FUN_0015c870(0x106, obj, 0, 0x10e);
        break;
    default:
        switch (t2) {
        case 1:
            v = c & 3;
            if (v == 3)
                actor_requestSpriteAnim(6, s0->w268);
            else
                actor_requestSpriteAnim(v + 4, s0->w268);
            FUN_0015c870(0x103, obj, x, y, c);
            switch (c % 4) {
            case 0: ev = 0x10a; break;
            case 1: ev = 0x10b; break;
            case 2: ev = 0x10b; break;
            case 3: ev = 0x10b; break;
            }
            g_9b4088[(s1->dc & 0xc) >> 2].v = 0x10f;
            FUN_0015c870(0x106, obj, 0, (unsigned short)ev);
            break;
        case 3:
            v = c & 3;
            if (v == 3)
                actor_requestSpriteAnim(2, s0->w268);
            else
                actor_requestSpriteAnim(v, s0->w268);
            switch (c % 4) {
            case 0: ev = 0x12c; break;
            case 1: ev = 0x12d; break;
            case 2: ev = 0x12d; break;
            case 3: ev = 0x12d; break;
            }
            g_9b4088[(s1->dc & 0xc) >> 2].v = 0x10f;
            FUN_0015c870(0x106, obj, 0, (unsigned short)ev);
            break;
        case 0:
        case 2:
        case 4:
            v = c & 3;
            if (v == 3)
                actor_requestSpriteAnim(2, s0->w268);
            else
                actor_requestSpriteAnim(v, s0->w268);
            switch (c) {
            case 0: ev = 0x101; break;
            case 1: ev = 0x103; break;
            case 2: ev = 0x103; break;
            case 3: ev = 0x109; break;
            case 4: ev = 0x105; break;
            case 5: ev = 0x107; break;
            case 6: ev = 0x107; break;
            case 7: ev = 0x109; break;
            default: ev = 0x101; break;
            }
            g_9b4088[(s1->dc & 0xc) >> 2].v = 0x10f;
            FUN_0015c870(0x106, obj, 0, (unsigned short)ev);
            break;
        }
        break;
    }
    s0->x = x;
    s0->y = y;
    t = s1->dc & 0x3f;
    s0->dc = t;
    s0->dc = t | 0x40000;
    s0->p5e8 = D_35E918;
    s0->f2 = 0xffff;
    s0->s5e0 = 0;
end:
    return r;
}
