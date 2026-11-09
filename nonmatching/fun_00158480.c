/* NON-MATCHING best attempt: best 97.0%: s2/s3 swapped (x vs s locals) and default-26 branch placed before the (k+26) block; tried if-chain, switch, ||, != forms, local decl order */
#include "symbols.h"

typedef struct T158480 {
    short x; short y; char p0[0x88]; unsigned char f8c; char p1[0x4f]; unsigned dc; char p2[0x12];
    unsigned short fF2; char p3[0x4ec]; short f5e0; char p4[6]; void *f5e8;
} T158480;
typedef struct O158480 { char pad[0x10]; T158480 *p; } O158480;
typedef struct A158480 { short a; char pad[6]; short b; char pad2[6]; unsigned char c; } A158480;

extern O158480 *FUN_00164aa0(O158480 *, int, void *, int, int, int);
extern void FUN_0015c600(void);
extern int FUN_0015ef60(unsigned char a, void *b);
extern char D_35E930[];

/* FUN_00158480 0x158480, 336 bytes */
O158480 *FUN_00158480(int a0, O158480 *o, A158480 *a)
{
    if (g_92f364 & 1) {
        short x = a->a;
        T158480 *s = o->p;
        short y = a->b;
        unsigned char c = a->c;
        O158480 *r = FUN_00164aa0(o, 0, FUN_0015c600, 0, 0, 0);
        if (r) {
            int k = c & 3;
            T158480 *t = r->p;
            int id;
            unsigned d;
            if (k != 2 && k != 1 && k != 0) {
                id = 26;
            } else {
                id = (unsigned char)(k + 26);
            }
            FUN_0015ef60((unsigned char)id,(char *)t + 0x268);
            d = s->dc & 0x3f;
            t->dc = d;
            d |= 0x40000;
            t->dc = d;
            t->f5e8 = D_35E930;
            t->f8c &= 0xfd;
            t->f8c |= s->f8c & 2;
            t->x = x;
            t->y = y;
            t->fF2 = 0xffff;
            t->f5e0 = 0;
        }
        return r;
    }
    return 0;
}

/* func_001585B0 0x1585B0, 32 bytes */
int func_001585B0(int a0, O158480 *o, A158480 *a)
{
    ((int *)o->p)[0x5a0 / 4] = (a->a << 16) + a->b;
    return 0;
}
