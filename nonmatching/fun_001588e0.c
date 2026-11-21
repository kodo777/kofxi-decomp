/* NON-MATCHING best attempt: best 98.3%: FUN_0015c870 a1 is par (s3), not the new obj (fixed regalloc/frame 0xc0, 94.8->98.3); Obj.st unsigned (srl). Left: short locals s8=p[0]/a0v=p[4] spill as sq/lq + dsll32/dsra32 re-extend at FUN_0015c820, target sh/lh with no extend (CSE temp of p[0]/p[4]? without locals 97.2% but p reloaded); final k>=6 test slti at vs ours v0. Try int locals / int proto params for FUN_0015c820 */
#include "symbols.h"

typedef struct Obj {
    short x;
    short y;
    char pad0[0x8c - 4];
    unsigned char flags;
    char pad1[0xdc - 0x8d];
    unsigned int st;
    char pad2[0xf2 - 0xe0];
    unsigned short f2;
    char pad2b[0x268 - 0xf4];
    int sub;
    char pad3[0x27e - 0x26c];
    unsigned char b27e;
    char pad4[0x59c - 0x27f];
    unsigned char b59c;
    char pad4b[3];
    int w5a0;
    char pad5[0x5e0 - 0x5a4];
    short s5e0;
    char pad6[0x5e8 - 0x5e2];
    int w5e8;
} Obj;

typedef struct Par {
    char pad[0x10];
    Obj *obj;
} Par;

typedef struct E1588e0 { int v; int pad[8]; } E1588e0;
extern E1588e0 g_9b4088[];
extern char g_35e960[];

extern int FUN_0018a010(int);
extern int FUN_001563d0(Obj *, short *, short *);
extern Par *FUN_00164aa0(Par *, int, void *, int, int, int);
extern void FUN_0015ef60(unsigned short, int *);
extern void FUN_0015c820(Par *, int, int);
extern void FUN_0015c600();

#define SLOT(o) g_9b4088[((o)->st & 0xc) >> 2].v

/* FUN_001588e0 0x1588E0, 1360 bytes */
Par *FUN_001588e0(int k, Par *par, short *p)
{
    short a0v;
    short s8;
    int r;
    Par *s5;
    Obj *q;
    Obj *s2;
    short st;
    short x;
    short y;

    s2 = par->obj;
    FUN_0018a010(s2->st);
    s8 = p[0];
    x = s8;
    a0v = p[4];
    y = a0v;
    if (!FUN_001563d0(s2, &x, &y)) return 0;
    s5 = FUN_00164aa0(par, 0, FUN_0015c600, 0, 0, 0);
    if (s5) {
        q = s5->obj;
        st = (s2->b27e & 0x70) >> 4;
        switch (st) {
        case 0:
            r = (unsigned char)k % 3;
            FUN_0015ef60(r, &q->sub);
            if ((unsigned char)k == 3) FUN_0015ef60(2, &q->sub);
            else FUN_0015ef60(r, &q->sub);
            break;
        case 1:
            r = (unsigned char)k % 3;
            FUN_0015ef60(r, &q->sub);
            if ((unsigned char)k == 3) FUN_0015ef60(6, &q->sub);
            else FUN_0015ef60(r + 4, &q->sub);
            break;
        case 2:
            r = (unsigned char)k % 3;
            FUN_0015ef60(r, &q->sub);
            if ((unsigned char)k == 3) FUN_0015ef60(2, &q->sub);
            else FUN_0015ef60(r, &q->sub);
            break;
        case 3:
            r = (unsigned char)k % 3;
            FUN_0015ef60(r, &q->sub);
            if ((unsigned char)k == 3) FUN_0015ef60(2, &q->sub);
            else FUN_0015ef60(r, &q->sub);
            break;
        }
        q->st = s2->st & 0x3f;
        q->st = q->st | 0x10000;
        q->w5e8 = (int)g_35e960;
        q->flags &= 0xfd;
        q->flags |= s2->flags & 2;
        q->x = x;
        q->y = y;
        q->f2 = 0xffff;
        q->s5e0 = 0;
        if (!(s2->b59c & 4)) {
            s2->w5a0 = -1;
            switch ((unsigned char)k) {
            case 3: case 9:
                switch (st) {
                case 0: case 2: case 3: SLOT(s2) = 0x10f; FUN_0015c870(0x106, par, 0, 0x101); break;
                case 1: SLOT(s2) = 0x10f; FUN_0015c870(0x106, par, 0, 0x10a); break;
                }
                break;
            case 4: case 10:
                switch (st) {
                case 0: case 2: case 3: SLOT(s2) = 0x10f; FUN_0015c870(0x106, par, 0, 0x103); break;
                case 1: SLOT(s2) = 0x10f; FUN_0015c870(0x106, par, 0, 0x10b); break;
                }
                break;
            case 5: case 11:
                switch (st) {
                case 0: case 2: case 3: SLOT(s2) = 0x10f; FUN_0015c870(0x106, par, 0, 0x109); break;
                case 1: SLOT(s2) = 0x10f; FUN_0015c870(0x106, par, 0, 0x10b); break;
                }
                break;
            }
        }
        if ((unsigned char)k >= 6) FUN_0015c870(50, par, 0, 0);
    }
    FUN_0015c820(s5, s8, a0v);
    return s5;
}
