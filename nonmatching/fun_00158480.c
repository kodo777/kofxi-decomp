/* NON-MATCHING best attempt: best 97.2%: grouped switch (case 0,1,2 ascending) with unsigned char id gives target branch layout and daddiu default, but lacks post-merge andi a0,v0,0xff (300 vs 304 bytes) and s-regs rotate (target c/t s0, y s1, s s3; ours c/t s3, y s0, s s1). int id with (unsigned char)(k+26) restores 304 bytes and the andi but gives addiu default placed after the case arm (96.0%). static inline helper emits identical code to unsigned char id. Declaring locals c,y,x,s,r did not change s-regs */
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
    if (g_settings.flags & 1) {
        short x = a->a;
        T158480 *s = o->p;
        short y = a->b;
        unsigned char c = a->c;
        O158480 *r = FUN_00164aa0(o, 0, FUN_0015c600, 0, 0, 0);
        if (r) {
            int k = c & 3;
            T158480 *t = r->p;
            unsigned char id;
            unsigned d;
            switch (k) {
            case 0:
            case 1:
            case 2:
                id = k + 26;
                break;
            default:
                id = 26;
                break;
            }
            FUN_0015ef60(id, (char *)t + 0x268);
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
