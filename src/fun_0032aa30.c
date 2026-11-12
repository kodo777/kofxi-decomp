#include "symbols.h"

typedef struct O32aa30 { char pad[0x10]; struct T32aa30 *p; } O32aa30;
typedef struct T32aa30 {
    short x, y;
    float f4;
    char pad6[0x44];
    float f4c, f50;
    char pad54[0x1c];
    int i70, i74;
    unsigned char b78, b79;
    char pad7a[2];
    float f7c, f80;
    short s84, s86;
    unsigned short s88;
    char pad8a[0x1a2];
    int i22c, i230;
} T32aa30;

extern char s_404580[];
extern O32aa30 *task_create(void *fn, char *name, int a, int b, int c);
extern void FUN_0032a880(void);
extern void FUN_00321c20(T32aa30 *);
extern void FUN_0032a010(void *);
extern void FUN_0032a750(T32aa30 *);
extern void FUN_001521d0(void *);
extern void FUN_00152810(void *);

/* FUN_0032aa30 0x32AA30, 464 bytes */
int FUN_0032aa30(unsigned short a, unsigned short b, unsigned short mode, short dx, short dy, int srcp)
{
    O32aa30 *src = (O32aa30 *)srcp;
    O32aa30 *o = task_create(FUN_0032a880, s_404580, 0x27, 0x2c8, srcp);
    T32aa30 *t;
    T32aa30 *s;
    if (o) {
    t = o->p;
    s = src->p;
    FUN_00321c20(t);
    FUN_0032a010((char *)t + 0x124);
    FUN_0032a750(t);
    FUN_001521d0((char *)t + 0x13c);
    FUN_00152810((char *)t + 0x8c);
    t->b79 = s->b79;
    t->x = s->x + dx;
    t->y = s->y + dy;
    t->i70 = s->i70;
    t->i74 = s->i74;
    t->i22c = dx;
    t->i230 = dy;
    t->s84 = 0;
    t->s86 = a;
    t->s88 = 0xffff;
    t->b78 = s->b78;
    t->f7c = 1.0f;
    t->f80 = 1.0f;
    t->f4c = 1.0f;
    t->f50 = 1.0f;
    switch (mode) {
    case 0: t->f4 = 0.001f + s->f4; break;
    case 1: t->f4 = s->f4 - 0.001f; break;
    case 2: t->f4 = 0.001f + s->f4; break;
    case 3: t->f4 = s->f4 - 0.001f; break;
    }
    return 1;
    }
    return 0;
}
