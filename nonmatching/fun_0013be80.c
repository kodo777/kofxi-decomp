/* NON-MATCHING best attempt: best 97.6%: range chain fixed by writing n <= 127 etc. (slti at, 87.1->97.6%); tail fixed with positive-first ifs (f494&0x400 then-block, w208=0 after if(&8) call, if(f494&0x200){...return 1} return 0); remaining: loop1 target materializes !(r!=0) via sltu/xori + bnezl (ours beqzl), and head: target bnezl s2 with lw 0xdc in delay slot and sw out=0 scheduled after andi (try if(t!=0){...} wrapping, out=0 after side, r=!FUN() temp); switch with case lists gives linear beq chain (wrong) */
#include "symbols.h"

typedef struct TA {
    char p0[0xdc];
    unsigned int id;
    char p1[0x204 - 0xe0];
    unsigned char b204;
    char p2[0x208 - 0x205];
    unsigned int w208;
    char p3[0x23c - 0x20c];
    unsigned int f23c;
    char p4[0x494 - 0x240];
    unsigned int f494;
    unsigned int f498;
} TA;

extern int FUN_0018a010(int p);
extern int FUN_0013c1e0(int a, void *obj, int v, int *out);
extern int FUN_00183570(void *obj, int side);
extern int FUN_0013c470(void *obj);
extern int FUN_0013c4d0(void *obj);
extern int FUN_0013c530(void *obj);
extern void FUN_0013cf30(void *obj);
extern void FUN_0013d0c0(void *obj);
extern void FUN_0013d420(void *obj);
extern int FUN_0013c5a0(void *obj);

/* fun_0013be80 0x13BE80, 864 bytes */
int FUN_0013be80(TA *a)
{
    int side;
    TA *t;
    int i;
    int *q;
    int *p;
    int j;
    int n;
    int out;
    Side *sp;

    t = (TA *)FUN_0018a010(a->id);
    if (t == 0) {
        return 1;
    }
    i = 0;
    out = 0;
    side = (t->id & 0xc) >> 2;
    sp = &g_sides[side];
    q = (int *)sp;
    p = q;
    do {
        if (FUN_0013c1e0(1, a, p[0xa8 / 4], &out) != 0) {
            return 1;
        }
        i++;
        p++;
    } while (i < 6);
    for (j = 0; j < (g_settings.opt0 == 1 ? 8 : 16); j++) {
        if (FUN_0013c1e0(0, a, q[0x100 / 4], &out) != 0) {
            return 1;
        }
        q++;
    }
    if (out == 0) {
        a->f23c &= ~0x10;
        a->f23c &= ~0x20;
        a->f23c &= ~0x40;
    }
    n = t->b204;
    if ((n >= 120 && n <= 127) || (n >= 140 && n <= 150) || (n >= 176 && n <= 181) || (n >= 216 && n <= 221)) {
        a->f23c |= 0x800;
    } else {
        a->f23c &= ~0x800;
    }
    if (FUN_00183570(a, side) != 0) {
        if ((a->f494 & 0x200) == 0) {
            int r = 0;
            if ((a->f23c & 0x100) == 0) {
                a->f23c |= 0x100;
                r = FUN_0013c470(a);
            } else if (t->f498 & 0x80) {
                r = FUN_0013c4d0(a);
            }
            if (r != 0) {
                FUN_0013d420(a);
                return 1;
            }
        }
    } else {
        a->f23c &= ~0x200;
        a->f23c &= ~0x400;
        a->f23c &= ~0x100;
    }
    if (a->f494 & 0x400) {
        if ((a->f23c & 4) == 0) {
            a->f23c |= 4;
            if (FUN_0013c530(a) != 0) {
                a->f23c |= 8;
            }
        }
        if (a->f23c & 8) {
            FUN_0013cf30(a);
        }
        a->w208 = 0;
    } else {
        a->f23c &= ~4;
        a->f23c &= ~8;
    }
    if (a->f23c & 0x400) {
        FUN_0013d0c0(a);
    }
    if (a->f494 & 0x200) {
        a->f23c |= 0x200;
        if ((t->f498 & 0x80) && FUN_0013c5a0(a) != 0) {
            a->w208 = 0;
        }
        return 1;
    }
    return 0;
}
