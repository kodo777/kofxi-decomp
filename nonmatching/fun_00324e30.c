/* NON-MATCHING best attempt: best 99.7%: 5 words left, all the f0*14 index temps at +0x50..0x70 (target lhu a3 / sll,subu,sll a2, ours a1/a0); everything else identical. Fixed: r/q/e s-reg swap by typing pc8 as a 14-byte struct array, e = &s->pc8[s->f0] (e becomes a late temp, s0); FPR swap by sy = s->f24; sy /= s->fec; then sx = s->f20; sx /= s->fea (sy first, numerator loaded first). Left: a0/a1 must be busy across the index computation though no target instruction there uses them. No effect: int/u16/long index local, inline getter, byte arithmetic, operand order, q->a vs s->q.a, typed r/r2 structs, nested if, explicit fptodp prototype, opt_propagation off, opt_common_subs off. Early short px=s->fc, py=s->fe locals do give a2/a3 but break the f14/f16 schedule; two uninitialised extra fptodp args give a2/a3 but add 2 moves. Untried: ubprobe/optsweep/padscan (not agent commands), permuter from this seed. Compiles without symbols.h: f32_roundAwayFromZero needs the prototype-less int declaration below */
#include "perm.h"
extern float math_fabsf(float);
#include "camera.h"

typedef struct { float x, y, z, u, v; int col; int zero; } Vtx324;
typedef struct { int a; int b; Vtx324 v[4]; int c; int d; short e; short pad82[2]; short f86; short f88; unsigned char b8a; unsigned char b8b; unsigned char b8c; char tail[11]; } Q324;
typedef struct { int c; char pad[12]; } Col324;
typedef struct { unsigned short f0, f2, f4, f6, f8, fa, fc; } E324;
typedef struct { unsigned short f0; short f2; unsigned short f4; short pad6; int f8; short fc; short fe; float f10; short f14; short f16; char pad18[4]; unsigned char f1c; char pad1d[3]; float f20; float f24; char pad28[8]; Q324 q; E324 *pc8; char pad_cc[8]; unsigned short fd4; char pad_d6[4]; unsigned short fda; short fdc; char pad_de[0xea - 0xde]; short fea; short fec; char pad_ee[0xf8 - 0xee]; float ff8; float ffc; char pad100[4]; Col324 col[4]; } S324;

extern short *director_getSpriteSlot(int a, int b);
extern short *director_getCtrlSlot(int a, int b);
extern void director_getBankBase(int);
extern int f32_roundAwayFromZero();
extern int gfx_queuePrim(void *, short);

void FUN_00324e30(S324 *s)
{
    Q324 *q;
    short *r, *r2;
    E324 *e;
    float sx, sy, X, Y;
    int t;

    director_getBankBase(s->fdc);
    r = director_getCtrlSlot(s->fda, s->fdc);
    r2 = director_getSpriteSlot(s->fda, s->fdc);
    if (r[5] != 0) return;
    /* PERM region: the f0*14 index temps (target a3/a2, ours a1/a0) */
    PERM_RANDOMIZE(
    q = &s->q;
    e = &s->pc8[s->f0];
    q->a = 0;
    q->b = *(int *)(r2 + 2);
    s->f14 = s->fc + r[3];
    s->f16 = s->fe + r[4];
    )
    sy = s->f24;
    sy /= s->fec;
    sx = s->f20;
    sx /= s->fea;
    X = (float)(s->f14 + g_cam.viewLeft) - math_fabsf((float)f32_roundAwayFromZero(s->ff8 * sx));
    q->v[0].x = X;
    q->v[1].x = X;
    q->v[2].x = q->v[0].x + s->f20;
    q->v[3].x = q->v[2].x;
    Y = (float)(s->f16 + g_cam.viewTop) - math_fabsf((float)f32_roundAwayFromZero(s->ffc * sy));
    q->v[0].y = Y;
    q->v[1].y = Y + s->f24;
    q->v[2].y = q->v[0].y;
    q->v[3].y = q->v[1].y;
    q->v[0].col = (s->f1c << 24) | (s->col[0].c & 0xffffff);
    q->v[1].col = (s->f1c << 24) | (s->col[1].c & 0xffffff);
    q->v[2].col = (s->f1c << 24) | (s->col[2].c & 0xffffff);
    q->v[3].col = (s->f1c << 24) | (s->col[3].c & 0xffffff);
    q->v[0].z = s->f10;
    q->v[1].z = s->f10;
    q->v[2].z = s->f10;
    q->v[3].z = s->f10;
    q->v[0].zero = 0;
    q->v[1].zero = 0;
    q->v[2].zero = 0;
    q->v[3].zero = 0;
    t = e->f2;
    switch (t) {
    case 0:
        q->c = 0;
        break;
    case 1:
        q->c = 0;
        break;
    case 2:
        q->c = 0x2000;
    }
    q->d = 1;
    q->e = e->f4;
    q->f86 = 0;
    q->f88 = 0;
    q->b8a = 0;
    q->b8c = 0;
    q->b8b = 1;
    gfx_queuePrim(q, 1);
}
