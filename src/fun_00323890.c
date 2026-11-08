#include "symbols.h"

typedef struct S3238b {
    int f0; int f4; int f8; short fC; short fE;
    unsigned short f10; unsigned short f12; short f14; short f16; short f18; short f1A; short f1C;
} S3238b;
typedef struct S3238a { int f0; int f4; int f8; int fC; S3238b *f10; } S3238a;

extern int **FUN_00321fe0(int a, int b);
extern S3238a *task_create(void *fn, char *name, int a, int b, int c);
extern void FUN_00327cf0(void);
extern int FUN_00327ca0(int a, int b, int c);
extern unsigned short FUN_00322ae0(int i);
extern void FUN_00323540(int a, void *b, int c);
extern char s_403ed8[];

/* FUN_00323890 0x323890, 240 bytes */
char *FUN_00323890(int a, int b, int c)
{
    S3238a *t = 0;
    if (*FUN_00321fe0(a, c) != 0) {
        t = task_create(FUN_00327cf0, s_403ed8, 0x40, 0x20, 0);
        if (t != 0) {
            S3238b *p = t->f10;
            int v;
            p->f12 = a;
            p->f10 = 0;
            v = FUN_00327ca0(p->f12, p->f10, c);
            p->f4 = v;
            p->f8 = v;
            p->fC = 0;
            p->fE = 0;
            p->f18 = b;
            p->f1A = 0;
            p->f14 = c;
            p->f16 = FUN_00322ae0(c);
            p->f1C = -1;
            FUN_00323540(a, t, c);
        }
    }
    return (char *)t;
}
