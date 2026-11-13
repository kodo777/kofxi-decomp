#include "symbols.h"

typedef struct Rec {
    unsigned short id;
    short x, y;
    unsigned short s6, s8, sa;
    unsigned char flags, bd, be;
} Rec;
typedef struct P78 { unsigned char f; char pad; short x, y; } P78;
typedef struct P70 { unsigned char f; char pad; short x, y; } P70;
typedef struct O151820 { char pad[0x10]; struct T151820 *p; } O151820;
typedef struct T151820 {
    short x, y;
    float f4;
    char pad8[0x44];
    float f4c, f50;
    char pad54[0x1c];
    int i70, i74;
    unsigned char b78, b79;
    char pad7a[2];
    float f7c, f80;
    unsigned short s84;
    short s86;
    unsigned short s88;
    char pad8a[6];
    char *p90;
    char pad94[0x70];
    int i104, i108;
    char pad10c[6];
    short s112, s114;
    char b116;
    char pad117[0x1ad];
    unsigned char b2c4;
} T151820;

extern char s_3dd0b0[];
extern O151820 *task_create(void *fn, char *name, int a, int b, int c);
extern void FUN_0032a880(void);
extern void FUN_00321c20(T151820 *);
extern void FUN_0032a010(void *);
extern void FUN_0032a750(T151820 *);
extern void FUN_001521d0(void *);
extern unsigned short FUN_00152ee0(void);
extern void FUN_00153000(Rec *, int);
extern short FUN_00153370(int);
extern float FUN_00150ba0(int, int);
extern void FUN_00150f20(int, P78 *, P70 *, T151820 *);

/* FUN_00151820 0x151820, 592 bytes */
void FUN_00151820(void *arg)
{
    int n = (unsigned char)FUN_00152ee0();
    Rec r, q;
    P78 a;
    P70 b;
    T151820 *t;
    unsigned short i;
    for (i = 0; i < n; i++) {
        FUN_00153000(&r, i);
        if (!(r.flags & 2)) {
            t = task_create(FUN_0032a880, s_3dd0b0, 0x27, 0x2c8, (int)arg)->p;
            t->b79 = r.id;
            FUN_0032a010((char *)t + 0x124);
            FUN_00321c20(t);
            t->b2c4 = r.be;
            if (r.flags & 1) {
                FUN_00153000(&q, r.sa);
                a.f = q.bd;
                a.x = q.x;
                a.y = q.y;
                b.f = r.bd;
                b.x = r.x;
                b.y = r.y;
                FUN_00150f20(q.id, &a, &b, t);
            } else {
                b.f = 0;
                b.x = 0;
                b.y = 0;
                a.f = r.bd;
                a.x = r.x;
                a.y = r.y;
                FUN_00150f20(t->b79, &a, &b, t);
            }
            t->i70 = 0;
            t->i74 = 0;
            t->s84 = r.s6;
            t->s86 = FUN_00153370(t->s84);
            t->s88 = 0xffff;
            FUN_0032a750(t);
            FUN_001521d0((char *)t + 0x13c);
            if (*((unsigned char *)&g_92f130[t->b79][0] + 22)) {
                t->f4 = 11.8f - FUN_00150ba0(t->b79, 1);
            } else {
                t->f4 = 2.6f - FUN_00150ba0(t->b79, 1);
            }
            t->b78 = r.s8;
            t->f7c = 1.0f;
            t->f80 = 1.0f;
            t->f4c = 1.0f;
            t->f50 = 1.0f;
            t->i104 = 0;
            t->p90 = s_35e7b8;
            t->i108 = 1;
            t->b116 = 0;
            t->s112 = 0;
            t->s114 = 0;
        }
    }
}
