#include "symbols.h"

typedef struct { unsigned short id; short x, y; unsigned short v6, v8, va; unsigned char bc, bd, be, bf, b10, b11; } Rec;
typedef struct { unsigned char f; short x, y; } Pt;
typedef struct { unsigned short a, b; int c[4]; } Q;
typedef struct { char pad[16]; char *data; } Task;
extern char s_3dd0d8[], s_3dd0e8[];
extern Task *task_create(void (*fn)(void), char *name, int a, int b, Task *c);
extern void FUN_001516d0(void);
extern unsigned short FUN_00152f00(void);
extern void FUN_00152f20(Rec *r, int idx);
extern float FUN_00150ba0(int, int);
extern void FUN_00150e70(void *p, float a, float b, float c, float d, float e, float f);
extern void FUN_00150ee0(void *p, int a, int b, int c, int d, unsigned int e);
extern void FUN_00150f20(int idx, void *p, void *b, void *out);
extern void FUN_001530c0(void *out, unsigned short a);
extern void FUN_00153150(void *out, unsigned short a);
extern void FUN_001531f0(void *out, short a);

/* FUN_00151110 0x151110, 1472 bytes */
void FUN_00151110(Task *arg)
{
    int i;
    unsigned char n;
    Rec r;
    Task *t;
    char *s1;
    char *s0;

    n = FUN_00152f00();
    for (i = 0; i < n; i++) {
        FUN_00152f20(&r, i);
        if (r.bf & 0x20)
            continue;
        if (r.bf & 1)
            t = task_create(FUN_001516d0, s_3dd0d8, 0x27, 0xf0, arg);
        else
            t = task_create(FUN_001516d0, s_3dd0e8, 0x27, 0xf0, arg);
        if (t) {
            Pt a, b;
            Rec r2;
            Q q;
            s1 = t->data;
            *(unsigned char *)(s1 + 3) = r.id;
            *(short *)s1 = r.v6;
            if (((unsigned char *)g_92f130[*(unsigned char *)(s1 + 3)])[22])
                *(float *)(s1 + 0xa8) = 11.8f - FUN_00150ba0(*(unsigned char *)(s1 + 3), 0);
            else
                *(float *)(s1 + 0xa8) = 2.6f - FUN_00150ba0(*(unsigned char *)(s1 + 3), 0);
            *(float *)(s1 + 4) = r.v8 / 100;
            *(float *)(s1 + 8) = r.va / 100;
            *(unsigned char *)(s1 + 2) = 0;
            *(char **)(s1 + 0x10) = s_35e7b8;
            *(int *)(s1 + 0x84) = 0;
            s0 = s1 + 12;
            switch ((r.bf & 0xc) >> 2) {
            case 0:
                *(int *)(s0 + 0x78) = 0;
                break;
            case 1:
                *(int *)(s0 + 0x78) = 0;
                break;
            case 2:
                *(int *)(s0 + 0x78) = 0x2000;
                break;
            case 3:
                *(int *)(s0 + 0x78) = 0;
                break;
            }
            *(short *)(s0 + 0x86) = 0;
            *(short *)(s0 + 0x86) = 0;
            if (r.be & 0x80)
                *(int *)(s0 + 0x7c) = 1;
            else
                *(int *)(s0 + 0x7c) = 0;
            *(unsigned char *)(s0 + 0x8a) = r.b10 & 3;
            if (r.bf & 2) {
                FUN_00152f20(&r2, r.b11);
                a.f = r2.bc;
                a.x = r2.x;
                a.y = r2.y;
                b.f = r.bc;
                b.x = r.x;
                b.y = r.y;
                FUN_00150f20(r2.id, &a, &b, s1 + 0xa4);
            } else {
                b.f = 0;
                b.x = 0;
                b.y = 0;
                a.f = r.bc;
                a.x = r.x;
                a.y = r.y;
                FUN_00150f20(*(unsigned char *)(s1 + 3), &a, &b, s1 + 0xa4);
            }
            if (r.bf & 1) {
                FUN_001530c0(&q, r.v6);
                *(unsigned short *)(s0 + 0x82) = q.a;
                *(unsigned short *)(s0 + 0x84) = q.b;
                *(unsigned char *)(s0 + 0x8b) = 1;
                *(short *)(s0 + 0x80) = 0;
                FUN_00150e70(s0 + 8, 0.0f, 0.0f, (float)(unsigned int)q.a, (float)(unsigned int)q.b,
                             (float)(unsigned int)q.a, (float)(unsigned int)q.b);
                FUN_00150ee0(s0 + 8, q.c[0], q.c[1], q.c[2], q.c[3], r.bd);
            } else {
                struct { short a0; unsigned short v[4]; } u;
                unsigned short w[2];
                FUN_00153150(&u, r.v6);
                FUN_001531f0(w, u.a0);
                *(unsigned short *)(s0 + 0x82) = u.v[2];
                *(unsigned short *)(s0 + 0x84) = u.v[3];
                *(unsigned char *)(s0 + 0x8b) = 0;
                *(short *)(s0 + 0x80) = u.a0;
                FUN_00150e70(s0 + 8, (float)(unsigned int)u.v[0], (float)(unsigned int)u.v[1], (float)(unsigned int)u.v[2],
                             (float)(unsigned int)u.v[3], (float)(unsigned int)w[0], (float)(unsigned int)w[1]);
                FUN_00150ee0(s0 + 8, 0xffffff, 0xffffff, 0xffffff, 0xffffff, r.bd);
            }
        }
    }
}
