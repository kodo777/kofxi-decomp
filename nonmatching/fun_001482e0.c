/* NON-MATCHING best attempt: best 99.4%: image differs only in register/lui order: case0 lui order (g_sides+0x154 before +0x29) and operand order of addu in cases 1/2; tried hoisted loads, shared offset local, separate b2a base, operand swap */
#include "symbols.h"
#include "scene.h"

typedef struct { char pad[0xdc]; unsigned int id; } AA;
extern AA *FUN_0018a010(int);
extern int math_compareOp(int a, int b, int op);
extern int FUN_00143850(void *p, unsigned short v);

/* FUN_001482e0 0x1482e0, 400 bytes */
int FUN_001482e0(unsigned short *arg0, char *arg1)
{
    int s1;
    unsigned short s0;
    unsigned int i;
    unsigned char *ix;
    char *tb;
    int off;

    short cv;
    unsigned short op, kind;

    i = (FUN_0018a010(*(int *)(arg1 + 0xdc))->id & 0xc) >> 2;
    kind = arg0[3];
    s0 = arg0[0];
    cv = arg0[1];
    op = arg0[2];
    switch (kind) {
    case 0:
        off = i * 0x248;
        tb = (char *)&g_sides[0].member[0].s08 + off;
        s1 = *(short *)(tb + (*((unsigned char *)((char *)&g_sides[0].b29 + off)) << 5))
           + *(short *)(tb + (*((unsigned char *)((char *)&g_sides[0].b2a + off)) << 5));
        break;
    case 1:
        ix = (unsigned char *)((char *)&g_sides[0].b29 + i * 0x248);
        tb = (char *)&g_sides[0].member[0].s08 + i * 0x248;
        s1 = *(short *)((ix[0] << 5) + tb);
        break;
    case 2:
        ix = (unsigned char *)((char *)&g_sides[0].b2a + i * 0x248);
        tb = (char *)&g_sides[0].member[0].s08 + i * 0x248;
        s1 = *(short *)((ix[0] << 5) + tb);
        break;
    }
    if (math_compareOp(s1, cv, op) & 0xffff) {
        FUN_00143850(arg1, s0);
    }
    return 4;
}
