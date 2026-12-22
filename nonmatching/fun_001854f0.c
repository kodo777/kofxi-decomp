/* NON-MATCHING best attempt: best 99.9%: one word left, 0xc0 target addu a1,a3,s3 (idx + arg) vs ours addu a1,s3,a3. What fixed the prologue (95.7 -> 99.9): b28 read as integer address, *(unsigned char *)((v & 0xf) + (int)((char *)&g_sides[0].b28 + s)), no lo local. For q = arg->b0a + idx, tried by explain only: (idx + (int)arg->b0a), (idx + (int)arg) with q[0xa], ((Arg *)(idx + (int)arg))->b0a, &((unsigned char *)arg)[idx + 0xa], the ->b0a form with int idx, and with (char *)idx + (int)arg (int idx). The ->b0a forms fix 0xc0 but recolour the prologue (26 words), the others 32-35. Not tried: (char *)idx + (int)arg with unsigned char idx, permuter from this version */
#include "symbols.h"
#include "scene.h"

typedef struct F1854f0Inner {
    short x0, x2;
    char pad04[0x48 - 4];
    int i48, i4c;
    char pad50[0x8c - 0x50];
    unsigned char b8c;
    char pad8d[0xdc - 0x8d];
    int dc;
    char pade0[0xf2 - 0xe0];
    unsigned short hf2;
    char padf4[0x35d - 0xf4];
    unsigned char b35d;
    char pad35e;
    unsigned char b35f;
    char pad360[0x36d - 0x360];
    unsigned char b36d;
    char pad36e;
    unsigned char b36f;
    char pad370[0x3a4 - 0x370];
    unsigned short h3a4;
} F1854f0Inner;
typedef struct F1854f0Obj { char pad[0x10]; F1854f0Inner *inner; } F1854f0Obj;
typedef struct F1854f0Arg {
    unsigned char side;
    char pad01[0x0a - 1];
    unsigned char b0a[9];
    unsigned char b13;
    short h14;
    unsigned char b16;
    char pad17;
    short h18, h1a;
    unsigned short h1c;
} F1854f0Arg;
typedef struct F1854f0Ret { char pad[0x10]; short *p; } F1854f0Ret;

extern F1854f0Ret *side_getOpponentPointTask(int);
extern unsigned short tbl_363e90[];

/* FUN_001854f0 0x1854F0, 560 bytes */
#pragma push
#pragma opt_rebuildconditionals off
void FUN_001854f0(F1854f0Arg *arg, short v)
{
    unsigned char hi = (v & 0xf0) >> 4;
    int s = arg->side * 0x248;
    F1854f0Obj **mp = (F1854f0Obj **)((char *)&g_sides[0].memberPtr[0] + s);
    unsigned char idx = *(unsigned char *)((v & 0xf) + (int)((char *)&g_sides[0].b28 + s));
    F1854f0Inner *s2 = mp[*((unsigned char *)&g_sides[0].b03 + s)]->inner;
    F1854f0Obj *o2 = mp[idx];
    F1854f0Inner *s1 = o2->inner;
    unsigned char *q;

    if (((int *)((char *)&g_sides[0].w64[2] + s))[idx] != 0 && o2 != 0) {
        q = arg->b0a + idx;
        *q = 7;
        s1->hf2 = tbl_363e90[hi];
        s1->h3a4 |= 0x20;
        s1->h3a4 &= ~0x20;
        s1->h3a4 = s1->h3a4 & ~0x80;
        s1->b35d = 0;
        s1->b35f = 0;
        s1->b36d = 0;
        s1->b36f = 0;
        {
            short *p = side_getOpponentPointTask(s1->dc)->p;
            int d;
            arg->b13 = s2->b8c;
            arg->h14 = *p;
            d = -0x4e0;
            if (arg->b13 & 2)
                d = 0x4e0;
            s1->x0 = arg->h14 + (short)d;
        }
        s1->x2 = 0x2a0;
        s1->i48 = 0;
        s1->i4c = 0;
        arg->b13 ^= 2;
        s1->b8c = arg->b13;
        if (arg->b16 & 2) {
            *q = 6;
            s1->hf2 = arg->h1c;
            if (!(s2->b8c & 2))
                arg->h18 = -arg->h18;
            if (!(s2->b8c & 1))
                arg->h1a = -arg->h1a;
            s1->x0 = s2->x0 + arg->h18;
            s1->x2 = s2->x2 + arg->h1a;
            s1->i48 = 0;
            s1->i4c = 0;
        }
    }
}
#pragma pop
